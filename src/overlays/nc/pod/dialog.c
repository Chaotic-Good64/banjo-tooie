#include "nc/pod.h"
#include "ca/dbfunc.h"
#include "pl/camera.h"
#include "core2/1ECB0F0.h"

typedef struct {
    f32 unk0[2][4];
    f32 unk20[2];
    f32 unk28[2][3];
    f32 unk40[2][3];
    f32 unk58[10][3];
    f32 unkD0[10][3];
    f32 unk148[3];
    f32 unk154;
    f32 unk158[3];
    f32 unk164[3];
    f32 unk170[3];
    f32 unk17C[3];
    f32 unk188[10][3];
    f32 unk200[3];
    f32 unk20C;
    u8 unk210;
    s8 unk211;
    u8 unk212;
    u8 unk213;
    u8 unk214;
    u8 unk215;
    u8 unk216;
    u8 unk217;
    u8 unk218;
} NcPodDialog;

extern f32 D_80802A40_ncpoddialog[8][3];

s32 func_8009055C(s32, s32);
s32 mapModel_moveToCollision(f32 *, f32 *, f32 *, s32, f32);
void vec4f_negate(f32 *, f32 *);
void vec4f_toMatrix(f32 *, f32 *);
void ml_vec3f_rotate_roll(f32 *, f32 *, f32);
s32 ml_getLineCircleHitsXZ(f32 *, f32 *, f32 *, f32, f32 *);
int ml_vec3f_is_within_range(f32 *, f32 *, f32);
void _mlspline_evaluateCubicPoints(f32, s32, f32 (*)[3], f32 *);
void _mlspline_evaluateCubicTangent(f32, s32, f32 *, volatile f32 *);
f32 _mlspline_advanceByDistance(s32, f32 (*)[3], f32, f32, f32, void *);

void ncpoddialog_updateView(NcPodDialog *arg0, s32 arg1);
void ncpoddialog_fitToViewport(NcPodDialog *arg0, f32 *arg1, f32 *arg2);
void ncpoddialog_updatePath(NcPodDialog *arg0);
s32 ncpoddialog_isPathClear(NcPodDialog *arg0);
s32 ncpoddialog_isTransitionPathClear(NcPodDialog *arg0);
s32 ncpoddialog_updateTransition(NcPodDialog *arg0, s32 arg1);
void ncpoddialog_updateEndpoints(NcPodDialog *arg0, s32 arg1);
s32 ncpoddialog_matchesState(s32 arg0, s32 arg1, s32 arg2);

void ncpoddialog_getAnchorPosition(NcPodDialog *arg0, s32 arg1, f32 *arg2) {
    f32 *v;
    NcPodDialog **p = &arg0;

    ml_vec3f_copy(arg2, (*p)->unk28[arg1]);
    v = (*p)->unk0[arg1];
    arg2[1] += v[3];
    arg2[1] += 0.5f * (v[0] - v[3]);
}

void ncpoddialog_updateViewSide(NcPodDialog *arg0) {
    f32 temp_f0;
    f32 var_f2;

    temp_f0 = ml_balancedNormalizeAngle_diff_f(ml_getYawBetween(arg0->unk28[0], arg0->unk28[1]), arg0->unk40[0][1]);
    var_f2 = temp_f0;
    if ((temp_f0 < -90.0f) || (temp_f0 > 90.0f)) {
        var_f2 = -temp_f0;
    }
    if (var_f2 > 0.0f) {
        arg0->unk214 = 1;
        return;
    }
    arg0->unk214 = 0;
}

s32 ncpoddialog_projectPoint(f32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3, s32 *arg4) {
    f32 spD4[3];
    f32 temp_f2;
    f32 temp_f0;
    f32 spBC[4];
    f32 spAC[4];
    f32 sp6C[16];
    f32 sp68;
    f32 sp28[16];

    sp68 = 1.0f / func_800139F8(20.0f);
    ml_quat_fromEulerYXZ(spBC, arg3);
    vec4f_toMatrix(spBC, sp6C);
    vec4f_negate(spAC, spBC);
    vec4f_toMatrix(spAC, sp28);
    ml_getdiff_vec3f(spD4, arg0, arg2);
    ml_transformPoint((MtxF *) sp28, spD4, spD4);
    temp_f0 = (arg4[3] - arg4[1]) * sp68 * 0.5f;
    temp_f2 = 1.0f / spD4[2];
    arg1[0] = (arg4[2] - arg4[0]) * 0.5f - spD4[0] * temp_f0 * temp_f2;
    arg1[1] = (arg4[3] - arg4[1]) * 0.5f + spD4[1] * temp_f0 * temp_f2;
    arg1[0] += arg4[0];
    arg1[1] += arg4[1];
    if (spD4[2] > 0.0f || arg1[0] < arg4[0] || arg1[0] > arg4[0] || arg1[1] < arg4[1] || arg1[1] > arg4[3]) {
        return FALSE;
    }
    return TRUE;
}

