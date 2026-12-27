#include "common.h"
#include "gameflags.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Struct_chtoxicroomprops_position;

s32 flag_getValue(GameFlag);
void flag_setValueTrue(GameFlag);
void flag_setValueFalse(GameFlag);
void func_80103110(Actor *, u32);
Actor *_subaddiefind_findActorByPropId(s32, s32);
void _chmrtannoy_playAlarmSound(void);
s32 _subaddiedialog_show(ActorMarker *, u32, u32, f32 *, u32);
f32 rand_f(void);
f32 rand_fBounded(f32, f32);
s32 _subaddiefade_getAlpha(Actor *);
void _subaddiefade_addAlpha(Actor *, s32);
s32 func_800B53A4(s32);
s32 func_800BABB8(s32, f32 *, f32 *, f32, s16 *);
void particleEmitter_setAccelerationRange(s32, s16, s16, s16, s16, s16, s16);
void particleEmitter_emitN(s32, s32);
void _capod_entrypoint_13(ActorMarker *, ActorMarker *, u32, u32);
void _glcutDll_finishMapTransition(void);
f32 time_getDelta(void);
s32 timer_reachedZero_dupe(f32 *);
f32 ml_mapNormal_f(f32, f32, f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
f32 ml_normalizeAngle_f(f32);
f32 ml_remainder_f(f32, f32);
void _subaddieaudioloop_setPitch(Actor *, f32);
void _subaddieaudioloop_setVolume(Actor *, s32);
void _subaddieaudioloop_freeActorSource(Actor *);
s32 _subaddieaudioloop_update(Actor *, f32 *, u32, s16 *);
void _subaddieaudioquick_playSound(Actor *, f32 *, s16 *);
void sfxsource_playPackedAtPosition(u32, f32 *, u32);
s32 func_800E1610(s32, f32, f32, f32 *);
void camShake_setFalloffRange(s32, f32, f32);
void func_80101FDC(Actor *, u32);
f32 actor_getModelHeight(Actor *);
void actorMarker_mark_delete(ActorMarker *);

void chtoxicroomprops_updateSpin(Actor *actor, f32 arg1);

void chtoxicroomprops_actor3EC_update(Actor *actor);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chtoxicroomprops_actor3EC_eventHandler(Actor *actor, s32 arg1, s32 arg2);
void chtoxicroomprops_actor47C_update(Actor *actor);
void *func_80108ED0();
void vec4f_zero(Actor *actor);
void chtoxicroomprops_actor416_update(Actor *actor);
void func_8010A730(Actor *, GraphicsBuffers *);
void chtoxicroomprops_actor416_init(Actor *actor);

Struct_chtoxicroomprops_position D_808009A0_chtoxicroomprops = { 1220.0f, 400.0f, 0.0f };

s16 D_808009AC_chtoxicroomprops[26] = {
    0x001D, 0x09C9, 0x0018, 0x0000, 0x000C, 0x0000, 0x002B, 0x000E,
    0x000A, 0x0064, 0x001F, 0x00FF, 0x0400, 0x1902, 0x0022, 0x0100,
    0x0133, 0x0000, 0x0000, 0x0015, 0x004C, 0x004C, 0x002B, 0x0080,
    0x0080, 0x0000,
};

s16 D_808009E0_chtoxicroomprops[4] = { 0x0013, 0x04B4, 0x0000, 0x0000 };

ActorData D_808009E8_chtoxicroomprops = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x3EC,
    /*0x4*/ 0x886,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chtoxicroomprops_actor3EC_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x1080,
    /*0x26*/ 0x2C00,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2402,
    /*0x40*/ chtoxicroomprops_actor3EC_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800A30_chtoxicroomprops = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x47C,
    /*0x4*/ 0,
    /*0x6*/ 0,
    /*0x8*/ NULL,
    /*0xC*/ chtoxicroomprops_actor47C_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x4,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ vec4f_zero,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s16 D_80800A78_chtoxicroomprops[6] = { 0x0013, 0x04C7, 0x0018, 0x0002, 0x0000, 0x0000 };

ActorData D_80800A84_chtoxicroomprops = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x416,
    /*0x4*/ 0x830,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chtoxicroomprops_actor416_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2,
    /*0x26*/ 0xC00,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chtoxicroomprops_actor416_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x402,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chtoxicroomprops_actor3EC_update(Actor *actor) {
    switch (actor->unk70_10) {
        case 1:
            func_80103110(actor, 0);
            break;
        case 2: {
            Actor *other;
            Struct_chtoxicroomprops_position position;
            s32 emitter;
            s32 angularVelocity;
            s32 angle;

            other = _subaddiefind_findActorByPropId(0x178, 0);
            if (!actor->unk74_30 && actor->rotation[1] == 193.0f) {
                actor->unk74_30 = TRUE;
                _chmrtannoy_playAlarmSound();
                _subaddiedialog_show(actor->marker, 0x133D, 7, actor->position, 0xA3);
            }
            if (rand_f() < 0.1f && _subaddiefade_getAlpha(other) > 0x50) {
                position = D_808009A0_chtoxicroomprops;
                emitter = func_800B53A4(1);
                func_800BABB8(emitter, (f32 *)&position, NULL, 10.0f, D_808009AC_chtoxicroomprops);
                angle = (actor->rotation[1] == 193.0f) ? (s32)ml_mapNormal_f(actor->actorDataf[3], 0.0f, 450.0f) * 10 : -((s32)ml_mapNormal_f(actor->actorDataf[3], 0.0f, 450.0f) * 10);
                angularVelocity = (actor->rotation[1] == 193.0f) ? (s32)ml_mapNormal_f(actor->actorDataf[3], 0.0f, 450.0f) * 10 : -((s32)ml_mapNormal_f(actor->actorDataf[3], 0.0f, 450.0f) * 10);
                particleEmitter_setAccelerationRange(emitter, 0, 0, angle, 0, 0, angularVelocity);
                particleEmitter_emitN(emitter, 1);
            }
            if (!flag_getValue(FLAG_1BC_UNK) && actor->rotation[1] == 193.0f) {
                flag_setValueTrue(FLAG_1BC_UNK);
                _capod_entrypoint_13(actor->marker, NULL, 0, 0x800);
            }
            chtoxicroomprops_updateSpin(actor, 2.0f);
            if (actor->actorDataf[3] >= 450.0f && _subaddiefade_getAlpha(other) && actor->rotation[1] == 193.0f) {
                _subaddiefade_addAlpha(other, -1);
            }
            break;
        }
    }
}

s32 chtoxicroomprops_actor3EC_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0xB:
            flag_setValueFalse(FLAG3_A04_UNK);
            flag_setValueFalse(FLAG_1BD_UNK);
            _subaddieaudioloop_freeActorSource(actor);
            _glcutDll_finishMapTransition();
            return 3;
        case 0x49:
            if (arg2 == 0x41) {
                func_80101FDC(actor, 2);
                return 1;
            }
            return 0;
        default:
            return 0;
    }
}

