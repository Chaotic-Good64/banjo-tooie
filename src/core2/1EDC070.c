#define MERGE_OWN_func_80102D4C
#define MERGE_OWN_func_80102924
#include "core2/1EDC070.h"

// Object with a position at 0x44 and two angles at 0x50/0x54 (fields used so far).
typedef struct {
    u8 pad0[0x44];
    f32 unk44;
    f32 unk48;
    f32 unk4C;
    f32 unk50;
    f32 unk54;
} Struct_1EDC070;

void actor_getRotation(Struct_1EDC070 *obj, f32 dst[3]) {
    dst[0] = obj->unk44;
    dst[1] = obj->unk48;
    dst[2] = obj->unk4C;
}

typedef struct {
    u8 pad0[0x44];
    f32 unk44;
    f32 unk48;
    f32 unk4C;
} Struct_1EDC070_func_8010279C_arg0;

typedef struct {
    u8 pad0[0x44];
    f32 unk44;
    u8 pad48[0x8];
    f32 unk50;
} Struct_1EDC070_func_80102C58_arg0;

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
} Struct_1EDC070_arg1;

void actor_setRotation(Struct_1EDC070_func_8010279C_arg0 *arg0, Struct_1EDC070_arg1 *arg1) {
    arg0->unk44 = ml_normalizeAngle_f(arg1->unk0);
    arg0->unk48 = ml_normalizeAngle_f(arg1->unk4);
    arg0->unk4C = ml_normalizeAngle_f(arg1->unk8);
}

extern f32 D_80135AA0;

f32 rand_f(void);
void func_80102424(Actor *, s32);
void actor_setIdealYaw(Struct_1EDC070 *, f32);
s32 mapModel_checkFloorCollision(f32[3], f32[3], f32[3], s32);
s32 ml_getSlopeRotation(f32 *, f32 *, f32, f32);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);

f32 *actor_getRenderRotation(Struct_1EDC070 *arg0) {
    if (((u32) (*(u32 *)((s8 *)(arg0) + 0x94)) >> 0x1F) != 0) {
        actor_getRotation(arg0, &D_80135AA0);
        D_80135AA0 = -D_80135AA0;
        return &D_80135AA0;
    }
    return &arg0->unk44;
}

s32 actor_turnToPosition(Actor *actor, f32 arg1, s32 arg2, f32 *pos) {
    actor_setIdealYaw(actor, func_80102D78(actor, pos));
    actor_turnToIdealYaw(actor, arg1);
    if (actor_isNearIdealYaw(actor, 10.0f)) {
        if (arg2 != -1) {
            func_80102424(actor, arg2);
        }
        return TRUE;
    }
    return FALSE;
}


void actor_turnToPositionWithEase(Actor *arg0, f32 *arg1, f32 arg2, f32 arg3, f32 arg4) {
    f32 temp_f0;

    arg0->unk54 = func_80102D78(arg0, arg1);
    temp_f0 = ml_easeAngle(arg0->rotation[1], arg0->unk54, arg2, arg3, arg4);
    arg0->rotation[1] = temp_f0;
    ml_absBalancedNormalizeAngle_diff_f(temp_f0, arg0->unk54);
}

void actor_setIdealYaw(Struct_1EDC070 *obj, f32 angle) {
    obj->unk54 = ml_normalizeAngle_f(angle);
}

void actor_setIdealPitch(Struct_1EDC070 *obj, f32 angle) {
    obj->unk50 = ml_normalizeAngle_f(angle);
}

void actor_setRandomIdealYaw(Struct_1EDC070 *obj, f32 yaw, f32 min, f32 max) {
    f32 offset;

    offset = (rand_f() - 0.5f) * (max - min) * 2.0f;
    actor_setIdealYaw(obj, ((offset >= 0.0f) ? min : -min) + (yaw + offset));
}

