#include "common.h"
#include "gameflags.h"
#include "maps.h"
#include "core2/1EA5180.h"

typedef struct {
    s32 unk0;
    s32 unk4;
} KlungoCamera;

// one entry per fight
typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u16 unk6;
    KlungoCamera unk8[10];
    f32 unk58;
    f32 unk5C;
    f32 unk60;
    f32 unk64;
    f32 unk68;
    f32 unk6C;
    f32 unk70;
    s16 unk74;
    s16 unk76;
    s16 unk78;
    s16 unk7A;
    s16 unk7C;
    s16 unk7E[3];
} KlungoFight;

typedef struct {
    u8 pad0[0x6];
    u16 unk6;
    u8 pad8[0x4];
} KlungoRoute;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    f32 unkC;
    s16 unk10;
    u8 unk12;
    f32 unk14;
    u16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    f32 unk30[3];
    f32 unk3C;
    s16 unk40;
    s16 unk42;
    s16 unk44;
    s16 unk46;
    u8 unk48;
    u8 unk49;
    f32 unk4C[6];
    f32 unk64[6];
    KlungoRoute unk7C;
    s32 unk88;
} KlungoMem;

void _chbaddiesetup_addCallbackWithFiveArgs(s32, s32, s32, s32, s32, s32);
void _chintrotext_queueText(s32, s32, s32, s32);
s32 _chintrotext_showPending(s32);
void _gcfrontend_markEntryComplete(s32);
void _gcfrontend_resetCurrentAction(void);
void _gcfrontend_resetAction(void);
s32 _glcutDll_isSpecialCutsceneActive(void);
void _glcutDll_startCutscene(MapId, u32);
s16 _glsplinefind_getIndexFromActorId(u32, f32 *);
void _plcamera_resetBehindCharacter(s32);
s32 _plcamera_setTargetParams(u32, f32[3], f32);
s32 _plcamera_getCameraState(u32);
void _spawnQueue_bundleWithYaw_f32();
s8 _subaddieaudioloop_freeSource(u8);
u8 _subaddieaudioquick_newSoundSource(Actor *, f32 *);
void _subaddieaudioquick_playSound(Actor *, f32[3], s32 *);
s32 _subaddieaudioquick_playAtAnimTime(Actor *, f32 *, u32 *, f32);
s32 _subaddieaudioquick_playAtAnimTimes(Actor *, f32 *, u32 *, u32 *);
s32 _subaddiedialog_show(ActorMarker *, u32, u32, f32 *, u32);
s32 _subaddiefade_getAlpha(Actor *);
void _subaddiefade_setAlpha(Actor *, s32);
void _subaddiefade_startFadeOut(Actor *);
s32 _subaddiefind_countActorsByPropId(s32);
s32 _subaddiemarker_getPoints(void *, s32, f32 *, s32);
void _subaddierouteDll_initSearchResult(Actor *, void *, f32 *);
void _subaddierouteDll_updateIdealYaw(Actor *, void *, s32, f32, f32, f32);
void _subaddierouteDll_updateRandomYaw(Actor *, void *, s32, u32, f32, s32, s32);
s32 _subaddierouteDll_findOpenRouteDirection(Actor *, void *, f32, f32, f32, s32);
s32 _subaddieskeleton_getBonePosition(Actor *, s32, f32[3]);
s32 _subaddieskeleton_tryGetReferencePosition(ActorMarker *, s32, f32[3]);
void _sudeflect_updateSphereCollisions(f32 *, f32, f32, s32);
void _suexpression_free(Actor *, u32);
void _suexpression_update(void *, ActorMarker *, u32);
void _suexpression_setPlayerGazeSuppression(void *, s32);
void _susubgame_init(Actor *, void *, s32);
void _susubgame_setDuration(Actor *, void *, s32);
s32 _susubgame_handleDialogCamera(Actor *, void *, s32, u32);
s32 _susubgame_stopCameras(Actor *, void *);
void _susubgame_setPlayerViews(Actor *, void *, s32, s32, s32);
void _susubgame_switchPlayerToUcam(Actor *, void *, s32, s32, s32);
void _susubgame_setViewBounds(void *, s32 *);
s32 actor_disableCollision(Actor *);
void *actor_getAdditionalMem(Actor *, u32);
s32 actor_getAnimIndex(Actor *);
f32 actor_getAnimTimer(Actor *);
s32 actor_isAnimAt(Actor *, f32);
s32 actor_isAnimStopped(Actor *);
void actor_mark_delete(Actor *);
void actor_setAnimDuration(Actor *, f32);
u32 character_getActiveIndex(void);
s32 character_includedInTransformMask(s32, s32);
s32 event_sendToActorsOfType(s32, s32, s32);
s32 flag_getMultipleValue(GameFlag, s32);
s32 flag_getValue(GameFlag);
void flag_setMultipleValue(GameFlag, s32, s32);
void flag_setValueTrue(GameFlag);
s32 activePlayer_pushOutOfSphere(f32[3], f32, f32);
s32 func_800B53A4(s32);
void particleEmitter_setColorRgba(s32, s32 *);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
s32 func_800C0638(void);
void sfxsource_play(u8);
u8 sfxsource_playSoundList(u8, f32 *, s16 *);
s32 collision_findLineHit(f32[3], f32[3], f32[3], s32);
s32 gcbound_getRoutePointCount(s32);
s32 flag_countSet(GameFlag, s32);
void modelRender_setVisibilityCheck(s32);
void modelRender_setEnvColorAndAlpha(s32, s32, s32, s32);
s32 camShake_play(s32, f32, f32);
f32 ml_mapEaseInOut_f(f32, f32, f32, f32, f32);
f32 ml_getYawBetween(f32[3], f32[3]);
void character_resetDrone(s32);
void func_800F49A8(s32, s32);
void character_setDroneCallback(s32, void *, ActorMarker *);
void character_droneToPositionAtSpeed(s32, f32 *, f32);
void character_setCameraOverrideState(s32, s32);
void character_clearCameraOverrideState(s32);
s32 character_getCameraIndex(s32);
void character_applySwapControlState(s32, s32);
void character_warpToPosition(s32, f32 *);
void func_800FC6B0(s32);
void func_800FDC28(u32);
void actor_callInitOnce(Actor *);
s32 actor_preDraw(Actor *);
s32 actor_sendOnscreenEvent(Actor *);
void *actor_drawModelWithCallback(Actor *, s32 (*)(Actor *));
s32 actor_findReachedAnimTime(Actor *, f32 *);
f32 actor_getStateDuration(Actor *, s32);
void func_80102424(Actor *, s32);
void func_80102BF8(Actor *, f32, f32, f32);
f32 func_80102D78(Actor *, f32 *);
void actor_setScale(Actor *, f32);
s32 actor_setModelKeepAnimCtrl(Actor *, u16, u16);
void actor_getCenterPosition(Actor *, f32 *);
s32 actor_playFootstep(Actor *, f32 *);
void func_80105834(Actor *);
void actor_startPath(Actor *, s32, f32, u32);
s32 actor_isAtPathEnd(Actor *);
void func_80105BAC(Actor *);
Actor *actor_spawnChild(s32, Actor **);
Actor *func_80108528(s32, f32 *, s32, Actor **);
void func_80108B04(Actor *, u32);
void actor_setMarkerCollisionFlag(Actor *, s32);
void actor_setDrawListBit(Actor *, s32);
s32 actor_updateMovement(Actor *, s32);
s32 actor_isWithinHorizontalRangeOfPlayer(f32 *, s32);
void player_predictPosition(s32, f32 *, f32);
s32 func_8010D5DC(s32, s32);
void func_8010D600(f32 *);
void *camera_getPlayerCamera(s32);
void camera_turnTowards(void *, f32 *);
s32 game_isReplayMinigame(void);
MapId map_getCurrent(void);
void ml_translateAngleDist(f32 *, f32, f32);
void ml_vec3f_add(f32[3], f32[3]);
void ml_vec3f_clear(f32[3]);
void ml_vec3f_copy(f32[3], f32[3]);
f32 ml_vec3f_distance_sq(f32[3], f32[3]);
void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
void ml_vec3f_interpolate(f32 *, f32 *, f32 *, f32);
void modelRender_setAppendageVisibility(s32, s32);
f32 rand_fBounded(f32, f32);
s32 rand_iBounded(s32, s32);
void rumble_playEven(s32, f32, f32);
f32 time_getDelta(void);
s32 timer_reachedZero(f32 *);

