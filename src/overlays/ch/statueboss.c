#include "common.h"
#include "gameflags.h"
#include "ca/pod.h"
#include "ch/appearfx.h"
#include "ch/exploder.h"
#include "ch/introtext.h"
#include "core1/1E2B200.h"
#include "core1/1E2F380.h"
#include "core2/1E691A0.h"
#include "core2/1E875C0.h"
#include "core2/1E93440.h"
#include "core2/1E9A960.h"
#include "core2/1EA78C0.h"
#include "core2/1EA9160.h"
#include "core2/1EAD060.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1EB5980.h"
#include "core2/1EB5E70.h"
#include "core2/1EBA250.h"
#include "core2/1EBAA10.h"
#include "core2/1EC4CC0.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECB9F0.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED4E30.h"
#include "core2/1ED68A0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDFED0.h"
#include "core2/1EE1510.h"
#include "core2/1EE27C0.h"
#include "core2/1EE5DF0.h"
#include "gc/frontend.h"
#include "gl/cutDll.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/baddieskeleton.h"
#include "su/deflect.h"

typedef struct {
    f32 unk0[3];
    f32 unkC[3];
} Struct_chstatueboss_point;

typedef struct {
    s32 unk0;
    f32 unk4;
    f32 unk8;
} Struct_chstatueboss_part;

typedef struct {
    u8 unk0[0x18];
    f32 unk18[0x16];
    f32 unk70[5];
    s16 unk84;
    s16 unk86;
    s16 unk88;
    s16 unk8A;
    ActorMarker *unk8C;
    f32 unk90[3];
    f32 unk9C;
    Struct_chstatueboss_part unkA0[6];
    f32 unkE8[3];
    Struct_chstatueboss_point unkF4;
    Struct_chstatueboss_point unk10C[4];
    Struct_chstatueboss_point unk16C[4];
    u8 unk1CC;
    u8 unk1CD;
    u8 unk1CE;
    u8 unk1CF;
    u8 unk1D0;
} Struct_chstatueboss_mem;

typedef struct {
    u8 unk0;
    u8 unk1;
} Struct_chstatueboss_265C;

typedef struct {
    f32 unk0[6];
} Struct_chstatueboss_2804;

typedef struct {
    f32 unk0[5];
} Struct_chstatueboss_281C;

s32 _chintrotext_showPending(s32);
void func_800F49A8(s32, s32);
s32 func_800AE0E8(s16);
s32 vtxList_findHitbox(void *, f32 *, f32 *, f32, s32, s32, s32, f32, s32, s32);
void *func_80103AA0(ActorMarker *);
void *modelbin_getUnk14List(void *);
s32 _subaddieaudioloop_update(Actor *, f32 *, u32, u32 *);
s32 _subaddiemarker_findPoints(Actor *, s32, s32, f32 *, s32);
void _sucoaster_clearFlag(Actor *);

void chstatueboss_resetWeakpoints(Actor *actor);
void chstatueboss_setWeakpointState(Actor *actor, s32 arg1, s32 arg2);
void chstatueboss_setState(Actor *actor, s32 arg1);
void chstatueboss_startCamera(Actor *actor, s32 arg1, s32 arg2);
void chstatueboss_stopCamera(Actor *actor);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chstatueboss_Anim;

void chstatueboss_update(Actor *actor);
void chstatueboss_draw(Actor *actor, GraphicsBuffers *arg1);
void chstatueboss_init(Actor *actor);
s32 chstatueboss_eventHandler(Actor *actor, ActorEventId arg1, s32 arg2);
s32 chstatueboss_findHitWeakpoint(ActorMarker *arg0, s32 arg1, f32 arg2, s32 arg3, s32 arg4);
void chstatueboss_handleDialogueEvent(Actor *actor, s32 arg1, s32 arg2);
void chstatueboss_hitWeakpoint(Actor *actor, ActorMarker *arg1);
void chstatueboss_spawnProjectile(Actor *actor);
void chstatueboss_spawnStatues(Actor *actor);
void chstatueboss_spawnRewardProjectiles(Actor *actor);
void chstatueboss_spawnChildActor(Actor *actor);
void chstatueboss_spawnPillars(Actor *actor);
void chstatueboss_handleExploderHit(Actor *actor);
void chstatueboss_applyBoneAnimation(Actor *actor);
void chstatueboss_playHitSound(Actor *actor);
void chstatueboss_playImpactFeedback(Actor *actor, f32 arg1);
void chstatueboss_playLoopSound(Actor *actor, s32 arg1);
void chstatueboss_playAnimationSound(Actor *actor);
void chstatueboss_updateDeflectionZones(Actor *actor);
void chstatueboss_updateWeakpointRotation(Actor *actor);
void chstatueboss_resetWeakpointRotation(Actor *actor);
void chstatueboss_updatePlayerContact(Actor *actor, s32 arg1);
void chstatueboss_refreshWeakpoints(Actor *actor);

s16 D_808025C0_chstatueboss[5][6] = {
    { 8, 9, 10, 11, 12, -1 },
    { 13, 14, 15, 16, -1, 0 },
    { 17, 18, 19, -1, 0, 0 },
    { 20, 21, -1, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0 },
};

s16 D_808025FC_chstatueboss[5][4] = {
    { -1, 0, 0, 0 },
    { 4, -1, 0, 0 },
    { 5, 6, -1, 0 },
    { 7, 8, 9, -1 },
    { 0, 0, 0, 0 },
};

