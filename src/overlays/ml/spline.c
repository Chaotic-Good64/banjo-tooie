#include "common.h"

/* evaluates a spline of pointCount points at t (0 to 1) */
typedef void (*SplineFunc)(f32 t, s32 pointCount, f32 *points, f32 *dst);

f32 mlAbsF(f32);
f32 ml_clamp_f(f32 value, f32 min, f32 max);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
f32 ml_vec3f_magnitude(f32 vec[3]);
s32 ml_getdiff_vec3f(s32, s32);

/* straight line between two points */
void mlspline_lerpPoints(f32 arg0, s32 arg1, f32 *arg2, f32 *arg3) {
    s32 i;

    for (i = 0; i < 3; i++) {
        f32 p0 = arg2[i];
        f32 p1 = arg2[i + 3];
        arg3[i] = (p1 - p0) * arg0 + p0;
    }
}

/* the same for single values */
void mlspline_lerpValue(f32 arg0, s32 arg1, f32 *arg2, f32 *arg3) {
    f32 a = arg2[0];
    f32 b = arg2[1];
    *arg3 = (b - a) * arg0 + a;
}

/* parabola through three points */
void mlspline_evaluateQuadratic(f32 arg0, s32 arg1, f32 *arg2, volatile f32 *arg3) {
    s32 i;

    for (i = 0; i < 3; i++) {
        f32 p0 = arg2[i];
        f32 p1 = arg2[i + 3];
        f32 p2 = arg2[i + 6];
        arg3[i] = (p2 + p0 - 2.0f * p1) * (2.0f * arg0) + (4.0f * p1 - 3.0f * p0 - p2);
        arg3[i] *= arg0;
        arg3[i] += p0;
    }
}

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
} Struct_ml_spline_arg2;

/* the same for single values */
void mlspline_evaluateQuadraticValue(f32 arg0, s32 arg1, Struct_ml_spline_arg2 *arg2, f32 *arg3) {
    f32 temp_f0;
    f32 temp_f14;
    f32 temp_f2;

    temp_f0 = arg2->unk0;
    temp_f2 = arg2->unk4;
    temp_f14 = arg2->unk8;
    *arg3 = (((((temp_f14 + temp_f0) - (2.0f * temp_f2)) * (2.0f * arg0)) + (((4.0f * temp_f2) - (3.0f * temp_f0)) - temp_f14)) * arg0) + temp_f0;
}

/* The loops of this file that end in continue need it to match: IDO then counts them in bytes.
   the position on the Catmull-Rom spline through arg1 points, arg0 goes from 0 to 1 */
void mlspline_evaluateCubicPoints(f32 arg0, s32 arg1, f32 *arg2, volatile f32 *arg3) {
    s32 i;
    s32 spans;

    spans = arg1 - 1;
    arg0 = ml_clamp_f(arg0, 0.0f, 1.0f) * spans;
    i = arg0;
    arg0 -= i;
    if (i == 0) {
        for (; i < 3; i++) {
            f32 p0 = arg2[i];
            f32 p1 = arg2[i + 3];
            f32 p2 = arg2[i + 6];
            arg3[i] = ((p2 - p0) * 0.5f + (p0 - p1) * 1.5f) * arg0 + (2.0f * p1 - p2 * 0.5f - 1.5f * p0);
            arg3[i] *= arg0;
            arg3[i] += (p1 - p0) * 0.5f;
            arg3[i] *= arg0;
            arg3[i] += p0;
            continue;
        }
    } else {
        i--;
        if ((u32) arg1 == i + 2) {
            arg2 += arg1 * 3 - 3;
            ml_vec3f_copy((f32 *) arg3, arg2);
        } else {
            arg2 += i * 3;
            if ((u32) arg1 == i + 3) {
                for (i = 0; i < 3; i++) {
                    f32 p0 = arg2[i];
                    f32 p1 = arg2[i + 3];
                    f32 p2 = arg2[i + 6];
                    arg3[i] = ((p2 - p0) * 0.5f + (p1 - p2) * 1.5f) * arg0 + (p0 - p1 * 2.5f + p2 * 1.5f);
                    arg3[i] *= arg0;
                    arg3[i] += (p2 - p0) * 0.5f;
                    arg3[i] *= arg0;
                    arg3[i] += p1;
                    continue;
                }
            } else {
                for (i = 0; i < 3; i++) {
                    f32 p0 = arg2[i];
                    f32 p1 = arg2[i + 3];
                    f32 p2 = arg2[i + 6];
                    f32 p3 = arg2[i + 9];
                    arg3[i] = ((p3 - p0) * 0.5f + (p1 - p2) * 1.5f) * arg0 + (p0 - p1 * 2.5f + 2.0f * p2 - p3 * 0.5f);
                    arg3[i] *= arg0;
                    arg3[i] += (p2 - p0) * 0.5f;
                    arg3[i] *= arg0;
                    arg3[i] += p1;
                    continue;
                }
            }
        }
    }
}

