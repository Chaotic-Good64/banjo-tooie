#include "common.h"
#include "gameflags.h"
#include "ca/pod.h"
#include "ch/appearfx.h"
#include "ch/credits.h"
#include "core2/1E875C0.h"
#include "core2/1E93440.h"
#include "core2/1E95650.h"
#include "core2/1E9A960.h"
#include "core2/1EAD060.h"
#include "core2/1EAF950.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1EB57A0.h"
#include "core2/1EB5980.h"
#include "core2/1EB5E70.h"
#include "core2/1EC8070.h"
#include "core2/1EC9740.h"
#include "core2/1ECA640.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECD070.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED68A0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC070.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDCA30.h"
#include "core2/1EDD9C0.h"
#include "core2/1EDFED0.h"
#include "core2/1EE1510.h"
#include "core2/1EE27C0.h"
#include "core2/1EE4020.h"
#include "core2/1EE4270.h"
#include "core2/1EE5DF0.h"
#include "gc/frontend.h"
#include "gl/cutDll.h"
#include "pl/camera.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/baddiefade.h"
#include "su/baddiemarker.h"
#include "su/baddieskeleton.h"
#include "su/expression.h"

typedef struct {
    f32 unk0[3];
    s32 unkC;
    f32 unk10;
    s32 unk14;
} Struct_chinflatableboss_point;

typedef struct {
    s16 unk0[4];
    s16 unk8[4];
    f32 unk10[3];
    f32 unk1C[3];
    f32 unk28[3];
    f32 unk34[3];
    f32 unk40;
    f32 unk44;
    f32 unk48[3][3];
    s32 unk6C;
    Struct_chinflatableboss_point unk70[20];
    s32 unk250;
    Struct_chinflatableboss_point unk254[20];
    void *unk434;
    u8 unk438;
    void *unk43C[12];
    u8 unk46C[12];
    u8 unk478[15];
    u8 unk487[12];
    u8 unk493;
    u8 unk494;
    u8 unk495;
    u8 unk496;
    u8 unk497;
    u8 unk498;
    u8 unk499;
    u8 unk49A;
    u8 unk49B;
    u8 unk49C;
    u8 unk49D;
} Struct_chinflatableboss_mem;

typedef struct {
    u8 pad0[0x7A];
    u16 unk7A_8 : 8;
    u16 unk7A_6 : 2;
    u16 unk7A_0 : 6;
} Struct_chinflatableboss_7A;

void _chintrotext_queueText(s32, s32, s32, s32);
void _chintrotext_showPending(s32);
void _subaddieDll_getPropBounds(s32, void *);
void _subaddieDll_setRandomBounds(void *, s16 *);
s32 _subaddiemarker_findPoints(Actor *, s32, s32, Struct_chinflatableboss_point *, s32);
void anim_buildModelMatrices(s16, s32, Animation *);
s32 func_8008C27C(Animation *);
void playerCamera_start(void);
s32 func_800AE0B8(s32);
s32 vtxList_getSphere(void *, s32, f32 *, f32 *, f32, f32 *, s32, f32 *, f32 *);
s32 particleEmitter_getParticleCount(unkStruct800BA198 *);
void particleEmitter_updateIfPresent(void *, f32 *, f32 *, f32, s32 *);
void sfxsource_setTimedPitchRamp(u8, f32, f32, f32, f32);
u8 sfxsource_playSoundList(u8, f32 *, s16 *);
void hud_setItemValue(u32, u32, u32);
void modelRender_setLighting(s32, s32, s32, s32);
void modelRender_setVertexColors(s32);
void modelRender_setVertexList(s32);
void boneTransformList_getTranslation(s32, s32, f32 *);
s32 vtxList_getColorList(s16);
void func_80101934(Actor *);
void func_80102424(Actor *, s32);
s32 actor_getModelVtxList(Actor *, GraphicsBuffers *);
void actor_lockModelAsset(Actor *);
void actor_unlockModelAsset(Actor *);
void *modelbin_getUnk14List(s32);

void chinflatableboss_setSegmentState(Actor *arg0, s32 arg1, s32 arg2);
void chinflatableboss_chooseTargetPoint(Actor *arg0);
void chinflatableboss_setState(Actor *arg0, s32 arg1);
void chinflatableboss_startSelfCamera(Actor *arg0, s32 arg1, s32 arg2);
void chinflatableboss_updateEmitters(Actor *arg0);
s32 chinflatableboss_updatePlayerDrone(Actor *arg0);
void chinflatableboss_updateSectionCountHud(Actor *arg0);
void chinflatableboss_playSectionSounds(Actor *arg0, f32 arg1, f32 arg2, f32 *arg3, s16 arg4);
void chinflatableboss_finishEncounter(Actor *arg0);
void chinflatableboss_setInflatedState(Actor *arg0);
void chinflatableboss_updateMovement(Actor *arg0);
void chinflatableboss_updateScale(Actor *arg0);
s32 chinflatableboss_getSectionsRemaining(Actor *arg0);
void *chinflatableboss_spawnBodyEmitter(Actor *arg0, f32 *arg1, f32 *arg2);
void chinflatableboss_stopCamera(Actor *arg0);
void chinflatableboss_updateBonePosition(Actor *arg0);
s32 chinflatableboss_getSectionIndex(Actor *arg0);
s32 chinflatableboss_findSegmentHit(Actor *arg0, f32 *arg1, s32 arg2);
void chinflatableboss_spawnPopParticles(Actor *arg0, f32 *arg1, s32 arg2);
void chinflatableboss_getSegmentPosition(Actor *arg0, s32 arg1, f32 *arg2);
void *chinflatableboss_spawnSegmentEmitter(Actor *arg0, f32 *arg1, f32 *arg2);
void chinflatableboss_spawnSegmentEffects(Actor *arg0);
void chinflatableboss_startActorCamera(Actor *arg0, ActorMarker *arg1, s32 arg2, s32 arg3);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chinflatableboss_Anim;

void chinflatableboss_update(Actor *arg0);
void chinflatableboss_draw(Actor *arg0, GraphicsBuffers *arg1);
void chinflatableboss_free(Actor *arg0);
void chinflatableboss_init(Actor *arg0);
s32 chinflatableboss_eventHandler(Actor *arg0, ActorEventId arg1, s32 arg2);
void chinflatableboss_handleDialogResult(Actor *arg0, s32 arg1, s32 arg2);
void chinflatableboss_queueDialogEvent(Actor *arg0, s32 arg1, s32 arg2);
void chinflatableboss_spawnArenaProps(Actor *arg0);
void chinflatableboss_spawnSegmentChild(Actor *arg0);
void chinflatableboss_startArenaCamera(Actor *arg0);
void chinflatableboss_checkSectionDialog(Actor *arg0, ActorMarker *arg1);
void chinflatableboss_popSection(Actor *arg0, ActorMarker *arg1);
void chinflatableboss_drawSegments(Actor *arg0, GraphicsBuffers *arg1);