s16 D_80802624_chstatueboss[6] = { 3, 4, 5, 6, 7, 0 };
f32 D_80802630_chstatueboss[5] = { 30.0f, -50.0f, 70.0f, -90.0f, 110.0f };
s16 D_80802644_chstatueboss[4] = { 4, 4, 4, 4 };
f32 D_8080264C_chstatueboss[4] = { 0.0f, 2400.0f, 2800.0f, 3200.0f };

Struct_chstatueboss_265C D_8080265C_chstatueboss[6] = {
    { 0, 53 },
    { 0, 65 },
    { 0, 64 },
    { 0, 80 },
    { 0, 81 },
    { 0, 79 },
};

s32 D_80802668_chstatueboss[2] = { 0x001304AC, 0x00020000 };

Struct_chstatueboss_Anim D_80802670_chstatueboss[27] = {
    { 0.0f, 0, 0 },
    { 2.5f, 0x309, 68 },
    { 2.5f, 0x309, 68 },
    { 2.5f, 0x309, 2 },
    { 3.6f, 0x30A, 1 },
    { 5.0f, 0x303, 514 },
    { 3.6f, 0x304, 1 },
    { 1.2f, 0x305, 68 },
    { 1.2f, 0x305, 2 },
    { 3.6f, 0x320, 1 },
    { 3.6f, 0x304, 1 },
    { 1.1f, 0x306, 68 },
    { 1.1f, 0x306, 2 },
    { 3.6f, 0x321, 1 },
    { 3.6f, 0x320, 1 },
    { 1.0f, 0x307, 68 },
    { 1.0f, 0x307, 2 },
    { 3.6f, 0x322, 1 },
    { 3.6f, 0x321, 1 },
    { 1.0f, 0x308, 68 },
    { 1.0f, 0x308, 2 },
    { 3.6f, 0x30A, 1 },
    { 3.6f, 0x322, 1 },
    { 3.6f, 0x30A, 1 },
    { 3.3f, 0x30B, 2 },
    { 0.0f, 0, 0 },
    { 3.6f, 0x304, 1 },
};

