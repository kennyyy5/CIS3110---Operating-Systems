Token Ring Simulation

Author:
Kenny Adenuga

Overview
This program simulates a Token Ring network using multiple processes or threads to model communication between nodes. Each node sends and receives packets in a circular topology, ensuring that packets follow the rules of a token-based network.

Packet Transmission Rules
A node can only send data when it has the token.
When a packet is received:
If it is a token:
If the node has data to send, it attaches a data packet to the token.
Otherwise, it simply passes the token along.
If it is a data packet:
If the packet originated from this node, it is discarded (to prevent looping).
If the packet is addressed to this node, it is received and replaced with a token.
Otherwise, the packet is forwarded unchanged.
The simulation terminates after a specified number of packets have been transmitted.
Files

1. semaphore.c
   Contains the complete source code for the simulation.
   Implements token-based communication between nodes.
   Uses synchronization mechanisms (e.g., mutexes, condition variables, or other IPC methods depending on implementation).
   Prints a summary of packets sent and received before termination.
2. Makefile
   Provides build rules to compile the program.
   Run make to generate the tokensim executable.
   Use make clean to remove compiled files.
   Compilation
   To compile the project, run:
   make

Execution
Run the simulation with:
./tokensim <num_packets>
Where <num_packets> is the total number of packets to be transmitted before termination.
<num_packets> is by default 10

Conclusion
This implementation successfully models a Token Ring network, demonstrating packet transmission and controlled access using a token-based approach. See the source code comments for further details.