s32 chklungo_findCurrentArena(void);
void chklungo_setState(Actor *actor, s32 state);
void chklungo_setPotionEffectState(Actor *actor, s32 state);
u8 chklungo_getPotionColor(Actor *actor);
void chklungo_setPlayerViews(Actor *actor, s32 arg1, s32 arg2);
void chklungo_startDialogue(Actor *actor, s32 arg1, s32 arg2);
void chklungo_updatePotionEffect(Actor *actor);
void chklungo_facePlayer(Actor *actor);
void chklungo_updateDeflection(Actor *actor);
void chklungo_playImpactEffects(Actor *actor);
void chklungo_playSmashEffects(Actor *actor);
void chklungo_playPotionSounds(Actor *actor);
void chklungo_playLoopingSound(Actor *actor);
s32 chklungo_stopCameras(Actor *actor);
void chklungo_faceOrigin(Actor *actor);
void chklungo_switchPlayerToCamera(Actor *actor, s32 arg1);
void chklungo_spawnSmashParticles(Actor *actor);
void func_808028E8_chklungo(Actor *actor);
void chklungo_scaleAnimationDuration(Actor *actor);
void chklungo_playFootstep(Actor *actor);
f32 func_808031E4_chklungo(Actor *actor);
s32 chklungo_hasSideClearance(Actor *actor);
void func_80802914_chklungo(Actor *actor);
void chklungo_spawnImpactDebris(Actor *actor);
void chklungo_updateCameraTrack(Actor *actor);
void chklungo_freeLoopSound(Actor *actor);
void chklungo_stopCameraTrack(Actor *actor);
void chklungo_choosePotionPosition(Actor *actor, f32 arg1);
void chklungo_playPotionSound(Actor *actor);
void chklungo_startCameraTrack(Actor *actor);
s32 chklungo_fadeOut(Actor *actor, f32 target, f32 speed);
void chklungo_playPotionVoice(Actor *actor);
s32 chklungo_fadeIn(Actor *actor, f32 target, f32 speed);
void chklungo_spawnBurstParticles(Actor *actor);
s32 chklungo_findGroundBelow(Actor *actor, f32 *position);
void chklungo_offsetFromNavigationPoint(Actor *actor, UNKfunc_800CC63C *point, f32 *arg2, f32 *dst);
UNKfunc_800CC63C *chklungo_findNearestNavigationPoint(Actor *actor, f32 *arg1);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chklungo_Anim;

void chklungo_update(Actor *actor);
void chklungo_updatePathAndFinish(Actor *actor);
void chklungo_draw(Actor *actor, s32 arg1);
void chklungo_free(Actor *actor);
void *func_80108ED0();
void chklungo_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chklungo_eventHandler(Actor *actor, ActorEventId arg1, s32 arg2);
void chklungo_handleEncounterEvent(Actor *actor, s32 arg1, s32 arg2);
s32 chklungo_findArenaEvent(Actor *actor, s32 arg1);
void chklungo_updateState(Actor *actor, s32 arg1);
void chklungo_spawnEncounterActor(Actor *actor, s32 arg1);
s32 chklungo_handleDialogCamera(Actor *actor, s32 arg1, s32 arg2);

KlungoFight D_808038A0_chklungo[3] = {
    { 321, 193, 32, 0x707, { { 18, 0x10030 }, { -1, 0 }, { 2, 48 }, { 5, 0x10438 }, { 8, 0x438 }, { 4, 0x438 }, { 20, 0x438 }, { 10, 0x438 }, { 12, 48 }, { 5, 0x438 } }, 1.2f, 0.0f, 15.0f, 20.0f, 3.0f, 4.0f, 300.0f, 0x1622, 0x1623, 0x1627, 0x1635, 0xFA0, { -0x2159, 0x71C0, 0 } },
    { 347, 442, 33, 0x90C, { { 17, 0x10030 }, { -1, 0 }, { 2, 48 }, { 5, 0x10438 }, { 8, 0x438 }, { 4, 0x438 }, { 20, 0x438 }, { 10, 0x438 }, { 12, 48 }, { 5, 0x438 } }, 1.0f, 0.4f, 15.0f, 20.0f, 2.0f, 3.0f, 400.0f, 0x1628, 0x1629, 0x162A, 0x1636, 0xBB8, { -0x2159, 0x71C0, 0 } },
    { 350, 183, 34, 0x90D, { { 18, 0x10030 }, { 20, 0x10031 }, { 2, 48 }, { 3, 0x10438 }, { 5, 0x438 }, { 7, 0x438 }, { 11, 0x438 }, { 13, 0x438 }, { 15, 48 }, { 3, 0x438 } }, 0.8f, 0.8f, 15.0f, 20.0f, 1.0f, 2.0f, 500.0f, 0x162B, 0x162C, 0x162D, 0x1637, 0x9C4, { -0x7f40, -0x3f40, 0 } },
};

s32 D_80803A2C_chklungo[4] = { 0x00130614, 0x000D00B3, 0x00CC0018, 0x00020000 };
f32 D_80803A3C_chklungo[4] = { 180.0f, 250.0f, 275.0f, 100.0f };

Struct_chklungo_Anim D_80803A4C_chklungo[36] = {
    { 0.0f, 0, 0 },
    { 7.67f, 0x25C, 1 },
    { 0.5f, 0x4B2, 1 },
    { 0.5f, 0x4B2, 1 },
    { 0.6f, 0x4B3, 2 },
    { 7.67f, 0x25C, 1 },
    { 7.67f, 0x25C, 1 },
    { 7.67f, 0x25C, 1 },
    { 7.67f, 0x25C, 1 },
    { 5.47f, 0x25D, 2 },
    { 7.67f, 0x25C, 1 },
    { 2.5f, 0x25E, 2 },
    { 7.67f, 0x267, 1 },
    { 1.2f, 0x25F, 2 },
    { 0.43f, 0x260, 2 },
    { 1.5f, 0x268, 2 },
    { 7.67f, 0x25C, 1 },
    { 0.7f, 0x264, 1 },
    { 0.43f, 0x266, 2 },
    { 0.7f, 0x264, 1 },
    { 7.67f, 0x25C, 1 },
    { 1.23f, 0x265, 66 },
    { 1.23f, 0x26A, 66 },
    { 0.7f, 0x264, 0x401 },
    { 0.43f, 0x266, 2 },
    { 7.67f, 0x25C, 0x401 },
    { 7.67f, 0x25C, 0x401 },
    { 7.67f, 0x25C, 1 },
    { 1.17f, 0x261, 1 },
    { 3.03f, 0x262, 2 },
    { 3.03f, 0x262, 132 },
    { 3.03f, 0x262, 132 },
    { 0.5f, 0x263, 2 },
    { 7.67f, 0x25C, 1 },
    { 7.67f, 0x25C, 1 },
    { 0.7f, 0x264, 1 },
};