s16 D_80802D80_chinflatableboss[6] = { 400, 500, 600, 700, 800, 900 };
s16 D_80802D8C_chinflatableboss[6] = { 1, 1, 2, 2, 3, 3 };
f32 D_80802D98_chinflatableboss[6] = { 3.0f, 2.8f, 2.6f, 2.4f, 2.2f, 2.0f };

Struct_chinflatableboss_Anim D_80802DB0_chinflatableboss[20] = {
    { 0.0f, 0, 0 },
    { 9.0f, 0x204, 68 },
    { 9.0f, 0x204, 2 },
    { 4.5f, 0x208, 1 },
    { 7.5f, 0x205, 2 },
    { 4.5f, 0x202, 1 },
    { 5.0f, 0x203, 1 },
    { 4.5f, 0x202, 1 },
    { 5.0f, 0x203, 1 },
    { 4.5f, 0x202, 1 },
    { 4.5f, 0x202, 1 },
    { 1.8f, 0x209, 1 },
    { 2.0f, 0x206, 2 },
    { 3.0f, 0x202, 2 },
    { 4.5f, 0x202, 1 },
    { 6.4f, 0x20A, 2 },
    { 0.0f, 0, 0 },
    { 0.0f, 0, 0 },
    { 7.5f, 0x205, 2 },
    { 4.5f, 0x202, 1 },
};

