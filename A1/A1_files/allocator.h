#ifndef ALLOCATOR_H
#define ALLOCATOR_H

#include <stdbool.h>

// Struct for a memory chunk (chunk)
typedef struct Chunk
{
    int id;   // ID of the allocated chunk (-1 if free)
    int size; // Size of the chunk
    bool is_free;
    char paint_char[2]; // Whether the chunk is free or allocated
    struct Chunk *next; // Pointer to the next chunk
    struct Chunk *prev; // Pointer to the previous chunk
} Chunk;

// Memory manager struct
typedef struct MemoryManager
{
    Chunk *head;    // Head of the memory chunk list
    int total_size; // Total memory size
} MemoryManager;

// Function prototypes
void initialize_memory(MemoryManager *manager, int size);
void print_memory_summary(MemoryManager *manager);

void set_allocation_strategy(const char *strategy);
void free_memory_manager(MemoryManager *manager);
Chunk *first_fit(MemoryManager *manager, size_t size);
Chunk *best_fit(MemoryManager *manager, size_t size);
Chunk *worst_fit(MemoryManager *manager, size_t size);
void *allocate_memory(MemoryManager *manager, size_t size);
void split_chunk(Chunk *chunk, size_t size);
void merge_free_chunks(MemoryManager *manager);
void deallocate_memory(MemoryManager *manager, int id);
void parse_input_file(const char *filename, MemoryManager *manager);

#endif
