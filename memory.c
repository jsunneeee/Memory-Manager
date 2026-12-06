/* memory.c
   374, Memory Homework, 24AU
   Copyright // FIXME
   Jason Lee
*/

#include <stdlib.h>
#include <stdio.h>
#include <inttypes.h>
#include <assert.h>
#include "mem.h"  // outward facing functions
#include "mem_internal.h"  // private functions

// Default values for us to use later on
#define NODESIZE sizeof(freeNode)
#define MINCHUNK 16        // smallest allowable chunk of memory
#define BIGCHUNK 16000     // default of a very large chunk size

// Global variables for convenience
// these are static so outside code can't use them.
static freeNode* freeBlockList;  // points to list of available memory blocks
static uintptr_t totalMalloc;  // keeps track of memory allocated with malloc

/* The following functions need to be defined to meet the interface
   specified in mem.h.  These functions return or take the 'usable'
   memory addresses that a user would deal with.  They are called
   in the bench code.
*/

/* getmem returns the address of a usable block of memory that is
   at least size bytes large.  This code calls the helper function
   'get_block'
   Pre-condition: size is a positive integer
*/
void* getmem(uintptr_t size) {
  assert(size > 0);

  // make sure size is a multiple of MINCHUNK (16):
  if (size % MINCHUNK != 0) {
    size = size + MINCHUNK -(size % MINCHUNK);
  }

  uintptr_t block = get_block(size);
  if (block == 0) {
    return NULL;
  }

  return((void*)(block+NODESIZE));  // offset to get usable address
}

/* freemem uses the functions developed to add blocks to the 
   list of available free blocks to return a node to the list.
   The pointer 'p' is the address of usable memory, allocated using getmem
*/
void freemem(void* p) {
  if (p == NULL) {
    return;
  }
  uintptr_t node_addr = (uintptr_t)p - NODESIZE;
  return_block(node_addr);
}


uintptr_t get_block(uintptr_t size) {
  check_heap();

  freeNode* current = freeBlockList;
  freeNode* previous = NULL;

  while (current != NULL) {
    if (current->size >= size) {
      if (current->size > size + MINCHUNK + NODESIZE) {
        split_node(current, size);
      }
      if (previous == NULL) {
        freeBlockList = current->next;
      } else {
        previous->next = current->next;
      }
      current->next = NULL;
      check_heap();
      return (uintptr_t)current;
    }
    previous = current;
    current = current->next;
  }

  freeNode* added_block = new_block(size);
  if (added_block == NULL) {
      return 0;
  }
  return get_block(size);
}

/*
  Creates a large block of memory and inserts it into
  the free list. Allocates at least BIGCHUNK bytes, or more if the
  requested size exceeds that. Updates totalMalloc to track total
  system memory acquired. Returns a pointer to the new block, or NULL
  if malloc fails.
*/
freeNode* new_block(int size) {
  uintptr_t alloc_size = BIGCHUNK;
  if ((uintptr_t)size + NODESIZE > alloc_size) {
    alloc_size = (uintptr_t)size + NODESIZE;
    if (alloc_size % MINCHUNK != 0) {
      alloc_size += MINCHUNK - (alloc_size % MINCHUNK);
    }
  }

  freeNode* block = (freeNode*)malloc(alloc_size);
  if (block == NULL) {
    return NULL;
  }

  totalMalloc += alloc_size;

  block->size = alloc_size - NODESIZE;
  block->next = NULL;

  return_block((uintptr_t)block);
  return block;
}

/*
  Splits node n into two nodes, n retains exactly 'size' usable bytes,
  and the rest becomes a new node inserted immediately after n.
  Pre-condition: n->size > size + MINCHUNK + NODESIZE
*/
void split_node(freeNode* n, uintptr_t size) {
  uintptr_t new_addr = (uintptr_t)n + NODESIZE + size;
  freeNode* new_node = (freeNode*)new_addr;

  new_node->size = n->size - size - NODESIZE;
  new_node->next = n->next;

  n->size = size;
  n->next = new_node;
}


/*
  Returns a freed block to the free list in ascending sorted address order.
  After insertion, attempts to merge with adjacent neighbors to prevent
  fragmentation.
*/
void return_block(uintptr_t node) {
  check_heap();

  freeNode* returning = (freeNode*)node;
  returning->next = NULL;

  // Empty list: just assign
  if (freeBlockList == NULL) {
    freeBlockList = returning;
    check_heap();
    return;
  }

  // Find the correct position (sorted by address)
  freeNode* current = freeBlockList;
  freeNode* previous = NULL;

  while (current != NULL && (uintptr_t)current < node) {
    previous = current;
    current = current->next;
  }

  // Insert between previous and current
  returning->next = current;
  if (previous == NULL) {
    freeBlockList = returning;
  } else {
    previous->next = returning;
  }

  // Merge returning with its successor (current) if adjacent
  if (current != NULL && adjacent(returning)) {
    returning->size = returning->size + NODESIZE + current->size;
    returning->next = current->next;
  }

  // Merge predecessor (previous) with returning if adjacent
  if (previous != NULL && adjacent(previous)) {
    previous->size = previous->size + NODESIZE + returning->size;
    previous->next = returning->next;
  }

  check_heap();
}

int adjacent(freeNode* node) {
  if (node == NULL || node->next == NULL) {
    return 0;
  }
  uintptr_t end_of_node = (uintptr_t)node + NODESIZE + node->size;
  return end_of_node == (uintptr_t)(node->next);
}

/* The following are utility functions that may prove useful to you.
   They should work as presented, so you can leave them as is.
*/
void check_heap() {
  if (!freeBlockList) return;
  freeNode* currentNode = freeBlockList;
  uintptr_t minsize = currentNode->size;

  while (currentNode != NULL) {
    if (currentNode->size < minsize) {
      minsize = currentNode->size;
    }
    if (currentNode->next != NULL) {
      assert((uintptr_t)currentNode <(uintptr_t)(currentNode->next));
      assert((uintptr_t)currentNode + currentNode->size + NODESIZE
              <(uintptr_t)(currentNode->next));
    }
    currentNode = currentNode->next;
  }
  // go through free list and check for all the things
  if (minsize == 0) print_heap( stdout);
  assert(minsize >= MINCHUNK);
}

void get_mem_stats(uintptr_t* total_size, uintptr_t* total_free,
                   uintptr_t* n_free_blocks) {
  *total_size = totalMalloc;
  *total_free = 0;
  *n_free_blocks = 0;

  freeNode* currentNode = freeBlockList;
  while (currentNode) {
    *n_free_blocks = *n_free_blocks + 1;
    *total_free = *total_free + (currentNode->size + NODESIZE);
    currentNode = currentNode->next;
  }
}

void print_heap(FILE *f) {
  printf("Printing the heap\n");
  freeNode* currentNode = freeBlockList;
  while (currentNode !=NULL) {
    fprintf(f, "%" PRIuPTR, (uintptr_t)currentNode);
    fprintf(f, ", size: %" PRIuPTR, currentNode->size);
    fprintf(f, ", next: %" PRIuPTR, (uintptr_t)currentNode->next);
    fprintf(f, "\n");
    currentNode = currentNode->next;
  }
}