ActorData D_80802E50_chinflatableboss = {
    /*0x0*/ 0x18E,
    /*0x2*/ 0x13C,
    /*0x4*/ 0x794,
    /*0x6*/ 1,
    /*0x8*/ D_80802DB0_chinflatableboss,
    /*0xC*/ chinflatableboss_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chinflatableboss_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x3000,
    /*0x26*/ 0x42A,
    /*0x28*/ chinflatableboss_free,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0x4A0,
    /*0x32*/ 0,
    /*0x34*/ chinflatableboss_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8020,
    /*0x3E*/ 0x402,
    /*0x40*/ chinflatableboss_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

f32 D_80802E98_chinflatableboss[2] = { 0.05f, 0.22f };
f32 D_80802EA0_chinflatableboss[5] = { 0.35f, 0.43f, 0.55f, 0.64f, 0.74f };
f32 D_80802EB4_chinflatableboss[4] = { 0.01f, 0.15f, 0.4f, 0.7f };
s32 D_80802EC4_chinflatableboss[3] = { 0x001304FF, 0x0018001D, 0x00020000 };
s32 D_80802ED0_chinflatableboss[3] = { 0x001304FE, 0x0018001D, 0x00020000 };
u32 D_80802EDC_chinflatableboss[3] = { 0x001304B1, 0x00180002, 0x00000000 };
s32 D_80802EE8_chinflatableboss[8] = { 0x001304FD, 0x00176D60, 0x7D0001F4, 0x00150000, 0x033300A3, 0x000E0100, 0x014C0180, 0x00020000 };
s32 D_80802F08_chinflatableboss[3] = { 0x001304FB, 0x00180002, 0x00000000 };

s16 D_80802F14_chinflatableboss[12] = {
    0x079A, 0x0798, 0x0799, 0x0798, 0x0797, 0x0797, 0x0799, 0x0797,
    0x0797, 0x0798, 0x0799, 0x079A,
};

s32 D_80802F2C_chinflatableboss[15] = {
    0x01130810, 0x002200C0, 0x00D90073, 0x008C0015, 0x00000099, 0x0027FE0C, 0xFE0C01F4, 0x01F4002D,
    0x06A40898, 0x001BFC18, 0xFB500005, 0x00000016, 0x0204002B, 0x04000500, 0x00000000,
};

Vec2f D_80802F68_chinflatableboss[5] = {
    { 0.0f, 0.6f },
    { 0.25f, 1.0f },
    { 0.5f, 0.6f },
    { 0.75f, 1.0f },
    { 1.0f, 0.6f },
};

s32 D_80802F90_chinflatableboss[13] = {
    0x01130A1C, 0x001D09DD, 0x00160200, 0x002D05DC, 0x07080022, 0x02800300, 0x07000880, 0x00150000,
    0x0099002A, 0x00000000, 0x00CC00E6, 0x00280500, 0x00000000,
};

s32 D_80802FC4_chinflatableboss[13] = {
    0x0113141C, 0x001D09DD, 0x00160200, 0x002D04B0, 0x05DC0022, 0x01800200, 0x04000500, 0x00150000,
    0x0099002A, 0x00000000, 0x00660080, 0x0028051E, 0x00000000,
};

s32 D_80802FF8_chinflatableboss[4] = { 0x001304DC, 0x0018000D, 0x01190133, 0x00020000 };
s16 D_80803008_chinflatableboss[7] = { 0x000F, 0x0013, 0x04FA, 0x0018, 0x0002, 0x0011, 0x0000 };

ActorData *chinflatableboss_getActorData(void) {
    return &D_80802E50_chinflatableboss;
}

void chinflatableboss_init(Actor *arg0) {
    Struct_chinflatableboss_mem *mem;
    s32 i;
    Struct_chinflatableboss_point sp50[3];
    s32 j;
    s32 k;
    s32 count;
    s32 pad;
    s32 index;

    mem = actor_getAdditionalMem(arg0, 0);
    flag_setValueFalse(FLAG0_001_STATE_CANARY_MARY_CAGE_BROKEN);
    flag_setValueFalse(FLAG0_002_UNK);
    flag_setValueFalse(FLAG0_004_UNK);
    flag_setValueFalse(FLAG0_003_UNK);
    flag_setValueFalse(FLAG0_005_UNK);
    if (flag_getValue(FLAG_09C_UNK) && !_glcutDll_isSpecialCutsceneActive()) {
        flag_setValueTrue(FLAG0_003_UNK);
        _chintrotext_showPending(1);
        actor_mark_delete(arg0);
        return;
    }
    actor_setScale(arg0, 1.4f);
    mem->unk494 = 1;
    mem->unk495 = D_80802D8C_chinflatableboss[0];
    arg0->actorDataf[4] = 0.35f;
    actor_setMarkerCollisionFlag(arg0, 0);
    ml_vec3f_copy(mem->unk1C, arg0->position);
    ml_vec3f_copy(mem->unk28, arg0->position);
    ml_vec3f_copy(mem->unk34, arg0->position);
    for (i = 0; i < 12; i++) {
        chinflatableboss_setSegmentState(arg0, i, 1);
    }
    _subaddieDll_getPropBounds(0x154, mem->unk0);
    _subaddieDll_getPropBounds(0x320, mem->unk8);
    chinflatableboss_chooseTargetPoint(arg0);
    func_8010A85C(arg0, 2);
    _suexpression_initActorData(arg0, 1, 0x3A);
    mem->unk6C = _subaddiemarker_findPoints(arg0, 0x437, 0x32, mem->unk70, 20);
    mem->unk250 = _subaddiemarker_findPoints(arg0, 0x437, 0x35, mem->unk254, 20);
    count = _subaddiemarker_getPoints(arg0, 0x3DA, (f32 *)sp50, 20);
    for (j = 0; j < count; j++) {
        for (k = 0; k < count; k++) {
            if (sp50[k].unkC - 0x32 == j) {
                break;
            }
        }
        ml_vec3f_copy(mem->unk48[j], sp50[k].unk0);
    }
    if (flag_getValue(FLAG_17F_RETRY_BOSS_MR_PATCH)) {
        mem->unk498 = 5;
    } else {
        mem->unk498 = 1;
    }
    if (!character_includedInTransformMask(character_getActiveIndex(), ALLOW_BK)) {
        mem->unk498 = 0;
    }
    if (_glcutDll_isSpecialCutsceneActive()) {
        func_8010A85C(arg0, 1);
        chinflatableboss_setState(arg0, _chcredits_getCurrentTextId() == 0x36 ? 0x12 : 0x13);
    } else if (mem->unk498 == 5) {
        index = character_getActiveIndex();
        mem->unk49C = 1;
        mem->unk496 = 1;
        character_applySwapControlState(index, 1);
        character_warpToPosition(index, mem->unk48[1]);
        character_setControlStateWithPosition(index, 2, arg0->position);
        character_resetDrone(index);
        _plcamera_resetBehindCharacter(index);
        flag_setValueTrue(FLAG0_002_UNK);
        chinflatableboss_startSelfCamera(arg0, 0x22, 0x20);
        _subaddiedialog_show(arg0->marker, 0x1087, 0x107, arg0->position, 0x3A);
        chinflatableboss_setState(arg0, 3);
        func_8010A85C(arg0, 1);
    } else if (game_isReplayMinigame()) {
        arg0->unk64_16 = TRUE;
        mem->unk498 = 2;
        character_resetDrone(character_getActiveIndex());
        character_setDroneCallback(character_getActiveIndex(), func_8010D5DC, arg0->marker);
        character_droneToPositionAtSpeed(character_getActiveIndex(), mem->unk48[0], 300.0f);
        chinflatableboss_startSelfCamera(arg0, 0x2F, 0x20);
    } else {
        arg0->unk64_16 = FALSE;
        _chintrotext_showPending(1);
    }
}

void chinflatableboss_free(Actor *arg0) {
    Struct_chinflatableboss_mem *mem;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    _suexpression_free(arg0, 1);
    for (i = 0; i < 12; i++) {
        if (mem->unk43C[i]) {
            mem->unk43C[i] = (void *)particleEmitter_free(mem->unk43C[i]);
        }
    }
    if (mem->unk434) {
        mem->unk434 = (void *)particleEmitter_free(mem->unk434);
    }
}

void chinflatableboss_update(Actor *arg0) {
    Struct_chinflatableboss_mem *mem;
    s32 pad[2];
    f32 sp30[3];

    mem = actor_getAdditionalMem(arg0, 0);
    chinflatableboss_updateEmitters(arg0);
    _suexpression_update(actor_getAdditionalMem(arg0, 1), arg0->marker, 0);
    chinflatableboss_updatePlayerDrone(arg0);
    chinflatableboss_updateSectionCountHud(arg0);
    switch (arg0->unk70_10) {
        case 2:
            chinflatableboss_playSectionSounds(arg0, 0.3f, 0.3f, D_80802E98_chinflatableboss, 2);
            chinflatableboss_playSectionSounds(arg0, 0.3f, 0.5f, D_80802EA0_chinflatableboss, 5);
            if (actor_isAnimStopped(arg0)) {
                _subaddiedialog_show(arg0->marker, 0x1082, 0x106, arg0->position, 0x3A);
                chinflatableboss_setState(arg0, 3);
                anctrl_setTransitionDuration(actor_getAnimCtrl(arg0), 0.8f);
            }
            break;
        case 4:
            chinflatableboss_playSectionSounds(arg0, 0.5f, 0.8f, D_80802EB4_chinflatableboss, 4);
            if (actor_isAnimAt(arg0, 0.5f)) {
                flag_setValueTrue(FLAG0_004_UNK);
            }
            if (actor_isAnimStopped(arg0)) {
                if (mem->unk49C) {
                    chinflatableboss_finishEncounter(arg0);
                } else {
                    _subaddiedialog_show(arg0->marker, 0x1083, 0x106, arg0->position, 0x3A);
                    chinflatableboss_setState(arg0, 5);
                    anctrl_setTransitionDuration(actor_getAnimCtrl(arg0), 0.8f);
                }
            }
            break;
        case 9:
            arg0->unk54 = func_8010CD28(arg0);
            func_80102BF8(arg0, 0.1f, 3.0f, 90.0f);
            if (timer_reachedZero(&arg0->unk58)) {
                chinflatableboss_chooseTargetPoint(arg0);
                chinflatableboss_setInflatedState(arg0);
                arg0->unk54 = func_80102D78(arg0, arg0->actorDataf);
            }
            break;
        case 10:
            arg0->unk54 = func_8010CD28(arg0);
            func_80102BF8(arg0, 0.1f, 3.0f, 90.0f);
            if (actor_isNearIdealYaw(arg0, 8.0f)) {
                chinflatableboss_setState(arg0, 0xB);
            }
            break;
        case 6:
            if (!arg0->unk74_30) {
                chinflatableboss_updateMovement(arg0);
            }
            break;
        case 7:
            if (timer_reachedZero(&arg0->unk58)) {
                chinflatableboss_setInflatedState(arg0);
            }
            break;
        case 8:
            if (!arg0->unk74_30) {
                chinflatableboss_updateMovement(arg0);
            }
            break;
        case 11:
            arg0->unk54 = func_8010CD28(arg0);
            func_80102BF8(arg0, 0.1f, 3.0f, 90.0f);
            if (actor_isAnimAt(arg0, 0.3f)) {
                sfxsource_setSoundListPitch(ml_map_f(arg0->scale, 1.4f, 0.19913846f, 0.9f, 1.2f));
                _subaddieaudioquick_playSound(arg0, mem->unk1C, D_80802EC4_chinflatableboss);
            } else if (actor_isAnimAt(arg0, 0.45f)) {
                func_80108B04(arg0, 1);
                arg0->unk58 = 1.0f;
                mem->unk495--;
            } else if (actor_isAnimAt(arg0, 0.999f) && mem->unk495 == 0) {
                chinflatableboss_chooseTargetPoint(arg0);
                chinflatableboss_setInflatedState(arg0);
                arg0->unk54 = func_80102D78(arg0, arg0->actorDataf);
            }
            break;
        case 12:
            if (actor_isAnimAt(arg0, 0.25f)) {
                sfxsource_setSoundListPitch(ml_map_f(arg0->scale, 1.4f, 0.19913846f, 1.0f, 1.4f) * 0.8f);
                _subaddieaudioquick_playSound(arg0, mem->unk1C, D_80802ED0_chinflatableboss);
            }
            if (actor_isAnimStopped(arg0)) {
                chinflatableboss_setState(arg0, 0xD);
            }
            break;
        case 13:
            chinflatableboss_updateScale(arg0);
            if (actor_isAnimStopped(arg0)) {
                if (chinflatableboss_getSectionsRemaining(arg0) == 0) {
                    chinflatableboss_setState(arg0, 0xE);
                } else {
                    chinflatableboss_setInflatedState(arg0);
                }
            }
            break;
        case 15:
            _subaddieaudioquick_playAtAnimTime(arg0, arg0->position, D_80802EDC_chinflatableboss, 0.03f);
            if (actor_isAnimAt(arg0, 0.06f)) {
                _subaddieskeleton_getReferenceOrActorPosition(arg0->marker, 7, sp30);
                mem->unk434 = chinflatableboss_spawnBodyEmitter(arg0, sp30, mem->unk28);
            }
            if (actor_isAnimAt(arg0, 0.43f)) {
                func_800C4AF0(mem->unk34, D_80802EE8_chinflatableboss);
            }
            if (actor_isAnimStopped(arg0)) {
                func_800FDC28(0);
                flag_setValueTrue(FLAG0_003_UNK);
                if (game_isReplayMinigame()) {
                    chinflatableboss_setState(arg0, 0x10);
                    chinflatableboss_stopCamera(arg0);
                    _gcfrontend_resetCurrentAction();
                } else {
                    flag_setValueTrue(FLAG_09C_UNK);
                    func_80108B04(arg0, 3);
                    chinflatableboss_setState(arg0, 0x10);
                }
            }
            break;
        case 18:
            chinflatableboss_playSectionSounds(arg0, 0.5f, 0.8f, D_80802EB4_chinflatableboss, 4);
            if (actor_isAnimStopped(arg0)) {
                chinflatableboss_setState(arg0, 0x13);
            }
            break;
    }
    chinflatableboss_updateBonePosition(arg0);
}

void func_800F49A8(s32, s32);
extern f32 B_80803020_chinflatableboss[12][3];

s32 chinflatableboss_eventHandler(Actor *arg0, ActorEventId arg1, s32 arg2) {
    Struct_chinflatableboss_mem *mem;
    s32 index;
    s32 i;
    s32 count;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
        case 0xB:
            switch (arg2) {
                case 0x14:
                    chinflatableboss_setState(arg0, 0x11);
                    chinflatableboss_startSelfCamera(arg0, 0x31, 0x10);
                    event_sendToActorsOfType(0x46E, 7, 0);
                    return 4;
                case 0x31:
                    mem->unk49D = FALSE;
                    actor_mark_delete(arg0);
                    break;
                case 3:
                    if (!mem->unk49C) {
                        chinflatableboss_startSelfCamera(arg0, 0xC, 0x20);
                        return 4;
                    }
                    break;
                case 0xA:
                    mem->unk49D = FALSE;
                    break;
                case 0xC:
                case 0x19:
                case 0x22:
                    mem->unk49A = TRUE;
                    break;
                case 8:
                    func_80108B04(arg0, 2);
                    chinflatableboss_startSelfCamera(arg0, 0xA, 0x10);
                    return 4;
            }
            return 3;
        case 0x2E:
            chinflatableboss_handleDialogResult(arg0, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
            break;
        case 0x2F:
            chinflatableboss_queueDialogEvent(arg0, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
            break;
        case 0x3D:
            switch (arg2) {
                case 0:
                    chinflatableboss_spawnArenaProps(arg0);
                    break;
                case 1:
                    chinflatableboss_spawnSegmentChild(arg0);
                    break;
                case 2:
                    chinflatableboss_spawnSegmentEffects(arg0);
                    break;
                case 3:
                    chinflatableboss_startArenaCamera(arg0);
                    break;
            }
            break;
        case 0x32:
            if (mem->unk498 == 2) {
                mem->unk498 = 3;
                mem->unk49A = FALSE;
                character_resetDrone(character_getActiveIndex());
                character_setDroneCallback(character_getActiveIndex(), func_8010D5DC, arg0->marker);
                character_droneToPositionAtSpeed(character_getActiveIndex(), mem->unk48[1], 300.0f);
                chinflatableboss_startSelfCamera(arg0, 0x19, 0x20);
                _subaddiedialog_show(arg0->marker, 0x10CC, 0x44, arg0->position, 0x3A);
                event_sendToActorsOfType(0x46E, 8, 0);
            } else {
                mem->unk499 = 1;
                character_setControlStateWithPosition(character_getActiveIndex(), 2, arg0->position);
            }
            break;
        case 0x3F:
            chinflatableboss_checkSectionDialog(arg0, *(ActorMarker **)&arg2);
            break;
        case 0x40:
            chinflatableboss_popSection(arg0, *(ActorMarker **)&arg2);
            break;
        case 6:
            event_setVector(mem->unk1C);
            break;
        case 0xA:
            index = character_getActiveIndex();
            arg0->unk64_16 = TRUE;
            mem->unk498 = 2;
            character_resetDrone(index);
            func_800F49A8(index, 1);
            character_setDroneCallback(index, func_8010D5DC, arg0->marker);
            character_droneToPositionAtSpeed(index, mem->unk48[0], 300.0f);
            chinflatableboss_startSelfCamera(arg0, 0x2F, 0x20);
            break;
        case 0x95:
            if (mem->unk496) {
                mem->unk496 = FALSE;
                func_800FDC28(1);
            }
            break;
        case 0x96:
            if (!game_isReplayMinigame()) {
                return 0;
            }
            _subaddiedialog_show(arg0->marker, 0xCEB, 0x146, arg0->position, 0x3A);
            break;
        case 0x9F:
            func_800FDC28(0);
            chinflatableboss_setState(arg0, 5);
            break;
        case 0x1F:
            chinflatableboss_drawSegments(arg0, *(GraphicsBuffers **)&arg2);
            break;
        case 0xA2:
            count = 0;
            if (!arg0->unk7C_12) {
                return 0;
            }
            for (i = 0; i < 12; i++) {
                if (mem->unk487[i] == 1) {
                    chinflatableboss_findSegmentHit(arg0, B_80803020_chinflatableboss[count], i + 3);
                    count++;
                }
            }
            event_setPointerArg(B_80803020_chinflatableboss);
            return count;
        default:
            return 0;
    }
    return 1;
}

void chinflatableboss_setState(Actor *arg0, s32 arg1) {
    Struct_chinflatableboss_mem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    func_80102424(arg0, arg1);
    switch (arg1) {
        case 0xB:
            anctrl_setTransitionDuration(actor_getAnimCtrl(arg0), 0.8f);
            mem->unk495 = D_80802D8C_chinflatableboss[chinflatableboss_getSectionIndex(arg0)];
            break;
        case 0xD:
            anctrl_setTransitionDuration(actor_getAnimCtrl(arg0), 0.8f);
            mem->unk44 = arg0->scale;
            break;
        case 0xE:
            chinflatableboss_startSelfCamera(arg0, 0x2B, 0x30);
            _subaddiedialog_show(arg0->marker, 0x1084, 0x10C, arg0->position, 0x3A);
            actor_disableCollision(arg0);
            anctrl_setTransitionDuration(actor_getAnimCtrl(arg0), 0.8f);
            break;
        case 0x10:
            arg0->unk64_16 = FALSE;
            break;
    }
}

void chinflatableboss_checkSectionDialog(Actor *arg0, ActorMarker *arg1) {
    Struct_chinflatableboss_mem *mem = actor_getAdditionalMem(arg0, 0);
    s32 index;

    if (!flag_getValue(FLAG0_005_UNK) && (s32)arg0->marker->unk18_17 >= 3 && (s32)arg0->marker->unk18_17 < 15 && mem->unk487[index = (s32)arg0->marker->unk18_17 - 3] != 2) {
        _subaddiedialog_show(arg0->marker, 0x1086, 0x10E, arg0->position, 0x3A);
        flag_setValueTrue(FLAG0_005_UNK);
        arg0->unk74_30 = TRUE;
    }
}

void chinflatableboss_popSection(Actor *arg0, ActorMarker *arg1) {
    Struct_chinflatableboss_mem *mem;
    s32 index;
    f32 sp44[3];
    f32 sp38[3];
    s32 size;

    mem = actor_getAdditionalMem(arg0, 0);
    if ((s32)arg0->marker->unk18_17 >= 3 && (s32)arg0->marker->unk18_17 < 15) {
        index = (s32)arg0->marker->unk18_17 - 3;
        if (mem->unk487[index] != 2) {
            size = chinflatableboss_findSegmentHit(arg0, sp44, arg0->marker->unk18_17);
            _subaddieaudioquick_playSound(arg0, sp44, D_80802F08_chinflatableboss);
            chinflatableboss_spawnPopParticles(arg0, sp44, size);
            chinflatableboss_getSegmentPosition(arg0, index, sp38);
            mem->unk43C[index] = chinflatableboss_spawnSegmentEmitter(arg0, sp44, sp38);
            chinflatableboss_setSegmentState(arg0, index, 2);
            chinflatableboss_setState(arg0, 0xC);
            anctrl_setTransitionDuration(actor_getAnimCtrl(arg0), 0.8f);
            mem->unk493 = 1;
            switch (chinflatableboss_getSectionsRemaining(arg0)) {
                case 11:
                    flag_setValueTrue(FLAG0_005_UNK);
                    _subaddiedialog_show(arg0->marker, 0x1085, 0x10E, arg0->position, 0x3A);
                    chinflatableboss_startSelfCamera(arg0, 0x2D, 0x20);
                    arg0->unk74_30 = TRUE;
                    break;
                case 0:
                    flag_setValueTrue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG);
                    chinflatableboss_startSelfCamera(arg0, 0x29, 0x30);
                    break;
            }
        }
    }
}

void chinflatableboss_spawnPopParticles(Actor *arg0, f32 *arg1, s32 arg2) {
    f32 sp3C[3];
    f32 sp30[3];
    s32 emitter;

    chinflatableboss_getSegmentPosition(arg0, arg0->marker->unk18_17 - 3, sp30);
    ml_getdiff_vec3f(sp3C, arg1, sp30);
    ml_vec3f_set_length(sp3C, arg2 * 0.5f);
    ml_vec3f_add(sp3C, arg1);
    emitter = func_800BABB8(0, arg1, sp3C, arg0->scale, D_80802F2C_chinflatableboss);
    particleEmitter_setSpawnSphere((unkStruct800BA198 *)emitter, (s16)(s32)(arg2 * 0.4f), (s16)(s32)(arg2 * 0.6f));
    func_800BA670((unkStruct800BA198 *)emitter, D_80802F14_chinflatableboss[arg0->marker->unk18_17 - 3]);
    particleEmitter_emitN(emitter, 8);
}

void chinflatableboss_drawSegments(Actor *arg0, GraphicsBuffers *arg1) {
    Struct_chinflatableboss_mem *mem;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    actor_lockModelAsset(arg0);
    _suexpression_applyJointRotation(actor_getAdditionalMem(arg0, 1), arg0);
    if (!arg0->unk64_20) {
        chinflatableboss_updateBonePosition(arg0);
    }
    modelRender_setAnimMtxList(actor_getAnimMtxList(arg0));
    func_800DF830(1);
    modelRender_setRefPoints(refPoints_getBuffer());
    modelRender_setVertexList(actor_getModelVtxList(arg0, arg1));
    modelRender_setLighting(2, ((Struct_chinflatableboss_7A *)arg0)->unk7A_6, 0, _subaddiefade_getAlpha(arg0));
    modelRender_setVertexColors(vtxList_getColorList(arg0->unk60));
    func_80101934(arg0);
    actor_unlockModelAsset(arg0);
    for (i = 0; i < 15; i++) {
        modelRender_setAppendageVisibility(i + 3, mem->unk478[i]);
    }
    arg0->unk7C_12 = TRUE;
    arg0->unk64_20 = FALSE;
}

void chinflatableboss_draw(Actor *arg0, GraphicsBuffers *arg1) {
    Struct_chinflatableboss_mem *mem;
    s32 i;
    ModelBin *model;
    UNKfunc_800DBEB0_ARG0 *sp58;
    f32 sp4C[3];
    f32 sp40[3];
    void *sp3C;
    void *sp38;

    mem = actor_getAdditionalMem(arg0, 0);
    model = actor_drawModelWithCallback(arg0, actor_sendOnscreenEvent);
    if (arg0->unk7C_12) {
        sp58 = refPoints_getBuffer();
        refPoints_getPosition(sp58, 4, mem->unk1C);
        refPoints_getPosition(sp58, 5, mem->unk28);
        refPoints_getPosition(sp58, 6, mem->unk34);
    }
    if (model && (s32)arg0->unk70_10 < 0x10) {
        sp3C = modelbin_getSkeleton(model);
        sp38 = asset_load(0x637);
        ml_vec3f_clear(sp4C);
        if (animMtxList_getBonePosition(actor_getAnimMtxList(arg0), sp3C, 0xC, sp40)) {
            ml_vec3f_apply_scale(sp40, arg0->actorDataf[4]);
            ml_rotateOffsetByRotation(sp40, arg0->rotation, sp40[0], sp40[1], sp40[2]);
            ml_vec3f_add(sp40, arg0->position);
            sp40[1] = arg0->position[1];
            modelRender_setEnvAlpha(_subaddiefade_getAlpha(arg0));
            func_800DF830(3);
            modelRender_drawModel(sp40, sp4C, arg0->actorDataf[4] * 9.0f, NULL, (s32)sp38);
        }
        if (animMtxList_getBonePosition(actor_getAnimMtxList(arg0), sp3C, 0x1A, sp40)) {
            ml_vec3f_apply_scale(sp40, arg0->actorDataf[4]);
            ml_rotateOffsetByRotation(sp40, arg0->rotation, sp40[0], sp40[1], sp40[2]);
            ml_vec3f_add(sp40, arg0->position);
            sp40[1] = arg0->position[1];
            modelRender_setEnvAlpha(_subaddiefade_getAlpha(arg0));
            func_800DF830(3);
            modelRender_drawModel(sp40, sp4C, arg0->actorDataf[4] * 9.0f, NULL, (s32)sp38);
        }
        modelRender_setEnvAlpha(_subaddiefade_getAlpha(arg0));
        func_800DF830(3);
        modelRender_drawModel(arg0->position, sp4C, arg0->actorDataf[4] * 1.4f * 9.0f, NULL, (s32)sp38);
    }
    for (i = 0; i < 12; i++) {
        if (mem->unk43C[i]) {
            particleEmitter_draw(mem->unk43C[i], arg1, 0);
        }
    }
    if (mem->unk434) {
        particleEmitter_draw(mem->unk434, arg1, 0);
    }
}

void chinflatableboss_chooseTargetPoint(Actor *arg0) {
    Struct_chinflatableboss_mem *mem = actor_getAdditionalMem(arg0, 0);
    s16 sp28[2];

    _subaddieDll_setRandomBounds((mem->unk494 ^= 1) ? mem->unk0 : mem->unk8, sp28);
    mem->unk10[0] = sp28[0];
    mem->unk10[1] = arg0->position[1];
    mem->unk10[2] = sp28[1];
    arg0->actorDataf[0] = rand_fBounded(0.0f, 1000.0f);
    arg0->actorDataf[1] = arg0->position[1];
    arg0->actorDataf[2] = rand_fBounded(0.0f, 1000.0f);
    mem->unk497 = 1;
}

void chinflatableboss_getSegmentPosition(Actor *arg0, s32 arg1, f32 *arg2) {
    Struct_chinflatableboss_mem *mem = actor_getAdditionalMem(arg0, 0);

    ml_vec3f_copy(arg2, (arg1 >= 3 && arg1 < 6) ? mem->unk34 : mem->unk28);
}

void chinflatableboss_handleDialogResult(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x10CC:
            return;
        case 0x1082:
            _chintrotext_queueText(0x18B9, 3, 1, 0);
            /* fallthrough */
        case 0x1087:
            chinflatableboss_setState(arg0, 4);
            anctrl_setTransitionDuration(actor_getAnimCtrl(arg0), 0.8f);
            chinflatableboss_startSelfCamera(arg0, 3, 0x20);
            break;
        case 0x1083:
            chinflatableboss_finishEncounter(arg0);
            break;
        case 0x1085:
        case 0x1086:
            arg0->unk74_30 = FALSE;
            break;
        case 0x1084:
            actor_setAnimSmoothTransition(arg0, 0);
            actor_setScale(arg0, arg0->scale * 4.0f);
            chinflatableboss_setState(arg0, 0xF);
            chinflatableboss_updateBonePosition(arg0);
            chinflatableboss_startSelfCamera(arg0, 0xB, 0x38);
            break;
        case 0xCEB:
            if (arg2 > 0) {
                _gcfrontend_resetAction();
            } else {
                _gcfrontend_resetCurrentAction();
            }
            break;
    }
    anctrl_setTransitionDuration(actor_getAnimCtrl(arg0), 0.8f);
}

