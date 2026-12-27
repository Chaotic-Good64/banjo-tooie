#include "ch/dino/boss.h"

#include "gameflags.h"
#include "maps.h"
#include "ch/appearfx.h"
#include "ch/introtext.h"
#include "core1/1E2B200.h"
#include "core1/1E2F380.h"
#include "core2/1E691A0.h"
#include "core2/1E7E9A0.h"
#include "core2/1E99980.h"
#include "core2/1E9E480.h"
#include "core2/1EA0210.h"
#include "core2/1EA1DA0.h"
#include "core2/1EA9160.h"
#include "core2/1EAD060.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1EB5980.h"
#include "core2/1EBAA10.h"
#include "core2/1EC3810.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ECB0F0.h"
#include "core2/1ED68A0.h"
#include "core2/1EDA900.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC070.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDED00.h"
#include "core2/1EE1510.h"
#include "core2/1EE27C0.h"
#include "core2/1EE4020.h"
#include "core2/1EE5DF0.h"
#include "gc/cubesearch.h"
#include "gc/frontend.h"
#include "gl/cutDll.h"
#include "su/baddiedialog.h"
#include "su/baddiefind.h"
#include "su/baddieskeleton.h"

typedef struct {
    f32 duration;
    s16 animId;
    u16 unk6;
} Struct_chdinoboss_Anim;

typedef struct {
    s16 textId;
    s16 choice;
} Struct_chdinoboss_message;

typedef struct {
    s16 unk0;
    s16 unk2;
    f32 unk4[20][3];
    s16 unkF4[8];
    f32 unk104[3];
    f32 unk110[3];
    s16 unk11C;
    s16 unk11E;
    s32 unk120;
    f32 unk124;
    u32 unk128_31 : 1;
    u32 unk128_30 : 1;
    u32 unk128_28 : 2;
    u32 unk128_27 : 1;
    u32 unk128_16 : 11;
    u8 unk12A;
    u8 unk12B;
    f32 unk12C;
    f32 unk130;
    f32 unk134;
    s16 unk138;
    s16 unk13A;
    s16 unk13C;
    s16 unk13E;
    f32 unk140;
    f32 unk144;
    f32 unk148[3];
    f32 unk154[3];
    f32 unk160;
    s16 unk164;
    f32 unk168;
    f32 unk16C[3];
} Struct_chdinoboss_mem;

void _chintrotext_showPending(s32);
void _subaddiemulti_pushPlayersToRadius(f32 *, f32);
void _subaddieskeleton_getReferencePosition(Actor *, s32, f32 *);
void chdinoboss_actor36F_init(Actor *);
void chdinoboss_actor36F_update(Actor *);
s32 chdinoboss_actor36F_eventHandler(Actor *, s32, s32);
s32 chdinoboss_getHitCount(void);
void chdinoboss_updateAttackState(Actor *, s32);
void chdinoboss_startAttack(Actor *, s32);
void chdinoboss_setState(Actor *, s32);
void chdinoboss_updateDialogue(Actor *, s32, s32);
void chdinoboss_initPosition(Actor *);
void chdinoboss_offsetFromAttackTarget(Actor *, f32, f32);
void chdinoboss_updateAttackSounds(Actor *);
void chdinoboss_playAttackSound(Actor *);
void chdinoboss_playMovementSound(Actor *);
void chdinoboss_playFootstepSound(Actor *);
void chdinoboss_playImpactSound(Actor *);
void chdinoboss_updateRoarSound(Actor *);
void chdinoboss_playShortSound(Actor *);
void chdinoboss_spawnBoulder(Actor *);
void chdinoboss_getPlayerTarget(Actor *, f32 *);
void chdinoboss_shuffleDistantPositions(Actor *);
s32 chdinoboss_getAttackCount(Actor *);
f32 chdinoboss_getAttackScale(Actor *);
void chdinoboss_updateHud(Actor *);
void chdinoboss_turnToTarget(Actor *, s32);
void chdinoboss_updateAim(Actor *);
void chdinoboss_getCameraTransform(f32 *, f32 *);
void chdinoboss_setCameraTransform(f32 *, f32 *);
void chdinoboss_setAllCameraModes(s32);
void chdinoboss_updateCameraMode(Actor *, s32, s32);
void chdinoboss_updateCameraPosition(Actor *, f32 *, f32 *);
void chdinoboss_startCamera(Actor *, s32, s32);
void chdinoboss_stopCamera(Actor *);
void chdinoboss_pushPlayerOut(Actor *);
void chdinoboss_actor3D8_init(Actor *);
void chdinoboss_actor3D8_update(Actor *);
s32 chdinoboss_actor3D8_eventHandler(Actor *, s32, s32);
void chdinoboss_spawnIntroActor(Actor *, s32);

f32 D_80802A20_chdinoboss[3] = { 300.0f, 10.0f, -150.0f };
u32 D_80802A2C_chdinoboss[2] = { 0x00130417, 0x00020000 };
s32 D_80802A34_chdinoboss[5] = { 0x00130538, 0x00020016, 0x7530000D, 0x00F3010C, 0x00000000 };
u32 D_80802A48_chdinoboss[4] = { 0x001303FF, 0x000D0073, 0x008C0002, 0x00000000 };
s32 D_80802A58_chdinoboss[4] = { 0x00130539, 0x00020018, 0x000D00F3, 0x010C0000 };

Struct_chdinoboss_Anim D_80802A68_chdinoboss[27] = {
    { 0.0f, 0, 0 },
    { 9.8f, 0x163, 1 },
    { 9.8f, 0x163, 1 },
    { 9.8f, 0x163, 1 },
    { 9.8f, 0x163, 1 },
    { 2.0f, 0x162, 2 },
    { 4.4f, 0x161, 769 },
    { 4.8f, 0x161, 1 },
    { 1.0f, 0x15F, 66 },
    { 4.4f, 0x161, 1 },
    { 0.45f, 0x160, 1 },
    { 4.4f, 0x161, 1 },
    { 1.0f, 0x15F, 66 },
    { 4.4f, 0x161, 1 },
    { 4.4f, 0x161, 1 },
    { 4.4f, 0x161, 1 },
    { 0.9f, 0x15E, 1 },
    { 1.0f, 0x15D, 770 },
    { 11.73f, 0x1C1, 1 },
    { 11.73f, 0x1C1, 1 },
    { 7.23f, 0x1F7, 1 },
    { 7.23f, 0x1F7, 1 },
    { 0.5f, 0x15C, 2 },
    { 0.5f, 0x15C, 2 },
    { 9.8f, 0x163, 1 },
    { 4.4f, 0x161, 1 },
    { 9.8f, 0x163, 1 },
};