s32 ncpoddialog_update(NcPodDialog *arg0, s32 arg1, s32 arg2) {
    s32 sp2C;
    s32 temp_v0;

    arg0->unk210 = arg2;
    if (arg0->unk210 == 2) {
        if (!arg0->unk215) {
            ncpoddialog_updateViewSide(arg0);
        }
        arg0->unk154 = 0;
        switch (arg0->unk213) {
            case 1:
                arg0->unk20C = 1.0f;
                break;
            case 0:
            case 2:
                arg0->unk20C = 0.0f;
                break;
        }
        ncpoddialog_updateView(arg0, arg1);
        if (arg0->unk211 != 0 && arg0->unk211 != 1) {
            ncpoddialog_fitToViewport(arg0, arg0->unk58[9], arg0->unkD0[9]);
        }
        ncpoddialog_updatePath(arg0);
        sp2C = ncpoddialog_isPathClear(arg0);
        temp_v0 = ncpoddialog_isTransitionPathClear(arg0);
        if (arg0->unk211 != 9) {
            if (arg0->unk212 && arg0->unk211 == 8 && !sp2C) {
                if (_ncpod_entrypoint_5(arg1, camera_getPod(arg1), 0xAC, arg0->unk211, arg0) != 5) {
                    temp_v0 = _ncpod_entrypoint_5(arg1, camera_getPod(arg1), 0x58, arg0->unk211, NULL);
                    if (temp_v0 == 4) {
                        return temp_v0;
                    }
                    arg0->unk212 = 0;
                    ncpoddialog_update(arg0, arg1, 1);
                } else {
                    arg0->unk211 = 9;
                    arg0->unk212 = 1;
                    ncpoddialog_update(arg0, arg1, 2);
                }
            } else {
                switch (arg0->unk213) {
                    case 0:
                    case 2:
                        if (!temp_v0) {
                            arg0->unk213 = 1;
                            ncpoddialog_update(arg0, arg1, 2);
                            break;
                        }
                    case 1:
                        if (!sp2C) {
                            if (arg0->unk211 != 2 && arg0->unk211 != 6) {
                                arg0->unk211 = 8;
                            } else {
                                arg0->unk211 = 4;
                            }
                            arg0->unk212 = 1;
                            ncpoddialog_update(arg0, arg1, 2);
                        } else {
                            ml_vec3f_copy(arg0->unk200, arg0->unk188[9]);
                        }
                        break;
                }
            }
        }
    }
    return 3;
}

s32 ncpoddialog_updateScreenBounds(f32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4, s32 arg5, s32 *arg6, s32 *arg7) {
    f32 sp30[2];
    s32 ret = 0;

    ncpoddialog_projectPoint(arg0, sp30, arg3, arg4, arg7);
    if (*arg6 == 0) {
        arg1[0] = sp30[0];
        arg1[1] = sp30[1];
        arg2[0] = sp30[0];
        arg2[1] = sp30[1];
        *arg6 = 1;
        ret = 2;
    } else {
        if (sp30[0] < arg1[0]) {
            arg1[0] = sp30[0];
            ret = 1;
        }
        if (arg2[0] < sp30[0]) {
            arg2[0] = sp30[0];
            ret = 1;
        }
        if (sp30[1] < arg1[1]) {
            arg1[1] = sp30[1];
            ret = 1;
        }
        if (arg2[1] < sp30[1]) {
            arg2[1] = sp30[1];
            ret = 1;
        }
    }
    return ret;
}

s32 ncpoddialog_hasSecondSubject(NcPodDialog *arg0) {
    switch (arg0->unk211) {
        case 2:
        case 4:
        case 5:
        case 6:
        case 8:
        case 9:
            return TRUE;
        case 3:
        case 7:
        default:
            return FALSE;
    }
}

s32 ncpoddialog_hasFirstSubject(NcPodDialog *arg0) {
    switch (arg0->unk211) {
        case 2:
        case 3:
        case 4:
        case 6:
        case 8:
        case 9:
            return TRUE;
        case 5:
        case 7:
        default:
            return FALSE;
    }
}

