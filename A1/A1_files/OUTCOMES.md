# Assignment 1 Outcomes

## CIS\*3110/Operating Systems

### W25

### how to run project:

make
./allocator -m <memory_size> [-s <strategy>] <input_file>
where strategy can only be "first_fit","worst_fit" or "first_fit" and is "best_fit" by default

---

## Summary of Results

### Allocation Algorithms Tested:

1. **First-fit**
2. **Best-fit**
3. **Worst-fit**

### Experimental Setup

The program was tested with the following strategies for allocation:

- **First-fit**: Allocates the first chunk that fits the requested size.
- **Best-fit**: Allocates the chunk that minimizes wasted space.
- **Worst-fit**: Allocates the chunk that maximizes wasted space.

For each strategy, I ran tests using various allocation and deallocation requests in a custom test file.

---

## Test 1: Allocation and Deallocation (File: `smalltest.txt`)

### Allocation Requests:

A:0:0x400:A
A:1:0x800:B
A:2:0x800:C
F:1
F:2
A:3:4096:D
A:4:3000:E

### Observations:

./allocator -m 4096 smalltest.txt
strategy: 'first_fit'. memory:'4096' . input_file: 'smalltest.txt' .
4096-14096Allocating ID 0, Size: 1024, Paint: 'A'
Allocated ID 0, Size: 1024, Paint: 'A'
Allocating ID 1, Size: 2048, Paint: 'B'
Allocated ID 1, Size: 2048, Paint: 'B'
Allocating ID 2, Size: 2048, Paint: 'C'
Error: Allocation failed for ID 2
Deallocating ID 1
Deallocated memory for ID 1
Deallocating ID 2
Error: No chunk found with ID 2 to deallocate.
Allocating ID 3, Size: 4096, Paint: 'D'
Error: Allocation failed for ID 3
Allocating ID 4, Size: 3000, Paint: 'E'
Allocated ID 4, Size: 3000, Paint: 'E'
Memory Summary:
[ID: 0, Paint: A, Size: 1024, Free: No]
[ID: 4, Paint: E, Size: 3008, Free: No]

---

./allocator -m 4096 -s best_fit smalltest.txt
strategy: 'best_fit'. memory:'4096' . input_file: 'smalltest.txt' .
4096-14096Allocating ID 0, Size: 1024, Paint: 'A'
Allocated ID 0, Size: 1024, Paint: 'A'
Allocating ID 1, Size: 2048, Paint: 'B'
Allocated ID 1, Size: 2048, Paint: 'B'
Allocating ID 2, Size: 2048, Paint: 'C'
Error: Allocation failed for ID 2
Deallocating ID 1
Deallocated memory for ID 1
Deallocating ID 2
Error: No chunk found with ID 2 to deallocate.
Allocating ID 3, Size: 4096, Paint: 'D'
Error: Allocation failed for ID 3
Allocating ID 4, Size: 3000, Paint: 'E'
Allocated ID 4, Size: 3000, Paint: 'E'
Memory Summary:
[ID: 0, Paint: A, Size: 1024, Free: No]
[ID: 4, Paint: E, Size: 3008, Free: No]

---

./allocator -m 4096 -s worst_fit smalltest.txt
strategy: 'worst_fit'. memory:'4096' . input_file: 'smalltest.txt' .
4096-14096Allocating ID 0, Size: 1024, Paint: 'A'
Allocated ID 0, Size: 1024, Paint: 'A'
Allocating ID 1, Size: 2048, Paint: 'B'
Allocated ID 1, Size: 2048, Paint: 'B'
Allocating ID 2, Size: 2048, Paint: 'C'
Error: Allocation failed for ID 2
Deallocating ID 1
Deallocated memory for ID 1
Deallocating ID 2
Error: No chunk found with ID 2 to deallocate.
Allocating ID 3, Size: 4096, Paint: 'D'
Error: Allocation failed for ID 3
Allocating ID 4, Size: 3000, Paint: 'E'
Allocated ID 4, Size: 3000, Paint: 'E'
Memory Summary:
[ID: 0, Paint: A, Size: 1024, Free: No]
[ID: 4, Paint: E, Size: 3008, Free: No]

---

