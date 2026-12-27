#include "common.h"
#include "gameflags.h"

Actor *actor_spawnChild(s32, Actor **);
f32 ml_map_f(f32, f32, f32, f32, f32);
f32 rand_f(void);
f32 rand_fBounded(f32, f32);
f32 time_getDelta(void);
s32 _glcutDll_isCutsceneActive(u32);
s32 _subaddieaudioquick_playAtAnimTimes(Actor *, f32 *, u32 *, f32 *);
s32 _subaddiedialog_show(ActorMarker *, u32, u32, f32 *, u32);
s32 actor_isAnimAt(Actor *, f32);
s32 controller_getButtonFrames(u8, s32);
s32 flag_getAndSetValue(s32, s32);
s32 flag_getValue(s32);
s32 activePlayer_canStartAction(s32, s32);
s32 func_8010C9B0(f32 *, s32);
s32 map_getCurrent(void);
u8 sfxsource_playSoundList(u8, f32 *, s16 *);
void _capod_entrypoint_13(ActorMarker *, ActorMarker *, u32, u32);
void _capod_entrypoint_14(void);
void _gcdialogcamera_setScaledView(f32 *, f32);
void _glcutDll_finishMapTransition(void);
void _glcutDll_startCutscene(s32, u32);
void _subaddieDll_entrypoint_4(Actor *, u32);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
void _subaddiefade_startFadeOutAndHold(Actor *);
s32 _sudeflect_updateCylinderCollisions(f32 *, f32, f32, f32, s32);
void actor_mark_delete(Actor *);
void activePlayer_pushOutOfBoxAroundPoint(f32 *, f32, f32, f32);
void func_80102424(Actor *, s32);
void actor_turnToIdealYaw(Actor *, f32);
void actor_turnToIdealPitch(Actor *, f32);
void func_80108B04(Actor *, u32);
void sfxsource_setPitch(u8, f32);

void chflysaucercrate_setState(Actor *, s32);
void chflysaucercrate_startDialogue(Actor *, s32, s32);
void chflysaucercrate_updateSound(Actor *, f32);
void chflysaucercrate_updateWobble(Actor *);
void chflysaucercrate_stabilizeRotation(Actor *);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chflysaucercrate_Anim;

void chflysaucercrate_update(Actor *actor);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chflysaucercrate_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chflysaucercrate_eventHandler(Actor *actor, s32 event, s32 arg2);

s32 D_80800CF0_chflysaucercrate[4] = { 0x00130448, 0x00180001, 0x13882710, 0x00000000 };
u32 D_80800D00_chflysaucercrate[3] = { 0x00130448, 0x00191770, 0x1F400000 };
u32 D_80800D0C_chflysaucercrate[5] = { 0x00130447, 0x000D00E6, 0x01190018, 0x00011388, 0x27100000 };

Struct_chflysaucercrate_Anim D_80800D20_chflysaucercrate[11] = {
    { 0.0f, 0, 0 },
    { 1.5f, 0x96, 9 },
    { 1.5f, 0x96, 4 },
    { 1.5f, 0x96, 4 },
    { 1.5f, 0x96, 4 },
    { 1.5f, 0x96, 4 },
    { 1.5f, 0x96, 4 },
    { 1.5f, 0x96, 4 },
    { 1.5f, 0x94, 74 },
    { 1.5f, 0x94, 132 },
    { 1.5f, 0x94, 132 },
};