void ncpoddialog_getScreenBounds(NcPodDialog *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4, s32 arg5, s32 *arg6) {
    f32 spBC[3];
    f32 spB0[3];
    s32 i;
    s32 j;
    s32 k;
    s32 spA0;
    f32 sp94[3];
    f32 sp88[3];
    f32 sp7C[3];
    f32 sp70[3];

    spA0 = 0;
    if (ncpoddialog_hasFirstSubject(arg0)) {
        sp94[1] = (arg0->unk0[0][0] - arg0->unk0[0][3]) * 0.5f;
        sp94[0] = arg0->unk0[0][1] * 0.5f;
        sp94[2] = arg0->unk0[0][2] * 0.5f;
        spBC[0] = 0.0f;
        spBC[1] = arg0->unk0[0][3] + sp94[1];
        spBC[2] = 0.0f;
        ml_rotateOffsetByRotation(spBC, arg0->unk40[0], spBC[0], spBC[1], spBC[2]);
        ml_vec3f_add(spBC, arg0->unk28[0]);
        for (i = -1; i < 2; i += 2) {
            for (j = -1; j < 2; j += 2) {
                for (k = -1; k < 2; k += 2) {
                    ml_rotateOffsetByRotation(spB0, arg0->unk40[0], sp94[0] * i, sp94[1] * j, sp94[2] * k);
                    ml_vec3f_add(spB0, spBC);
                    ncpoddialog_updateScreenBounds(spB0, arg1, arg2, arg3, arg4, arg5, &spA0, arg6);
                }
            }
        }
    }
    if (ncpoddialog_hasSecondSubject(arg0)) {
        sp70[1] = (arg0->unk0[1][0] - arg0->unk0[1][3]) * 0.5f;
        sp70[0] = arg0->unk0[1][1] * 0.5f;
        sp70[2] = arg0->unk0[1][2] * 0.5f;
        spBC[0] = 0.0f;
        spBC[1] = arg0->unk0[1][3] + sp70[1];
        spBC[2] = 0.0f;
        ml_vec3f_copy(sp88, arg0->unk40[1]);
        sp88[0] = 0.0f;
        ml_rotateOffsetByRotation(spBC, sp88, spBC[0], spBC[1], spBC[2]);
        ml_vec3f_copy(sp7C, arg0->unk28[1]);
        ml_vec3f_add(spBC, sp7C);
        for (i = -1; i < 2; i += 2) {
            for (j = -1; j < 2; j += 2) {
                for (k = -1; k < 2; k += 2) {
                    ml_rotateOffsetByRotation(spB0, sp88, sp70[0] * i, sp70[1] * j, sp70[2] * k);
                    ml_vec3f_add(spB0, spBC);
                    ncpoddialog_updateScreenBounds(spB0, arg1, arg2, arg3, arg4, arg5, &spA0, arg6);
                }
            }
        }
    }
}

void ncpoddialog_addRotatedOffset(f32 *arg0, f32 *arg1, f32 arg2, f32 arg3, f32 arg4) {
    f32 sp24[3];

    ml_vec3f_assign_value(sp24, arg2, arg3, arg4);
    ml_vec3f_rotate_roll(sp24, sp24, arg1[2]);
    ml_vec3f_rotate_pitch(sp24, sp24, arg1[0]);
    ml_vec3f_rotate_yaw(sp24, sp24, arg1[1]);
    ml_vec3f_add(arg0, sp24);
}

s32 ncpoddialog_getScreenPosition(NcPodDialog *arg0, f32 *arg1, f32 *arg2, s32 *arg3, s32 arg4, f32 *arg5, f32 *arg6) {
    f32 sp48[2];
    f32 sp40[2];

    ncpoddialog_addRotatedOffset(arg1, arg2, D_80802A40_ncpoddialog[arg4][0], D_80802A40_ncpoddialog[arg4][1], D_80802A40_ncpoddialog[arg4][2]);
    ncpoddialog_getScreenBounds(arg0, sp48, sp40, arg1, arg2, 0, arg3);
    arg6[0] = sp48[0] - sp40[0];
    arg6[1] = sp48[1] - sp40[1];
    arg5[0] = sp40[0] + arg6[0] * 0.5f;
    arg5[1] = sp40[1] + arg6[1] * 0.5f;
    switch (arg4) {
        case 5:
        case 6:
            if (sp40[0] < arg3[0] + 20 || sp40[0] > arg3[2] - 20 || sp40[1] < arg3[1] + 20 || sp40[1] > arg3[3] - 20) {
                return FALSE;
            }
            if (sp48[0] < arg3[0] + 20 || sp48[0] > arg3[2] - 20 || sp48[1] < arg3[1] + 20 || sp48[1] > arg3[3] - 20) {
                return FALSE;
            }
            break;
    }
    return TRUE;
}

