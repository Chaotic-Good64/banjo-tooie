#include "core2/1EE9AB0.h"

// Field layout seen in this file's helper functions (offsets only; real meaning still unknown).
typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10[3];
    u8 pad1C[8];
    f32 unk24[3];
    f32 unk30;
    f32 unk34;
    f32 unk38[3];
    f32 unk44[3];
    f32 unk50[3];
    f32 unk5C[3];
    f32 unk68[3];
    f32 unk74;
    f32 unk78;
    f32 unk7C;
    f32 unk80;
    f32 unk84;
    f32 unk88;
} Struct_1EE9AB0_34;

typedef struct {
    s32 unk0;
} Struct_1EE9AB0_5C;

typedef struct {
    u8 pad0[0x34];
    Struct_1EE9AB0_34 *unk34;
    u8 pad38[0x24];
    Struct_1EE9AB0_5C *unk5C;
    u8 pad60[4];
    s32 unk64;
    s32 unk68;
    s32 unk6C;
    u8 unk70;
    u8 unk71;
    u8 unk72;
    u8 pad73;
    f32 unk74[3];
    f32 unk80[3];
    f32 unk8C[3];
} Struct_1EE9AB0;

void bacamera_getPosition(Struct_1EE9AB0 *arg0, f32 *arg1);
f32 comusic_stepTowardsDistance(f32, f32 *, f32, f32, f32, f32);
u8 camera_isForcedUpdate(s32);
s32 bacamera_updateOffsetCollision(void *);
void bacamera_moveAlongCollisionSegment(Struct_1EE9AB0 *, f32 *, f32 *);
void bacamera_setPosition(Struct_1EE9AB0 *, f32 *);
s32 func_80110840();
s32 bacamera_getParentCamera(Struct_1EE9AB0 *);
void bacamera_getPositionOffset(Struct_1EE9AB0 *, f32 *);
void bacamera_initFollowSettings(Struct_1EE9AB0 *);
void bacamera_applySpringFollow(Struct_1EE9AB0 *, f32 *, f32 *);
void bacamera_savePreviousPosition(Struct_1EE9AB0 *);
void bacamera_setFollowTarget(Struct_1EE9AB0 *, f32 *);
void bacamera_resetPositionWhenCrossingTarget(Struct_1EE9AB0 *);
void bacamera_easeHeightToTarget(f32, f32 *, f32 *, f32, f32);

s32 func_80111340() 
{
    return 0x8C;
}

void bacamera_clearFollowVectors(Struct_1EE9AB0 *);
void func_80111590(Struct_1EE9AB0 *, f32, f32, f32, f32);
void bacamera_setSpringStrength(Struct_1EE9AB0 *, f32, f32);
void bacamera_setMoveSpeedLimits(Struct_1EE9AB0 *, f32, f32, f32);

void bacamera_initFollowSettings(Struct_1EE9AB0 *arg0) {
    bacamera_clearFollowVectors(arg0);
    func_80111590(arg0, 10.0f, 10.0f, 120.0f, 120.0f);
    bacamera_setSpringStrength(arg0, 1.4f, 14.0f);
    bacamera_setMoveSpeedLimits(arg0, 2000.0f, 4000.0f, -4000.0f);
}

void bacamera_clearFollowVectors(Struct_1EE9AB0 *arg0) {
    ml_vec3f_clear(arg0->unk34->unk10);
    ml_vec3f_clear(arg0->unk34->unk24);
    ml_vec3f_clear(arg0->unk34->unk38);
    ml_vec3f_clear(arg0->unk34->unk44);
}

typedef struct {
    u8 pad0[0x8];
    f32 unk8;
    f32 unkC;
} Struct_80111410_34;

typedef struct {
    u8 pad0[0x34];
    Struct_80111410_34 *unk34;
} Struct_80111410;

