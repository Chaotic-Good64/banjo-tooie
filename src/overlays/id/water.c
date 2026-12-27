#include "common.h"

typedef struct {
    s16 tc[2];
    u8 pad4[0xC];
    s16 dy;
} Struct_idwater0;

typedef struct {
    s16 ob[3];
    u16 flag;
    s16 tc[2];
} Vtx_idwater0;

typedef struct {
    s16 tc[2];
    f32 unk4;
    f32 unk8;
    s16 unkC;
    s16 unkE;
    s16 dy;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
} Struct_idwater;

void _glid_applyVertexCallbacks(s32, s32, void (*)(), void *);
void _idwater_applyVertexWave();
f32 time_getDelta(void);
f32 func_800138D0(f32);
f32 func_80013970(f32);
f32 rand2_fBounded(f32, f32);

void idwater_applyVertexWave(s32 arg0, Vtx_idwater0 *src, Vtx_idwater0 *dst, Struct_idwater0 *arg3) {
    dst->ob[1] = src->ob[1] + arg3->dy;
    dst->tc[0] = src->tc[0] + arg3->tc[0];
    dst->tc[1] = src->tc[1] + arg3->tc[1];
}

s16 idwater_getHeight(u8 *arg0) {
    return *(s16 *)(arg0 + 0x10);
}

void idwater_entrypoint_2(s32 arg0) 
{
}

void idwater_init(Struct_idwater *arg0, s32 arg1, s32 arg2, s32 arg3) {
    arg0->tc[0] = 0;
    arg0->tc[1] = 0;
    arg0->unk4 = rand2_fBounded(0.0f, 1.0f);
    arg0->unk8 = arg1;
    arg0->unkC = 0;
    arg0->unkE = 0;
    arg0->dy = 0;
    arg0->unk14 = 0.0f;
    arg0->unk18 = 0.0f;
    arg0->unk1C = 0.0f;
}

void idwater_update(Struct_idwater *arg0, s32 arg1, s32 arg2) {
    f32 y;
    f32 delta;
    f32 scroll[2];
    f32 wave;

    delta = time_getDelta();
    arg0->unk4 += delta;
    scroll[0] = (150.0f * func_800138D0(arg0->unk4 * 0.2f * 180.0f) + func_80013970(arg0->unk4 * 0.08f * 180.0f) * 100.0f) * 0.8f;
    scroll[1] = (50.0f * func_80013970(arg0->unk4 * 0.5f * 180.0f) + func_800138D0(arg0->unk4 * 0.22f * 180.0f) * 100.0f) * 0.8f;
    if (scroll[0] >= 0.0f) {
        arg0->tc[0] = scroll[0] + 0.5f;
    } else {
        arg0->tc[0] = scroll[0] - 0.5f;
    }
    if (scroll[1] >= 0.0f) {
        arg0->tc[1] = scroll[1] + 0.5f;
    } else {
        arg0->tc[1] = scroll[1] - 0.5f;
    }
    wave = arg0->unk8 * 0.75f * func_800138D0(arg0->unk4 * 0.5f * 180.0f) + arg0->unk8 * 0.25f * func_80013970(arg0->unk4 * 0.11f * 180.0f);
    if (arg0->unk14 < arg0->unk1C) {
        arg0->unk18 = arg0->unk14;
        arg0->unk14 += delta;
        if (arg0->unk1C < arg0->unk14) {
            arg0->unk14 = arg0->unk1C;
        }
    }
    if (arg0->unk14 < arg0->unk1C) {
        y = arg0->unkC + arg0->unk14 / arg0->unk1C * (arg0->unkE - arg0->unkC);
    } else {
        y = arg0->unkE;
    }
    y += wave;
    if (y >= 0.0f) {
        arg0->dy = y + 0.5f;
    } else {
        arg0->dy = y - 0.5f;
    }
    _glid_applyVertexCallbacks(arg1, arg2, _idwater_applyVertexWave, arg0);
}