ActorData D_80803B6C_chklungo = {
    /*0x0*/ 0xB3,
    /*0x2*/ 0x41E,
    /*0x4*/ 0xFFFF,
    /*0x6*/ 1,
    /*0x8*/ D_80803A4C_chklungo,
    /*0xC*/ chklungo_update,
    /*0x10*/ chklungo_updatePathAndFinish,
    /*0x14*/ chklungo_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 2.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4,
    /*0x26*/ 0x561,
    /*0x28*/ chklungo_free,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0xA0,
    /*0x32*/ 0,
    /*0x34*/ chklungo_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8020,
    /*0x3E*/ 0x1404,
    /*0x40*/ chklungo_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

u32 D_80803BB4_chklungo[3] = { 0x00130567, 0x000A00B3, 0x00020000 };
s32 D_80803BC0_chklungo[4] = { 0x00130615, 0x000D00F3, 0x010C0018, 0x00020000 };
s32 D_80803BD0_chklungo[4] = { 0x001304F8, 0x000A00B3, 0x00180002, 0x00000000 };
u32 D_80803BE0_chklungo[3] = { 0x001304A2, 0x00180002, 0x00000000 };
u32 D_80803BEC_chklungo[4] = { 0x0013049C, 0x000A00B3, 0x00180002, 0x00000000 };
u32 D_80803BFC_chklungo[4] = { 0x00130434, 0x000A00B3, 0x00180002, 0x00000000 };
u32 D_80803C0C_chklungo[4] = { 0x001305BA, 0x000D00F3, 0x010C0018, 0x00020000 };
u32 D_80803C1C_chklungo[4] = { 0x3EDC28F6, 0x3F000000, 0x3F19999A, 0xBF800000 };
u32 D_80803C2C_chklungo[4] = { 0x3F4F5C29, 0x3F6147AE, 0x3F733333, 0xBF800000 };
s32 D_80803C3C_chklungo[6] = { 0x00130417, 0x00164650, 0x000D00F3, 0x010C0001, 0x03201D4C, 0x00000000 };
f32 D_80803C54_chklungo[6] = { 0.06f, 0.15f, 0.24f, 0.53f, 0.61f, -1.0f };
u32 D_80803C6C_chklungo[2] = { 0x00130417, 0x00020000 };
u32 D_80803C74_chklungo[4] = { 0x00130614, 0x000A00B3, 0x00180002, 0x00000000 };

s16 D_80803C84_chklungo[10] = {
    0x0306, 0x0013, 0x04F7, 0x000D, 0x008C, 0x00A6, 0x0018, 0x0002,
    0x0011, 0x0000,
};

u32 D_80803C98_chklungo[4] = { 0x001304F8, 0x000D00C0, 0x00D90018, 0x00020000 };
u32 D_80803CA8_chklungo[4] = { 0x001304ED, 0x000D00C0, 0x00D90002, 0x00000000 };
s32 D_80803CB8_chklungo[2] = { 0x00130417, 0x00020000 };

s32 D_80803CC0_chklungo[13] = {
    0x001D09DD, 0x002B0180, 0x02000022, 0x01800200, 0x03800400, 0x00150000, 0x00990027, 0xFF9CFF9C,
    0x00640064, 0x00190000, 0x0007002D, 0x00FA015E, 0x011A0000,
};

s32 D_80803CF4_chklungo[4] = { 0x00130413, 0x0018000D, 0x00C000D9, 0x00020000 };

u8 D_80803D04_chklungo[20] = {
    1, 2, 3, 1, 3, 2, 2, 1,
    3, 2, 3, 1, 3, 2, 1, 3,
    1, 2, 0, 0,
};

s32 D_80803D18_chklungo[4] = { 0x001305FF, 0x000D00D9, 0x00F30018, 0x00020000 };
s32 D_80803D28_chklungo[4] = { 0x001304B0, 0x000D00F3, 0x010C0002, 0x00000000 };
f32 D_80803D38_chklungo[3] = { 0.0f, 0.5f, -1.0f };

ActorData* chklungo_getActorData()
{
    return &D_80803B6C_chklungo;
}

void chklungo_init(Actor *actor) {
    KlungoMem *mem;
    s32 character;

    mem = actor_getAdditionalMem(actor, 0);
    mem->unk8 = chklungo_findCurrentArena();
    if (flag_getValue(mem->unk8 + FLAG_318_PROGRESS_DEFEATED_KLUNGO_1)) {
        actor_mark_delete(actor);
        return;
    }
    if (_glcutDll_isSpecialCutsceneActive()) {
        actor_setModelKeepAnimCtrl(actor, 0x90C, 0);
        chklungo_setState(actor, 0xA);
        return;
    }
    actor_setMarkerCollisionFlag(actor, 0);
    _subaddierouteDll_initSearchResult(actor, &mem->unk7C, actor->position);
    _susubgame_init(actor, &mem->unk88, 0);
    _susubgame_setViewBounds(&mem->unk88, (s32 *)D_80803A3C_chklungo);
    _susubgame_setDuration(actor, &mem->unk88, 0xC);
    chklungo_setPotionEffectState(actor, 0);
    actor->actorDataf[3] = D_808038A0_chklungo[mem->unk8].unk70;
    mem->unk2 = 1;
    mem->unk0 = mem->unk2;
    mem->unk4 = 0;
    mem->unk10 = chklungo_getPotionColor(actor);
    if (mem->unk8 == 0) {
        mem->unk22 = 0;
    } else {
        mem->unk22 = 1;
    }
    if (actor->unk7A_5) {
        actor->unk70_24 = TRUE;
        mem->unk2C = _glsplinefind_getIndexFromActorId(0x3A1, mem->unk30);
        _subaddiemarker_getPoints(actor, 0x3A1, mem->unk4C, 1);
        _subaddiemarker_getPoints(actor, 0x154, mem->unk64, 1);
        if (flag_getValue(D_808038A0_chklungo[mem->unk8].unk2)) {
            character = character_getActiveIndex();
            mem->unk2A = 1;
            character_applySwapControlState(character, 1);
            character_warpToPosition(character, mem->unk64);
            character_resetDrone(character);
            _plcamera_resetBehindCharacter(character);
            chklungo_setPlayerViews(actor, 2, 1);
            chklungo_startDialogue(actor, D_808038A0_chklungo[mem->unk8].unk76, 0xE);
            chklungo_setState(actor, 8);
            mem->unk42 = 1;
        } else if (game_isReplayMinigame()) {
            if (mem->unk8 == 2) {
                chklungo_startDialogue(actor, 0x1633, 0x44);
                chklungo_setState(actor, 2);
            }
            chklungo_setState(actor, 5);
        } else {
            _chintrotext_showPending(1);
            if (mem->unk8 == 2) {
                chklungo_setState(actor, 2);
            }
        }
    }
}

void chklungo_update(Actor *actor) {
    KlungoMem *mem;
    void *expression;
    KlungoFight *fight;
    s32 pad;

    mem = actor_getAdditionalMem(actor, 0);
    expression = actor_getAdditionalMem(actor, 1);
    timer_reachedZero(&mem->unkC);
    chklungo_updatePotionEffect(actor);
    switch (actor->unk70_10) {
        case 1:
            chklungo_facePlayer(actor);
            chklungo_updateDeflection(actor);
            chklungo_playImpactEffects(actor);
            if (actor_isWithinHorizontalRangeOfPlayer(actor->position, D_808038A0_chklungo[mem->unk8].unk7C) && character_includedInTransformMask(character_getActiveIndex(), 1)) {
                chklungo_setState(actor, 5);
            }
            break;
        case 2:
            chklungo_facePlayer(actor);
            if (actor_isWithinHorizontalRangeOfPlayer(actor->position, D_808038A0_chklungo[mem->unk8].unk7C) && character_includedInTransformMask(character_getActiveIndex(), 1)) {
                chklungo_startDialogue(actor, 0x1633, 0x44);
                chklungo_setState(actor, 5);
            }
            break;
        case 3: {
            f32 delta;

            delta = time_getDelta();
            actor->actorDataf[7] -= delta * 1000.0f;
            actor->position[1] += delta * actor->actorDataf[7];
            if (actor->position[1] < mem->unk3C) {
                actor->position[1] = mem->unk3C;
                chklungo_setState(actor, 4);
                chklungo_playSmashEffects(actor);
            }
            break;
        }
        case 4:
            if (actor_isAnimStopped(actor)) {
                chklungo_setState(actor, 8);
            }
            break;
        case 5:
            if (mem->unk40 != 0) {
                break;
            }
            /* fallthrough */
        case 6:
        case 8:
            chklungo_facePlayer(actor);
            chklungo_playImpactEffects(actor);
            break;
        case 0x1B:
            chklungo_playImpactEffects(actor);
            break;
        case 7:
            chklungo_facePlayer(actor);
            chklungo_playImpactEffects(actor);
            if (!flag_getValue(FLAG2_6AD_CURRENTLY_SHOWING_INTROTEXT)) {
                chklungo_setPlayerViews(actor, 3, 1);
                chklungo_startDialogue(actor, D_808038A0_chklungo[mem->unk8].unk74, 0xE);
                chklungo_setState(actor, 8);
            }
            break;
        case 9:
            chklungo_playPotionSounds(actor);
            if (actor_isAnimStopped(actor)) {
                func_800FDC28(0xB);
                flag_setValueTrue(D_808038A0_chklungo[mem->unk8].unk2);
                _gcfrontend_markEntryComplete(D_808038A0_chklungo[mem->unk8].unk4);
                flag_setValueTrue(mem->unk10 + 0xC07);
                switch (mem->unk10) {
                    case 1:
                    chklungo_setState(actor, 0xB);
                    chklungo_startDialogue(actor, 0x1624, 4);
                    break;
                    case 2:
                    chklungo_setState(actor, 0x10);
                    chklungo_startDialogue(actor, 0x1625, 4);
                    break;
                    case 3:
                    chklungo_setState(actor, 0x14);
                    chklungo_startDialogue(actor, 0x1626, 4);
                    break;
                }
            }
            break;
        case 0xA:
            chklungo_playImpactEffects(actor);
            break;
        case 0xB: {
            f32 scale;

            scale = ml_mapEaseInOut_f(actor_getAnimTimer(actor), 0.0f, 1.0f, 1.0f, 2.5f) * actor->scale;
            activePlayer_pushOutOfSphere(actor->position, scale * 80.0f, scale * 100.0f);
            chklungo_playLoopingSound(actor);
            if (actor_isAnimStopped(actor)) {
                fight = &D_808038A0_chklungo[mem->unk8];
                mem->unkC = rand_fBounded(fight->unk60, fight->unk64);
                chklungo_stopCameras(actor);
                chklungo_setState(actor, 0xC);
            }
            break;
        }
        case 0xC:
            chklungo_facePlayer(actor);
            chklungo_playImpactEffects(actor);
            if (mem->unkC == 0.0f) {
                chklungo_faceOrigin(actor);
                chklungo_setState(actor, 0xF);
                if (!mem->unk49) {
                    mem->unk49 = TRUE;
                    chklungo_switchPlayerToCamera(actor, 4);
                }
            } else if (timer_reachedZero(&actor->unk58)) {
                chklungo_setState(actor, 0xD);
            }
            break;
        case 0xD: {
            f32 time;

time = ml_mapEaseInOut_f(actor_getAnimTimer(actor), 0.0f, 0.5f, 0.0f, 1.0f);
ml_vec3f_interpolate(actor->position, &actor->actorDataf[4], actor->actorDataf, time);
chklungo_spawnSmashParticles(actor);
if (actor_isAnimStopped(actor)) {
    if (mem->unkC == 0.0f) {
        chklungo_faceOrigin(actor);
        chklungo_setState(actor, 0xF);
        if (!mem->unk49) {
            mem->unk49 = TRUE;
            chklungo_switchPlayerToCamera(actor, 4);
        }
    } else {
        chklungo_setState(actor, 0xC);
    }
}
            break;
        }
        case 0xE:
            if (actor_isAnimStopped(actor)) {
                chklungo_setState(actor, 0xF);
            }
            break;
        case 0xF:
            func_808028E8_chklungo(actor);
if (mem->unk12) {
    chklungo_updateDeflection(actor);
}
if (actor_isAnimStopped(actor)) {
    if (mem->unk12) {
        chklungo_setState(actor, 0x1D);
    } else {
        if (mem->unk22 != 0) {
            chklungo_stopCameras(actor);
        }
        chklungo_setState(actor, 0x1C);
    }
}
            break;
        case 0x10: {

            chklungo_playImpactEffects(actor);
            if (!_subaddiefade_getAlpha(actor)) {
                chklungo_stopCameras(actor);
                fight = &D_808038A0_chklungo[mem->unk8];
                mem->unkC = rand_fBounded(fight->unk60, fight->unk64);
                chklungo_setState(actor, 0x11);
            }
            break;
        }
        case 0x11:
            chklungo_scaleAnimationDuration(actor);
            chklungo_playFootstep(actor);
            if (mem->unkC == 0.0f) {
                chklungo_setPotionEffectState(actor, 5);
                chklungo_setState(actor, 0x1C);
            }
            _subaddierouteDll_findOpenRouteDirection(actor, &mem->unk7C, actor->rotation[1], actor->unk54, func_808031E4_chklungo(actor), 0x4802);
            _subaddierouteDll_updateRandomYaw(actor, &mem->unk7C, mem->unk7C.unk6, 0x3F, 0.7f, 0x28, 0x64);
            _subaddierouteDll_updateIdealYaw(actor, &mem->unk7C, mem->unk7C.unk6, 0.15f, 4.0f, 120.0f);
            actor_updateMovement(actor, 0x1305);
            break;
        case 0x12:
            if (actor_isAnimStopped(actor)) {
                if (mem->unk12) {
                    chklungo_setState(actor, 0x1D);
                } else {
                    chklungo_stopCameras(actor);
                    chklungo_setState(actor, 0x1C);
                }
            }
            break;
        case 0x13: {
            f32 position[3];

            ml_vec3f_clear(position);
            actor->unk54 = func_80102D78(actor, position);
            _subaddierouteDll_updateIdealYaw(actor, &mem->unk7C, 0, 0.15f, 4.0f, 120.0f);
            actor_updateMovement(actor, 0x1305);
            chklungo_playFootstep(actor);
            if (chklungo_hasSideClearance(actor)) {
                actor_setMarkerCollisionFlag(actor, 1);
                chklungo_setState(actor, 0x14);
            }
            break;
        }
        case 0x14:
            chklungo_playImpactEffects(actor);
            break;
        case 0x15:
        case 0x16: {
            f32 angle;
            func_80802914_chklungo(actor);
            if (actor_isAnimStopped(actor)) {
                if (!_subaddieskeleton_getBonePosition(actor, 3, actor->position) || gcbound_findAvailable((s32)actor->position) == -1) {
                    angle = (actor->unk70_10 == 0x15) ? 90.0f : -90.0f;
                    ml_translateAngleDist(actor->position, actor->rotation[1] + angle, 150.0f);
                }
                event_sendToActorsOfType(0x41E, 0xA, 0);
                chklungo_setState(actor, 0x17);
            }
            break;
        }
        case 0x17:
            chklungo_scaleAnimationDuration(actor);
            chklungo_playFootstep(actor);
            if (mem->unkC == 0.0f && mem->unk1A == 0) {
                event_sendToActorsOfType(0x41E, 0x2C, 0);
            }
            _subaddierouteDll_findOpenRouteDirection(actor, &mem->unk7C, actor->rotation[1], actor->unk54, func_808031E4_chklungo(actor), 0x4802);
            _subaddierouteDll_updateRandomYaw(actor, &mem->unk7C, mem->unk7C.unk6, 0x3F, 0.6f, 0x28, 0x3C);
            _subaddierouteDll_updateIdealYaw(actor, &mem->unk7C, mem->unk7C.unk6, 0.15f, 4.0f, 120.0f);
            actor_updateMovement(actor, 0x1325);
            break;
        case 0x18:
            if (actor_isAnimStopped(actor)) {
                chklungo_setState(actor, mem->unk12 ? 0x1D : 0x1A);
            }
            break;
        case 0x1A:
            chklungo_facePlayer(actor);
            chklungo_playImpactEffects(actor);
            if (_subaddiefind_countActorsByPropId(0x41E) == 1) {
                actor_setMarkerCollisionFlag(actor, 1);
                chklungo_setState(actor, 0x1C);
            }
            break;
        case 0x1C:
            chklungo_facePlayer(actor);
if (actor_isAnimAt(actor, 0.75f)) {
    func_80108B04(actor, 0);
}
if (mem->unk6 == 1) {
    mem->unk6++;
}
if (actor_isAnimAt(actor, 0.999f)) {
    mem->unk2--;
    if (mem->unk2 == 0) {
        switch (mem->unk10) {
            case 1:
                chklungo_setState(actor, 0xB);
                break;
            case 2:
                chklungo_setState(actor, 0x10);
                break;
            case 3:
                chklungo_setState(actor, chklungo_hasSideClearance(actor) ? 0x14 : 0x13);
                break;
        }
        event_sendToActorsOfType(0x421, 0x2C, 0);
        mem->unk44 = 0;
    }
    mem->unk6 = 0;
}
            break;
        case 0x1D:
            chklungo_updateDeflection(actor);
            chklungo_spawnImpactDebris(actor);
            if (actor_isAnimStopped(actor)) {
                chklungo_setState(actor, 0x1E);
            }
            break;
        case 0x1F:
            chklungo_updateDeflection(actor);
            if (timer_reachedZero(&actor->unk58)) {
                chklungo_setState(actor, 0x20);
            }
            break;
        case 0x20:
            chklungo_updateDeflection(actor);
            _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80803BB4_chklungo, 0.2f);
            if (actor_isAnimStopped(actor)) {
                chklungo_setState(actor, 0x21);
            }
            break;
        case 0x21:
            chklungo_updateDeflection(actor);
            chklungo_playImpactEffects(actor);
            if (timer_reachedZero(&actor->unk58)) {
                chklungo_setState(actor, 0x22);
            }
            break;
        case 0x22:
            chklungo_playImpactEffects(actor);
            chklungo_updateDeflection(actor);
            break;
        case 0x23:
            chklungo_updateDeflection(actor);
            mem->unk20++;
            if (mem->unk20 == 1) {
                actor->rotation[1] = actor->unk54 = mem->unk4C[4];
                ml_vec3f_copy(actor->position, mem->unk30);
                actor_startPath(actor, mem->unk2C, 300.0f, 1);
                func_80105BAC(actor);
            }
            break;
    }
    chklungo_updateCameraTrack(actor);
    if (expression != NULL) {
        if (actor_getAnimIndex(actor) != 0x264) {
            _suexpression_setPlayerGazeSuppression(expression, 1);
        }
        _suexpression_update(expression, actor->marker, 0);
    }
}

