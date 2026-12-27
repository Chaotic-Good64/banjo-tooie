#ifndef __CORE2_1E9F060_H__
#define __CORE2_1E9F060_H__

#include "common.h"
#include "core1/1E29B60.h"
#include "core1/heap.h"
#include "core2/1E97EF0.h"
#include "core2/1E9F060.h"
#include "core2/1EA0210.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ECB9F0.h"
#include "ba/playerstate.h"

void collisions_applyColor();
s32 collisions_setGroundState(UNKfunc_800C68A0_ARG0*, s32);
UNKfunc_800C68A0_ARG0* collisions_newGroundState();
void collisions_resetGroundState(UNKfunc_800C68A0_ARG0*);
void collisions_freeGroundState(UNKfunc_800C68A0_ARG0*);
void* collisions_defragGroundState(UNKfunc_800C68A0_ARG0*);
void* collisions_findGround(f32*, f32, f32, u32, void*);
void collisions_setWaterHeight(UNKfunc_800C68A0_ARG0*, f32, void*);
void collisions_checkGroundAndWater(UNKfunc_800C68A0_ARG0*);
void collisions_updateGround(UNKfunc_800C68A0_ARG0*);
void collisions_updateGroundWhileFalling(UNKfunc_800C68A0_ARG0*);
s32 collisions_isInWater(UNKfunc_800C68A0_ARG0*);
s32 collisions_getFloorProperties(UNKfunc_800C68A0_ARG0*);
s32 func_800C674C(UNKfunc_800C68A0_ARG0*);
void collisions_getGroundNormal(UNKfunc_800C68A0_ARG0*, f32*);
f32 collisions_getGroundHeight(UNKfunc_800C68A0_ARG0*);
s32 func_800C67C8(UNKfunc_800C68A0_ARG0*);
f32 collisions_getWaterHeight(UNKfunc_800C68A0_ARG0*);
s32 player_getGroundFlags(UNKfunc_800C68A0_ARG0*);
void* player_getTriangleData(UNKfunc_800C68A0_ARG0*);
void player_getFloorColors(UNKfunc_800C68A0_ARG0*, u8[2][4]);
void collisions_getFloorVertices(UNKfunc_800C68A0_ARG0*, f32[3][3]);
void collisions_setGroundProbeHeight(UNKfunc_800C68A0_ARG0*, f32);
void collisions_setGroundStateFlag(UNKfunc_800C68A0_ARG0*, s32);
void collisions_resetGroundStateFlag(UNKfunc_800C68A0_ARG0*);
void collisions_setWaterState(UNKfunc_800C68A0_ARG0*, s32, f32);

#endif
