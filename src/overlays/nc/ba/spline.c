#include "common.h"
#include "nc/ba/spline.h"

typedef struct {
    s32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC[3];
    f32 unk18;
    f32 unk1C[3];
    s32 unk28;
    u8 unk2C;
    u8 unk2D;
    u8 unk2E;
    u8 unk2F;
} Struct_ncbaspline_002C;

typedef struct {
    u8 pad0[0x44];
    Struct_ncbaspline_002C *unk44;
} Struct_ncbaspline_actor;

typedef struct {
    u8 pad0[8];
    f32 unk8;
} Struct_ncbaspline_17C;

typedef struct {
    u8 pad0[0x44];
    Struct_ncbaspline_17C *unk44;
} Struct_ncbaspline_arg0;

typedef struct {
    u8 pad0[0x44];
    Struct_ncbaspline_002C *unk44;
} Struct_ncbaspline_4_arg0;

typedef struct {
    u8 pad0[0x28];
    s32 unk28;
} Struct_ba_spline_temp_v0;

typedef struct {
    u8 pad0[0x8];
    u16 unk8;
} Struct_ba_spline_arg1;


f32 spline_advanceProgress(s32, f32, f32);
f32 spline_getTargetDistance(s32, f32, f32, s32);
f32 mlAbsF(f32);
s32 func_80110840();
s32 character_getMoveCategory(s32);
s32 ncbaspline_getNodeOffset(s32);
void bacamera_getCharacterCoords(void *, f32 *);
void ml_vec3f_to_vec3i(s32 *, f32 *);
Prop *_gccubesearch_findByActorIdNearPosition(s32, s32 *);
void _nodeprop_getPosition(Prop *, f32 *);
s32 _gspropctrl_entrypoint_13(Prop *);
s32 bacamera_getState(void *);
s32 _glsplinefind_getIndexAtPosition(f32 *);
f32 collision_findClearScale(s32, f32, f32 *, s32);
s32 bacamera_setState(void *, s32);
void character_startSplineCamera(s32, s32);
void ml_vec3f_copy(f32 *, f32 *);
void ml_vec3f_clear(f32 *);
void bacamera_setSpringStrength(s32, f32, f32);
f32 spline_findProgressAtPosition(s32, f32 *);
void spline_getPointAtProgress(s32, f32, f32 *);
void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
void ml_vec3f_set_length(f32 *, f32);
void ml_vec3f_sum(f32 *, f32 *, f32 *);
void ml_getClosestPointOnLine(f32 *, f32 *, f32 *, f32 *);
f32 ml_vec3f_distance(f32 *, f32 *);
f32 ml_map_f(f32 value, f32 in_min, f32 in_max, f32 out_min, f32 out_max);
f32 time_getDelta(void);
void ml_vec3f_apply_scale(f32 vec[3], f32 scale);
void bacamera_getPosition(void *, f32 *);
void bacamera_setPosition(void *, f32 *);
void bacamera_setRotation(void *, f32 *);
void bacamera_getLookRotation(void *, f32 *, f32 *);

s32 ncbaspline_getSpline(u8 *arg0);
void ncbaspline_clearState(Actor *arg0);
void ncbaspline_getCameraFocusPosition(s32 arg0, s32 arg1);
f32 ncbaspline_getDistanceToTarget(Struct_ncbaspline_arg0 *arg0, s32 arg1, f32 *arg2, f32 *arg3);
s32 ncbaspline_advanceTowardTarget(Struct_ncbaspline_4_arg0 *arg0, f32 *arg1);
void ncbaspline_start(Struct_ncbaspline_4_arg0 *arg0, s32 arg1);

s32 ncbaspline_getStructSize() 
{
    return 0x30;
}

s32 ncbaspline_getSpline(u8 *arg0) {
    return spline_get(**(s32 **)(arg0 + 0x44));
}

void ncbaspline_clearState(Actor *arg0) {
    Struct_ncbaspline_actor *actor = (Struct_ncbaspline_actor *)arg0;
    actor->unk44->unk0 = -1;
    actor->unk44->unk4 = 0.0f;
    actor->unk44->unk8 = 0.0f;
    actor->unk44->unk28 = 0;
    actor->unk44->unk2C = 0;
    actor->unk44->unk2F = 0;
    actor->unk44->unk2E = actor->unk44->unk2F;
    ml_vec3f_clear(actor->unk44->unkC);
    ml_vec3f_clear(actor->unk44->unk1C);
    actor->unk44->unk18 = 0.0f;
}

void ncbaspline_resetState(Actor *arg0) {
    ncbaspline_clearState(arg0);
}