void chklungo_updatePathAndFinish(Actor *actor) {
    void *expression = actor_getAdditionalMem(actor, 1);

    func_80105834(actor);
    chklungo_playFootstep(actor);
    chklungo_updateDeflection(actor);
    if (actor_isAtPathEnd(actor)) {
        chklungo_stopCameras(actor);
        if (game_isReplayMinigame()) {
            _gcfrontend_resetCurrentAction();
        } else if (((KlungoMem *)actor_getAdditionalMem(actor, 0))->unk8 == 2) {
            _glcutDll_startCutscene(MAP_15D_CK_CAULDRON_KEEP, 0x5B);
        }
        actor_mark_delete(actor);
    }
    if (expression != NULL) {
        _suexpression_update(expression, actor->marker, 0);
    }
}

void chklungo_setAppendageVisibility(Actor *actor, s32 arg1) {
    KlungoMem *mem;

    mem = actor_getAdditionalMem(actor, 0);
    actor_preDraw(actor);
    switch (actor->unk70_10) {
        case 9:
            modelRender_setAppendageVisibility(3, mem->unk10);
            break;
        case 0x1C:
            modelRender_setAppendageVisibility(3, (mem->unk6 == 2) ? 0 : 4);
            break;
        default:
            modelRender_setAppendageVisibility(3, 0);
            break;
    }
    if (mem->unk1A != 0) {
        modelRender_setEnvColorAndAlpha(0xE0, 0xE0, 0xFF, _subaddiefade_getAlpha(actor));
    }
}

