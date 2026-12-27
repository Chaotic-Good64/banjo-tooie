#include "core2/1EEC090.h"

void bacamera_startTurn(Struct_1EEC090 *, f32, f32, s32, s32);
void bacamera_offsetYaw(Struct_1EEC090 *, f32, s32);
void ml_vec3f_copy_reversed(f32[3], f32[3]);

s32 func_80112E90() 
{
    return 0x80;
}

s32 bacamera_findClearPosition(PlayerState *arg0, f32 *arg1, f32 *arg2, f32 arg3, s32 arg4, s32 arg5) {
    f32 offset[3];
    f32 minDistance;
    f32 *angle;
    f32 hitNormal[3];
    f32 value;
    f32 position[3];
    Struct_1EEC090_Angles *list;

    minDistance = ml_max_f(150.0f, arg3 - 100.0f);
    switch (arg4) {
        case 1:
            list = &D_80124A40;
            break;
        case 2:
        case 3:
            list = &D_80124A48;
            break;
        case 0:
        default:
            list = &D_80124A38;
            minDistance = 150.0f;
            break;
    }
    for (angle = list->angles; angle < list->angles + list->count; angle++) {
        value = *angle;
        if (arg4 == 3) {
            value = -value;
        }
        ml_getScaledVec3f(offset, arg2, -arg3);
        ml_vec3f_rotate_yaw(offset, offset, value);
        ml_vec3f_sum(position, arg1, offset);
        collision_moveAlongSegment(arg1, position, hitNormal, arg5, 50.0f);
        collision_findSweepHit(arg1, position, 50.0f, hitNormal, 4, arg5);
        if (minDistance < ml_vec3f_distance(arg1, position)) {
            bacamera_setPosition((s32)arg0, position);
            bacamera_clearFollowVectors((s32)arg0);
            return TRUE;
        }
    }
    return FALSE;
}

f32 character_getBodyBounds(s32, f32[3]);

s32 bacamera_avoidCollision(Struct_1EEC090 *arg0, s32 arg1) {
    f32 sp84[3];
    f32 direction[3];
    f32 sp6C[3];
    f32 sp60[3];
    f32 sp54[3];
    f32 sp48[3];
    f32 offset[3];
    f32 sp30[3];
    f32 distance;
    f32 radius;

    radius = character_getBodyBounds(func_80110840((s32)arg0), sp60);
    bacamera_getPosition((s32)arg0, sp48);
    ml_getdiff_vec3f(sp6C, sp60, sp48);
    ml_vec3f_getNormalized(direction, sp6C);
    ml_vec3f_copy(sp54, sp60);
    distance = ml_vec3f_magnitude(sp6C);
    if (distance > 1500.0f) {
        ml_getScaledVec3f(sp6C, direction, 1500.0f);
        ml_vec3f_sum(sp54, sp48, sp6C);
    }
    switch (arg0->unk28->unk10) {
        case 0:
            ml_vec3f_clear(offset);
            break;
        case 1:
            ml_getScaledVec3f(offset, direction, radius);
            ml_vec3f_rotate_yaw(offset, offset, -90.0f);
            break;
        case 2:
            ml_getScaledVec3f(offset, direction, radius);
            ml_vec3f_rotate_yaw(offset, offset, 90.0f);
            break;
        case 3:
            ml_vec3f_assign_value(offset, 0.0f, radius, 0.0f);
            break;
        case 4:
            ml_vec3f_clear(offset);
            break;
    }
    ml_vec3f_sum(sp30, offset, sp54);
    if (collision_findLineHit(sp48, sp30, sp84, 0x860020)) {
        arg0->unk28->unk10++;
        if (arg0->unk28->unk10 >= 5) {
            arg0->unk28->unk10 = 0;
            return bacamera_findClearPosition((PlayerState *)arg0, sp60, direction, distance, arg1, 0x860020);
        }
    } else {
        arg0->unk28->unk10 = 0;
    }
    return FALSE;
}

s32 camera_isForcedUpdate(s32);
s32 bacamera_getParentCamera(s32);
void bacamera_setPosition(s32, f32 *);
void bacamera_adjustPositionForCollision(s32, f32 *, f32 *);
s32 bacamera_updateOffsetCollision(Struct_1EEC090 *arg0) {
    f32 sp34[3];
    f32 sp28[3];
    if (camera_isForcedUpdate(bacamera_getParentCamera((s32)arg0)) != 0) return 0;
    bacamera_getPosition((s32)arg0, sp28);
    ml_vec3f_copy(sp34, sp28);
    bacamera_adjustPositionForCollision((s32)arg0, (f32 *)arg0->unk28, sp28);
    bacamera_setPosition((s32)arg0, sp28);
    return ml_vec3f_is_equal(sp34, sp28) == 0;
}

