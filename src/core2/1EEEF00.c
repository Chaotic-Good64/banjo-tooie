#include "core2/1EEEF00.h"

typedef struct {
    f32 min;
    f32 max;
    f32 unk8;
    s32 unkC;
    u8 unk10;
    u8 hasMin;
    u8 hasMax;
    u8 pad13[1];
    f32 unk14;
    f32 unk18;
    u8 unk1C;
    u8 unk1D;
    u8 pad1E[2];
    f32 unk20; // target yaw
    f32 unk24; // current yaw
    f32 unk28; // yaw speed
    f32 unk2C;
    f32 unk30;
} Struct_1EEEF00_3C;

typedef struct {
    u8 pad0[0x3C];
    Struct_1EEEF00_3C *unk3C;
} Struct_1EEEF00;

s32 func_80110840(Struct_1EEEF00 *);
void bacamera_getCharacterCoords(Struct_1EEEF00 *, f32 *);
void bacamera_getPosition(Struct_1EEEF00 *, f32 *);
s32 character_isStable(s32);
void character_getFloorNormal(s32, f32 *);
void ml_vec3f_subtract(f32 dst[3], f32 src[3]);
f32 ml_vec3f_dot_product(f32 a[3], f32 b[3]);
f32 func_80013A7C(f32);
f32 func_80013B7C(f32, f32);
void ml_getdiff_vec3f(f32 dst[3], f32 a[3], f32 b[3]);
void ml_getPitchYawFromVector(f32 *, f32 *);
s32 ml_getPitchFromVector(f32 *, f32 *);
void camera_setYawSpeed(Struct_1EEEF00 *, f32);

s32 func_80115610() 
{
    return 0x38;
}

void bacamera_updateYawLimits(Struct_1EEEF00 *obj, f32 yaw, f32 offset) {
    f32 normal[3];
    f32 diff[3];
    f32 angle;
    s32 pad;
    s32 character;
    s32 pad2;
    f32 pos[3];

    character = func_80110840(obj);
    if (character_isStable(character)) {
        character_getFloorNormal(character, normal);
        if (normal[1] > 0.6f) {
            bacamera_getCharacterCoords(obj, diff);
            bacamera_getPosition(obj, pos);
            ml_vec3f_subtract(diff, pos);
            ml_vec3f_normalizeMagnitude(diff);
            angle = func_80013A7C(ml_vec3f_dot_product(diff, normal));
            angle = ml_balancedNormalizeAngle_diff_f(90.0f, angle);
            angle = ml_balancedNormalizeAngle_f(yaw + angle + offset);
            if (obj->unk3C->hasMin) {
                if (angle > obj->unk3C->min) {
                    obj->unk3C->min = angle;
                }
            } else {
                obj->unk3C->min = angle;
                obj->unk3C->hasMin = TRUE;
            }
            if (obj->unk3C->hasMax && obj->unk3C->min > obj->unk3C->max) {
                obj->unk3C->max = obj->unk3C->min;
            }
        }
    }
}

f32 bacamera_clampYaw(Struct_1EEEF00 *obj, f32 yaw) {
    Struct_1EEEF00_3C *temp;
    s32 pad;
    f32 min;
    f32 max;

    if (obj->unk3C->unk10 && !obj->unk3C->unk1C) {
        temp = obj->unk3C;
        bacamera_updateYawLimits(obj, yaw, temp->unk8);
    }
    min = obj->unk3C->min;
    max = obj->unk3C->max;
    if (obj->unk3C->hasMin && ml_balancedNormalizeAngle_diff_f(yaw, min) < 0.0f) {
        yaw = min;
    }
    if (obj->unk3C->hasMax && ml_balancedNormalizeAngle_diff_f(max, yaw) < 0.0f) {
        yaw = max;
    }
    return yaw;
}

void bacamera_setYawLimits(Struct_1EEEF00 *obj, f32 min, f32 max) {
    obj->unk3C->min = min;
    obj->unk3C->max = max;
    obj->unk3C->hasMin = TRUE;
    obj->unk3C->hasMax = TRUE;
}

void bacamera_setYawLimitMode(Struct_1EEEF00 *obj, s32 arg1) {
    obj->unk3C->unkC = arg1;
}

void bacamera_setYawLimitTrackingDisabled(Struct_1EEEF00 *obj, s32 arg1) {
    obj->unk3C->unk1C = arg1;
}

void bacamera_setYawLimitTracking(Struct_1EEEF00 *obj, f32 arg1) {
    if (arg1 == 0.0f) {
        obj->unk3C->unk10 = FALSE;
    } else {
        obj->unk3C->unk10 = TRUE;
    }
    obj->unk3C->unk8 = arg1;
}

void bacamera_setTargetYawBounds(Struct_1EEEF00 *obj, f32 arg1, f32 arg2) {
    obj->unk3C->unk14 = arg1;
    obj->unk3C->unk18 = arg2;
}

void func_801158CC(Struct_1EEEF00 *obj, f32 *dst)
{
    bacamera_getCharacterFocus(obj, dst);
}