ActorData D_80802B40_chdinoboss = {
    /*0x0*/ 0x2FA,
    /*0x2*/ 0x36F,
    /*0x4*/ 0x6DA,
    /*0x6*/ 1,
    /*0x8*/ D_80802A68_chdinoboss,
    /*0xC*/ chdinoboss_actor36F_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x1,
    /*0x26*/ 0x568,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0x178,
    /*0x32*/ 0,
    /*0x34*/ chdinoboss_actor36F_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8021,
    /*0x3E*/ 0x420,
    /*0x40*/ chdinoboss_actor36F_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80802B88_chdinoboss = {
    /*0x0*/ 0x9F,
    /*0x2*/ 0x3D8,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chdinoboss_actor3D8_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chdinoboss_actor3D8_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x602,
    /*0x40*/ chdinoboss_actor3D8_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80802BD0_chdinoboss[7] = { 0x000009C4, 0x000017B7, 0x00000601, 0x120B0000, 0x00570000, 0x000E2228, 0x15000000 };
s32 D_80802BEC_chdinoboss[2] = { 0x001304AA, 0x00020000 };
s32 D_80802BF4_chdinoboss[4] = { 0x00130535, 0x0002000D, 0x00F3010C, 0x00000000 };
s32 D_80802C04_chdinoboss[4] = { 0x00130534, 0x00020018, 0x000D00F3, 0x010C0000 };
f32 D_80802C14_chdinoboss[5] = { 0.045f, 0.088f, 0.138f, 0.185f, -1.0f };
f32 D_80802C28_chdinoboss[3] = { 0.3f, 0.37f, -1.0f };
f32 D_80802C34_chdinoboss[3] = { 0.75f, 0.92f, -1.0f };
f32 D_80802C40_chdinoboss[3] = { 0.3f, 0.65f, -1.0f };
f32 D_80802C4C_chdinoboss[7] = { 0.01f, 0.18f, 0.35f, 0.52f, 0.68f, 0.84f, -1.0f };
u32 D_80802C68_chdinoboss[4] = { 0x00130512, 0x0002000D, 0x00C000D9, 0x00000000 };
u32 D_80802C78_chdinoboss[4] = { 0x00130551, 0x0002000D, 0x00F3010C, 0x00000000 };
f32 D_80802C88_chdinoboss[4] = { 0.44f, 0.5f, 0.56f, -1.0f };
u32 D_80802C98_chdinoboss[4] = { 0x00130535, 0x0002000D, 0x009900B3, 0x00000000 };
f32 D_80802CA8_chdinoboss[3] = { -6700.0f, 1300.0f, -4400.0f };

ActorData* chdinoboss_actor36F_getActorData(void)
{
    return &D_80802B40_chdinoboss;
}

ActorData*chdinoboss_actor3D8_getActorData(void) {
    return &D_80802B88_chdinoboss;
}

void chdinoboss_actor36F_init(Actor *actor) {
    Prop *sp40[20];
    Struct_chdinoboss_mem *mem;
    s32 i;

    mem = actor_getAdditionalMem(actor, 0);
    actor_setScale(actor, actor->scale * 1.25f);
    ml_vec3f_copy(mem->unk104, actor->position);
    mem->unk138 = 0;
    mem->unk164 = 1;
    flag_setValueFalse(FLAG0_001_STATE_CANARY_MARY_CAGE_BROKEN);
    actor->unk5C[2] = 0x1E;
    mem->unk11C = actor->unk5C[2];
    mem->unk138 = 0;
    actor_setFlags(actor, 0x40);
    actor_setMarkerCollisionFlag(actor, 0);
    if (_glcutDll_isSpecialCutsceneActive()) {
        func_80102424(actor, 0x1A);
    } else if (game_isReplayMinigame()) {
        if (flag_getValue(FLAG_172_RETRY_BOSS_TERRY)) {
            chdinoboss_startCamera(actor, 0xD, 0x30);
            chdinoboss_setState(actor, 3);
            _subaddiedialog_show(actor->marker, 0x1801, 6, actor->position, 0x57);
        } else {
            chdinoboss_startCamera(actor, 0x28, 0x30);
            chdinoboss_setState(actor, 2);
        }
    } else if (flag_getValue(FLAG_0E5_PROGRESS_TDL_TERRY_DEFEATED)) {
        func_80101FDC(actor, 0x14);
        actor_setFlags(actor, 1);
        if (chdinoboss_getHitCount() == 4) {
            func_80101FDC(actor, 0x18);
        }
    }
    if (!game_isReplayMinigame() && !_glcutDll_isSpecialCutsceneActive()) {
        _chintrotext_showPending(1);
    }
    mem->unk0 = _gccubesearch_findPropsByActorId(0x154, sp40, 0x14);
    for (i = 0; i < mem->unk0; i++) {
        ml_vec3s_to_vec3f(mem->unk4[i], sp40[i]->position);
    }
}

void chdinoboss_actor36F_update(Actor *actor) {
    Struct_chdinoboss_mem *mem;
    f32 sp78[3];
    f32 sp6C[3];
    f32 dt;

    mem = actor_getAdditionalMem(actor, 0);
    if (flag_getValue(FLAG0_001_STATE_CANARY_MARY_CAGE_BROKEN)) {
        chdinoboss_updateHud(actor);
    }
    switch (actor->unk70_10) {
        case 1:
            _subaddieskeleton_tryGetReferencePosition(actor->marker, 4, mem->unk110);
            ml_vec3f_clear(sp78);
            sp78[1] = actor->position[1];
            if (func_8010C9B0(sp78, 0x6D6) && character_includedInTransformMask(character_getActiveIndex(), 1)) {
                player_getCachedCoords(sp6C);
                if (sp6C[2] < 1000.0f) {
                    if (flag_getValue(FLAG_172_RETRY_BOSS_TERRY)) {
                        chdinoboss_startCamera(actor, 0xD, 0x30);
                        _subaddiedialog_show(actor->marker, 0x1801, 6, actor->position, 0x57);
                        chdinoboss_setState(actor, 3);
                    } else {
                        chdinoboss_startCamera(actor, 0x28, 0x30);
                        chdinoboss_setState(actor, 2);
                    }
                    event_sendToActorsOfType(0x461, 8, 0);
                }
            }
            chdinoboss_updateAttackSounds(actor);
            break;
        case 2:
        case 3:
            _subaddieskeleton_tryGetReferencePosition(actor->marker, 4, mem->unk110);
            chdinoboss_updateAttackSounds(actor);
            break;
        case 4:
            chdinoboss_updateAttackSounds(actor);
            if (timer_reachedZero(&actor->unk58)) {
                func_800FDC28(6);
                chdinoboss_setState(actor, 5);
            }
            break;
        case 5:
            chdinoboss_playAttackSound(actor);
            if (actor_isAnimStopped(actor)) {
                chdinoboss_setState(actor, 6);
            }
            break;
        case 6:
            if (!flag_getValue(FLAG2_6AD_CURRENTLY_SHOWING_INTROTEXT)) {
                chdinoboss_stopCamera(actor);
                chdinoboss_setState(actor, 7);
                mem->unk120 = chdinoboss_getAttackCount(actor);
                flag_setValueTrue(FLAG_172_RETRY_BOSS_TERRY);
                _gcfrontend_markEntryComplete(0x27);
            }
            chdinoboss_offsetFromAttackTarget(actor, 0.0f, 0.0f);
            chdinoboss_turnToTarget(actor, 2);
            chdinoboss_playMovementSound(actor);
            break;
        case 7:
            chdinoboss_turnToTarget(actor, 2);
            chdinoboss_playMovementSound(actor);
            if (timer_reachedZero(&actor->unk58)) {
                chdinoboss_setState(actor, 8);
            }
            break;
        case 8:
            chdinoboss_turnToTarget(actor, 2);
            _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80802A34_chdinoboss, 0.65f);
            if (actor_isAnimAt(actor, 0.7f)) {
                func_80108B04(actor, 1);
            }
            if (actor_isAnimStopped(actor)) {
                if (mem->unk120 > 0) {
                    chdinoboss_setState(actor, 7);
                    actor->unk58 = chdinoboss_getAttackScale(actor);
                } else {
                    chdinoboss_setState(actor, 9);
                }
            }
            break;
        case 9:
            chdinoboss_turnToTarget(actor, 2);
            chdinoboss_playMovementSound(actor);
            if (!_subaddiefind_findActorByPropId(0x398, 0) && timer_reachedZero(&actor->unk58)) {
                chdinoboss_setState(actor, 0xA);
                actor->unk58 = 12.0f;
            }
            break;
        case 0xA:
            dt = time_getDelta();
            mem->unk130 = ml_normalizeAngle_f(mem->unk130 + dt * 16.0f);
            chdinoboss_offsetFromAttackTarget(actor, 0.0f, 0.0f);
            chdinoboss_turnToTarget(actor, 1);
            chdinoboss_playFootstepSound(actor);
            if (timer_reachedZero(&actor->unk58)) {
                if (mem->unk11E == 0) {
                    chdinoboss_setState(actor, 7);
                    mem->unk120 = chdinoboss_getAttackCount(actor);
                } else {
                    chdinoboss_setState(actor, 0xB);
                }
            }
            break;
        case 0xB:
            chdinoboss_turnToTarget(actor, 0);
            chdinoboss_playMovementSound(actor);
            if (timer_reachedZero(&actor->unk58)) {
                chdinoboss_setState(actor, 0xC);
            }
            break;
        case 0xC:
            chdinoboss_turnToTarget(actor, 0);
            _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80802A34_chdinoboss, 0.65f);
            if (actor_isAnimAt(actor, 0.7f)) {
                func_80108B04(actor, 1);
            }
            if (actor_isAnimStopped(actor)) {
                if (mem->unk120 > 0) {
                    chdinoboss_setState(actor, 0xC);
                    actor->unk58 = rand_fBounded(0.5f, 1.0f);
                } else {
                    chdinoboss_setState(actor, 0xD);
                }
            }
            break;
        case 0xD: {
            f32 sp64;
            f32 sp60;
            s32 sp5C;

            sp5C = timer_reachedZero(&actor->unk58);
            sp64 = ml_map_f(actor->unk58, 0.0f, 4.0f, -70.0f, 0.0f);
            sp60 = ml_map_f(actor->unk58, 0.0f, 4.0f, 6500.0f, 0.0f);
            chdinoboss_offsetFromAttackTarget(actor, sp64, sp60);
            chdinoboss_turnToTarget(actor, 0);
            chdinoboss_playMovementSound(actor);
            if (sp5C) {
                chdinoboss_setState(actor, 0xE);
                flag_setValueTrue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG);
            }
            break;
        }
        case 0xE:
            chdinoboss_turnToTarget(actor, 0);
            if (!_subaddiefind_findActorByPropId(0x399, 0) && timer_reachedZero_dupe(&actor->unk58)) {
                chdinoboss_setState(actor, 0xF);
                flag_setValueFalse(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG);
            }
            break;
        case 0xF: {
            f32 sp58;
            f32 sp54;
            s32 sp50;

            sp50 = timer_reachedZero(&actor->unk58);
            sp58 = ml_map_f(actor->unk58, 0.0f, 4.0f, 0.0f, -70.0f);
            sp54 = ml_map_f(actor->unk58, 0.0f, 4.0f, 0.0f, 6500.0f);
            chdinoboss_offsetFromAttackTarget(actor, sp58, sp54);
            chdinoboss_turnToTarget(actor, 0);
            chdinoboss_playMovementSound(actor);
            if (sp50) {
                chdinoboss_setState(actor, 7);
                mem->unk120 = chdinoboss_getAttackCount(actor);
            }
            break;
        }
        case 0x10:
            dt = time_getDelta();
            mem->unk130 = ml_stepAngleTowards(mem->unk130, mem->unk124, 25.0f * dt);
            chdinoboss_offsetFromAttackTarget(actor, 0.0f, 0.0f);
            chdinoboss_turnToTarget(actor, 0);
            chdinoboss_playImpactSound(actor);
            if (ml_absBalancedNormalizeAngle_diff_f(mem->unk130, mem->unk124) < 1.5f && actor_isNearIdealYaw(actor, 4.0f)) {
                actor->rotation[1] = actor->unk54;
                chdinoboss_setState(actor, 0x11);
                chdinoboss_startCamera(actor, 0xA, 0x30);
            }
            break;
        case 0x11:
            if (_subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80802A2C_chdinoboss, 0.35f)) {
                camShake_play(0, 30.0f, 0.9f);
                rumble_playEven(0, 2.0f, 0.45f);
            }
            if (actor_isAnimStopped(actor)) {
                chdinoboss_setState(actor, 0x12);
            }
            break;
        case 0x12:
            if (timer_reachedZero(&actor->unk58)) {
                if (game_isReplayMinigame()) {
                    chdinoboss_stopCamera(actor);
                    _gcfrontend_resetCurrentAction();
                } else {
                    chdinoboss_setState(actor, 0x13);
                }
            }
            chdinoboss_updateRoarSound(actor);
            break;
        case 0x13: {
            Struct_chdinoboss_Anim *anims;
            f32 sp40[3];

            chdinoboss_updateRoarSound(actor);
            if (!func_800C9510()) {
                anims = D_80802A68_chdinoboss;
                anims[0x15].unk6 |= 0x200;
                chdinoboss_setState(actor, 0x15);
                anims = D_80802A68_chdinoboss;
                anims[0x15].unk6 &= ~0x200;
                chdinoboss_startCamera(actor, 0x13, 0x20);
                _subaddiedialog_show(actor->marker, 0x17B6, 0xE, actor->position, 0x57);
                ml_vec3f_clear(sp40);
                sp40[1] = ml_getYawBetween(D_80802A20_chdinoboss, actor->position);
                activePlayer_setPendingCoords(D_80802A20_chdinoboss);
                activePlayer_setRotation(sp40);
                gctransitionDll_startMapTransitionStyle(4);
            }
            break;
        }
        case 0x14:
            if (_subaddiedialog_tryStartConfiguredDialog(actor, actor->position, D_80802BD0_chdinoboss)) {
                _capod_entrypoint_13(actor->marker, NULL, 0x27, 0x20);
            }
            chdinoboss_playShortSound(actor);
            chdinoboss_pushPlayerOut(actor);
            break;
        case 0x15:
            chdinoboss_playShortSound(actor);
            chdinoboss_pushPlayerOut(actor);
            break;
        case 0x16:
            _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80802A58_chdinoboss, 0.45f);
            if (actor_isAnimStopped(actor)) {
                if (mem->unk11E == 3) {
                    chdinoboss_setState(actor, 0xB);
                } else {
                    chdinoboss_setState(actor, 0xA);
                }
            }
            break;
        case 0x17:
            _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80802A58_chdinoboss, 0.45f);
            if (actor_isAnimStopped(actor)) {
                chdinoboss_setState(actor, 0x10);
            }
            break;
        case 0x18:
            chdinoboss_pushPlayerOut(actor);
            chdinoboss_updateAttackSounds(actor);
            break;
        case 0x19:
            chdinoboss_turnToTarget(actor, 0);
            chdinoboss_playMovementSound(actor);
            break;
        case 0x1A:
            chdinoboss_updateAttackSounds(actor);
            break;
    }
    chdinoboss_updateAim(actor);
    switch (actor_getAnimIndex(actor)) {
        case 0x163:
        case 0x1C1:
        case 0x1F7:
            if (!game_isReplayMinigame()) {
                break;
            }
        default: {
            f32 sp34[3];

            ml_vec3f_clear(sp34);
            _subaddiemulti_pushPlayersToRadius(sp34, 3062500.0f);
            break;
        }
    }
}

