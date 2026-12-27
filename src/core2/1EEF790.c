#include "core2/1EEF790.h"
#include "ba/anim.h"

typedef struct {
    u8 pad0[0x2E];
    s16 unk2E;
    u8 pad30[0x28];
    f32 unk58;
} Struct_1EEF790_4;
typedef struct {
    u8 pad0[4];
    Struct_1EEF790_4 *unk4;
} Struct_1EEF790;

s32 func_80115EA0() 
{
    return 0x5C;
}

f32 comusic_stepTowardsDistance(f32, f32 *, f32, f32, f32, f32);
f32 mlAbsF(f32);
f32 time_getDelta(void);

void comusic_approachValue(f32 arg0, f32 *arg1, f32 *arg2, f32 arg3, f32 arg4, f32 arg5) {
    f32 diff;
    f32 dist;
    f32 step;

    diff = arg0 - *arg1;
    dist = mlAbsF(diff);
    if (dist > 0.001f) {
        step = comusic_stepTowardsDistance(diff, arg2, arg4, arg5, arg3, time_getDelta());
        if (dist < mlAbsF(step)) {
            *arg2 = 0.0f;
            *arg1 = arg0;
            return;
        }
        *arg1 += step;
        return;
    }
    *arg2 = 0.0f;
    *arg1 = arg0;
}

void camera_clearVector(f32 *v) {
    v[0] = v[1] = v[2] = 0.0f;
}

typedef struct {
    f32 unk0[5];
    f32 unk14[5];
    u8 pad28[6];
    s16 unk2E;
    u8 pad30[0x1C];
    f32 unk4C;
    f32 unk50;
    f32 unk54;
    f32 unk58;
} Struct_80115FB0_mem;

typedef struct {
    u8 pad0[4];
    Struct_80115FB0_mem *unk4;
} Struct_80115FB0;

void camera_resetState(Struct_80115FB0 *arg0) {
    camera_clearVector(arg0->unk4->unk0);
    camera_clearVector(arg0->unk4->unk14);
    arg0->unk4->unk4C = 0.0f;
    arg0->unk4->unk50 = arg0->unk4->unk54 = arg0->unk4->unk4C;
    arg0->unk4->unk2E = 0;
    arg0->unk4->unk58 = 1.0f;
}


void camera_updatePlayerOffset();

void camera_updatePosition(void *arg0) {
    camera_updatePlayerOffset();
    (*(s8 *)((s8 *)((*(void **)((s8 *)(arg0) + 4))) + 0x2C)) = 0;
}

void camera_setDistance(void *arg0, f32 arg1) {
    (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + 4))) + 4)) = arg1;
    (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + 4))) + 0x18)) = (f32) (arg1 * 0.5f);
    (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + 4))) + 0x40)) = arg1;
}

void func_8011607C(Struct_1EEF790 *obj, s32 arg1) {
    obj->unk4->unk2E = arg1;
}

extern void bacamera_getCharacterCoords(PlayerState *, void *);
extern s32 ml_getYawBetweenIfDistinct(void *, f32 *, void *);

void camera_turnTowards(PlayerState *arg0, f32 *arg1) {
    f32 sp1C[3];

    bacamera_getCharacterCoords(arg0, sp1C);
    if (ml_getYawBetweenIfDistinct(sp1C, arg1, &arg0->anim->speed_max) != 0) {
        *((u8 *) arg0->anim + 0x2C) = 1;
    }
}

void camera_setYawSpeed(PlayerState *self, f32 arg1)
{
  struct ba_anim_s *temp_v0_2;
  struct ba_anim_s *temp_v0;
  *((f32 *) (((s8 *) self->anim) + 0x20)) = arg1;
  temp_v0 = self->anim;
  *((f32 *) (((s8 *) temp_v0) + 0xC)) = (f32) (*((f32 *) (((s8 *) temp_v0) + 0x20)));
  *((u8 *) (((s8 *) self->anim) + 0x24)) = 1U;
 do { temp_v0_2 = self->anim; *((u8 *) (((s8 *) temp_v0_2) + 0x10)) = (u8) (*((u8 *) (((s8 *) temp_v0_2) + 0x24))); *((f32 *) (((s8 *) self->anim) + 0x44)) = arg1; *((u8 *) (((s8 *) self->anim) + 0x48)) = 1U; } while (0);
}

void vector_subtract2D(f32 *, f32 *, f32 *);
f32 func_800F22EC(f32 *);

// Moves arg1 towards arg0 on two axes, arg2 is the current speed.
void camera_approachPosition(f32 *arg0, f32 *arg1, f32 *arg2, f32 arg3, f32 arg4, f32 arg5) {
    f32 diff[2];
    f32 dist;
    f32 step;
    f32 scale;

    vector_subtract2D(diff, arg0, arg1);
    dist = func_800F22EC(diff);
    if (dist > 0.01f) {
        step = comusic_stepTowardsDistance(dist, arg2, arg4, arg5, arg3, time_getDelta());
        if (dist < step) {
            scale = 1.0f;
            *arg2 = 0.0f;
        } else {
            scale = step / dist;
        }
        arg1[0] += diff[0] * scale;
        arg1[1] += diff[1] * scale;
    } else {
        *arg2 = 0.0f;
    }
}

f32 ml_normalizeAngle_f(f32);
f32 ml_cosf(f32);

typedef struct {
    u8 pad0[0x28];
    f32 unk28;
    u8 unk2C;
    s16 unk2E;
    u8 pad30[0x4];
    f32 unk34;
    u8 pad38[0x4];
    f32 unk3C;
    f32 unk40;
    f32 unk44;
    u8 unk48;
    f32 unk4C;
    f32 unk50[2];
    f32 unk58;
} Struct_1EEF790_6218_4;

typedef struct {
    s32 unk0;
    Struct_1EEF790_6218_4 *unk4;
} Struct_1EEF790_6218;

s32 func_80110840(Struct_1EEF790_6218 *);
f32 character_getYawIdeal(s32);
f32 ml_sinf();

void camera_updatePlayerOffset(Struct_1EEF790_6218 *arg0, f32 *arg1) {
    f32 angle;
    f32 speed;
    f32 cosine;
    f32 sp30[3];

    if (arg0->unk4->unk2C) {
        angle = arg0->unk4->unk28;
    } else {
        angle = character_getYawIdeal(func_80110840(arg0));
    }
    angle = ml_normalizeAngle_f(arg1[1] - angle + 180.0f);
    if (arg0->unk4->unk2E) {
        if (arg0->unk4->unk48) {
            speed = arg0->unk4->unk44;
        } else {
            speed = arg0->unk4->unk40;
        }
    } else {
        speed = 0.0f;
    }
    comusic_approachValue(speed, &arg0->unk4->unk34, &arg0->unk4->unk3C, 20.0f, 40.0f, -10.0f);
    cosine = ml_cosf(angle);
    sp30[0] = -ml_sinf() * arg0->unk4->unk34;
    sp30[1] = arg0->unk4->unk34 * cosine;
    camera_approachPosition(sp30, arg0->unk4->unk50, &arg0->unk4->unk4C, 20.0f, 40.0f, -10.0f);
    arg1[0] += arg0->unk4->unk58 * (arg0->unk4->unk50[1] * 0.5f);
    arg1[1] += arg0->unk4->unk58 * arg0->unk4->unk50[0];
    arg0->unk4->unk48 = 0;
}

void func_801163A0(Struct_1EEF790 *obj, f32 arg1) {
    obj->unk4->unk58 = arg1;
}