/* the position on the uniform cubic B-spline of arg1 points, arg0 goes from 0 to 1 */
void mlspline_evaluateCatmullRom(f32 arg0, s32 arg1, f32 *arg2, volatile f32 *arg3) {
    s32 i;
    s32 spans;
    f32 *p;
    volatile f32 *q;

    spans = arg1 - 1;
    arg0 = ml_clamp_f(arg0, 0.0f, 1.0f) * spans;
    i = arg0;
    arg0 -= i;
    if (i == 0) {
        for (; i < 3; i++) {
            f32 p0 = arg2[i];
            f32 p1 = arg2[i + 3];
            f32 p2 = arg2[i + 6];
            arg3[i] = ((p2 - p0) * 0.16666667f - (p1 - p0) * 0.5f) * arg0 + (p1 - p0) * 0.5f;
            arg3[i] *= arg0;
            arg3[i] += (p1 - p0) * 0.5f;
            arg3[i] *= arg0;
            arg3[i] += (p0 * 5.0f + p1) * 0.16666667f;
            continue;
        }
    } else {
        i--;
        if ((u32) arg1 == i + 2) {
            arg2 += arg1 * 3 - 3;
            ml_vec3f_copy((f32 *) arg3, arg2);
        } else {
            arg2 += i * 3;
            if ((u32) arg1 == i + 3) {
                for (i = 0; i < 3; i++) {
                    f32 p0 = arg2[i];
                    f32 p1 = arg2[i + 3];
                    f32 p2 = arg2[i + 6];
                    f32 s = p0 + p2;
                    arg3[i] = ((p2 - p0) * 0.16666667f + (p1 - p2) * 0.5f) * arg0 + (s * 0.5f - p1);
                    arg3[i] *= arg0;
                    arg3[i] += (p2 - p0) * 0.5f;
                    arg3[i] *= arg0;
                    arg3[i] += s * 0.16666667f + p1 * 0.6666667f;
                    continue;
                }
            } else {
                for (i = 0, p = arg2, q = arg3; i < 3; i++, p++, q++) {
                    f32 p0 = p[0];
                    f32 p1 = p[3];
                    f32 p2 = p[6];
                    f32 p3 = p[9];
                    *q = ((p3 - p0) * 0.16666667f + (p1 - p2) * 0.5f) * arg0;
                    *q += (p0 + p2) * 0.5f - p1;
                    *q *= arg0;
                    *q += (p2 - p0) * 0.5f;
                    *q *= arg0;
                    *q += (p0 + p2) * 0.16666667f + p1 * 0.6666667f;
                }
            }
        }
    }
}

void mlspline_entrypoint_6(f32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    ml_getdiff_vec3f(arg3, arg2 + 0xC);
}

/* the derivative of mlspline_evaluateQuadratic */
void mlspline_evaluateQuadraticTangent(f32 arg0, s32 arg1, f32 *arg2, f32 *arg3) {
    s32 i;

    for (i = 0; i < 3; i++) {
        do {
            f32 p0 = arg2[i];
            f32 p1 = arg2[i + 3];
            f32 p2 = arg2[i + 6];
            arg3[i] = (p0 - 2.0f * p1 + p2) * (4.0f * arg0) + (4.0f * p1 - 3.0f * p0 - p2);
        } while (0);
    }
}