s32 chdinoboss_actor36F_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x3F:
            chdinoboss_updateAttackState(actor, arg2);
            break;
        case 0x40:
            chdinoboss_startAttack(actor, arg2);
            break;
        case 0xB:
            switch (arg2) {
                case 0xB:
                    chdinoboss_stopCamera(actor);
                    _glcutDll_startCutscene(MAP_112_TDL_TERRYDACTYLAND, 0x33);
                    return 4;
                case 0x28:
                    chdinoboss_startCamera(actor, 1, 0x30);
                    _subaddiedialog_show(actor->marker, 0x17B3, 6, actor->position, 0x57);
                    chdinoboss_setState(actor, 3);
                    return 4;
            }
            return 3;
        case 0x2E:
            chdinoboss_updateDialogue(actor, ((Struct_chdinoboss_message *) &arg2)->textId, ((Struct_chdinoboss_message *) &arg2)->choice);
            break;
        case 0x31:
            chdinoboss_startCamera(actor, 0x1B, 0x30);
            _subaddiedialog_show(actor->marker, 0x17DF, 6, actor->position, 0x57);
            break;
        case 0x3D:
            chdinoboss_spawnBoulder(actor);
            break;
        case 0x96:
            if (!game_isReplayMinigame()) {
                return 0;
            }
            _subaddiedialog_show(actor->marker, 0xCEB, 0x4E, actor->position, 0x57);
            break;
        case 0x9F:
            func_800FDC28(0);
            chdinoboss_setState(actor, 0x19);
            break;
        default:
            return 0;
    }
    return 1;
}