f32 actor_stepAngleToward(Actor *this, f32 arg1, f32 arg2, s32 arg3)
{
  f32 diff;
  if (arg2 == arg1)
  {
    return arg1;
  }
  diff = ml_balancedNormalizeAngle_f(arg2 - arg1);
  if (this->unk74_4 && ((diff >= 50.0f) || (diff < (-50.0f))))
  {
    return arg2;
  }
  diff = (diff > 0.0f) ? ((diff < arg3) ? (diff) : (arg3)) : (((-arg3) < diff) ? (diff) : (-arg3));
  arg2 = diff;
  diff = arg2 + arg1;
  return ml_normalizeAngle_f(diff);
}

f32 actor_stepAngleToward(Actor *, f32, f32, s32);

void actor_turnToIdealYaw(Actor *this, f32 arg1) {
    this->rotation[1] = actor_stepAngleToward(this, this->rotation[1], this->unk54, (s32) arg1);
}

void actor_turnToIdealPitch(Actor *this, f32 arg1) {
    this->rotation[0] = actor_stepAngleToward(this, this->rotation[0], this->unk50, (s32) arg1);
}

void actor_turnToIdealYawWithEase(Actor *arg0, f32 arg1, f32 arg2, f32 arg3) {
    arg0->rotation[1] = ml_easeAngle(arg0->rotation[1], arg0->unk54, arg1, arg2, arg3);
}

f32 time_getDelta();                                /* extern */

void func_80102BF8(Actor *arg0, f32 arg1, f32 arg2, f32 arg3) {
    f32 temp_f0;

    temp_f0 = time_getDelta();
    arg0->rotation[1] = ml_easeAngle(arg0->rotation[1], arg0->unk54, arg1, temp_f0 * arg2, temp_f0 * arg3);
}

void actor_turnToIdealPitchWithEase(Struct_1EDC070_func_80102C58_arg0 *arg0, f32 arg1, f32 arg2, f32 arg3) {
    arg0->unk44 = ml_easeAngle(arg0->unk44, arg0->unk50, arg1, arg2, arg3);
}

s32 actor_isAtIdealPitch(Struct_1EDC070 *obj) {
    return ml_isAngleWithin(obj->unk44, obj->unk50, 3.0f);
}

s32 actor_isAtIdealYaw(Struct_1EDC070 *obj) {
    return ml_isAngleWithin(obj->unk48, obj->unk54, 3.0f);
}

s32 actor_isNearIdealYaw(Actor* arg0, f32 arg1)
{
    return ml_isAngleWithin(arg0->rotation[1], arg0->unk54, arg1);
}

s32 actor_isYawWithinAngle(Struct_1EDC070 *obj, f32 arg1, f32 arg2) {
    return ml_isAngleWithin(obj->unk48, arg2, arg1);
}

s32 actor_isNearIdealPitch(Struct_1EDC070 *obj, f32 arg1) {
    return ml_isAngleWithin(obj->unk44, obj->unk50, arg1);
}

f32 func_80102D78(Actor *actor, f32 *pos) {
    return ml_getYawBetween(actor->position, pos);
}

s32 rand_percentChance(f32);

s32 actor_setRandomIdealYawAtInterval(Actor *actor, s32 arg1, s32 arg2, f32 chance, f32 min, f32 max) {
    if ((main_getFrameCountBits(((u32)*(u16 *)((u8 *)actor->marker + 0x12) >> 1) & arg1) == arg2) && (rand_percentChance(chance) != 0)) {
        actor_setRandomIdealYaw(actor, actor->rotation[1], min, max);
        return 1;
    }
    return 0;
}

// Put the actor on the ground and tilt it with the slope.
s32 actor_snapToGround(Actor *actor) {
    f32 from[3];
    f32 to[3];
    f32 normal[3];
    s32 result = FALSE;
    f32 rotation[3];

    ml_vec3f_copy(from, actor->position);
    ml_vec3f_copy(to, actor->position);
    from[1] += 50.0f;
    to[1] -= 50.0f;
    if (mapModel_checkFloorCollision(from, to, normal, actor->unk14)) {
        actor->position[1] = to[1];
        if (ml_getSlopeRotation(rotation, normal, actor->rotation[1], 1.0f)) {
            actor->rotation[0] = rotation[0];
            actor->rotation[2] = rotation[2];
            result = TRUE;
        }
    }
    return result;
}