void chklungo_draw(Actor *actor, s32 arg1) {
    u32 state;

    state = actor->unk70_10;
    if ((state == 0xD) || (state == 0x15) || (state == 0x16)) {
        modelRender_setVisibilityCheck(0);
    } else {
        modelRender_setVisibilityCheck(1);
    }
    actor_drawModelWithCallback(actor, actor_sendOnscreenEvent);
}

void *_suexpression_initActorData(Actor *, u32, s16);
void _suexpression_setGazeAngleLimits(void *, f32, f32);
void _suexpression_setGazeRange(void *, s32);
void _gcdialogcamera_setScaledView(f32 *, f32);
void _subaddierouteDll_cacheRouteNodes(Actor *);

s32 chklungo_eventHandler(Actor *actor, ActorEventId arg1, s32 arg2) {
    KlungoMem *mem;
    void *expression;

    mem = actor_getAdditionalMem(actor, 0);
    switch (arg1) {
        case 0x2E:
            chklungo_handleEncounterEvent(actor, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
            break;
        case 0xB:
            switch (chklungo_findArenaEvent(actor, arg2)) {
                case 2:
                    chklungo_setState(actor, 9);
                    return 4;
                case 6:
                    chklungo_setState(actor, 0x1F);
                    return 4;
                default:
                    return 3;
            }
        case 0x40:
            chklungo_updateState(actor, ((s32 *)&arg2)[0]);
            break;
        case 0x3D:
            chklungo_spawnEncounterActor(actor, arg2);
            break;
        case 0x2C:
            if (mem->unk1A) {
                chklungo_setState(actor, 0x19);
            } else {
                actor_setDrawListBit(actor, 0);
                if (arg2 == 0) {
                    if (mem->unk28 == 0) {
                        mem->unk28 = 1;
                        chklungo_startDialogue(actor, 0x1631, 0x44);
                    }
                    chklungo_setState(actor, 0x1A);
                }
            }
            break;
        case 0xA:
            if (mem->unk1A) {
                return 0;
            }
            if (mem->unk1C == 0) {
                chklungo_stopCameras(actor);
                chklungo_setState(actor, 0x17);
                actor_setDrawListBit(actor, 0);
                return 0;
            }
            mem->unk1C--;
            func_80108B04(actor, 2);
            break;
        case 0x52:
            _gcdialogcamera_setScaledView(D_80803A3C_chklungo, actor->scale);
            break;
        case 0x32:
            if (mem->unk40 == 0) {
                chklungo_setState(actor, 7);
            }
            break;
        case 0x57:
            return chklungo_handleDialogCamera(actor, arg2 & 0xFFFF, (arg2 & 0xFFFF0000) >> 0x10);
        case 0x95:
            actor_setModelKeepAnimCtrl(actor, D_808038A0_chklungo[mem->unk8].unk6, 0);
            if (mem->unk2A) {
                func_800FDC28(1);
                mem->unk2A = 0;
            }
            _subaddierouteDll_cacheRouteNodes(actor);
            break;
        case 0x29:
            if (!mem->unk1A) {
                expression = _suexpression_initActorData(actor, 1, 0xAB);
                _suexpression_setGazeAngleLimits(expression, 70.0f, 30.0f);
                _suexpression_setGazeRange(expression, 1000);
            }
            break;
        case 0x2A:
            if (!mem->unk1A) {
                _suexpression_free(actor, 1);
            }
            break;
        case 0x1F:
            chklungo_setAppendageVisibility(actor, ((s32 *)&arg2)[0]);
            break;
        case 0x96:
            if (mem->unk1A || !game_isReplayMinigame()) {
                return 0;
            }
            chklungo_startDialogue(actor, 0xCEB, 0x4E);
            break;
        case 0x9F:
            if (mem->unk1A) {
                chklungo_setState(actor, 0x19);
                return 0;
            }
            func_800FDC28(0);
            chklungo_setState(actor, 8);
            break;
        default:
            return 0;
    }
    return 1;
}

void chklungo_free(Actor *actor) {
    KlungoMem *mem = actor_getAdditionalMem(actor, 0);

    chklungo_freeLoopSound(actor);
    chklungo_stopCameras(actor);
    if (mem->unk1A == 0) {
        _suexpression_free(actor, 1);
    }
}

void chklungo_updateState(Actor *actor, s32 arg1) {
    KlungoMem *mem;

    mem = actor_getAdditionalMem(actor, 0);
    switch (actor->unk70_10) {
        case 0xC:
        case 0xD:
            chklungo_setState(actor, 0xE);
            break;
        case 0x10:
        case 0x11:
            chklungo_setState(actor, 0x12);
            break;
        case 0x17:
            if (mem->unk1A == 0) {
                chklungo_setState(actor, 0x18);
                func_800FC6B0(0xE);
                event_sendToActorsOfType(0x41E, 0x2C, 1);
            } else {
                func_800FC6B0(0xF);
                event_sendToActorsOfType(0x41E, 0x2C, 0);
            }
            break;
    }
}

void chklungo_handleEncounterEvent(Actor *actor, s32 arg1, s32 arg2) {
    switch (arg1) {
    case 0x1622:
    case 0x1623:
    case 0x1628:
    case 0x1629:
    case 0x162B:
    case 0x162C:
        chklungo_setState(actor, 6);
        break;
    case 0x1627:
    case 0x162A:
    case 0x162D:
        chklungo_setState(actor, 0x23);
        break;
    case 0x162F:
        chklungo_stopCameras(actor);
        chklungo_setState(actor, 0x1C);
        break;
    case 0x1633:
        chklungo_startDialogue(actor, 0x1634, 0x4E);
        chklungo_switchPlayerToCamera(actor, 1);
        chklungo_setState(actor, 3);
        break;
    case 0x1634:
        chklungo_setState(actor, 7);
        break;
    case 0xCEB:
        if (arg2 > 0) {
            _gcfrontend_resetAction();
        } else {
            _gcfrontend_resetCurrentAction();
        }
        break;
    case 0x1624:
    case 0x1625:
    case 0x1626:
    case 0x1630:
    case 0x1631:
    case 0x1632:
    case 0x1635:
    case 0x1636:
    case 0x1637:
        break;
    default:
        chklungo_setState(actor, 1);
        break;
    }
}

s32 chklungo_handleDialogCamera(Actor *actor, s32 arg1, s32 arg2) {
    KlungoMem *mem = actor_getAdditionalMem(actor, 0);

    return _susubgame_handleDialogCamera(actor, &mem->unk88, arg1, arg2);
}

void chklungo_facePlayer(Actor *actor) {
    f32 sp1C[3];

    func_8010D600(sp1C);
    actor->unk54 = func_80102D78(actor, sp1C);
    func_80102BF8(actor, 0.15f, 4.0f, 200.0f);
}

void chklungo_faceOrigin(Actor *actor) {
    f32 sp1C[3];

    ml_vec3f_clear(sp1C);
    actor->rotation[1] = actor->unk54 = func_80102D78(actor, sp1C);
}

void chklungo_updateDeflection(Actor *actor) {
    _sudeflect_updateSphereCollisions(actor->position, actor->scale * 100.0f, actor->scale * 130.0f, 2);
}

void chklungo_setState(Actor *actor, s32 state) {
    s32 prev_state = actor->unk70_10;
    s32 sp38 = FALSE;
    s32 sp34 = FALSE;
    KlungoMem *mem = actor_getAdditionalMem(actor, 0);
    s32 character;
    f32 distance;

    func_80102424(actor, state);
    chklungo_stopCameraTrack(actor);
    switch (state) {
        case 2:
            mem->unk3C = actor->position[1];
            mem->unk40 = 1;
            actor->position[1] += 2500.0f;
            break;
        case 5:
            character = character_getActiveIndex();
            chklungo_switchPlayerToCamera(actor, 0);
            character_resetDrone(character);
            func_800F49A8(character, 1);
            character_setDroneCallback(character, func_8010D5DC, actor->marker);
            character_droneToPositionAtSpeed(character, mem->unk64, mem->unk40 ? 220 : 300);
            func_800FDC28(1);
            break;
        case 6:
            if (mem->unk42) {
                chklungo_setState(actor, 9);
            } else {
                chklungo_switchPlayerToCamera(actor, 2);
            }
            event_sendToActorsOfType(0x41F, 8, 0);
            break;
        case 7:
            _chintrotext_queueText(0x18B9, mem->unk8 + 0xB, 1, 0);
            break;
        case 9:
            chklungo_switchPlayerToCamera(actor, 3);
            break;
        case 0xC:
            actor->unk58 = rand_fBounded(D_808038A0_chklungo[mem->unk8].unk68, D_808038A0_chklungo[mem->unk8].unk6C);
            if (prev_state == 0xB) {
                actor->unk58 = 1.0f;
            }
            sp38 = TRUE;
            break;
        case 0xD:
            distance = 0.0f;
            switch (mem->unk8) {
                case 0:
                    distance = -1.0f;
                    break;
                case 1:
                    break;
                case 2:
                    distance = 1.0f;
                    break;
            }
            _subaddieaudioquick_playSound(actor, actor->position, D_80803BC0_chklungo);
            chklungo_choosePotionPosition(actor, distance);
            ml_vec3f_copy(&actor->actorDataf[4], actor->position);
            sp38 = TRUE;
            break;
        case 0xE:
            mem->unk4++;
            if (mem->unk4 == 3) {
                mem->unk12 = TRUE;
            }
            if (!mem->unk49 || mem->unk12) {
                mem->unk49 = TRUE;
                chklungo_faceOrigin(actor);
                chklungo_switchPlayerToCamera(actor, 4);
            }
            chklungo_freeLoopSound(actor);
            _subaddieaudioquick_playSound(actor, actor->position, D_80803A2C_chklungo);
            break;
        case 0xF:
            if (prev_state != 0xE && mem->unk26 == 0) {
                chklungo_startDialogue(actor, 0x1632, 0x44);
                mem->unk26 = 1;
            }
            break;
        case 0x10:
            chklungo_playPotionSound(actor);
            chklungo_setPotionEffectState(actor, 1);
            break;
        case 0x11:
            actor->actorDataf[3] = D_808038A0_chklungo[mem->unk8].unk70;
            actor->unk54 = actor->rotation[1];
            sp38 = TRUE;
            break;
        case 0x12:
            mem->unk4++;
            if (mem->unk4 == 3) {
                mem->unk12 = TRUE;
            }
            chklungo_freeLoopSound(actor);
            _subaddieaudioquick_playSound(actor, actor->position, D_80803A2C_chklungo);
            chklungo_setPotionEffectState(actor, 5);
            break;
        case 0x13:
        case 0x1A:
            actor_setMarkerCollisionFlag(actor, 0);
            break;
        case 0x14:
            switch (mem->unk4) {
                case 0:
                    mem->unk1C = 1;
                    break;
                case 1:
                    mem->unk1C = 2;
                    break;
                case 2:
                    mem->unk1C = 3;
                    break;
            }
            mem->unk1C--;
            func_80108B04(actor, 2);
            actor_setDrawListBit(actor, 2);
            break;
        case 0x17:
            mem->unkC = rand_fBounded(D_808038A0_chklungo[mem->unk8].unk60, D_808038A0_chklungo[mem->unk8].unk64);
            sp38 = TRUE;
            break;
        case 0x18:
            mem->unk4++;
            if (mem->unk4 == 3) {
                mem->unk12 = TRUE;
            }
            chklungo_freeLoopSound(actor);
            _subaddieaudioquick_playSound(actor, actor->position, D_80803A2C_chklungo);
            break;
        case 0x19:
            actor_disableCollision(actor);
            _subaddiefade_startFadeOut(actor);
            actor_setDrawListBit(actor, 2);
            break;
        case 0x1C:
            if (mem->unk22 == 0) {
    chklungo_setState(actor, 0x1B);
    chklungo_switchPlayerToCamera(actor, 9);
    chklungo_startDialogue(actor, 0x162F, 0xE);
    func_80108B04(actor, 1);
    mem->unk22 = 1;
} else {
    sp34 = TRUE;
    if (!flag_getValue(FLAG2_685_UNK)) {
        switch (mem->unk4) {
            case 0:
                mem->unk2 = 3;
                mem->unk0 = mem->unk2;
                break;
            case 1:
                mem->unk2 = 5;
                mem->unk0 = mem->unk2;
                break;
            case 2:
                mem->unk2 = 7;
                mem->unk0 = mem->unk2;
                break;
        }
    } else {
        mem->unk2 = 10000;
        mem->unk0 = mem->unk2;
    }
    mem->unk6 = 0;
    if (mem->unk44 == 0) {
        func_80108B04(actor, 1);
    }
}
            break;
        case 0x1D:
            func_800FDC28(0);
            chklungo_freeLoopSound(actor);
            _subaddieaudioquick_playSound(actor, actor->position, D_80803BD0_chklungo);
            chklungo_faceOrigin(actor);
            chklungo_switchPlayerToCamera(actor, 5);
            actor_disableCollision(actor);
            event_sendToActorsOfType(0x423, 0x4F, 0);
            flag_setValueTrue(mem->unk8 + FLAG_318_PROGRESS_DEFEATED_KLUNGO_1);
            break;
        case 0x1E:
            chklungo_switchPlayerToCamera(actor, 6);
            event_sendToActorsOfType(0x41F, 7, 0);
            event_sendToActorsOfType(0x420, 7, 0);
            break;
        case 0x1F:
            chklungo_switchPlayerToCamera(actor, 7);
            actor->unk58 = 1.4f;
            break;
        case 0x21:
            actor->unk58 = 3.0f;
            break;
        case 0x22:
            chklungo_setPlayerViews(actor, 3, 1);
            chklungo_startDialogue(actor, D_808038A0_chklungo[mem->unk8].unk78, 0xE);
            break;
        case 0x23:
            chklungo_switchPlayerToCamera(actor, 8);
            chklungo_startDialogue(actor, D_808038A0_chklungo[mem->unk8].unk7A, 0x44);
            break;
    }
    actor_setMarkerCollisionFlag(actor, sp38);
    if (sp34) {
        chklungo_startCameraTrack(actor);
    }
}

void chklungo_setPotionEffectState(Actor *actor, s32 state) {
    KlungoMem *mem = actor_getAdditionalMem(actor, 0);

    mem->unk18 = state;
    switch (state) {
        case 0:
            _subaddiefade_setAlpha(actor, 0xFF);
            break;
        case 2:
            switch (mem->unk8) {
                case 0:
                    mem->unk14 = rand_fBounded(1.0f, 2.0f);
                    break;
                case 1:
                    mem->unk14 = rand_fBounded(2.0f, 3.0f);
                    break;
                case 2:
                    mem->unk14 = rand_fBounded(3.0f, 4.0f);
                    break;
            }
            break;
        case 4:
            mem->unk14 = rand_fBounded(1.5f, 2.0f);
            break;
    }
}

void chklungo_updatePotionEffect(Actor *actor) {
    KlungoMem *mem = actor_getAdditionalMem(actor, 0);

    switch (mem->unk18) {
        case 1:
            if (chklungo_fadeOut(actor, 0.0f, 150.0f)) {
                chklungo_setPotionEffectState(actor, 2);
            }
            break;
        case 2:
            if (timer_reachedZero(&mem->unk14)) {
                chklungo_playPotionVoice(actor);
                chklungo_setPotionEffectState(actor, 3);
            }
            break;
        case 3:
            if (chklungo_fadeIn(actor, 48.0f, 150.0f)) {
                chklungo_setPotionEffectState(actor, 4);
            }
            break;
        case 4:
            if (timer_reachedZero(&mem->unk14)) {
                chklungo_setPotionEffectState(actor, 1);
            }
            break;
        case 5:
            if (chklungo_fadeIn(actor, 255.0f, 150.0f)) {
                chklungo_setPotionEffectState(actor, 0);
            }
            break;
        case 0:
            break;
    }
}

s32 chklungo_fadeOut(Actor *actor, f32 target, f32 speed) {
    s32 done = FALSE;
    f32 alpha = _subaddiefade_getAlpha(actor);

    alpha -= time_getDelta() * speed;
    if (alpha < target) {
        alpha = target;
        done = TRUE;
    }
    _subaddiefade_setAlpha(actor, alpha);
    return done;
}

s32 chklungo_fadeIn(Actor *actor, f32 target, f32 speed) {
    s32 done = FALSE;
    f32 alpha = _subaddiefade_getAlpha(actor);

    alpha += time_getDelta() * speed;
    if (alpha > target) {
        alpha = target;
        done = TRUE;
    }
    _subaddiefade_setAlpha(actor, alpha);
    return done;
}

s32 chklungo_findCurrentArena(void) {
    s32 map = map_getCurrent();
    s32 i;

    for (i = 0; i < 3; i++) {
        if (map == D_808038A0_chklungo[i].unk0) {
            return i;
        }
    }
    return -1;
}

s32 chklungo_findArenaEvent(Actor *actor, s32 arg1) {
    KlungoMem *mem = actor_getAdditionalMem(actor, 0);
    s32 i;

    for (i = 0; i < 10; i++) {
        if (arg1 == D_808038A0_chklungo[mem->unk8].unk8[i].unk0) {
            return i;
        }
    }
    return -1;
}

s32 chklungo_stopCameras(Actor *actor) {
    KlungoMem *mem = actor_getAdditionalMem(actor, 0);

    return _susubgame_stopCameras(actor, &mem->unk88);
}

void chklungo_setPlayerViews(Actor *actor, s32 arg1, s32 arg2) {
    KlungoMem *mem = actor_getAdditionalMem(actor, 0);

    _susubgame_setPlayerViews(actor, &mem->unk88, arg1, arg2, 0);
}

void chklungo_switchPlayerToCamera(Actor *actor, s32 arg1) {
    KlungoMem *mem = actor_getAdditionalMem(actor, 0);
    s32 unk4 = D_808038A0_chklungo[mem->unk8].unk8[arg1].unk4;

    _susubgame_switchPlayerToUcam(actor, &mem->unk88, D_808038A0_chklungo[mem->unk8].unk8[arg1].unk0, unk4, 0);
}

void chklungo_playPotionSounds(Actor *actor) {
    _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80803BE0_chklungo, 0.2f);
    _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80803BEC_chklungo, 0.78f);
    _subaddieaudioquick_playAtAnimTimes(actor, actor->position, D_80803C0C_chklungo, D_80803C2C_chklungo);
    _subaddieaudioquick_playAtAnimTimes(actor, actor->position, D_80803BFC_chklungo, D_80803C1C_chklungo);
}