ActorData D_80802748_chstatueboss = {
    /*0x0*/ 0x1BC,
    /*0x2*/ 0x447,
    /*0x4*/ 0x7F4,
    /*0x6*/ 1,
    /*0x8*/ D_80802670_chstatueboss,
    /*0xC*/ chstatueboss_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chstatueboss_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0x752F,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x560,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0x1D4,
    /*0x32*/ 0,
    /*0x34*/ chstatueboss_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8080,
    /*0x3E*/ 0x402,
    /*0x40*/ chstatueboss_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

u32 D_80802790_chstatueboss[7] = { 0x001304CC, 0x000D00F3, 0x010C0002, 0x00000000, 0x001304F9, 0x000A00C0, 0x00020000 };
u32 D_808027AC_chstatueboss[5] = { 0x3DCCCCCD, 0x3E6147AE, 0x3EB33333, 0x3F000000, 0xBF800000 };
s16 D_808027C0_chstatueboss[4] = { 10, 14, 18, 22 };
s32 D_808027C8_chstatueboss[3] = { 0x001304F9, 0x000A00D9, 0x00020000 };
s16 D_808027D4_chstatueboss[6] = { 42, 46, 54, 66, 82, 0 };
s16 D_808027E0_chstatueboss[4] = { 8, 12, 16, 20 };

void *D_808027E8_chstatueboss[4] = {
    NULL,
    NULL,
    NULL,
    chstatueboss_findHitWeakpoint,
};

u32 D_808027F8_chstatueboss[3] = { 0x001304AD, 0x001661A8, 0x00020000 };
Struct_chstatueboss_2804 D_80802804_chstatueboss = { { 0.4f, 0.61f, 0.76f, 0.87f, 0.99f, -1.0f } };
Struct_chstatueboss_281C D_8080281C_chstatueboss = { { 0.7f, 0.6f, 0.55f, 0.5f, 0.5f } };
Struct_chstatueboss_281C D_80802830_chstatueboss = { { 32000.0f, 30000.0f, 28000.0f, 26000.0f, 25000.0f } };
s32 D_80802844_chstatueboss[3] = { 0x001304BA, 0x0002001D, 0x001E0000 };
s32 D_80802850_chstatueboss[3] = { 0x001304F9, 0x000A00C0, 0x00020000 };

s32 D_8080285C_chstatueboss[14] = {
    0x001D09DD, 0x002B0300, 0x04000022, 0x02800380, 0x04800580, 0x00150000, 0x00990019, 0x00000007,
    0x002D0064, 0x0096001F, 0xDEA77100, 0x000B0096, 0x00C80064, 0x000A0000,
};

s32 D_80802894_chstatueboss[3] = { 0x00130413, 0x00180002, 0x00000000 };

ActorData* chstatueboss_getActorData()
{
    return &D_80802748_chstatueboss;
}

void chstatueboss_init(Actor *actor) {
    Struct_chstatueboss_mem *mem;
    s32 i;
    s32 index;

    mem = actor_getAdditionalMem(actor, 0);
    if (flag_getValue(FLAG_36F_UNK) && !_glcutDll_isSpecialCutsceneActive()) {
        _chintrotext_showPending(1);
        actor_mark_delete(actor);
        return;
    }
    chstatueboss_resetWeakpoints(actor);
    actor_addFlags(actor, 0x41);
    mem->unk88 = mem->unk8A = 0;
    for (i = 0; i < 4; i++) {
        _subaddiemarker_findPoints(actor, 0x154, i + 0x32, mem->unk10C[i].unk0, 1);
    }
    _subaddiemarker_findPoints(actor, 0x320, 0x32, mem->unkF4.unk0, 1);
    _subaddiemarker_findPoints(actor, 0x320, 0x33, mem->unk16C[0].unk0, 4);
    index = character_getActiveIndex();
    if (_glcutDll_isSpecialCutsceneActive()) {
        for (i = 0; i < 4; i++) {
            chstatueboss_setWeakpointState(actor, i, 1);
        }
        func_80102424(actor, 0x1A);
        return;
    }
    if (!flag_getValue(FLAG_088_RETRY_BOSS_TARGITZAN)) {
        character_applySwapControlState(index, 1);
        character_resetDrone(index);
        func_800F49A8(index, 1);
        character_setDroneCallback(index, func_8010D5DC, actor->marker);
        character_droneToPositionAtSpeed(index, mem->unkF4.unk0, 130.0f);
        mem->unk1CD = TRUE;
        _capod_entrypoint_13(actor->marker, NULL, 0xC, 0x20);
        _chintrotext_showPending(1);
        return;
    }
    for (i = 0; i < 4; i++) {
        chstatueboss_setWeakpointState(actor, i, 1);
    }
    character_applySwapControlState(index, 1);
    character_warpToPosition(index, mem->unkF4.unk0);
    character_resetDrone(index);
    chstatueboss_setState(actor, 6);
    _subaddiedialog_show(actor->marker, 0xF41, 6, actor->position, 0xB2);
    func_80108B04(actor, 3);
    func_80108B04(actor, 4);
    mem->unk1CC = TRUE;
    mem->unk1CD = TRUE;
    _capod_entrypoint_13(actor->marker, NULL, 0x12, 0x30);
    func_800FDC28(1);
}

void chstatueboss_update(Actor *actor) {
    Struct_chstatueboss_mem *mem;
    s32 sp58;
    s32 sp54;
    s32 sp50;
    f32 sp44[3];
    f32 sp38[3];
    f32 yaw;

    mem = actor_getAdditionalMem(actor, 0);
    sp58 = FALSE;
    sp54 = 0;
    sp50 = FALSE;
    _sudeflect_updateCylinderCollisions(actor->position, 400.0f, -100.0f, 550.0f, 2);
    if ((s32)actor->unk70_10 >= 7) {
        hud_setItemValue(0xF3, 0x10 - mem->unk8A, 0);
    }
    if (!collectable_isCollected(1, 1) && _subaddieskeleton_tryGetReferencePosition(actor->marker, 0xA, sp44)) {
        if (sp44[1] < actor->position[1]) {
            sp44[1] = actor->position[1];
        }
        collectable_setJiggyActorPosition(1, 1, sp44);
    }
    switch (actor->unk70_10) {
        case 1:
            if (!flag_getValue(FLAG2_6AD_CURRENTLY_SHOWING_INTROTEXT) && !mem->unk1D0) {
                mem->unk1D0 = TRUE;
                _subaddiedialog_show(actor->marker, 0xF43, 0x44, actor->position, 0xB2);
            }
            if (mem->unk1CF && mem->unk1CE) {
                character_setControlState(character_getActiveIndex(), 0);
                chstatueboss_setState(actor, 2);
            }
            break;
        case 3:
            if (actor_isAnimAt(actor, 0.1f)) {
                chstatueboss_playHitSound(actor);
            }
            chstatueboss_playImpactFeedback(actor, 0.35f);
            if (actor_isAnimStopped(actor)) {
                _subaddiedialog_show(actor->marker, 0xF33, 6, actor->position, 0xB2);
                chstatueboss_setState(actor, 4);
            }
            break;
        case 5:
            if (_subaddieaudioquick_playAtAnimTimes(actor, actor->position, D_80802790_chstatueboss, D_808027AC_chstatueboss)) {
                camShake_play(0, 10.0f, 0.8f);
                rumble_playEven(0, 2.0f, 0.25f);
            }
            sp50 = actor_isAnimTimerInRange(actor, 0.6f, 0.99f);
            chstatueboss_playLoopSound(actor, sp50);
            if (actor_isAnimStopped(actor)) {
                _subaddiedialog_show(actor->marker, 0xF34, 6, actor->position, 0xB2);
                chstatueboss_setState(actor, 6);
            }
            break;
        case 4:
        case 6:
        case 23:
            chstatueboss_playAnimationSound(actor);
            break;
        case 7:
            if (_subaddieskeleton_getBonePosition(actor, 0x2D, sp38)) {
                yaw = ml_getYawBetween(sp38, actor->position);
                ml_translateAngleDist(sp38, yaw, 120.0f);
                _sudeflect_updateSphereCollisions(sp38, 0.0f, 250.0f, 2);
            }
            if (_subaddieskeleton_getBonePosition(actor, 0x2C, sp38)) {
                yaw = ml_getYawBetween(sp38, actor->position);
                ml_translateAngleDist(sp38, yaw, 120.0f);
                _sudeflect_updateSphereCollisions(sp38, 0.0f, 250.0f, 2);
            }
            sp54 = 1;
            sp58 = TRUE;
            break;
        case 8:
            chstatueboss_playImpactFeedback(actor, 0.65f);
            if (actor_isAnimStopped(actor)) {
                chstatueboss_setState(actor, 9);
            }
            break;
        case 9:
            chstatueboss_playAnimationSound(actor);
            sp54 = 2;
            if (!_subaddiefind_findActorByPropId(0x112, 0)) {
                chstatueboss_playHitSound(actor);
                chstatueboss_setState(actor, 11);
            }
            break;
        case 11:
            sp54 = 1;
            sp58 = TRUE;
            break;
        case 12:
            chstatueboss_playImpactFeedback(actor, 0.7f);
            if (actor_isAnimStopped(actor)) {
                chstatueboss_setState(actor, 13);
            }
            break;
        case 13:
            chstatueboss_playAnimationSound(actor);
            sp54 = 2;
            if (!_subaddiefind_findActorByPropId(0x112, 0)) {
                chstatueboss_playHitSound(actor);
                chstatueboss_setState(actor, 15);
            }
            break;
        case 15:
            sp54 = 1;
            sp58 = TRUE;
            break;
        case 16:
            chstatueboss_playImpactFeedback(actor, 0.7f);
            if (actor_isAnimStopped(actor)) {
                chstatueboss_setState(actor, 17);
            }
            break;
        case 17:
            chstatueboss_playAnimationSound(actor);
            sp54 = 2;
            if (!_subaddiefind_findActorByPropId(0x112, 0)) {
                chstatueboss_playHitSound(actor);
                chstatueboss_setState(actor, 19);
            }
            break;
        case 19:
            sp54 = 1;
            sp58 = TRUE;
            break;
        case 20:
            chstatueboss_playImpactFeedback(actor, 0.85f);
            if (actor_isAnimStopped(actor)) {
                chstatueboss_setState(actor, 21);
            }
            break;
        case 21:
            chstatueboss_updateDeflectionZones(actor);
            chstatueboss_playAnimationSound(actor);
            sp54 = 2;
            if (!_subaddiefind_findActorByPropId(0x112, 0)) {
                chstatueboss_setState(actor, 23);
            }
            break;
        case 24:
            chstatueboss_updateDeflectionZones(actor);
            if (meter_isEmpty(0)) {
                camShake_play(0, 30.0f, 0.8f);
                rumble_playEven(0, 3.0f, 0.25f);
                _chbaddiesetup_addCallbackWithFiveArgs((s32)_spawnQueue_bundleWithYaw_f32, 5, ((s32 *)actor->position)[0], ((s32 *)actor->position)[1], ((s32 *)actor->position)[2], ((s32 *)actor->rotation)[1]);
                _chexploder_queueModelAtPosition(actor, 0x7CC, actor->position, mem->unk70[4], actor->scale, 0);
                func_80108B04(actor, 2);
                flag_setValueTrue(FLAG_36F_UNK);
                func_800FDC28(0);
            }
            break;
        case 25:
            if (timer_reachedZero(&actor->unk58)) {
                _gcfrontend_resetCurrentAction();
            }
            break;
        case 10:
        case 14:
        case 18:
        case 22:
            sp54 = 2;
            break;
        case 26:
            chstatueboss_playAnimationSound(actor);
            break;
    }
    switch (sp54) {
        case 1:
            chstatueboss_updateWeakpointRotation(actor);
            break;
        case 2:
            chstatueboss_resetWeakpointRotation(actor);
            break;
    }
    if (!sp50) {
        sp50 = sp54 == 1;
    }
    chstatueboss_playLoopSound(actor, sp50);
    chstatueboss_updatePlayerContact(actor, sp58);
    chstatueboss_refreshWeakpoints(actor);
}

void *_chstatueboss_getCollisionCallbacks(void);

s32 chstatueboss_eventHandler(Actor *actor, ActorEventId arg1, s32 arg2) {
    Struct_chstatueboss_mem *mem;

    mem = actor_getAdditionalMem(actor, 0);
    switch (arg1) {
        case 0x2E:
            chstatueboss_handleDialogueEvent(actor, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
            break;
        case 0x40:
            chstatueboss_hitWeakpoint(actor, *(ActorMarker **)&arg2);
            break;
        case 0xB:
            if (arg2 == 0x10) {
                chstatueboss_setState(actor, 3);
                return 4;
            }
            return 3;
        case 0x3D:
            switch (arg2) {
                case 0:
                    chstatueboss_spawnProjectile(actor);
                    break;
                case 1:
                    chstatueboss_spawnStatues(actor);
                    break;
                case 2:
                    chstatueboss_spawnRewardProjectiles(actor);
                    break;
                case 3:
                    chstatueboss_spawnChildActor(actor);
                    break;
                case 4:
                    chstatueboss_spawnPillars(actor);
                    break;
            }
            break;
        case 0x90:
            chstatueboss_handleExploderHit(actor);
            break;
        case 0x32:
            mem->unk1CE = TRUE;
            character_setControlState(character_getActiveIndex(), 2);
            break;
        case 0x96:
            if (!game_isReplayMinigame()) {
                return 0;
            }
            _subaddiedialog_show(actor->marker, 0xCEB, 0x146, actor->position, 0xB2);
            break;
        case 0x9F:
            func_800FDC28(0);
            chstatueboss_setState(actor, D_808027C0_chstatueboss[mem->unk84]);
            break;
        case 0x9C:
            chstatueboss_applyBoneAnimation(actor);
            break;
        case 0x95:
            _subaddiecustomhits_setModelCallback(actor, _chstatueboss_getCollisionCallbacks);
            break;
        default:
            return 0;
    }
    return 1;
}

void chstatueboss_draw(Actor *actor, GraphicsBuffers *arg1) {
    Struct_chstatueboss_mem *mem = actor_getAdditionalMem(actor, 0);
    s32 i;

    for (i = 1; i < 0x16; i++) {
        modelRender_setAppendageVisibility(i, mem->unk0[i]);
    }
    func_80101870(actor, arg1);
}

void chstatueboss_resetWeakpoints(Actor *actor) {
    Struct_chstatueboss_mem *mem = actor_getAdditionalMem(actor, 0);
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        chstatueboss_setWeakpointState(actor, i, 0);
    }
    chstatueboss_setWeakpointState(actor, 4, 1);
    for (j = 0; j < 4; j++) {
        for (i = 0; D_808025C0_chstatueboss[j][i] != -1; i++) {
            s32 index = D_808025C0_chstatueboss[j][i];
            mem->unk0[index] = 2;
        }
    }
    for (i = 0; i < 5; i++) {
        mem->unk70[i] = 0.0f;
    }
    for (i = 0; i < 6; i++) {
        mem->unkA0[i].unk0 = 0;
        mem->unkA0[i].unk4 = 0.0f;
        mem->unkA0[i].unk8 = 0.0f;
    }
    for (i = 1; i < 0x16; i++) {
        mem->unk18[i] = 0.0f;
    }
    mem->unk84 = 0;
}

void chstatueboss_enablePhaseWeakpoints(Actor *actor) {
    Struct_chstatueboss_mem *mem = actor_getAdditionalMem(actor, 0);
    s32 phase = mem->unk84;
    s32 index;
    s32 i;

    for (i = 0; D_808025C0_chstatueboss[phase][i] != -1; i++) {
        index = D_808025C0_chstatueboss[phase][i];
        mem->unk0[index] = 1;
    }
}

void chstatueboss_setState(Actor *actor, s32 arg1) {
    Struct_chstatueboss_mem *mem = actor_getAdditionalMem(actor, 0);
    s32 i;

    func_80102424(actor, arg1);
    switch (arg1) {
        case 2:
            chstatueboss_startCamera(actor, 0x10, 0x30);
            event_sendToActorsOfType(0x450, 8, 0);
            break;
        case 3:
            chstatueboss_startCamera(actor, 0, 0x30);
            func_80108B04(actor, 3);
            func_800FDC28(1);
            break;
        case 5:
            for (i = 0; i < 4; i++) {
                chstatueboss_setWeakpointState(actor, i, 1);
            }
            _chintrotext_queueText(0x18B9, 4, 1, 0);
            chstatueboss_startCamera(actor, 6, 0x30);
            event_sendToActorsOfType(0x449, 7, 0);
            func_80108B04(actor, 4);
            break;
        case 8:
            mem->unk88 = 0;
            mem->unk84 = 1;
            _chexploder_queueModelAtPosition(actor, 0x7C8, actor->position, mem->unk70[0], actor->scale, 0);
            break;
        case 0xC:
            mem->unk88 = 0;
            mem->unk84 = 2;
            _chexploder_queueModelAtPosition(actor, 0x7C9, actor->position, mem->unk70[1], actor->scale, 0);
            break;
        case 0x10:
            mem->unk88 = 0;
            mem->unk84 = 3;
            _chexploder_queueModelAtPosition(actor, 0x7CA, actor->position, mem->unk70[2], actor->scale, 0);
            break;
        case 9:
            _subaddiedialog_show(actor->marker, 0xF35, 6, actor->position, 0xB2);
            chstatueboss_startCamera(actor, 0xA, 0x30);
            /* fallthrough */
        case 0xD:
        case 0x11:
        case 0x15:
            func_80108B04(actor, 1);
            break;
        case 7:
            func_800FDC28(2);
            flag_setValueTrue(FLAG_088_RETRY_BOSS_TARGITZAN);
            _gcfrontend_markEntryComplete(0x23);
            chstatueboss_stopCamera(actor);
            /* fallthrough */
        case 0xB:
        case 0xF:
        case 0x13:
            actor_enableCollision(actor);
            chstatueboss_enablePhaseWeakpoints(actor);
            break;
        case 0x14:
            mem->unk88 = 0;
            actor_disableCollision(actor);
            _chexploder_queueModelAtPosition(actor, 0x7CB, actor->position, mem->unk70[3], actor->scale, 0);
            break;
        case 0x17:
            chstatueboss_startCamera(actor, 0x14, 0x30);
            _subaddiedialog_show(actor->marker, 0xF36, 6, actor->position, 0xB2);
            break;
        case 0x18:
            _subaddieaudioquick_playSound(actor, actor->position, D_808027C8_chstatueboss);
            func_800CE88C(0, 1);
            func_800CE8D8(0, 3.0f, 3);
            break;
        case 0x19:
            actor->unk64_16 = FALSE;
            actor->unk58 = 6.0f;
            break;
    }
}

void chstatueboss_handleDialogueEvent(Actor *actor, s32 arg1, s32 arg2) {
    Struct_chstatueboss_mem *mem = actor_getAdditionalMem(actor, 0);

    switch (arg1) {
        case 0xF33:
            chstatueboss_setState(actor, 5);
            break;
        case 0xF41:
            chstatueboss_setState(actor, 7);
            break;
        case 0xF34:
            chstatueboss_setState(actor, 7);
            break;
        case 0xF36:
            chstatueboss_stopCamera(actor);
            chstatueboss_setState(actor, 0x18);
            break;
        case 0xF43:
            mem->unk1CF = TRUE;
            break;
        case 0xF35:
            chstatueboss_stopCamera(actor);
            break;
        case 0xCEB:
            if (arg2 > 0) {
                _gcfrontend_resetAction();
            } else {
                _gcfrontend_resetCurrentAction();
            }
            break;
    }
}

s16 chstatueboss_getWeakpointBone(s32 i) {
    return D_808027D4_chstatueboss[i];
}

void chstatueboss_updateWeakpointRotation(Actor *actor) {
    Struct_chstatueboss_mem *mem = actor_getAdditionalMem(actor, 0);
    s32 i;

    for (i = mem->unk84; i < 5; i++) {
        mem->unk70[i] += time_getDelta() * D_80802630_chstatueboss[i];
        mem->unk70[i] = ml_normalizeAngle_f(mem->unk70[i]);
    }
}

void chstatueboss_resetWeakpointRotation(Actor *actor) {
    Struct_chstatueboss_mem *mem = actor_getAdditionalMem(actor, 0);
    s32 i;

    for (i = mem->unk84; i < 5; i++) {
        if (!ml_isAngleWithin(mem->unk70[i], 0.0f, 5.0f)) {
            mem->unk70[i] = ml_stepAngleTowards(mem->unk70[i], 0.0f, time_getDelta() * mlAbsF(D_80802630_chstatueboss[i]));
            mem->unk70[i] = ml_normalizeAngle_f(mem->unk70[i]);
        }
    }
}

void chstatueboss_applyBoneAnimation(Actor *actor) {
    Unkfunc_800E0960_1 *model;
    Struct_chstatueboss_mem *mem;
    s32 i;

    model = (Unkfunc_800E0960_1 *)actor_getBoneOverrides(actor->marker, 0xC);
    if (model) {
        mem = actor_getAdditionalMem(actor, 0);
        for (i = 0; i < 5; i++) {
            boneList_addRotation(model, chstatueboss_getWeakpointBone(i), 1.0f, 0.0f, mem->unk70[i], 0.0f);
        }
        boneList_addScale(model, 0x52, 1.0f, 1.0f, 2.0f, 1.0f);
        for (i = 0; i < 6; i++) {
            boneList_addTranslation(model, D_8080265C_chstatueboss[i].unk1, 1.0f, 0.0f, mem->unkA0[i].unk8, 0.0f);
        }
    }
}

void chstatueboss_refreshWeakpoints(Actor *actor) {
    Struct_chstatueboss_mem *mem = actor_getAdditionalMem(actor, 0);
    s32 phase = mem->unk84;
    s32 index;
    s32 i;

    for (i = 0; D_808025C0_chstatueboss[phase][i] != -1; i++) {
        index = D_808025C0_chstatueboss[phase][i];
        if (mem->unk0[index] == 2 && timer_reachedZero(&mem->unk18[index])) {
            mem->unk0[index] = 1;
        }
    }
}

void chstatueboss_hitWeakpoint(Actor *actor, ActorMarker *arg1) {
    s32 pad[2];
    Struct_chstatueboss_mem *mem = actor_getAdditionalMem(actor, 0);
    s32 phase = mem->unk84;
    s32 target = mem->unk86;
    s32 i;

    for (i = 0; D_808025C0_chstatueboss[phase][i] != -1; i++) {
        if (target == D_808025C0_chstatueboss[phase][i]) {
            mem->unk0[target] = 2;
            mem->unk18[target] = 2.5f;
            soundEffect_play(0xE);
            mem->unk8A++;
            actorMarker_getPosition(arg1, mem->unkE8);
            mem->unk88++;
            if (mem->unk88 == (!flag_getValue(FLAG2_681_UNK) ? D_80802644_chstatueboss[phase] : 100)) {
                chstatueboss_setState(actor, D_808027E0_chstatueboss[phase]);
            }
            return;
        }
    }
}

void chstatueboss_setWeakpointState(Actor *actor, s32 arg1, s32 arg2) {
    Struct_chstatueboss_mem *mem = actor_getAdditionalMem(actor, 0);
    s32 index = D_80802624_chstatueboss[arg1];

    mem->unk0[index] = arg2;
}

void *chstatueboss_getCollisionCallbacks(void) {
    return D_808027E8_chstatueboss;
}

s32 chstatueboss_getWeakpointCollisionMask(Actor *actor) {
    Struct_chstatueboss_mem *mem = actor_getAdditionalMem(actor, 0);
    s32 phase = mem->unk84;
    s32 index;
    s32 mask = 0;
    s32 i;

    for (i = 0; D_808025C0_chstatueboss[phase][i] != -1; i++) {
        index = D_808025C0_chstatueboss[phase][i];
        if (mem->unk0[index] == 1) {
            mask |= 1 << (index + 0x1F);
        }
    }
    return -1 ^ mask;
}

s32 chstatueboss_findHitWeakpoint(ActorMarker *arg0, s32 arg1, f32 arg2, s32 arg3, s32 arg4) {
    Actor *actor = actorList_getFromMarker(arg0);
    Struct_chstatueboss_mem *mem = actor_getAdditionalMem(actor, 0);
    void *model = func_80103AA0(arg0);
    s32 pad;
    void *list;

    if (model == NULL || !func_800AE0E8(arg0->unk10)) {
        return 0;
    }
    arg4 = chstatueboss_getWeakpointCollisionMask(actor);
    list = modelbin_getUnk14List(model);
    mem->unk86 = vtxList_findHitbox(list, actor->position, actor->rotation, actor->scale, 0, animMtxList_getFromId(arg0->unk10), arg1, arg2, arg3, arg4);
    return mem->unk86;
}

void chstatueboss_updatePlayerContact(Actor *actor, s32 arg1) {
    Struct_chstatueboss_mem *mem = actor_getAdditionalMem(actor, 0);
    s32 pad;
    s32 phase = mem->unk84;
    f32 sp90[3];
    f32 yaw;
    f32 sp80[3];
    s32 i;
    s32 done;

    if (!func_800F6438(character_getActiveIndex())) {
        return;
    }
    yaw = func_8010CD28(actor);
    for (i = 0; i < 6; i++) {
        switch (mem->unkA0[i].unk0) {
            case 1:
                done = timer_reachedZero_dupe(&mem->unkA0[i].unk4);
                mem->unkA0[i].unk8 = ml_map_f(mem->unkA0[i].unk4, 0.0f, 0.6f, -2.0f, 0.0f);
                if (done) {
                    mem->unkA0[i].unk0 = 2;
                    mem->unkA0[i].unk4 = 1.2f;
                }
                break;
            case 2:
                done = timer_reachedZero_dupe(&mem->unkA0[i].unk4);
                mem->unkA0[i].unk8 = ml_map_f(mem->unkA0[i].unk4, 0.0f, 1.2f, 0.0f, -2.0f);
                if (done) {
                    mem->unkA0[i].unk0 = 0;
                }
                break;
        }
    }
    if (arg1 && player_canCachedPlayerReadInput()) {
        activePlayer_getCoords(sp80);
        for (i = 0; D_808025FC_chstatueboss[phase][i] != -1; i++) {
            s32 index = D_808025FC_chstatueboss[phase][i] - 4;

            if (timer_reachedZero(&mem->unkA0[index].unk4)) {}
            if (mem->unkA0[index].unk0 == 0 && _subaddieskeleton_tryGetReferencePosition(actor->marker, D_808025FC_chstatueboss[phase][i], sp90)
                && ml_isAngleWithin(ml_getYawBetween(actor->position, sp90), yaw, 25.0f)) {
                func_80108B04(actor, 0);
                ml_vec3f_copy(mem->unk90, sp90);
                mem->unk9C = ml_getYawBetween(sp90, sp80);
                mem->unkA0[index].unk4 = 0.6f;
                mem->unkA0[index].unk0 = 1;
            }
        }
    }
}

void chstatueboss_playImpactFeedback(Actor *actor, f32 arg1) {
    if (_subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80802790_chstatueboss, arg1)) {
        camShake_play(0, 20.0f, 0.8f);
        rumble_playEven(0, 3.0f, 0.25f);
    }
}