void chinflatableboss_queueDialogEvent(Actor *arg0, s32 arg1, s32 arg2) {
    if (arg1 == 0x1085) {
        func_80108B04(arg0, 0);
    }
}

void chinflatableboss_updateMovement(Actor *arg0) {
    Struct_chinflatableboss_mem *mem = actor_getAdditionalMem(arg0, 0);

    arg0->unk54 = func_80102D78(arg0, arg0->actorDataf);
    arg0->actorDataf[3] = ml_moveTowards_f(arg0->actorDataf[3], mem->unk40, time_getDelta() * 200.0f);
    func_80102BF8(arg0, 0.1f, 3.0f, 60.0f);
    actor_moveWithScale(arg0, 5, func_800F3780(actor_getAnimTimer(arg0), D_80802F68_chinflatableboss, 5));
    if (ml_vec3f_within_horizontal_distance(arg0->actorDataf, 400.0f, arg0->position)) {
        if (mem->unk497) {
            chinflatableboss_setState(arg0, 7);
            ml_vec3f_copy(arg0->actorDataf, mem->unk10);
            mem->unk497 = 0;
            arg0->unk58 = rand_fBounded(4.0f, 6.0f);
        } else if (!mem->unk493) {
            chinflatableboss_setState(arg0, 9);
            arg0->unk58 = rand_fBounded(6.0f, 8.0f);
        } else {
            chinflatableboss_setState(arg0, 0xA);
        }
        anctrl_setTransitionDuration(actor_getAnimCtrl(arg0), 0.8f);
    }
}

