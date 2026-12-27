#include "common.h"

typedef struct {
    s32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
} Struct_idglowa;

void idglowa_setVertexAlpha(s32 arg0, Vtx *src, Vtx *dst, s32 count, Struct_idglowa *data) {
    f32 alpha = data->unk4;
    Vtx *end = src + count;

    for (; src < end; src++, dst++) {
        dst->v.cn[3] = (u32)(src->v.cn[3] * alpha);
    }
}

f32 idglowa_getAmount(u8 *arg0) {
    return *(f32 *)(arg0 + 0x4);
}

void idglowa_setState(Struct_idglowa *data, s32 state) {
    if (state == 2) {
        data->unkC = 1.0f;
    }
    data->unk0 = state;
}

void idglowa_entrypoint_2(s32 arg0) 
{
}
void idglowa_init(Struct_idglowa *data, s32 value, s32 arg2, s32 arg3) {
    data->unk0 = 0;
    data->unk4 = 0.5f;
    data->unk8 = (value + 1) * 0.01f;
    idglowa_setState(data, 1);
}

extern s32 _idglowa_setVertexAlpha;
f32 time_getDelta(void);
s32 ml_timer_update(f32 *, f32);
void idglowa_setState(Struct_idglowa *, s32);
void _glid_applyRangeCallbacks(s32, s32, s32 *, Struct_idglowa *);

void idglowa_update(Struct_idglowa *arg0, s32 arg1, s32 arg2) {
    f32 temp_f14;

    temp_f14 = time_getDelta();
    if (arg0->unk0 == 1) {
        arg0->unk4 += arg0->unk8 * temp_f14;
        if (arg0->unk4 >= 1.0f) {
            arg0->unk4 = 1.0f;
            arg0->unk8 = -arg0->unk8;
        } else if (arg0->unk4 < 0.0f) {
            arg0->unk4 = 0.0f;
            arg0->unk8 = -arg0->unk8;
            idglowa_setState(arg0, 2);
            return;
        }
    }

    if ((arg0->unk0 == 2) && ml_timer_update(&arg0->unkC, temp_f14)) {
        idglowa_setState(arg0, 1);
    }
    _glid_applyRangeCallbacks(arg1, arg2, &_idglowa_setVertexAlpha, arg0);
}
