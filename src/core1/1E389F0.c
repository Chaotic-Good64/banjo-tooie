#include "core1/n_synth.h"

#define AL_CACHE_ALIGN 15

// alHeapInit
void midiHeap_init(ALHeap *hp, u8 *base, s32 len) {
    hp->base = base;
    hp->len = len;
    hp->cur = hp->base;
    hp->count = 0;
}

// alHeapDBAlloc
void *midiHeap_alloc(u8 *file, s32 line, ALHeap *hp, s32 num, s32 size) {
    s32 asize;
    u8 *ptr = 0;

    asize = (num * size + AL_CACHE_ALIGN) & ~AL_CACHE_ALIGN;
    if (hp->cur + asize <= hp->base + hp->len) {
        ptr = hp->cur;
        hp->cur += asize;
    } else {
    }
    return ptr;
}