void ncpoddialog_fitToViewport(NcPodDialog *arg0, f32 *arg1, f32 *arg2) {
    f32 sp78[2];
    f32 sp70[2];
    s32 sp60[4];
    s32 i = 0;
    s32 x;
    s32 y;

    map_getViewportRect(0, &sp60[0], &sp60[1], &sp60[2], &sp60[3]);
    sp60[1] = 0x1C;
    sp60[3] = 0xC8;
    x = sp60[0] + sp60[2] * 0.5f;
    y = (0xC8 - 0x1C) * 0.5f + 0x1C;
    ncpoddialog_getScreenPosition(arg0, arg1, arg2, sp60, 0, sp70, sp78);
    if (arg0->unk211 != 8 && arg0->unk211 != 9) {
        while (x < sp70[0] && i < 10) {
            i++;
            ncpoddialog_getScreenPosition(arg0, arg1, arg2, sp60, 1, sp70, sp78);
        }
        i = 0;
        while (x > sp70[0] && i < 10) {
            i++;
            ncpoddialog_getScreenPosition(arg0, arg1, arg2, sp60, 2, sp70, sp78);
        }
        i = 0;
        while (y > sp70[1] && i < 10) {
            i++;
            ncpoddialog_getScreenPosition(arg0, arg1, arg2, sp60, 3, sp70, sp78);
        }
        i = 0;
        while (y < sp70[1] && i < 10) {
            i++;
            ncpoddialog_getScreenPosition(arg0, arg1, arg2, sp60, 4, sp70, sp78);
        }
        i = 0;
    }
    if (!arg0->unk217) {
        while (ncpoddialog_getScreenPosition(arg0, arg1, arg2, sp60, 5, sp70, sp78) && i < 10) {
            i++;
        }
        i = 0;
    }
    while (!ncpoddialog_getScreenPosition(arg0, arg1, arg2, sp60, 6, sp70, sp78) && i < 10) {
        i++;
    }
}

s32 ncpoddialog_updateEvent(NcPodDialog *arg0, s32 arg1) {
    if (arg0->unk212) {
        arg0->unk212 = 0;
        return ncpoddialog_update(arg0, arg1, 2);
    }
    return 3;
}

NcPodDialog *ncpoddialog_getFromHandle(s16 arg0) {
    return heap_getHandlePointer(arg0);
}

s32 ncpoddialog_updateByHandle(s16 arg0, s32 arg1) {
    NcPodDialog *dialog = ncpoddialog_getFromHandle(arg0);
    s32 ret = ncpoddialog_updateEvent(dialog, arg1);

    if (ret == 4) {
        return ret;
    }
    switch (dialog->unk210) {
        case 1:
            break;
        case 2:
            ret = ncpoddialog_updateTransition(dialog, arg1);
            if (ret == 4) {
                return ret;
            }
            break;
    }
    return ret;
}

s16 ncpoddialog_new(void) {
    s16 id = heap_allocHandle(0, sizeof(NcPodDialog));
    NcPodDialog *dialog = ncpoddialog_getFromHandle(id);
    u32 i;
    int cleared;
    f32 *weight;
    dialog->unk210 = 1;
    cleared = 0;
    for (i = cleared; i != 120; i += 12) {
        do { ml_vec3f_clear((f32 *)((u8 *)dialog->unk58 + i)); ml_vec3f_clear((f32 *)((u8 *)dialog->unkD0 + i)); ml_vec3f_clear((f32 *)((u8 *)dialog->unk188 + i)); } while (0);
    }
    dialog->unk20C = 0.0f;
    ml_vec3f_clear(dialog->unk148);
    dialog->unk154 = 0.0f;
    dialog->unk211 = -1;
    dialog->unk212 = cleared;
    dialog->unk213 = cleared;
    dialog->unk214 = 0;
    dialog->unk215 = 0;
    dialog->unk217 = 0;
    ml_vec3f_clear(dialog->unk170);
    ml_vec3f_clear(dialog->unk17C);
    ml_vec3f_clear(dialog->unk200);
    for (i = cleared; i < 2; i++) {
        ml_vec3f_clear(dialog->unk28[i]);
        ml_vec3f_clear(dialog->unk40[i]);
        weight = &dialog->unk20[i];
        dialog->unk0[i][0] = dialog->unk0[i][3] = dialog->unk0[i][2] = dialog->unk0[i][1] = 0.0f;
        *weight = 0.0f;
    }
    return id;
}

void ncpoddialog_getCamera(s32 arg0, f32 *arg1, f32 *arg2) {
    if ((character_isInFirstPersonView() != 0) || (character_isInFirstPersonState(arg0) != 0)) {
        _plcamera_getPositionRotation(arg0, arg1, arg2);
        return;
    }
    camera_getPositionRotation(character_getCameraIndex(arg0), (s32) arg1, (s32) arg2);
}

void ncpoddialog_updateFocus(NcPodDialog *arg0, s32 arg1) {
    f32 sp2C[3];

    ncpoddialog_getCamera(_ncpod_entrypoint_4(camera_getPod(arg1)), arg0->unk158, arg0->unk164);
    ml_vec3f_copy(arg0->unk200, arg0->unk158);
    ml_vec3f_copy(sp2C, arg0->unk164);
    ml_translateAngleDist_3D(arg0->unk200, -sp2C[0], sp2C[1], -500.0f);
}

void ncpoddialog_free(s16 arg0) {
    heap_freeHandle(arg0);
}