s32 chdinoboss_getHitCount(void) {
    s32 count = 0;
    s32 bits;

    bits = flag_getMultipleValue(FLAG_175_UNK, 4);
    if (bits & 1) {
        count++;
    }
    if (bits & 2) {
        count++;
    }
    if (bits & 4) {
        count++;
    }
    if (bits & 8) {
        count++;
    }
    return count;
}

void chdinoboss_updateAttackState(Actor *actor, s32 arg1) {
    Struct_chdinoboss_mem *mem;

    mem = actor_getAdditionalMem(actor, 0);
    if (!flag_getValue(FLAG_0E5_PROGRESS_TDL_TERRY_DEFEATED)) {
        if (actor->unk70_10 == 0xA) {
            mem->unk11E++;
            if (mem->unk11E == 3) {
                actor_setMarkerCollisionFlag(actor, 0);
            }
            if (actor->unk70_10 != 0x16) {
                chdinoboss_setState(actor, 0x16);
            }
        }
    }
}

void chdinoboss_startAttack(Actor *arg0, s32 arg1) {
    if (flag_getValue(FLAG_0E5_PROGRESS_TDL_TERRY_DEFEATED) == 0) {
        chdinoboss_setState(arg0, 0x17);
        chdinoboss_startCamera(arg0, 0x2A, 0x438);
    }
}

