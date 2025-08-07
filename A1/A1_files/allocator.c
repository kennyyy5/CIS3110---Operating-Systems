#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "allocator.h"

// Define global strategy as a string pointer
char *current_strategy = NULL;

// Function to set the allocation strategy
void set_allocation_strategy(const char *strategy)
{
    if (strcmp(strategy, "first_fit") == 0 || strcmp(strategy, "best_fit") == 0 || strcmp(strategy, "worst_fit") == 0)
    {
        // Allocate memory and copy the strategy string
        current_strategy = malloc(strlen(strategy) + 1); // +1 for the null terminator
        if (current_strategy == NULL)
        {
            fprintf(stderr, "Error: Memory allocation failed for strategy.\n");
            exit(1);
        }
        strcpy(current_strategy, strategy);
    }
    else
    {
        printf("Error: Invalid strategy option '%s'. Use 'first_fit', 'best_fit', or 'worst_fit'.\n", strategy);
    }
}

// First Fit Strategy
Chunk *first_fit(MemoryManager *manager, size_t size)
{
    Chunk *current = manager->head;
    while (current != NULL)
    {
        if (current->size >= size && current->is_free)
        {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

Chunk *best_fit(MemoryManager *manager, size_t size)
{
    Chunk *current = manager->head;
    Chunk *best = NULL;
    while (current != NULL)
    {
        if (current->size >= size && current->is_free)
        {
            if (best == NULL || current->size < best->size)
            {
                best = current;
            }
        }
        current = current->next;
    }
    return best;
}

Chunk *worst_fit(MemoryManager *manager, size_t size)
{
    Chunk *current = manager->head;
    Chunk *worst = NULL;
    while (current != NULL)
    {
        if (current->size >= size && current->is_free)
        {
            if (worst == NULL || current->size > worst->size)
            {
                worst = current;
            }
        }
        current = current->next;
    }
    return worst;
}

// Initialize the memory manager with the given size
void initialize_memory(MemoryManager *manager, int size)
{
    if (manager == NULL)
    {
        fprintf(stderr, "Error: MemoryManager is NULL.\n");
        exit(1);
    }

    manager->total_size = size;
    manager->head = malloc(sizeof(Chunk));

    if (manager->head != NULL)
    {
        manager->head->id = -1; // No ID (free)
        manager->head->size = size;
        manager->head->is_free = 1;
        strcpy(manager->head->paint_char, " ");
        manager->head->next = NULL;
        manager->head->prev = NULL;
    }
    else
    {
        fprintf(stderr, "Error: Could not initialize memory pool.\n");
        exit(1);
    }
}

// Print the current state of the memory
void print_memory_summary(MemoryManager *manager)
{
    printf("Memory Summary:\n");
    Chunk *current = manager->head;

    while (current != NULL)
    {
        printf("[ID: %d, Paint: \"%s\", Size: %d, Free: %s]\n",
               current->is_free ? -1 : current->id, current->is_free ? " " : current->paint_char, current->size,
               current->is_free ? "Yes" : "No");
        current = current->next;
    }
}

void *allocate_memory(MemoryManager *manager, size_t size)
{
    if (manager == NULL || size == 0)
    {
        return NULL; // Invalid input: Null manager or zero size
    }

    Chunk *chunk = NULL;

    // Choose allocation strategy based on current_strategy
    if (strcmp(current_strategy, "first_fit") == 0)
    {
        chunk = first_fit(manager, size);
    }
    else if (strcmp(current_strategy, "best_fit") == 0)
    {
        chunk = best_fit(manager, size);
    }
    else if (strcmp(current_strategy, "worst_fit") == 0)
    {
        chunk = worst_fit(manager, size);
    }
    else
    {
        return NULL; // Invalid strategy
    }

    if (chunk == NULL)
    {
        return NULL; // Allocation failed
    }

    // If chunk size is greater than required, split the chunk if possible
    if (chunk->size > size)
    {
        split_chunk(chunk, size); // Split the chunk into smaller parts
    }

    // Ensure the chunk is marked as allocated
    chunk->is_free = 0;

    // Return pointer to the allocated memory (after the metadata)
    return (void *)(chunk + 1);
}

void split_chunk(Chunk *chunk, size_t size)
{
    // Ensure the chunk is large enough to be split
    if (chunk->size <= size + sizeof(Chunk))
    {
        return; // No splitting is possible if the remaining size isn't sufficient
    }

    // Check if the chunk is already split or incorrectly merged
    if (!chunk->is_free)
    {
        return; // Cannot split a chunk that is already allocated
    }

    // Calculate the starting address for the new chunk
    Chunk *new_chunk = (Chunk *)((char *)chunk + sizeof(Chunk) + size);

    // Set up the new chunk's metadata
    new_chunk->size = chunk->size - size - sizeof(Chunk);
    new_chunk->is_free = 1; // Mark the new chunk as free
    new_chunk->next = chunk->next;
    new_chunk->prev = chunk;

    // Adjust the size of the original chunk
    chunk->size = size;
    chunk->is_free = 0; // Mark the original chunk as allocated
    chunk->next = new_chunk;

    // If the next chunk exists, update its prev pointer
    if (new_chunk->next != NULL)
    {
        new_chunk->next->prev = new_chunk;
    }
}

// Function to merge adjacent free chunks
void merge_free_chunks(MemoryManager *manager)
{
    Chunk *current = manager->head;

    while (current != NULL && current->next != NULL)
    {
        // Check if the current chunk and the next chunk are both free
        if (current->is_free && current->next->is_free)
        {
            // Merge the current chunk with the next chunk
            current->size += current->next->size; // Increase the size of the current chunk

            // Link to the chunk after the next
            Chunk *next = current->next->next;
            current->next = next;

            // If the next chunk exists, update its prev pointer
            if (next != NULL)
            {
                next->prev = current;
            }
        }
        else
        {
            // Move to the next chunk if no merge is possible
            current = current->next;
        }
    }
}

// Function to deallocate a chunk based on ID
void deallocate_memory(MemoryManager *manager, int id)
{
    Chunk *current = manager->head;
    while (current != NULL)
    {
        if (current->id == id && !current->is_free) // Only deallocate if it's not already free
        {
            // Mark the chunk as free
            current->is_free = 1;
            current->id = -1;
            strcpy(current->paint_char, " ");
            // Merge adjacent free chunks
            merge_free_chunks(manager);

            printf("Deallocated memory for ID %d\n", id);
            return;
        }
        current = current->next;
    }

    printf("Error: No chunk found with ID %d to deallocate.\n", id);
}

// Function to parse the input file and process commands
// Function to parse the input file and process commands
void parse_input_file(const char *filename, MemoryManager *manager)
{
    FILE *file = fopen(filename, "r");
    if (file == NULL)
    {
        printf("Error: Could not open file '%s'.\n", filename);
        return;
    }

    char a_line[256];
    char line[256][50];
    int index = 0;

    while (fgets(a_line, sizeof(a_line), file))
    {
        a_line[strcspn(a_line, "\n")] = '\0'; // Remove trailing newline
        if (strlen(a_line) == 0)
            continue; // Skip empty lines

        strcpy(line[index], a_line);
        printf("Read line: %s\n", line[index]);
        index++;
    }
    fclose(file);
    // Parse each valid line
    for (int i = 0; i < index; i++)
    {
        char *option = strtok(line[i], ":"); // Use line[i] instead of line[index]
        printf("Option: %s\n", option);
        if (option == NULL)
        {
            printf("Error: Invalid line format.\n");
            continue;
        }

        if (strcmp(option, "A") == 0) // Allocation
        {
            int id;
            unsigned int size;
            char paint_char = '~'; // Default paint character

            char *id_str = strtok(NULL, ":");
            char *size_str = strtok(NULL, ":");
            char *paint_str = strtok(NULL, ":");
            // printf("ID: %s, Size: %s, Paint: %s\n", id_str, size_str, paint_str);

            if (id_str && size_str)
            {
                id = atoi(id_str);
                size = (strstr(size_str, "0x") != NULL) ? (unsigned int)strtol(size_str, NULL, 16) : (unsigned int)strtol(size_str, NULL, 10);

                if (paint_str)
                {
                    paint_char = paint_str[0];
                }

                printf("Allocating ID %d, Size: %u, Paint: '%c'\n", id, size, paint_char);
                void *allocated = allocate_memory(manager, size);
                if (allocated != NULL)
                {
                    Chunk *chunk = (Chunk *)allocated - 1; // Adjust pointer to chunk header
                    chunk->id = id;
                    chunk->paint_char[0] = paint_char;
                    chunk->paint_char[1] = '\0'; // Ensure null termination
                    printf("Successfully allocated ID %d, Size: %u, Paint: '%c'\n", id, size, paint_char);
                }
                else
                {
                    printf("Error: Allocation failed for ID %d.\n", id);
                }
            }
            else
            {
                printf("Error: Invalid allocation format.\n");
            }
        }
        else if (strcmp(option, "F") == 0) // Deallocation
        {
            char *id_str = strtok(NULL, ":");
            if (id_str)
            {
                int id = atoi(id_str);
                printf("Deallocating ID %d\n", id);
                deallocate_memory(manager, id);
                // printf("Done Deallocating ID %d\n", id);
            }
            else
            {
                printf("Error: Invalid deallocation format.\n");
            }
        }
        else
        {
            printf("Error: Unknown option '%s'.\n", option);
        }
    }
}