s32 chinflatableboss_getSectionIndex(Actor *arg0) {
    return (0xC - chinflatableboss_getSectionsRemaining(arg0)) / 2;
}

s32 chinflatableboss_getSectionsRemaining(Actor *arg0) {
    Struct_chinflatableboss_mem *mem = actor_getAdditionalMem(arg0, 0);
    s32 count = 12;
    s32 i;

    for (i = 0; i < 12; i++) {
        if (mem->unk487[i] == 2) {
            count--;
        }
    }
    return count;
}

void chinflatableboss_spawnSegmentChild(Actor *arg0) {
    Struct_chinflatableboss_mem *mem;
    Actor *child;
    s32 index;

    mem = actor_getAdditionalMem(arg0, 0);
    index = chinflatableboss_getSectionIndex(arg0);
    child = func_80108528(0x13D, mem->unk1C, 0, &arg0);
    actor_setScale(child, arg0->scale);
    child->unk3C = arg0->marker;
    child->unk6C_0 = chinflatableboss_getSectionsRemaining(arg0);
    child->unk58 = D_80802D98_chinflatableboss[index];
}

void chinflatableboss_spawnArenaProps(Actor *arg0) {
    Struct_chinflatableboss_mem *mem = actor_getAdditionalMem(arg0, 0);

    _chappearfx_queueSpawn(func_80108528(0x13E, mem->unk254[0].unk0, mem->unk254[0].unk10, &arg0), 0x22, 0, 1.0f);
    func_80108528(0x36E, mem->unk254[0].unk0, mem->unk254[0].unk10, &arg0);
    if (!flag_getValue(FLAG2_6AC_UNK)) {
        flag_setValueTrue(FLAG2_6AC_UNK);
        chinflatableboss_startSelfCamera(arg0, 8, 0x30);
    } else {
        chinflatableboss_stopCamera(arg0);
        chinflatableboss_spawnSegmentEffects(arg0);
    }
}

