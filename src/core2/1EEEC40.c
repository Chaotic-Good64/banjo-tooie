#include "core2/1EEEC40.h"

f32 ml_vec3f_distance_sq(f32[3], f32[3]);

// What the player keeps at PlayerState+0x14 in this file (doesn't match upstream's BaBackpack layout).
typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
} Struct_1EEEC40;
#define EEEC40(self) ((Struct_1EEEC40 *)((PlayerState *)(self))->backpack)

s32 func_80115350() 
{
    return 0x1C;
}

f32 bacamera_clampFocusDistance(PlayerState *self, f32 arg1) {
    if (arg1 < EEEC40(self)->unkC) {
        arg1 = EEEC40(self)->unkC;
    } else if (EEEC40(self)->unk10 < arg1) {
        arg1 = EEEC40(self)->unk10;
    }
    return arg1;
}

void bacamera_setFocusOffset(PlayerState *self, f32 x, f32 y, f32 z)
{
  void bacamera_setTargetFocusDistanceBounds(PlayerState *, f32, f32);
  f32 sqrtf(f32);
  f32 zSquared;
  f32 horizontal;
  ((Struct_1EEEC40 *) ((PlayerState *) self)->backpack)->unk0 = x;
  ((Struct_1EEEC40 *) ((PlayerState *) self)->backpack)->unk4 = y;
  ((Struct_1EEEC40 *) ((PlayerState *) self)->backpack)->unk8 = z;
  zSquared = z * z;
  horizontal = sqrtf((x * x) + zSquared);
  zSquared = sqrtf((y * y) + zSquared);
  bacamera_setTargetFocusDistanceBounds(self, horizontal, zSquared);
}

void bacamera_setTargetFocusDistanceBounds(PlayerState *self, f32 arg1, f32 arg2) {
    EEEC40(self)->unk14 = arg1;
    EEEC40(self)->unk18 = arg2;
}

void bacamera_getFocusDistanceBounds(PlayerState *self, f32 *arg1, f32 *arg2) {
    *arg1 = EEEC40(self)->unkC;
    *arg2 = EEEC40(self)->unk10;
}

f32 bacamera_getFocusHeight(PlayerState *self) {
    return EEEC40(self)->unk8;
}

f32 bacamera_getFocusOffsetX(PlayerState *self) {
    return EEEC40(self)->unk0;
}

f32 bacamera_getFocusOffsetY(PlayerState *self) {
    return EEEC40(self)->unk4;
}

void func_80115484(PlayerState* arg0, f32* arg1)
{
    bacamera_getFocusPosition(arg0,arg1);
}

void ml_getdiff_vec3f(f32[3], f32[3], f32[3]);
f32 ml_vec3f_magnitude(f32*);

void bacamera_updateFocusDistance(PlayerState *self) {
    f32 sp44[3];
    f32 sp38[3];
    f32 sp2C[3];
    f32 dist;

    if (EEEC40(self)->unkC < EEEC40(self)->unk14) {
        func_80115484(self, sp38);
        bacamera_getPosition(self, sp44);
        ml_getdiff_vec3f(sp2C, sp44, sp38);
        dist = ml_vec3f_magnitude(sp2C);
        if (EEEC40(self)->unk14 < dist) {
            EEEC40(self)->unkC = EEEC40(self)->unk14;
        } else if (EEEC40(self)->unkC < dist) {
            EEEC40(self)->unkC = dist;
        }
    } else {
        EEEC40(self)->unkC = EEEC40(self)->unk14;
    }
    EEEC40(self)->unk10 = EEEC40(self)->unk18;
}

void bacamera_resetFocusDistance(PlayerState *self) {
    EEEC40(self)->unkC = EEEC40(self)->unk14;
    EEEC40(self)->unk10 = EEEC40(self)->unk18;
}

int bacamera_isBeyondFocusDistance(PlayerState *self, f32 position[3]) {
    f32 current[3];
    f32 distance;
    bacamera_getPosition(self, current);
    distance = ml_vec3f_distance_sq(current, position);
    return (EEEC40(self)->unk10 * 1.5f) * (EEEC40(self)->unk10 * 1.5f) < distance;
}

f32 bacamera_getExtendedFocusDistance(PlayerState *self) {
    return EEEC40(self)->unk10 * 1.5f;
}
