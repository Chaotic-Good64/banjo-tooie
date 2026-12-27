#include "common.h"

void _glid_applyRangeCallbacks(s32, s32, void (*)(s32, Vtx *, Vtx *, s32, f32 *), f32 *);
void _idlight_applyBrightness(s32, Vtx *, Vtx *, s32, f32 *);
f32 rand2_fBounded(f32, f32);

void idlight_applyBrightness(s32 arg0, Vtx *src, Vtx *dst, s32 count, f32 *scale) {
    f32 brightness = *scale;
    Vtx *end = &src[count];

    for (; src < end; src++, dst++) {
        dst->v.cn[0] = (u32)src->v.cn[0] * brightness;
        dst->v.cn[1] = (u32)src->v.cn[1] * brightness;
        dst->v.cn[2] = (u32)src->v.cn[2] * brightness;
    }
}

void idlight_entrypoint_1(s32 arg0) 
{
}

void idlight_init(f32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    *arg0 = 1.0f;
}

void idlight_update(f32 *arg0, s32 arg1, s32 arg2) {
    *arg0 += rand2_fBounded(-0.04f, 0.04f);
    *arg0 = (1.0f < *arg0) ? 1.0f : *arg0;
    *arg0 = (*arg0 < 0.8f) ? 0.8f : *arg0;
    _glid_applyRangeCallbacks(arg1, arg2, _idlight_applyBrightness, arg0);
}
