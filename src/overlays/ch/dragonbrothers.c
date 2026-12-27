#include "common.h"
#include "gameflags.h"
#include "collectableTypes.h"
#include "maps.h"
#include "transformations.h"
#include "jiggies.h"

// Memory of the boss itself, Chilly Willy or Chilli Billi (unk7A_8 is set for Chilly Willy)
typedef struct {
    u8 unk0[4];
    u8 unk4[4];
    s8 unk8[4];
    s32 unkC;
    s32 unk10;
    s32 unk14;
    f32 unk18;
    f32 unk1C;
    s32 unk20; //character index of the player
    f32 unk24[3];
    f32 unk30[3];
    f32 unk3C;
    f32 unk40;
    f32 unk44;
    f32 unk48;
    u8 pad4C[8];
    u8 unk54;
    u8 unk55;
    u8 pad56[2];
    u8 unk58;
    u8 unk59;
    u8 unk5A;
    u8 unk5B;
    u8 unk5C;
    u8 unk5D;
    s8 unk5E;
    u8 unk5F;
    s8 unk60;
    u8 unk61;
    u8 unk62;
    u8 unk63;
    u8 unk64;
} DragonBrothers;

// Memory of one egg shot at the boss
typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    s32 unkC;
    f32 unk10;
} DragonBrothersEgg;

typedef struct {
    u8 pad0[0xA];
    u8 unkA_3 : 5;
    u8 unkA_0 : 3;
} DragonBrothersSprite;

s32 _character_findCharOfTransform(TransformationId);
void _chexploder_setImpactSoundPreset(s32, u32);
void _chexploder_setParticleEffect(s32, u32, f32);
void _chexploder_queueAtPosition(void*, void*, u32);
void _chexploder_setAppendageVisibility(Actor*, s32, s32);
void _chintrotext_queueText(s32, s32, s32, s32);
void _chintrotext_showPending(s32);
void _fxegg_spawnConfigured(s32, f32 *, f32);
s16 *_fxegg_spawnBlueSparkle(f32 *, f32);
s16 *_fxegg_spawnWeatherBlueSparkle(f32 *, f32);
void _fxegg_spawnFire(f32*, f32);
s16 *_fxegg_spawnSmoke(f32 *, f32 *, f32);
s16 *_fxegg_spawnGoldSparkle(f32 *, f32, f32 *);
void _gcdialogcamera_updateActorFocus(ActorMarker*);
void _gcdialogcamera_updatePlayerCamera(void);
void _gcfrontend_markEntryComplete(s32);
s32 _glcutDll_isSpecialCutsceneActive();
void _ncpod_entrypoint_12(void *, s32);
s32 _ncpod_entrypoint_16(s32, ActorMarker*, s32, s32);
s32 _ncpod_entrypoint_17(s32, s32);
s32 _ncpod_entrypoint_20(s32, s32, s32, s32);
void _ncpod_setDialogState(s32, s32, s32);
void _ncpod_entrypoint_25(void *, s32);
void _ncpod_entrypoint_8(void *, f32*, f32*);
s32 _subaddieaudioloop_update(Actor*, f32*, u32, u32*);
void _subaddieaudioquick_playSound(Actor*, f32[3], s32*);
s32 _subaddiecustomhits_testModelHit(ActorMarker *, f32 *, f32, f32 *, s32);
s32 _subaddieaudioquick_playAtAnimTime(Actor *, f32 *, s32 *, f32);
void _subaddiedraw25d_draw(Actor*, void*);
void _subaddiefade_startFadeOut(Actor*);
Actor* _subaddiefind_findActorByPropId(s32 propId, s32);
s32 _subaddieskeleton_tryGetReferencePosition(ActorMarker*, s32, f32[3]);
s32 _sueggmisc_isEggActor(ActorMarker *);
void  _suexpression_initActorData(Actor*, u32, s16);
void _suexpression_free(Actor*, u32);
void _suexpression_reset(void *);
void _suexpression_update(void *, ActorMarker *, u32);
void activePlayer_get_velocity_vec3f(f32*);
s32 activePlayer_includedInTransformMask(s32);
s32 activePlayer_isStable(void);
Actor* actorList_getFromMarker(ActorMarker *);
s32 actor_disableCollision(Actor*);
void actor_enableCollision(Actor *);
void* actor_getAdditionalMem(Actor*, u32);
f32 actor_getAnimTimer(Actor *);
s32 actor_isAnimAt(Actor*, f32);
s32 actor_isAnimStopped(Actor*);
void actor_mark_delete(Actor*);
u32 character_getActiveIndex(void);
void character_getCoords(s32, f32[3]);
void collectable_spawnItem(u32, CollectableId, f32*, u32, ActorMarker*);
s32 controller_getButtonFrames(u8, s32);
s32 controller_getSideButtonFrames(s32, s32);
s32 event_sendToActorByMarker(ActorMarker*, ActorEventId, s32);
s32 flag_getAndSetValue(GameFlag, s32);
s32 flag_getValue(GameFlag index);
void flag_setValueFalse(GameFlag);
void flag_setValueTrue(GameFlag);
s32 main_getFrameCountBits(s32);
s32 activePlayer_canPerformAction(s32, s32);
void func_80090708(s32);
void activePlayer_setControlStateAtPosition(s32, f32[3]);
void func_800A5144();
void camera_getLookRotation(f32[3], f32[3], f32[3]);
void playerCamera_start();
void playerCamera_setTarget(f32[3]);
void playerCamera_setSpeed(f32[3]);
s16 image_getFrameCount(void *);
void particleEmitter_setFlags(s16*, s32);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
s32 particleEmitter_spawnFromCommands(f32[3], f32[3], f32, s32, s32*);
s32 func_800C05B8(s32, s32, f32*, ActorMarker*, s32, s32, s32);
s32 func_800C067C(s32);
s32 collision_findLineHit(f32[3], f32[3], f32[3], s32);
void hud_setItemValue(u32, u32, u32);
s32 func_800E1610(s32, f32, f32, f32*);
void *actorMarker_getImage(ActorMarker *);
void ml_getOffsetFromRotation(f32[3], f32[2], f32);
void ml_getOffsetFromPitchYaw(f32[3], f32, f32, f32);
void ml_vec3f_rotate_yaw(f32[3], f32[3], f32);
void ml_getHorizontalOffsetByYaw(f32[3], f32, f32);
f32 ml_getPitchBetween(f32*, f32*);
f32 ml_getYawBetween(f32[3], f32[3]);
s32 ml_getYawFromVector(f32[3], f32 *);
void character_getBodyPointPosition(s32, s32, f32[3]);
s32 character_getCameraIndex(s32);
s32 character_checkInterrupt(s32, u32);
void func_800FDC28(u32);
void* event_getPointerArg(void);
s32 actor_findReachedAnimTime(Actor *, f32 *);
void actor_setAnimTimer(Actor*, f32);
void func_80101FDC(Actor*, u32);
void func_80102424(Actor*, s32);
void func_80103110(Actor*, u32);
s32 actor_setModelKeepAnimCtrl(Actor*, u16, u16);
Actor* actor_spawnChild(s32, Actor**);
void func_80108B04(Actor*, u32);
s32 player_isCachedInCylinder(f32 *, s32, s32, s32);
void sfxsource_playPooled(s32, s32, f32[3], s32*);
void* camera_getPod(s32);
s32 game_isReplayMinigame();
void gcsfx_playWithPitch(s32, f32, s32);
MapId map_getCurrent(void);
f32 ml_absBalancedNormalizeAngle_diff_f(f32, f32);
f32 ml_balancedNormalizeAngle_diff_f(f32, f32);
void ml_getScaledVec3f(f32[3], f32[3], f32);
f32 ml_map_f(f32 value, f32 in_min, f32 in_max, f32 out_min, f32 out_max);
f32 ml_remainder_f(f32, f32);
f32 ml_vec2f_magnitude_sq(f32 *);
void ml_vec3f_add(f32[3], f32[3]);
void ml_vec3f_apply_scale(f32 vec[3], f32 scale);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
void ml_vec3f_getVecFromYaw(f32 *, f32, f32);
void ml_vec3f_sum(f32 dst[3], f32 a[3], f32 b[3]);
void modelRender_setAppendageVisibility(s32, s32);
f32 rand_f(void);
f32 rand_fBounded(f32, f32);
f32 time_getDelta(void);

void chdragonbrothers_setGroupState(Actor *arg0, s32 arg1);
s32 func_808003F8_chdragonbrothers(Actor *arg0);
s32 chdragonbrothers_stopCamera(Actor *arg0);
void chdragonbrothers_updateCameraTarget(Actor *arg0, s32 arg1);
void chdragonbrothers_getSpawnPosition(f32 *arg0, s32 arg1);
f32 chdragonbrothers_getFollowYaw(Actor *arg0);
void chdragonbrothers_updateFollowPosition(Actor *arg0);
void chdragonbrothers_initCameraTarget(Actor *arg0);
void chdragonbrothers_startCamera(Actor *arg0, s32 arg1, s32 arg2);
void chdragonbrothers_switchCamera(Actor *arg0, s32 arg1, s32 arg2, s32 arg3);
void chdragonbrothers_resetCamera(Actor *arg0, s32 arg1);
void chdragonbrothers_setControlState(DragonBrothers *arg0, s32 arg1, f32 *arg2);
void chdragonbrothers_spawnParticles(Actor *arg0);
void chdragonbrothers_showDialog(Actor *arg0, s16 arg1, s32 arg2);
void chdragonbrothers_setState(Actor *arg0, s32 arg1);
s32 chdragonbrothers_isYawValid(Actor *arg0, f32 arg1, f32 arg2, s32 arg3);
f32 chdragonbrothers_getValidYaw(Actor *arg0, s32 arg1);
void chdragonbrothers_setActorState(Actor *arg0, s32 arg1);
void chdragonbrothers_startCollision(Actor *arg0);
void chdragonbrothers_updateHitState(Actor *arg0);
void chdragonbrothers_updateHitCount(Actor *arg0, Actor *arg1);
void chdragonbrothers_updateYaw(Actor *arg0, f32 arg1);
void chdragonbrothers_updateFollowYaw(Actor *arg0, s32 arg1);
void chdragonbrothers_updateYawTwice(Actor *arg0);
int chdragonbrothers_isPlayerReady(Actor *arg0);
void chdragonbrothers_updateActorState(Actor *arg0, s32 arg1);
void chdragonbrothers_updateChildState(Actor *arg0, s32 arg1);
void chdragonbrothers_updateEggFrame(Actor *arg0);
void chdragonbrothers_spawnEggEffects(Actor *arg0);
s32 chdragonbrothers_checkHit(Actor *arg0);
void chdragonbrothers_spawnImpactEffects(Actor *arg0);
void chdragonbrothers_setAnimationState(Actor *arg0, u32 arg1);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chdragonbrothers_Anim;