void chklungo_playImpactEffects(Actor *actor) {
    if (actor_findReachedAnimTime(actor, D_80803C54_chklungo)) {
        rumble_playEven(0, 0.8f, 0.3f);
        camShake_play(0, 5.0f, 0.7f);
        _subaddieaudioquick_playSound(actor, actor->position, D_80803C3C_chklungo);
    } else if (actor_isAnimAt(actor, 0.7f)) {
        rumble_playEven(0, 1.0f, 0.4f);
        camShake_play(0, 10.0f, 0.8f);
        _subaddieaudioquick_playSound(actor, actor->position, D_80803C3C_chklungo);
    }
}

void chklungo_spawnImpactDebris(Actor *actor) {
    f32 v[3];

    _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80803C74_chklungo, 0.7f);
    if (_subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80803C6C_chklungo, 0.8f)) {
        ml_vec3f_copy(v, actor->position);
        v[1] += 80.0f;
        _chbaddiesetup_addCallbackWithFiveArgs((s32)_spawnQueue_bundleWithYaw_f32, 5, *(s32 *)&v[0], *(s32 *)&v[1], *(s32 *)&v[2], *(s32 *)&actor->rotation[1]);
        rumble_playEven(0, 1.0f, 0.4f);
        camShake_play(0, 10.0f, 0.8f);
    }
}