s32 func_80110840(s32);

s32 collision_findLineHit(f32 *, f32 *, f32 *, s32);
s32 bacamera_isLineClear(s32 arg0, f32 *arg1) {
    s32 pad;
    f32 sp38[3];
    f32 sp2C[3];
    f32 sp20[3];
    ml_vec3f_copy(sp20, arg1);
    character_getBodyBounds(func_80110840(arg0), sp38);
    if (collision_findLineHit(sp38, sp20, sp2C, 0x860020) != 0) return 0;
    return 1;
}

s32 graphics_addProjectedPoint(s32);
void graphics_setProjectionTolerance(u8, f32);
void bacamera_initCollisionSamples(Struct_1EEC090 *arg0) {
    s32 var_s0;
    f32 scale = 10.0f;
    bacamera_getPosition((s32)arg0, (f32 *)arg0->unk28);
    *(s32 *)((u8 *)arg0->unk28 + 0x10) = 0;
    *((u8 *)arg0->unk28 + 0x14) = 0;
    for (var_s0 = 0; var_s0 != 4; var_s0++) {
        *((u8 *)arg0->unk28 + 0x34 + var_s0) = graphics_addProjectedPoint(1);
        graphics_setProjectionTolerance(*((u8 *)arg0->unk28 + 0x34 + var_s0), scale);
    }
}


typedef struct {
    u8 pad0[0x28];
    s32 unk28;
} Struct_1EEC090_arg0;

typedef struct {
    u8 pad0[0xC];
    s16 unkC;
    s16 unkE;
    u8 pad10[0x4];
    u8 unk14;
} Struct_1EEC090_temp_v0;

void bacamera_freeCollisionSamples(Struct_1EEC090_arg0 *arg0) {
    s32 var_s0;
    u8 temp_a0;

    var_s0 = 0;
    do {
        temp_a0 = (*(u8 *)((s8 *)((arg0->unk28 + var_s0)) + 0x34));
        if (temp_a0 != 0) {
            graphics_removeProjectedPoint(temp_a0);
            (*(s8 *)((s8 *)((arg0->unk28 + var_s0)) + 0x34)) = 0;
        }
        var_s0 += 1;
    } while (var_s0 != 4);
}

void bacamera_getPositionForUpdate(Struct_1EEC090 *obj) {
    bacamera_getPosition((s32)obj, (f32 *)obj->unk28);
}

s32 collision_moveAlongSegment(f32[3], f32[3], f32[3], s32, f32);

s32 bacamera_isPositionClear(f32 *arg0, f32 *arg1) {
    f32 sp2C[3];
    f32 sp20[3];

    ml_vec3f_copy(sp2C, arg1);
    if (collision_moveAlongSegment(arg0, sp2C, sp20, 0x820020, 50.0f) != 0) {
        return 0;
    }
    return 1;
}

s32 collision_findSphereHit(f32[3], f32, f32[3], s32);
f32 ml_vec3f_magnitude_sq(f32[3]);
void ml_vec3f_translate_scale(f32 *, f32 *, f32);

void bacamera_resolveSphereCollision(f32 *position, f32 radius) {
    f32 sp54[3];
    s32 pad;
    s32 i;

    for (i = 0; collision_findSphereHit(position, radius, sp54, 0x820020) && (i < 1); i++) {
        if (ml_vec3f_magnitude_sq(sp54) < 0.01f) {
            break;
        }
        ml_vec3f_translate_scale(position, sp54, 1.5f);
    }
}

void bacamera_slideAlongSurface(f32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4) {
    f32 sp34[3];
    f32 sp28[3];
    f32 sp1C[3];

    ml_getdiff_vec3f(&sp34, arg3, arg2);
    ml_getdiff_vec3f(&sp28, arg1, arg0);
    ml_getdiff_vec3f(&sp1C, &sp34, &sp28);
    ml_vec3f_translate_scale(arg3, arg4, -ml_vec3f_dot_product(arg4, &sp1C));
}

s32 collision_moveAlongSegment(f32[3], f32[3], f32[3], s32, f32);

void bacamera_moveAlongCollisionSegment(s32 arg0, s32 arg1, s32 arg2) {
    u8 pad_stack[8];
    s32 sp24;

    collision_moveAlongSegment(arg1, arg2, &sp24, 0x820020, 45.0f);
}


void collision_getTrianglePositions(s32 *);
void bacamera_resolveSphereCollision(f32 *, f32);
void bacamera_slideAlongSurface(f32 *, f32 *, f32 *, f32 *, f32 *);

void camera_setCollisionCache(Struct_1EEC090_View *, s32 *, s32, f32 *);

