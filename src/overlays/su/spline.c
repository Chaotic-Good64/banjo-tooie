#include "common.h"

typedef struct {
    /* 0x00 */ f32 unk0[4][3];
    /* 0x30 */ f32 unk30[3];
    /* 0x3C */ f32 unk3C[3];
    /* 0x48 */ f32 unk48[3];
    /* 0x54 */ f32 unk54;
    /* 0x58 */ f32 unk58;
    /* 0x5C */ f32 unk5C;
    /* 0x60 */ f32 unk60;
    /* 0x64 */ f32 unk64;
    /* 0x68 */ s16 unk68[4];
    /* 0x70 */ s16 unk70[4];
    /* 0x78 */ s16 count;
    /* 0x7A */ s16 unk7A;
    /* 0x7C */ s16 unk7C;
    /* 0x7E */ u8 unk7E[9];
    /* 0x87 */ u8 unk87[1];
    /* 0x88 */ u8 unk88;
    /* 0x89 */ u8 unk89;
    /* 0x8A */ u8 unk8A;
    /* 0x8B */ u8 unk8B;
} Struct_suspline;

void _mlspline_lerpPoints(f32, s32, f32 *, f32 *);
void _mlspline_lerpValue(f32, s32, f32 *, f32 *);
void _mlspline_evaluateQuadratic(f32, s32, f32 *, f32 *);
void _mlspline_evaluateQuadraticValue(f32, s32, f32 *, f32 *);
void _mlspline_evaluateCubicPoints(f32, s32, f32 *, f32 *);
void _mlspline_entrypoint_6();
void _mlspline_evaluateQuadraticTangent();
void _mlspline_evaluateCubicTangent();
void _mlspline_evaluateCubicValue(f32, s32, f32 *, f32 *);
f32 _mlspline_advanceByDistance(s32, void *, f32, f32, f32, void *);
u32 *actor_resizeAdditionalMem(Actor *, u32, u32);
void *actor_getAdditionalMem(Actor *, u32);
void ml_unwrapAngleSequence_vec3f(s32, f32 *);
f32 ml_map_f(f32, f32, f32, f32, f32);
void ml_vec3f_clear(f32[3]);
void ml_vec3f_copy(f32[3], f32[3]);
f32 ml_vec3f_distance(f32[3], f32[3]);
int ml_vec3f_is_equal(f32 *, f32 *);
f32 time_getDelta(void);

void suspline_initDataOffsets(Struct_suspline *);
void suspline_init(Struct_suspline *, s32, s32, s32, s32, s32);

void suspline_setPointEnabled(Struct_suspline *arg0, s32 index, s32 enable) {
    u8 *flags = &arg0->unk7E[index / 8];

    if (enable) {
        *flags |= 1 << (index & 7);
    } else {
        *flags &= ~(1 << (index & 7));
    }
}

s32 suspline_isPointEnabled(Struct_suspline *arg0, s32 index) {
    return (arg0->unk7E[index / 8] & (1 << (index & 7))) ? 1 : 0;
}

s32 suspline_isAngleEnabled(Struct_suspline *arg0, s32 index) {
    return (arg0->unk87[index / 8] & (1 << (index & 7))) ? 1 : 0;
}

s32 suspline_isComplete(Struct_suspline *arg0) {
    return arg0->unk58 >= 0.99f;
}

s32 suspline_isTimeInRange(Struct_suspline *arg0, f32 arg1) {
    if (arg0->unk5C <= arg1 && arg1 < arg0->unk58) {
        return 1;
    }
    return 0;
}

void suspline_getPoint(Struct_suspline *arg0, s32 index, f32 dst[3]) {
    ml_vec3f_copy(dst, arg0->unk0[index]);
}

f32 suspline_getValue(Struct_suspline *arg0, s32 index) {
    return arg0->unk30[index];
}

void suspline_setPosition(Struct_suspline *arg0, f32 src[3]) {
    ml_vec3f_copy(arg0->unk3C, src);
}

f32 suspline_getTime(Struct_suspline *arg0) {
    return arg0->unk58;
}

u8 suspline_hasReachedEnabledPoint(Struct_suspline *arg0) {
    return arg0->unk8B;
}

void suspline_setTime(Struct_suspline *arg0, f32 arg1) {
    arg0->unk58 = arg1;
}

void suspline_setPreviousTime(Struct_suspline *arg0, f32 arg1) {
    arg0->unk5C = arg1;
}

void *suspline_getPointData(Struct_suspline *arg0, s32 index) {
    return arg0->unk68[index] + (u8 *)arg0;
}

void *suspline_getValueData(Struct_suspline *arg0, s32 index) {
    return arg0->unk70[index] + (u8 *)arg0;
}

void suspline_setPlaybackFlags(Struct_suspline *arg0, u8 arg1) {
    arg0->unk8A = arg1;
}