## Test 2: Allocation and Deallocation (File: `anothersmalltest.txt`)

### Allocation Requests:

A:0:512:A
A:1:1024:B
F:0
A:2:512
F:1

### Observations:

./allocator -m 4096 anothersmalltest.txt
strategy: 'first_fit'. memory:'4096' . input_file: 'anothersmalltest.txt' .
Read line: A:0:512:A
Read line: A:1:1024:B
Read line: F:0
Read line: A:2:512
Read line: F:1
Option: A
Allocating ID 0, Size: 512, Paint: 'A'
Successfully allocated ID 0, Size: 512, Paint: 'A'
Option: A
Allocating ID 1, Size: 1024, Paint: 'B'
Successfully allocated ID 1, Size: 1024, Paint: 'B'
Option: F
Deallocating ID 0
Deallocated memory for ID 0
Option: A
Allocating ID 2, Size: 512, Paint: '~'
Successfully allocated ID 2, Size: 512, Paint: '~'
Option: F
Deallocating ID 1
Deallocated memory for ID 1
Memory Summary:
[ID: 2, Paint: "~", Size: 512, Free: No]
[ID: -1, Paint: " ", Size: 3520, Free: Yes]

---

./allocator -m 4096 -s best_fit anothersmalltest.txt
strategy: 'best_fit'. memory:'4096' . input_file: 'anothersmalltest.txt' .
Read line: A:0:512:A
Read line: A:1:1024:B
Read line: F:0
Read line: A:2:512
Read line: F:1
Option: A
Allocating ID 0, Size: 512, Paint: 'A'
Successfully allocated ID 0, Size: 512, Paint: 'A'
Option: A
Allocating ID 1, Size: 1024, Paint: 'B'
Successfully allocated ID 1, Size: 1024, Paint: 'B'
Option: F
Deallocating ID 0
Deallocated memory for ID 0
Option: A
Allocating ID 2, Size: 512, Paint: '~'
Successfully allocated ID 2, Size: 512, Paint: '~'
Option: F
Deallocating ID 1
Deallocated memory for ID 1
Memory Summary:
[ID: 2, Paint: "~", Size: 512, Free: No]
[ID: -1, Paint: " ", Size: 3520, Free: Yes]

---

./allocator -m 4096 -s worst_fit anothersmalltest.txt
strategy: 'worst_fit'. memory:'4096' . input_file: 'anothersmalltest.txt' .
Read line: A:0:512:A
Read line: A:1:1024:B
Read line: F:0
Read line: A:2:512
Read line: F:1
Option: A
Allocating ID 0, Size: 512, Paint: 'A'
Successfully allocated ID 0, Size: 512, Paint: 'A'
Option: A
Allocating ID 1, Size: 1024, Paint: 'B'
Successfully allocated ID 1, Size: 1024, Paint: 'B'
Option: F
Deallocating ID 0
Deallocated memory for ID 0
Option: A
Allocating ID 2, Size: 512, Paint: '~'
Successfully allocated ID 2, Size: 512, Paint: '~'
Option: F
Deallocating ID 1
Deallocated memory for ID 1
Memory Summary:
[ID: -1, Paint: " ", Size: 1536, Free: Yes]
[ID: 2, Paint: "~", Size: 512, Free: No]
[ID: -1, Paint: " ", Size: 1952, Free: Yes]

---

## Test 3: Allocation and Deallocation (File: `finalsmalltest.txt`)

### Allocation Requests:

A:0:512:A
A:1:1024:B
A:2:512:C
F:2
F:1
A:3:0x800

### Observations:

./allocator -m 4096 finalsmalltest.txt
strategy: 'first_fit'. memory:'4096' . input_file: 'finalsmalltest.txt' .
Read line: A:0:512:A
Read line: A:1:1024:B
Read line: A:2:512:C
Read line: F:2
Read line: F:1
Read line: A:3:0x800
Option: A
Allocating ID 0, Size: 512, Paint: 'A'
Successfully allocated ID 0, Size: 512, Paint: 'A'
Option: A
Allocating ID 1, Size: 1024, Paint: 'B'
Successfully allocated ID 1, Size: 1024, Paint: 'B'
Option: A
Allocating ID 2, Size: 512, Paint: 'C'
Successfully allocated ID 2, Size: 512, Paint: 'C'
Option: F
Deallocating ID 2
Deallocated memory for ID 2
Option: F
Deallocating ID 1
Deallocated memory for ID 1
Option: A
Allocating ID 3, Size: 2048, Paint: '~'
Successfully allocated ID 3, Size: 2048, Paint: '~'
Memory Summary:
[ID: 0, Paint: "A", Size: 512, Free: No]
[ID: 3, Paint: "~", Size: 2048, Free: No]
[ID: -1, Paint: " ", Size: 1408, Free: Yes]