void chdinoboss_setState(Actor *actor, s32 arg1) {
    Struct_chdinoboss_mem *mem;
    s32 sp48;
    s32 sp44;
    f32 sp3C[2];
    f32 sp30[3];

    mem = actor_getAdditionalMem(actor, 0);
    sp48 = 0;
    sp44 = 0;
    func_80102424(actor, arg1);
    switch (arg1) {
        case 3:
            func_800FDC28(1);
            break;
        case 4:
            chdinoboss_startCamera(actor, 4, 0x30);
            break;
        case 5:
            flag_setValueTrue(FLAG0_001_STATE_CANARY_MARY_CAGE_BROKEN);
            break;
        case 6:
            if (!flag_getValue(FLAG_172_RETRY_BOSS_TERRY)) {
                _chintrotext_queueText(0x18B9, 1, 1, 0);
            }
            chdinoboss_initPosition(actor);
            break;
        case 7:
            mem->unk12C = 30.0f;
            mem->unk134 = 2500.0f;
            chdinoboss_offsetFromAttackTarget(actor, 0.0f, 0.0f);
            actor->unk58 = rand_fBounded(2.0f, 4.0f);
            sp48 = 1;
            break;
        case 8:
            mem->unk120--;
            sp48 = 1;
            break;
        case 9:
            actor->unk58 = 0.7f;
            mem->unk11E = 0;
            sp48 = 1;
            break;
        case 0xA:
            mem->unk12C = 40.0f;
            mem->unk134 = 3500.0f;
            chdinoboss_offsetFromAttackTarget(actor, 0.0f, 0.0f);
            if (!mem->unk12A) {
                mem->unk12A = 1;
                _subaddiedialog_show(actor->marker, 0x17FC, 0x44, actor->position, 0x57);
            }
            actor_setMarkerCollisionFlag(actor, 1);
            mem->unk11C = actor->unk5C[2];
            break;
        case 0xB:
            mem->unk12C = 30.0f;
            mem->unk134 = 2500.0f;
            chdinoboss_offsetFromAttackTarget(actor, 0.0f, 0.0f);
            actor_setMarkerCollisionFlag(actor, 0);
            actor->unk58 = rand_fBounded(1.0f, 2.0f);
            mem->unk2 = chdinoboss_getAttackCount(actor);
            mem->unk120 = mem->unk2;
            chdinoboss_shuffleDistantPositions(actor);
            sp48 = 1;
            sp44 = 1;
            break;
        case 0xC:
            if (!mem->unk128_30) {
                mem->unk128_30 = 1;
                if (func_800C064C() == 0x17FC) {
                    func_800C067C(0x17FC);
                }
                _subaddiedialog_show(actor->marker, 0x17B4, 0x44, actor->position, 0x57);
            }
            mem->unk120--;
            sp48 = 1;
            sp44 = 1;
            break;
        case 0xD:
            mem->unk12C = 40.0f;
            mem->unk134 = 3500.0f;
            chdinoboss_offsetFromAttackTarget(actor, 0.0f, 0.0f);
            actor->unk58 = 4.0f;
            sp48 = 2;
            sp44 = 1;
            break;
        case 0xE:
            actor->unk64_16 = 0;
            actor->unk58 = 2.0f;
            break;
        case 0xF:
            if (!mem->unk128_27) {
                mem->unk128_27 = 1;
                _subaddiedialog_show(actor->marker, 0x1802, 0x44, actor->position, 0x57);
            }
            actor->unk64_16 = 1;
            actor->unk58 = 4.0f;
            sp48 = 3;
            sp44 = 1;
            break;
        case 0x17:
            ml_vec3f_clear(sp30);
            ml_getAnglesBetween(mem->unk110, sp30, sp3C);
            mem->unk12C = ml_normalizeAngle_f(-sp3C[0]);
            mem->unk134 = ml_vec3f_magnitude(mem->unk110);
            mem->unk124 = ml_balancedNormalizeAngle_f(mem->unk124);
            chdinoboss_offsetFromAttackTarget(actor, 0.0f, 0.0f);
            actor_setFlags(actor, 1);
            actor_setMarkerCollisionFlag(actor, 0);
            _subaddiedialog_show(actor->marker, 0x17B5, 0x44, actor->position, 0x57);
            flag_setValueTrue(FLAG_0E5_PROGRESS_TDL_TERRY_DEFEATED);
            flag_setValueFalse(FLAG0_001_STATE_CANARY_MARY_CAGE_BROKEN);
            func_800FDC28(0);
            actor->unk5C[2] = 0;
            chdinoboss_updateHud(actor);
            break;
        case 0x10:
            sp44 = 1;
            break;
        case 0x11:
            ml_vec3f_copy(actor->position, mem->unk104);
            break;
        case 0x12:
            actor->unk58 = 10.0f;
            break;
        case 0x13:
            gctransitionDll_startMapTransitionStyle(3);
            break;
    }
    chdinoboss_updateCameraMode(actor, sp48, sp44);
}

void chdinoboss_updateDialogue(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x17B3:
        case 0x1801:
            chdinoboss_setState(arg0, 4);
            arg0->unk58 = 0.75f;
            break;
        case 0x17B6:
            collectable_spawnItem(0x2C, TYPE_1_JIGGY, NULL, 1, NULL);
            chdinoboss_startCamera(arg0, 0xB, 0x10);
            chdinoboss_setState(arg0, 0x14);
            event_sendToActorsOfType(0x461, 7, 0);
            event_sendToActorsOfType(0x469, 7, 0);
            break;
        case 0x120B:
        case 0x17B7:
            chdinoboss_setState(arg0, 0x14);
            _capod_entrypoint_14();
            break;
        case 0x17DF:
            collectable_spawnItem(0x2F, TYPE_1_JIGGY, NULL, 1, NULL);
            chdinoboss_startCamera(arg0, 0x22, 0x10);
            func_80102424(arg0, 0x18);
            break;
        case 0xCEB:
            if (arg2 > 0) {
                _gcfrontend_resetAction();
            } else {
                _gcfrontend_resetCurrentAction();
            }
            break;
        default:
            if (flag_getValue(FLAG_0E5_PROGRESS_TDL_TERRY_DEFEATED)) {
                chdinoboss_setState(arg0, 0x14);
            }
            break;
        case 0x17B4:
        case 0x17B5:
        case 0x17FC:
            break;
    }
}

