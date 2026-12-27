#include "fx/mumbo.h"

extern s32 D_80800060_fxmumbo;

void fxmumbo_spawn(f32* arg0, s32 arg1) {
    s32 sp24;
    s32 temp_v0;

    temp_v0 = graphics_getWeatherEmitter(0xD);
    sp24 = temp_v0;
    func_800BABB8(temp_v0, arg0, NULL, 1.0f, &D_80800060_fxmumbo);
    particleEmitter_emitN(sp24, arg1);
}