void bacamera_adjustPositionForCollision(s32 arg0, f32 *arg1, f32 *arg2) {
    f32 sp74[3];
    f32 sp68[3];
    f32 sp5C[3];
    Struct_1EEC090_Triangle *sp58;
    Struct_1EEC090_Triangle *sp54;
    s32 sp30[9];

    bacamera_resolveSphereCollision(arg1, 45.0f);
    if (ml_vec3f_distance_sq(arg1, arg2) < 0.0001f) {
        return;
    }
    ml_vec3f_copy(sp68, arg1);
    ml_vec3f_copy(sp5C, arg2);
    sp58 = (Struct_1EEC090_Triangle *)collision_moveAlongSegment(sp68, sp5C, sp74, 0x820020, 45.0f);
    if (sp58 == NULL) {
        sp54 = collision_findSweepHit(sp68, sp5C, 45.0f, sp74, 3, 0x820020);
    }
    if (sp58 != NULL || sp54 != NULL) {
        collision_getTrianglePositions(sp30);
        camera_setCollisionCache(camera_getCollisionCache(bacamera_getParentCamera(arg0)), sp30, (sp58 != NULL) ? sp58->unk8 : sp54->unk8, sp74);
        bacamera_slideAlongSurface(sp68, sp5C, arg1, arg2, sp74);
        collision_moveAlongSegment(arg1, arg2, sp74, 0x820020, 45.0f);
    }
}

s32 collision_findLineHit(f32 *, f32 *, f32 *, s32);
f32 func_80013A7C(f32);
s32 bacamera_getCollisionTurnAngle(f32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4) {
    f32 sp2C[3];
    f32 sp20[3];
    f32 dot;
    if (collision_findLineHit(arg1, arg3, sp2C, 0x860020) != 0) {
        ml_getdiff_vec3f(sp20, arg3, arg2);
        ml_vec3f_normalizeMagnitude(sp20);
        dot = ml_vec3f_dot_product(sp20, sp2C);
        if (dot < 0.0f) return 0;
        *arg4 = 90.0f - func_80013A7C(dot) + 5.0f;
        return 1;
    }
    return 0;
}

s32 bacamera_isCollisionStable(void *arg0) {
    Struct_1EEC090_temp_v0 *temp_v0;

    temp_v0 = (*(void **)((s8 *)(arg0) + 0x28));
    if (temp_v0->unk14 != 0) {
        return 0;
    }
    if (temp_v0->unkC >= 4) {
        temp_v0->unkE = (s16) (temp_v0->unkE + 1);
    } else {
        temp_v0->unkE = 0;
    }
    return (*(s16 *)((s8 *)((*(void **)((s8 *)(arg0) + 0x28))) + 0xE)) >= 5;
}

s32 bacamera_findClearPosition(PlayerState *, f32 *, f32 *, f32, s32, s32);
void bacamera_followCharacterFocus(PlayerState *arg0) {
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    f32 sp28[3];
    f32 distance;
    bacamera_getCharacterFocus(arg0, sp4C);
    bacamera_getPosition((s32)arg0, sp40);
    ml_getdiff_vec3f(sp34, sp4C, sp40);
    ml_vec3f_getNormalized(sp28, sp34);
    distance = ml_vec3f_magnitude(sp34);
    bacamera_findClearPosition(arg0, sp4C, sp28, distance, 0, 0x20020);
}

void bacamera_setCollisionTurnDisabled(Struct_1EEC090 *obj, s32 arg1) {
    obj->unk28->unk14 = arg1;
}