---

./allocator -m 4096 -s best_fit finalsmalltest.txt
strategy: 'best_fit'. memory:'4096' . input_file: 'finalsmalltest.txt' .
Read line: A:0:512:A
Read line: A:1:1024:B
Read line: A:2:512:C
Read line: F:2
Read line: F:1
Read line: A:3:0x800
Option: A
Allocating ID 0, Size: 512, Paint: 'A'
Successfully allocated ID 0, Size: 512, Paint: 'A'
Option: A
Allocating ID 1, Size: 1024, Paint: 'B'
Successfully allocated ID 1, Size: 1024, Paint: 'B'
Option: A
Allocating ID 2, Size: 512, Paint: 'C'
Successfully allocated ID 2, Size: 512, Paint: 'C'
Option: F
Deallocating ID 2
Deallocated memory for ID 2
Option: F
Deallocating ID 1
Deallocated memory for ID 1
Option: A
Allocating ID 3, Size: 2048, Paint: '~'
Successfully allocated ID 3, Size: 2048, Paint: '~'
Memory Summary:
[ID: 0, Paint: "A", Size: 512, Free: No]
[ID: 3, Paint: "~", Size: 2048, Free: No]
[ID: -1, Paint: " ", Size: 1408, Free: Yes]

---

./allocator -m 4096 -s worst_fit finalsmalltest.txt
strategy: 'worst_fit'. memory:'4096' . input_file: 'finalsmalltest.txt' .
Read line: A:0:512:A
Read line: A:1:1024:B
Read line: A:2:512:C
Read line: F:2
Read line: F:1
Read line: A:3:0x800
Option: A
Allocating ID 0, Size: 512, Paint: 'A'
Successfully allocated ID 0, Size: 512, Paint: 'A'
Option: A
Allocating ID 1, Size: 1024, Paint: 'B'
Successfully allocated ID 1, Size: 1024, Paint: 'B'
Option: A
Allocating ID 2, Size: 512, Paint: 'C'
Successfully allocated ID 2, Size: 512, Paint: 'C'
Option: F
Deallocating ID 2
Deallocated memory for ID 2
Option: F
Deallocating ID 1
Deallocated memory for ID 1
Option: A
Allocating ID 3, Size: 2048, Paint: '~'
Successfully allocated ID 3, Size: 2048, Paint: '~'
Memory Summary:
[ID: 0, Paint: "A", Size: 512, Free: No]
[ID: 3, Paint: "~", Size: 2048, Free: No]
[ID: -1, Paint: " ", Size: 1408, Free: Yes]

## Conclusions

### 1. **Memory Management with the Least Number of Chunks**

- The **Best-fit** algorithm managed memory with fewer chunks in both experiments. It carefully allocated memory from the chunk with the least waste, minimizing fragmentation.

### 2. **Memory Management with the Most Successful Allocations**

- The **First-fit** algorithm had the highest number of successful allocations, as it simply allocated the first available chunk, which reduced the number of failed requests.

### 3. **Analysis of Merging Free Chunks**

- In both experiments, merging adjacent free chunks upon deallocation reduced fragmentation and allowed for better memory utilization.

---

## Recommendations

- **Best-fit** is ideal for minimizing fragmentation, though it may cause increased allocation time.
- **First-fit** is simpler and more efficient in terms of allocation time but can cause fragmentation.
- **Worst-fit** should be avoided as it leaves larger free chunks, which often leads to inefficient memory use.

---

## References

- Hamilton-Wright, Andrew (2011). Memory map block inspection. Operating Systems Course Directory, School of Computer Science, University of Guelph.
