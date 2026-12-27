#include "common.h"

void glzone_clearFlags(u8 *);

u8 *glzone_copyLayerFlags(u8 *arg0) {
    u8 *temp_v0;

    temp_v0 = heap_alloc(*arg0 + 1);
    *temp_v0 = *arg0;
    glzone_clearFlags(temp_v0);
    return temp_v0;
}

void glzone_freeLayerFlags(void* arg0) 
{
    heap_free(arg0);
}
void glzone_clearFlags(u8 *bytes) {
    u8 *end = bytes + bytes[0] + 1;
    bytes++;
    if (bytes >= end) {
        return;
    }
loop:
    bytes++;
    bytes[-1] = 0;
    if (bytes < end) {
        goto loop;
    }
}

void glzone_setFlag(u8 *arg0, s32 arg1) {
    arg0[arg1] = 1;
}

u8 glzone_getFlag(u8 *arg0, s32 arg1) {
    return arg0[arg1];
}


s32 glzone_updateContainingIndex(s32 arg0, s32 arg1, s32 arg2) {
    if ((arg2 != 0) && (_dbzone_isFloatPointInsideEntry(arg0, arg1, arg2 - 1, arg2) != 0)) {
        return arg2;
    }
    return _dbzone_findContaining(arg0, arg1) + 1;
}

s32 glzone_hasActiveFlag(u8 *table, u8 *bytes, s32 count)
{
    s32 i;
    for (i = 0; i < count; i++) {
        if (table[bytes[i] + 1] != 0) {
            return 1;
        }
    }
    return 0;
}