void chdinoboss_initPosition(Actor *actor) {
    f32 sp38[2];
    f32 sp2C[3];
    Struct_chdinoboss_mem *mem;

    mem = actor_getAdditionalMem(actor, 0);
    if (!mem->unk128_31) {
        mem->unk128_31 = 1;
        ml_vec3f_copy(actor->position, mem->unk110);
        ml_vec3f_clear(sp2C);
        ml_getAnglesBetween(actor->position, sp2C, sp38);
        mem->unk124 = mem->unk130 = ml_normalizeAngle_f(actor->rotation[1] + 180.0f);
        mem->unk12C = ml_balancedNormalizeAngle_f(-sp38[0]);
        mem->unk134 = ml_vec3f_magnitude(actor->position);
    }
}

void chdinoboss_offsetFromAttackTarget(Actor *arg0, f32 arg1, f32 arg2) {
    Struct_chdinoboss_mem *temp_v0;

    temp_v0 = actor_getAdditionalMem(arg0, 0U);
    ml_getOffsetFromPitchYaw(arg0->position, temp_v0->unk12C + arg1, temp_v0->unk130, temp_v0->unk134 + arg2);
}

void chdinoboss_updateAttackSounds(Actor *actor) {
    if (_subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80802A2C_chdinoboss, 0.94f)) {
        camShake_play(0, 30.0f, 0.9f);
        rumble_playEven(0, 1.0f, 0.3f);
    }
    _subaddieaudioquick_playAtAnimTimes(actor, actor->position, D_80802BEC_chdinoboss, D_80802C28_chdinoboss);
    _subaddieaudioquick_playAtAnimTimes(actor, actor->position, D_80802A48_chdinoboss, D_80802C14_chdinoboss);
    _subaddieaudioquick_playAtAnimTimes(actor, actor->position, D_80802BF4_chdinoboss, D_80802C34_chdinoboss);
    _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80802C04_chdinoboss, 0.07f);
}

void chdinoboss_playAttackSound(Actor* arg0) {
    _subaddieaudioquick_playAtAnimTimes(arg0, arg0->position, D_80802A48_chdinoboss, D_80802C40_chdinoboss);
}

void chdinoboss_playMovementSound(Actor *arg0) {
    _subaddieaudioquick_playAtAnimTimes(arg0, arg0->position, D_80802A48_chdinoboss, D_80802C4C_chdinoboss);
}

void chdinoboss_playFootstepSound(Actor* arg0) {
    _subaddieaudioquick_playAtAnimTime(arg0, arg0->position, D_80802A48_chdinoboss, 0.23f);
}

void chdinoboss_playImpactSound(Actor* arg0) 
{
    _subaddieaudioquick_playAtAnimTime(arg0, arg0->position, D_80802A48_chdinoboss, 0.28f);
}

void chdinoboss_updateRoarSound(Actor *arg0) {
    _subaddieaudioquick_playAtAnimTime(arg0, arg0->position, D_80802A2C_chdinoboss, 0.8f);
    _subaddieaudioquick_playAtAnimTime(arg0, arg0->position, D_80802C68_chdinoboss, 0.65f);
    _subaddieaudioquick_playAtAnimTimes(arg0, arg0->position, D_80802C78_chdinoboss, D_80802C88_chdinoboss);
}

void chdinoboss_playShortSound(Actor* arg0) {
    _subaddieaudioquick_playAtAnimTime(arg0, arg0->position, D_80802C98_chdinoboss, 0.1f);
}

void chdinoboss_spawnBoulder(Actor *arg0) {
    Struct_chdinoboss_mem *local;
    Actor *temp_s0;
    f32 sp3C[3];
    f32 sp30[3];
    f32 sp28[2];

    local = actor_getAdditionalMem(arg0, 0U);
    if (arg0->unk70_10 == 8) {
        chdinoboss_getPlayerTarget(arg0, sp30);
    } else {
        ml_vec3f_copy(sp30, local->unk4[local->unkF4[local->unk120]]);
    }
    _subaddieskeleton_getReferencePosition(arg0, 5, sp3C);
    ml_getAnglesBetween(sp3C, sp30, sp28);
    temp_s0 = func_80108528(0x398, sp3C, sp28[1], &arg0);
    actor_setScale(temp_s0, rand_fBounded(2.0f, 4.0f));
    ml_getdiff_vec3f((f32 *)&temp_s0->actorData[4], sp30, sp3C);
    ml_vec3f_set_length((f32 *)&temp_s0->actorData[4], 3500.0f);
    if (arg0->unk70_10 == 8) {
        temp_s0->unk64_20 = 0;
    } else {
        temp_s0->unk64_20 = 1;
    }
}

void chdinoboss_getPlayerTarget(Actor *actor, f32 *arg1) {
    f32 sp34[3];
    f32 sp28[3];
    f32 sp1C[3];

    player_predictPosition(character_getActiveIndex(), sp28, 1.0f);
    ml_vec3f_copy(sp34, sp28);
    sp34[1] += 400.0f;
    sp28[1] -= 350.0f;
    if (collision_findLineHit(sp34, sp28, sp1C, actor->unk14)) {
        ml_vec3f_copy(arg1, sp28);
    } else {
        player_getCachedCoords(arg1);
    }
}

void chdinoboss_shuffleDistantPositions(Actor *arg0) {
    Struct_chdinoboss_mem *local;
    s32 i;
    s32 j;
    s32 pick;
    s32 valid;
    f32 sp58[3];

    local = actor_getAdditionalMem(arg0, 0U);
    player_getCachedCoords(sp58);
    for (i = 0; i < local->unk2; i++) {
        local->unkF4[i] = -1;
        do {
            pick = rand_iBounded(0, local->unk0);
            valid = 1;
            for (j = i - 1; j >= 0; j--) {
                if (pick == local->unkF4[j]) {
                    valid = 0;
                    break;
                }
            }
            if (valid) {
                if (ml_vec3f_distance_sq(sp58, local->unk4[pick]) > 160000.0f) {
                    local->unkF4[i] = pick;
                } else {
                    valid = 0;
                }
            }
        } while (!valid);
    }
}

