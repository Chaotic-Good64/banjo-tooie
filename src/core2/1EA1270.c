#define MERGE_OWN_func_800C79EC
#include "core2/1EA1270.h"


typedef struct { u8 pad0[3]; s8 unk3; } Struct_800C84A4;

void _mlspline_entrypoint_6();
void _mlspline_evaluateQuadraticTangent();
void _mlspline_evaluateCubicTangent();
void _mlspline_entrypoint_10();

void _mlspline_lerpPoints(f32, u8, s32 *, s32);
void _mlspline_evaluateQuadratic(f32, u8, s32 *, s32);
void _mlspline_evaluateCubicPoints(f32, u8, s32 *, s32);
void _mlspline_evaluateCatmullRom(f32, u8, s32 *, s32);

s32 spline_getTangentEvaluator(Unk800C7A68 *);
s32 _mlspline_getFineSegmentLength(s32, s32 *, s32, s32, s32);

s32 _mlspline_getAbsoluteSegmentLength(s32, s32 *, s32, s32, s32, s32);

f32 _mlspline_advanceByDistance(s32, s32 *, f32, f32, f32, s32);

f32 time_getDelta(void);
f32 spline_getEndProgress(Unk800C7A68 *);
f32 _glintrosyncDll_getTimeDelta(void);


f32 ml_normalizeAngle_f(f32);
void ml_vec3f_normalizeMagnitude(f32[3]);
void ml_getPitchYawFromVector(f32 *, f32 *);

f32 ml_max_f(f32, f32);
f32 ml_min_f(f32, f32);
void ml_getdiff_vec3f(f32 *, f32 *, f32 *);


s32 spline_getTangentEvaluator(Unk800C7A68 *arg0) {
    s32 n = arg0->unk2;
    s32 m = arg0->pad3[0];

    if (n < 2) {
        return 0;
    }
    if (n == 2) {
        return (s32) _mlspline_entrypoint_6;
    }
    if (n == 3) {
        return (s32) _mlspline_evaluateQuadraticTangent;
    }
    if (m == 1) {
        return (s32) _mlspline_entrypoint_10;
    }
    return (s32) _mlspline_evaluateCubicTangent;
}

void (*func_800C79EC(Unk800C7A68 *arg0))(f32, u8, s32 *, s32) {
    s32 type = arg0->unk2;
    s32 sub = arg0->pad3[0];

    if (type < 2) {
        return NULL;
    }
    if (type == 2) {
        return _mlspline_lerpPoints;
    }
    if (type == 3) {
        return _mlspline_evaluateQuadratic;
    }
    if (sub == 1) {
        return _mlspline_evaluateCatmullRom;
    }
    return _mlspline_evaluateCubicPoints;
}

void spline_init(void) {
}

void spline_free(void) {
}

void spline_getPointAtProgress(Unk800C7A68* arg0, f32 arg1, f32 arg2[3]) {
    if (arg1 < 0.0f) {
        arg1 = 0.0f;
    } else if (arg1 > 1.0f) {
        arg1 = 1.0f;
    }

    func_800C79EC(arg0)(arg1, arg0->unk2, &arg0->unk14, arg2);
}

s32 spline_getSpeed(Unk800C7A68 *arg0, s32 arg1, s32 arg2) {
    return _mlspline_getFineSegmentLength(arg0->unk2, &arg0->unk14, arg1, arg2, spline_getTangentEvaluator(arg0));
}

s32 spline_getTargetDistance(Unk800C7A68 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    return _mlspline_getAbsoluteSegmentLength(arg0->unk2, &arg0->unk14, arg1, arg2, arg3 * 2, spline_getTangentEvaluator(arg0));
}

f32 spline_getDistance(Unk800C7A68 *arg0, f32 arg1, f32 arg2, f32 arg3) {
    return _mlspline_advanceByDistance(arg0->unk2, &arg0->unk14, arg1, arg2, 0.0f, spline_getTangentEvaluator(arg0));
}

f32 spline_getProgressAtPoint(Unk800C7A68 *arg0, f32 arg1[3]) {
    s32 count;
    s32 i;
    f32 (*i_ptr)[3];
    f32 (*end)[3];

    count = arg0->unk2;
    i_ptr = (f32 (*)[3]) &arg0->unk14;
    end = i_ptr + count;
    for (i = 0; i_ptr != end; i_ptr++, i++) {
        if (((*i_ptr)[0] == arg1[0]) && ((*i_ptr)[1] == arg1[1]) && ((*i_ptr)[2] == arg1[2])) {
            return (f32) (i) / (f32) (count - 1);
        }
    }
    return -1.0f;
}