void bacamera_easeRotationToTarget(Struct_80111410 *arg0, f32 *arg1, f32 *arg2, f32 arg3) {
    f32 sp34[3];
    f32 dt;
    f32 length;
    f32 sp20[3];
    f32 scale;

    sp34[0] = ml_balancedNormalizeAngle_f(arg1[0] - arg2[0]);
    sp34[1] = ml_balancedNormalizeAngle_f(arg1[1] - arg2[1]);
    sp34[2] = ml_balancedNormalizeAngle_f(arg1[2] - arg2[2]);
    length = sqrtf(sp34[0] * sp34[0] + sp34[1] * sp34[1] + sp34[2] * sp34[2]);
    if (length != 0.0f) {
        dt = time_getDelta();
        scale = 1.0f / length;
        sp20[0] = sp34[0] * scale * (arg0->unk34->unk8 * dt);
        sp20[1] = sp34[1] * scale * (arg0->unk34->unkC * dt);
        sp20[2] = sp34[2] * scale * (arg3 * dt);
        sp20[0] = func_800F212C(sp20[0], sp34[0]);
        sp20[1] = func_800F212C(sp20[1], sp34[1]);
        sp20[2] = func_800F212C(sp20[2], sp34[2]);
        arg2[0] += sp20[0];
        arg2[1] += sp20[1];
        arg2[2] += sp20[2];
    }
}

void func_80111590(Struct_1EE9AB0 *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4) {
    arg0->unk34->unk0 = arg1;
    arg0->unk34->unk4 = arg2;
    arg0->unk34->unk8 = arg3;
    arg0->unk34->unkC = arg4;
}

// Where does the segment from arg2 to arg3 cross the plane (normal, distance)?
s32 bacamera_isSegmentCrossingPlane(f32 *normal, f32 distance, f32 *arg2, f32 *arg3, f32 *fraction) {
    f32 start;
    f32 end;

    start = ml_vec3f_dot_product(normal, arg2);
    end = ml_vec3f_dot_product(normal, arg3);
    if ((start < distance && distance < end) || (distance < start && end < distance)) {
        if (end != start) {
            *fraction = (distance - start) / (end - start);
            return TRUE;
        }
    }
    return FALSE;
}

void bacamera_integrateSpring(f32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 arg4, f32 arg5, f32 *arg6) {
    f32 force[3];
    f32 accel[3];
    f32 velocity[3];
    f32 newVelocity[3];
    f32 position[3];
    f32 newPosition[3];
    f32 step[3];
    s32 i;
    s32 count;
    f32 length;
    f32 acceleration;
    f32 dt;
    f32 side[3];
    f32 sideDistance;
    f32 forwardDistance;
    f32 forward[3];
    f32 up[3];
    s32 checkSide;
    s32 checkForward;
    f32 fraction;

    length = 0.0f;
    acceleration = 0.0f;
    checkSide = FALSE;
    checkForward = FALSE;
    dt = 0.0033333334f;
    if (ml_vec3f_distance(arg0, arg1) < 0.01f) {
        ml_vec3f_copy(arg1, arg0);
        ml_vec3f_clear(arg3);
    }
    if (ml_vec3f_distance(arg0, arg6) < 0.01f) {
        ml_getdiff_vec3f(forward, arg2, arg0);
        if (ml_vec3f_is_zero(forward)) {
            ml_vec3f_assign_value(forward, 1.0f, 0.0f, 0.0f);
        }
        ml_vec3f_assign_value(up, 0.0f, 1.0f, 0.0f);
        ml_vec3f_cross_product(side, forward, up);
        ml_vec3f_normalizeMagnitude(side);
        sideDistance = ml_vec3f_dot_product(side, arg0);
        ml_vec3f_normalizeMagnitude(forward);
        forwardDistance = ml_vec3f_dot_product(forward, arg0);
        checkSide = checkForward = TRUE;
    }
    count = time_getFrameCount() * 5;
    for (i = 0; i < count; i++) {
        ml_getdiff_vec3f(force, arg0, arg1);
        ml_vec3f_apply_scale(force, arg4);
        ml_getdiff_vec3f(accel, force, arg3);
        ml_vec3f_apply_scale(accel, arg5);
        ml_vec3f_copy(velocity, arg3);
        ml_vec3f_copy(newVelocity, velocity);
        ml_vec3f_translate_scale(newVelocity, accel, dt);
        ml_vec3f_copy(position, arg1);
        ml_vec3f_sum(step, velocity, newVelocity);
        ml_vec3f_apply_scale(step, 0.5f * dt);
        if (checkSide || checkForward) {
            ml_vec3f_sum(newPosition, position, step);
            if (checkSide && bacamera_isSegmentCrossingPlane(side, sideDistance, arg1, newPosition, &fraction)) {
                ml_vec3f_apply_scale(step, fraction);
                checkSide = FALSE;
                ml_vec3f_translate_scale(newVelocity, side, -ml_vec3f_dot_product(newVelocity, side));
            } else if (checkForward && bacamera_isSegmentCrossingPlane(forward, forwardDistance, arg1, newPosition, &fraction)) {
                ml_vec3f_apply_scale(step, fraction);
                checkForward = FALSE;
                ml_vec3f_translate_scale(newVelocity, forward, -ml_vec3f_dot_product(newVelocity, side));
            }
        }
        ml_vec3f_sum(newPosition, position, step);
        acceleration += ml_vec3f_distance(arg3, newVelocity) / count;
        ml_vec3f_copy(arg1, newPosition);
        ml_vec3f_copy(arg3, newVelocity);
        length += ml_vec3f_magnitude(step);
    }
    ml_vec3f_copy(arg6, arg0);
}