s32 ncpoddialog_isPathClear(NcPodDialog *arg0) {
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    s32 ret;

    ret = TRUE;
    if (ncpoddialog_hasFirstSubject(arg0)) {
        ncpoddialog_getAnchorPosition(arg0, 0, sp40);
        ml_vec3f_copy(sp34, arg0->unk58[9]);
        if (mapModel_moveToCollision(sp34, sp40, sp4C, 0x860020, 30.0f)) {
            ret = FALSE;
        } else if (mapModel_moveToCollision(sp40, sp34, sp4C, 0x860020, 30.0f)) {
            ret = FALSE;
        }
    }
    if (ncpoddialog_hasSecondSubject(arg0)) {
        ncpoddialog_getAnchorPosition(arg0, 1, sp40);
        ml_vec3f_copy(sp34, arg0->unk58[9]);
        if (mapModel_moveToCollision(sp34, sp40, sp4C, 0x860020, 30.0f)) {
            ret = FALSE;
        } else if (mapModel_moveToCollision(sp40, sp34, sp4C, 0x860020, 30.0f)) {
            ret = FALSE;
        }
    }
    return ret;
}

s32 ncpoddialog_isTransitionPathClear(NcPodDialog *arg0) {
    f32 sp6C[3];
    f32 sp60[3];
    s32 i;
    s32 ret = TRUE;

    for (i = 0; i < 9; i++) {
        ml_vec3f_copy(sp60, arg0->unk58[i + 1]);
        if (mapModel_moveToCollision(arg0->unk58[i], sp60, sp6C, 0x860020, 30.0f)) {
            ret = FALSE;
        }
    }
    return ret;
}

s32 ncpoddialog_updateTransition(NcPodDialog *arg0, s32 arg1) {
    f32 sp44;
    f32 sp40;
    s32 pad;

    switch (arg0->unk213) {
        case 2:
            sp44 = 10.0f;
            sp40 = 20.0f;
            break;
        case 0:
            sp44 = 125.0f;
            sp40 = 500.0f;
            break;
        case 1:
            sp40 = sp44 = 5000.0f;
            break;
    }
    if (arg0->unk20C < 0.15f) {
        arg0->unk154 = ml_map_f(arg0->unk20C, 0.0f, 0.15f, sp44, sp40);
    } else if (arg0->unk20C > 0.85f) {
        arg0->unk154 = ml_map_f(arg0->unk20C, 0.85f, 1, sp40, sp44);
    }
    if (arg0->unk20C < 1.0f) {
        if (arg0->unk213 == 1) {
            arg0->unk20C = 1.0f;
        } else {
            arg0->unk20C = _mlspline_advanceByDistance(10, arg0->unk58, arg0->unk20C, time_getDelta() * arg0->unk154, 1.0f, _mlspline_evaluateCubicTangent);
        }
    } else {
        arg0->unk20C = 1.0f;
        if (_ncpod_entrypoint_5(arg1, camera_getPod(arg1), 0x58, arg0->unk211, NULL) == 4) {
            return 4;
        }
        ncpoddialog_update(arg0, arg1, 1);
    }
    _mlspline_evaluateCubicPoints(arg0->unk20C, 10, arg0->unk58, arg0->unk170);
    _mlspline_evaluateCubicPoints(arg0->unk20C, 10, arg0->unkD0, arg0->unk17C);
    _ncpod_entrypoint_8(camera_getPod(arg1), arg0->unk170, arg0->unk17C);
    _ncpod_entrypoint_9(camera_getPod(arg1), 40.0f);
    return 0;
}

void ncpoddialog_updateView(NcPodDialog *arg0, s32 arg1) {
    s32 sp34;

    sp34 = _ncpod_entrypoint_4(camera_getPod(arg1));
    ncpoddialog_updateEndpoints(arg0, arg1);
    ncpoddialog_getCamera(sp34, arg0->unk58[0], arg0->unkD0[0]);
    arg0->unkD0[0][0] = ml_normalizeAngle_f(arg0->unkD0[0][0]);
    arg0->unkD0[0][1] = ml_normalizeAngle_f(arg0->unkD0[0][1]);
    arg0->unkD0[9][1] = ml_normalizeAngle_f(ml_getYawBetween(arg0->unk148, arg0->unk58[9]));
    arg0->unkD0[9][0] = ml_normalizeAngle_f(-ml_getPitchBetween(arg0->unk148, arg0->unk58[9]));
}

void ncpoddialog_interpolateYaw(f32 *arg0) {
    s32 i;

    if (arg0[0] >= arg0[9] + 178.0f) {
        arg0[0] -= 360.0f;
    }
    if (arg0[9] >= arg0[0] + 178.0f) {
        arg0[9] -= 360.0f;
    }
    for (i = 1; i < 9; i++) {
        arg0[i] = arg0[0] * ((9 - i) * 0.11111111f) + arg0[9] * (i * 0.11111111f);
    }
}

void ncpoddialog_lerpYaw(f32 *arg0) {
    s32 i;

    for (i = 1; i < 9; i++) {
        arg0[i] = ml_map_f(i, 0.0f, 9.0f, arg0[0], arg0[9]);
    }
}

