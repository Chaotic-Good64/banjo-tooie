#include "common.h"

void idflashbaddie_applyFlash(s32 arg0, Vtx *src, Vtx *dst, s32 count, f32 *arg4) {
    s32 delta = *arg4 * 50.0f;
    s32 color;
    Vtx *end = src + count;

    for (; src < end; src++, dst++) {
        color = src->v.cn[0] + delta;
        if (color > 0xFF) {
            color = 0xFF;
        }
        dst->v.cn[0] = color;
        color = src->v.cn[1] + delta;
        if (color > 0xFF) {
            color = 0xFF;
        }
        dst->v.cn[1] = color;
        color = src->v.cn[2] + delta;
        if (color > 0xFF) {
            color = 0xFF;
        }
        dst->v.cn[2] = color;
        
    }
}

void idflashbaddie_entrypoint_1(s32 arg0) 
{
}
void idflashbaddie_init(f32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    *arg0 = 0.0f;
}

extern s32 _idflashbaddie_applyFlash;

void idflashbaddie_update(f32 *arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;

    temp_v0 = func_80106520(arg2 - 0x64);
    if (temp_v0 != 0) {
        *arg0 = (f32) _idflasha_getAlpha(temp_v0) * 0.003921569f;
    } else {
        *arg0 = 0.0f;
    }
    _glid_applyRangeCallbacks(arg1, arg2, &_idflashbaddie_applyFlash, arg0);
}
