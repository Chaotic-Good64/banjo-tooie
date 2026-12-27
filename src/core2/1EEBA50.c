#include "core2/1EEBA50.h"

#define EBA50_30(self) (*(s32 **)((u8 *)(self) + 0x30))

// The 0x34-byte block at PlayerState+0x30 (size from func_80112160).
typedef struct {
    s32 unk0; // a mode/state number (6 is special, see bacamera_setFocusMode)
    f32 unk4[3];
    u8 pad10[8];
    f32 unk18[3];
    f32 unk24;
    f32 unk28[3];
} Struct_1EEBA50_30;
#define EBA50_S(self) (*(Struct_1EEBA50_30 **)((u8 *)(self) + 0x30))
s32 func_80110840();
f32 character_getPlayerBoundingSphere(s32, f32 *);
void character_getClimbBase_pos(s32, f32 *);

s32 func_80112160() 
{
    return 0x34;
}

f32 bacamera_getCharacterYawAndPosition(PlayerState *self, f32 *pos) {
    f32 yaw;
    f32 coords[3];
    s32 id;

    id = func_80110840(self);
    yaw = character_getPlayerBoundingSphere(id, pos);
    character_getCoords(id, coords);
    ml_vec3f_add(pos, coords);
    return yaw;
}

void func_801121B8(PlayerState* arg0, f32* arg1)
{
    bacamera_getCharacterYawAndPosition(arg0,arg1);
}

void bacamera_getCharacterPosition(PlayerState *self, f32 *pos) {
    character_getCoords(func_80110840(self), pos);
}

void bacamera_getClimbFocusTarget(PlayerState *self, f32 *pos) {
    f32 v[3];

    bacamera_getCharacterYawAndPosition(self, pos);
    character_getClimbBase_pos(func_80110840(self), v);
    pos[0] = v[0];
    pos[2] = v[2];
}

f32 ml_vec3f_distance(f32 a[3], f32 b[3]);
void ml_vec3f_assign_value(f32 dst[3], f32 x, f32 y, f32 z);
f32 ml_map_f(f32 value, f32 in_min, f32 in_max, f32 out_min, f32 out_max);
f32 ml_balancedNormalizeAngle_f(f32);
f32 character_getPitch(s32);
void ml_vec3f_set_length(f32 vec[3], f32 target_length);
void character_transformPoint(s32, f32[3], f32[3]);

void bacamera_offsetFocusByPitch(PlayerState *self, f32 *pos) {
    f32 sp44[3];
    f32 sp38[3];
    f32 sp34;
    f32 sp30;
    s32 pad;
    s32 sp28;
    f32 angle;

    sp28 = func_80110840(self);
    bacamera_getCharacterYawAndPosition(self, pos);
    bacamera_getPosition(self, sp38);
    sp34 = ml_vec3f_distance(sp38, pos);
    ml_vec3f_assign_value(sp44, 0.0f, 200.0f, 0.0f);
    character_transformPoint(sp28, sp44, sp44);
    sp30 = ml_map_f(sp34, 700.0f, 1500.0f, 100.0f, 200.0f);
    angle = ml_balancedNormalizeAngle_f(character_getPitch(sp28));
    if (angle < 0.0f) {
        sp30 *= ml_map_f(angle, -30.0f, -60.0f, 1.0f, 0.0f);
    }
    ml_vec3f_set_length(sp44, sp30);
    ml_vec3f_add(pos, sp44);
}

void bacamera_setFocusHorizontalPosition(PlayerState *self, f32 *pos) {
    bacamera_getCharacterYawAndPosition(self, pos);
    pos[0] = EBA50_S(self)->unk28[0];
    pos[2] = EBA50_S(self)->unk28[2];
}

void bacamera_resetFocus(PlayerState *self) {
    EBA50_S(self)->unk0 = 0;
    bacamera_setFocusMode(self, 1);
    ml_vec3f_clear(EBA50_S(self)->unk4);
}

void bacamera_getCharacterPosition(PlayerState *self, f32 *pos);
void bacamera_getClimbFocusTarget(PlayerState *self, f32 *pos);
void bacamera_offsetFocusByPitch(PlayerState *self, f32 *pos);
void bacamera_setFocusHorizontalPosition(PlayerState *self, f32 *pos);
s32 bacamera_getParentCamera(PlayerState *);
u8 camera_isForcedUpdate(s32);
void bacamera_approachTargetSplitHeight(PlayerState *, f32 *, f32 *, f32 *, f32 *);

void bacamera_updateFocus(PlayerState *self) {
    f32 pos[3];

    switch (EBA50_S(self)->unk0) {
    case 1:
    case 5:
        func_801121B8(self, pos);
        break;
    case 4:
        bacamera_getCharacterPosition(self, pos);
        break;
    case 3:
        bacamera_offsetFocusByPitch(self, pos);
        break;
    case 2:
        bacamera_getClimbFocusTarget(self, pos);
        break;
    case 6:
        bacamera_setFocusHorizontalPosition(self, pos);
        break;
    }
    if (camera_isForcedUpdate(bacamera_getParentCamera(self))) {
        ml_vec3f_copy(EBA50_S(self)->unk4, pos);
    } else {
        bacamera_approachTargetSplitHeight(self, pos, EBA50_S(self)->unk4, (f32 *)&EBA50_S(self)->pad10[0], (f32 *)&EBA50_S(self)->pad10[4]);
    }
}

void bacamera_setFocusMode(PlayerState *self, s32 state) {
    if (state == 6) {
        func_801121B8(self, EBA50_S(self)->unk28);
    }
    EBA50_S(self)->unk0 = state;
}

s32 bacamera_getFocusMode(void *self) {
    return *EBA50_30(self);
}

void bacamera_getFocusPosition(PlayerState *self, f32 *dst) {
    ml_vec3f_copy(dst, EBA50_S(self)->unk4);
}

f32 bacamera_getCharacterFocus(PlayerState* arg0, f32* arg1)
{
    return bacamera_getCharacterYawAndPosition(arg0,arg1);
}

void bacamera_setFocusTarget(PlayerState *self, f32 *src, f32 arg2) {
    ml_vec3f_copy(EBA50_S(self)->unk18, src);
    EBA50_S(self)->unk24 = arg2;
}