void bacamera_updateRotationSpeed(f32 arg0, f32* arg1, f32* arg2, f32 arg3, f32 arg4, f32 arg5) {
    f32 phi_f0;
    f32 sp38;
    s32 pad34;
    f32 sp30;
    f32 sp2C;

    if (arg0 == *arg1) {
        *arg2 = 0.0f;
        return;
    }
    sp30 = time_getDelta();
    sp38 = ml_balancedNormalizeAngle_diff_f(arg0, *arg1);
    if (mlAbsF(sp38) < arg5) {
        *arg2 = ml_mapRangeAbs_f(sp38, 0.0f, arg5, 10.0f, arg4);
    }
    else {
        phi_f0 = arg3 * sp30;
        if (sp38 < 0.0f) {
            phi_f0 = -phi_f0;
        }
        *arg2 += phi_f0;
        if (*arg2 < 0.0f) {
            if (*arg2 < -arg4) {
                *arg2 = -arg4;
            }
        }
        else if (arg4 < *arg2) {
            *arg2 = arg4;
        }
    }
    sp2C = *arg2 * sp30;
    if ((mlAbsF(sp2C) > mlAbsF(sp38)) && ((sp2C * sp38) > 0.0f)) {
        *arg2 = 0.0f;
        *arg1 = arg0;
        sp2C = 0.0f;
    }
    *arg1 = ml_normalizeAngle_f(*arg1 + sp2C);
}

void bacamera_updateRotation(Struct_1EEEF00 *obj) {
    f32 target[3];
    f32 diff[3];
    f32 pos[3];
    f32 rotation[2];
    s32 done;

    obj->unk3C->hasMin = obj->unk3C->hasMax = FALSE;
    switch (obj->unk3C->unkC) {
    case 1:
        bacamera_setYawLimits(obj, obj->unk3C->unk14, obj->unk3C->unk18);
        break;
    case 2:
        bacamera_setYawLimits(obj, -80.0f, 80.0f);
        break;
    }
    if (obj->unk3C->unk1D) {
        obj->unk3C->unk2C += time_getDelta();
        func_801158CC(obj, target);
        bacamera_getPosition(obj, pos);
        ml_getdiff_vec3f(diff, pos, target);
        ml_getPitchYawFromVector(diff, rotation);
        if (obj->unk3C->unk2C > obj->unk3C->unk30) {
            rotation[0] = obj->unk3C->unk20;
        }
        done = mlAbsF(obj->unk3C->unk20 - rotation[0]) < 1.0f;
        bacamera_setYawLimits(obj, obj->unk3C->unk24, obj->unk3C->unk20);
        bacamera_updateRotationSpeed(obj->unk3C->unk20, &obj->unk3C->unk24, &obj->unk3C->unk28, 800.0f, 160.0f, 100.0f);
        camera_setYawSpeed(obj, 0.0f);
        if (done) {
            obj->unk3C->unk1D = FALSE;
        }
    }
}

void bacamera_setMinYaw(Struct_1EEEF00 *obj, f32 min) {
    if (!obj->unk3C->hasMin || !(min < obj->unk3C->min)) {
        if (obj->unk3C->hasMax && min > obj->unk3C->max) {
            min = obj->unk3C->max;
        }
        obj->unk3C->min = min;
        obj->unk3C->hasMin = TRUE;
    }
}

void bacamera_setMaxYaw(Struct_1EEEF00 *obj, f32 max) {
    if (!obj->unk3C->hasMax || !(max > obj->unk3C->max)) {
        if (obj->unk3C->hasMin && max < obj->unk3C->min) {
            max = obj->unk3C->min;
        }
        obj->unk3C->max = max;
        obj->unk3C->hasMax = TRUE;
    }
}

void func_80115D08(Struct_1EEEF00 *obj, f32 x, f32 y, f32 z, f32 range) {
    f32 angle;
    f32 min;
    f32 max;

    angle = func_80013B7C(z, y);
    if (range >= 0.0f) {
        min = angle;
        max = angle + range;
    } else {
        min = angle + range;
        max = angle - range;
    }
    bacamera_setTargetYawBounds(obj, ml_normalizeAngle_f(min), ml_normalizeAngle_f(max));
}

void bacamera_updateRotationTarget(Struct_1EEEF00 *obj) {
    f32 pos[3];
    f32 diff[3];
    f32 target[3];

    bacamera_getPosition(obj, pos);
    func_801158CC(obj, target);
    ml_getdiff_vec3f(diff, pos, target);
    ml_getPitchFromVector(diff, &obj->unk3C->unk24);
    obj->unk3C->unk28 = 0.0f;
}

void bacamera_startRotation(Struct_1EEEF00 *obj, f32 yaw, f32 speed) {
    if (!obj->unk3C->unk1D) {
        bacamera_updateRotationTarget(obj);
    }
    obj->unk3C->unk20 = yaw;
    obj->unk3C->unk2C = 0.0f;
    obj->unk3C->unk30 = mlAbsF(ml_balancedNormalizeAngle_diff_f(obj->unk3C->unk20, obj->unk3C->unk24)) * 1.2f / speed;
    obj->unk3C->unk1D = TRUE;
}

f32 bacamera_getTargetMaxYaw(Struct_1EEEF00 *obj) {
    return obj->unk3C->unk18;
}