void chtoxicroomprops_updateSpin(Actor *actor, f32 arg1) {
    actor->actorDataf[3] += arg1;
    if (actor->actorDataf[3] > 450.0f) {
        actor->actorDataf[3] = 450.0f;
    }
    actor->unk54 = actor->rotation[2];
    actor->rotation[2] = ml_normalizeAngle_f(actor->rotation[2] + actor->actorDataf[3] * time_getDelta());
    if (actor->actorDataf[3] > 45.0f) {
        if (ml_remainder_f(actor->unk54, 90.0f) > ml_remainder_f(actor->rotation[2], 90.0f)) {
            sfxsource_playPackedAtPosition((((((s32)((s32)ml_map_f(actor->actorDataf[3], 45.0f, 450.0f, 18000.0f, 24000.0f) * 0.5f) >> 5) & 0x3FF) << 11) + (((u32)((ml_map_f(actor->actorDataf[3], 45.0f, 450.0f, 0.3f, 0.6f) + rand_fBounded(-0.02f, 0.02f)) * 1023.0f) & 0x7FF) << 21)) + 0x3FF, actor->position, 0x0BB800C8);
        }
        _subaddieaudioloop_setPitch(actor, ml_map_f(actor->actorDataf[3], 45.0f, 450.0f, 0.2f, 0.5f));
        _subaddieaudioloop_setVolume(actor, ml_map_f(actor->actorDataf[3], 45.0f, 450.0f, 18000.0f, 24000.0f));
        _subaddieaudioloop_update(actor, actor->position, 1, D_808009E0_chtoxicroomprops);
    }
}