void chklungo_playLoopingSound(Actor *actor) {
    KlungoMem *mem;

    if (actor_isAnimAt(actor, 0.0f)) {
        mem = actor_getAdditionalMem(actor, 0);
        if (mem->unk48 == 0) {
            mem->unk48 = _subaddieaudioquick_newSoundSource(actor, actor->position);
        }
        sfxsource_playSoundList(mem->unk48, actor->position, D_80803C84_chklungo);
        sfxsource_play(mem->unk48);
    }
}

void func_808028E8_chklungo(Actor *actor) {
    _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80803C98_chklungo, 0.0f);
}

void func_80802914_chklungo(Actor *actor) {
    _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80803CA8_chklungo, 0.0f);
}

void chklungo_playSmashEffects(Actor *actor) {
    chklungo_spawnBurstParticles(actor);
    rumble_playEven(0, 1.0f, 0.4f);
    camShake_play(0, 10.0f, 0.8f);
    _subaddieaudioquick_playSound(actor, actor->position, D_80803CB8_chklungo);
}

void chklungo_spawnBurstParticles(Actor *actor) {
    KlungoMem *mem;
    s32 emitter;
    f32 sp74[3];
    s32 i;

    mem = actor_getAdditionalMem(actor, 0);
    emitter = func_800B53A4(8);
    particleEmitter_setColorRgba(emitter, (s32 *) D_808038A0_chklungo[mem->unk8].unk7E);
    for (i = 0; i < 8; i++) {
        ml_vec3f_getVecFromYaw(sp74, i * 45.0f, rand_fBounded(120.0f, 160.0f));
        ml_vec3f_add(sp74, actor->position);
        sp74[1] += rand_fBounded(10.0f, 50.0f);
        func_800BABB8(emitter, sp74, actor->position, 1.0f, D_80803CC0_chklungo);
    }
}

void chklungo_spawnSmashParticles(Actor *actor) {
    if (actor_isAnimAt(actor, 0.8f)) {
        chklungo_spawnBurstParticles(actor);
        camShake_play(0, 30.0f, 0.9f);
        rumble_playEven(0, 1.5f, 0.6f);
        _subaddieaudioquick_playSound(actor, actor->position, D_80803CF4_chklungo);
    }
}