void ncbaspline_init(s32 arg0) {
    bacamera_setFocusMode(arg0, 1);
    bacamera_setSpringStrength(arg0, 3.0f, 8.0f);
}

void ncbaspline_end(Actor *arg0) {
    ncbaspline_clearState(arg0);
}

void ncbaspline_getCameraFocusPosition(s32 arg0, s32 arg1) {
    s32 sp1C;

    sp1C = bacamera_getFocusMode();
    bacamera_setFocusMode(arg0, 1);
    bacamera_getFocusPosition(arg0, arg1);
    bacamera_setFocusMode(arg0, sp1C);
}

f32 ncbaspline_getDistanceToTarget(Struct_ncbaspline_arg0 *arg0, s32 arg1, f32 *arg2, f32 *arg3) {
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    f32 sp28[3];
    f32 sp24;

    sp24 = spline_findProgressAtPosition(arg1, arg2);
    if (sp24 == 0.0f || sp24 == 1.0f) {
        spline_getPointAtProgress(arg1, sp24, sp40);
        if (sp24 == 0.0f) {
            spline_getPointAtProgress(arg1, sp24 + 0.001f, sp34);
        } else {
            spline_getPointAtProgress(arg1, sp24 - 0.001f, sp34);
        }
        ml_getdiff_vec3f(sp28, sp34, sp40);
        ml_vec3f_set_length(sp28, 400.0f);
        ml_vec3f_sum(sp34, sp28, sp40);
        ml_getClosestPointOnLine(sp4C, sp40, sp34, arg2);
        return ml_vec3f_distance(sp4C, arg3);
    } else {
        spline_getPointAtProgress(arg1, sp24, sp4C);
        if (sp24 < arg0->unk44->unk8) {
            return spline_getTargetDistance(arg1, sp24, arg0->unk44->unk8, 0xF);
        } else {
            return spline_getTargetDistance(arg1, arg0->unk44->unk8, sp24, 0xF);
        }
    }
}

s32 ncbaspline_advanceTowardTarget(Struct_ncbaspline_4_arg0 *arg0, f32 *arg1) {
    f32 ahead[3];
    f32 behind[3];
    f32 target[3];
    f32 aheadDistance;
    f32 behindDistance;
    f32 aheadProgress;
    f32 behindProgress;
    f32 speed;
    f32 direction;
    f32 distance;
    s32 spline;

    spline = ncbaspline_getSpline((u8 *) arg0);
    ncbaspline_getCameraFocusPosition((s32) arg0, (s32) target);
    distance = ncbaspline_getDistanceToTarget((Struct_ncbaspline_arg0 *) arg0, spline, target, arg1);
    aheadProgress = spline_advanceProgress(spline, arg0->unk44->unk8, 1000.0f);
    behindProgress = spline_advanceProgress(spline, arg0->unk44->unk8, -1000.0f);
    spline_getPointAtProgress(spline, aheadProgress, ahead);
    spline_getPointAtProgress(spline, behindProgress, behind);
    aheadDistance = ml_vec3f_distance(target, ahead);
    behindDistance = ml_vec3f_distance(target, behind);
    speed = 0.0f;
    if (mlAbsF(aheadDistance - behindDistance) > 3.0f) {
        direction = (aheadDistance < behindDistance) ? 1.0f : -1.0f;
        if (distance > 550.0f) {
            speed = ml_map_f(distance, 550.0f, 650.0f, 0, 1500.0f) * direction;
        } else if (distance < 500.0f) {
            speed = ml_map_f(distance, 400.0f, 500.0f, 1500.0f, 0.0f) * -direction;
        }
        if (mlAbsF(arg0->unk44->unk4) < mlAbsF(speed)) {
            arg0->unk44->unk4 += (speed - arg0->unk44->unk4) * 0.08f;
        } else {
            arg0->unk44->unk4 = speed;
        }
        arg0->unk44->unk8 = spline_advanceProgress(spline, arg0->unk44->unk8, arg0->unk44->unk4);
        if ((speed > 0.0f && arg0->unk44->unk8 == 1.0f && !arg0->unk44->unk2F) || (speed < 0.0f && arg0->unk44->unk8 == 0.0f && !arg0->unk44->unk2E)) {
            return 0;
        }
    } else {
        return 1;
    }
    if (speed != 0) {
        return 1;
    }
    return 2;
}