/* the first derivative of the Catmull-Rom spline through arg1 points, arg0 goes from 0 to 1 */
void mlspline_evaluateCubicTangent(f32 arg0, s32 arg1, f32 *arg2, volatile f32 *arg3) {
    s32 i;
    s32 spans;

    spans = arg1 - 1;
    arg0 = ml_clamp_f(arg0, 0.0f, 1.0f) * spans;
    i = arg0;
    arg0 -= i;
    if (i == 0) {
        for (; i < 3; i++) {
            f32 p0 = arg2[i];
            f32 p1 = arg2[i + 3];
            f32 p2 = arg2[i + 6];
            arg3[i] = ((p0 - p1) * 4.5f + 1.5f * (p2 - p0)) * arg0 + (4.0f * p1 - p2 - 3.0f * p0);
            arg3[i] *= arg0;
            arg3[i] += 0.5f * (p1 - p0);
        }
    } else {
        i--;
        arg2 += i * 3;
        if ((u32) arg1 == i + 2) {
            for (i = 0; i < 3; i++) {
                f32 p0 = arg2[i];
                f32 p1 = arg2[i + 3];
                arg3[i] = (p1 - p0) * 0.5f;
            }
        } else if ((u32) arg1 == i + 3) {
            for (i = 0; i < 3; i++) {
                f32 p0 = arg2[i];
                f32 p1 = arg2[i + 3];
                f32 p2 = arg2[i + 6];
                arg3[i] = ((p1 - p2) * 4.5f + 1.5f * (p2 - p0)) * arg0 + (2.0f * p0 - 5.0f * p1 + 3.0f * p2);
                arg3[i] *= arg0;
                arg3[i] += 0.5f * (p2 - p0);
            }
        } else {
            for (i = 0; i < 3; i++) {
                f32 p0 = arg2[i];
                f32 p1 = arg2[i + 3];
                f32 p2 = arg2[i + 6];
                f32 p3 = arg2[i + 9];
                arg3[i] = ((p1 - p2) * 4.5f + 1.5f * (p3 - p0)) * arg0 + (2.0f * p0 - 5.0f * p1 + 4.0f * p2 - p3);
                arg3[i] *= arg0;
                arg3[i] += 0.5f * (p2 - p0);
            }
        }
    }
}

/* mlspline_evaluateCubicPoints for single values: the position on the Catmull-Rom spline through arg1 points, arg0 goes from 0 to 1 */
void mlspline_evaluateCubicValue(f32 arg0, s32 arg1, f32 *arg2, volatile f32 *arg3) {
    s32 i;
    s32 spans;

    spans = arg1 - 1;
    arg0 = ml_clamp_f(arg0, 0.0f, 1.0f) * spans;
    i = arg0;
    arg0 -= i;
    if (i == 0) {
        for (; i < 1; i++) {
            f32 p0 = arg2[i];
            f32 p1 = arg2[i + 1];
            f32 p2 = arg2[i + 2];
            arg3[i] = ((p2 - p0) * 0.5f + (p0 - p1) * 1.5f) * arg0 + (2.0f * p1 - p2 * 0.5f - 1.5f * p0);
            arg3[i] *= arg0;
            arg3[i] += (p1 - p0) * 0.5f;
            arg3[i] *= arg0;
            arg3[i] += p0;
            continue;
        }
    } else {
        i--;
        if ((u32) arg1 == i + 2) {
            arg2 += arg1 * 1 - 1;
            *arg3 = *arg2;
        } else {
            arg2 += i;
            if ((u32) arg1 == i + 3) {
                for (i = 0; i < 1; i++) {
                    f32 p0 = arg2[i];
                    f32 p1 = arg2[i + 1];
                    f32 p2 = arg2[i + 2];
                    arg3[i] = ((p2 - p0) * 0.5f + (p1 - p2) * 1.5f) * arg0 + (p0 - p1 * 2.5f + p2 * 1.5f);
                    arg3[i] *= arg0;
                    arg3[i] += (p2 - p0) * 0.5f;
                    arg3[i] *= arg0;
                    arg3[i] += p1;
                    continue;
                }
            } else {
                for (i = 0; i < 1; i++) {
                    f32 p0 = arg2[i];
                    f32 p1 = arg2[i + 1];
                    f32 p2 = arg2[i + 2];
                    f32 p3 = arg2[i + 3];
                    arg3[i] = ((p3 - p0) * 0.5f + (p1 - p2) * 1.5f) * arg0 + (p0 - p1 * 2.5f + 2.0f * p2 - p3 * 0.5f);
                    arg3[i] *= arg0;
                    arg3[i] += (p2 - p0) * 0.5f;
                    arg3[i] *= arg0;
                    arg3[i] += p1;
                    continue;
                }
            }
        }
    }
}

