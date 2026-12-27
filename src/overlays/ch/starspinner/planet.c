#include "common.h"
#include "gameflags.h"

f32 time_getDelta(void);
f32 ml_moveTowards_f(f32, f32, f32);
f32 ml_normalizeAngle_f(f32);

extern ActorData D_80800260_chstarspinnerplanet;
ActorData* chstarspinnerplanet_actor334_getActorData()
{
    return &D_80800260_chstarspinnerplanet;
}
extern ActorData D_808002A8_chstarspinnerplanet;
ActorData* chstarspinnerplanet_actor335_getActorData()
{
    return &D_808002A8_chstarspinnerplanet;
}
extern s32 D_808002F0_chstarspinnerplanet;
void chstarspinnerplanet_update(u8 *arg0) {
    f32 delta;
    if (flag_getValue(0) != 0) {
        delta = time_getDelta();
        *(f32 *)(arg0 + 0x2C) = ml_moveTowards_f(*(f32 *)(arg0 + 0x2C), 20.0f, 0.5f);
        *(f32 *)(arg0 + 0x28) = ml_moveTowards_f(*(f32 *)(arg0 + 0x28), 40.0f, 0.8f);
        *(f32 *)(arg0 + 0x48) = ml_normalizeAngle_f(*(f32 *)(arg0 + 0x48) + *(f32 *)(arg0 + 0x2C) * delta);
        *(f32 *)(arg0 + 0x44) = ml_normalizeAngle_f(*(f32 *)(arg0 + 0x44) + *(f32 *)(arg0 + 0x28) * delta);
    }
    _subaddieaudioloop_update(arg0, arg0 + 4, flag_getValue(0), &D_808002F0_chstarspinnerplanet);
}

s32 _glcutDll_isSpecialCutsceneActive();
void actor_scheduleSpawn(s32, s32*, f32, s32);
void actor_disableMarkerCollision(Actor*);
void _subaddiefade_setGrayscaleColor(Actor*, s32, s32, s32);

void chstarspinnerplanet_init(s32 arg0) {
    if ((flag_getValue(FLAG_0EA_MAGIC_POWER_STAR_SPINNER) != 0) || (_glcutDll_isSpecialCutsceneActive() != 0)) {
        flag_setValueTrue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG);
    }
    actor_scheduleSpawn(0x335, arg0 + 4, 0, 0x32);
    if (map_getCurrent() != 0xE6) {
        actor_disableMarkerCollision(arg0);
    }
    _subaddiefade_setGrayscaleColor(arg0, 0xA0, 0xA0, 0xA0);
}

typedef struct {
    u8 pad0[0x2C];
    f32 unk2C;
    u8 pad30[0x18];
    f32 unk48;
} Struct_starspinner_planet_arg0;

void chstarspinnerplanet_updateRotation(Struct_starspinner_planet_arg0 *arg0) {
    f32 sp1C;
    f32 temp_f0;

    if (flag_getValue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG) != 0) {
        sp1C = time_getDelta();
        temp_f0 = ml_moveTowards_f(arg0->unk2C, 25.0f, 0.6f);
        arg0->unk2C = temp_f0;
        arg0->unk48 = ml_normalizeAngle_f(arg0->unk48 - (temp_f0 * sp1C));
    }
}


void chstarspinnerplanet_updateProgress(s32 arg0) {
    if ((flag_getValue(FLAG_0EA_MAGIC_POWER_STAR_SPINNER) != 0) || (_glcutDll_isSpecialCutsceneActive() != 0)) {
        flag_setValueTrue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG);
    }
    if (map_getCurrent() != 0xE6) {
        actor_disableMarkerCollision(arg0);
    }
    _subaddiefade_setGrayscaleColor(arg0, 0xA0, 0xA0, 0xA0);
}