void bacamera_applySpringFollow(Struct_1EE9AB0 *arg0, f32 *arg1, f32 *arg2) {
    f32 sp2C[3];
    Struct_1EE9AB0_34 *data;
    bacamera_getCharacterFocus((PlayerState *)arg0, sp2C);
    data = arg0->unk34;
    bacamera_integrateSpring(arg1, arg2, sp2C, data->unk24, data->unk30, data->unk34, data->unk38);
}

void bacamera_savePreviousPosition(Struct_1EE9AB0 *arg0) {
    bacamera_getPosition(arg0, arg0->unk34->unk5C);
}

void bacamera_setFollowTarget(Struct_1EE9AB0 *arg0, f32 *arg1) {
    ml_vec3f_copy(arg0->unk34->unk68, arg1);
}

void bacamera_updateSpringFollow(Struct_1EE9AB0 *arg0, f32 *arg1) {
    f32 position[3];
    s32 temp_v0;

    temp_v0 = bacamera_getParentCamera(arg0);
    bacamera_getPosition(arg0, position);
    if (camera_isForcedUpdate(temp_v0)) {
        ml_vec3f_clear(arg0->unk34->unk24);
        bacamera_moveAlongCollisionSegment(arg0, position, arg1);
        bacamera_setPosition(arg0, arg1);
    } else {
        bacamera_savePreviousPosition(arg0);
        bacamera_setFollowTarget(arg0, arg1);
        bacamera_applySpringFollow(arg0, arg1, position);
        bacamera_setPosition(arg0, position);
    }
}

void bacamera_setSpringStrength(Struct_1EE9AB0 *arg0, f32 arg1, f32 arg2) {
    PlayerState *temp_v0;
    f32 var_f2;
    temp_v0 = character_getPlayerStateBounded(func_80110840(arg0));
    if (temp_v0 != NULL) {
        var_f2 = player_getSpeedModifier(temp_v0);
    } else {
        var_f2 = 1.0f;
    }
    arg0->unk34->unk30 = arg1 * var_f2;
    arg0->unk34->unk34 = arg2 * var_f2;
}

void bacamera_resetPositionWhenCrossingTarget(Struct_1EE9AB0 *arg0) {
    f32 sp34[3];
    f32 sp28[3];
    f32 temp_f2;

    bacamera_getPosition(arg0, arg0->unk34->unk50);
    ml_getdiff_vec3f(sp28, arg0->unk34->unk68, arg0->unk34->unk5C);
    ml_getdiff_vec3f(sp34, arg0->unk34->unk50, arg0->unk34->unk5C);
    ml_vec3f_normalizeMagnitude(sp28);
    ml_vec3f_normalizeMagnitude(sp34);
    temp_f2 = ml_vec3f_dot_product(sp28, sp34);
    if (temp_f2 < 0.0f || arg0->unk34->unk74 < 0.0f) {
        bacamera_setPosition(arg0, arg0->unk34->unk5C);
    }
    arg0->unk34->unk74 = temp_f2;
}