/* the second derivative of the Catmull-Rom spline through arg1 points, arg0 goes from 0 to 1 */
void mlspline_entrypoint_10(f32 arg0, s32 arg1, f32 *arg2, volatile f32 *arg3) {
    s32 i;
    s32 spans;

    spans = arg1 - 1;
    arg0 = ml_clamp_f(arg0, 0.0f, 1.0f) * spans;
    i = arg0;
    arg0 -= i;
    if (i == 0) {
        for (; i < 3; i++) {
            f32 p0 = arg2[i];
            f32 p1 = arg2[i + 3];
            f32 p2 = arg2[i + 6];
            arg3[i] = ((p2 - p0) * 0.5f - (p1 - p0) * 1.5f) * arg0 + (p1 - p0);
            arg3[i] *= arg0;
            arg3[i] += (p1 - p0) * 0.5f;
        }
    } else {
        i--;
        arg2 += i * 3;
        if ((u32) (u32) arg1 == i + 2) {
            for (i = 0; i < 3; i++) {
                f32 p0 = arg2[i];
                f32 p1 = arg2[i + 3];
                arg3[i] = (p1 - p0) * 0.5f;
            }
        } else if ((u32) (u32) arg1 == i + 3) {
            for (i = 0; i < 3; i++) {
                f32 p0 = arg2[i];
                f32 p1 = arg2[i + 3];
                f32 p2 = arg2[i + 6];
                arg3[i] = ((p1 - p2) * 1.5f + (p2 - p0) * 0.5f) * arg0 + (p0 + p2 - 2.0f * p1);
                arg3[i] *= arg0;
                arg3[i] += (p2 - p0) * 0.5f;
            }
        } else {
            for (i = 0; i < 3; i++) {
                f32 p0 = arg2[i];
                f32 p1 = arg2[i + 3];
                f32 p2 = arg2[i + 6];
                f32 p3 = arg2[i + 9];
                arg3[i] = ((p3 - p0) * 0.5f + (p1 - p2) * 1.5f) * arg0 + (p0 + p2 - 2.0f * p1);
                arg3[i] *= arg0;
                arg3[i] += (p2 - p0) * 0.5f;
            }
        }
    }
}

/* the speed on the spline at arg0, arg3 calculates its derivative */
f32 mlspline_getSpeed(f32 arg0, s32 arg1, f32 *arg2, SplineFunc arg3) {
    f32 velocity[3];

    arg3(arg0, arg1, arg2, velocity);
    return ml_vec3f_magnitude(velocity);
}

/* the length of the spline between arg2 and arg3 by Simpson's rule, halving the step until the change is below arg5 */
f32 mlspline_getLength(f32 *arg0, s32 arg1, f32 arg2, f32 arg3, s32 arg4, f32 arg5, SplineFunc arg6) {
    s32 count = 1;
    f32 span = arg3 - arg2;
    f32 scale = span * 0.16666666f;
    f32 ends;
    f32 even;
    f32 odd;
    f32 step;
    f32 length;
    f32 previous;
    s32 i;

    ends = mlspline_getSpeed(arg2, arg1, arg0, arg6) + mlspline_getSpeed(arg3, arg1, arg0, arg6);
    even = 0.0f;
    step = span * 0.5f;
    odd = mlspline_getSpeed(arg2 + step, arg1, arg0, arg6);
    length = (2.0f * even + ends + 4.0f * odd) * scale;
    previous = 2.0f * length;
    while (count < arg4 && mlAbsF(length) > 0.0f && mlAbsF((length - previous) / length) > arg5) {
        count *= 2;
        even += odd;
        scale *= 0.5f;
        odd = 0.0f;
        step *= 0.5f;
        previous = length;
        for (i = 1; i < count * 2; i += 2) {
            odd += mlspline_getSpeed(i * step + arg2, arg1, arg0, arg6);
        }
        length = (2 * even + ends + 4.0f * odd) * scale;
    }
    if (arg1 >= 4) {
        length *= arg1 - 1;
    }
    return length;
}