void chstatueboss_playLoopSound(Actor *actor, s32 arg1) {
    _subaddieaudioloop_update(actor, actor->position, arg1, D_808027F8_chstatueboss);
}

void chstatueboss_playAnimationSound(Actor *actor) {
    Struct_chstatueboss_2804 sp70 = D_80802804_chstatueboss;
    Struct_chstatueboss_281C sp5C = D_8080281C_chstatueboss;
    Struct_chstatueboss_281C sp48 = D_80802830_chstatueboss;
    s32 i;

    for (i = 0; sp70.unk0[i] != -1.0f; i++) {
        if (actor_isAnimAt(actor, sp70.unk0[i])) {
            sfxsource_setSoundListPitch(sp5C.unk0[i] + rand_fBounded(-0.05f, 0.05f));
            sfxsource_setSoundListVolume(sp48.unk0[i]);
            _subaddieaudioquick_playSound(actor, actor->position, D_80802844_chstatueboss);
            break;
        }
    }
}

void chstatueboss_playHitSound(Actor *actor) {
    _subaddieaudioquick_playSound(actor, actor->position, D_80802850_chstatueboss);
}

void chstatueboss_handleExploderHit(Actor *actor) {
    s32 distance = 0;
    Struct_chstatueboss_mem *mem;
    Actor *exploder;

    mem = actor_getAdditionalMem(actor, 0);
    exploder = actorList_getFromMarker(event_getPointerArg());
    _chexploder_setScaledCollisionRadius(exploder, 0x28);
    _chexploder_setVelocityRange(exploder, 1200.0f, 1600.0f);
    _chexploder_setParticleEffect(exploder, 1, 1.25f);
    switch (actor->unk70_10) {
        case 0x8:
            distance = 0x50;
            chstatueboss_setWeakpointState(actor, 0, 0);
            break;
        case 0xC:
            distance = 0x50;
            chstatueboss_setWeakpointState(actor, 1, 0);
            break;
        case 0x10:
            distance = 0x50;
            chstatueboss_setWeakpointState(actor, 2, 0);
            break;
        case 0x14:
            distance = 0x50;
            chstatueboss_setWeakpointState(actor, 3, 0);
            break;
        case 0x18:
            distance = 0x50;
            chstatueboss_setWeakpointState(actor, 4, 0);
            break;
    }
    _subaddieaudioquick_playSound(exploder, exploder->position, D_80802894_chstatueboss);
    particleEmitter_spawnFromCommands(exploder->position, exploder->position, 1.0f, 6, D_8080285C_chstatueboss);
    actorList_getFromMarker(mem->unk8C)->position[1] -= actor->scale * distance;
}

