#include "fx/egg.h"
void *fxegg_findConfig(s32);


s32 fxegg_spawnWeatherEffect(s32, s32, f32*, f32);
void fxegg_spawnSparkle(s32, f32*, AssetId, f32);
void fxegg_spawnEffect(s32, f32*, f32);
void fxegg_spawnConfiguredSparkle(s32, f32*, f32*, AssetId, f32);

extern s32 D_80800574_fxegg;
extern s32 D_808005B0_fxegg;
extern s32 D_808005D8_fxegg;
extern s32 D_80800614_fxegg;
extern s32 D_80800630_fxegg;
extern s32 D_80800658_fxegg;

typedef struct {
    s16 key;
    s16 unk2;
    s16 unk4;
} Struct_fxegg_550;
extern Struct_fxegg_550 D_80800550_fxegg[];
void *fxegg_findConfig(s32 arg0) {
    s32 i;

    for (i = 0; D_80800550_fxegg[i].key != 0; i++) {
        if (arg0 == D_80800550_fxegg[i].key) {
            return &D_80800550_fxegg[i];
        }
    }
    return fxegg_findConfig(1);
}

void fxegg_spawnConfigured(s32 arg0, f32* arg1, f32 arg2)
{
    s32 pad;
    s16* temp_v0;
    temp_v0 = fxegg_findConfig(arg0);
    temp_v0 = fxegg_spawnWeatherEffect(temp_v0[1], temp_v0[2], arg1, arg2);
    particleEmitter_setPosition(temp_v0, arg1);
    particleEmitter_emitN(temp_v0, 5);
}

s32 fxegg_spawnWeatherEffect(s32 arg0, s32 arg1, f32* arg2, f32 arg3)
{
    s32 temp_v0;
    temp_v0 = graphics_getWeatherEmitter(arg1);
    func_800BA670(temp_v0, arg0);
    return func_800BABB8(temp_v0, arg2, arg2, arg3, &D_80800574_fxegg);
}

void fxegg_spawnSparkle(s32 arg0, f32* arg1, AssetId arg2, f32 arg3)
{
    particleEmitter_setAsset(arg0, arg2);
    func_800BABB8(arg0, arg1, NULL, arg3, &D_808005B0_fxegg);
}

s32 fxegg_spawnBlueSparkle(f32* arg0, f32 arg1)
{
    s32 temp_v0;
    temp_v0 = graphics_getWeatherEmitter(0xC);
    fxegg_spawnSparkle(temp_v0, arg0, ASSET_9E5_LIGHT_BLUE_SPARKLE, arg1);
    return temp_v0;
}

s32 fxegg_spawnWeatherBlueSparkle(f32* arg0, f32 arg1)
{
    s32 temp_v0;

    temp_v0 = graphics_getWeatherEmitter(0xB);
    fxegg_spawnSparkle(temp_v0, arg0, ASSET_9E0_BLUE_SPARKLE, arg1);
    return temp_v0;
}

void fxegg_spawnEffect(s32 arg0, f32* arg1, f32 arg2)
{
    func_800BABB8(arg0, arg1, NULL, arg2, &D_808005D8_fxegg);
}

s32 fxegg_spawnFire(f32* arg0, f32 arg1)
{
    s32 temp_v0;

    temp_v0 = graphics_getWeatherEmitter(0x13);
    fxegg_spawnEffect(temp_v0, arg0, arg1);
    return temp_v0;
}

s32 fxegg_spawnRedSparkle(f32* arg0, f32 arg1)
{
    s32 temp_v0;
    temp_v0 = graphics_getWeatherEmitter(0x21);
    fxegg_spawnSparkle(temp_v0, arg0, ASSET_9E4_RED_SPARKLE, arg1);
    return temp_v0;
}

s32 fxegg_spawnSmoke(f32* arg0, f32* arg1, f32 arg2)
{
    s32 sp34;
    f32 sp28[3];

    sp34 = _fxdlsmoke_spawnAtPosition(arg0);
    if (arg1 != NULL)
    {
        ml_getScaledVec3f(sp28, arg1, 0.15f);
        particleEmitter_setVelocityRange(sp34, sp28[0], (sp28[1] + 60.0f),sp28[2], sp28[0], (sp28[1] + 100.0f), sp28[2]);
    }
    func_800BABB8(sp34, arg0, arg0, arg2, &D_80800614_fxegg);
    return sp34;
}

s32 fxegg_spawnGoldSparkle(f32* arg0, f32 arg1, f32* arg2)
{
    s32 temp_v0;

    temp_v0 = graphics_getWeatherEmitter(0x17);
    particleEmitter_setVelocityRange(temp_v0, arg2[0], arg2[1], arg2[2], arg2[0], arg2[1], arg2[2]);
    particleEmitter_setAsset(temp_v0, ASSET_9E2_GOLD_SPARKLE);
    func_800BABB8(temp_v0, arg0, NULL, arg1, &D_80800630_fxegg);
    return temp_v0;
}

void fxegg_spawnConfiguredSparkle(s32 arg0, f32* arg1, f32* arg2, AssetId arg3, f32 arg4)
{
    particleEmitter_setVelocityRange(arg0, arg2[0], arg2[1], arg2[2], arg2[0], arg2[1], arg2[2]);
    particleEmitter_setAsset(arg0, arg3);
    func_800BABB8(arg0, arg1, NULL, arg4, &D_80800658_fxegg);
}

void fxegg_spawnDirectionalBlueSparkle(f32* arg0, f32* arg1, f32 arg2)
{
    fxegg_spawnConfiguredSparkle(graphics_getWeatherEmitter(0xB), arg0, arg1, ASSET_9E0_BLUE_SPARKLE, arg2);
}

void fxegg_spawnLightBlueSparkle(f32* arg0, f32* arg1, f32 arg2)
{
    fxegg_spawnConfiguredSparkle(graphics_getWeatherEmitter(0xC), arg0, arg1, ASSET_9E5_LIGHT_BLUE_SPARKLE, arg2);
}
