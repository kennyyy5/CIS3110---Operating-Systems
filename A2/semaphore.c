#define _GNU_SOURCE
/*
 Kenny Adenuga
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>
#include <time.h>
#include <errno.h>
#include <signal.h>

#define N_NODES 5
#define SIM_PACKETS 10
#define TOKEN 0x01
#define EMPTY 0x00
#define MAX_DATA 250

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

int shm_id, sem_id;
struct shared_data *shared;

/*
 * wait_sem() waits on semaphore "semnum" in semaphore set "semid".
 */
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

/*
 * signal_sem() signals semaphore "semnum" in semaphore set "semid".
 */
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

/*
 * Each node process waits on its own semaphore, processes the packet in its slot,
 * and then forwards a packet (or token) into the next node's slot.
 */
void node_process(int node_id)
{
    int next = (node_id + 1) % N_NODES;

    while (1)
    {
        // Wait on our own semaphore.
        wait_sem(sem_id, node_id);

        // Check termination condition.
        if (shared->total_packets >= SIM_PACKETS)
        {
            // Forward a token to help other nodes exit.
            shared->ring[next].token_flag = TOKEN;
            signal_sem(sem_id, next);
            break;
        }

        // If the packet in our slot is a token.
        if (shared->ring[node_id].token_flag == TOKEN)
        {
            // With 50% probability, the node wishes to transmit data.
            if (rand() % 2)
            {
                struct data_pkt p;
                p.token_flag = EMPTY; // This is a data packet.
                // Guard: ensure the node does not send data to itself.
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
                // Forward the packet into the next node's slot.
                memcpy(&shared->ring[next], &p, sizeof(struct data_pkt));
            }
            else
            {
                // The node chooses not to send data; simply forward the token.
                shared->ring[next].token_flag = TOKEN;
            }
        }
        else
        { // The slot contains a data packet.
            // If the packet is from this node, discard it.
            if (shared->ring[node_id].from == node_id)
            {
                // Discard by replacing with a token.
                shared->ring[next].token_flag = TOKEN;
            }
            else if (shared->ring[node_id].to == node_id)
            {
                // The packet is addressed to us; receive it.
                printf("Node %d received packet from %d: %s\n", node_id,
                       shared->ring[node_id].from, shared->ring[node_id].data);
                shared->received[node_id]++;
                // Replace the data packet with a token.
                shared->ring[next].token_flag = TOKEN;
            }
            else
            {
                // The packet is neither from us nor for us; retransmit it unchanged.
                memcpy(&shared->ring[next], &shared->ring[node_id], sizeof(struct data_pkt));
            }
        }

        // Clear our own slot.
        shared->ring[node_id].token_flag = EMPTY;
        // Signal the next node.
        signal_sem(sem_id, next);
        usleep(500000); // Simulate processing delay.
    }
    exit(0);
}

int main()
{
    key_t key = ftok("tokenring", 65);
    if (key == -1)
    {
        perror("ftok failed");
        exit(1);
    }

    // Allocate shared memory for the shared_data structure.
    shm_id = shmget(key, sizeof(struct shared_data), 0666 | IPC_CREAT);
    if (shm_id == -1)
    {
        perror("shmget failed");
        exit(1);
    }
    shared = (struct shared_data *)shmat(shm_id, NULL, 0);
    if (shared == (void *)-1)
    {
        perror("shmat failed");
        exit(1);
    }
    // Initialize shared data: clear counters and set all ring slots to EMPTY.
    memset(shared, 0, sizeof(struct shared_data));
    for (int i = 0; i < N_NODES; i++)
    {
        shared->ring[i].token_flag = EMPTY;
    }
    // Start with node 0 holding the token.
    shared->ring[0].token_flag = TOKEN;

    // Remove any existing semaphore set so we can create one with exactly N_NODES semaphores.
    sem_id = semget(key, N_NODES, 0666 | IPC_CREAT);
    if (sem_id != -1)
    {
        semctl(sem_id, 0, IPC_RMID);
    }
    // Create a new semaphore set with N_NODES semaphores.
    sem_id = semget(key, N_NODES, 0666 | IPC_CREAT | IPC_EXCL);
    if (sem_id == -1)
    {
        perror("semget failed");
        exit(1);
    }
    // Initialize semaphores: set semaphore 0 to 1 (node 0 can start) and all others to 0.
    for (int i = 0; i < N_NODES; i++)
    {
        if (semctl(sem_id, i, SETVAL, (i == 0) ? 1 : 0) == -1)
        {
            perror("semctl failed");
            exit(1);
        }
    }

    // Fork off N_NODES child processes to simulate each node.
    pid_t children[N_NODES];
    for (int i = 0; i < N_NODES; i++)
    {
        pid_t pid = fork();
        if (pid < 0)
        {
            perror("fork failed");
            exit(1);
        }
        else if (pid == 0)
        {
            srand(time(NULL) ^ getpid());
            node_process(i);
            exit(0); // Not reached.
        }
        else
        {
            children[i] = pid;
        }
    }

    // Wait for all child processes to finish using the children array.
    for (int i = 0; i < N_NODES; i++)
    {
        waitpid(children[i], NULL, 0);
    }

    // Print summary statistics.
    printf("\n--- Simulation Summary ---\n");
    for (int i = 0; i < N_NODES; i++)
    {
        printf("Node %d: Sent = %d, Received = %d\n", i, shared->sent[i], shared->received[i]);
    }
    printf("Total packets transmitted: %d\n", shared->total_packets);

    // Clean up shared memory and semaphore set.
    shmctl(shm_id, IPC_RMID, NULL);
    semctl(sem_id, 0, IPC_RMID);

    return 0;
}