ActorData D_80800D78_chflysaucercrate = {
    /*0x0*/ 0x203,
    /*0x2*/ 0x2A3,
    /*0x4*/ 0x691,
    /*0x6*/ 1,
    /*0x8*/ D_80800D20_chflysaucercrate,
    /*0xC*/ chflysaucercrate_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x7D0,
    /*0x1A*/ 0,
    /*0x1C*/ 3.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x8,
    /*0x26*/ 0x4,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chflysaucercrate_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ chflysaucercrate_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

f32 D_80800DC0_chflysaucercrate[4] = { 160.0f, 180.0f, 180.0f, 0.0f };

s16 D_80800DD0_chflysaucercrate[10] = {
    0x0206, 0x0013, 0x04E0, 0x0016, 0x3200, 0x0001, 0x00C8, 0x07D0,
    0x0000, 0x0000,
};

f32 D_80800DE4_chflysaucercrate[8] = { 0.0f, 0.1f, 0.25f, 0.38f, 0.46f, 0.63f, 0.75f, -1.0f };

f32 D_80800E04_chflysaucercrate[17] = {
    0.25f, 0.3f, 0.35f, 0.4f, 0.44f, 0.475f, 0.51f, 0.56f,
    0.58f, 0.62f, 0.66f, 0.71f, 0.76f, 0.82f, 0.88f, 0.98f,
    -1.0f,
};

ActorData* chflysaucercrate_getActorData()
{
    return &D_80800D78_chflysaucercrate;
}

void chflysaucercrate_setState(Actor *actor, s32 state) {
    func_80102424(actor, state);
    switch (actor->unk70_10) {
    case 4:
        _subaddieDll_entrypoint_4(actor, 0);
        break;
    case 3:
        flag_setValueTrue(FLAG_091_UNK);
        break;
    case 5:
        flag_setValueTrue(FLAG_093_UNK);
        _capod_entrypoint_13(actor->marker, NULL, 4, 0x2810);
        break;
    case 7:
        actor->unk50 = actor->unk54 = 0.0f;
        break;
    case 8:
        _subaddieaudioquick_playSound(actor, actor->position, D_80800CF0_chflysaucercrate);
        flag_setValueTrue(FLAG_094_UNK);
        func_80108B04(actor, 0);
        break;
    }
}

s32 chflysaucercrate_eventHandler(Actor *actor, s32 event, s32 arg2) {
    switch (event) {
    case 0xB:
        switch (arg2) {
        case 0:
            break;
        case 6:
            if (flag_getValue(FLAG_080_UNK)) {
                _capod_entrypoint_14();
                chflysaucercrate_setState(actor, 2);
                _subaddieDll_entrypoint_4(actor, 1);
                if (flag_getValue(FLAG_0B3_UNK)) {
                    _glcutDll_startCutscene(0xCA, 0x17);
                    _capod_entrypoint_13(actor->marker, NULL, 2, 0x2810);
                    return 4;
                }
                _capod_entrypoint_13(actor->marker, NULL, 0, 0x2010);
                return 4;
            }
            return 3;
        case 12:
            if (_glcutDll_isCutsceneActive(0x23)) {
                _glcutDll_finishMapTransition();
            }
            chflysaucercrate_setState(actor, 9);
            return 3;
        case 4:
            _glcutDll_finishMapTransition();
            return 3;
        case 2:
            _glcutDll_startCutscene(0xD6, 0x23);
            break;
        }
        return 3;
    case 0x2E:
        actor->unk74_30 = FALSE;
        break;
    case 0x3D:
        if (arg2 == 1) {
            actor_mark_delete(actor);
        }
        actor_spawnChild(0x2A2, &actor);
        break;
    case 0x52:
        _gcdialogcamera_setScaledView(D_80800DC0_chflysaucercrate, actor->scale);
        return 1;
    default:
        return 0;
    }
    return 1;
}

void chflysaucercrate_startDialogue(Actor *actor, s32 textId, s32 flags) {
    flags |= 4;
    _subaddiedialog_show(actor->marker, textId, flags, actor->position, 0x41);
    actor->unk74_30 = TRUE;
}

void chflysaucercrate_updateSound(Actor *actor, f32 volume) {
    if (actor->unk5F == 0) {
        actor->unk5F = sfxsource_playSoundList(0, actor->position, D_80800DD0_chflysaucercrate);
    } else {
        sfxsource_setPitch(actor->unk5F, volume);
        sfxsource_playSoundList(actor->unk5F, actor->position, NULL);
    }
}

void chflysaucercrate_update(Actor *actor) {
    if ((s32)actor->unk70_10 < 8) {
        activePlayer_pushOutOfBoxAroundPoint(actor->position, 115.0f, 175.0f, 115.0f);
        _sudeflect_updateCylinderCollisions(actor->position, 170.0f, 0.0f, 160.0f, 4);
    }
    switch (actor->unk70_10) {
    case 1:
        if (!actor->unk74_30 && func_8010C9B0(actor->position, 350) && activePlayer_canStartAction(0x4001, 0) && !flag_getValue(FLAG_080_UNK)) {
            if (!flag_getAndSetValue(FLAG_090_UNK, TRUE)) {
                chflysaucercrate_startDialogue(actor, 0xF92, 8);
            } else if (controller_getButtonFrames(0, 1)) {
                chflysaucercrate_startDialogue(actor, 0xFA5, 0);
            }
        }
        _subaddieaudioquick_playAtAnimTimes(actor, actor->position, D_80800D00_chflysaucercrate, D_80800DE4_chflysaucercrate);
        break;
    case 2:
        chflysaucercrate_updateWobble(actor);
        if (actor->position[1] < 525.0f) {
            actor->position[1] += 250.0f * time_getDelta();
        } else {
            chflysaucercrate_setState(actor, 3);
        }
        chflysaucercrate_updateSound(actor, ml_map_f(actor->position[1], 478.0f, 525.0f, 0.1f, 0.3f));
        break;
    case 3:
        chflysaucercrate_updateWobble(actor);
        if (actor->position[0] < 4750.0f) {
            actor->position[0] += 375.0f * time_getDelta();
        } else if (flag_getValue(FLAG_0B3_UNK)) {
            chflysaucercrate_setState(actor, 5);
        } else {
            chflysaucercrate_setState(actor, 4);
        }
        chflysaucercrate_updateSound(actor, ml_map_f(actor->position[1], 478.0f, 525.0f, 0.1f, 0.3f));
        break;
    case 4:
        chflysaucercrate_updateWobble(actor);
        if (!actor->unk74_30 && func_8010C9B0(actor->position, 350) && activePlayer_canStartAction(0x4001, 0)) {
            if (!flag_getAndSetValue(FLAG_092_UNK, TRUE)) {
                chflysaucercrate_startDialogue(actor, 0xF94, 8);
            } else if (controller_getButtonFrames(0, 1)) {
                chflysaucercrate_startDialogue(actor, 0xFA6, 0);
            }
        }
        chflysaucercrate_updateSound(actor, ml_map_f(actor->position[1], 478.0f, 525.0f, 0.1f, 0.3f));
        break;
    case 5:
        chflysaucercrate_updateWobble(actor);
        if (actor->position[0] < 6300.0f) {
            actor->position[0] += 375.0f * time_getDelta();
        }
        chflysaucercrate_updateSound(actor, ml_map_f(actor->position[1], 478.0f, 525.0f, 0.1f, 0.3f));
        break;
    case 6:
        actor->position[1] = ml_map_f(actor->position[2], -4000.0f, -3500.0f, 1600.0f, 1800.0f);
        chflysaucercrate_updateSound(actor, 0.3f);
        chflysaucercrate_updateWobble(actor);
        if (actor->position[2] < -2900.0f) {
            actor->position[2] += 375.0f * time_getDelta();
        } else {
            chflysaucercrate_setState(actor, 7);
        }
        break;
    case 7:
        chflysaucercrate_stabilizeRotation(actor);
        if (actor->position[1] > 1700.0f) {
            actor->position[1] -= 250.0f * time_getDelta();
        } else {
            actor->position[1] = 1700.0f;
            chflysaucercrate_setState(actor, 8);
        }
        chflysaucercrate_updateSound(actor, ml_map_f(actor->position[1], 1700.0f, 1800.0f, 0.1f, 0.3f));
        break;
    case 8:
        chflysaucercrate_stabilizeRotation(actor);
        _subaddieaudioquick_playAtAnimTimes(actor, actor->position, D_80800D0C_chflysaucercrate, D_80800E04_chflysaucercrate);
        chflysaucercrate_stabilizeRotation(actor);
        if (actor_isAnimAt(actor, 0.999f)) {
            chflysaucercrate_setState(actor, 9);
        }
        break;
    case 9:
        chflysaucercrate_stabilizeRotation(actor);
        actor->unk58 += time_getDelta();
        if (actor->unk58 > 1.5f) {
            _subaddiefade_startFadeOutAndHold(actor);
        }
        break;
    case 10:
        actor_mark_delete(actor);
        break;
    }
}

void chflysaucercrate_updateWobble(Actor *actor) {
    if (rand_f() < 0.2f) {
        actor->unk50 = rand_fBounded(-10.0f, 10.0f);
    }
    actor_turnToIdealPitch(actor, 1.0f);
    if (rand_f() < 0.2f) {
        actor->unk54 = rand_fBounded(-10.0f, 10.0f);
    }
    actor_turnToIdealYaw(actor, 1.0f);
    if (actor->rotation[2] < 10.0f) {
        actor->rotation[2] += rand_fBounded(0.0f, 2.0f);
    }
    if (-10.0f < actor->rotation[2]) {
        actor->rotation[2] += rand_fBounded(-2.0f, 0.0f);
    }
}

void chflysaucercrate_stabilizeRotation(Actor *actor) {
    actor_turnToIdealYaw(actor, 4.0f);
    actor_turnToIdealPitch(actor, 4.0f);
    if (actor->rotation[2] != 0.0f) {
        actor->rotation[2] *= 0.8f;
    }
}

void chflysaucercrate_init(Actor *actor) {
    actor->scale = 1.25f;
    switch (map_getCurrent()) {
    case 0xCA:
        if (flag_getValue(FLAG_093_UNK)) {
            actor_mark_delete(actor);
        } else if (flag_getValue(FLAG_091_UNK)) {
            actor->position[0] = 4750.0f;
            actor->position[1] = 525.0f;
            if (flag_getValue(FLAG_0B3_UNK)) {
                chflysaucercrate_setState(actor, 5);
            } else {
                chflysaucercrate_setState(actor, 4);
            }
        }
        break;
    case 0xD6:
        if (flag_getValue(FLAG_094_UNK)) {
            actor_mark_delete(actor);
            actor->unk64_16 = FALSE;
        } else if (_glcutDll_isCutsceneActive(0x23) || flag_getValue(FLAG_093_UNK)) {
            actor->position[0] = -7800.0f;
            actor->position[1] = 1600.0f;
            actor->position[2] = -4500.0f;
            _subaddieDll_entrypoint_4(actor, 1);
            chflysaucercrate_setState(actor, 6);
            if (_glcutDll_isCutsceneActive(0x23)) {
                _capod_entrypoint_13(actor->marker, NULL, 12, 0x2810);
            } else {
                _capod_entrypoint_13(actor->marker, NULL, 12, 0x2010);
            }
        } else {
            actor_mark_delete(actor);
        }
        break;
    }
}