void ncpoddialog_buildPathPoints(f32 (*arg0)[3], f32 *arg1, f32 *arg2, f32 *arg3) {
    s32 i;

    for (i = 1; i < 9; i++) {
        ml_vec3f_getVecFromYaw(arg0[i], arg1[i], arg2[i]);
        ml_vec3f_add(arg0[i], arg3);
        arg0[i][1] = ml_map_f(i, 0.0f, 9.0f, arg0[0][1], arg0[9][1]);
    }
}

void ncpoddialog_updatePath(NcPodDialog *arg0) {
    f32 sp110[10];
    f32 spE8[10];
    f32 sp70[10][3];
    f32 temp_f20;
    s32 i;
    s32 j;

    sp110[0] = ml_normalizeAngle_f(ml_getYawBetween(arg0->unk148, arg0->unk58[0]));
    sp110[9] = ml_normalizeAngle_f(ml_getYawBetween(arg0->unk148, arg0->unk58[9]));
    ncpoddialog_interpolateYaw(sp110);
    spE8[0] = ml_get_dist_horiz_vec3f(arg0->unk58[0], arg0->unk148);
    spE8[9] = ml_get_dist_horiz_vec3f(arg0->unk58[9], arg0->unk148);
    ncpoddialog_lerpYaw(spE8);
    ncpoddialog_buildPathPoints(arg0->unk58, sp110, spE8, arg0->unk148);
    temp_f20 = ml_vec3f_distance(arg0->unk58[9], arg0->unk148);
    ml_vec3f_copy(sp70[0], arg0->unk200);
    ml_vec3f_copy(sp70[9], arg0->unk58[9]);
    ml_translateAngleDist_3D(sp70[9], -arg0->unkD0[9][0], arg0->unkD0[9][1], -temp_f20);
    for (i = 1; i < 9; i++) {
        for (j = 0; j < 3; j++) {
            sp70[i][j] = ml_map_f(i, 0.0f, 9.0f, sp70[0][j], sp70[9][j]);
        }
    }
    for (i = 0; i < 10; i++) {
        ml_vec3f_copy(arg0->unk188[i], sp70[i]);
    }
    for (i = 1; i < 9; i++) {
        arg0->unkD0[i][1] = ml_normalizeAngle_f(ml_getYawBetween(sp70[i], arg0->unk58[i]));
        arg0->unkD0[i][0] = ml_normalizeAngle_f(-ml_getPitchBetween(sp70[i], arg0->unk58[i]));
        arg0->unkD0[i][2] = 0.0f;
    }
    ml_unwrapAngleSequence_vec3f(10, arg0->unkD0[0]);
}

void ncpoddialog_setEndpoint(NcPodDialog *arg0, s32 arg1, f32 arg2) {
    f32 var_f0;

    ncpoddialog_getAnchorPosition(arg0, arg1, arg0->unk148);
    arg2 += arg0->unk40[arg1][1];
    var_f0 = arg0->unk0[arg1][0] - arg0->unk0[arg1][3];
    if (var_f0 < arg0->unk0[arg1][1]) {
        var_f0 = arg0->unk0[arg1][1];
    }
    if (var_f0 < arg0->unk0[arg1][2]) {
        var_f0 = arg0->unk0[arg1][2];
    }
    ml_vec3f_getVecFromYaw(arg0->unk58[9], arg2, var_f0);
    ml_vec3f_add(arg0->unk58[9], arg0->unk148);
    arg0->unk58[9][1] = arg0->unk148[1];
}

void ncpoddialog_setMidpoint(NcPodDialog *arg0, s32 arg1, s32 arg2) {
    f32 sp34[3];
    f32 temp_f0;

    ncpoddialog_getAnchorPosition(arg0, 1 - arg1, arg0->unk58[9]);
    ncpoddialog_getAnchorPosition(arg0, arg1, arg0->unk148);
    arg0->unk58[9][1] += arg0->unk148[1];
    arg0->unk58[9][1] *= 0.5f;
    arg0->unk148[1] = arg0->unk58[9][1];
    temp_f0 = ml_getYawBetween(arg0->unk148, arg0->unk58[9]);
    ml_vec3f_getVecFromYaw(sp34, arg2 ? temp_f0 + 90.0f : temp_f0 - 90.0f, arg0->unk20[1 - arg1]);
    ml_vec3f_add(arg0->unk58[9], sp34);
    ml_getdiff_vec3f(sp34, arg0->unk58[9], arg0->unk148);
    ml_vec3f_apply_scale(sp34, 0.5f);
    ml_vec3f_add(arg0->unk58[9], sp34);
}

