#ifndef __CORE1_1E32FE0_H__
#define __CORE1_1E32FE0_H__

#include "common.h"
#include "memory.h"
#include "core1/heap.h"

void heap_initHandleTable(void);
void heap_resetDefragGuard(void);
void heap_defragHandles(s32);
s16 heap_allocHandle(s32, s32);
void* heap_reallocHandle(s16, s32);
void heap_freeHandle(s16);
void* heap_getHandlePointer(s16);
s32 heap_getHandleSize(s16);
void heap_memsetHandle(s16, u8, s32);

#endif
