#include "fx/dlsmoke.h"

extern s32 D_80800050_fxdlsmoke;

s32 fxdlsmoke_spawnAtPosition(f32* arg0)
{
    return func_800BABB8(graphics_getWeatherEmitter(8), arg0, NULL, 1.0f, &D_80800050_fxdlsmoke);
}