#ifndef __CORE2_1EA1270_H__
#define __CORE2_1EA1270_H__

#include "common.h"

typedef struct Unk800C7A68 {
    s16 unk0;
    u8 unk2;
    u8 pad3[0x14 - 0x3];
    s32 unk14;
} Unk800C7A68;

#ifndef MERGE_OWN_func_800C79EC
void (*func_800C79EC(Unk800C7A68 *))(f32, u8, s32*, f32[3]);
#endif
void spline_getPointAtProgress(Unk800C7A68*, f32, f32[3]);
f32 spline_getDistance(Unk800C7A68 *, f32, f32, f32);
f32 spline_advanceProgress(s32 arg0, f32 arg1, f32 arg2);
void spline_getFacing(Unk800C7A68 *arg0, f32 arg1, f32 *arg2, f32 *arg3);
f32 spline_findProgressAtPosition(Unk800C7A68*, f32*);

#endif
