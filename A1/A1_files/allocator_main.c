#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "allocator.h"

int main(int argc, char *argv[])
{
    MemoryManager *manager = malloc(sizeof(MemoryManager));
    if (manager == NULL)
    {
        fprintf(stderr, "Error: Could not allocate MemoryManager.\n");
        return 1;
    }
    // initialize_memory(manager, 4096);

    int memory_size = 0;
    char *strategy = NULL;
    char *input_file = NULL;

    // Parse command-line arguments
    for (int i = 1; i < argc; i++)
    {
        if (strcmp(argv[i], "-m") == 0 && i + 1 < argc)
        {
            memory_size = atoi(argv[++i]);
        }
        else if (strcmp(argv[i], "-s") == 0 && i + 1 < argc)
        {
            strategy = argv[++i];
        }
        else
        {
            input_file = argv[i];
        }
    }

    // Ensure the required arguments are provided
    if (memory_size <= 0 || input_file == NULL)
    {
        fprintf(stderr, "Usage: %s -m <memory_size> [-s <strategy>] <input_file>\n", argv[0]);
        return 1;
    }

    // Validate or set the allocation strategy
    if (strategy == NULL)
    {
        strategy = "first_fit"; // Default strategy
    }
    else if (strcmp(strategy, "first_fit") != 0 && strcmp(strategy, "best_fit") != 0 && strcmp(strategy, "worst_fit") != 0)
    {
        fprintf(stderr, "Error: Invalid strategy '%s'. Use 'first_fit', 'best_fit', or 'worst_fit'.\n", strategy);
        return 1;
    }
    printf("strategy: '%s'. memory:'%d' . input_file: '%s' .\n", strategy, memory_size, input_file);
    // Initialize the memory manager
    initialize_memory(manager, memory_size);
    set_allocation_strategy(strategy);

    // Parse the input file
    parse_input_file(input_file, manager);

    // Print final memory state
    print_memory_summary(manager);

    return 0;
}