void chstatueboss_startCamera(Actor *actor, s32 arg1, s32 arg2) {
    Struct_chstatueboss_mem *mem = actor_getAdditionalMem(actor, 0);

    if (mem->unk1CD) {
        arg2 |= 0x2000;
        _capod_entrypoint_14();
    }
    _capod_entrypoint_13(actor->marker, NULL, arg1, arg2);
    mem->unk1CD = TRUE;
}

void chstatueboss_stopCamera(Actor *actor) {
    Struct_chstatueboss_mem *mem = actor_getAdditionalMem(actor, 0);

    if (mem->unk1CD) {
        _capod_entrypoint_14();
        mem->unk1CD = FALSE;
    }
}

void chstatueboss_spawnProjectile(Actor *actor) {
    Struct_chstatueboss_mem *mem = actor_getAdditionalMem(actor, 0);
    Actor *child;

    child = func_80108528(0x448, mem->unk90, mem->unk9C, &actor);
    child->rotation[1] = mem->unk9C;
    if (!flag_getValue(FLAG2_682_UNK)) {
        child->actorDataf[3] = D_8080264C_chstatueboss[mem->unk84];
    } else {
        child->actorDataf[3] = 10000.0f;
    }
    _subaddieaudioquick_playSound(actor, mem->unk90, D_80802668_chstatueboss);
}

