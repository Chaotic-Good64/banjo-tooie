#include "core1/1E32FE0.h"

typedef struct
{
    void* unk0;
    s32 unk4;
} UNKD_8007BF10;

extern UNKD_8007BF10 D_8007BF10[];
extern s32 D_8007C6E0;
extern s32 D_8007C6E4;

void heap_initHandleTable(void)
{
    s32 index;

    for (index = 1; index < 0xFA; index++)
    {
        D_8007BF10[index].unk0 = 0;
    }
}

void func_8001B4E8(void)
{
    int index;
    for (index = 2; index < 0xFA; index++)
    {
        if (D_8007BF10[index].unk0)
        {

        }
    }
}

void heap_resetDefragGuard(void)
{
    D_8007C6E0 = 0;
}

// Moves some of the registered heap blocks together (all of them if arg0 is set) and tells their owners the new address.
void heap_defragHandles(s32 arg0) {
    s32 i;
    s32 count;
    void *old;

    if (D_8007C6E0 != 0 && arg0 == 0) {
        return;
    }
    D_8007C6E0 = 1;
    count = (arg0 != 0) ? 250 : 20;
    for (i = 1; i < count; i++) {
        D_8007C6E4++;
        if (D_8007C6E4 >= 250) {
            D_8007C6E4 = 0;
        }
        if (D_8007BF10[D_8007C6E4].unk0) {
            old = D_8007BF10[D_8007C6E4].unk0;
            D_8007BF10[D_8007C6E4].unk0 = defrag(D_8007BF10[D_8007C6E4].unk0);
            if (D_8007BF10[D_8007C6E4].unk0 != old) {
                switch (D_8007BF10[D_8007C6E4].unk4) {
                    case 0:
                        break;
                    case 1:
                        boneTransformList_updatePointer(D_8007BF10[D_8007C6E4].unk0);
                        break;
                    case 3:
                        boneList_relinkEntries(D_8007BF10[D_8007C6E4].unk0);
                        break;
                    case 5:
                        vector_update_pointers(D_8007BF10[D_8007C6E4].unk0);
                        break;
                }
            }
        }
    }
}

s16 heap_allocHandle(s32 arg0, s32 arg1)
{
    s32 index = 1;
    while (D_8007BF10[index].unk0 != 0)
    {
        index++;
    }
    if (index < 0xFA)
    {
        D_8007BF10[index].unk0 = heap_alloc_sided(arg1, 2);
        D_8007BF10[index].unk4 = arg0;
        func_8001B3A0(D_8007BF10[index].unk0);
        return index;
    }
    return 0;
}

void* heap_reallocHandle(s16 index, s32 size)
{
    D_8007BF10[index].unk0 = heap_realloc(D_8007BF10[index].unk0, size);
    return D_8007BF10[index].unk0;
}

void heap_freeHandle(s16 arg0)
{
    heap_free(D_8007BF10[arg0].unk0);
    D_8007BF10[arg0].unk0 = NULL;
}

void* heap_getHandlePointer(s16 arg0)
{
    return D_8007BF10[arg0].unk0;
}

s32 heap_getHandleSize(s16 arg0) 
{
    return heap_get_allocation_size(D_8007BF10[arg0].unk0);
}

void heap_memsetHandle(s16 arg0, u8 arg1, s32 arg2)
{
    rare_memset(D_8007BF10[arg0].unk0, arg1, arg2);
}