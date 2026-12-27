#include "common.h"

typedef struct {
    u8 pad0[0x4];
    f32 unk4;
} Struct_fx_splash_arg0;
s32 fxsplash_spawn(Struct_fx_splash_arg0 *, f32);



s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
extern s32 D_80800130_fxsplash;

void gctransitionDll_spawnRipple(s32 arg0) {
    _fxripple_spawnAndEmit(0);
}

void fxsplash_spawnLarge(s32 arg0) {
    s32 effect;
    effect = fxsplash_spawn((Struct_fx_splash_arg0 *)arg0, 20.0f);
    func_800BABB8(effect, 0, 0, 1.0f, &D_80800130_fxsplash);
}

s32 graphics_getWeatherEmitter(s32);
void particleEmitter_setSpawnBoxRange(s32, s16, s16, s16, s16, s16, s16);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
extern s32 D_80800144_fxsplash;
extern s32 _gctransitionDll_spawnRipple;


s32 fxsplash_spawn(Struct_fx_splash_arg0 *arg0, f32 arg1) {
    s32 temp_v0;
    s32 temp_f8;
    s32 temp_f6;

    temp_v0 = graphics_getWeatherEmitter(1);
    temp_f8 = (s32) arg1;
    temp_f6 = (s32) -arg1;
    particleEmitter_setSpawnBoxRange(temp_v0, (s16) temp_f6, 0, (s16) temp_f6, (s32) (s16) temp_f8, 0, (s32) (s16) temp_f8);
    particleEmitter_setMinHeight(temp_v0, (s16) (s32) arg0->unk4);
    particleEmitter_setPositionCallback(temp_v0, &_gctransitionDll_spawnRipple);
    return func_800BABB8(temp_v0, arg0, 0, 1.0f, &D_80800144_fxsplash);
}