s32 chdinoboss_getAttackCount(Actor *arg0) {
    if (arg0->unk5C[2] < 7) {
        return 6;
    }
    if (arg0->unk5C[2] < 0xD) {
        return 5;
    }
    if (arg0->unk5C[2] < 0x13) {
        return 4;
    }
    if (arg0->unk5C[2] < 0x19) {
        return 3;
    }
    return 2;
}

f32 chdinoboss_getAttackScale(Actor *arg0) {
    return ml_map_f(arg0->unk5C[2], 0.0f, 30.0f, 0.3f, 1.8f);
}

void chdinoboss_updateHud(Actor* arg0) 
{
    hud_setItemValue(0xC8U, arg0->unk5C[2], 0U);
}

void chdinoboss_turnToTarget(Actor *actor, s32 arg1) {
    f32 sp24[3];

    switch (arg1) {
        case 0:
            ml_vec3f_clear(sp24);
            actor->unk54 = func_80102D78(actor, sp24);
            break;
        case 1:
            ml_vec3f_clear(sp24);
            actor->unk54 = func_80102D78(actor, sp24) - 90.0f;
            break;
        case 2:
            player_getCachedCoords(sp24);
            actor->unk54 = func_80102D78(actor, sp24);
            break;
    }
    func_80102BF8(actor, 0.1f, 0.05f, 120.0f);
}

void chdinoboss_updateAim(Actor *actor) {
    Struct_chdinoboss_mem *mem;
    f32 sp30[3];
    f32 sp24[3];

    mem = actor_getAdditionalMem(actor, 0);
    switch (mem->unk138) {
        case 0:
            break;
        case 1:
            activePlayer_getCoords(sp30);
            ml_getOffsetFromPitchYaw(sp24, 60.0f, mem->unk160, 2800.0f);
            ml_vec3f_rotate_yaw(sp24, sp24, actor->rotation[1]);
            ml_vec3f_add(sp24, actor->position);
            chdinoboss_updateCameraPosition(actor, sp24, sp30);
            break;
        case 2:
        case 3:
            chdinoboss_updateCameraPosition(actor, mem->unk16C, actor->position);
            break;
    }
}

void chdinoboss_getCameraTransform(f32 *arg0, f32 *arg1)
{
    camera_getPositionRotation(character_getCameraIndex(character_getActiveIndex()), arg0, arg1);
}

void chdinoboss_setCameraTransform(f32 *arg0, f32 *arg1) {
    u32 var_s0;

    var_s0 = 0;
    do {
        if (func_800F6438(var_s0) != 0) {
            camera_setPositionRotation(character_getCameraIndex((s32) var_s0), arg0, arg1);
        }
        var_s0 += 1;
    } while (var_s0 != 8);
}

void chdinoboss_setAllCameraModes(s32 arg0) {
    u32 var_s0;

    var_s0 = 0;
    do {
        if (func_800F6438(var_s0) != 0) {
            camera_setMode(character_getCameraIndex((s32) var_s0), arg0);
        }
        var_s0 += 1;
    } while (var_s0 != 8);
}

void chdinoboss_updateCameraMode(Actor *actor, s32 arg1, s32 arg2) {
    f32 sp6C[3];
    Struct_chdinoboss_mem *mem;
    s32 sp64;
    s32 sp60;
    f32 sp54[3];
    f32 sp48[3];
    f32 sp3C[3];
    f32 sp38;
    f32 sp34;
    f32 sp30;

    mem = actor_getAdditionalMem(actor, 0);
    sp64 = FALSE;
    sp60 = TRUE;
    if (mem->unk13A && !arg2) {
        func_80090708(0);
        mem->unk13A = 0;
    }
    if (!mem->unk13A && arg2) {
        func_80090708(2);
        mem->unk13A = 1;
    }
    if (arg1 != mem->unk138) {
        chdinoboss_getCameraTransform(mem->unk148, mem->unk154);
        switch (mem->unk138) {
            case 0:
                character_checkInterrupt(character_getActiveIndex(), 0x93);
                break;
            case 1:
            case 2:
                break;
            case 3:
                break;
        }
        switch (arg1) {
            case 0:
                activePlayer_getCoords(sp6C);
                chdinoboss_getCameraTransform(sp54, sp3C);
                ml_getdiff_vec3f(sp48, sp54, sp6C);
                ml_vec3f_set_length(sp48, 600.0f);
                ml_vec3f_add(sp6C, sp48);
                chdinoboss_setCameraTransform(sp6C, sp3C);
                chdinoboss_setAllCameraModes(2);
                sp60 = FALSE;
                break;
            case 1:
                chdinoboss_setAllCameraModes(6);
                sp30 = func_80102D78(actor, mem->unk148);
                if (!ml_getYawFromVector(actor->position, &sp38)) {
                    sp38 = actor->rotation[1];
                }
                if (ml_balancedNormalizeAngle_diff_f(sp30, sp38) > 0.0f) {
                    mem->unk160 = -100.0f;
                } else {
                    mem->unk160 = 100.0f;
                }
                if (mem->unk164) {
                    sp60 = FALSE;
                    mem->unk164 = 0;
                }
                if (actor->unk70_10 == 0xB || actor->unk70_10 == 0xC) {
                    sp64 = TRUE;
                }
                break;
            case 2:
                chdinoboss_setAllCameraModes(6);
                mem->unk168 = 0.0f;
                sp34 = rand_percentChance(0.5f) ? -35.0f : 35.0f;
                ml_vec3f_getVecFromYaw(mem->unk16C, ml_normalizeAngle_f(actor->rotation[1] + sp34), 6000.0f);
                ml_vec3f_add(mem->unk16C, actor->position);
                sp64 = TRUE;
                sp60 = FALSE;
                break;
            case 3:
                chdinoboss_setAllCameraModes(6);
                sp64 = TRUE;
                sp60 = FALSE;
                break;
        }
        if (sp64 && !mem->unk13C) {
            _glcutDll_startCutscene(map_getCurrent(), 0x79);
            camera_startLetterbox(0, 2);
            mem->unk13C = 1;
        }
        if (!sp64 && mem->unk13C) {
            _glcutDll_finishMapTransition();
            camera_stopLetterbox(0, 2);
            mem->unk13C = 0;
        }
        mem->unk138 = arg1;
        if (sp60) {
            mem->unk13E = 1;
            mem->unk140 = mem->unk144 = 1.0f;
        } else {
            mem->unk13E = 0;
        }
    }
}