void chdragonbrothers_actor377_update(Actor *arg0);
void func_80105834(Actor *);
void chdragonbrothers_actor377_draw(Actor *arg0, s32 arg1);
void chdragonbrothers_actor377_free(Actor* arg0);
void *func_80108EE8();
void chdragonbrothers_actor377_init(Actor *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chdragonbrothers_actor377_eventHandler(Actor *arg0, s32 arg1, s32 arg2);
void chdragonbrothers_actor378_update(Actor *arg0);
void chdragonbrothers_actor378_draw(Actor *arg0, s32 arg1);
void chdragonbrothers_actor378_free(s32 arg0);
void *func_80108ED0();
void chdragonbrothers_actor378_init(Actor *arg0);
s32 chdragonbrothers_actor378_eventHandler(Actor *arg0, s32 arg1, s32 arg2);
void chdragonbrothers_actor379_update(Actor *arg0);
void chdragonbrothers_actor379_draw(Actor *arg0, s32 arg1);
void chdragonbrothers_actor379_free(s32 arg0);
void chdragonbrothers_actor379_init(Actor *arg0);
s32 chdragonbrothers_actor379_eventHandler(Actor *arg0, s32 arg1, s32 arg2);
void chdragonbrothers_actor37A_update(Actor *arg0);
void chdragonbrothers_actor37A_draw(Actor *arg0, s32 arg1);
void chdragonbrothers_actor37A_free(s32 arg0);
void chdragonbrothers_actor37A_init(Actor *arg0);
s32 chdragonbrothers_actor37A_eventHandler(s32 arg0, s32 arg1, s32 arg2);
void chdragonbrothers_actor37B_update(Actor *arg0);
void func_80101870(Actor* arg0, GraphicsBuffers* arg1);
void chdragonbrothers_actor37B_free(s32 arg0);
void chdragonbrothers_actor37B_init(Actor *arg0);

u32 D_808053A0_chdragonbrothers[4] = { 0x001304AD, 0x00164650, 0x000107D0, 0x13880000 };
s32 D_808053B0_chdragonbrothers[6] = { 0x00130605, 0x000D00F3, 0x010C0016, 0x7FFF0001, 0x1F402710, 0x00000000 };
s32 D_808053C8_chdragonbrothers[6] = { 0x00130630, 0x000D00F3, 0x010C0016, 0x5DC00001, 0x1F402710, 0x00000000 };

s32 D_808053E0_chdragonbrothers[12] = {
    0x00130600, 0x000D00F3, 0x010C0016, 0x5DC00001, 0x13882710, 0x00000000, 0x0013049E, 0x000D00F3,
    0x010C0016, 0x46500001, 0x13881D4C, 0x00000000,
};

s32 D_80805410_chdragonbrothers[5] = { 0x00130416, 0x000A00C0, 0x00165DC0, 0x00011F40, 0x27100000 };
s32 D_80805424_chdragonbrothers[6] = { 0x001303FF, 0x000D00CC, 0x00E60019, 0x46505DC0, 0x00011388, 0x27100000 };
s32 D_8080543C_chdragonbrothers[3] = { 0x00130686, 0x00180002, 0x00000000 };
s32 D_80805448_chdragonbrothers[6] = { 0x00130413, 0x000D00F3, 0x010C0016, 0x6D600001, 0x27103A98, 0x00000000 };
s32 D_80805460_chdragonbrothers[5] = { 0x00130601, 0x000D00F3, 0x010C0018, 0x00011388, 0x27100000 };
s32 D_80805474_chdragonbrothers[5] = { 0x00130603, 0x000D00F3, 0x010C0018, 0x00011388, 0x27100000 };
s32 D_80805488_chdragonbrothers[4] = { 0x001304CC, 0x00162EE0, 0x000109C4, 0x13880000 };

Struct_chdragonbrothers_Anim D_80805498_chdragonbrothers[24] = {
    { 0.0f, 0, 0 },
    { 12.0f, 0x4B6, 1 },
    { 12.0f, 0x4B6, 1 },
    { 1.0f, 0x344, 68 },
    { 12.0f, 0x4B6, 1 },
    { 5.125f, 0x344, 66 },
    { 12.0f, 0x4B6, 1 },
    { 1.167f, 0x35C, 65 },
    { 1.291f, 0x334, 66 },
    { 1.167f, 0x35C, 65 },
    { 1.167f, 0x35C, 65 },
    { 0.833f, 0x335, 66 },
    { 0.833f, 0x335, 2 },
    { 0.833f, 0x336, 65 },
    { 1.04f, 0x342, 66 },
    { 12.0f, 0x346, 65 },
    { 1.316f, 0x343, 66 },
    { 0.66f, 0x337, 65 },
    { 0.57f, 0x347, 66 },
    { 3.23f, 0x351, 66 },
    { 11.3f, 0x352, 66 },
    { 9.67f, 0x353, 65 },
    { 3.0f, 0x35F, 66 },
    { 0.53f, 0x338, 577 },
};

s32 D_80805558_chdragonbrothers[6] = { 0x00130604, 0x000D00F3, 0x010C0016, 0x7FFF0001, 0x1F402710, 0x00000000 };
f32 D_80805570_chdragonbrothers[3] = { 0.0f, 0.0f, 3100.0f };
f32 D_8080557C_chdragonbrothers[3] = { 0.0f, 250.0f, 0.0f };

s32 D_80805588_chdragonbrothers[14] = {
    0x001D09CE, 0x00161200, 0x00320002, 0x00150000, 0x00990022, 0x01990200, 0x01330199, 0x002B00A6,
    0x00A6001B, 0x012C0258, 0x00180000, 0x00001900, 0x19000017, 0x00800000,
};

u32 D_808055C0_chdragonbrothers[7] = { 0x00130483, 0x02060007, 0x00164650, 0x000E0133, 0x01700180, 0x00011388, 0x1D4C0000 };

s32 D_808055DC_chdragonbrothers[11] = {
    0x001D09DD, 0x00161200, 0x00150000, 0x004C0022, 0x01990200, 0x01330199, 0x002B0040, 0x00A6001B,
    0x012C0258, 0x00170080, 0x00000000,
};

Vec3f D_80805608_chdragonbrothers = { { 0.0f, 1500.0f, 140.0f } };
Vec3f D_80805614_chdragonbrothers = { { 0.0f, 0.0f, 3100.0f } };
f32 D_80805620_chdragonbrothers[4] = { 300.0f, 350.0f, 250.0f, 50.0f };
f32 D_80805630_chdragonbrothers[4] = { 350.0f, 200.0f, 200.0f, 50.0f };
f32 D_80805640_chdragonbrothers[4] = { 800.0f, 250.0f, 250.0f, 650.0f };
f32 D_80805650_chdragonbrothers[3] = { 0.0f, 0.0f, 2960.0f };
f32 D_8080565C_chdragonbrothers[3] = { 0.0f, 0.0f, 2960.0f };
f32 D_80805668_chdragonbrothers[4] = { 0.05f, 0.2f, 0.27f, -1.0f };
u32 D_80805678_chdragonbrothers[7] = { 0x00130602, 0x02060007, 0x00164650, 0x000E00F3, 0x010C0040, 0x00011388, 0x1D4C0000 };
f32 D_80805694_chdragonbrothers[5] = { 0.03f, 0.31f, 0.57f, 0.83f, -1.0f };

ActorData D_808056A8_chdragonbrothers = {
    /*0x0*/ 0x2E,
    /*0x2*/ 0x377,
    /*0x4*/ 0x7FC,
    /*0x6*/ 3,
    /*0x8*/ D_80805498_chdragonbrothers,
    /*0xC*/ chdragonbrothers_actor377_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chdragonbrothers_actor377_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x8,
    /*0x26*/ 0x56C,
    /*0x28*/ chdragonbrothers_actor377_free,
    /*0x2C*/ func_80108EE8,
    /*0x30*/ 0x68,
    /*0x32*/ 0,
    /*0x34*/ chdragonbrothers_actor377_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8020,
    /*0x3E*/ 0x2,
    /*0x40*/ chdragonbrothers_actor377_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

Struct_chdragonbrothers_Anim D_808056F0_chdragonbrothers[10] = {
    { 0.0f, 0, 0 },
    { 0.9375f, 0x332, 68 },
    { 0.9375f, 0x332, 68 },
    { 0.9375f, 0x332, 74 },
    { 0.5f, 0x333, 68 },
    { 0.15f, 0x333, 2 },
    { 0.9375f, 0x332, 146 },
    { 0.9375f, 0x332, 146 },
    { 0.9375f, 0x332, 68 },
    { 0.9375f, 0x332, 68 },
};

Vec3f D_80805740_chdragonbrothers = { { 0.0f, 264.0f, -118.0f } };

ActorData D_8080574C_chdragonbrothers = {
    /*0x0*/ 0x2F,
    /*0x2*/ 0x378,
    /*0x4*/ 0x801,
    /*0x6*/ 1,
    /*0x8*/ D_808056F0_chdragonbrothers,
    /*0xC*/ chdragonbrothers_actor378_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chdragonbrothers_actor378_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x8,
    /*0x26*/ 0xC44,
    /*0x28*/ chdragonbrothers_actor378_free,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chdragonbrothers_actor378_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0,
    /*0x3E*/ 0,
    /*0x40*/ chdragonbrothers_actor378_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80805794_chdragonbrothers[5] = { 0x001305B8, 0x00180001, 0x04E209C4, 0x000D0133, 0x014C0000 };

s32 D_808057A8_chdragonbrothers[14] = {
    0x001D09CE, 0x00161200, 0x00320002, 0x00150000, 0x00990022, 0x01990200, 0x01330199, 0x002B00A6,
    0x00A6001B, 0x012C012C, 0x00180000, 0x00001900, 0x19000017, 0x00800000,
};

s32 D_808057E0_chdragonbrothers[12] = {
    0x001D09DD, 0x00161200, 0x00320002, 0x00150000, 0x00990022, 0x01990200, 0x01330199, 0x002B00A6,
    0x00A6001B, 0x012C012C, 0x00170080, 0x00000000,
};

s32 D_80805810_chdragonbrothers[12] = {
    0x001D09E0, 0x00161200, 0x000E0060, 0x00600015, 0x00190099, 0x00220100, 0x01000066, 0x00660027,
    0xFE700190, 0xFCE00320, 0x002B004C, 0x00990000,
};

s32 D_80805840_chdragonbrothers[12] = {
    0x001D09DD, 0x00161200, 0x000E0032, 0x00960015, 0x004000A6, 0x00220199, 0x02000133, 0x0199002B,
    0x0040010C, 0x00170080, 0x002D0064, 0x012C0000,
};

s32 D_80805870_chdragonbrothers[14] = {
    0x001D09DD, 0x00161200, 0x000E0032, 0x00960015, 0x004000A6, 0x00220199, 0x02000133, 0x0199002B,
    0x0040010C, 0x00170080, 0x002D0064, 0x012C001F, 0x40404000, 0x00000000,
};

ActorData D_808058A8_chdragonbrothers = {
    /*0x0*/ 0x30,
    /*0x2*/ 0x379,
    /*0x4*/ 0x815,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chdragonbrothers_actor379_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chdragonbrothers_actor379_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 1.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x1004,
    /*0x28*/ chdragonbrothers_actor379_free,
    /*0x2C*/ func_80108EE8,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chdragonbrothers_actor379_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0,
    /*0x3E*/ 0,
    /*0x40*/ chdragonbrothers_actor379_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s16 D_808058F0_chdragonbrothers[8] = { 0x0000, 0x09D7, 0x09C1, 0x09C0, 0x09C2, 0x09C3, 0x09C4, 0x0000 };
s32 D_80805900_chdragonbrothers[6] = { 0x00130407, 0x000D0126, 0x01400016, 0x46500001, 0x27103A98, 0x00000000 };

s32 D_80805918_chdragonbrothers[18] = {
    0x0710001D, 0x09D60015, 0x00020099, 0x00160200, 0x001E0032, 0x0032000E, 0x006E0078, 0x00260000,
    0x0000FF9C, 0x00000000, 0x00640019, 0x00010001, 0x00220099, 0x00CC0199, 0x0200002A, 0x000A000A,
    0x0080008C, 0x000F0000,
};

s32 D_80805960_chdragonbrothers[18] = {
    0x0510001D, 0x09D60015, 0x00020099, 0x00160200, 0x001E0032, 0x0032000E, 0x001E003C, 0x00260000,
    0x0000FF9C, 0x00000000, 0x00640019, 0x00000000, 0x00220099, 0x00CC0200, 0x02CC002A, 0x00080008,
    0x00660066, 0x000F0000,
};

s32 D_808059A8_chdragonbrothers[12] = {
    0x0110001D, 0x09D60015, 0x000200CC, 0x00160200, 0x001E0032, 0x00320019, 0x00000000, 0x002200CC,
    0x00CC0380, 0x0380002B, 0x00590059, 0x011A0000,
};

s32 D_808059D8_chdragonbrothers[5] = { 0x00130413, 0x00166590, 0x000D00F3, 0x010C0002, 0x00000000 };
u32 D_808059EC_chdragonbrothers[7] = { 0x00130483, 0x02060007, 0x00164650, 0x000E0133, 0x01700180, 0x00011388, 0x1D4C0000 };

ActorData D_80805A08_chdragonbrothers = {
    /*0x0*/ 0x31,
    /*0x2*/ 0x37A,
    /*0x4*/ 0x9D7,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chdragonbrothers_actor37A_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chdragonbrothers_actor37A_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 1.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x404,
    /*0x28*/ chdragonbrothers_actor37A_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0x14,
    /*0x32*/ 0,
    /*0x34*/ chdragonbrothers_actor37A_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ chdragonbrothers_actor37A_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

f32 D_80805A50_chdragonbrothers[3] = { 414.0f, -460.0f, 3400.0f };

ActorData D_80805A5C_chdragonbrothers = {
    /*0x0*/ 0x33,
    /*0x2*/ 0x37B,
    /*0x4*/ 0x8D8,
    /*0x6*/ 3,
    /*0x8*/ NULL,
    /*0xC*/ chdragonbrothers_actor37B_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0xA,
    /*0x26*/ 0xC04,
    /*0x28*/ chdragonbrothers_actor37B_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chdragonbrothers_actor37B_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x802,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chdragonbrothers_setGroupState(Actor *arg0, s32 arg1) {
    DragonBrothers *mem = actor_getAdditionalMem(arg0, 0);
    s32 i;

    for (i = 0; i < 4; i++) {
        if (mem->unk0[i] != 2) {
            mem->unk0[i] = arg1;
        }
    }
}

void chdragonbrothers_actor377_init(Actor *arg0) {
    DragonBrothers *mem = actor_getAdditionalMem(arg0, 0);
    s32 sp28 = _glcutDll_isSpecialCutsceneActive();
    s32 i;

    mem->unk20 = -1;
    arg0->unk74_7 = (s32) arg0->unk74_7 - 0x32;
    if (map_getCurrent() == MAP_12B_HP_CHILLI_BILLI) {
        arg0->unk7A_8 = FALSE;
    } else {
        arg0->unk7A_8 = TRUE;
    }
    if (arg0->unk7A_8) {
        actor_setModelKeepAnimCtrl(arg0, 0x7FD, arg0->marker->unk16);
    }
    for (i = 0; i < 4; i++) {
        mem->unk0[i] = 0;
        mem->unk4[i] = 0;
        mem->unk8[i] = 0;
    }
    mem->unk5C = 8;
    mem->unk10 = 4;
    if (sp28 == 0) {
        if (flag_getValue(FLAG_1D5_PROGRESS_CHILLY_WILLY_DEFEATED) && flag_getValue(FLAG_1D6_PROGRESS_CHILLI_BILLI_DEFEATED)) {
            if ((arg0->unk7A_8 && flag_getValue(FLAG_1D2_UNK)) || (!arg0->unk7A_8 && !flag_getValue(FLAG_1D2_UNK))) {
                collectable_spawnItem(HFP_DRAGON_BROTHERS_DEFEATED, TYPE_1_JIGGY, D_80805570_chdragonbrothers, 0, arg0->marker);
            }
        }
        if ((arg0->unk7A_8 && flag_getValue(FLAG_1D5_PROGRESS_CHILLY_WILLY_DEFEATED)) || (!arg0->unk7A_8 && flag_getValue(FLAG_1D6_PROGRESS_CHILLI_BILLI_DEFEATED))) {
            _chintrotext_showPending(1);
            actor_mark_delete(arg0);
            return;
        }
        if (game_isReplayMinigame()) {
            if (arg0->unk7A_8) {
                arg0->unk64_19 = TRUE;
            }
        } else if ((arg0->unk7A_8 && flag_getValue(FLAG_1D6_PROGRESS_CHILLI_BILLI_DEFEATED)) || (!arg0->unk7A_8 && flag_getValue(FLAG_1D5_PROGRESS_CHILLY_WILLY_DEFEATED))) {
            arg0->unk64_19 = TRUE;
        }
    }
    if (arg0->unk64_19) {
        mem->unkC = 12;
    } else {
        mem->unkC = 6;
    }
    mem->unk58 = 0;
    mem->unk59 = 0;
    mem->unk5D = 0;
    mem->unk5E = 0;
    mem->unk60 = 0;
    mem->unk5F = 0;
    mem->unk55 = 0;
    _suexpression_initActorData(arg0, 1, arg0->unk7A_8 ? 0x75 : 0x76);
    if (sp28 != 0) {
        chdragonbrothers_setActorState(arg0, 1);
    } else {
        arg0->unk64_16 = FALSE;
        if ((arg0->unk7A_8 && flag_getValue(FLAG_1D3_RETRY_BOSS_CHILLY_WILLY)) || (!arg0->unk7A_8 && flag_getValue(FLAG_1D4_RETRY_BOSS_CHILLI_BILLI))) {
            chdragonbrothers_setActorState(arg0, 4);
        }
    }
}

void chdragonbrothers_actor377_free(Actor* arg0) 
{
    _suexpression_free(arg0, 1);
}
s32 func_808003F8_chdragonbrothers(Actor *arg0) {
    switch (arg0->unk70_10) {
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
        return 1;
    default:
        return 0;
    }
}

s32 chdragonbrothers_stopCamera(Actor *arg0) {
    DragonBrothers *mem = actor_getAdditionalMem(arg0, 0);

    if (!arg0->unk74_29) {
        return FALSE;
    }
    _ncpod_entrypoint_17(character_getCameraIndex(mem->unk20), 0);
    arg0->unk74_29 = FALSE;
    return TRUE;
}

void chdragonbrothers_updateCameraTarget(Actor *arg0, s32 arg1) {
    DragonBrothers *temp_v0;
    f32 sp38[3];
    f32 sp2C[3];
    f32 sp20[3];

    temp_v0 = actor_getAdditionalMem(arg0, 0);
    if (arg1) {
        character_getBodyPointPosition(temp_v0->unk20, 5, sp20);
        ml_vec3f_copy(sp38, sp20);
        ml_vec3f_apply_scale(sp38, 1.25f);
        sp38[1] += 375.0f;
        camera_getLookRotation(sp2C, sp20, sp38);
    } else {
        character_getCoords(temp_v0->unk20, sp38);
        ml_getYawFromVector(sp38, &sp2C[1]);
        sp2C[2] = 0.0f;
        sp2C[0] = 0.0f;
        ml_getOffsetFromPitchYaw(sp38, 0.0f, sp2C[1], 4500.0f);
        sp2C[1] = -sp2C[1];
    }
    playerCamera_setTarget(sp38);
    playerCamera_setSpeed(sp2C);
    playerCamera_start();
    playerCamera_setTarget(sp38);
    playerCamera_setSpeed(sp2C);
}

void chdragonbrothers_getSpawnPosition(f32 *arg0, s32 arg1) {
    switch (arg1) {                                 /* irregular */
    case 0:
        arg0[0] = 5500.0f;
        arg0[1] = -10.0f;
        arg0[2] = 1200.0f;
        return;
    case 1:
        arg0[0] = 4750.0f;
        arg0[1] = -5.0f;
        arg0[2] = 650.0f;
        return;
    case 2:
        arg0[0] = 4000.0f;
        arg0[1] = 0.0f;
        arg0[2] = 300.0f;
        return;
    }
}

f32 chdragonbrothers_getFollowYaw(Actor *arg0) {
    f32 yaw;
    f32 diff;
    DragonBrothers *mem = actor_getAdditionalMem(arg0, 0);
    f32 velocity[3];

    yaw = mem->unk18;
    diff = ml_balancedNormalizeAngle_diff_f(yaw, arg0->actorDataf[0]) * 20.0f;
    activePlayer_get_velocity_vec3f(velocity);
    velocity[1] = ml_vec2f_magnitude_sq(velocity);
    diff *= ml_map_f(velocity[1], 0.0f, 5000.0f, 0.0f, 1.0f);
    return yaw + diff;
}

void chdragonbrothers_updateFollowPosition(Actor *arg0) {
    DragonBrothers *mem = actor_getAdditionalMem(arg0, 0);
    f32 coords[3];
    f32 yaw;
    f32 position[3];
    f32 rotation[3];
    f32 delta = time_getDelta();
    s32 i;

    if (arg0->unk74_29) {
        character_getCoords(mem->unk20, coords);
        yaw = chdragonbrothers_getFollowYaw(arg0);
        mem->unk44 += (ml_balancedNormalizeAngle_diff_f(yaw, mem->unk3C) - mem->unk44) * 0.085f;
        mem->unk40 += mem->unk44;
        if (controller_getSideButtonFrames(0, 0) == 0 && controller_getButtonFrames(0, 3) == 1) {
            switch (mem->unk55) {
            case 2:
                mem->unk55 = 1;
                gcsfx_playWithPitch(0x488, 1.0f, 12000);
                break;
            case 1:
                mem->unk55 = 0;
                gcsfx_playWithPitch(0x488, 1.0f, 12000);
                break;
            case 0:
                mem->unk55 = 2;
                gcsfx_playWithPitch(0x487, 1.0f, 12000);
                break;
            }
            chdragonbrothers_getSpawnPosition(mem->unk30, mem->unk55);
        }
        for (i = 0; i < 3; i++) {
            mem->unk24[i] += (mem->unk30[i] - mem->unk24[i]) * delta * 5.0f;
        }
        ml_getHorizontalOffsetByYaw(position, mem->unk40, mem->unk24[0]);
        position[1] = mem->unk24[2];
        rotation[0] = mem->unk24[1];
        rotation[1] = mem->unk40;
        rotation[2] = 0.0f;
        _ncpod_entrypoint_8(camera_getPod(character_getCameraIndex(mem->unk20)), position, rotation);
        mem->unk3C = yaw;
    }
}

void chdragonbrothers_initCameraTarget(Actor *arg0) {
    DragonBrothers *mem = actor_getAdditionalMem(arg0, 0);
    f32 position[3];

    if (!arg0->unk74_29) {
        character_getCoords(mem->unk20, position);
        mem->unk3C = mem->unk40 = ml_getYawBetween(D_8080557C_chdragonbrothers, position);
        mem->unk48 = mem->unk44 = 0.0f;
        chdragonbrothers_getSpawnPosition(mem->unk24, mem->unk55);
        chdragonbrothers_getSpawnPosition(mem->unk30, mem->unk55);
        _ncpod_entrypoint_16(character_getCameraIndex(mem->unk20), arg0->marker, 3, 0x804);
        arg0->unk74_29 = TRUE;
        chdragonbrothers_updateFollowPosition(arg0);
        func_800A5144();
    }
}

void chdragonbrothers_startCamera(Actor *arg0, s32 arg1, s32 arg2) {
    u8 temp_v1;
    DragonBrothers *temp_v0;

    temp_v0 = actor_getAdditionalMem(arg0, 0);
    temp_v1 = temp_v0->unk5F;
    switch (temp_v1) {                              /* irregular */
    case 0:
        chdragonbrothers_stopCamera(arg0);
        _ncpod_entrypoint_16(character_getCameraIndex(temp_v0->unk20), arg0->marker, 3, 0);
        /* fallthrough */
    case 1:
        _ncpod_entrypoint_12(camera_getPod(character_getCameraIndex(temp_v0->unk20)), 1);
        temp_v0->unk5F = 2U;
        _gcdialogcamera_updateActorFocus(arg0->marker);
        _gcdialogcamera_updatePlayerCamera();
        _ncpod_entrypoint_25(camera_getPod(character_getCameraIndex(temp_v0->unk20)), 0);
        /* fallthrough */
    case 2:
        _ncpod_setDialogState(character_getCameraIndex(temp_v0->unk20), arg1, arg2);
        return;
    }
}

void chdragonbrothers_switchCamera(Actor *arg0, s32 arg1, s32 arg2, s32 arg3) {
    DragonBrothers *mem = actor_getAdditionalMem(arg0, 0);

    switch (mem->unk5F) {
    case 0:
        chdragonbrothers_stopCamera(arg0);
        _ncpod_entrypoint_16(character_getCameraIndex(mem->unk20), arg0->marker, 3, 0);
        /* fallthrough */
    case 2:
        mem->unk5F = 1;
        /* fallthrough */
    case 1:
        _ncpod_entrypoint_20(character_getCameraIndex(mem->unk20), arg3, arg1, arg2);
        break;
    }
}

void chdragonbrothers_resetCamera(Actor *arg0, s32 arg1) {
    DragonBrothers *temp_v0;

    temp_v0 = actor_getAdditionalMem(arg0, 0);
    if (temp_v0->unk5F != 0) {
        _ncpod_entrypoint_17(character_getCameraIndex(temp_v0->unk20), 0);
        temp_v0->unk5F = 0;
        if (arg1 != 0) {
            chdragonbrothers_initCameraTarget(arg0);
        }
    }
}

void chdragonbrothers_setControlState(DragonBrothers *arg0, s32 arg1, f32 *arg2) {
    if (arg1) {
        if (arg0->unk64 == 0) {
            activePlayer_setControlStateAtPosition(1, arg2);
        }
    } else if (arg0->unk64 != 0) {
        func_80090708(0);
    }
    arg0->unk64 = arg1;
}

void chdragonbrothers_spawnParticles(Actor *arg0) {
    f32 timer;
    f32 pos[3];

    timer = actor_getAnimTimer(arg0);
    if (timer < 0.1f || 0.9f < timer) {
        return;
    }
    if (!arg0->unk7C_12) {
        return;
    }
    if (main_getFrameCountBits(7)) {
        _subaddieskeleton_tryGetReferencePosition(arg0->marker, 4, pos);
        if (!arg0->unk7A_8) {
            pos[1] += 100.0f;
            particleEmitter_spawnFromCommands(pos, NULL, arg0->scale, 1, D_80805588_chdragonbrothers);
            _subaddieaudioloop_update(arg0, pos, 1, D_808055C0_chdragonbrothers);
        } else {
            pos[1] += 200.0f;
            particleEmitter_spawnFromCommands(pos, NULL, arg0->scale, 1, D_808055DC_chdragonbrothers);
        }
    }
}

void chdragonbrothers_showDialog(Actor *arg0, s16 arg1, s32 arg2) {
    arg2 |= 6;
    func_800C05B8(arg1, arg2, arg0->position, arg0->marker, 0, 0, arg0->unk7A_8 ? 0x75 : 0x76);
    arg0->unk74_30 = 1;
}

void chdragonbrothers_setState(Actor *arg0, s32 arg1) {
    DragonBrothers *mem = actor_getAdditionalMem(arg0, 0);
    s16 introText;
    s16 text;

    if (mem->unk10 == 4) {
        mem->unk20 = _character_findCharOfTransform(TRANSFORM_1_BK);
    }
    mem->unk10 = arg1;
    switch (arg1) {
    case 1:
        _gcfrontend_markEntryComplete(arg0->unk7A_8 ? 0x29 : 0x2A);
        if (arg0->unk7A_8) {
            if (!flag_getAndSetValue(FLAG_1D3_RETRY_BOSS_CHILLY_WILLY, TRUE)) {
                if (flag_getValue(FLAG_1D6_PROGRESS_CHILLI_BILLI_DEFEATED)) {
                    introText = 0x129C;
                } else if (flag_getValue(FLAG_1D4_RETRY_BOSS_CHILLI_BILLI)) {
                    introText = 0x129A;
                } else {
                    introText = 0x1296;
                }
            } else {
                introText = 0x1298;
            }
        } else {
            if (!flag_getAndSetValue(FLAG_1D4_RETRY_BOSS_CHILLI_BILLI, TRUE)) {
                if (flag_getValue(FLAG_1D5_PROGRESS_CHILLY_WILLY_DEFEATED)) {
                    introText = 0x129D;
                } else if (flag_getValue(FLAG_1D3_RETRY_BOSS_CHILLY_WILLY)) {
                    introText = 0x129B;
                } else {
                    introText = 0x1297;
                }
            } else {
                introText = 0x1299;
            }
        }
        if (introText) {
            chdragonbrothers_showDialog(arg0, introText, 1);
        }
        break;
    case 5:
        mem->unk58 = 3;
        chdragonbrothers_setControlState(mem, 1, arg0->position);
        chdragonbrothers_switchCamera(arg0, 2, 0x420, 0);
        break;
    case 6:
        chdragonbrothers_showDialog(arg0, arg0->unk7A_8 ? 0x12A5 : 0x12A6, 1);
        chdragonbrothers_startCamera(arg0, 2, 1);
        break;
    case 3:
        if (arg0->unk7A_8) {
            if (flag_getValue(FLAG_1D6_PROGRESS_CHILLI_BILLI_DEFEATED)) {
                flag_setValueTrue(FLAG_1D2_UNK);
                text = 0x12A3;
            } else {
                text = 0x12A1;
            }
        } else {
            if (flag_getValue(FLAG_1D5_PROGRESS_CHILLY_WILLY_DEFEATED)) {
                flag_setValueFalse(FLAG_1D2_UNK);
                text = 0x12A4;
            } else {
                text = 0x12A2;
            }
        }
        chdragonbrothers_startCamera(arg0, 2, 1);
        chdragonbrothers_showDialog(arg0, text, 1);
        break;
    case 8:
        func_800FDC28(0);
        mem->unk58 = 1;
        if (game_isReplayMinigame()) {
            chdragonbrothers_switchCamera(arg0, 0x14, 0x420, 0);
        } else {
            chdragonbrothers_switchCamera(arg0, 0x14, 0x400, 0);
        }
        break;
    case 11:
        arg0->unk58 = 3.0f;
        break;
    case 12:
        chdragonbrothers_switchCamera(arg0, 0x1D, 0x430, 0);
        break;
    case 13:
        chdragonbrothers_setControlState(mem, 1, arg0->position);
        chdragonbrothers_showDialog(arg0, arg0->unk7A_8 ? 0x12AE : 0x12AF, 1);
        break;
    case 14:
    case 15:
        mem->unk5B++;
        /* fallthrough */
    case 16:
    case 17:
        arg0->unk58 = 0.0f;
        break;
    }
}

s32 chdragonbrothers_isYawValid(Actor *arg0, f32 arg1, f32 arg2, s32 arg3) {
    s32 i;

    for (i = 0; i < 360; i += 90) {
        if (ml_absBalancedNormalizeAngle_diff_f(i, arg1) < 10.0f) {
            return FALSE;
        }
    }
    if (ml_absBalancedNormalizeAngle_diff_f(arg2, arg1) < 5.0f) {
        return FALSE;
    }
    return TRUE;
}

f32 chdragonbrothers_getValidYaw(Actor *arg0, s32 arg1) {
    f32 temp_f26;
    f32 step;
    f32 base;
    f32 angle;
    s32 done;

    temp_f26 = ((DragonBrothers *)actor_getAdditionalMem(arg0, 0))->unk18;
    step = 1.0f;
    done = FALSE;
    if (arg1) {
        base = temp_f26;
    } else {
        base = arg0->rotation[1];
    }
    do {
        if (!arg1) {
            angle = base + step;
            if (chdragonbrothers_isYawValid(arg0, angle, temp_f26, arg1)) {
                return angle;
            }
        }
        angle = base - step;
        if (chdragonbrothers_isYawValid(arg0, angle, temp_f26, arg1)) {
            return angle;
        }
        step += 1.0f;
    } while (!done);
    return base;
}

void chdragonbrothers_setActorState(Actor *arg0, s32 arg1) {
    DragonBrothers *mem = actor_getAdditionalMem(arg0, 0);
    s32 flag;
    f32 offset[3];

    switch (arg0->unk70_10) {
    case 3:
    case 4:
        arg0->unk64_16 = TRUE;
        break;
    case 5:
        chdragonbrothers_setControlState(mem, 0, arg0->position);
        break;
    case 6:
        chdragonbrothers_setControlState(mem, 0, arg0->position);
        chdragonbrothers_setGroupState(arg0, 1);
        mem->unk5A = 0;
        mem->unk59 = 1;
        break;
    case 23:
        arg0->unk64_20 = FALSE;
        break;
    case 15:
    case 20:
    case 21:
        mem->unk5A = 0;
        break;
    case 16:
    case 17:
        mem->unk54 = 0;
        break;
    }
    func_80102424(arg0, arg1);
    switch (arg0->unk70_10) {
    case 5:
        chdragonbrothers_switchCamera(arg0, 0, 0x420, 0);
        func_800FDC28(1);
        if (arg0->unk7A_8) {
            if (!flag_getValue(FLAG_1D3_RETRY_BOSS_CHILLY_WILLY)) {
                _chintrotext_queueText(0x18B9, 9, 1, 0);
            }
        } else if (!flag_getValue(FLAG_1D4_RETRY_BOSS_CHILLI_BILLI)) {
            _chintrotext_queueText(0x18B9, 10, 1, 0);
        }
        break;
    case 6:
        chdragonbrothers_switchCamera(arg0, 5, 0x420, 0);
        chdragonbrothers_setControlState(mem, 1, arg0->position);
        actor_setAnimTimer(arg0, 0.5f);
        mem->unk5A = 1;
        break;
    case 8:
        arg0->unk79_4--;
        break;
    case 9:
        if (arg0->unk64_19) {
            arg0->unk58 = 0.0f;
        } else {
            arg0->unk58 = 0.5f;
        }
        break;
    case 10:
        if (arg0->unk64_19) {
            arg0->unk58 = 1.0f;
        } else {
            arg0->unk58 = 2.0f;
        }
        break;
    case 11:
        flag = arg0->unk7A_8 ? FLAG_406_UNK : FLAG_407_UNK;
        arg0->unk6C_0 = 1;
        if (arg0->unk64_19) {
            arg0->unk58 = 1.5f;
        } else {
            arg0->unk58 = 3.0f;
        }
        mem->unk5D = 1;
        if (!flag_getAndSetValue(flag, TRUE)) {
            chdragonbrothers_setState(arg0, 12);
        }
        /* fallthrough */
    case 12:
        _subaddieaudioquick_playSound(arg0, arg0->position, D_80805558_chdragonbrothers);
        break;
    case 14:
        actor_disableCollision(arg0);
        chdragonbrothers_setGroupState(arg0, 0);
        if (!flag_getValue(arg0->unk7A_8 ? FLAG_404_UNK : FLAG_405_UNK)) {
            chdragonbrothers_setControlState(mem, 1, arg0->position);
            chdragonbrothers_switchCamera(arg0, 12, 0x420, 0);
        }
        arg0->unk54 = chdragonbrothers_getValidYaw(arg0, 1);
        mem->unk5E = 0;
        break;
    case 16:
        arg0->unk6C_0 = 0;
        actor_enableCollision(arg0);
        arg0->actorDataf[3] = 0.0f;
        mem->unk54 = 1;
        break;
    case 17:
        if (arg0->unk64_19) {
            arg0->actorDataf[7] = 45.0f;
        } else {
            arg0->actorDataf[7] = 30.0f;
        }
        arg0->actorDataf[1] = 0.0f;
        if (ml_balancedNormalizeAngle_diff_f(arg0->rotation[1], mem->unk18) < 0.0f) {
            chdragonbrothers_setState(arg0, 16);
        } else {
            chdragonbrothers_setState(arg0, 14);
        }
        mem->unk5B = 0;
        mem->unk54 = 1;
        break;
    case 19:
        actor_disableCollision(arg0);
        _subaddieaudioquick_playSound(arg0, arg0->position, D_808053B0_chdragonbrothers);
        chdragonbrothers_setControlState(mem, 1, arg0->position);
        chdragonbrothers_switchCamera(arg0, 9, 0x420, 0);
        flag_setValueTrue(arg0->unk7A_8 ? FLAG_1D5_PROGRESS_CHILLY_WILLY_DEFEATED : FLAG_1D6_PROGRESS_CHILLI_BILLI_DEFEATED);
        chdragonbrothers_setGroupState(arg0, 2);
        arg0->unk54 = chdragonbrothers_getValidYaw(arg0, 1);
        chdragonbrothers_setState(arg0, 10);
        break;
    case 20:
        mem->unk59 = 0;
        mem->unk5A = 1;
        break;
    case 15:
    case 21:
        mem->unk5A = 1;
        break;
    case 22:
        arg0->unk64_20 = TRUE;
        arg0->rotation[1] = 0.0f;
        chdragonbrothers_switchCamera(arg0, 0x18, 0x420, 0);
        break;
    case 23:
        chdragonbrothers_showDialog(arg0, arg0->unk7A_8 ? 0x12CA : 0x12CB, 1);
        offset[1] = 1500.0f;
        ml_getHorizontalOffsetByYaw(offset, arg0->rotation[1], -600.0f);
        ml_vec3f_add(arg0->position, offset);
        chdragonbrothers_setState(arg0, 7);
        break;
    case 2:
        arg0->unk64_16 = FALSE;
        break;
    }
}

void chdragonbrothers_startCollision(Actor *arg0) {
    DragonBrothers *mem = actor_getAdditionalMem(arg0, 0);

    if (arg0->unk64_19) {
        arg0->unk79_4 = 3;
    } else {
        arg0->unk79_4 = 3;
    }
    mem->unk5E++;
    actor_enableCollision(arg0);
    chdragonbrothers_setActorState(arg0, 8);
}

void chdragonbrothers_updateHitState(Actor *arg0) {
    DragonBrothers *mem = actor_getAdditionalMem(arg0, 0);

    mem->unk14 = 0;
    if (arg0->unk64_19) {
        arg0->unk79_4 = 4;
    } else {
        arg0->unk79_4 = 2;
    }
    chdragonbrothers_setActorState(arg0, 14);
}

void chdragonbrothers_updateHitCount(Actor *arg0, Actor *arg1) {
    DragonBrothers *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (arg0->unk6C_0 < (arg0->unk64_19 ? 3 : 2)) {
        mem->unkC--;
        mem->unk14++;
        if (mem->unkC <= 0) {
            chdragonbrothers_setActorState(arg0, 0x13);
            return;
        }
        mem->unk4[arg1->unk74_7]++;
        if (mem->unk4[arg1->unk74_7] >= 3) {
            mem->unk0[arg1->unk74_7] = 2;
        }
        switch (arg0->unk70_10) {
        case 8:
        case 9:
        case 10:
            chdragonbrothers_setActorState(arg0, 0xB);
            break;
        case 11:
        case 12:
        case 13:
            arg0->unk6C_0++;
            chdragonbrothers_setActorState(arg0, 0xC);
            break;
        }
    }
}

void chdragonbrothers_updateYaw(Actor *arg0, f32 arg1) {
    f32 delta = time_getDelta();
    f32 limit;

    if (arg1 > 2.0f) {
        limit = arg1 * 15.5f;
        if (arg0->unk50 > limit) {
            arg0->unk50 -= (arg0->unk50 - arg1) * 0.006f * 60.0f;
        } else {
            arg0->unk50 += arg1 * 0.015f * 60.0f;
            if (arg0->unk50 > limit) {
                arg0->unk50 = limit;
            }
        }
    } else if (arg1 < -2.0f) {
        limit = arg1 * 15.5f;
        if (arg0->unk50 < limit) {
            arg0->unk50 -= (arg0->unk50 - arg1) * 0.006f * 60.0f;
        } else {
            arg0->unk50 += arg1 * 0.015f * 60.0f;
            if (arg0->unk50 < limit) {
                arg0->unk50 = limit;
            }
        }
    } else {
        arg0->unk50 *= 0.9f;
    }
    if (arg0->unk50 > 75.0f) {
        arg0->unk50 = 75.0f;
    } else if (arg0->unk50 < -75.0f) {
        arg0->unk50 = -75.0f;
    }
    arg0->rotation[1] += arg0->unk50 * delta;
}

void chdragonbrothers_updateFollowYaw(Actor *arg0, s32 arg1) {
    f32 diff;
    f32 yaw;
    f32 lead = 0.0f;
    DragonBrothers *mem = actor_getAdditionalMem(arg0, 0);

    yaw = mem->unk18 + arg1;
    if (arg1 == 0) {
        lead = ml_balancedNormalizeAngle_diff_f(yaw, arg0->actorDataf[0]) * 10.0f;
    }
    mem->unk1C = yaw + lead;
    diff = ml_balancedNormalizeAngle_diff_f(mem->unk1C, arg0->rotation[1]);
    arg0->unk54 = yaw;
    chdragonbrothers_updateYaw(arg0, diff);
}

void chdragonbrothers_updateYawTwice(Actor *arg0) {
  chdragonbrothers_updateYaw(arg0, ml_balancedNormalizeAngle_diff_f(arg0->unk54, arg0->rotation[1]));
  chdragonbrothers_updateYaw(arg0, ml_balancedNormalizeAngle_diff_f(arg0->unk54, arg0->rotation[1]));
}

typedef struct {
    s16 text;
    s16 unk2;
} DialogMessage;

void _gcdialogcamera_setScaledView(f32*, f32);
void _gcdialogcamera_setFocusPosition(f32*);
void _gcfrontend_resetCurrentAction();
void _gcfrontend_resetAction();
s32 collectable_isSpawned(s32, CollectableId);
s32 func_800F6438(u32);
s32 character_canReadInput(s32);
int character_isUsingWonderwing(s32);
Actor * func_80108528(s32 id, f32 *pos, s32 arg2, Actor **ref);
void ml_translateAngleDist(f32*, f32, f32);
void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
int rand_percentChance(f32);

s32 chdragonbrothers_actor377_eventHandler(Actor *arg0, s32 arg1, s32 arg2) {
    DragonBrothers *mem = actor_getAdditionalMem(arg0, 0);
    Actor *child;
    Vec3f childPosition;
    Actor *other;
    s32 index;
    DialogMessage *message;
    Vec3f jiggyPosition;
    f32 yaw;
    f32 focus[3];
    f32 deathFocus[3];

    switch (arg1) {
    default:
        return 0;
    case 0x96:
        mem->unk63 = 1;
        if (!game_isReplayMinigame()) {
            return 0;
        }
        chdragonbrothers_showDialog(arg0, 0xCEB, 0x40);
        return 1;
    case 0x9F:
        func_800FDC28(0);
        mem->unk59 = 0;
        if (chdragonbrothers_stopCamera(arg0)) {
            chdragonbrothers_updateCameraTarget(arg0, 1);
            return 1;
        }
        break;
    case 0x3D:
        childPosition = D_80805608_chdragonbrothers;
        ml_vec3f_rotate_yaw(childPosition.f, childPosition.f, arg0->rotation[1]);
        child = func_80108528(0x379, childPosition.f, arg0->rotation[1], &arg0);
        child->unk64_19 = arg0->unk64_19;
        child->unk3C = arg0->marker;
        break;
    case 0x54:
        other = actorList_getFromMarker((ActorMarker *)arg2);
        if (mem->unkC <= 0) {
            return 1;
        }
        mem->unk8[other->unk74_7]--;
        if ((other->unk79_4 == 2 && arg0->unk7A_8) || (other->unk79_4 == 3 && !arg0->unk7A_8)) {
            chdragonbrothers_updateHitCount(arg0, other);
            return 1;
        }
        switch (arg0->unk70_10) {
        case 8:
        case 9:
        case 10:
        case 13:
            if (arg0->unk7A_8) {
                if (!flag_getAndSetValue(FLAG_1D7_UNK, TRUE)) {
                    chdragonbrothers_showDialog(arg0, 0x129E, 1);
                    return 1;
                }
            } else {
                if (!flag_getAndSetValue(FLAG_1D8_UNK, TRUE)) {
                    chdragonbrothers_showDialog(arg0, 0x129F, 1);
                    return 1;
                }
            }
            break;
        }
        break;
    case EVENT_3E_ACTOR_TOUCHED:
        if (!arg0->unk64_16) {
            break;
        }
        if (((ActorMarker *)arg2)->unk24_22 == 0) {
            switch (arg0->unk70_10) {
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
            case 16:
            case 17:
            case 18:
                index = character_getActiveIndex();
                if (func_800F6438(index) && !character_isUsingWonderwing(index) && character_canReadInput(index)) {
                    character_checkInterrupt(index, 0x51);
                }
                break;
            }
        }
        break;
    case EVENT_2E_ACTOR_DIALOG_ENDED:
        message = (DialogMessage *)&arg2;
        if (message->text == 0xCEB) {
            if (message->unk2 == 1) {
                _gcfrontend_resetAction();
            } else {
                _gcfrontend_resetCurrentAction();
            }
            return 1;
        }
        switch (mem->unk10) {
        case 7:
            return 1;
        case 1:
            switch (message->text) {
            case 0x1296:
            case 0x1297:
            case 0x1298:
            case 0x1299:
            case 0x129A:
            case 0x129B:
            case 0x129C:
            case 0x129D:
                if (arg0->unk7A_8) {
                    func_800FDC28(8);
                } else {
                    func_800FDC28(9);
                }
                chdragonbrothers_resetCamera(arg0, 1);
                chdragonbrothers_setActorState(arg0, 10);
                break;
            default:
                return 1;
            }
            break;
        case 2:
            return 1;
        case 3:
            switch (message->text) {
            case 0x12A1:
            case 0x12A2:
                chdragonbrothers_setActorState(arg0, 22);
                break;
            case 0x12A3:
            case 0x12A4:
                break;
            default:
                return 1;
            }
            break;
        case 6:
            switch (message->text) {
            case 0x12A5:
            case 0x12A6:
                chdragonbrothers_setActorState(arg0, 16);
                chdragonbrothers_resetCamera(arg0, 1);
                chdragonbrothers_setControlState(mem, 0, arg0->position);
                break;
            }
            break;
        case 12:
        case 13:
            switch (message->text) {
            case 0x12AE:
            case 0x12AF:
                chdragonbrothers_resetCamera(arg0, 1);
                chdragonbrothers_setControlState(mem, 0, arg0->position);
                break;
            default:
                return 1;
            }
            break;
        default:
            return 1;
        }
        do {
            chdragonbrothers_setState(arg0, 0);
            arg0->unk74_30 = FALSE;
        } while (0);
        break;
    case 0x2F:
        if (((DialogMessage *)&arg2)->unk2 == 1) {
            if (!game_isReplayMinigame() && !collectable_isSpawned(HFP_DRAGON_BROTHERS_DEFEATED, TYPE_1_JIGGY)) {
                jiggyPosition = D_80805614_chdragonbrothers;
                yaw = mem->unk18;
                if (ml_absBalancedNormalizeAngle_diff_f(0.0f, yaw) < 10.0f) {
                    ml_vec3f_getVecFromYaw(jiggyPosition.f, (rand_percentChance(0.5f) ? 4 : -4) + yaw, 3100.0f);
                }
                collectable_spawnItem(HFP_DRAGON_BROTHERS_DEFEATED, TYPE_1_JIGGY, jiggyPosition.f, 1, arg0->marker);
                return 1;
            }
        }
        break;
    case 0xD:
        chdragonbrothers_switchCamera(arg0, 0x16, 0x400, event_getPointerArg());
        return 1;
    case 0xB:
        switch (arg2) {
        case 0x1A:
            chdragonbrothers_setState(arg0, 8);
            return 4;
        case 0x14:
            if (game_isReplayMinigame()) {
                _gcfrontend_resetCurrentAction();
                return 4;
            }
            chdragonbrothers_resetCamera(arg0, 0);
            chdragonbrothers_setControlState(mem, 0, arg0->position);
            chdragonbrothers_updateCameraTarget(arg0, 1);
            return 4;
        case 0x16:
            chdragonbrothers_setActorState(arg0, 22);
            return 4;
        default:
            return 3;
        }
    case 0x52:
        switch (arg0->unk70_10) {
        case 15:
            ml_vec3f_copy(focus, arg0->position);
            ml_translateAngleDist(focus, arg0->rotation[1], arg0->scale * 650.0f);
            _gcdialogcamera_setScaledView(D_80805620_chdragonbrothers, arg0->scale);
            _gcdialogcamera_setFocusPosition(focus);
            return 1;
        case 19:
            ml_vec3f_copy(deathFocus, arg0->position);
            ml_translateAngleDist(deathFocus, arg0->rotation[1], arg0->scale * 600.0f);
            _gcdialogcamera_setScaledView(D_80805630_chdragonbrothers, arg0->scale);
            _gcdialogcamera_setFocusPosition(deathFocus);
            return 1;
        default:
            _gcdialogcamera_setScaledView(D_80805640_chdragonbrothers, arg0->scale);
            break;
        }
        break;
    }
    return 1;
}

int chdragonbrothers_isPlayerReady(Actor *arg0) {
    return activePlayer_isStable() && activePlayer_canPerformAction(-1, 0);
}

void chdragonbrothers_actor377_update(Actor *arg0) {
    f32 delta = time_getDelta();
    DragonBrothers *mem = actor_getAdditionalMem(arg0, 0);
    f32 coords[3];
    f32 offset[3];
    f32 soundPosition[3];
    s32 hits;
    s32 pad;
    f32 loopPosition[3];
    f32 impactPosition[3];

    if ((s32) arg0->unk70_10 >= 5 && !mem->unk63) {
        character_getCoords(mem->unk20, coords);
        ml_getYawFromVector(coords, &mem->unk18);
        arg0->actorDataf[0] = arg0->actorDataf[2];
        arg0->actorDataf[2] = mem->unk18;
        if (mem->unk61) {
            if (activePlayer_includedInTransformMask(0x10000)) {
                if (mem->unk62) {
                    mem->unk62 = 0;
                    chdragonbrothers_stopCamera(arg0);
                }
            } else if (!mem->unk62) {
                mem->unk62 = 1;
                chdragonbrothers_initCameraTarget(arg0);
            }
        }
        switch (arg0->unk70_10) {
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 16:
        case 17:
        case 18:
            if (coords[1] < -200.0f || (coords[1] < -10.0f && ml_vec2f_magnitude_sq(coords) > 10824100.0f)) {
                if (mem->unk61) {
                    mem->unk61 = 0;
                    chdragonbrothers_stopCamera(arg0);
                    chdragonbrothers_updateCameraTarget(arg0, 0);
                }
            } else if (!mem->unk61) {
                mem->unk61 = 1;
                chdragonbrothers_initCameraTarget(arg0);
            }
            break;
        }
    }
    if (arg0->unk70_10 == 23) {
        ml_getHorizontalOffsetByYaw(offset, arg0->rotation[1], 1000.0f * delta);
        offset[1] = 800.0f * delta;
        ml_vec3f_add(arg0->position, offset);
    } else {
        ml_vec3f_getVecFromYaw(arg0->position, arg0->rotation[1], 250.0f);
        arg0->position[1] = -200.0f;
    }
    if (arg0->unk7A_8) {
        if (mem->unk5C == 2 && !flag_getValue(FLAG_406_UNK)) {
            chdragonbrothers_setControlState(mem, 1, arg0->position);
            mem->unk5C = 10;
            func_800C067C(0x129E);
        }
    } else if (mem->unk5C == 3 && !flag_getValue(FLAG_407_UNK)) {
        chdragonbrothers_setControlState(mem, 1, arg0->position);
        mem->unk5C = 10;
        func_800C067C(0x129F);
    }
    switch (arg0->unk70_10) {
    case 3:
        switch (mem->unk10) {
        case 4:
            if (player_isCachedInCylinder(D_80805650_chdragonbrothers, 0x8FC, 10, -10) && activePlayer_canPerformAction(1, 0)) {
                chdragonbrothers_setState(arg0, 5);
            }
            break;
        case 5:
            if (mem->unk58 == 2) {
                chdragonbrothers_setState(arg0, 0);
                chdragonbrothers_setActorState(arg0, 5);
            }
            break;
        }
        break;
    case 4:
        if (mem->unk10 == 4 && player_isCachedInCylinder(D_8080565C_chdragonbrothers, 0x8FC, 10, -10) && activePlayer_canPerformAction(1, 0)) {
            mem->unk58 = 3;
            chdragonbrothers_setState(arg0, 1);
            chdragonbrothers_setActorState(arg0, 6);
        }
        break;
    case 5:
        if (actor_isAnimStopped(arg0)) {
            chdragonbrothers_setState(arg0, 1);
            chdragonbrothers_setActorState(arg0, 6);
        }
        chdragonbrothers_updateFollowYaw(arg0, 0);
        break;
    case 6:
        if (actor_findReachedAnimTime(arg0, D_80805668_chdragonbrothers)) {
            if (arg0->unk7C_12) {
                _subaddieskeleton_tryGetReferencePosition(arg0->marker, 4, soundPosition);
            } else {
                ml_vec3f_copy(soundPosition, arg0->position);
            }
            _subaddieaudioquick_playSound(arg0, soundPosition, D_808053C8_chdragonbrothers);
        }
        break;
    case 7:
        if (ml_absBalancedNormalizeAngle_diff_f(arg0->rotation[1], mem->unk18) < 10.0f) {
            chdragonbrothers_startCollision(arg0);
        }
        chdragonbrothers_updateFollowYaw(arg0, 0);
        break;
    case 8:
        chdragonbrothers_updateFollowYaw(arg0, 0);
        if (actor_isAnimAt(arg0, 0.1f)) {
            _subaddieaudioquick_playSound(arg0, arg0->position, D_808053E0_chdragonbrothers);
        } else if (actor_isAnimAt(arg0, 0.25f)) {
            func_80108B04(arg0, 0);
        } else if (actor_isAnimStopped(arg0)) {
            if (arg0->unk79_4 > 0) {
                chdragonbrothers_setActorState(arg0, 9);
            } else if (mem->unk5D && mem->unk5E == 3 && mem->unk61) {
                chdragonbrothers_updateHitState(arg0);
            } else {
                chdragonbrothers_setActorState(arg0, 10);
            }
        }
        break;
    case 9:
        if (arg0->unk58 > 0.0f) {
            arg0->unk58 -= time_getDelta();
        } else if (mem->unk61 && !mem->unk63) {
            chdragonbrothers_setActorState(arg0, 8);
        }
        chdragonbrothers_updateFollowYaw(arg0, 0);
        break;
    case 10:
        if (arg0->unk58 > 0.0f) {
            arg0->unk58 -= time_getDelta();
        } else if (mem->unk61 && !mem->unk63) {
            chdragonbrothers_startCollision(arg0);
        }
        chdragonbrothers_updateFollowYaw(arg0, 0);
        break;
    case 11:
    case 12:
        if (actor_isAnimStopped(arg0)) {
            if (mem->unk10 == 12) {
                chdragonbrothers_setState(arg0, 13);
            }
            chdragonbrothers_setActorState(arg0, 13);
        }
        if (mem->unk10 == 0 && arg0->unk58 > 0.0f) {
            arg0->unk58 -= delta;
        }
        chdragonbrothers_updateFollowYaw(arg0, 0);
        break;
    case 13:
        chdragonbrothers_updateFollowYaw(arg0, 0);
        if (mem->unk10 == 0) {
            hits = arg0->unk64_19 ? 3 : 2;
            if ((arg0->unk6C_0 >= hits || mem->unk14 >= hits) && (chdragonbrothers_isPlayerReady(arg0) || flag_getValue(arg0->unk7A_8 ? FLAG_404_UNK : FLAG_405_UNK))) {
                chdragonbrothers_updateHitState(arg0);
            } else if (arg0->unk58 > 0.0f) {
                arg0->unk58 -= delta;
            } else if (mem->unk60 > 0) {
                chdragonbrothers_setGroupState(arg0, 0);
            } else if (chdragonbrothers_isPlayerReady(arg0) || flag_getValue(arg0->unk7A_8 ? FLAG_404_UNK : FLAG_405_UNK)) {
                chdragonbrothers_updateHitState(arg0);
            }
        }
        break;
    case 14:
        if (actor_isAnimStopped(arg0)) {
            if (!flag_getAndSetValue(arg0->unk7A_8 ? FLAG_404_UNK : FLAG_405_UNK, TRUE)) {
                chdragonbrothers_setActorState(arg0, 15);
                chdragonbrothers_setState(arg0, 6);
            } else {
                chdragonbrothers_setActorState(arg0, 16);
            }
        }
        chdragonbrothers_updateYawTwice(arg0);
        break;
    case 15:
        chdragonbrothers_updateYawTwice(arg0);
        break;
    case 16:
        if (actor_isAnimStopped(arg0)) {
            chdragonbrothers_setActorState(arg0, 17);
        }
        chdragonbrothers_updateYawTwice(arg0);
        break;
    case 17:
        ml_vec3f_getVecFromYaw(loopPosition, arg0->rotation[1], 2300.0f);
        _subaddieaudioloop_update(arg0, loopPosition, 1, D_80805678_chdragonbrothers);
        arg0->unk58 += delta;
        arg0->unk54 = mem->unk18;
        switch (mem->unk10) {
        case 14:
            arg0->actorDataf[3] = ml_map_f(arg0->unk58, 0.0f, arg0->unk64_19 ? 0.6499939f : 1.2999878f, 0.0f, arg0->actorDataf[7]);
            if (arg0->unk58 > (arg0->unk64_19 ? 1.0f : 1.5f) && ml_balancedNormalizeAngle_diff_f(arg0->rotation[1], arg0->unk54) <= 0.0f) {
                chdragonbrothers_setState(arg0, 15);
            }
            break;
        case 15:
            arg0->actorDataf[3] = ml_map_f(arg0->unk58, 0.0f, arg0->unk64_19 ? 0.44999695f : 0.84999084f, arg0->actorDataf[7], 0.0f);
            if (arg0->unk58 > (arg0->unk64_19 ? 0.44999695f : 0.84999084f)) {
                chdragonbrothers_setState(arg0, 16);
            }
            break;
        case 16:
            arg0->actorDataf[3] = ml_map_f(arg0->unk58, 0.0f, arg0->unk64_19 ? 0.6499939f : 1.2999878f, 0.0f, -arg0->actorDataf[7]);
            if (arg0->unk58 > (arg0->unk64_19 ? 1.0f : 1.5f) && ml_balancedNormalizeAngle_diff_f(arg0->rotation[1], arg0->unk54) >= 0.0f) {
                chdragonbrothers_setState(arg0, 17);
            }
            break;
        case 17:
            arg0->actorDataf[3] = ml_map_f(arg0->unk58, 0.0f, arg0->unk64_19 ? 0.44999695f : 0.84999084f, -arg0->actorDataf[7], 0.0f);
            if (arg0->unk58 > (arg0->unk64_19 ? 0.44999695f : 0.84999084f)) {
                chdragonbrothers_setState(arg0, 14);
            }
            break;
        }
        arg0->rotation[1] -= arg0->actorDataf[3] * delta;
        if (mem->unk5B > (arg0->unk64_19 ? 4 : 2) || mem->unk63) {
            chdragonbrothers_setState(arg0, 0);
            chdragonbrothers_setActorState(arg0, 18);
        }
        break;
    case 18:
        chdragonbrothers_updateFollowYaw(arg0, 0);
        if (actor_isAnimAt(arg0, 0.999f)) {
            chdragonbrothers_setActorState(arg0, 7);
            chdragonbrothers_setGroupState(arg0, 1);
        }
        break;
    case 19:
        chdragonbrothers_spawnParticles(arg0);
        chdragonbrothers_updateYawTwice(arg0);
        switch (mem->unk10) {
        case 10:
            if (actor_isAnimAt(arg0, 0.92f)) {
                ml_vec3f_getVecFromYaw(impactPosition, arg0->rotation[1], 3100.0f);
                func_800E1610(2, 150.0f, 0.85f, impactPosition);
                _subaddieaudioquick_playSound(arg0, impactPosition, D_80805410_chdragonbrothers);
            } else if (actor_isAnimStopped(arg0)) {
                chdragonbrothers_setState(arg0, 3);
            }
            break;
        case 3:
            if (arg0->unk58 > 0.0f) {
                arg0->unk58 -= time_getDelta();
            } else {
                chdragonbrothers_setActorState(arg0, 20);
            }
            break;
        }
        break;
    case 20:
        if (actor_isAnimStopped(arg0)) {
            chdragonbrothers_setActorState(arg0, 21);
        }
        break;
    case 22:
        if (actor_findReachedAnimTime(arg0, D_80805694_chdragonbrothers)) {
            _subaddieaudioquick_playSound(arg0, arg0->position, D_80805424_chdragonbrothers);
        }
        if (actor_isAnimStopped(arg0)) {
            chdragonbrothers_setActorState(arg0, 23);
            chdragonbrothers_switchCamera(arg0, 0x1A, 0x420, 0);
        }
        break;
    case 23:
        _subaddieaudioquick_playAtAnimTime(arg0, arg0->position, D_80805424_chdragonbrothers, 0.1f);
        switch (mem->unk10) {
        case 7:
            break;
        case 8:
            if (mem->unk58 == 0) {
                chdragonbrothers_setState(arg0, 9);
            }
            break;
        case 9:
            chdragonbrothers_setActorState(arg0, 2);
            chdragonbrothers_setState(arg0, 0);
            break;
        }
        break;
    }
    if (!mem->unk5A) {
        _suexpression_reset(actor_getAdditionalMem(arg0, 1));
    }
    _suexpression_update(actor_getAdditionalMem(arg0, 1), arg0->marker, 0);
    chdragonbrothers_updateFollowPosition(arg0);
    if (mem->unk59 == 1) {
        hud_setItemValue(arg0->unk7A_8 ? 0xF9 : 0xFA, mem->unkC, 0);
    }
}

void chdragonbrothers_actor377_draw(Actor *arg0, s32 arg1) {
    if (arg0->unk64_20) {
        modelRender_setAppendageVisibility(3, 1);
        modelRender_setAppendageVisibility(4, 1);
        modelRender_setAppendageVisibility(5, 1);
    } else {
        modelRender_setAppendageVisibility(3, 0);
        modelRender_setAppendageVisibility(4, 0);
        modelRender_setAppendageVisibility(5, 0);
    }
    func_80101870(arg0, arg1);
}

ActorData* chdragonbrothers_actor377_getActorData()
{
    return &D_808056A8_chdragonbrothers;
}

void chdragonbrothers_actor378_init(Actor *arg0) {
    s32 pad;

    arg0->unk74_7 = (s32) arg0->unk74_7 - 0x32;
    ml_vec3f_copy(arg0->actorDataf, arg0->position);
    arg0->position[1] = arg0->actorDataf[1] - 310.0f;
    if (map_getCurrent() == 0x12B) {
        arg0->unk7A_8 = 0;
    } else {
        arg0->unk7A_8 = 1;
    }
    if ((arg0->unk7A_8 && flag_getValue(FLAG_1D5_PROGRESS_CHILLY_WILLY_DEFEATED)) || (!arg0->unk7A_8 && flag_getValue(FLAG_1D6_PROGRESS_CHILLI_BILLI_DEFEATED))) {
        actor_mark_delete(arg0);
        return;
    }
    arg0->unk3C = _subaddiefind_findActorByPropId(0x377, 0)->marker;
    ml_getHorizontalOffsetByYaw(arg0->position, (s32) arg0->unk74_7 * 0x5A, 2700.0f);
    arg0->rotation[1] = (s32) arg0->unk74_7 * 0x5A;
}

void chdragonbrothers_actor378_free(s32 arg0) 
{
}

void chdragonbrothers_updateActorState(Actor *arg0, s32 arg1) {
    if (arg0->unk70_10 == 4) {
        actor_disableCollision(arg0);
    }
    func_80102424(arg0, arg1);
    switch (arg0->unk70_10) {
    case 2:
        arg0->actorDataf[3] = 200.0f;
        break;
    case 4:
        actor_enableCollision(arg0);
        break;
    case 5:
        arg0->unk58 = 0.0f;
        break;
    case 8:
        arg0->actorDataf[3] = 400.0f;
        break;
    case 9:
        arg0->actorDataf[3] = 400.0f;
        break;
    }
}

void chdragonbrothers_updateChildState(Actor *arg0, s32 arg1) {
    Actor *parent = actorList_getFromMarker(arg0->unk3C);
    DragonBrothers *mem = actor_getAdditionalMem(parent, 0);

    if (parent) {}
    if (mem->unk4[arg0->unk74_7] + mem->unk8[arg0->unk74_7] < 3) {
        switch (arg0->unk70_10) {
        case 4:
        case 5:
            if (func_808003F8_chdragonbrothers(parent)) {
                _subaddieaudioquick_playSound(arg0, arg0->position, D_8080543C_chdragonbrothers);
                arg0->unk79_4 = arg1 - 0x26B;
                mem->unk5C = arg0->unk79_4;
                chdragonbrothers_updateActorState(arg0, 5);
                mem->unk8[arg0->unk74_7]++;
            }
            break;
        }
    }
}

void chdragonbrothers_actor378_update(Actor *arg0) {
    f32 delta = time_getDelta();
    Actor *parent = actorList_getFromMarker(arg0->unk3C);
    DragonBrothers *mem = actor_getAdditionalMem(parent, 0);

    if (arg0->position[1] <= arg0->actorDataf[1] - 450.0f) {
        arg0->unk64_16 = FALSE;
    } else {
        arg0->unk64_16 = TRUE;
    }
    if (arg0->position[1] <= arg0->actorDataf[1] - 310.0f) {
        arg0->unk64_20 = FALSE;
    } else {
        arg0->unk64_20 = TRUE;
    }
    switch (arg0->unk70_10) {
    case 1:
        switch (mem->unk0[arg0->unk74_7]) {
        case 0:
            break;
        case 2:
            chdragonbrothers_updateActorState(arg0, 9);
            break;
        case 1:
            chdragonbrothers_updateActorState(arg0, 2);
            break;
        }
        break;
    case 2:
        if (arg0->position[1] < arg0->actorDataf[1]) {
            arg0->position[1] += arg0->actorDataf[3] * delta;
            if (arg0->position[1] > arg0->actorDataf[1] - 40.0f) {
                arg0->actorDataf[3] *= 1.0f - 3.5f * delta;
            }
            _subaddieaudioloop_update(arg0, arg0->position, 1, D_808053A0_chdragonbrothers);
        } else {
            chdragonbrothers_updateActorState(arg0, 3);
        }
        break;
    case 3:
        if (actor_isAnimStopped(arg0)) {
            chdragonbrothers_updateActorState(arg0, 4);
        }
        break;
    case 4:
        switch (mem->unk0[arg0->unk74_7]) {
        case 2:
            chdragonbrothers_updateActorState(arg0, 9);
            break;
        case 0:
            chdragonbrothers_updateActorState(arg0, 6);
            break;
        }
        break;
    case 5:
        if (actor_isAnimAt(arg0, 0.5f) && arg0->unk7C_12) {
            func_80108B04(arg0, arg0->unk79_4);
        }
        if (actor_isAnimStopped(arg0)) {
            if (arg0->unk58 > 0.0f) {
                arg0->unk58 -= time_getDelta();
            } else {
                chdragonbrothers_updateActorState(arg0, 4);
            }
        }
        break;
    case 6:
    case 7:
        if (actor_isAnimStopped(arg0)) {
            switch (mem->unk0[arg0->unk74_7]) {
            case 2:
                chdragonbrothers_updateActorState(arg0, 9);
                break;
            case 0:
                chdragonbrothers_updateActorState(arg0, 8);
                break;
            }
        }
        break;
    case 8:
        if (arg0->position[1] > arg0->actorDataf[1] - 310.0f) {
            arg0->position[1] -= arg0->actorDataf[3] * delta;
            if (arg0->position[1] > arg0->actorDataf[1] - 75.0f) {
                arg0->actorDataf[3] *= 1.0f + 1.5f * delta;
            }
            if (arg0->position[1] < arg0->actorDataf[1] - 310.0f) {
                arg0->position[1] = arg0->actorDataf[1] - 310.0f;
            }
            _subaddieaudioloop_update(arg0, arg0->position, 1, D_808053A0_chdragonbrothers);
        }
        switch (mem->unk0[arg0->unk74_7]) {
        case 2:
            chdragonbrothers_updateActorState(arg0, 9);
            break;
        case 1:
            chdragonbrothers_updateActorState(arg0, 2);
            break;
        }
        break;
    case 9:
        if (arg0->position[1] > arg0->actorDataf[1] - 450.0f) {
            arg0->position[1] -= arg0->actorDataf[3] * delta;
            if (arg0->position[1] > arg0->actorDataf[1] - 450.0f - 150.0f) {
                arg0->actorDataf[3] *= 1.0f + 1.5f * delta;
            }
            if (arg0->position[1] < arg0->actorDataf[1] - 450.0f) {
                arg0->position[1] = arg0->actorDataf[1] - 450.0f;
            }
            _subaddieaudioloop_update(arg0, arg0->position, 1, D_808053A0_chdragonbrothers);
        }
        switch (mem->unk0[arg0->unk74_7]) {
        case 1:
            chdragonbrothers_updateActorState(arg0, 2);
            break;
        case 0:
            chdragonbrothers_updateActorState(arg0, 6);
            break;
        }
        break;
    }
}

s32 chdragonbrothers_actor378_eventHandler(Actor *arg0, s32 arg1, s32 arg2) {
    Actor *egg;
    Vec3f offset;
    ActorMarker *marker;

    switch (arg1) {
    case 0x3D:
        offset = D_80805740_chdragonbrothers;
        ml_vec3f_rotate_yaw(offset.f, offset.f, arg0->rotation[1]);
        egg = actor_spawnChild(0x37A, &arg0);
        egg->rotation[0] = 153.5f;
        egg->unk50 = 63.5f;
        egg->unk79_4 = arg0->unk79_4;
        egg->unk74_7 = arg0->unk74_7;
        ml_vec3f_sum(egg->position, arg0->position, offset.f);
        break;
    case EVENT_3E_ACTOR_TOUCHED:
        marker = *(ActorMarker **)&arg2;
        if (_sueggmisc_isEggActor(marker)) {
            event_sendToActorByMarker(marker, 0x2C, 0);
            chdragonbrothers_updateChildState(arg0, marker->unk24_22);
            return 1;
        }
        break;
    default:
        return 0;
    }
    return 1;
}

void chdragonbrothers_actor378_draw(Actor *arg0, s32 arg1) {
    modelRender_setAppendageVisibility(1, arg0->unk64_20);
    func_80101870(arg0, arg1);
}

ActorData* chdragonbrothers_actor378_getActorData()
{
    return &D_8080574C_chdragonbrothers;
}

void chdragonbrothers_actor379_init(Actor *arg0) {
    DragonBrothers *mem;
    Actor *parent;
    f32 sp2C[3];

    parent = actorList_getFromMarker(arg0->unk3C);
    mem = actor_getAdditionalMem(parent, 0);
    arg0->unk74_7 = (s32)arg0->unk74_7 - 0x32;
    character_getCoords(mem->unk20, sp2C);
    sp2C[1] += 30.0f;
    arg0->rotation[0] = ml_getPitchBetween(arg0->position, sp2C);
    ml_getOffsetFromRotation(&arg0->actorDataf[4], arg0->rotation, arg0->unk64_19 ? 6000.0f : 4000.0f);
    if (map_getCurrent() == 0x12B) {
        arg0->unk7A_8 = FALSE;
    } else {
        arg0->unk7A_8 = TRUE;
    }
    if (arg0->unk7A_8) {
        actor_setModelKeepAnimCtrl(arg0, 0x814, arg0->marker->unk16);
    }
    arg0->actorDataf[0] = rand_fBounded(50.0f, 100.0f);
    arg0->actorDataf[1] = rand_fBounded(5.0f, 10.0f);
    arg0->actorDataf[2] = rand_fBounded(5.0f, 10.0f);
}

void chdragonbrothers_actor379_free(s32 arg0) 
{
}
void chdragonbrothers_actor379_update(Actor *arg0) {
    f32 delta = time_getDelta();
    s32 hit;
    f32 movement[3];
    f32 position[3];
    f32 normal[3];

    arg0->unk58 += delta;
    if (arg0->unk70_10 == 1) {
        ml_getScaledVec3f(movement, &arg0->actorDataf[4], delta);
        ml_vec3f_sum(position, arg0->position, movement);
        hit = collision_findLineHit(arg0->position, position, normal, 0x20020);
        ml_vec3f_copy(arg0->position, position);
        do {
            if (hit) {
                _chexploder_queueAtPosition(arg0, position, 8);
                func_800E1610(2, 100.0f, 0.85f, position);
                if (arg0->unk7A_8) {
                    _subaddieaudioquick_playSound(arg0, NULL, D_80805794_chdragonbrothers);
                } else {
                    _subaddieaudioquick_playSound(arg0, arg0->position, D_80805448_chdragonbrothers);
                }
            } else if (arg0->position[1] < -400.0f) {
                _subaddiefade_startFadeOut(arg0);
            }
        } while (0);
        ml_getScaledVec3f(position, &arg0->actorDataf[0], delta);
        ml_vec3f_add(arg0->rotation, &arg0->actorDataf[0]);
        if (arg0->unk58 > 0.25f) {
            if (!arg0->unk7A_8) {
                particleEmitter_spawnFromCommands(arg0->position, NULL, arg0->scale, 1, D_808057A8_chdragonbrothers);
                if (!arg0->unk64_20 && arg0->unk58 > 0.3f) {
                    _subaddieaudioquick_playSound(arg0, arg0->position, D_80805460_chdragonbrothers);
                    arg0->unk64_20 = TRUE;
                }
            } else {
                particleEmitter_spawnFromCommands(arg0->position, NULL, arg0->scale, 1, D_808057E0_chdragonbrothers);
                particleEmitter_spawnFromCommands(arg0->position, NULL, arg0->scale, 2, D_80805810_chdragonbrothers);
                if (!arg0->unk64_20 && arg0->unk58 > 0.3f) {
                    _subaddieaudioquick_playSound(arg0, arg0->position, D_80805474_chdragonbrothers);
                    arg0->unk64_20 = TRUE;
                }
            }
        }
    }
}

void chdragonbrothers_actor379_draw(Actor *arg0, s32 arg1) {
    modelRender_setAppendageVisibility(1, 1);
    func_80101870(arg0, arg1);
}

s32 chdragonbrothers_actor379_eventHandler(Actor *arg0, s32 arg1, s32 arg2) {
    Actor *exploder;

    switch (arg1) {
    case 0xF:
    case 0x90:
        exploder = actorList_getFromMarker(event_getPointerArg());
        _chexploder_setAppendageVisibility(exploder, 1, 2);
        _chexploder_setImpactSoundPreset(exploder, 6);
        if (arg0->unk7A_8) {
            _chexploder_setParticleEffect(exploder, 2, 1.0f);
        } else {
            _chexploder_setParticleEffect(exploder, 4, 1.0f);
        }
        if (arg0->unk7A_8) {
            particleEmitter_spawnFromCommands(arg0->position, arg0->position, arg0->scale, 6, D_80805840_chdragonbrothers);
        } else {
            particleEmitter_spawnFromCommands(arg0->position, arg0->position, arg0->scale, 6, D_80805870_chdragonbrothers);
        }
        break;
    case EVENT_3E_ACTOR_TOUCHED:
        if ((*(ActorMarker **)&arg2)->unk24_22 == 0) {
            character_checkInterrupt(character_getActiveIndex(), 0x51);
        }
        break;
    default:
        return 0;
    }
    return 1;
}

ActorData* chdragonbrothers_actor379_getActorData()
{
    return &D_808058A8_chdragonbrothers;
}

void chdragonbrothers_actor37A_init(Actor *arg0) {
    Actor *sp2C;
    DragonBrothersEgg *sp28 = actor_getAdditionalMem(arg0, 0);
    DragonBrothers *sp24;

    ml_getOffsetFromRotation(&arg0->actorDataf[4], arg0->rotation, 2500.0f);
    arg0->unk58 = 0.5f;
    actor_enableCollision(arg0);
    arg0->marker->unk28_10 = 1;
    sp2C = _subaddiefind_findActorByPropId(0x377, 0);
    sp24 = actor_getAdditionalMem(sp2C, 0);
    arg0->unk3C = sp2C->marker;
    if (map_getCurrent() == 0x12B) {
        arg0->unk7A_8 = 0;
    } else {
        arg0->unk7A_8 = 1;
    }
    arg0->marker->unk14 = D_808058F0_chdragonbrothers[arg0->unk79_4];
    arg0->actorDataf[0] = rand_fBounded(50.0f, 100.0f);
    arg0->actorDataf[1] = rand_fBounded(5.0f, 10.0f);
    arg0->actorDataf[2] = rand_fBounded(5.0f, 10.0f);
    sp28->unk4 = 0.0f;
    sp28->unkC = image_getFrameCount(actorMarker_getImage(arg0->marker));
    arg0->unk64_20 = 1;
    arg0->scale = 1.5f;
    sp24->unk60++;
}

void chdragonbrothers_updateEggFrame(Actor *arg0) {
    DragonBrothersEgg *mem = actor_getAdditionalMem(arg0, 0);

    mem->unk4 = ml_remainder_f(time_getDelta() * 30.0f + mem->unk4, mem->unkC);
    ((DragonBrothersSprite *)arg0->marker->unk0)->unkA_3 = (s32) mem->unk4 % mem->unkC;
}

void chdragonbrothers_spawnEggEffects(Actor *arg0) {
    DragonBrothersEgg *mem = actor_getAdditionalMem(arg0, 0);
    f32 position[3];
    f32 interval;
    s16 *effect;
    f32 velocity[3];

    mem->unk10 -= time_getDelta();
    interval = ml_map_f(mem->unk8, 0.0f, 2.0f, 0.0333f, 0.1f);
    while (mem->unk10 <= 0) {
        mem->unk10 += interval;
        effect = NULL;
        ml_vec3f_copy(position, arg0->position);
        switch (arg0->unk79_4) {
        case 1:
        case 3:
        case 5:
            if (rand_f() < 0.5f) {
                effect = _fxegg_spawnWeatherBlueSparkle(position, arg0->scale);
            } else {
                effect = _fxegg_spawnBlueSparkle(position, arg0->scale);
            }
            break;
        case 7:
            ml_getScaledVec3f(velocity, &arg0->actorDataf[4], 0.5f);
            effect = _fxegg_spawnGoldSparkle(arg0->position, arg0->scale, velocity);
            break;
        case 4:
            effect = _fxegg_spawnSmoke(arg0->position, &arg0->actorDataf[4], arg0->scale);
            break;
        }
        if (effect != NULL) {
            particleEmitter_setFlags(effect, 0x200);
        }
    }
    if (arg0->unk79_4 == 2 && !main_getFrameCountBits(1)) {
        _fxegg_spawnFire(arg0->position, arg0->scale);
    }
}

void chdragonbrothers_actor37A_free(s32 arg0) 
{
}

s32 chdragonbrothers_checkHit(Actor *arg0) {
    f32 sp44[3];
    f32 sp38[3];
    Actor *sp34;
    DragonBrothers *sp30;

    if (_subaddiecustomhits_testModelHit(arg0->unk3C, arg0->position, 90.0f, sp44, 0)) {
        sp34 = actorList_getFromMarker(arg0->unk3C);
        sp30 = actor_getAdditionalMem(sp34, 0);
        ml_vec3f_sum(sp38, arg0->position, &arg0->actorDataf[4]);
        chdragonbrothers_spawnImpactEffects(arg0);
        arg0->unk64_20 = 0;
        sp30->unk60--;
        _subaddieaudioquick_playSound(arg0, arg0->position, D_80805900_chdragonbrothers);
        actor_mark_delete(arg0);
        switch (sp34->unk70_10) {
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
            event_sendToActorByMarker(arg0->unk3C, 0x54, arg0->marker);
            return 1;
        }
        if (sp30->unk8[arg0->unk74_7] > 0) {
            sp30->unk8[arg0->unk74_7]--;
        }
        return 1;
    }
    return 0;
}

void chdragonbrothers_spawnImpactEffects(Actor *arg0) {
    switch (arg0->unk79_4) {
    case 4:
        func_800BABB8(0, arg0->position, NULL, arg0->scale, D_80805918_chdragonbrothers);
        func_800BABB8(0, arg0->position, NULL, arg0->scale, D_80805960_chdragonbrothers);
        func_800BABB8(0, arg0->position, NULL, arg0->scale, D_808059A8_chdragonbrothers);
        sfxsource_playPooled(6, -1, arg0->position, D_808059D8_chdragonbrothers);
        break;
    default:
        _fxegg_spawnConfigured(arg0->unk79_4, arg0->position, arg0->scale);
        break;
    }
}

void chdragonbrothers_actor37A_update(Actor *arg0) {
    DragonBrothersEgg *mem = actor_getAdditionalMem(arg0, 0);
    f32 delta = time_getDelta();
    Actor *parent;
    f32 movement[3];
    f32 position[3];
    f32 normal[3];
    DragonBrothers *parentMem;
    s32 pad;

    mem->unk8 += delta;
    if (arg0->unk70_10 == 1) {
        if (arg0->unk58 > 0.0f || !chdragonbrothers_checkHit(arg0)) {
            ml_vec3f_copy(&arg0->actorDataf[0], arg0->position);
            ml_getScaledVec3f(movement, &arg0->actorDataf[4], delta);
            ml_vec3f_sum(position, arg0->position, movement);
            arg0->actorDataf[5] -= 25.0f;
            if (arg0->unk58 > 0.0f) {
                arg0->unk58 -= delta;
            } else if (collision_findLineHit(arg0->position, position, normal, 0x20020)) {
                chdragonbrothers_spawnImpactEffects(arg0);
                actor_mark_delete(arg0);
            }
            ml_vec3f_copy(arg0->position, position);
            ml_getScaledVec3f(position, &arg0->actorDataf[0], delta);
            ml_vec3f_add(arg0->rotation, &arg0->actorDataf[0]);
            chdragonbrothers_updateEggFrame(arg0);
            chdragonbrothers_spawnEggEffects(arg0);
            if (arg0->unk79_4 == 2) {
                _subaddieaudioloop_update(arg0, arg0->position, 1, D_808059EC_chdragonbrothers);
            }
            if (arg0->position[1] < -1000.0f) {
                parent = actorList_getFromMarker(arg0->unk3C);
                parentMem = actor_getAdditionalMem(parent, 0);
                arg0->unk64_20 = FALSE;
                parentMem->unk60--;
                _subaddiefade_startFadeOut(arg0);
            }
        }
    }
}

s32 chdragonbrothers_actor37A_eventHandler(s32 arg0, s32 arg1, s32 arg2) {
    if (arg1 != 0xF) {
        return 0;
    }
    return 1;
}

void chdragonbrothers_actor37A_draw(Actor *arg0, s32 arg1) {
    draw_setDistanceCheck(1);
    _subaddiedraw25d_draw(arg0, arg1);
}

ActorData* chdragonbrothers_actor37A_getActorData()
{
    return &D_80805A08_chdragonbrothers;
}

void chdragonbrothers_actor37B_init(Actor *arg0) {
    ml_vec3f_assign_value(arg0->position, 0.0f, -500.0f, 3150.0f);
    arg0->rotation[2] = 180.0f;
    arg0->scale = 1.68f;
    if (map_getCurrent() == 0x12B) {
        arg0->unk7A_8 = 0;
    } else {
        arg0->unk7A_8 = 1;
    }
    if ((arg0->unk7A_8 && !flag_getValue(FLAG_1D5_PROGRESS_CHILLY_WILLY_DEFEATED)) || (!arg0->unk7A_8 && !flag_getValue(FLAG_1D6_PROGRESS_CHILLI_BILLI_DEFEATED))) {
        arg0->unk3C = _subaddiefind_findActorByPropId(0x377, 0)->marker;
        func_80103110(arg0, 1);
    }
}

void chdragonbrothers_actor37B_free(s32 arg0) 
{
}

void chdragonbrothers_setAnimationState(Actor *arg0, u32 arg1) {
    void *unused = &arg0;

    switch (arg0->unk70_10) {
        case 1:
            break;
        case 2:
        case 4:
            _subaddieaudioquick_playSound(arg0, D_80805A50_chdragonbrothers, D_80805488_chdragonbrothers);
            break;
    }
    func_80101FDC(arg0, arg1);
}

void chdragonbrothers_actor37B_update(Actor *arg0) {
    Actor *other;
    DragonBrothers *mem;
    f32 delta = time_getDelta();

    if (arg0->unk3C != NULL) {
        other = actorList_getFromMarker(arg0->unk3C);
        mem = (DragonBrothers *)actor_getAdditionalMem(other, 0);
        switch ((s32) arg0->unk70_10) {
            case 1:
                if (mem->unk58 == 1) {
                    chdragonbrothers_setAnimationState(arg0, 2);
                }
                break;
            case 2:
                if (arg0->position[1] > -500.0f) {
                    arg0->position[1] -= 150.0f * delta;
                    _subaddieaudioloop_update(arg0, D_80805A50_chdragonbrothers, 1, D_808053A0_chdragonbrothers);
                } else {
                    chdragonbrothers_setAnimationState(arg0, 3);
                    mem->unk58 = 0;
                }
                break;
            case 3:
                if (mem->unk58 == 3) {
                    chdragonbrothers_setAnimationState(arg0, 4);
                }
                break;
            case 4:
                if (arg0->position[1] < -200.0f) {
                    arg0->position[1] += 150.0f * delta;
                    _subaddieaudioloop_update(arg0, D_80805A50_chdragonbrothers, 1, D_808053A0_chdragonbrothers);
                } else {
                    chdragonbrothers_setAnimationState(arg0, 1);
                    mem->unk58 = 2;
                }
                break;
        }
    }
}

ActorData* chdragonbrothers_actor37B_getActorData()
{
    return &D_80805A5C_chdragonbrothers;
}
