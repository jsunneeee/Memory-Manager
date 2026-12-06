# Memory-Manager

A custom memory management library written in C that provides functionality similar to the standard `malloc()` and `free()` functions.

## Features

- Dynamic memory allocation and deallocation
- First-fit allocation strategy
- Linked-list-based free-list management
- 16-byte memory alignment
- Memory block splitting
- Adjacent-block coalescing to mitigate fragmentation
- Heap integrity validation using assertions
- Memory usage statistics
- Allocation failure handling

## Implementation

The allocator maintains an address-ordered linked list of available memory blocks. When memory is requested, it searches for a sufficiently large block and splits it when appropriate.

When memory is released, the allocator reinserts the block into the free list and merges adjacent free blocks to improve memory reuse.

Additional memory is acquired from the standard library in chunks of at least 16,000 bytes.

## Technologies

- C11
- GCC
- GNU Make
- Linux
- Git

## Build and Run

Compile the project:

`make`

Run the benchmark:

`./bench`

Run the predefined test workloads:

`make clean && make test`

Remove compiled files:

`make clean`

## Technical Concepts

Systems programming, dynamic memory allocation, pointer arithmetic, linked lists, memory fragmentation, resource management, and heap validation.

## Academic Context

Developed as part of CSE 374: Intermediate Programming Concepts and Tools at the University of Washington using course-provided starter materials.
