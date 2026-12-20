#include <stdio.h>
#include "vm.h"
#include "vmlib.h"

struct block_header* first_fit(struct block_header* start, size_t size) {
    struct block_header* block = start;
    struct block_header* chosen_block = NULL;
    size_t block_size;

    while (block->size_status != VM_ENDMARK) {
        block_size = BLKSZ(block);
        int is_allocated = block->size_status & VM_BUSY;
        if (block_size >= size && !is_allocated) {
            chosen_block = block;
            break;
        }
        block = (struct block_header*)((char *)block + block_size);
    }
    return chosen_block;
}

struct block_header* best_fit (struct block_header* start, int size_needed) {
    struct block_header* block = start;
    struct block_header* best_block = NULL;
    size_t block_size;
    int busy;
    size_t smallest_size = (size_t)-1;

    while (block->size_status != VM_ENDMARK) {
        block_size = BLKSZ(block);
        busy = IS_BUSY(block);

        if (!busy && block_size >= size_needed && block_size < smallest_size) {
            best_block = block;
            smallest_size = block_size;
            if (block_size == size_needed) {
                break;
            }
        }
        block = (struct block_header*)((char*)block + block_size);
    }

    if (!best_block) {
        return NULL;
    }
    return best_block;
}

void* vmalloc(size_t size)
{
    if (size <= 0) {
        printf("Error: vmalloc received invalid size\n");
        return NULL;
    }

    //calculate the required size based on requested size and alignment requirement
    size_t size_with_header = size + sizeof(struct block_header);
    size_t size_aligned = ROUND_UP(size_with_header, BLKALIGN);

    printf("size = %ld\n", size);
    printf("size_with_header = %ld\n", size_with_header);
    printf("size_aligned = %ld\n", size_aligned);

    //find the first best-fit sized block and return its header
    struct block_header* free_block = best_fit(heapstart, size_aligned);

    //split the block if it's too large
    size_t best_block_size = BLKSZ(free_block);
    if (best_block_size > size_aligned) {
        struct block_header* new_block = (struct block_header*)((char*)free_block + size_aligned); //seperate the padding into a new block
        new_block->size_status = (best_block_size - size_aligned) | VM_PREVBUSY; //set new block's prev to busy
        ((struct block_footer*)((char*)new_block + (best_block_size - size_aligned) - sizeof(struct block_footer)))->size = best_block_size - size_aligned;; //set the footer of the new block with its size
        free_block->size_status = size_aligned | (IS_PREV_BUSY(free_block)); //update the best block's size and preserve the prev busy flag
    }
   
    SET_BUSY(free_block); //set the new best-fit sized block to allocated
    
    struct block_header* next_block = (struct block_header*)((char*)free_block + best_block_size);
    if (next_block->size_status != VM_ENDMARK) {
        SET_PREV_BUSY(next_block);
    }

    struct block_footer* footer = (struct block_footer*)((char*)free_block + size_aligned - sizeof(struct block_footer));
    footer->size = BLKSZ(free_block);

    printf("freeblock = %p\n", free_block);

    return (void *) ((char*)free_block + sizeof(struct block_header));
}