void chinflatableboss_spawnSegmentEffects(Actor *arg0) {
    Struct_chinflatableboss_mem *mem = actor_getAdditionalMem(arg0, 0);
    s32 i;

    for (i = 0; i < mem->unk6C; i++) {
        _chappearfx_spawnForActor(actor_spawnWithYaw_f32(0x234, mem->unk70[i].unk0, mem->unk70[i].unk10), 0x20, 2, 1.0f);
    }
}

void chinflatableboss_startArenaCamera(Actor *arg0) {
    f32 sp2C[3];
    ActorMarker *sp28;
    ActorMarker *marker;

    marker = arg0->marker;
    ml_vec3f_copy(sp2C, arg0->position);
    sp2C[1] = 5000.0f;
    sp28 = collectable_spawnUncollectedItem(0x17, 1, sp2C, 0, 0);
    chinflatableboss_startActorCamera(actorList_getFromMarker(marker), sp28, 0x14, 0x438);
}

void *chinflatableboss_spawnSegmentEmitter(Actor *arg0, f32 *arg1, f32 *arg2) {
    return (void *)func_800BABB8(0, arg1, arg2, arg0->scale * 0.75f, D_80802F90_chinflatableboss);
}

void *chinflatableboss_spawnBodyEmitter(Actor *arg0, f32 *arg1, f32 *arg2) {
    return (void *)func_800BABB8(0, arg1, arg2, arg0->scale * 0.75f, D_80802FC4_chinflatableboss);
}

