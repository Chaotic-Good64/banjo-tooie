#include "core2/1EEC090.h"

s32 func_801127A0() 
{
    return 0x24;
}

void func_801127A8(PlayerState* arg0, f32* arg1)
{
    bacamera_getCharacterFocus(arg0, arg1);
}

f32 comusic_stepTowardsDistance(f32, f32 *, f32, f32, f32, f32);

void bacamera_updateYaw(f32 arg0, f32 *arg1, f32 *arg2, f32 arg3, f32 arg4) {
    f32 sp2C;
    f32 sp28;
    f32 sp24;

    sp2C = ml_balancedNormalizeAngle_diff_f(arg0, *arg1);
    sp28 = mlAbsF(sp2C);
    if (sp28 > 0.1f) {
        sp24 = comusic_stepTowardsDistance(sp2C, arg2, 1000.0f, -560.0f, 75.0f, time_getDelta());
        if (sp28 < mlAbsF(sp24) && *arg2 * sp2C > 0.0f) {
            sp24 = sp2C;
            *arg2 = 0.0f;
        }
        *arg1 = ml_normalizeAngle_f(*arg1 + sp24);
    } else {
        *arg2 = 0.0f;
        *arg1 = arg0;
    }
}

void bacamera_updateYawSpeed(f32 arg0, f32* arg1, f32* arg2, f32 arg3, f32 arg4, f32 arg5) {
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

void camera_setYawSpeed(PlayerState *self, f32);

typedef struct {
    u8 pad0[0xC];
    s16 unkC;
    s16 unkE;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
} Struct_1EEC090_2A84;

void bacamera_setRotationLimits(Struct_1EEC090 *, s32, f32, f32);

void bacamera_updateTargetRotation(Struct_1EEC090 *arg0) {
    s32 sp6C;
    f32 sp68;
    f32 sp64;
    f32 sp58[3];
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp38[2];
    s32 sp34;

    if (arg0->unk60->unkC != 0) {
        sp6C = 5;
        ((Struct_1EEC090_2A84 *) arg0->unk60)->unk1C += time_getDelta();
        func_801127A8(arg0, sp58);
        bacamera_getPosition(arg0, sp40);
        ml_getdiff_vec3f(sp4C, sp40, sp58);
        ml_getPitchYawFromVector(sp4C, sp38);
        if (((Struct_1EEC090_2A84 *) arg0->unk60)->unk20 < ((Struct_1EEC090_2A84 *) arg0->unk60)->unk1C) {
            sp38[1] = arg0->unk60->unk10;
        }
        sp34 = mlAbsF(arg0->unk60->unk10 - sp38[1]) < 1.0f;
        sp68 = arg0->unk60->unk14;
        sp64 = arg0->unk60->unk10;
        if (arg0->unk60->unkC == 1) {
            bacamera_updateYaw(arg0->unk60->unk10, &arg0->unk60->unk14, &((Struct_1EEC090_2A84 *) arg0->unk60)->unk18, 50.0f, 3.0f);
            camera_setYawSpeed(arg0, 0.0f);
        } else {
            bacamera_updateYawSpeed(arg0->unk60->unk10, &arg0->unk60->unk14, &((Struct_1EEC090_2A84 *) arg0->unk60)->unk18, 800.0f, 160.0f, 100.0f);
            camera_setYawSpeed(arg0, 0.0f);
        }
        if (sp34) {
            arg0->unk60->unkC = 0;
            arg0->unk60->unkE = 0;
        }
    } else {
        sp6C = 0;
        sp64 = 0.0f;
        sp68 = 0.0f;
    }
    bacamera_setRotationLimits(arg0, sp6C, sp68, sp64);
}

f32 ml_clampAngle_f(f32, f32, f32);

f32 bacamera_clampRotation(Struct_1EEC090 *obj, f32 arg1) {
    Struct_1EEC090_60 *p = obj->unk60;

    switch (p->unk8) {
        case 1:
        case 2:
        case 5:
            arg1 = ml_clampAngle_f(arg1, p->unk0, p->unk4);
            break;
        case 3:
            if (ml_balancedNormalizeAngle_diff_f(arg1, p->unk0) < 0.0f) {
                arg1 = obj->unk60->unk0;
            }
            break;
        case 4:
            if (ml_balancedNormalizeAngle_diff_f(arg1, p->unk0) > 0.0f) {
                arg1 = obj->unk60->unk0;
            }
            break;
    }
    return arg1;
}

void bacamera_setRotationLimits(Struct_1EEC090 *obj, s32 arg1, f32 arg2, f32 arg3) {
    obj->unk60->unk8 = arg1;
    obj->unk60->unk0 = arg2;
    obj->unk60->unk4 = arg3;
}

void bacamera_updateYawToFocus(Struct_1EEC090 *arg0) {
    f32 sp34[3];
    f32 sp28[3];
    f32 sp1C[3];
    bacamera_getPosition((s32)arg0, sp34);
    func_801127A8((PlayerState *)arg0, sp1C);
    ml_getdiff_vec3f(sp28, sp34, sp1C);
    ml_getYawFromVector(sp28, &arg0->unk60->unk14);
    arg0->unk60->unk18 = 0.0f;
}

void bacamera_startTurn(Struct_1EEC090 *obj, f32 arg1, f32 arg2, s32 arg3, s32 arg4) {
    Struct_1EEC090_60 *p = obj->unk60;

    if (arg4 >= p->unkE) {
        if (arg3 != p->unkC) {
            bacamera_updateYawToFocus(obj);
            p = obj->unk60;
        }
        p->unk10 = arg1;
        obj->unk60->unk1C = 0.0f;
        p = obj->unk60;
        obj->unk60->unk20 = (mlAbsF(ml_balancedNormalizeAngle_diff_f(p->unk10, p->unk14)) * 1.2f) / arg2;
        obj->unk60->unkC = arg3;
        obj->unk60->unkE = arg4;
    }
}

void bacamera_offsetYaw(Struct_1EEC090 *obj, f32 arg1, s32 arg2) {
    Struct_1EEC090_60 *p = obj->unk60;

    if (p->unkC != 0 && arg2 == p->unkE) {
        p->unk10 = p->unk14 + arg1;
    }
}

s16 bacamera_getTurnMode(Struct_1EEC090 *obj) {
    return obj->unk60->unkC;
}
