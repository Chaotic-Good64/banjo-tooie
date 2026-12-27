#include "core2/1EE7920.h"

extern void* D_80127614;

void map_defragState(void)
{
    if (D_80127614 != NULL)
    {
        D_80127614 = defrag(D_80127614);
    }
}