void ncpoddialog_setSideViewEndpoint(NcPodDialog *arg0, f32 arg1) {
    f32 sp3C;
    f32 sp38;
    f32 sp2C[3];
    f32 sp20[3];

    ncpoddialog_getAnchorPosition(arg0, 1, sp2C);
    ml_vec3f_sum(sp20, arg0->unk28[0], sp2C);
    ml_vec3f_apply_scale(sp20, 0.5f);
    sp3C = ml_getYawBetween(arg0->unk28[0], sp2C);
    sp38 = ml_getPitchBetween(arg0->unk28[0], sp2C);
    sp3C += arg1;
    ml_getOffsetFromPitchYaw(arg0->unk58[9], 0, sp3C, 500.0f);
    ml_vec3f_scaled_sum(arg0->unk148, sp20, arg0->unk58[9], -0.1f);
    ml_vec3f_add(arg0->unk58[9], sp20);
}

void ncpoddialog_avoidCircleObstruction(NcPodDialog *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 arg4) {
    f32 spB4;
    f32 temp_f24;
    f32 spAC;
    f32 spA8;
    f32 temp_f20;
    f32 temp_f22;
    f32 temp_f0;
    f32 sp90[3];
    f32 sp84[3];
    s32 i;
    s32 pad[3];
    f32 sp6C[2];
    s32 hit;
    f32 sp5C[3];

    spB4 = arg2[1];
    arg4 *= 0.75f;
    if (arg4 < 5.0f) {
        return;
    }
    temp_f24 = ml_get_dist_horiz_vec3f(arg1, arg2);
    if (temp_f24 < ml_get_dist_horiz_vec3f(arg1, arg3) - arg4) {
        return;
    }
    spAC = ml_get_dist_horiz_vec3f(arg1, arg3);
    spA8 = ml_getYawBetween(arg1, arg3);
    temp_f20 = ml_getYawBetween(arg1, arg2);
    ml_vec3f_getVecFromYaw(sp84, spA8 + 90.0f, arg4);
    ml_vec3f_copy(sp90, sp84);
    ml_vec3f_add(sp84, arg3);
    ml_getdiff_vec3f(sp90, arg3, sp90);
    temp_f22 = ml_absBalancedNormalizeAngle_diff_f(ml_getYawBetween(arg1, sp84), spA8);
    if (ml_isAngleWithin(temp_f20, spA8, temp_f22)) {
        temp_f0 = arg4 * 0.5f + spAC;
        if (temp_f24 < temp_f0) {
            temp_f24 = temp_f0;
        }
        if (ml_isAngleWithin(temp_f20, temp_f22 * 0.5f + spA8, temp_f22 * 0.5f)) {
            temp_f20 = spA8 + temp_f22;
        } else {
            temp_f20 = spA8 - temp_f22;
        }
        ml_vec3f_getVecFromYaw(arg2, temp_f20, temp_f24);
        ml_vec3f_add(arg2, arg1);
        ml_getdiff_vec3f(sp5C, arg2, arg1);
        hit = TRUE;
        i = 0;
        while (hit && i++ < 5) {
            hit = ml_getLineCircleHitsXZ(arg1, sp5C, arg3, arg4, sp6C);
            if (hit && sp6C[0] < 1.0f) {
                temp_f20 += temp_f22 < 0.0f ? -5 : 5;
                ml_vec3f_getVecFromYaw(sp5C, temp_f20, temp_f24);
            }
        }
        ml_vec3f_getVecFromYaw(arg2, temp_f20, temp_f24);
        ml_vec3f_add(arg2, arg1);
    }
    arg2[1] = spB4;
}

void func_8080230C_ncpoddialog(NcPodDialog *arg0, f32 *arg1, f32 *arg2) {
    s8 v = arg0->unk211;

    if ((v == 4) || (v == 5) || (v == 6) || (v == 8)) {
        ncpoddialog_avoidCircleObstruction(arg0, arg1, arg2, arg0->unk28[0], arg0->unk20[0]);
    }
    v = arg0->unk211;
    if ((v == 2) || (v == 3) || (v == 4) || (v == 8)) {
        ncpoddialog_avoidCircleObstruction(arg0, arg1, arg2, arg0->unk28[1], arg0->unk20[1]);
    }
}

