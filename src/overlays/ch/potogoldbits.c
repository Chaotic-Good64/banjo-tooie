#include "common.h"
#include "gameflags.h"
#include "ch/switch.h"

typedef struct {
    u8 pad0[0x38];
    f32 unk38;
    u8 pad3C[0x36];
    u16 unk72;
} Struct_ch_potogoldbits_arg0;

extern s32 _chpotogoldbits_notify;

void _capod_entrypoint_13(ActorMarker*, ActorMarker*, u32, u32); 
void func_80103110(Actor*, u32);
void func_800CE8D8(s32, f32, s32);
void meter_setEmptyCallback(s32, s32, s32);
void func_800CE88C(s32, s32);
void func_80101FDC(Actor *, u32);
void _chdoormake_entrypoint_7(void *, f32);
s32 map_getReturnMap(void);
s32 _chdoormake_openToOffset(Actor*, f32, f32, f32, s32, s32);
void _chdoormake_setMotionSpeed(Actor*, f32);
void _chdoormake_setPreset(Actor*, u32);

void chpotogoldbits_actor407_init(s32 arg0);
s32 chpotogoldbits_actor407_eventHandler(Actor *arg0, s32 arg1, s32 arg2);
void chpotogoldbits_actor408_update(Actor *actor);
void chpotogoldbits_actor408_init(Actor *actor);
s32 chpotogoldbits_actor408_eventHandler(Actor *arg0, s32 arg1, s32 arg2);
void _chdoor_update(Actor *);
void chpotogoldbits_actor409_init(Struct_ch_potogoldbits_arg0 *arg0);
s32 _chdoor_eventHandler(Actor *, ActorEventId, s32);