f32 suspline_getSegment(Struct_suspline *arg0, f32 *arg1, s16 index[4]) {
    if (arg0->count >= 4) {
        if (arg0->unk8A & 2) {
            index[1] = *arg1 * arg0->count;
        } else {
            index[1] = *arg1 * (arg0->count - 1);
        }
        index[0] = index[1] - 1;
        index[2] = index[1] + 1;
        if (index[2] >= arg0->count) {
            if (arg0->unk8A & 2) {
                index[2] = index[2] - arg0->count;
            } else {
                index[2] = arg0->count - 1;
            }
        }
        index[3] = index[2] + 1;
        if (index[3] >= arg0->count) {
            if (arg0->unk8A & 2) {
                index[3] = index[3] - arg0->count;
            } else {
                index[3] = arg0->count - 1;
            }
        }
        if (index[0] < 0) {
            if (arg0->unk8A & 2) {
                index[0] = index[0] + arg0->count;
            } else {
                index[0] = 0;
            }
        }
        if (suspline_isPointEnabled(arg0, index[1])) {
            if (arg0->unk8A & 2) {
                *arg1 = (f32)(index[1] + 1) / arg0->count;
            } else {
                *arg1 = (f32)(index[1] + 1) / (arg0->count - 1);
            }
            arg0->unk8B = 1;
        } else {
            arg0->unk8B = 0;
        }
        if (suspline_isPointEnabled(arg0, index[2])) {
            index[3] = index[2];
        }
        if (suspline_isPointEnabled(arg0, index[0])) {
            index[0] = index[1];
        }
        if (arg0->unk8A & 2) {
            return ml_map_f(*arg1, (f32)index[1] / arg0->count, (f32)(index[1] + 1) / arg0->count, 0.333f, 0.666f);
        }
        return ml_map_f(*arg1, (f32)index[1] / (arg0->count - 1), (f32)index[2] / (arg0->count - 1), 0.333f, 0.666f);
    }
    return 0.0f;
}

void suspline_updateSpeed(Struct_suspline *arg0) {
    f32 *data;
    s16 index[4];
    f32 values[4];

    if (!(arg0->unk8A & 1)) {
        data = (f32 *)((u8 *)arg0 + arg0->unk70[arg0->unk7C]);
        if (arg0->count >= 4) {
            f32 t = suspline_getSegment(arg0, &arg0->unk58, index);
            values[0] = data[index[0]];
            values[1] = data[index[1]];
            values[2] = data[index[2]];
            values[3] = data[index[3]];
            _mlspline_evaluateCubicValue(t, 4, values, &arg0->unk60);
        } else if (arg0->count == 3) {
            _mlspline_evaluateQuadraticValue(arg0->unk58, arg0->count, data, &arg0->unk60);
        } else {
            _mlspline_lerpValue(arg0->unk58, arg0->count, data, &arg0->unk60);
        }
        if (arg0->unk54 < 0.05f) {
            arg0->unk54 = 0.05f;
        }
        arg0->unk64 = time_getDelta() * arg0->unk60;
    }
}

void suspline_updateTime(Struct_suspline *arg0) {
    void *data;

    if ((arg0->unk58 < 0.9999f) && !(arg0->unk8A & 1)) {
        data = (u8 *)arg0 + arg0->unk68[arg0->unk7A];
        if (arg0->count >= 4) {
            arg0->unk58 = _mlspline_advanceByDistance(arg0->count, data, arg0->unk58, arg0->unk64 * arg0->unk54, 1.0f, _mlspline_evaluateCubicTangent);
        } else if (arg0->count >= 3) {
            arg0->unk58 = _mlspline_advanceByDistance(arg0->count, data, arg0->unk58, arg0->unk64 * arg0->unk54, 1.0f, _mlspline_evaluateQuadraticTangent);
        } else {
            arg0->unk58 = _mlspline_advanceByDistance(arg0->count, data, arg0->unk58, arg0->unk64 * arg0->unk54, 1.0f, _mlspline_entrypoint_6);
        }
    }
}

void suspline_updateTimeByDelta(Struct_suspline *arg0, f32 arg1) {
    void *data;

    if ((arg0->unk58 < 0.9999f) && !(arg0->unk8A & 1)) {
        data = (u8 *)arg0 + arg0->unk68[arg0->unk7A];
        if (arg0->count >= 4) {
            arg0->unk58 = _mlspline_advanceByDistance(arg0->count, data, arg0->unk58, arg1, 1.0f, _mlspline_evaluateCubicTangent);
        } else if (arg0->count >= 3) {
            arg0->unk58 = _mlspline_advanceByDistance(arg0->count, data, arg0->unk58, arg1, 1.0f, _mlspline_evaluateQuadraticTangent);
        } else {
            arg0->unk58 = _mlspline_advanceByDistance(arg0->count, data, arg0->unk58, arg1, 1.0f, _mlspline_entrypoint_6);
        }
    }
}

