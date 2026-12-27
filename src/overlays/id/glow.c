#include "common.h"

typedef struct {
    f32 unk0;
    f32 unk4;
} Struct_id_glow_arg0;

void _glid_applyRangeCallbacks(s32, s32, void (*)(s32, Vtx *, Vtx *, s32, f32 *), Struct_id_glow_arg0 *);
void _idglow_applyBrightness(s32, Vtx *, Vtx *, s32, f32 *);
f32 time_getDelta(void);

void idglow_applyBrightness(s32 arg0, Vtx *src, Vtx *dst, s32 count, f32 *scale) {
    f32 brightness = *scale;
    Vtx *end = &src[count];

    for (; src < end; src++, dst++) {
        dst->v.cn[0] = (u32)src->v.cn[0] * brightness;
        dst->v.cn[1] = (u32)src->v.cn[1] * brightness;
        dst->v.cn[2] = (u32)src->v.cn[2] * brightness;
    }
}

void idglow_entrypoint_1(s32 arg0) 
{
}

void idglow_init(Struct_id_glow_arg0 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    arg0->unk0 = 0.5f;
    arg0->unk4 = (f32) (((f32) arg1 + 1.0f) * 0.01f);
}

void idglow_update(Struct_id_glow_arg0 *arg0, s32 arg1, s32 arg2) {
    arg0->unk0 += arg0->unk4 * time_getDelta();
    if (arg0->unk0 >= 1.0f) {
        arg0->unk0 = 1.0f;
        arg0->unk4 = -arg0->unk4;
    } else if (arg0->unk0 < 0.3f) {
        arg0->unk0 = 0.3f;
        arg0->unk4 = -arg0->unk4;
    }
    _glid_applyRangeCallbacks(arg1, arg2, _idglow_applyBrightness, arg0);
}