void chstatueboss_spawnRewardProjectiles(Actor *actor) {
    Struct_chstatueboss_mem *mem;
    s32 i;
    f32 yaw;
    Actor *child;
    f32 sp54[3];

    mem = actor_getAdditionalMem(actor, 0);
    yaw = func_8010CD28(actor);
    for (i = 0; i < 10; i++) {
        ml_vec3f_getVecFromYaw(sp54, yaw, 50.0f);
        ml_vec3f_add(sp54, actor->position);
        sp54[1] += 100.0f;
        child = func_80108528(0x448, sp54, yaw, &actor);
        child->rotation[1] = yaw;
        child->actorDataf[3] = D_8080264C_chstatueboss[3];
        yaw += 36.0f;
    }
    _subaddieaudioquick_playSound(actor, actor->position, D_80802668_chstatueboss);
    collectable_setJiggyActorPosition(1, 1, actor->position);
    if (game_isReplayMinigame()) {
        chstatueboss_setState(actor, 0x19);
    } else {
        event_sendToActorsOfType(0x450, 7, 0);
        actor_mark_delete(actor);
    }
    actorMarker_mark_delete(mem->unk8C);
    mem->unk8C = NULL;
}

void chstatueboss_spawnChildActor(Actor *actor) {
    Struct_chstatueboss_mem *mem;
    Actor *child;

    mem = actor_getAdditionalMem(actor, 0);
    child = actor_spawnChild(0x44F, &actor);
    actor_setScale(child, actor->scale);
    mem->unk8C = child->marker;
}