void chinflatableboss_updateEmitters(Actor *arg0) {
    Struct_chinflatableboss_mem *mem = actor_getAdditionalMem(arg0, 0);
    s32 i;
    void **emitter = mem->unk43C;
    u8 *sound = mem->unk46C;
    f32 sp6C[3];
    f32 sp60[3];
    f32 sp54[3];

    for (i = 0; i < 12; i++, emitter++, sound++) {
        if (*emitter || *sound) {
            chinflatableboss_getSegmentPosition(arg0, i + 3, sp60);
            chinflatableboss_findSegmentHit(arg0, sp6C, i + 3);
            *sound = _subaddieaudioloop_setActive(*sound, sp6C, *emitter && particleEmitter_getParticleCount(*emitter) >= 8, D_80802FF8_chinflatableboss, arg0->unk70_0);
            if (*emitter) {
                particleEmitter_updateIfPresent(*emitter, sp6C, sp60, arg0->scale, NULL);
                if (particleEmitter_isFinished(*emitter)) {
                    mem->unk43C[i] = (void *)particleEmitter_free(*emitter);
                }
            }
        }
    }
    if (mem->unk434 || mem->unk438) {
        _subaddieskeleton_getReferenceOrActorPosition(arg0->marker, 7, sp54);
        mem->unk438 = _subaddieaudioloop_setActive(mem->unk438, sp54, mem->unk434 && actor_getAnimTimer(arg0) < 0.43f, D_80802FF8_chinflatableboss, arg0->unk70_0);
        if (mem->unk434) {
            particleEmitter_updateIfPresent(mem->unk434, sp54, mem->unk28, arg0->scale, NULL);
            if (particleEmitter_isFinished(mem->unk434)) {
                mem->unk434 = (void *)particleEmitter_free(mem->unk434);
            }
        }
    }
}

void chinflatableboss_playSectionSounds(Actor *arg0, f32 arg1, f32 arg2, f32 *arg3, s16 arg4) {
    s32 i;
    f32 volume;
    u8 id;

    for (i = 0; i < arg4; i++) {
        if (actor_isAnimAt(arg0, arg3[i])) {
            volume = ml_map_f(i, 0.0f, arg4, arg1, arg2);
            id = _subaddieaudioquick_newSoundSource(arg0, arg0->position);
            sfxsource_setTimedPitchRamp(id, 0.15f, 0.25f, volume, volume + 0.12f);
            sfxsource_playSoundList(id, arg0->position, D_80803008_chinflatableboss);
        }
    }
}

f32 chinflatableboss_getTargetScale(Actor *arg0) {
    Struct_chinflatableboss_mem *mem = actor_getAdditionalMem(arg0, 0);
    f32 scale = 1.4f;
    s32 i;

    for (i = 0; i < 12; i++) {
        if (mem->unk487[i] == 2) {
            scale *= 0.85f;
        }
    }
    return scale;
}

void chinflatableboss_updateScale(Actor *arg0) {
    Struct_chinflatableboss_mem *mem = actor_getAdditionalMem(arg0, 0);
    f32 sp18 = mem->unk44 - chinflatableboss_getTargetScale(arg0);

    actor_setScale(arg0, mem->unk44 - (actor_getAnimTimer(arg0) * sp18));
}

