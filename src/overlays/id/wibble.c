#include "common.h"

typedef struct {
    f32 unk0[3];
    f32 unkC[3];
    s16 unk18;
    s16 unk1A;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    f32 unk28;
    f32 unk2C;
    u8 unk30;
    u8 unk31;
    u8 unk32;
    u8 unk33;
    s16 unk34;
    u8 pad36;
    u8 unk37;
} Struct_idwibble;
typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    u8 unkC;
    u8 unkD;
    s16 unkE;
} Struct_idwibble_type;

void ml_vec3s_to_vec3f(f32 *, s16 *);
s32 coords_isBoxVisible(f32 *, f32 *);
void _glid_applyRangeCallbacks(s32, s32, void *, Struct_idwibble *);
void _idwibble_applyVertices();
void _glidmake_getMeshBounds(s32, s32, s16 *, s16 *);
void ml_vec3f_copy(f32 *, f32 *);
f32 func_800136D0(f32);
f32 func_800137D4(f32);
f32 ml_vec3f_magnitude(f32 *);
f32 ml_cos2f(f32);
f32 time_getDelta(void);

f32 idwibble_getWave(Struct_idwibble *arg0, s16 *pos, f32 *out);
Struct_idwibble_type *idwibble_findType(s32 arg0);

Struct_idwibble_type D_80800770_idwibble[6] = {
    { 400.0f, 20.0f, 20.0f, 10, 1, 0 },
    { 400.0f, 20.0f, 4.0f, 50, 8, 100 },
    { 400.0f, 20.0f, 4.0f, 50, 0, 200 },
    { 400.0f, 20.0f, 4.0f, 0, 8, 300 },
    { 400.0f, 0.0f, 4.0f, 50, 8, 400 },
    { 400.0f, -200.0f, -40.0f, 50, 0, 900 },
};

f32 idwibble_getWave(Struct_idwibble *arg0, s16 *pos, f32 *out) {
    f32 dist;
    f32 wave;
    f32 scale;
    f32 vec[3];
    f32 slope;
    vec[0] = pos[0];
    vec[1] = pos[1];
    vec[2] = pos[2];
    dist = ml_vec3f_magnitude(vec);
    wave = func_800137D4(func_800136D0(arg0->unk28 * (dist - arg0->unk24))) * arg0->unk1A;
    if (arg0->unk33) {
        slope = (ml_cos2f(wave) * arg0->unk1A) * arg0->unk28;
        if (0.0001f < dist) {
            scale = slope / dist;
            out[0] = vec[0] * scale;
            out[1] = vec[2] * scale;
        } else {
            out[0] = vec[0] * slope;
            out[1] = vec[2] * slope;
        }
    }
    return wave;
}

void idwibble_applyVertices(s32 arg0, Vtx *src, Vtx *dst, s32 count, Struct_idwibble *arg4) {
    Vtx *end = count + src;
    f32 wave;
    f32 slope[2];
    s32 shade;

    for (; src < end; src++, dst++) {
        wave = idwibble_getWave(arg4, src->v.ob, slope);
        if (arg4->unk31 == 1) {
            dst->v.ob[1] = arg4->unk18 + wave + arg4->unk34;
        } else if (arg4->unk31 == 2) {
            dst->v.ob[1] = src->v.ob[1] + wave + arg4->unk34;
        }
        if (arg4->unk32 == 1) {
            shade = arg4->unk30 + wave * arg4->unk20;
            dst->v.cn[0] = (src->v.cn[0] * shade) >> 8;
            dst->v.cn[1] = (src->v.cn[1] * shade) >> 8;
            dst->v.cn[2] = (src->v.cn[2] * shade) >> 8;
        }
        if (arg4->unk33) {
            dst->v.tc[0] = src->v.tc[0] + slope[0] * arg4->unk1C;
            dst->v.tc[1] = src->v.tc[1] + slope[1] * arg4->unk1C;
        }
    }
}

void idwibble_entrypoint_1(s32 arg0) 
{
}

Struct_idwibble_type *idwibble_findType(s32 arg0) {
    s32 i;

    arg0 -= arg0 % 100;
    for (i = 0; i < 6; i++) {
        if (arg0 == D_80800770_idwibble[i].unkE) {
            return &D_80800770_idwibble[i];
        }
    }
    return D_80800770_idwibble;
}

void idwibble_init(Struct_idwibble *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    Struct_idwibble_type *type;
    s16 min[3];
    s16 max[3];
    f32 height;
    f32 zero;

    type = idwibble_findType(arg1);
    arg1 %= 100;
    _glidmake_getMeshBounds(arg2, arg3, min, max);
    arg0->unk18 = (min[1] + max[1]) / 2;
    ml_vec3s_to_vec3f(arg0->unk0, min);
    ml_vec3s_to_vec3f(arg0->unkC, max);
    arg0->unk1C = type->unkD << 6;
    arg0->unk33 = type->unkD ? TRUE : FALSE;
    zero = 0.0f;
    if (type->unk4 < zero) {
        arg0->unk1A = -type->unk4;
        arg0->unk31 = 2;
    } else if (type->unk4 > zero) {
        arg0->unk1A = type->unk4;
        arg0->unk31 = 0;
    } else {
        arg0->unk1A = (arg0->unkC[1] - arg0->unk0[1]) * 0.5f;
        arg0->unk31 = 1;
    }
    height = arg0->unk1A;
    if (zero == height) {
        arg0->unk1A = 1;
        height = arg0->unk1A;
    }
    arg0->unk20 = type->unkC / height;
    arg0->unk30 = 0xFF - type->unkC;
    arg0->unk32 = type->unkC ? TRUE : FALSE;
    arg0->unk24 = 0.0f;
    arg0->unk28 = 6.2831855f / type->unk0;
    if (type->unk8 < 0.0f) {
        arg0->unk2C = -type->unk8;
    } else {
        arg0->unk2C = arg1 * type->unk8;
    }
    arg0->unk34 = 0;
    arg0->unk37 = (arg4 != 1 && arg4 != 2) ? TRUE : FALSE;
}

void idwibble_updateVisible(Struct_idwibble *arg0, s32 arg1, s32 arg2) {
    f32 min[3];
    f32 max[3];

    arg0->unk24 += time_getDelta() * arg0->unk2C;
    ml_vec3f_copy(min, arg0->unk0);
    ml_vec3f_copy(max, arg0->unkC);
    min[1] += arg0->unk34;
    max[1] += arg0->unk34;
    if (arg0->unk37 || coords_isBoxVisible(arg0->unk0, arg0->unkC)) {
        _glid_applyRangeCallbacks(arg1, arg2, _idwibble_applyVertices, arg0);
    }
}

void idwibble_update(Struct_idwibble *arg0, s32 arg1, s32 arg2) {
    arg0->unk24 += time_getDelta() * arg0->unk2C;
    _glid_applyRangeCallbacks(arg1, arg2, _idwibble_applyVertices, arg0);
}

void idwibble_setOffset(Struct_idwibble *arg0, s16 arg1) {
    arg0->unk34 = arg1;
}