ActorData D_80800920_chpotogoldbits = {
    /*0x0*/ 0x343,
    /*0x2*/ 0x407,
    /*0x4*/ 0x82D,
    /*0x6*/ 1,
    /*0x8*/ (void *)0x8011A220,
    /*0xC*/ _chswitch_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x808,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chpotogoldbits_actor407_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2C02,
    /*0x40*/ chpotogoldbits_actor407_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80800968_chpotogoldbits[4] = { 0x001305B9, 0x001661A8, 0x000A0100, 0x00020000 };
s32 D_80800978_chpotogoldbits[4] = { 0x001305E7, 0x00167FFF, 0x000A0100, 0x00020000 };

ActorData D_80800988_chpotogoldbits = {
    /*0x0*/ 0xAC,
    /*0x2*/ 0x408,
    /*0x4*/ 0x82F,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chpotogoldbits_actor408_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 1.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2,
    /*0x26*/ 0x4800,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chpotogoldbits_actor408_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x402,
    /*0x40*/ chpotogoldbits_actor408_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_808009D0_chpotogoldbits = {
    /*0x0*/ 0xAC,
    /*0x2*/ 0x409,
    /*0x4*/ 0x82E,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ _chdoor_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x7D0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x800,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chpotogoldbits_actor409_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2402,
    /*0x40*/ _chdoor_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chpotogoldbits_actor407_init(s32 arg0) {
    _chswitch_initWithAnimation(arg0, FLAG3_A2D_UNK);
    _chswitch_setFlags(arg0, 0x601);
}

s32 chpotogoldbits_actor407_eventHandler(Actor *arg0, s32 arg1, s32 arg2) {
    if (arg1 == 7) {
        event_sendToActorsOfType(0x408, 7, 0);
        return 1;
    }
    return _chswitch_actor33F_eventHandler(arg0, arg1, arg2);
}

ActorData* chpotogoldbits_actor407_getActorData()
{
    return &D_80800920_chpotogoldbits;
}

void chpotogoldbits_actor408_init(Actor *actor) {
    f32 coords[3];

    ml_vec3f_copy(&actor->actorDataf[4], actor->position);
    ml_vec3f_copy(actor->actorDataf, actor->position);
    if (map_getCurrent() == 0x136) {
        actor->actorDataf[1] -= 500.0f;
        actor->actorDataf[3] = 0.0f;
        actor->unk54 = 3.0f;
    } else {
        character_getCoords(character_getActiveIndex(), coords);
        if (map_getReturnMap() == 1 && actor->position[1] <= coords[1]) {
            actor->actorDataf[1] -= 2000.0f;
            actor->actorDataf[3] = 0.0f;
            actor->unk54 = 3.0f;
            func_80101FDC(actor, 9);
            func_800CE88C(0, 0);
        } else {
            actorMarker_mark_delete(actor->marker);
        }
    }
}

void chpotogoldbits_actor408_update(Actor *actor) {
    switch (actor->unk70_10) {
        case 1:
            func_80103110(actor, 0);
            break;
        case 2:
            if (!actor->unk74_30) {
                actor->unk74_30 = TRUE;
                _subaddieaudioquick_playSound(actor, actor->position, D_80800978_chpotogoldbits);
            }
            if (timer_reachedZero_dupe(&actor->actorDataf[7])) {
                func_80101FDC(actor, 3);
            }
            _subaddieaudioloop_update(actor, actor->position, 1, D_80800968_chpotogoldbits);
            break;
        case 3:
            _subaddieaudioloop_update(actor, actor->position, 1, D_80800968_chpotogoldbits);
            if (timer_reachedValueInc(&actor->actorDataf[3], actor->unk54)) {
                _subaddieaudioloop_freeActorSource(actor);
                _subaddieaudioquick_playSound(actor, actor->position, D_80800978_chpotogoldbits);
                func_80101FDC(actor, 4);
            }
            break;
        case 4:
            func_80103110(actor, 0);
            break;
        case 5:
            if (!actor->unk74_30) {
                actor->unk74_30 = TRUE;
                _subaddieaudioquick_playSound(actor, actor->position, D_80800978_chpotogoldbits);
            }
            if (timer_reachedZero_dupe(&actor->actorDataf[7])) {
                func_80101FDC(actor, 6);
            }
            _subaddieaudioloop_update(actor, actor->position, 1, D_80800968_chpotogoldbits);
            break;
        case 6:
            _subaddieaudioloop_update(actor, actor->position, 1, D_80800968_chpotogoldbits);
            if (timer_reachedZero_dupe(&actor->actorDataf[3])) {
                _subaddieaudioloop_freeActorSource(actor);
                _subaddieaudioquick_playSound(actor, actor->position, D_80800978_chpotogoldbits);
                func_80101FDC(actor, 1);
            }
            break;
        case 8:
            if (!actor->unk74_30) {
                actor->unk74_30 = TRUE;
                _subaddieaudioquick_playSound(actor, actor->position, D_80800978_chpotogoldbits);
            }
            if (timer_reachedZero_dupe(&actor->actorDataf[7])) {
                func_80101FDC(actor, 9);
            }
            break;
        case 9:
            if (timer_reachedValueInc(&actor->actorDataf[3], actor->unk54)) {
                _subaddieaudioloop_freeActorSource(actor);
                _subaddieaudioquick_playSound(actor, actor->position, D_80800978_chpotogoldbits);
                actor->unk74_30 = FALSE;
                func_80101FDC(actor, 0xA);
            }
            _subaddieaudioloop_update(actor, actor->position, 1, D_80800968_chpotogoldbits);
            break;
        case 0xA:
            if (!actor->unk74_30) {
                actor->unk74_30 = TRUE;
                _subaddieaudioquick_playSound(actor, actor->position, D_80800978_chpotogoldbits);
            }
            if (timer_reachedZero_dupe(&actor->actorDataf[7])) {
                actor->unk50 = 0.5f;
                func_80101FDC(actor, 0xB);
            }
            break;
        case 0xB:
            if (timer_reachedZero_dupe(&actor->unk50)) {
                actorMarker_mark_delete(actor->marker);
            }
            actor->alpha = ml_map_f(actor->unk50, 0.5f, 0.0f, 255.0f, 0.0f);
            break;
    }
    actor->unk58 = ml_mapEaseInOut_f(actor->actorDataf[3], 0.0f, actor->unk54, 0.0f, 1.0f);
    ml_vec3f_interpolate(actor->position, &actor->actorDataf[4], actor->actorDataf, actor->unk58);
    if (actor->actorDataf[7] != 0) {
        actor->position[1] += func_80013970(ml_map_f(actor->actorDataf[7], 0.3f, 0.0f, 0.0f, 1.0f) * 180.0f) * 20.0f;
    }
}

s32 chpotogoldbits_actor408_eventHandler(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 7:
            if (arg0->unk70_10 != 4) {
                arg0->unk74_30 = FALSE;
                _capod_entrypoint_13(arg0->marker, NULL, 3, 0x810);
                func_80103110(arg0, 1);
                arg0->actorDataf[7] = 0.3f;
                func_80101FDC(arg0, 2);
            }
            return 1;
        case 8:
            if (arg0->unk70_10 == 4) {
                arg0->unk74_30 = FALSE;
                _capod_entrypoint_13(arg0->marker, NULL, 5, 0x810);
                func_80103110(arg0, 1);
                arg0->actorDataf[7] = 0.3f;
                func_80101FDC(arg0, 5);
            }
            return 1;
        case 0x91:
            if ((s32) arg0->unk70_10 == 7) {
                func_80103110(arg0, 1);
                arg0->unk74_30 = FALSE;
                arg0->actorDataf[7] = 0.3f;
                func_80101FDC(arg0, 8);
            }
            return 1;
        case 0xB:
            if (arg2 == 3) {
                func_800CE8D8(0, arg0->unk74_7, arg0->unk74_7);
                meter_setEmptyCallback(0, (s32) &_chpotogoldbits_notify, 0);
                func_800CE88C(0, 1);
            }
            return 3;
    }
    return 0;
}

void chpotogoldbits_notify(s32 arg0, s32 arg1) {
    event_sendToActorsOfType(0x408, 8, 0);
}

ActorData* chpotogoldbits_actor408_getActorData()
{
    return &D_80800988_chpotogoldbits;
}

void chpotogoldbits_actor409_init(Struct_ch_potogoldbits_arg0 *arg0) {
    if (map_getReturnMap() == 0xD) {
        func_80101FDC(arg0, 4);
    }
    _chdoormake_openToOffset(arg0, 0, 90.0f, arg0->unk38 * 212.0f, 2, -1);
    _chdoormake_setMotionSpeed(arg0, 1.0f);
    _chdoormake_entrypoint_7(arg0, 0.5f);
    _chdoormake_setPreset(arg0, 2);
    if (((u32) arg0->unk72 >> 0xA) == 4) {
        event_sendToActor(arg0, 8, 0);
    }
}

ActorData* chpotogoldbits_actor409_getActorData()
{
    return &D_808009D0_chpotogoldbits;
}