void suspline_updateSegmentSpeed(Struct_suspline *arg0) {
    if (!suspline_isComplete(arg0) && arg0->unk64 != 0.0f) {
        if (!ml_vec3f_is_equal(arg0->unk48, arg0->unk3C)) {
            arg0->unk54 *= arg0->unk64 / ml_vec3f_distance(arg0->unk48, arg0->unk3C);
        }
    }
}

void suspline_updateValues(Struct_suspline *arg0) {
    f32 t = arg0->unk58;
    f32 *points[4];
    f32 *values[4];
    f32 fraction;
    s32 i;
    s16 index[4];
    f32 value[4];
    f32 point[4][3];

    ml_vec3f_copy(arg0->unk48, arg0->unk3C);
    for (i = 0; i < arg0->unk88; i++) {
        points[i] = (f32 *)(arg0->unk68[i] + (u8 *)arg0);
    }
    for (i = 0; i < arg0->unk89; i++) {
        values[i] = (f32 *)(arg0->unk70[i] + (u8 *)arg0);
    }
    if (arg0->count >= 4) {
        fraction = suspline_getSegment(arg0, &t, index);
        for (i = 0; i < arg0->unk88; i++) {
            ml_vec3f_copy(point[0], &points[i][index[0] * 3]);
            ml_vec3f_copy(point[1], &points[i][index[1] * 3]);
            ml_vec3f_copy(point[2], &points[i][index[2] * 3]);
            ml_vec3f_copy(point[3], &points[i][index[3] * 3]);
            if (suspline_isAngleEnabled(arg0, i)) {
                ml_unwrapAngleSequence_vec3f(4, point[0]);
            }
            _mlspline_evaluateCubicPoints(fraction, 4, point[0], arg0->unk0[i]);
        }
        for (i = 0; i < arg0->unk89; i++) {
            value[0] = values[i][index[0]];
            value[1] = values[i][index[1]];
            value[2] = values[i][index[2]];
            value[3] = values[i][index[3]];
            _mlspline_evaluateCubicValue(fraction, 4, value, &arg0->unk30[i]);
        }
    } else if (arg0->count == 3) {
        for (i = 0; i < arg0->unk88; i++) {
            _mlspline_evaluateQuadratic(t, arg0->count, points[i], arg0->unk0[i]);
        }
        for (i = 0; i < arg0->unk89; i++) {
            _mlspline_evaluateQuadraticValue(t, arg0->count, values[i], &arg0->unk30[i]);
        }
    } else {
        for (i = 0; i < arg0->unk88; i++) {
            _mlspline_lerpPoints(t, arg0->count, points[i], arg0->unk0[i]);
        }
        for (i = 0; i < arg0->unk89; i++) {
            _mlspline_lerpValue(t, arg0->count, values[i], &arg0->unk30[i]);
        }
    }
    if (t > 0.9999f) {
        t = 0.9999f;
    }
    arg0->unk58 = t;
}

void suspline_initDataOffsets(Struct_suspline *arg0) {
    s32 offset = sizeof(Struct_suspline);
    s32 i;

    for (i = 0; i < arg0->unk88; i++) {
        arg0->unk68[i] = offset;
        offset += arg0->count * 0xC;
    }
    for (i = 0; i < arg0->unk89; i++) {
        arg0->unk70[i] = offset;
        offset += arg0->count * 4;
    }
}

s32 suspline_getSize(s32 arg0, s32 arg1, s32 arg2) {
s32 size = arg1 * 0xC + arg2 * 4; return arg0 * size + 0x8C;
}

void suspline_init(Struct_suspline *arg0, s32 count, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 i;

    ml_vec3f_clear(arg0->unk3C);
    ml_vec3f_clear(arg0->unk48);
    arg0->unk60 = 0.0f;
    arg0->unk64 = 0.0f;
    for (i = 0; i < 9; i++) {
        arg0->unk7E[i] = 0;
    }
    arg0->unk7A = arg4;
    arg0->unk7C = arg5;
    arg0->count = count;
    arg0->unk88 = arg2;
    arg0->unk89 = arg3;
    arg0->unk54 = 1.0f;
    arg0->unk87[0] = 0;
    ml_vec3f_clear(arg0->unk48);
    arg0->unk58 = 0.0f;
    arg0->unk5C = -0.01f;
    arg0->unk8B = 0;
    arg0->unk8A = 0;
    suspline_initDataOffsets(arg0);
}

void suspline_initActor(Actor *actor, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    actor_resizeAdditionalMem(actor, 1, suspline_getSize(arg1, arg2, arg3));
    suspline_init(actor_getAdditionalMem(actor, 1), arg1, arg2, arg3, arg4, arg5);
}
