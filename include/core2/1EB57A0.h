#ifndef __CORE2_1EB57A0_H__
#define __CORE2_1EB57A0_H__

#include "common.h"
#include "memory.h"
#include "ba/playerstate.h"
#include "core1/heap.h"
#include "core2/1EAF950.h"
#include "core2/1EC8070.h"

void refPoints_clear(UNKfunc_800DBEB0_ARG0*);
void refPoints_getPosition(UNKfunc_800DBEB0_ARG0*, s32, f32[3]);
void refPoints_getPositionInt(UNKfunc_800DBEB0_ARG0*, s32, s32*);
void refPoints_getDirection(UNKfunc_800DBEB0_ARG0*, s32, s32, f32[3]);
void refPoints_free(UNKfunc_800DBEB0_ARG0*);
UNKfunc_800DBEB0_ARG0* refPoints_new();
void refPoints_setPosition(UNKfunc_800DBEB0_ARG0*, s32, f32[3]);
UNKfunc_800DBEB0_ARG0* refPoints_defrag(UNKfunc_800DBEB0_ARG0*);

#endif