void chstatueboss_spawnStatues(Actor *actor) {
    Struct_chstatueboss_mem *mem = actor_getAdditionalMem(actor, 0);
    Actor *child;
    s32 i;
    s32 count = 1;

    switch (actor->unk70_10) {
        case 0xD:
            count = 2;
            break;
        case 0x11:
            count = 3;
            break;
        case 0x15:
            count = 4;
            break;
    }
    for (i = 0; i < count; i++) {
        child = func_80108528(0x112, mem->unk10C[i].unk0, mem->unk10C[i].unkC[1], &actor);
        _chappearfx_queueSpawn(child, 0x2A, 0, 0.6f);
        actor_callInitOnce(child);
        _sucoaster_clearFlag(child);
        child->unk74_17 = FALSE;
    }
}

void chstatueboss_spawnPillars(Actor *actor) {
    Struct_chstatueboss_mem *mem = actor_getAdditionalMem(actor, 0);
    Actor *child;
    s32 i;

    for (i = 0; i < 4; i++) {
        child = actor_spawnWithYaw_f32(0x1C8, mem->unk16C[i].unk0, mem->unk16C[i].unkC[1]);
        child->unk74_7 = 0x33;
        if (!mem->unk1CC) {
            _chappearfx_spawnForActor(child, 0x20, 0, 1.0f);
        }
    }
}

void chstatueboss_updateDeflectionZones(Actor *actor) {
    f32 sp2C[3];

    if (_subaddieskeleton_getBonePosition(actor, 0x1E, sp2C)) {
        ml_translateAngleDist(sp2C, ml_getYawBetween(actor->position, sp2C), 80.0f);
        sp2C[1] = actor->position[1];
        _sudeflect_updateCylinderCollisions(sp2C, 300.0f, -50.0f, 250.0f, 2);
    }
    if (_subaddieskeleton_getBonePosition(actor, 0x10, sp2C)) {
        ml_translateAngleDist(sp2C, ml_getYawBetween(actor->position, sp2C), 80.0f);
        sp2C[1] = actor->position[1];
        _sudeflect_updateCylinderCollisions(sp2C, 300.0f, -50.0f, 250.0f, 2);
    }
}