void ncpoddialog_updateEndpoints(NcPodDialog *arg0, s32 arg1) {
    s32 flag;
    f32 sp68[3];
    f32 sp5C[3];
    f32 sp50[3];
    f32 sp44[3];
    f32 sp38[3];

    flag = 0;
    if (arg0->unk214 == 1) {
        flag = 1;
    }
    switch (*(u8 *) &arg0->unk211) {
        case 0:
        case 1:
            ml_vec3f_copy(arg0->unk58[9], arg0->unk158);
            ml_getOffsetFromPitchYaw(arg0->unk148, -arg0->unk164[0], arg0->unk164[1], 500.0f);
            ml_vec3f_add(arg0->unk148, arg0->unk158);
            break;
        case 4:
            ncpoddialog_setSideViewEndpoint(arg0, flag ? -90 : 90);
            break;
        case 2:
            ncpoddialog_setMidpoint(arg0, 0, 1 - flag);
            break;
        case 6:
            ncpoddialog_setMidpoint(arg0, 1, flag);
            break;
        case 5:
            ncpoddialog_setEndpoint(arg0, 1, flag ? 10 : -10);
            break;
        case 3:
            ncpoddialog_setEndpoint(arg0, 0, flag ? -10 : 10);
            break;
        case 8:
            ml_vec3f_copy(sp68, arg0->unk158);
            ml_vec3f_copy(sp5C, arg0->unk164);
            ncpoddialog_getAnchorPosition(arg0, 0, sp50);
            ncpoddialog_getAnchorPosition(arg0, 1, arg0->unk148);
            ml_vec3f_add(arg0->unk148, sp50);
            ml_vec3f_apply_scale(arg0->unk148, 0.5f);
            ml_getdiff_vec3f(arg0->unk58[9], arg0->unk148, sp68);
            ml_vec3f_set_length(arg0->unk58[9], 250.0f);
            ml_vec3f_add(arg0->unk58[9], sp68);
            ml_getOffsetFromPitchYaw(arg0->unk188[0], -arg0->unkD0[0][0], arg0->unkD0[0][1], -200.0f);
            ml_vec3f_add(arg0->unk188[0], arg0->unk58[0]);
            ml_vec3f_copy(arg0->unk200, arg0->unk188[0]);
            break;
        case 9:
            ncpoddialog_getAnchorPosition(arg0, 0, sp44);
            ncpoddialog_getAnchorPosition(arg0, 1, arg0->unk148);
            ml_vec3f_add(arg0->unk148, sp44);
            ml_vec3f_apply_scale(arg0->unk148, 0.5f);
            cadbmgr_setCurrentNode(arg0->unk218);
            _cadbfunc_getPosition((s32 *) arg0->unk58[9]);
            _cadbfunc_getRotation((s32 *) sp38);
            break;
        default:
            break;
    }
    func_8080230C_ncpoddialog(arg0, arg0->unk148, arg0->unk58[9]);
}

void ncpoddialog_setSubjectBounds(NcPodDialog *arg0, s32 arg1, f32 *arg2) {
    s32 changed = FALSE;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (arg0->unk0[arg1][i] > arg2[i] + 10.0f || arg0->unk0[arg1][i] < arg2[i] - 10.0f) {
            arg0->unk0[arg1][i] = arg2[i];
            changed = TRUE;
        }
    }
    if (changed) {
        arg0->unk20[arg1] = MAX(arg0->unk0[arg1][1], arg0->unk0[arg1][2]);
        arg0->unk216 = 1;
    }
}

void ncpoddialog_setSubjectPosition(NcPodDialog *arg0, s32 arg1, f32 *arg2) {
    if (!ml_vec3f_is_within_range(arg0->unk28[arg1], arg2, 10.0f)) {
        ml_vec3f_copy(arg0->unk28[arg1], arg2);
        arg0->unk216 = 1;
    }
}

void ncpoddialog_setSubjectRotation(NcPodDialog *arg0, s32 arg1, f32 *arg2) {
    ml_vec3f_copy(arg0->unk40[arg1], arg2);
}

void ncpoddialog_setViewSideOverride(NcPodDialog *arg0, s32 arg1) {
    if (arg1 >= 0) {
        arg0->unk215 = 1;
        if (arg1 == 0) {
            arg0->unk214 = 0;
            return;
        }
        arg0->unk214 = 1;
        return;
    }
    arg0->unk215 = 0;
}

s32 ncpoddialog_setCameraNode(NcPodDialog *arg0, s32 arg1) {
    arg0->unk218 = arg1;
    return 5;
}

void ncpoddialog_setState(NcPodDialog *arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg0->unk211 == -1) {
        ncpoddialog_updateFocus(arg0, arg1);
    }
    if (arg2 != arg0->unk211 || arg0->unk216) {
        arg0->unk216 = 0;
        arg0->unk211 = arg2;
        arg0->unk213 = arg3;
        func_8009055C(0x64, (arg3 << 0x10) | arg2);
        if ((arg0->unk211 == 0 && arg0->unk213 == 1) || arg0->unk211 == 7) {
            if (_ncpod_entrypoint_5(arg1, camera_getPod(arg1), 0x58, arg0->unk211, NULL) != 4) {
                ncpoddialog_update(arg0, arg1, 1);
            }
        } else {
            arg0->unk212 = 1;
        }
    }
}

void ncpoddialog_isFixedViewState(s32 arg0) {
    ncpoddialog_matchesState(arg0 & 0xFFFF, (u32) (arg0 & 0xFFFF0000) >> 0x10, 1);
}

s32 ncpoddialog_matchesState(s32 arg0, s32 arg1, s32 arg2) {
    switch (arg2) {
        case 0:
            if (arg0 == 0 || arg0 == 7) {
                return TRUE;
            }
            break;
        case 1:
            if (arg1 == 1 && (arg0 == 0 || arg0 == 1)) {
                return TRUE;
            }
            break;
        default:
            return FALSE;
    }
    return FALSE;
}

