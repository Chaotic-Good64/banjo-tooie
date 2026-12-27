#include "fx/ripple.h"

s32 fxripple_updateSurface(f32*, s32*, s32);
s32 fxripple_spawn(s32, f32[3], s32);

extern s32 D_80800320_fxripple[];
extern s32 D_80800334_fxripple;

s32 fxripple_updateSurface(f32* arg0, s32* arg1, s32 arg2)
{
    f32 sp1C;

    *arg1 = 0;
    if (arg2 != 0)
    {
        arg0[1] += 1.0f;
    }
    else
    {
        arg2 = collision_snapToFloor(arg0, 50.0f);
        if (arg2 == 0)
        {
            return 0;
        }
    }
    if (func_800FB338(arg0, arg2, arg1, &sp1C) != 0)
    {
        arg0[1] = sp1C;
    }
    return 1;
}

s32 fxripple_spawn(s32 arg0, f32* arg1, s32 arg2)
{
    s32 sp3C;
    f32 sp30[3];
    s32 temp_v0;

    ml_vec3f_copy(sp30, arg1);
    if (fxripple_updateSurface(sp30, &sp3C, arg2) == 0)
    {
        return 0;
    }
    sp30[1] += 3.0f;
    temp_v0 = graphics_getWeatherEmitter(3);
    if (sp3C != 0)
    {
        func_800BA660(temp_v0, sp3C, sp30[1]);
    }
    else
    {
        func_800BA660(temp_v0, 0, 0);
    }
    func_800BABB8(temp_v0, sp30, NULL, 1.0f, &D_80800334_fxripple);
    func_800BABB8(temp_v0, NULL, NULL, 1.0f, D_80800320_fxripple[arg0]);
    return temp_v0;
}

void fxripple_spawnAndEmit(s32 a0, f32* a1)
{
    s32 temp_v0;

    temp_v0 = fxripple_spawn(a0, a1, 0);
    if (temp_v0 != 0)
    {
        particleEmitter_emitN(temp_v0, 1);
    }
}

void fxripple_spawnAndEmitOnSurface(s32 arg0, f32* arg1, s32 arg2)
{
    s32 temp_v0;
    temp_v0 = fxripple_spawn(arg0, arg1, arg2);
    if (temp_v0 != 0)
    {
        particleEmitter_emitN(temp_v0, 1);
    }
}

void fxripple_spawnRipple(s32 arg0, f32* arg1)
{
    fxripple_spawn(arg0, arg1, 0);
}

void fxripple_entrypoint_3(s32 arg0,f32* arg1,s32 arg2)
{
    fxripple_spawn(arg0,arg1,arg2);
}

void fxripple_setHeight(f32 arg0)
{
    particleEmitter_setHeight(graphics_getWeatherEmitter(3), (s16)(s32)arg0);
}