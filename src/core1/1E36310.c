#include "common.h"
#include "core1/heap.h"
#include "core1/1E29B60.h"

s32 heap_getMemoryBase(void) {
    return 0x80400000;
}

extern s32 D_8007E994;
extern s32 D_8007E998;

void heap_initMemoryBounds(void) {
    s32 temp_t7;

    D_8007E998 = heap_getMemoryBase();
    D_8007E994 = D_8007E990 = D_8007E998 - heap_getMemorySize();
}


s32 heap_getMemorySize(void) 
{
    return 0x2C8800;
}