void chdinoboss_updateCameraPosition(Actor *arg0, f32 *arg1, f32 *arg2) {
    Struct_chdinoboss_mem *temp_s3;
    f32 sp78[3];
    f32 sp6C[3];
    f32 sp64[2];
    f32 sp5C[2];
    f32 sp58;
    f32 sp54;
    f32 temp_f20;
    s32 i;
    s32 pad;
    s32 sp44;

    temp_s3 = actor_getAdditionalMem(arg0, 0);
    if (temp_s3->unk13E) {
        sp44 = timer_reachedZero(&temp_s3->unk140);
        temp_f20 = ml_mapEaseInOut_f(temp_s3->unk140, 0.0f, temp_s3->unk144, 1.0f, 0.0f);
        ml_getPitchYawFromVector(temp_s3->unk148, sp64);
        ml_getPitchYawFromVector(arg1, sp5C);
        sp58 = ml_vec3f_magnitude(temp_s3->unk148);
        sp54 = (ml_vec3f_magnitude(arg1) - sp58) * temp_f20 + sp58;
        for (i = 0; i < 2; i++) {
            sp5C[i] = sp64[i] + ml_balancedNormalizeAngle_diff_f(sp5C[i], sp64[i]) * temp_f20;
        }
        ml_getOffsetFromRotation(sp6C, sp5C, sp54);
        camera_getLookRotation(sp78, arg2, sp6C);
        chdinoboss_setCameraTransform(sp6C, sp78);
        if (sp44) {
            temp_s3->unk13E = 0;
        }
    } else {
        camera_getLookRotation(sp78, arg2, arg1);
        chdinoboss_setCameraTransform(arg1, sp78);
    }
}

void chdinoboss_startCamera(Actor *actor, s32 arg1, s32 arg2) {
    Struct_chdinoboss_mem *mem;

    mem = actor_getAdditionalMem(actor, 0);
    if (mem->unk12B) {
        _capod_entrypoint_14();
        arg2 |= 0x2000;
    }
    _capod_entrypoint_13(actor->marker, NULL, arg1, arg2);
    mem->unk12B = 1;
}

void chdinoboss_stopCamera(Actor *arg0) {
    Struct_chdinoboss_mem *temp_v0;
    Struct_chdinoboss_mem *var_v1;

    temp_v0 = actor_getAdditionalMem(arg0, 0U);
    var_v1 = temp_v0;
    if (temp_v0->unk12B != 0) {
        _capod_entrypoint_14();
        var_v1 = temp_v0;
    }
    var_v1->unk12B = 0;
}

void chdinoboss_pushPlayerOut(Actor *arg0) {
    f32 sp1C[3];

    character_pushOutOfSphere(character_getActiveIndex(), arg0->position, 500.0f, 500.0f);
    if (_subaddieskeleton_getBonePosition(arg0, 6, sp1C) != 0) {
        character_pushOutOfSphere(character_getActiveIndex(), sp1C, 0.0f, 300.0f);
    }
    if (_subaddieskeleton_getBonePosition(arg0, 0x14, sp1C) != 0) {
        character_pushOutOfSphere(character_getActiveIndex(), sp1C, 0.0f, 300.0f);
    }
}

void chdinoboss_actor3D8_init(Actor *arg0) {
    enum map_e map;
    s32 remove;

    map = map_getCurrent();
    remove = TRUE;
    arg0->actorData[4] = -1;
    if (!_glcutDll_isCutsceneActive(0x33)) {
        if (flag_getValue(FLAG_0E5_PROGRESS_TDL_TERRY_DEFEATED) && (map == MAP_112_TDL_TERRYDACTYLAND) && !_subaddiefind_findActorByPropId(0x234, 0)) {
            func_80108B04(arg0, 0);
            remove = FALSE;
        }
    } else {
        remove = FALSE;
    }
    if (remove) {
        actor_mark_delete(arg0);
    }
}

void chdinoboss_actor3D8_update(Actor *actor) {
    if (timer_reachedZero(&actor->unk58)) {
        if (actor->actorData[4] == 0x1D) {
            func_80108B04(actor, 0);
        }
    }
}

s32 chdinoboss_actor3D8_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    s32 map;

    switch (arg1) {
        case 0xB:
            switch (arg2) {
                case 0x1D:
                    _capod_entrypoint_14();
                    _capod_entrypoint_13(actor->marker, NULL, 0x25, 0x2820);
                    actor->actorData[4] = 0x25;
                    return 4;
                case 0x25:
                    _glcutDll_setCutscene(0x115, 0x113, 0x33);
                    actor->actorData[4] = -1;
                    return 2;
                case 4:
                    _glcutDll_finishMapTransition();
                    actor->actorData[4] = -1;
                    break;
            }
            return 2;
        case 0x3D:
            chdinoboss_spawnIntroActor(actor, arg2);
            break;
        case 0x49:
            map = map_getCurrent();
            if (arg2 != 0x33) {
                return 0;
            }
            switch (map) {
                case 0x112:
                    actor->unk58 = 0.8f;
                    actor->actorData[4] = 0x1D;
                    _subaddiedialog_show(actor->marker, 0x17FB, 0x44, NULL, 0x57);
                    _capod_entrypoint_13(actor->marker, NULL, 0x1D, 0x2820);
                    break;
                case 0x115:
                    actor->actorData[4] = 4;
                    _capod_entrypoint_13(actor->marker, NULL, 4, 0x2820);
                    break;
            }
            break;
        default:
            return 0;
    }
    return 1;
}

void chdinoboss_spawnIntroActor(Actor *arg0, s32 arg1) {
    Actor *sp1C;
    Actor *temp_v0;

    if (arg1 == 0) {
        temp_v0 = func_80108528(0x234, D_80802CA8_chdinoboss, 0x5A, &arg0);
        sp1C = temp_v0;
        actor_setScale(temp_v0, 0.8f);
        if (_glcutDll_isCutsceneActive(0x33U) != 0) {
            _chappearfx_queueSpawn(sp1C, 0x22, 2, 1.0f);
            return;
        }
        actor_mark_delete(arg0);
    }
}
