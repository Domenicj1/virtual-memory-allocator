#include <stdio.h>
#include "vm.h"
#include "vmlib.h"

/**
 * The vmfree() function frees the memory space pointed to by ptr,
 * which must have been returned by a previous call to vmalloc().
 * Otherwise, or if free(ptr) has already been called before,
 * undefined behavior occurs.
 * If ptr is NULL, no operation is performed.
 */
void vmfree(void* ptr)
{
    if (ptr == NULL) {
        printf("No operation needed; null pointer\n");
        return;
    }

    struct block_header* block = (struct block_header*)((char*)ptr - sizeof(struct block_header)); //ptr represents the base address of the payload so must go back 8 bytes 
    int busy = IS_BUSY(block); //check if allocated
    if (!busy) {
        printf("No operation needed; not allocated\n");
        return;
    }

    size_t block_size = BLKSZ(block);
    struct block_footer* block_footer = (struct block_footer*)((char*)block + block_size - sizeof(struct block_footer)); //calculates the address for the start of the footer for this new free block 

    
    block->size_status &= ~VM_BUSY; //sets the allocation status to free
    block_footer->size = block_size; //store the size of the free block in the footer

    //handle right-side coalescing if the right-hand block is also free relative to the current block
    struct block_header* next = (struct block_header*)((char*)block + block_size);
    int is_next_busy = IS_BUSY(next);
    if (!is_next_busy) { //if next block is also free
        size_t next_size = BLKSZ(next); 
        block_size += next_size; //coalesce the two free blocks

        block->size_status = block_size | (IS_PREV_BUSY(block)); //preserve the prev-allocation status bit
        block_footer = (struct block_footer*)((char*)block + block_size - sizeof(struct block_footer));
        block_footer->size = block_size; //update the footer to be at the end of the next block that's also free and state the new total size of the free coalesced blocks
    }

    //handle left-side coalescing if the left-side block is also free relative to the current block
    if (!(IS_PREV_BUSY(block))) { //if prev block also free
        struct block_footer* prev_footer = (struct block_footer*)((char*)block - sizeof(struct block_footer));
        size_t prev_block_size = prev_footer->size;
        struct block_header* prev = (struct block_header*)((char*)block - prev_block_size);

        prev->size_status += block_size;
        block_footer->size = BLKSZ(prev);
        block = prev;
    }

    next = (struct block_header*)((char*)block + block_size);
    if (next->size_status != VM_ENDMARK) { //if next block isn't endmark of virtual heap
        next->size_status &= ~VM_PREVBUSY; //sets the next block's prev allocation status to free
    }

}