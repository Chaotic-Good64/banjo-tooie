#include "common.h"

typedef struct {
    s16 alpha;
    s16 unk2;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    f32 unk10;
    f32 unk14;
} Struct_idflasha3;
void idflasha_setPhase(Struct_idflasha3 *, s32);

void idflasha_setVertexAlpha(s32 arg0, Vtx *src, Vtx *dst, s32 count, Struct_idflasha3 *data) {
    s32 alpha = data->alpha;
    Vtx *end = src + count;

    for (; src < end; src++, dst++) {
        dst->v.cn[3] = alpha;
    }
}

s32 rand2_iBounded(s32, s32);
f32 rand2_fBounded(f32, f32);

void idflasha_setPhase(Struct_idflasha3 *arg0, s32 arg1) {
    f32 f;

    if (arg1 == 1) {
        arg0->alpha = 0;
        arg0->unk2 = rand2_iBounded(200, 255);
        arg0->unk4++;
        f = rand2_fBounded(0.08f, 0.12f);
        arg0->unk10 = f;
        arg0->unk14 = f;
    }
    if (arg1 == 0) {
        arg0->alpha = 0;
        if ((arg0->unk4 > 0) && (arg0->unk4 < arg0->unk8)) {
            arg0->unk10 = rand2_fBounded(0.1f, 0.2f);
        } else {
            arg0->unk4 = 0;
            arg0->unk8 = rand2_iBounded(1, 4);
            arg0->unk10 = rand2_fBounded(4.0f, 6.0f);
        }
    }
    arg0->unkC = arg1;
}

s16 idflasha_getAlpha(s16 *arg0) {
    return *arg0;
}

void idflasha_entrypoint_2(s32 arg0) 
{
}

void idflasha_init(Struct_idflasha3 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    arg0->alpha = 0;
    arg0->unk4 = 0;
    arg0->unk8 = 2;
    arg0->unkC = 0;
    idflasha_setPhase(arg0, 0);
}

f32 time_getDelta(void);
s32 ml_timer_update(f32 *, f32);
void _idflasha_setVertexAlpha();

void idflasha_update(Struct_idflasha3 *arg0, s32 arg1, s32 arg2) {
    f32 dt;

    dt = time_getDelta();
    if (arg0->unkC == 0) {
        if (ml_timer_update(&arg0->unk10, dt)) {
            idflasha_setPhase(arg0, 1);
        }
    }
    if (arg0->unkC == 1) {
        if (arg0->unk10 <= 0.04f) {
            arg0->alpha = (arg0->unk10 / 0.04f) * arg0->unk2;
        } else if (arg0->unk10 < arg0->unk14 - 0.04f) {
            arg0->alpha = arg0->unk2;
        } else {
            arg0->alpha = ((arg0->unk14 - arg0->unk10) / 0.04f) * arg0->unk2;
        }
        if (ml_timer_update(&arg0->unk10, dt)) {
            idflasha_setPhase(arg0, 0);
        }
    }
    _glid_applyRangeCallbacks(arg1, arg2, _idflasha_setVertexAlpha, arg0);
}