f32 bacamera_updateCollisionAvoidance(Struct_1EEC090 *arg0, s32 arg1, s32 arg2) {
    f32 sp94[3];
    f32 sp88[3];
    s32 sp84;
    f32 sp80;
    s32 sp7C;

    sp84 = func_80110840((s32)arg0);
    sp80 = 0.0f;
    sp7C = camera_getPointer(bacamera_getParentCamera((s32)arg0));
    if (!character_isNotUsingDrone(sp84) || arg0->unk28->unk14) {
        return 0.0f;
    }
    bacamera_getCharacterFocus((PlayerState *)arg0, sp94);
    ml_vec3f_copy_reversed((f32 *)sp7C, sp88);
    if (arg1) {
        s32 side;
        s32 count;
        s32 found;
        f32 angle;
        f32 turn;
        f32 rotation[2];
        f32 sp54[3];
        f32 sp48[3];

        count = 0;
        side = 0;
        found = FALSE;
        if (arg0->unk28->unk3C[1] >= 4) {
            count = 1;
            side = -1;
        }
        if (arg0->unk28->unk3C[3] >= 4) {
            count++;
            side++;
        }
        angle = 0.0f;
        if (count) {
            if (side == 0) {
                side = (arg0->unk28->unk18[3] < arg0->unk28->unk18[1]) ? 1 : -1;
            }
            if (side < 0) {
                if (bacamera_getCollisionTurnAngle((f32 *)arg0, sp94, sp88, arg0->unk28->unk4C[1], &angle)) {
                    found = TRUE;
                }
            } else {
                if (bacamera_getCollisionTurnAngle((f32 *)arg0, sp94, sp88, arg0->unk28->unk4C[3], &angle)) {
                    found = TRUE;
                }
            }
        }
        if (found) {
            ml_getdiff_vec3f(sp48, sp88, sp94);
            ml_getPitchYawFromVector(sp48, rotation);
            turn = ((side < 0) ? -1.0f : 1.0f) * angle;
            ml_vec3f_rotate_yaw(sp54, sp48, turn * 0.2f);
            ml_vec3f_add(sp54, sp94);
            if (bacamera_isPositionClear(sp88, sp54)) {
                bacamera_startTurn(arg0, ml_normalizeAngle_f(rotation[1] + turn), angle * 0.25f, 1, 1);
                arg0->unk28->unk7C = side;
            }
        } else if (arg0->unk28->unk7C) {
            bacamera_offsetYaw(arg0, arg0->unk28->unk7C * 2.5f, 1);
            arg0->unk28->unk7C = 0;
        }
    }
    if (arg2) {
        s32 side;
        s32 count;
        s32 found;
        f32 angle;

        count = 0;
        side = 0;
        found = FALSE;
        if (arg0->unk28->unk3C[2] >= 4) {
            count = 1;
            side = -1;
        }
        if (arg0->unk28->unk3C[0] >= 4) {
            count++;
            side++;
        }
        angle = 0.0f;
        if (count) {
            if (side == 0) {
                side = (arg0->unk28->unk18[0] < arg0->unk28->unk18[2]) ? 1 : -1;
            }
            if (side < 0) {
                if (bacamera_getCollisionTurnAngle((f32 *)arg0, sp94, sp88, arg0->unk28->unk4C[2], &angle)) {
                    found = TRUE;
                }
            } else {
                if (bacamera_getCollisionTurnAngle((f32 *)arg0, sp94, sp88, arg0->unk28->unk4C[0], &angle)) {
                    found = TRUE;
                }
            }
        }
        if (found) {
            sp80 = ml_clamp_abs_f(angle, 10.0f);
        }
    }
    return sp80;
}

s32 func_8001211C(void);
void ml_vec3f_copy_reversed(f32[3], f32[3]);

void bacamera_updateFocusVisibility(Struct_1EEC090 *arg0) {
    f32 direction[3];
    f32 spB0[3];
    f32 spA4[3];
    f32 center[3];
    f32 sp8C[3];
    f32 offset[3];
    f32 position[3];
    f32 radius;
    s32 i;
    s32 view;
    s32 player;
    s32 sp60;

    player = func_80110840((s32)arg0);
    view = camera_getPointer(bacamera_getParentCamera((s32)arg0));
    sp60 = gcbound_getViewport(player);
    radius = bacamera_getCharacterFocus((PlayerState *)arg0, spA4);
    ml_vec3f_copy_reversed((f32 *)view, sp8C);
    ml_getdiff_vec3f(spB0, spA4, sp8C);
    ml_vec3f_getNormalized(direction, spB0);
    ml_vec3f_copy(center, spA4);
    mlMtxSet(camera_getModelViewMatrix(view));
    for (i = 0; i < 4; i++) {
        switch (i) {
            case 0:
                ml_vec3f_assign_value(offset, 0.0f, -radius, 0.0f);
                break;
            case 1:
                ml_vec3f_assign_value(offset, radius, 0.0f, 0.0f);
                break;
            case 2:
                ml_vec3f_assign_value(offset, 0.0f, radius, 0.0f);
                break;
            case 3:
                ml_vec3f_assign_value(offset, -radius, 0.0f, 0.0f);
                break;
        }
        mlMtx_apply_vec3f(offset, offset);
        ml_vec3f_sum(position, offset, center);
        graphics_setProjectedPosition(arg0->unk28->unk34[i], position);
        arg0->unk28->unk38[i] = graphics_updatePointProjection(arg0->unk28->unk34[i], sp60, arg0->unk28->unk4C[i], 0);
        if (arg0->unk28->unk38[i] == 0) {
            if (arg0->unk28->unk18[i] == 0) {
                arg0->unk28->unk18[i] = func_8001211C();
            }
            arg0->unk28->unk3C[i]++;
        } else {
            arg0->unk28->unk18[i] = 0;
            arg0->unk28->unk3C[i] = arg0->unk28->unk18[i];
        }
    }
    for (i = arg0->unk28->unkC = 0; i < 4; i++) {
        if (arg0->unk28->unk3C[i] >= 4) {
            arg0->unk28->unkC++;
        }
    }
}