void chklungo_spawnEncounterActor(Actor *actor, s32 arg1) {
    KlungoMem *mem = actor_getAdditionalMem(actor, 0);

    switch (arg1) {
        case 0: {
            Actor *child;
            f32 position[3];

            if (!_subaddieskeleton_tryGetReferencePosition(actor->marker, 4, position)) {
                actor_getCenterPosition(actor, position);
            }
            child = func_80108528(0x422, position, actor->rotation[1], &actor);
            child->rotation[0] = 180.0f;
            if (flag_getValue(FLAG2_683_UNK)) {
                child->actorDataf[3] = D_808038A0_chklungo[mem->unk8].unk58;
            } else {
                child->actorDataf[3] = 0.3f;
            }
            if (!flag_getValue(FLAG2_684_UNK)) {
                child->unk58 = D_808038A0_chklungo[mem->unk8].unk5C;
            } else {
                child->unk58 = 0.2f;
            }
            actor_setScale(child, actor->scale);
            mem->unk6 = 1;
            break;
        }
        case 1: {
            Actor *child;
            f32 position[3];

            actor_getCenterPosition(actor, position);
            child = func_80108528(0x421, position, 0, &actor);
            actor_setScale(child, actor->scale * 1.4f);
            mem->unk44 = 1;
            break;
        }
        case 2: {
            Actor *child;
            KlungoMem *child_mem;

            if (actor->unk70_10 != 0x14) {
                actor_setDrawListBit(actor, 0);
            } else {
                child = actor_spawnChild(0x41E, &actor);
                if (child->unk70_25 == 0) {
                    actor_mark_delete(child);
                    event_sendToActorsOfType(0x41E, 0xA, 0);
                } else {
                    child_mem = actor_getAdditionalMem(child, 0);
                    mem->unk1E ^= 1;
                    child_mem->unk1A = 1;
                    actor_callInitOnce(child);
                    actor_setScale(child, actor->scale);
                    chklungo_setState(child, !mem->unk1E ? 0x16 : 0x15);
                }
            }
            break;
        }
    }
}

u8 chklungo_getPotionColor(Actor *actor) {
    s32 base;
    s32 value;
    s32 pick;
    s32 i;
    s32 n;
    s32 color;

    base = ((KlungoMem *)actor_getAdditionalMem(actor, 0))->unk8;
    value = flag_getMultipleValue(FLAG_315_RANDOMISER_KLUNGO_POTION_COLOUR_1, 3);
    if (value == 0) {
        if (game_isReplayMinigame()) {
            pick = rand_iBounded(0, flag_countSet(0xC08, 3));
            for (i = 0, n = 0; i < 3; i++) {
                if (flag_getValue(0xC08 + i)) {
                    if (n == pick) {
                        break;
                    }
                    n++;
                }
            }
            color = i + 1;
            for (i = 0; i < 6; i++) {
                if (D_80803D04_chklungo[base + i * 3] == color) {
                    value = i + 1;
                    break;
                }
            }
            flag_setMultipleValue(FLAG_315_RANDOMISER_KLUNGO_POTION_COLOUR_1, value, 3);
        } else {
            value = rand_iBounded(0, 6) + 1;
            flag_setMultipleValue(FLAG_315_RANDOMISER_KLUNGO_POTION_COLOUR_1, value, 3);
        }
    }
    color = D_80803D04_chklungo[(value - 1) * 3 + base];
    return color;
}

void chklungo_playPotionSound(Actor *actor) {
    _subaddieaudioquick_playSound(actor, actor->position, D_80803D18_chklungo);
}

void chklungo_playPotionVoice(Actor *actor) {
    KlungoMem *mem = actor_getAdditionalMem(actor, 0);

    _subaddieaudioquick_playSound(actor, actor->position, D_80803D28_chklungo);
    if (mem->unk24 == 0 && !func_800C0638()) {
        chklungo_startDialogue(actor, 0x1630, 0x44);
        mem->unk24 = 1;
    }
}

void chklungo_freeLoopSound(Actor *actor) {
    KlungoMem *mem = actor_getAdditionalMem(actor, 0);

    mem->unk48 = _subaddieaudioloop_freeSource(mem->unk48);
}

void chklungo_startCameraTrack(Actor *actor) {
    KlungoMem *mem = actor_getAdditionalMem(actor, 0);

    if (mem->unk46 == 0) {
        character_setCameraOverrideState(character_getActiveIndex(), 0x14);
        mem->unk46 = 1;
    }
    chklungo_updateCameraTrack(actor);
}

void chklungo_stopCameraTrack(Actor *actor) {
    KlungoMem *mem = actor_getAdditionalMem(actor, 0);

    if (mem->unk46 != 0) {
        character_clearCameraOverrideState(character_getActiveIndex());
        mem->unk46 = 0;
    }
}

void chklungo_updateCameraTrack(Actor *actor) {
    KlungoMem *mem;
    f32 position[3];

    mem = actor_getAdditionalMem(actor, 0);
    if (mem->unk46 != 0) {
        if (_plcamera_getCameraState(character_getActiveIndex()) != 0x14) {
            mem->unk46 = 0;
        } else {
            ml_vec3f_copy(position, actor->position);
            position[1] += 400.0f;
            _plcamera_setTargetParams(character_getActiveIndex(), position, 0.0f);
            camera_turnTowards(camera_getPlayerCamera(character_getCameraIndex(character_getActiveIndex())), position);
        }
    }
}

void chklungo_startDialogue(Actor *actor, s32 arg1, s32 arg2) {
    _subaddiedialog_show(actor->marker, arg1, arg2, actor->position, 0xAB);
}

void chklungo_scaleAnimationDuration(Actor *actor) {
    f32 temp = 300.0f / actor->actorDataf[3];

    actor_setAnimDuration(actor, actor_getStateDuration(actor, actor->unk70_10) * temp);
}

f32 func_808031E4_chklungo(Actor *actor) {
    f32 t = actor->actorDataf[3] / 300.0f;
    return 400.0f * t;
}

void chklungo_playFootstep(Actor *actor) {
    actor_playFootstep(actor, D_80803D38_chklungo);
}

void chklungo_choosePotionPosition(Actor *actor, f32 arg1) {
    f32 position[3];
    s32 pad;

    player_predictPosition(character_getActiveIndex(), position, arg1);
    if (chklungo_findGroundBelow(actor, position) && gcbound_findPointInRegion(position, actor->unk70_25 - 1, actor->unk70_4 - 1) != -1) {
        ml_vec3f_copy(actor->actorDataf, position);
    } else {
        chklungo_offsetFromNavigationPoint(actor, chklungo_findNearestNavigationPoint(actor, position), position, actor->actorDataf);
        if (!chklungo_findGroundBelow(actor, actor->actorDataf)) {
            ml_vec3f_copy(actor->actorDataf, actor->position);
        }
    }
}

s32 chklungo_findGroundBelow(Actor *actor, f32 *position) {
    f32 sp34[3];
    f32 sp28[3];
    f32 sp1C[3];

    ml_vec3f_copy(sp34, position);
    ml_vec3f_copy(sp28, position);
    sp34[1] = actor->position[1] + 500.0f;
    sp28[1] = actor->position[1] - 500.0f;
    if (!collision_findLineHit(sp34, sp28, sp1C, 0x20020)) {
        return FALSE;
    }
    position[1] = sp28[1];
    return TRUE;
}

UNKfunc_800CC63C *chklungo_findNearestNavigationPoint(Actor *actor, f32 *arg1) {
    s32 count;
    s32 i;
    UNKfunc_800CC63C *closest;
    UNKfunc_800CC63C *point;

    count = gcbound_getRoutePointCount(actor->unk70_25 - 1);
    closest = NULL;
    for (i = 0; i < count; i++) {
        point = func_800CC63C(actor->unk70_25 - 1, i);
        if (closest == NULL || ml_vec3f_distance_sq(point->unk0, arg1) < ml_vec3f_distance_sq(closest->unk0, arg1)) {
            closest = point;
        }
    }
    return closest;
}

void chklungo_offsetFromNavigationPoint(Actor *actor, UNKfunc_800CC63C *point, f32 *arg2, f32 *dst) {
    f32 sp1C;

    sp1C = ml_getYawBetween(point->unk0, arg2);
    ml_vec3f_copy(dst, point->unk0);
    ml_translateAngleDist(dst, sp1C, point->unkC);
}

s32 chklungo_hasSideClearance(Actor *actor) {
    f32 a[3];
    f32 b[3];
    s32 pad;

    ml_vec3f_copy(a, actor->position);
    ml_translateAngleDist(a, actor->rotation[1] + 90.0f, 150.0f);
    if (gcbound_findAvailable((s32)a) == -1) {
        return 0;
    }
    ml_vec3f_copy(b, actor->position);
    ml_translateAngleDist(b, actor->rotation[1] - 90.0f, 150.0f);
    if (gcbound_findAvailable((s32)b) == -1) {
        return 0;
    }
    return 1;
}