void chinflatableboss_setInflatedState(Actor *arg0) {
    Struct_chinflatableboss_mem *mem;
    f32 duration;

    mem = actor_getAdditionalMem(arg0, 0);
    mem->unk40 = D_80802D80_chinflatableboss[chinflatableboss_getSectionIndex(arg0)];
    arg0->actorDataf[3] = 0.0f;
    chinflatableboss_setState(arg0, mem->unk497 ? 6 : 8);
    duration = (D_80802D80_chinflatableboss[0] / mem->unk40) * 5.0f;
    actor_setAnimDuration(arg0, duration);
    anctrl_setTransitionDuration(actor_getAnimCtrl(arg0), 0.8f);
}

s32 chinflatableboss_findSegmentHit(Actor *arg0, f32 *arg1, s32 arg2) {
    f32 sp4C[3];
    f32 sp48;
    s32 model;

    if (!func_800AE0B8(actor_getAnimMtxList(arg0))) {
        ml_vec3f_copy(arg1, arg0->position);
        return 0;
    }
    model = marker_loadModel(arg0->marker);
    ml_vec3f_assign_value(sp4C, 0.0f, arg0->rotation[1], 0.0f);
    if (!vtxList_getSphere(modelbin_getUnk14List(model), arg2, arg0->position, sp4C, arg0->scale, NULL, actor_getAnimMtxList(arg0), arg1, &sp48)) {
        ml_vec3f_copy(arg1, arg0->position);
        return 0;
    }
    return sp48;
}

void chinflatableboss_updateBonePosition(Actor *arg0) {
    s32 pad;
    Animation *anim;
    AnimCtrl *animCtrl;
    f32 sp28[3];
    void *sp24;

    animCtrl = actor_getAnimCtrl(arg0);
    if (arg0->unk64_16) {
        sp24 = modelbin_getSkeleton((ModelBin *)marker_loadModel(arg0->marker));
        anctrl_updateAnimation(animCtrl);
        anim_buildModelMatrices((s16)arg0->marker->unk10, (s32)sp24, anctrl_getAnimation(animCtrl));
        anim = anctrl_getAnimation(animCtrl);
        boneTransformList_getTranslation(func_8008C27C(anim), 3, sp28);
        arg0->actorDataf[4] = sp28[0] * arg0->scale;
        arg0->unk64_20 = TRUE;
    }
}

s32 chinflatableboss_updatePlayerDrone(Actor *arg0) {
    Struct_chinflatableboss_mem *mem = actor_getAdditionalMem(arg0, 0);

    switch (mem->unk498) {
        case 1:
            break;
        case 3:
            if (mem->unk49A && mem->unk499) {
                if (!mem->unk49B) {
                    flag_setValueTrue(FLAG0_002_UNK);
                    chinflatableboss_setState(arg0, 2);
                    anctrl_setTransitionDuration(actor_getAnimCtrl(arg0), 0.8f);
                    func_8010A85C(arg0, 1);
                    chinflatableboss_startSelfCamera(arg0, 1, 0x20);
                    mem->unk49B = 1;
                    func_800FDC28(1);
                }
                if (arg0->unk70_10 == 4) {
                    mem->unk49A = mem->unk499 = 0;
                    character_setControlState(character_getActiveIndex(), 0);
                    character_resetDrone(character_getActiveIndex());
                    character_setDroneCallback(character_getActiveIndex(), func_8010D5DC, arg0->marker);
                    character_droneToPositionAtSpeed(character_getActiveIndex(), mem->unk48[2], 400.0f);
                    mem->unk498 = 4;
                }
            }
            break;
        case 5:
            if (arg0->unk70_10 == 4) {
                mem->unk49A = 0;
                mem->unk499 = 1;
                character_setControlState(character_getActiveIndex(), 0);
                character_resetDrone(character_getActiveIndex());
                character_setDroneCallback(character_getActiveIndex(), func_8010D5DC, arg0->marker);
                character_droneToPositionAtSpeed(character_getActiveIndex(), mem->unk48[2], 400.0f);
                mem->unk498 = 4;
            }
            break;
        case 6:
            break;
    }
    return 0;
}

void chinflatableboss_finishEncounter(Actor *arg0) {
    Struct_chinflatableboss_mem *mem = actor_getAdditionalMem(arg0, 0);

    func_800FDC28(4);
    chinflatableboss_stopCamera(arg0);
    playerCamera_start();
    chinflatableboss_setInflatedState(arg0);
    flag_setValueTrue(FLAG0_001_STATE_CANARY_MARY_CAGE_BROKEN);
    flag_setValueTrue(FLAG_17F_RETRY_BOSS_MR_PATCH);
    _gcfrontend_markEntryComplete(0x25);
    character_setControlState(character_getActiveIndex(), 0);
    mem->unk498 = 6;
    actor_enableCollision(arg0);
    actor_setMarkerCollisionFlag(arg0, 1);
}

void chinflatableboss_updateSectionCountHud(Actor *arg0) {
    if (flag_getValue(FLAG0_001_STATE_CANARY_MARY_CAGE_BROKEN) && !flag_getValue(FLAG0_003_UNK)) {
        hud_setItemValue(0xEC, chinflatableboss_getSectionsRemaining(arg0), 0);
    }
}

void chinflatableboss_startSelfCamera(Actor *arg0, s32 arg1, s32 arg2) {
    chinflatableboss_startActorCamera(arg0, arg0->marker, arg1, arg2);
}

void chinflatableboss_startActorCamera(Actor *arg0, ActorMarker *arg1, s32 arg2, s32 arg3) {
    Struct_chinflatableboss_mem *mem = actor_getAdditionalMem(arg0, 0);

    if (mem->unk49D) {
        arg3 |= 0x2000;
        _capod_entrypoint_14();
    }
    _capod_entrypoint_13(arg1, arg0->marker, arg2, arg3);
    mem->unk49D = 1;
}

void chinflatableboss_stopCamera(Actor *arg0) {
    Struct_chinflatableboss_mem *mem = actor_getAdditionalMem(arg0, 0);

    if (mem->unk49D) {
        _capod_entrypoint_14();
        mem->unk49D = 0;
    }
}

void chinflatableboss_setSegmentState(Actor *arg0, s32 arg1, s32 arg2) {
    Struct_chinflatableboss_mem *mem = actor_getAdditionalMem(arg0, 0);

    mem->unk487[arg1] = arg2;
    if (arg1 >= 9) {
        arg1 = arg1 + arg1 - 9;
        mem->unk478[arg1] = arg2;
        mem->unk478[arg1 + 1] = arg2;
    } else {
        mem->unk478[arg1] = arg2;
    }
}
