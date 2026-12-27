#include "common.h"

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    u8 pad18[8];
    f32 unk20;
    f32 unk24;
    s16 unk28;
    s16 unk2A;
    f32 unk2C;
} Struct_idwave_2;

f32 func_800136D0(f32);
f32 func_8001395C(f32);
f32 func_800138BC(f32);
f32 func_800138D0(f32);
f32 func_80013970(f32);
void _glid_applyRangeCallbacks(s32, s32, void *, Struct_idwave_2 *);
void _idwave_applyVertices();
f32 time_getDelta(void);
void _glidmake_getMeshBounds(s32, s32, s16 *, s16 *);

void idwave_applyVertices(s16 arg0, Vtx *src, Vtx *dst, s32 count, Struct_idwave_2 *wave) {
    f32 phaseX = wave->unk4;
    f32 phaseZ = wave->unk8;
    f32 x = wave->unk10;
    f32 z = wave->unk14;
    f32 y = wave->unkC;
    s16 s = wave->unk28;
    s16 t = wave->unk2A;
    s32 shade;
    f32 height;
    f32 angleX;
    f32 angleZ;
    Vtx *end = src + count;

    for (; src < end; src++, dst++) {
        angleX = func_800136D0((dst->v.ob[0] - x) * 200.0f + phaseX);
        angleZ = func_800136D0((dst->v.ob[2] - z) * 200.0f + phaseZ);
        height = (func_8001395C(angleX) + func_800138BC(angleZ)) * wave->unk20;
        dst->v.ob[1] = y + height;
        shade = height / wave->unk24 * 50.0f + 205.0f;
        dst->v.cn[0] = src->v.cn[0] * shade / 0xFF;
        dst->v.cn[1] = src->v.cn[1] * shade / 0xFF;
        dst->v.cn[2] = src->v.cn[2] * shade / 0xFF;
        dst->v.tc[0] = src->v.tc[0] + s;
        dst->v.tc[1] = src->v.tc[1] + t;
    }
}

void idwave_entrypoint_1(s32 arg0) 
{
}

void idwave_init(Struct_idwave_2 *wave, s32 level, s32 arg2, s32 arg3) {
    s16 min[3];
    s16 max[3];

    _glidmake_getMeshBounds(arg2, arg3, min, max);
    wave->unk4 = 0.0f;
    wave->unk8 = 0.0f;
    wave->unk0 = 1.0f;
    wave->unkC = min[1] + (max[1] - min[1]) * 0.5f;
    wave->unk10 = min[0];
    wave->unk14 = min[2];
    wave->unk20 = (max[1] - min[1]) * 0.25f;
    wave->unk28 = 0;
    wave->unk2A = 0;
    wave->unk2C = 0.0f;
    wave->unk24 = wave->unk20 + wave->unk20;
    if (level >= 0 && level < 11) {
        wave->unk0 = level * 0.1f;
    }
}

void idwave_update(Struct_idwave_2 *wave, s32 arg1, s32 arg2) {
    f32 delta;
    f32 offset[2];
    f32 wobble;

    delta = time_getDelta();
    wave->unk2C += delta;
    wave->unk4 += delta * wave->unk0 * 3.0f;
    wave->unk8 += delta * (wave->unk0 + 0.01f) * 3.0f;
    wobble = func_800138D0(wave->unk2C * 0.2f * 180.0f);
    offset[0] = (func_80013970(wave->unk2C * 0.08f * 180.0f) * 100.0f + 150.0f * wobble) * 0.8f;
    wobble = func_80013970(wave->unk2C * 0.5f * 180.0f);
    offset[1] = (func_800138D0(wave->unk2C * 0.22f * 180.0f) * 100.0f + 50.0f * wobble) * 0.8f;
    if (offset[0] >= 0.0f) {
        wave->unk28 = offset[0] + 0.5f;
    } else {
        wave->unk28 = offset[0] - 0.5f;
    }
    if (offset[1] >= 0.0f) {
        wave->unk2A = offset[1] + 0.5f;
    } else {
        wave->unk2A = offset[1] - 0.5f;
    }
    _glid_applyRangeCallbacks(arg1, arg2, _idwave_applyVertices, wave);
}