void ncbaspline_update(Struct_ncbaspline_4_arg0 *arg0) {
    f32 sp5C[3];
    f32 sp50[3];
    f32 sp4C;
    f32 sp40[3];
    f32 sp34[3];

    if (arg0->unk44->unk0 != -1) {
        if (arg0->unk44->unk2C == 1) {
            arg0->unk44->unk2C = 2;
        }
        bacamera_getPosition(arg0, sp40);
        if (arg0->unk44->unk28 == -1 || !ncbaspline_advanceTowardTarget(arg0, sp40)) {
            arg0->unk44->unk28 = 0;
        } else {
            spline_getPointAtProgress(ncbaspline_getSpline((u8 *)arg0), arg0->unk44->unk8, sp40);
            if (arg0->unk44->unk18 < 1.0f) {
                sp4C = ml_map_f(arg0->unk44->unk18, 0.5f, 1.0f, 0.05f, 0.01f);
                arg0->unk44->unk18 += 30.0f * time_getDelta() * sp4C;
                if (arg0->unk44->unk18 < 1.0f) {
                    ml_getdiff_vec3f(sp50, sp40, arg0->unk44->unkC);
                    ml_vec3f_apply_scale(sp50, arg0->unk44->unk18);
                    ml_vec3f_sum(sp40, arg0->unk44->unkC, sp50);
                }
            }
            bacamera_setPosition(arg0, sp40);
            bacamera_getFocusPosition(arg0, sp5C);
            bacamera_getLookRotation(arg0, sp34, sp5C);
            bacamera_setRotation(arg0, sp34);
        }
    }
}

void ncbaspline_stop(void *arg0, s32 arg1, s32 arg2) {
    Struct_ba_spline_temp_v0 *temp_v0;

    temp_v0 = (*(void **)((s8 *)(arg0) + 0x44));
    if (temp_v0->unk28 != 0) {
        temp_v0->unk28 = -1;
    }
}

void ncbaspline_startFromTrigger(s32 arg0, Struct_ba_spline_arg1 *arg1, s32 arg2) {
    ncbaspline_start(arg0, ncbaspline_getTriggerOffset(arg1->unk8));
}

void ncbaspline_start(Struct_ncbaspline_4_arg0 *arg0, s32 arg1) {
    f32 position[3];
    s32 cell[3];
    f32 cameraPosition[3];
    s32 node;
    s32 pad;
    Prop *prop;

    if (character_getMoveCategory(func_80110840(arg0)) == 4) {
        return;
    }
    node = ncbaspline_getNodeOffset(arg1);
    if (node == arg0->unk44->unk28) {
        return;
    }
    if (arg0->unk44->unk28 != -1) {
        bacamera_getCharacterCoords(arg0, position);
        ml_vec3f_to_vec3i(cell, position);
        prop = _gccubesearch_findByActorIdNearPosition(node, cell);
        if (prop != NULL) {
            _nodeprop_getPosition(prop, position);
            switch (_gspropctrl_entrypoint_13(prop)) {
                default:
                    arg0->unk44->unk2E = 0;
                    arg0->unk44->unk2F = 0;
                    break;
                case 1:
                    arg0->unk44->unk2E = 1;
                    arg0->unk44->unk2F = 0;
                    break;
                case 2:
                    arg0->unk44->unk2E = 0;
                    arg0->unk44->unk2F = 1;
                    break;
                case 3:
                    arg0->unk44->unk2E = 1;
                    arg0->unk44->unk2F = 1;
                    break;
            }
            arg0->unk44->unk2D = bacamera_getState(arg0);
            bacamera_getPosition(arg0, cameraPosition);
            ml_vec3f_copy(arg0->unk44->unkC, cameraPosition);
            arg0->unk44->unk18 = 0.0f;
            arg0->unk44->unk28 = node;
            arg0->unk44->unk0 = _glsplinefind_getIndexAtPosition(position);
            arg0->unk44->unk8 = spline_findProgressAtPosition(ncbaspline_getSpline((u8 *) arg0), cameraPosition);
            arg0->unk44->unk8 = collision_findClearScale(ncbaspline_getSpline((u8 *) arg0), arg0->unk44->unk8, cameraPosition, 0x20020);
            arg0->unk44->unk2C = 1;
            spline_getPointAtProgress(ncbaspline_getSpline((u8 *) arg0), arg0->unk44->unk8, arg0->unk44->unk1C);
            if (ncbaspline_advanceTowardTarget(arg0, arg0->unk44->unk1C) == 1) {
                bacamera_setState(arg0, 0xE);
                character_startSplineCamera(func_80110840(arg0), 1);
            } else {
                arg0->unk44->unk28 = 0;
            }
        }
    }
}

s32 ncbaspline_isFinished(u8 *arg0) {
    return *(s32 *)(*(u8 **)(arg0 + 0x44) + 0x28) < 1;
}
