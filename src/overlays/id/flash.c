#include "common.h"

void idflash_applyFlash(s32 arg0, Vtx *src, Vtx *dst, s32 count, f32 *arg4) {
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

void idflash_entrypoint_1(s32 arg0) 
{
}
void idflash_init(f32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    *arg0 = 0.0f;
}

extern s32 _idflash_applyFlash;

void idflash_update(f32 *arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;

    temp_v0 = _idworld_getFlashData(arg2 - 0x64);
    if (temp_v0 != 0) {
        *arg0 = (f32) _idflasha_getAlpha(temp_v0) * 0.003921569f;
    } else {
        *arg0 = 0.0f;
    }
    _glid_applyRangeCallbacks(arg1, arg2, &_idflash_applyFlash, arg0);
}