ActorData* chtoxicroomprops_actor3EC_getActorData()
{
    return &D_808009E8_chtoxicroomprops;
}

void vec4f_zero(Actor *actor) {
    actor->actorDataf[3] = 0.0f;
    actor->rotation[2] = 0.0f;
    actor->unk54 = 0.0f;
    actor->unk58 = 10.0f;
}

void chtoxicroomprops_actor47C_update(Actor *actor) {
    if (timer_reachedZero_dupe(&actor->unk58)) {
        chtoxicroomprops_updateSpin(actor, -2.0f);
        if (actor->actorDataf[3] < 45.0f) {
            _subaddieaudioloop_freeActorSource(actor);
            actor->actorDataf[3] = 0.0f;
            actorMarker_mark_delete(actor->marker);
        }
    } else {
        chtoxicroomprops_updateSpin(actor, 4.0f);
    }
}

ActorData* chtoxicroomprops_actor47C_getActorData()
{
    return &D_80800A30_chtoxicroomprops;
}

void chtoxicroomprops_actor416_init(Actor *actor) {
    actor->actorDataf[6] = actor->position[1];
    if (!flag_getValue(FLAG_1BD_UNK)) {
        func_80101FDC(actor, 3);
    } else {
        func_80101FDC(actor, 1);
    }
}

void chtoxicroomprops_actor416_update(Actor *actor) {
    switch (actor->unk70_10) {
        case 1:
            if (flag_getValue(FLAG3_A04_UNK) || !flag_getValue(FLAG_1BD_UNK)) {
                func_80101FDC(actor, 2);
                actor->actorDataf[4] = 8.0f;
            }
            actor->position[1] = actor->actorDataf[6];
            break;
        case 2:
            if (timer_reachedZero_dupe(&actor->actorDataf[4])) {
                func_80101FDC(actor, 3);
            }
            actor->position[1] = actor->actorDataf[6] + ml_map_f(actor->actorDataf[4], 8.0f, 0.0f, 0.0f, actor_getModelHeight(actor) * 0.9f);
            break;
        case 3:
            if (flag_getValue(FLAG_1BD_UNK) && !flag_getValue(FLAG3_A04_UNK)) {
                func_80101FDC(actor, 4);
                actor->actorDataf[4] = 0.5f;
                _subaddieaudioquick_playSound(actor, actor->position, D_80800A78_chtoxicroomprops);
            }
            actor->position[1] = actor->actorDataf[6] + actor_getModelHeight(actor) * 0.9f;
            break;
        case 4: {
            f32 *position = actor->position;

            if (timer_reachedZero_dupe(&actor->actorDataf[4])) {
                camShake_setFalloffRange(func_800E1610(2, 200.0f, 0.85f, position), 1000.0f, 4000.0f);
                func_80101FDC(actor, 1);
                _subaddieaudioquick_playSound(actor, position, D_80800A78_chtoxicroomprops);
            }
            actor->position[1] = actor->actorDataf[6] + ml_map_f(actor->actorDataf[4], 0.5f, 0.0f, actor_getModelHeight(actor) * 0.9f, 0.0f);
            break;
        }
    }
}

ActorData* chtoxicroomprops_actor416_getActorData()
{
    return &D_80800A84_chtoxicroomprops;
}
