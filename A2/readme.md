Token Ring Simulation using Semaphores
========================================

Author:
    Kenny Adenuga

Overview:
---------
This program simulates a Token Ring network using multiple Unix processes 
communicating via shared memory and System V semaphores. The ring is modeled
as an array of data packets—one per node. Each node waits on its own semaphore,
processes the packet in its slot, and then forwards a token or a packet into the
next node's slot.
When a packet is received:
  - If it is the available token:
      - If the node wishes to transmit data, send the data packet.
        (Note: The available token must eventually be passed along after the data.)
      - Otherwise, send the token as is.
  - Else (it is a data packet):
      - If the packet is from this node, discard it (i.e. do not retransmit it).
      - Else if the packet is addressed to this node, process (receive) it and replace it with a token.
      - Otherwise, retransmit the data packet unchanged.
The simulation terminates once SIM_PACKETS packets have been transmitted, after which
the parent prints a summary of sent/received counts.

Files:
------
1. semaphore.c
   - Contains the complete source code for the simulation.
   - Uses shared memory (shmget, shmat) to hold a shared_data structure with the ring and counters.
   - Uses System V semaphores (semget, semop, semtimedop) to coordinate token passing.
   - Terminates cleanly when SIM_PACKETS are transmitted and prints a summary.

2. Makefile
   - Provides build rules to compile the simulation.
   - Use "make" to build the executable "tokenring".
   - Use "make clean" to remove the executable.

Compilation:
------------
To compile the project, run:
    make

Execution:
----------
Run the simulation with:
    ./tokenring

The simulation will run until SIM_PACKETS packets have been transmitted and then print a summary.

Environment:
------------
The code is intended to compile and run on Linux (or via WSL on Windows). It depends on System V
IPC (shared memory and semaphores). Please ensure your environment supports these APIs.


Conclusion:
-----------
This implementation meets the assignment requirements by simulating a Token Ring network using multiple
processes, shared memory, and semaphores. Please refer to the source code comments for further details.

