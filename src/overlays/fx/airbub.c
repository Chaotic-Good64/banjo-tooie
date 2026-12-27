#include "fx/airbub.h"

extern s32 D_80800100_fxairbub;

void fxairbub_spawnSurfaceRipple(s32 arg0,s32 arg1)
{
    _fxripple_spawnAndEmit(0, arg1);
}

s32 fxairbub_spawnBubbles(f32* arg0, f32 arg1, f32 arg2, f32 arg3)
{
    s32 temp_v0;

    temp_v0 = graphics_getWeatherEmitter(2);
    particleEmitter_setMaxHeight(temp_v0, arg2);
    particleEmitter_setSpawnBoxRange(temp_v0, -arg1, 0, -arg1, arg1, 0, arg1);
    particleEmitter_setPositionCallback(temp_v0, &_fxairbub_spawnSurfaceRipple);
    return func_800BABB8(temp_v0, arg0, 0, arg3, &D_80800100_fxairbub);
}