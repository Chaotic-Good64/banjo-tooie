#include "memory.h"
#include "core1/heap.h"

// __heap_align
s32 heap_alignSize(s32 size) {
    s32 misalign = size & 0xf;
    return(misalign) ? (size - misalign + 0x10) : size;
}

// TRUE if the biggest free block is smaller than `ratio` of all free memory (memory is fragmented).
s32 heap_isFragmented(f32 ratio) {
    s32 largest;

    heap_largest_free(&largest);
    return largest < heap_bytes_free() * ratio;
}

// Finds the count-th free block from the end of the heap; returns its memory and stores its size.
void *heap_getFreeBlock(s32 *size, s32 count) {
    struct EmptyHeapBlock *block = LAST_BLOCK();

    for (; count != 0; count--) {
        block = block->prev_free;
        if (block == FIRST_BLOCK()) {
            return NULL;
        }
    }
    *size = GET_BLOCK_MEM_SIZE(&block->header);
    return GET_BLOCK_CONTENTS(block);
}

// Finds the last empty block that can hold the given size.
struct HeapHeader *func_8001BE94(s32 size) {
    struct HeapHeader *block = LAST_BLOCK()->header.prev;
    u32 alloc_size = heap_alignSize(size > 0 ? size : 1);

    while ((!BLOCK_CAN_HOLD(block, alloc_size) || block->state != HEAP_BLOCK_STATE_EMPTY) && block->prev != &FIRST_BLOCK()->header) {
        block = block->prev;
    }
    if (block->state != HEAP_BLOCK_STATE_EMPTY) {
        return NULL;
    }
    if (!BLOCK_CAN_HOLD(block, alloc_size)) {
        return NULL;
    }
    return block;
}

// Finds the first free block that can hold the given size.
struct EmptyHeapBlock *func_8001BF80(s32 size) {
    struct EmptyHeapBlock *block = FIRST_BLOCK()->next_free;
    u32 alloc_size = heap_alignSize(size > 0 ? size : 1);

    while (!BLOCK_CAN_HOLD(&block->header, alloc_size) && block->next_free != LAST_BLOCK()) {
        block = block->next_free;
    }
    return !BLOCK_CAN_HOLD(&block->header, alloc_size) ? NULL : block;
}


s32 heap_hasFreeBlock(s32 size) {
    s32 var_v1;

    if (func_8001BF80(size) != NULL) {
        var_v1 = 1;
    } else {
        var_v1 = 0;
    }
    return var_v1;
}

// Finds the first empty block in memory order that can hold the given size.
struct HeapHeader *func_8001C0A0(s32 size) {
    struct HeapHeader *block = FIRST_BLOCK()->header.next;
    u32 alloc_size = heap_alignSize(size > 0 ? size : 1);

    while ((!BLOCK_CAN_HOLD(block, alloc_size) || block->state != HEAP_BLOCK_STATE_EMPTY) && block->next != &LAST_BLOCK()->header) {
        block = block->next;
    }
    if (block->state != HEAP_BLOCK_STATE_EMPTY) {
        return NULL;
    }
    if (!BLOCK_CAN_HOLD(block, alloc_size)) {
        return NULL;
    }
    return block;
}
