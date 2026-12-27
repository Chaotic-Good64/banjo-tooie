#ifndef __CORE2_1EA5180_H__
#define __CORE2_1EA5180_H__

#include "common.h"

void func_800CBB80(s32, s32);
s32 func_800CBC3C(f32*);
s32 gcbound_findAvailable(s32);
s32 gcbound_findContainingBound(f32*, s32, s32);
#ifndef MERGE_OWN_func_800CC338
s32 gcbound_findPointInRegion(f32*, s32, s32);
#endif
typedef struct UNKfunc_800CC63C {
    f32 unk0[3];
    s16 unkC;
}UNKfunc_800CC63C;
UNKfunc_800CC63C* func_800CC63C(s32, s32);
void gcbound_defragTables(void);
void gcbound_getRandomPoint(s32, f32*);
void gcbound_getRandomPointAbove(s32, u32*, f32, Actor*);
#endif