f32 spline_getEndProgress(Unk800C7A68 *arg0) {
    s32 count;
    s32 i;
    f32 (*i_ptr)[3];
    f32 (*end)[3];

    count = arg0->unk2;
    i_ptr = (f32 (*)[3]) &arg0->unk14;
    end = i_ptr + count - 1;
    for (i = 0; i_ptr != end; i_ptr++, i++) {
        if (((*i_ptr)[0] == (*end)[0]) && ((*i_ptr)[1] == (*end)[1]) && ((*i_ptr)[2] == (*end)[2])) {
            return *(f32 *)((u8 *)arg0 + 0xC) = (f32) (i) / (f32) (count - 1);
        }
    }
    return *(f32 *)((u8 *)arg0 + 0xC) = 1.0f;
}

f32 spline_advanceProgress(s32 arg0, f32 arg1, f32 arg2) {
    Unk800C7A68 *s = (Unk800C7A68 *) arg0;
    f32 sp30;
    f32 dt;

    if (s->pad3[1]) {
        dt = _glintrosyncDll_getTimeDelta();
    } else {
        dt = time_getDelta();
    }
    sp30 = spline_getEndProgress(s);
    return _mlspline_advanceByDistance(s->unk2, &s->unk14, arg1, dt * arg2, sp30, spline_getTangentEvaluator(s));
}

f32 spline_advanceProgressTowardTarget(s32 arg0, f32 arg1, f32 arg2, s32 *arg3) {
    f32 temp_f2;

    temp_f2 = spline_advanceProgress(arg0, arg1, arg2);
    *arg3 = FALSE;
    if (arg2 > 0.0f) {
        if (temp_f2 < arg1) {
            *arg3 = TRUE;
        }
    } else if ((arg2 < 0.0f) && (arg1 < temp_f2)) {
        *arg3 = TRUE;
    }
    return temp_f2;
}

void spline_getFacing(Unk800C7A68 *arg0, f32 arg1, f32 *arg2, f32 *arg3) {
    ((void (*)(f32, s32, s32 *, f32 *)) spline_getTangentEvaluator(arg0))(arg1, arg0->unk2, &arg0->unk14, arg2);
    ml_getPitchYawFromVector(arg2, arg3);
    arg3[0] = ml_normalizeAngle_f(arg3[0]);
    arg3[1] = ml_normalizeAngle_f(arg3[1] + 180.0f);
    arg3[2] = 0.0f;
    ml_vec3f_normalizeMagnitude(arg2);
}

f32 spline_findClosestProgress(Unk800C7A68 *this, f32 arg1[3], f32 min, f32 max, f32 step) {
    f32 sp74[3];
    f32 sp68[3];
    f32 f22;
    f32 f28;
    f32 f20;
    f32 f24;
    f32 f2;

    min = ml_max_f(0.0f, min);
    max = ml_min_f(1.0f, max);
    f24 = 100000000.0f;
    f28 = min;
    f20 = min;
    do {
        spline_getPointAtProgress(this, f20, sp68);
        ml_getdiff_vec3f(sp74, arg1, sp68);
        f2 = sp74[0] * sp74[0] + sp74[1] * sp74[1] + sp74[2] * sp74[2];
        if (f2 < f24) {
            f24 = f2;
            f28 = f20;
        }
        if (f20 == max)
            break;
        else {
            f20 += step;
            if (f20 > max)
                f20 = max;
        }
    } while (1);
    return f28;
}

f32 ml_vec3f_distance_sq(f32 *, f32 *);

f32 spline_findProgressAtPosition(Unk800C7A68 *arg0, f32 *arg1) {
    f32 t;
    f32 step;
    f32 min;
    f32 max;
    f32 closest[3];
    f32 last[3];
    f32 dist;

    t = spline_getProgressAtPoint(arg0, arg1);
    if (t >= 0.0f) {
        return t;
    }
    step = 0.01f;
    t = spline_findClosestProgress(arg0, arg1, 0, 1.0f, step);
    min = t - step;
    max = t + step;
    step = step / 10.0f * 2.0f;
    t = spline_findClosestProgress(arg0, arg1, min, max, step);
    min = t - step;
    max = t + step;
    step = step / 10.0f * 2.0f;
    t = spline_findClosestProgress(arg0, arg1, min, max, step);
    min = t - step;
    max = t + step;
    step = step / 10.0f * 2.0f;
    t = spline_findClosestProgress(arg0, arg1, min, max, step);
    min = t - step;
    max = t + step;
    step = step / 10.0f * 2.0f;
    t = spline_findClosestProgress(arg0, arg1, min, max, step);
    min = t - step;
    max = t + step;
    step = step / 10.0f * 2.0f;
    t = spline_findClosestProgress(arg0, arg1, min, max, step);
    spline_getPointAtProgress(arg0, t, closest);
    spline_getPointAtProgress(arg0, 1.0f, last);
    dist = ml_vec3f_distance_sq(arg1, closest);
    if (dist < ml_vec3f_distance_sq(arg1, last)) {
        return t;
    }
    return 1.0f;
}

void spline_setCatmullRomEnabled(Struct_800C84A4 *obj, s32 arg1) {
    obj->unk3 = arg1;
}