f32 mlspline_getFineSegmentLength(s32 arg0, f32 *arg1, f32 arg2, f32 arg3, SplineFunc arg4) {
    return mlAbsF(mlspline_getLength(arg1, arg0, arg2, arg3, 0x800, 0.001f, arg4));
}

f32 mlspline_getAbsoluteSegmentLength(s32 arg0, f32 *arg1, f32 arg2, f32 arg3, s32 arg4, SplineFunc arg5) {
    return mlAbsF(mlspline_getLength(arg1, arg0, arg2, arg3, arg4, 0.001f, arg5));
}

/* the place on the spline a distance of arg3 away from arg2, a looping spline goes from 1 back to arg4 (1 = no loop) */
f32 mlspline_advanceByDistance(s32 arg0, f32 *arg1, f32 arg2, f32 arg3, f32 arg4, SplineFunc arg5) {
    f32 delta;
    f32 next;
    f32 step;
    s32 spans;
    s32 done = FALSE;
    s32 tries;
    f32 velocity[3];
    s32 pad;
    f32 current;
    f32 length;
    f32 distance;

    if (arg0 >= 4) {
        spans = arg0 - 1;
    } else {
        spans = 1;
    }
    tries = 0;
    if (mlAbsF(arg3) < 0.01f) {
        return arg2;
    }
    arg5(arg2, arg0, arg1, velocity);
    delta = arg3 / (ml_vec3f_magnitude(velocity) * spans);
    distance = mlAbsF(arg3);
    next = arg2 + delta;
    do {
        current = next;
        if (delta > 0.0f) {
            if (next >= 1.0f) {
                if (arg4 == 1.0f) {
                    current = 1.0f;
                    length = mlspline_getLength(arg1, arg0, arg2, 1.0f, 0x400, 0.01f, arg5);
                    if (length < arg3) {
                        done = TRUE;
                    }
                } else {
                    current += arg4;
                    current -= (s32) current;
                    length = mlspline_getLength(arg1, arg0, arg2, 1.0f, 0x400, 0.01f, arg5);
                    length += mlspline_getLength(arg1, arg0, arg4, current, 0x400, 0.01f, arg5);
                }
            } else {
                length = mlspline_getLength(arg1, arg0, arg2, next, 0x400, 0.01f, arg5);
            }
        } else if (arg4 == 1.0f) {
            if (next < 0.0f) {
                current = 0.0f;
                length = mlspline_getLength(arg1, arg0, arg2, 0.0f, 0x400, 0.01f, arg5);
                if (length > arg3) {
                    done = TRUE;
                }
            } else {
                length = mlspline_getLength(arg1, arg0, arg2, next, 0x400, 0.01f, arg5);
            }
        } else {
            if (next < arg4) {
                current -= arg4;
                    current -= (s32) current;
                    current += 1.0f;
                length = mlspline_getLength(arg1, arg0, arg2, arg4, 0x400, 0.01f, arg5);
                length += mlspline_getLength(arg1, arg0, 1.0f, current, 0x400, 0.01f, arg5);
            } else {
                length = mlspline_getLength(arg1, arg0, arg2, next, 0x400, 0.01f, arg5);
            }
        }
        if (!done && mlAbsF(length - distance) > 0.01f) {
            arg5(current, arg0, arg1, velocity);
            step = (length - arg3) / (ml_vec3f_magnitude(velocity) * spans);
            next = current - step;
            if (mlAbsF(step) < 0.000001f) {
                done = TRUE;
            }
            if (delta > 0.0f) {
                if (next < arg2) {
                    next += 1.0f - arg4;
                }
            } else if (next > arg2) {
                next -= 1.0f - arg4;
            }
        } else {
            done = TRUE;
        }
        tries++;
    } while (!done && tries < 10);
    return current;
}