s32 bacamera_updateOffsetSpringFollow(Struct_1EE9AB0 *arg0, f32 *arg1) {
    f32 position[3];
    f32 offset[3];
    s32 temp_v0;

    temp_v0 = bacamera_getParentCamera(arg0);
    bacamera_getPosition(arg0, position);
    if (camera_isForcedUpdate(temp_v0)) {
        ml_vec3f_clear(arg0->unk34->unk24);
        bacamera_moveAlongCollisionSegment(arg0, position, arg1);
        bacamera_setPosition(arg0, arg1);
        return FALSE;
    }
    bacamera_savePreviousPosition(arg0);
    bacamera_setFollowTarget(arg0, arg1);
    bacamera_applySpringFollow(arg0, arg1, position);
    bacamera_getPositionOffset(arg0, offset);
    ml_vec3f_add(position, offset);
    bacamera_setPosition(arg0, position);
    if (bacamera_updateOffsetCollision(arg0)) {
        bacamera_resetPositionWhenCrossingTarget(arg0);
        return TRUE;
    }
    return FALSE;
}

void bacamera_approachPosition(Struct_1EE9AB0 *arg0, f32 *target, f32 *position, f32 *speed) {
    f32 diff[3];
    f32 distance;
    f32 step;

    ml_getdiff_vec3f(diff, target, position);
    distance = ml_vec3f_magnitude(diff);
    if (distance > 0.01f) {
        step = comusic_stepTowardsDistance(distance, speed, arg0->unk34->unk80, arg0->unk34->unk84, arg0->unk34->unk7C, time_getDelta());
        if (distance < step) {
            step = distance;
            *speed = 0.0f;
        }
        ml_vec3f_translate_scale(position, diff, step / distance);
    } else {
        *speed = 0.0f;
    }
}

void bacamera_easeHeightToTarget(f32 arg0, f32 *arg1, f32 *arg2, f32 arg3, f32 arg4)
{
  float new_var;
  f32 dt;
  f32 next;
  dt = time_getDelta();
  if (arg0 == (*arg1))
  {
    *arg2 = 0.0f;
  }
  else
  {
    new_var = (((0, (arg0 - (*arg1)) * arg3)) - (*arg2)) * arg4;
    *arg2 += new_var * dt;
    next = (*arg1) + ((*arg2) * dt);
    if (arg0 < (*arg1))
    {
      if (next < arg0)
      {
        next = arg0;
        *arg2 = 0.0f;
      }
    }
    else
      if (arg0 < next)
    {
      next = arg0;
      *arg2 = 0.0f;
    }
    *arg1 = next;
  }
}

void bacamera_approachTargetSplitHeight(Struct_1EE9AB0 *arg0, f32 *target, f32 *position, f32 *speed, f32 *ySpeed) {
    f32 y;

    y = position[1];
    bacamera_approachPosition(arg0, target, position, speed);
    position[1] = y;
    bacamera_easeHeightToTarget(target[1], &position[1], ySpeed, arg0->unk34->unk30, arg0->unk34->unk34);
}

s32 bacamera_updateOffsetApproach(Struct_1EE9AB0 *arg0, f32 *arg1) {
    f32 position[3];
    f32 offset[3];
    s32 temp_v0;

    temp_v0 = bacamera_getParentCamera(arg0);
    bacamera_getPosition(arg0, position);
    if (camera_isForcedUpdate(temp_v0)) {
        arg0->unk34->unk78 = 0.0f;
        bacamera_moveAlongCollisionSegment(arg0, position, arg1);
        bacamera_setPosition(arg0, arg1);
        return FALSE;
    }
    bacamera_savePreviousPosition(arg0);
    bacamera_setFollowTarget(arg0, arg1);
    bacamera_approachTargetSplitHeight(arg0, arg1, position, &arg0->unk34->unk78, &arg0->unk34->unk88);
    bacamera_getPositionOffset(arg0, offset);
    ml_vec3f_add(position, offset);
    bacamera_setPosition(arg0, position);
    if (bacamera_updateOffsetCollision(arg0)) {
        bacamera_resetPositionWhenCrossingTarget(arg0);
        return TRUE;
    }
    return FALSE;
}

void bacamera_setMoveSpeedLimits(Struct_1EE9AB0 *arg0, f32 arg1, f32 arg2, f32 arg3) {
    PlayerState *temp_v0;
    f32 var_f2;
    temp_v0 = character_getPlayerStateBounded(func_80110840(arg0));
    if (temp_v0 != NULL) {
        var_f2 = player_getSpeedModifier(temp_v0);
    } else {
        var_f2 = 1.0f;
    }
    arg0->unk34->unk7C = arg1 * var_f2;
    arg0->unk34->unk80 = arg2 * var_f2;
    arg0->unk34->unk84 = arg3 * var_f2;
}
