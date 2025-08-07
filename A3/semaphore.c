#define _GNU_SOURCE
/*
 * Kenny Adenuga
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>
#include <time.h>
#include <errno.h>
#include <signal.h>
#include <pthread.h>
#include <stdint.h>

#define N_NODES 5
#define SIM_PACKETS 10
#define TOKEN 0x01
#define EMPTY 0x00
#define MAX_DATA 250

int packet_limit = SIM_PACKETS;

// Data packet structure.
struct data_pkt
{
    char token_flag;      // TOKEN if this slot carries the token; EMPTY otherwise.
    char to;              // Destination node number.
    char from;            // Sender node number.
    unsigned char length; // Data length in bytes (1..MAX_DATA).
    char data[MAX_DATA];  // Up to MAX_DATA bytes of data.
};

// Shared data structure.
struct shared_data
{
    struct data_pkt ring[N_NODES]; // One data packet per node (the ring).
    int sent[N_NODES];             // Packets sent count per node.
    int received[N_NODES];         // Packets received count per node.
    int total_packets;             // Total number of packets transmitted.
};

int sem_id;
struct shared_data *shared; // Allocated with malloc() in main().

void wait_sem(int semid, int semnum)
{
    struct sembuf sops = {semnum, -1, 0};
    if (semnum < 0 || semnum >= N_NODES)
    {
        fprintf(stderr, "Invalid semaphore index (wait): %d\n", semnum);
        exit(1);
    }
    if (semop(semid, &sops, 1) == -1)
    {
        perror("Semaphore wait failed");
        exit(1);
    }
}

void signal_sem(int semid, int semnum)
{
    struct sembuf sops = {semnum, 1, 0};
    if (semnum < 0 || semnum >= N_NODES)
    {
        fprintf(stderr, "Invalid semaphore index (signal): %d\n", semnum);
        exit(1);
    }
    if (semop(semid, &sops, 1) == -1)
    {
        perror("Semaphore signal failed");
        exit(1);
    }
}

void *node_thread(void *arg)
{
    int node_id = (int)(intptr_t)arg;
    int next = (node_id + 1) % N_NODES;

    while (1)
    {
        // Wait on our own semaphore.
        wait_sem(sem_id, node_id);

        // Check termination condition.
        if (shared->total_packets >= packet_limit)
        {
            // Forward a token to help other threads exit.
            shared->ring[next].token_flag = TOKEN;
            signal_sem(sem_id, next);
            break;
        }

        // If the packet in our slot is a token.
        if (shared->ring[node_id].token_flag == TOKEN)
        {
            // With 50% probability, send a data packet.
            if (rand() % 2)
            {
                struct data_pkt p;
                p.token_flag = EMPTY; // This will be a data packet.
                // Guard: ensure a node does not send data to itself.
                do
                {
                    p.to = rand() % N_NODES;
                } while (p.to == node_id);
                p.from = node_id;
                p.length = (rand() % (MAX_DATA - 1)) + 1;
                for (int i = 0; i < p.length; i++)
                {
                    p.data[i] = 'A' + (rand() % 26);
                }
                p.data[p.length] = '\0';
                printf("Node %d sent packet to %d: %s\n", node_id, p.to, p.data);
                shared->sent[node_id]++;
                shared->total_packets++;
                // Forward the data packet into the next node's slot.
                memcpy(&shared->ring[next], &p, sizeof(struct data_pkt));
            }
            else
            {
                // Node chooses not to send data; simply forward the token.
                shared->ring[next].token_flag = TOKEN;
            }
        }
        else
        {
            // The slot contains a data packet.
            // If the packet is from this node (has returned), discard it.
            if (shared->ring[node_id].from == node_id)
            {
                shared->ring[next].token_flag = TOKEN;
            }
            else if (shared->ring[node_id].to == node_id)
            {
                // The packet is addressed to this node; receive it.
                printf("Node %d received packet from %d: %s\n", node_id,
                       shared->ring[node_id].from, shared->ring[node_id].data);
                shared->received[node_id]++;
                // Replace the data packet with a token.
                shared->ring[next].token_flag = TOKEN;
            }
            else
            {
                // Retransmit the data packet unchanged.
                memcpy(&shared->ring[next], &shared->ring[node_id], sizeof(struct data_pkt));
            }
        }

        // Clear our own slot.
        shared->ring[node_id].token_flag = EMPTY;
        // Signal the next node's semaphore.
        signal_sem(sem_id, next);
        usleep(500000); // Simulate processing delay.
    }
    pthread_exit(NULL);
}

int main(int argc, char *argv[])
{
    // Allow packet limit to be set by command-line argument.
    if (argc > 1)
    {
        packet_limit = atoi(argv[1]);
        if (packet_limit < 1)
        {
            fprintf(stderr, "Packet limit must be at least 1.\n");
            exit(1);
        }
    }

    key_t key = ftok("tokensim", 65);
    if (key == -1)
    {
        perror("ftok failed");
        exit(1);
    }

    // Allocate shared memory using malloc()
    shared = malloc(sizeof(struct shared_data));
    if (shared == NULL)
    {
        perror("malloc failed");
        exit(1);
    }
    memset(shared, 0, sizeof(struct shared_data));
    // Initialize the ring slots to EMPTY.
    for (int i = 0; i < N_NODES; i++)
    {
        shared->ring[i].token_flag = EMPTY;
    }
    // Start with node 0 holding the token.
    shared->ring[0].token_flag = TOKEN;

    // Create a new semaphore set with N_NODES semaphores.

    sem_id = semget(key, N_NODES, 0666 | IPC_CREAT | IPC_EXCL);
    if (sem_id == -1)
    {
        perror("semget failed");
        exit(1);
    }
    // Initialize semaphores: set semaphore 0 to 1 and all others to 0.
    for (int i = 0; i < N_NODES; i++)
    {
        if (semctl(sem_id, i, SETVAL, (i == 0) ? 1 : 0) == -1)
        {
            perror("semctl failed");
            exit(1);
        }
    }

    // Create N_NODES threads to simulate each node.
    pthread_t threads[N_NODES];
    for (int i = 0; i < N_NODES; i++)
    {
        if (pthread_create(&threads[i], NULL, node_thread, (void *)(intptr_t)i) != 0)
        {
            perror("pthread_create failed");
            exit(1);
        }
    }

    // Wait for all threads to finish.
    for (int i = 0; i < N_NODES; i++)
    {
        pthread_join(threads[i], NULL);
    }

    // Print summary statistics.
    printf("\n--- Simulation Summary ---\n");
    for (int i = 0; i < N_NODES; i++)
    {
        printf("Node %d: Sent = %d, Received = %d\n", i, shared->sent[i], shared->received[i]);
    }
    printf("Total packets transmitted: %d\n", shared->total_packets);

    // Clean up the semaphore set.
    semctl(sem_id, 0, IPC_RMID);
    // Free the allocated shared memory.
    free(shared);

    return 0;
}
