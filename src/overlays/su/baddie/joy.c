#include "common.h"

typedef struct {
    u8 pad0[0x64];
    u32 unk64_30 : 2;
    u32 unk64_29 : 1;
    u32 unk64_27 : 2;
    u32 unk64_0 : 27;
} Struct_joy_1;

typedef struct {
    u8 pad0[0x48];
    f32 unk48;
    u8 pad4C[8];
    f32 unk54;
    u8 pad58[0xC];
    s32 unk64;
} Struct_baddie_joy_arg0;

void rumble_playEven(s32, f32, f32);
s32 controller_getStickAngle(u32, s32);
f32 coords_getYaw();
f32 ml_normalizeAngle_f(f32);
void controller_getStick(s32, ...);
f32 sqrtf(f32);
f32 func_80013B70(f32, f32, f32);
f32 ml_min_f(f32, f32);

s32 subaddiejoy_getCameraRelativeYaw(u8 *arg0, s32 arg1)
{
  s32 temp_v0;
  s32 sp1C;
  temp_v0 = controller_getStickAngle(((u32) ((*((s32 *) (((s8 *) arg0) + 0x64))) * 8)) >> 0x1E, 0);
  if (temp_v0 == (-1))
  {
    temp_v0 = arg1;
  }
  else
  {
    sp1C = temp_v0;
    temp_v0 = (temp_v0 + ((s32) coords_getYaw())) + 0x5A;
  }
  return (s32) ml_normalizeAngle_f((f32) temp_v0);
}

s32 subaddiejoy_isZPressed(Struct_joy_1 *arg0) {
    s32 sp1C[3];

    controller_getSideButtons(arg0->unk64_27, sp1C);
    return sp1C[0] == 1;
}

s32 subaddiejoy_getStickYaw(u8 *arg0, s32 arg1, s32 arg2)
{
  s32 sp1C;
  sp1C = controller_getStickAngle(((u32) ((*((s32 *) (((s8 *) arg0) + 0x64))) * 8)) >> 0x1E, arg2);
 if (sp1C == (-1)) { sp1C = arg1; } else { sp1C = sp1C; sp1C = (((s32) coords_getYaw()) + sp1C) + 0x5A;
  }
  return (s32) ml_normalizeAngle_f((f32) sp1C);
}

f32 subaddiejoy_updateStickYaw(Struct_baddie_joy_arg0 *actor) {
    f32 stick[2];
    f32 magnitude;
    f32 rotation;
    f32 angle;

    controller_getStick((u32)(actor->unk64 * 8) >> 30, stick);
    magnitude = sqrtf(stick[0] * stick[0] + stick[1] * stick[1]);
    if (magnitude != 0.0f) {
        angle = func_80013B70(stick[1], stick[0], magnitude);
        rotation = coords_getYaw();
        angle = ml_normalizeAngle_f(rotation + angle + 90.0f);
        actor->unk54 = angle;
        magnitude = ml_min_f(1.0f, magnitude);
    }
    return magnitude;
}

s32 subaddiejoy_isActionHeld(u8 *arg0) {
    s32 side[3];
    s32 pad[2];
    s32 face[4];
    u32 index = (u32)(*(s32 *)(arg0 + 0x64) * 8) >> 30;
    controller_getSideButtons(index, side);
    if (side[0] != 0) {
        return 1;
    }
    index = (u32)(*(s32 *)(arg0 + 0x64) * 8) >> 30;
    controller_getFaceButtons(index, face);
    if (face[0] != 0 || face[1] != 0) {
        return 1;
    }
    return 0;
}

s32 subaddiejoy_isActionPressed(u8 *arg0) {
    s32 side[3];
    s32 pad[2];
    s32 face[4];
    u32 index = (u32)(*(s32 *)(arg0 + 0x64) * 8) >> 30;
    controller_getSideButtons(index, side);
    if (side[0] == 1) {
        return 1;
    }
    index = (u32)(*(s32 *)(arg0 + 0x64) * 8) >> 30;
    controller_getFaceButtons(index, face);
    if (face[0] == 1 || face[1] == 1) {
        return 1;
    }
    return 0;
}

void subaddiejoy_getButtonFrames(Struct_baddie_joy_arg0 *arg0) {
    controller_getButtonFrames((u32) (arg0->unk64 * 8) >> 0x1E);
}

void subaddiejoy_getSideButtonFrames(Struct_baddie_joy_arg0 *arg0) {
    controller_getSideButtonFrames((u32) (arg0->unk64 * 8) >> 0x1E);
}

void subaddiejoy_getStickInput(Struct_baddie_joy_arg0 *arg0) {
    controller_getStick((u32) (arg0->unk64 * 8) >> 0x1E);
}

f32 subaddiejoy_updateStickMovement(Struct_baddie_joy_arg0 *actor, f32 *outAngle, s32 flags) {
    f32 stick[2];
    f32 magnitude;
    f32 angle;
    f32 rotation;
    f32 direction;

    controller_getStick((u32)(actor->unk64 * 8) >> 30, stick);
    magnitude = sqrtf(stick[0] * stick[0] + stick[1] * stick[1]);
    if (magnitude != 0.0f) {
        direction = func_80013B70(stick[1], stick[0], magnitude);
        rotation = coords_getYaw();
        angle = ml_normalizeAngle_f(rotation + direction + 90.0f);
        magnitude = ml_min_f(1.0f, magnitude);
        if (flags & 1) {
            *outAngle = angle;
        }
    } else if (flags & 2) {
        *outAngle = actor->unk48;
    }
    return magnitude;
}

void subaddiejoy_playRumble(Struct_joy_1 *actor, f32 arg1, f32 arg2) {
    if (actor->unk64_29) {
        rumble_playEven(actor->unk64_27, arg1, arg2);
    }
}
