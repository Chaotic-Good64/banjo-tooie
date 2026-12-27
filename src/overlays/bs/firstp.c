#define MERGE_OWN_func_800A8AF0
#include "bs/firstp.h"

void bsfirstp_updateKnockback();

void bsfirstp_updateWeaponSway(PlayerState* self);
void bsfirstp_setViewPoseEnabled(PlayerState*, s32);
s32 bsfirstp_isViewPoseEnabled(PlayerState*);
s32 func_80800900_bsfirstp(PlayerState*,f32);
void bsfirstp_poseViewModelBones(PlayerState*);
void bsfirstp_updateBodyPose(PlayerState*);

void bsfirstp_updateCameraClip(PlayerState*);
void bsfirstp_enterFirstPersonMode(PlayerState*);
void bsfirstp_setCursorMode(PlayerState*, s32);
void bsfirstp_centerCursor(PlayerState*);
void bsfirstp_updateCursorButton(PlayerState*);
void bsfirstp_updateCursorPosition(PlayerState *, s32);
void bsfirstp_updateAimAngles(PlayerState*);
void bsfirstp_setCursorAiming(PlayerState* arg0, s32 arg1);
s32 *bsfirstp_getViewParams();
void bsfirstp_setEggSelectionTimer(PlayerState*, f32);
s32 bsfirstp_hasEggAmmo(PlayerState*);
s32 bsfirstp_selectNextEgg(PlayerState*);
s32 bsfirstp_tryStartEggFire(PlayerState*, BanjoStateId*);
s32 bsfirstp_startFireCooldown(BsFirstP*);
void bsfirstp_startFireTimer(PlayerState*);
s32 bsfirstp_takeEggDamage(PlayerState*, s32, s32, s32, f32*);
f32 bsfirstp_getSpeedRatio(PlayerState*, f32);
void bsfirstp_setMoveFromInput(PlayerState*, f32);
void bsfirstp_activateFirstPerson(PlayerState*);
void bsfirstp_deactivateFirstPerson(PlayerState*);
s32 bsfirstp_isBayonetRequested(PlayerState*);
void bsfirstp_startBayonetRecoil(PlayerState*, s32);
BanjoStateId bsfirstp_getIdleNextState(PlayerState*);
void bsfirstp_updateIdleAnim();
void bsfirstp_initIdleAnim(PlayerState*);
void bsfirstp_updateControls(PlayerState*);
s32 bsfirstp_getGait(PlayerState*, s32);
f32 bsfirstp_getTurnSpeedRatio(PlayerState*);

void bsfirstp_initCamera(PlayerState*);


typedef struct {
    s16 anim_id;
    // s16 pad2;
    f32 duration;
} FirstPAnimInfo;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Struct_FirstP_C;

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    f32 minSpeed; // walking
    f32 maxSpeed;
    f32 unk30;
    f32 sideSpeed;
    f32 unk38;
    f32 unk3C;
    f32 unk40;
    f32 unk44;
    f32 unk48;
    f32 unk4C;
    f32 unk50;
    f32 maxPitch; // aiming up/down, copied to the same names in BsFirstP
    f32 minPitch;
    f32 maxPitchSpeed; // degrees per second
    f32 maxPitchSpeedCursor; // the same with the cursor at the edge of the screen
    f32 pitchStartTime; // seconds to reach the speed
    f32 pitchStartTimeCursor;
    f32 pitchStopTime; // seconds to stop
    f32 pitchStopTimeCursor;
    f32 maxTurnSpeed; // turning left/right
    f32 maxTurnSpeedCursor;
    f32 turnStartTime;
    f32 turnStartTimeCursor;
    f32 turnStopTime;
    f32 turnStopTimeCursor;
} FirstPParams;

typedef struct {
    s32 unk0;
    s32 unk4;
    f32 unk8;
    f32 unkC;
} Struct_FirstP_10;

f32 bsfirstp_getCameraZoom(PlayerState *);
f32 camera_getZoom(s32);
void bsfirstp_resetFirePhase(PlayerState *, s32);
void bsfirstp_end(PlayerState *);
void _bababykaz_stopClockworkMusic(PlayerState *);
void _bsbabykaz_spawnClockworkKazooie(PlayerState *);
void _bsbabykaz_configurePlayer(PlayerState *);
void bsfirstp_updateStickTurn(PlayerState *);
void bsfirstp_updateCursorEdgeTurn(PlayerState *);
void _baeggsetup_queueCharacterCallback(PlayerState *, void (*)(PlayerState *));
void _bsfirstp_fireEgg(PlayerState *);
void bsfirstp_playViewAnim(PlayerState *, enum asset_e, f32);
void bsfirstp_resetIdleViewPose(PlayerState *);
s32 player_isFirstPersonActive();
s32 func_8009239C(PlayerState *);
s32 player_isViewModelDrawEnabled(PlayerState *);
void player_drawViewModel(PlayerState *, GraphicsBuffers *);
void bacamctrl_enterFirstPerson(PlayerState *);
void camera_setClipPlanes(s32, f32, f32);
void func_800A34E4(PlayerState *, s32);
void _bainvisible_setAlpha(PlayerState *, s32, f32, f32, f32);
void bsfirstp_playNextIdleAnim(PlayerState *, s32);
void bsfirstp_getFireAnim(PlayerState *, FirstPAnimInfo **);
void bsfirstp_setAutoPitchMode(PlayerState *, s32);
void bsfirstp_playBaseIdleAnim(PlayerState *);
void bsfirstp_startViewAnimation(PlayerState *);
void bsfirstp_updateFloorTint(PlayerState *);
void bsfirstp_setGait(PlayerState *, s32);
void bsfirstp_playViewModelAnimFromOffset(PlayerState *, enum asset_e, f32, f32);
void character_startSwapState(s32, s32);
s32 _bababykaz_getPlayerIndex(PlayerState *);
void bsfirstp_checkInterrupt(PlayerState *);
Struct_FirstP_10 *bsfirstp_getEggFireParams(s32);
void bsfirstp_setModelTintAlpha(PlayerState *, u8);
void bsfirstp_setModelTint(PlayerState *, s16 *, u8);
void bsfirstp_getFloorTint(PlayerState *, s16 *);
void bsfirstp_updateAutoPitch(PlayerState *);
void player_setCharacterMaxHealth(PlayerState *, s32);
void player_setCurrentHealth(PlayerState *, s32);
void bacamctrl_exitFirstPerson(PlayerState *);
void func_8010FD38(s32, f32);
void bacamera_setSuspended(PlayerState *, s32);
s32 func_800A5090(PlayerState *);
void _badeathmatch_setTimer(PlayerState *, f32);
void player_setEggSelectionState(PlayerState *, f32);
void bsfirstp_sampleFloorColor(PlayerState *, f32 *);
void bsfirstp_desaturateColor(f32 *, f32);
void bsfirstp_adjustFloorTint(f32 *, f32);
void bsfirstp_clampColor(f32 *, s16 *);
void bsfirstp_updateAutoPitchMode(PlayerState *);
void func_80809F74_bsfirstp(PlayerState *);
void bsfirstp_findAutoPitchFloor(PlayerState *);
void bsfirstp_updateAutoPitchTarget(PlayerState *);
void bsfirstp_updateAutoPitchZoom(PlayerState *);
void bsfirstp_updateInputAxes(PlayerState *, s32);
void bsfirstp_setCameraClipOverride(PlayerState *);
s32 bsfirstp_isAutoPitchActive(PlayerState *);
void bsfirstp_endKnockback(PlayerState *);
f32 bsfirstp_getAutoPitchStep(PlayerState *);
s32 bsfirstp_getEggType(PlayerState *);
void bsfirstp_drawViewModel(PlayerState *);
void camera_setZoom(s32, f32);
void bsfirstp_getSmallDieAnims(PlayerState *, s32 *, s32 *);
void bsfirstp_getExplodeDieAnims(PlayerState *, s32 *, s32 *);
void bsfirstp_startDeath(PlayerState *, s32, s32);
void bsfirstp_init(PlayerState *);
f32 bsfirstp_getManualPitchStep(PlayerState *);
void bsfirstp_updateFirstPersonModels(PlayerState *);
void bsfirstp_updateAimMode(PlayerState *);
void bsfirstp_setBayonetPhase(PlayerState *, s32);
f32 bsfirstp_getAutoPitchAngle(PlayerState *);
void func_80809CF8_bsfirstp(PlayerState *);
void bsfirstp_resetCameraZoom(PlayerState *);
void bsfirstp_enterFirstPerson(PlayerState *);
void player_setFirstPersonActive(PlayerState *, s32);
void camera_setClipOverride(s32, s32);
void _baeggcursor_setState(PlayerState *, s32);
void _badeathmatch_updateInventory(PlayerState *, s32, s32);
void player_removeEgg(PlayerState *);

extern s32 _bsfirstp_startFreezeEffect;

// View settings of one transformation, from bsfirstp_getViewParams
typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10[3];
    f32 unk1C[3];
    s32 unk28;
    s32 unk2C;
    f32 unk30;
    f32 unk34;
    f32 unk38;
    f32 unk3C;
    f32 unk40;
    f32 unk44;
    f32 unk48;
} FirstPViewParams;

// Egg cursor movement: values at the two ends of BsFirstP unkB4
typedef struct {
    f32 unk0[2];
    f32 unk8[2];
    f32 unk10[2];
    f32 unk18[2];
    f32 unk20[2];
    f32 unk28[2];
} FirstPCursorRange;

typedef struct {
    struct {
        u16 unk0_15 : 4;
        u16 unk0_11 : 4;
        u16 unk0_7 : 4;
        u16 unk0_3 : 4;
    } unk0[7];
} FirstPNibbles;

// Slope related part of the first-person memory, at 0x254 in BsFirstP
typedef struct {
    s32 unk0;
    s32 unk4;
    f32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    f32 unk1C;
    f32 unk20[3];
    f32 unk2C[3];
    f32 unk38[3];
    f32 unk44;
    f32 unk48;
    f32 unk4C;
    s32 unk50;
} Struct_bsfirstp_254;

typedef struct {
    s16 anim_id;
    f32 unk4;
    f32 unk8;
} FirstPWalkAnim;

typedef struct {
    u8 pad0[8];
    s32 unk8;
} Struct_bsfirstp_9EF8;

f32 map_getViewportAspectRatio(s32);
f32 ml_mapNormal_f(f32, f32, f32);
f32 ml_balancedNormalizeAngle_f(f32);
f32 func_800F2108(f32);
f32 func_80013AA0(f32);
f32 func_80013A5C(f32);
f32 func_80013798(f32);
f32 func_800138BC(f32);
f32 func_800137D4(f32);
f32 func_8001395C(f32);
s32 _baeggcursor_isReadyToFire(PlayerState *);
void _badeathmatch_setCapacity(PlayerState *, s32, s32, s32);
s32 _gcstatusDll_getGameStatus(void);
s32 _gcstatusDll_getWinner(void);
s32 _gcstatusDll_isPlayerInDamageMatch(void);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);

void player_setFirstPersonType(PlayerState *, s32);
f32 ml_vec2f_magnitude_sq(f32 *);
f32 ml_vec3f_dot_product(f32 *, f32 *);
void ml_vec3f_add(f32[3], f32[3]);
void ml_vec3f_subtract(f32 dst[3], f32 src[3]);
void ml_vec3f_scaled_sum(f32 *, f32 *, f32 *, f32);
void ml_vec3i_to_vec3f(f32 dst[3], s32 src[3]);
f32 func_80013B70(f32, f32, f32);
void animation_getBoneTransform(void *, f32, s32, f32 (*)[3]);
int ml_isColorEqual(s32 *, s32 *);
f32 comusic_stepTowardsDistance(f32, f32 *, f32, f32, f32, f32);
ActorMarker *_ch1pfreeze_spawnOnCharacter(s32);

void *bsfirstp_getWalkSpeedRange();
void *bsfirstp_getWalkAnim();
void *bsfirstp_getRunAnim();
f32 bsfirstp_integratePitchSpeed(PlayerState *, f32, f32);
f32 bsfirstp_advanceLookSpeed(f32 *, f32, f32, f32, f32);
void bsfirstp_easeAngle(f32 *, f32, f32, f32);
void bsfirstp_getViewPose(PlayerState *, f32 *, f32 *);
f32 bsfirstp_easeCursorAxis(f32, f32, f32);
f32 bsfirstp_getCursorEdgePush(f32, f32, f32);
void bsfirstp_disableCursor(PlayerState *);
void bsfirstp_suspendCursor(PlayerState *);
void bsfirstp_resumeCursor(PlayerState *);
void bsfirstp_enableCursor(PlayerState *);
f32 bsfirstp_getMoveAngle(PlayerState *);
f32 bsfirstp_getMoveSpeed(PlayerState *);
void bsfirstp_queueEggFire(PlayerState *, s32);
void bsfirstp_setBayonetExtension(PlayerState *, f32);
void func_80800888_bsfirstp(PlayerState *, s32);
void bsfirstp_loopViewModelAnim(PlayerState *, enum asset_e, f32);
void bsfirstp_setViewModelAnimTimer(PlayerState *, f32);
void bsfirstp_resetControls(PlayerState *);
void bsfirstp_returnToIdle(PlayerState *);
void bsfirstp_updateStickAxis(BsFirstPAxis *, f32);
void bsfirstp_getHeavyFireAnims(PlayerState *, FirstPAnimInfo **, FirstPAnimInfo **);
void _bsfirstp_getHitSpherePosition(PlayerState *, s32, s32);
void func_80807D48_bsfirstp(PlayerState* self);
void bsfirstp_updateGaitAnimSpeed(PlayerState *self);
void bsfirstp_updatePitch(PlayerState *self);
void bsfirstp_updateDeathCamera(PlayerState *self);
void bsfirstp_resetMovementPhysics(PlayerState *self);
void bsfirstp_updateStrafeMovement(PlayerState *self);
void bsfirstp_updateCircularMovement(PlayerState *self);
void bsfirstp_updateLocalVelocity(PlayerState *self);
f32 bsfirstp_getRatePitchStep(PlayerState *self);
f32 bsfirstp_getPositionalPitchStep(PlayerState *self);
void func_80809CD8_bsfirstp(PlayerState* self);
void bsfirstp_initTurnParams(PlayerState *self);
void func_80809C90_bsfirstp(PlayerState *arg0);
void bsfirstp_initFloorTint(PlayerState* self);
void func_80809CB4_bsfirstp(PlayerState *arg0);
void bsfirstp_disableModelTint(PlayerState* self);
void bsfirstp_setTurnMode(PlayerState *self, s32 arg1);
enum bs_state_e bsfirstp_getWalkNextState(PlayerState *self);
void bsfirstp_applyTurnSpeed(PlayerState *self, f32 arg1, f32 arg2, f32 arg3);

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
} Struct_bsfirstp_A650;

typedef struct {
    s16 unk0;
    s16 unk2;
    f32 unk4;
} Struct_bsfirstp_B45C;

void bsfirstp_fpHeavyEggFire_end(PlayerState *self);
void bsfirstp_fpHeavyEggFire_init(PlayerState *self);
void bsfirstp_fpHeavyEggFire_update(PlayerState *arg0);
void _bsfirstp_checkInterrupt(PlayerState *);
void bsfirstp_fpEggFire_end(PlayerState* self);
void bsfirstp_fpEggFire_init(PlayerState *self);
void bsfirstp_fpEggFire_update(PlayerState *self);
void bsfirstp_fpFrozen_end(PlayerState *self);
void bsfirstp_fpFrozen_init(PlayerState *arg0);
void bsfirstp_fpFrozen_update(PlayerState *self);
void func_80803828_bsfirstp(PlayerState *self);
void bsfirstp_fpHurt_end(PlayerState* self);
void bsfirstp_fpHurt_init(PlayerState *self);
void bsfirstp_fpHurt_update(PlayerState *self);
void bsfirstp_fpSmallDie_end(PlayerState* self);
void bsfirstp_fpSmallDie_init(PlayerState *self);
void bsfirstp_fpSmallDie_update(PlayerState *arg0);
void bsfirstp_updateInterruptState(PlayerState *self);
void bsfirstp_fpExplodeDie_end(PlayerState* self);
void bsfirstp_fpExplodeDie_init(PlayerState *self);
void bsfirstp_fpExplodeDie_update(PlayerState *arg0);
void bsfirstp_fpEnterSlow_end(PlayerState* self);
void bsfirstp_fpEnterSlow_init(PlayerState *arg0);
void bsfirstp_fpEnterSlow_update(PlayerState *self);
void bsfirstp_handleInterrupt(PlayerState *self);
void bsfirstp_fpEnterFast_end(PlayerState* self);
void bsfirstp_fpEnterFast_init(PlayerState *arg0);
void bsfirstp_fpEnterFast_update(PlayerState *arg0);
void bsfirstp_putAwayKazFast_end(PlayerState* self);
void bsfirstp_putAwayKazFast_init(PlayerState *self);
void bsfirstp_putAwayKazFast_update(PlayerState *self);
void bsfirstp_stateC9_end(PlayerState* self);
void bsfirstp_stateC9_init(PlayerState *arg0);
void bsfirstp_stateC9_update(PlayerState *arg0);
void bsfirstp_stateCD_end(PlayerState* self);
void bsfirstp_stateCD_init(PlayerState *self);
void bsfirstp_stateCD_update(PlayerState* self);
void bsfirstp_3pKazGunWalk_end(PlayerState* self);
void bsfirstp_3pKazGunWalk_init(PlayerState *self);
void bsfirstp_3pKazGunWalk_update(PlayerState* self);
void bsfirstp_stateD7_end(PlayerState *self);
void bsfirstp_stateD7_init(PlayerState *arg0);
void bsfirstp_stateD7_update(PlayerState *arg0);
void func_80806D90_bsfirstp(PlayerState *self);
void bsfirstp_state139_end(PlayerState* self);
void bsfirstp_state139_init(PlayerState *self);
void bsfirstp_state139_update(PlayerState *self);
void bsfirstp_updateClockworkInterrupt(PlayerState *arg0);
void bsfirstp_stateA1_end(PlayerState* self);
void bsfirstp_stateA1_init(PlayerState *self);
void bsfirstp_stateA1_update(PlayerState *self);
void bsfirstp_stateCF_end(PlayerState *arg0);
void bsfirstp_stateCF_init(PlayerState *self);
void bsfirstp_stateCF_update(PlayerState *self);
void bsfirstp_updateActivationInterrupt(PlayerState *self);
void bsfirstp_stateD0_end(PlayerState *self);
void bsfirstp_stateD0_init(PlayerState *self);
void bsfirstp_stateD0_update(PlayerState *self);
void bsfirstp_beakBayonet_end(PlayerState* self);
void bsfirstp_beakBayonet_init(PlayerState *self);
void bsfirstp_beakBayonet_update(PlayerState *self);
void bsfirstp_fpIdle_end(PlayerState* self);
void bsfirstp_fpIdle_init(PlayerState *self);
void bsfirstp_fpIdle_update(PlayerState* arg0);
void bsfirstp_fpWalk_end(PlayerState* self);
void bsfirstp_fpWalk_init(PlayerState *self);
void bsfirstp_fpWalk_update(PlayerState *self);

f32 D_8080A5B0_bsfirstp[2][4] = {
    { 0.0f, -0.1f, -0.1f, 0.0f },
    { 0.0f, -0.2f, -0.15f, 30.0f },
};

FirstPCursorRange D_8080A5D0_bsfirstp[2] = {
    { { 38.0f, 14.25f }, { 38.0f, 14.25f }, { 8.0f, 7.0f }, { 114.0f, 85.5f }, { 37.620003f, 28.215002f }, { 8.0f, 7.0f } },
    { { 76.0f, 14.25f }, { 76.0f, 14.25f }, { 8.0f, 7.0f }, { 114.0f, 85.5f }, { 37.620003f, 28.215002f }, { 8.0f, 7.0f } },
};

s32 D_8080A630_bsfirstp[4] = { 0x0013046B, 0x000A0166, 0x00162710, 0x00000000 };
s32 D_8080A640_bsfirstp[4] = { 0x0013046C, 0x000A0166, 0x00162710, 0x00000000 };

Struct_bsfirstp_A650 D_8080A650_bsfirstp[6] = {
    { 200.0f, 100.0f, -1200.0f, 0.125f, 1.0f },
    { 200.0f, 100.0f, -1200.0f, 0.1f, 0.5f },
    { 0.0f, 100.0f, -1200.0f, 0.0f, 0.0f },
    { 200.0f, 300.0f, -1200.0f, 0.1f, 0.5f },
    { 300.0f, 300.0f, -1200.0f, 0.2f, 0.5f },
    { 500.0f, 510.0f, -1200.0f, 0.3f, 0.5f },
};

FirstPViewParams D_8080A6C8_bsfirstp[1] = { { 6.667f, 30.0f, 40.0f, 0.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f } };
FirstPViewParams D_8080A714_bsfirstp[1] = { { 10.0f, 60.0f, 80.0f, 0.009f, { -0.105f, -0.5f, -1.333f }, { 22.5f, 0.0f, 0.0f }, 1, 44, 0.33f, -30.0f, 40.0f, -50.0f, 50.0f, 0.9f, 60.0f } };
FirstPViewParams D_8080A760_bsfirstp[1] = { { 10.0f, 60.0f, 80.0f, 0.01f, { -0.08f, -0.59f, -1.4f }, { 20.0f, 6.0f, 0.0f }, 1, 58, 0.25f, -30.0f, 25.0f, -50.0f, 60.0f, 0.9f, 60.0f } };
FirstPViewParams D_8080A7AC_bsfirstp[1] = { { 10.0f, 60.0f, 45.0f, 0.008f, { -0.08f, -0.59f, -1.4f }, { 20.0f, 6.0f, 0.0f }, 1, 58, 0.25f, -30.0f, 25.0f, -50.0f, 60.0f, 0.7f, 35.0f } };
FirstPViewParams D_8080A7F8_bsfirstp[1] = { { 10.0f, 60.0f, 90.0f, 0.0067f, { 0.07f, -0.53f, -1.333f }, { 17.5f, 6.0f, 0.0f }, 1, 106, 0.33f, -30.0f, 45.0f, -60.0f, 60.0f, 1.0f, 70.0f } };
FirstPViewParams D_8080A844_bsfirstp[1] = { { 10.0f, 40.0f, 105.0f, 0.01f, { -0.11f, -0.5f, -1.6f }, { 17.5f, 6.0f, 0.0f }, 1, 44, 0.25f, -45.0f, 30.0f, -60.0f, 63.0f, 0.8f, 80.0f } };

void *D_8080A890_bsfirstp[6] = {
    D_8080A6C8_bsfirstp,
    D_8080A714_bsfirstp,
    D_8080A760_bsfirstp,
    D_8080A7AC_bsfirstp,
    D_8080A7F8_bsfirstp,
    D_8080A844_bsfirstp,
};

FirstPParams D_8080A8A8_bsfirstp[1] = { {
    20.0f, 0.0f, 20.0f, 40.0f, 80.0f, 25.0f, 60.0f, 30.0f,
    -2700.0f, -5400.0f, 25.0f, 800.0f, 0.25f, 800.0f, 1250.0f, 5000.0f,
    0.4f, 0.0f, 0.0f, 0.0f, 0.0f,
    /* aiming up/down */ 70.0f, -45.0f, 60.0f, 60.0f, 0.25f, 0.25f, 0.15f, 0.15f,
    /* turning */ 180.0f, 90.0f, 0.4f, 0.225f, 0.05f, 0.225f,
} };
FirstPParams D_8080A934_bsfirstp[1] = { {
    32.0f, 28.0f, 30.0f, 55.0f, 100.0f, 70.0f, 150.0f, 75.0f,
    -2700.0f, -5400.0f, 25.0f, 600.0f, 0.25f, 600.0f, 1000.0f, 3000.0f,
    0.4f, 150.0f, 3000.0f, 5000.0f, -5000.0f,
    /* aiming up/down */ 70.0f, -45.0f, 60.0f, 60.0f, 0.25f, 0.25f, 0.15f, 0.15f,
    /* turning */ 180.0f, 90.0f, 0.4f, 0.225f, 0.05f, 0.225f,
} };
FirstPParams D_8080A9C0_bsfirstp[1] = { {
    38.0f, 32.0f, 30.0f, 55.0f, 100.0f, 60.0f, 150.0f, 75.0f,
    -2700.0f, -5400.0f, 25.0f, 600.0f, 0.25f, 600.0f, 1000.0f, 3000.0f,
    0.4f, 150.0f, 3000.0f, 5000.0f, -5000.0f,
    /* aiming up/down */ 70.0f, -45.0f, 60.0f, 60.0f, 0.25f, 0.25f, 0.15f, 0.15f,
    /* turning */ 180.0f, 90.0f, 0.4f, 0.225f, 0.05f, 0.225f,
} };
FirstPParams D_8080AA4C_bsfirstp[1] = { {
    20.0f, 20.0f, 20.0f, 40.0f, 60.0f, 50.0f, 120.0f, 60.0f,
    -2700.0f, -5400.0f, 25.0f, 800.0f, 0.25f, 800.0f, 1000.0f, 4000.0f,
    0.4f, 150.0f, 3000.0f, 5000.0f, -5000.0f,
    /* aiming up/down */ 70.0f, -45.0f, 60.0f, 60.0f, 0.25f, 0.25f, 0.15f, 0.15f,
    /* turning */ 240.0f, 120.0f, 0.4f, 0.225f, 0.05f, 0.225f,
} };
FirstPParams D_8080AAD8_bsfirstp[1] = { {
    44.0f, 36.0f, 30.0f, 55.0f, 120.0f, 60.0f, 150.0f, 75.0f,
    -2700.0f, -5400.0f, 25.0f, 600.0f, 0.25f, 600.0f, 1000.0f, 3000.0f,
    0.4f, 150.0f, 3000.0f, 5000.0f, -5000.0f,
    /* aiming up/down */ 70.0f, -45.0f, 60.0f, 60.0f, 0.25f, 0.25f, 0.15f, 0.15f,
    /* turning */ 180.0f, 90.0f, 0.4f, 0.225f, 0.05f, 0.225f,
} };
FirstPParams D_8080AB64_bsfirstp[1] = { {
    65.0f, 55.0f, 40.0f, 80.0f, 150.0f, 100.0f, 140.0f, 70.0f,
    -2700.0f, -5400.0f, 25.0f, 400.0f, 0.25f, 400.0f, 1000.0f, 2000.0f,
    0.4f, 150.0f, 300.0f, 5000.0f, -5000.0f,
    /* aiming up/down */ 70.0f, -45.0f, 60.0f, 60.0f, 0.25f, 0.25f, 0.15f, 0.15f,
    /* turning */ 120.0f, 60.0f, 0.4f, 0.225f, 0.05f, 0.225f,
} };

void *D_8080ABF0_bsfirstp[6] = {
    D_8080A8A8_bsfirstp,
    D_8080A934_bsfirstp,
    D_8080A9C0_bsfirstp,
    D_8080AA4C_bsfirstp,
    D_8080AAD8_bsfirstp,
    D_8080AB64_bsfirstp,
};

u8 D_8080AC08_bsfirstp[5][5] = {
    { 8, 1, 0, 8, 0 },
    { 8, 1, 0, 8, 0 },
    { 4, 1, 0, 4, 0 },
    { 8, 1, 0, 8, 0 },
    { 16, 2, 0, 16, 0 },
};

Struct_FirstP_10 D_8080AC24_bsfirstp[7] = {
    { 0, 0x45EA6000, 0.1f, 0.2f },
    { 0, 0x459C4000, 0.35f, 0.7f },
    { 0, 0x459C4000, 0.2f, 0.4f },
    { 1, 0x453B8000, 0.2f, 0.4f },
    { 1, 0x453B8000, 1.0f, 1.0f },
    { 1, 0x453B8000, 0.35f, 0.7f },
    { 0, 0x462FC800, 0.075f, 0.075f },
};

u8 D_8080AC94_bsfirstp[7][7][2] = {
    { { 48, 48 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 0, 100 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 1, 255 } },
    { { 0, 100 }, { 0, 50 }, { 0, 50 }, { 0, 25 }, { 0, 10 }, { 0, 10 }, { 1, 255 } },
    { { 0, 100 }, { 0, 50 }, { 0, 50 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 1, 255 } },
    { { 0, 100 }, { 0, 50 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 10 }, { 1, 255 } },
    { { 0, 100 }, { 0, 0 }, { 0, 50 }, { 0, 0 }, { 0, 10 }, { 0, 0 }, { 1, 255 } },
    { { 0, 100 }, { 0, 0 }, { 0, 50 }, { 0, 25 }, { 0, 0 }, { 0, 0 }, { 1, 255 } },
};

u16 D_8080ACF8_bsfirstp[6][7] = {
    { 0x7111, 0x1111, 0x1111, 0x1111, 0x1111, 0x1000, 0 },
    { 0x7664, 0x4332, 0x2552, 0x2111, 0x1533, 0x4000, 0 },
    { 0x7223, 0x3332, 0x2312, 0x2111, 0x1133, 0x2000, 0 },
    { 0x7666, 0x6112, 0x2212, 0x2111, 0x1111, 0x2000, 0 },
    { 0x7555, 0x5113, 0x3313, 0x3111, 0x1111, 0x3000, 0 },
    { 0x7444, 0x4113, 0x3313, 0x3111, 0x1111, 0x3000, 0 },
};

u16 D_8080AD4C_bsfirstp[6][7] = {
    { 0x7111, 0x1111, 0x1111, 0x1111, 0x1111, 0x1000, 0 },
    { 0x7661, 0x1115, 0x5344, 0x3232, 0x2423, 0x5000, 0 },
    { 0x7331, 0x1112, 0x2233, 0x3132, 0x2213, 0x2000, 0 },
    { 0x7661, 0x1112, 0x2166, 0x2121, 0x1112, 0x2000, 0 },
    { 0x7551, 0x1113, 0x3155, 0x3131, 0x1113, 0x3000, 0 },
    { 0x7441, 0x1113, 0x3144, 0x3131, 0x1113, 0x3000, 0 },
};

u16 D_8080ADA0_bsfirstp[6][7] = {
    { 0x7111, 0x1111, 0x1111, 0x1111, 0x1111, 0x1000, 0 },
    { 0x7556, 0x6344, 0x5211, 0x1332, 0x2412, 0x3000, 0 },
    { 0x7332, 0x2322, 0x3311, 0x1112, 0x2313, 0x2000, 0 },
    { 0x7226, 0x6111, 0x6211, 0x6112, 0x2112, 0x1000, 0 },
    { 0x7335, 0x5111, 0x5311, 0x5113, 0x3113, 0x1000, 0 },
    { 0x7334, 0x4111, 0x4311, 0x4113, 0x3113, 0x1000, 0 },
};

s16 D_8080ADF4_bsfirstp[5][8] = {
    { 0x982, 0xC3A, 0x982, 0xC3B, 0x982, 0xC3C, 0x982, 0xC3D },
    { 0x984, 0xC42, 0x984, 0xC43, 0x984, 0xC44, 0x984, 0xC45 },
    { 0x986, 0xC4A, 0x986, 0xC4B, 0x986, 0xC4C, 0x986, 0xC4D },
    { 0x988, 0xC52, 0x988, 0xC53, 0x988, 0xC54, 0x988, 0xC55 },
    { 0x98D, 0xC56, 0x98D, 0xC57, 0x98D, 0xC58, 0x98D, 0xC59 },
};

s32 D_8080AE44_bsfirstp[5][8] = {
    { 0x983, 0xC3E, 0x983, 0xC3F, 0x983, 0xC40, 0x983, 0xC41 },
    { 0x985, 0xC46, 0x985, 0xC47, 0x985, 0xC48, 0x985, 0xC49 },
    { 0x987, 0xC4E, 0x987, 0xC4F, 0x987, 0xC50, 0x987, 0xC51 },
    { 0x989, 0, 0x98A, 0, 0x98B, 0, 0x98C, 0 },
    { 0x98E, 0, 0x98F, 0, 0x990, 0, 0x991, 0 },
};

Struct_bsfirstp_B45C D_8080AEE4_bsfirstp[10] = {
    { 620, 3, 7.5f },
    { 792, 0, 4.0f },
    { 793, 0, 2.9f },
    { 620, 3, 1.0f },
    { 793, 0, 2.9f },
    { 620, 3, 1.0f },
    { 793, 0, 2.9f },
    { 792, 0, 4.0f },
    { 620, 3, 5.0f },
    { 0, 1, 0.0f },
};

Struct_bsfirstp_B45C D_8080AF34_bsfirstp[3] = {
    { 0x47F, 3, 7.5f },
    { 0x496, 0, 8.0f },
    { 0, 1, 0.0f },
};

Struct_bsfirstp_B45C D_8080AF4C_bsfirstp[3] = {
    { 0x4E9, 3, 7.5f },
    { 0x4EA, 0, 8.0f },
    { 0, 1, 0.0f },
};

Struct_bsfirstp_B45C D_8080AF64_bsfirstp[10] = {
    { 0x4D2, 3, 7.5f },
    { 0x4D1, 0, 4.0f },
    { 0x4D2, 0, 2.9f },
    { 0x4D2, 3, 1.0f },
    { 0x4D2, 0, 2.9f },
    { 0x4D2, 3, 1.0f },
    { 0x4D2, 0, 2.9f },
    { 0x4D1, 0, 4.0f },
    { 0x4D2, 3, 5.0f },
    { 0, 1, 0.0f },
};

void *D_8080AFB4_bsfirstp[6] = {
    NULL,
    D_8080AEE4_bsfirstp,
    D_8080AF34_bsfirstp,
    D_8080AF34_bsfirstp,
    D_8080AF4C_bsfirstp,
    D_8080AF64_bsfirstp,
};

FirstPAnimInfo D_8080AFCC_bsfirstp[6] = {
    { 173, 7.5f },
    { 626, 1.0f },
    { 0x477, 6.41f },
    { 0x477, 6.41f },
    { 0x4E2, 4.8f },
    { 0x4D6, 3.0f },
};

f32 D_8080AFFC_bsfirstp[6][2] = {
    { 0.05f, 0.45f },
    { 0.05f, 0.47f },
    { 0.05f, 0.47f },
    { 0.05f, 0.47f },
    { 0.05f, 0.47f },
    { 0.05f, 0.47f },
};

s16 D_8080B02C_bsfirstp[6] = { 0x0000, 0x026C, 0x047F, 0x047F, 0x04E9, 0x04D0 };

FirstPWalkAnim D_8080B038_bsfirstp[6] = {
    { 167, 1.0f, 0.54f },
    { 625, 2.0f, 0.6f },
    { 0x478, 2.0f, 0.6f },
    { 0x478, 2.0f, 0.6f },
    { 0x4E3, 2.0f, 0.6f },
    { 0x4D7, 2.0f, 0.6f },
};

FirstPWalkAnim D_8080B080_bsfirstp[6] = {
    { 166, 0.54f, 0.35f },
    { 624, 1.0f, 0.44f },
    { 0x479, 1.0f, 0.44f },
    { 0x479, 1.0f, 0.44f },
    { 0x4E1, 1.0f, 0.44f },
    { 0x4D5, 1.0f, 0.44f },
};

FirstPAnimInfo D_8080B0C8_bsfirstp[5] = {
    { 629, 0.9f },
    { 0x47E, 0.64f },
    { 0x47E, 0.64f },
    { 0x4E8, 1.0f },
    { 0x4CF, 0.9f },
};

FirstPAnimInfo D_8080B0F0_bsfirstp[5] = {
    { 627, 0.8f },
    { 0x47A, 1.25f },
    { 0x47A, 1.25f },
    { 0x4DE, 0.5f },
    { 0x4D8, 0.8f },
};

FirstPAnimInfo D_8080B118_bsfirstp[5] = {
    { 0x505, 1.2f },
    { 0x53D, 1.9f },
    { 0x53D, 1.9f },
    { 0x507, 1.5f },
    { 0x503, 1.9f },
};

FirstPAnimInfo D_8080B140_bsfirstp[5] = {
    { 628, 2.0f },
    { 0x47B, 2.29f },
    { 0x47B, 2.29f },
    { 0x4E4, 2.6f },
    { 0x4D9, 2.0f },
};

FirstPAnimInfo D_8080B168_bsfirstp[5] = {
    { 0x506, 0.7f },
    { 0x53E, 0.7f },
    { 0x53E, 0.7f },
    { 0x508, 0.7f },
    { 0x504, 0.9f },
};

FirstPAnimInfo D_8080B190_bsfirstp[5] = {
    { 794, 1.1f },
    { 0x47C, 2.2f },
    { 0x47C, 2.2f },
    { 0x4E5, 1.2f },
    { 0x4DA, 1.1f },
};

FirstPAnimInfo D_8080B1B8_bsfirstp[5] = {
    { 620, 1.0f },
    { 0x47F, 1.0f },
    { 0x47F, 1.0f },
    { 0x4E9, 1.0f },
    { 0x4D0, 1.0f },
};

FirstPAnimInfo D_8080B1E0_bsfirstp[5] = {
    { 788, 1.0f },
    { 0x4A2, 1.0f },
    { 0x4A2, 1.0f },
    { 0x4E0, 1.0f },
    { 0x4D4, 1.0f },
};

FirstPAnimInfo D_8080B208_bsfirstp[5] = {
    { 621, 1.0f },
    { 0x497, 1.0f },
    { 0x497, 1.0f },
    { 0x4EB, 1.0f },
    { 0x4CC, 1.0f },
};

FirstPAnimInfo D_8080B230_bsfirstp[5] = {
    { 789, 0.9f },
    { 0x4A3, 1.0f },
    { 0x4A3, 1.0f },
    { 0x4DF, 1.0f },
    { 0x4D3, 0.9f },
};

FirstPAnimInfo D_8080B258_bsfirstp[5] = {
    { 622, 0.4f },
    { 0x47D, 0.25f },
    { 0x47D, 0.25f },
    { 0x4E6, 0.4f },
    { 0x4CD, 0.4f },
};

Struct_bsfirstp_B45C D_8080B280_bsfirstp[12] = {
    { 0x4A5, 0x7FFF, 1.0f },
    { 0x43E, 0x7FFF, 1.0f },
    { 0x590, 0x7FFF, 1.0f },
    { 0x597, 0x7FFF, 1.0f },
    { 0x591, 0x7FFF, 1.0f },
    { 0x58F, 0x7FFF, 1.0f },
    { 0x58F, 0x7FFF, 1.0f },
    { 0x43E, 0x7FFF, 1.0f },
    { 0x42A, 0x55F0, 1.0f },
    { 0x5A1, 0x55F0, 1.0f },
    { 0, 0, 0.0f },
    { 0, 0, 0.0f },
};

Struct_bsfirstp_B45C D_8080B2E0_bsfirstp[12] = {
    { 0x4A5, 0x7FFF, 1.25f },
    { 0x43E, 0x7FFF, 1.33f },
    { 0x590, 0x7FFF, 1.25f },
    { 0x597, 0x7FFF, 1.25f },
    { 0x591, 0x7FFF, 1.25f },
    { 0x58F, 0x7FFF, 1.25f },
    { 0x58F, 0x7FFF, 1.25f },
    { 0x43E, 0x7FFF, 1.25f },
    { 0x511, 0x55F0, 1.0f },
    { 0x5A1, 0x55F0, 1.15f },
    { 0x50F, 0x55F0, 1.0f },
    { 0x50E, 0x55F0, 1.0f },
};

Struct_bsfirstp_B45C D_8080B340_bsfirstp[12] = {
    { 0x4A5, 0x7FFF, 1.25f },
    { 0x43E, 0x7FFF, 1.33f },
    { 0x590, 0x7FFF, 1.25f },
    { 0x597, 0x7FFF, 1.25f },
    { 0x591, 0x7FFF, 1.25f },
    { 0x58F, 0x7FFF, 1.25f },
    { 0x58F, 0x7FFF, 1.25f },
    { 0x43E, 0x7FFF, 1.25f },
    { 0x4F2, 0x55F0, 1.0f },
    { 0x5A1, 0x55F0, 1.25f },
    { 0x4F2, 0x7FFF, 1.5f },
    { 0x4F2, 0x7FFF, 0.7f },
};

Struct_bsfirstp_B45C D_8080B3A0_bsfirstp[12] = {
    { 0x4A5, 0x7FFF, 1.25f },
    { 0x43E, 0x7FFF, 1.33f },
    { 0x590, 0x7FFF, 1.25f },
    { 0x597, 0x7FFF, 1.25f },
    { 0x591, 0x7FFF, 1.25f },
    { 0x58F, 0x7FFF, 1.25f },
    { 0x58F, 0x7FFF, 1.25f },
    { 0x43E, 0x7FFF, 1.25f },
    { 0x68C, 0x7FFF, 1.0f },
    { 0x5A1, 0x55F0, 1.3f },
    { 0x68D, 0x7FFF, 1.0f },
    { 0x683, 0x7FFF, 0.8f },
};

Struct_bsfirstp_B45C D_8080B400_bsfirstp[12] = {
    { 0x4A5, 0x7FFF, 1.25f },
    { 0x43E, 0x7FFF, 1.33f },
    { 0x590, 0x7FFF, 1.25f },
    { 0x597, 0x7FFF, 1.25f },
    { 0x591, 0x7FFF, 1.25f },
    { 0x58F, 0x7FFF, 1.25f },
    { 0x58F, 0x7FFF, 1.25f },
    { 0x43E, 0x7FFF, 1.25f },
    { 0x485, 0x7FFF, 1.0f },
    { 0x5A1, 0x55F0, 1.2f },
    { 0x48B, 0x7FFF, 1.0f },
    { 0x497, 0x7FFF, 1.0f },
};

void *D_8080B460_bsfirstp[5] = {
    D_8080B280_bsfirstp,
    D_8080B2E0_bsfirstp,
    D_8080B340_bsfirstp,
    D_8080B3A0_bsfirstp,
    D_8080B400_bsfirstp,
};

BsScript D_8080B474_bsfirstp[4] = { bsfirstp_fpHeavyEggFire_end, bsfirstp_fpHeavyEggFire_init, bsfirstp_fpHeavyEggFire_update, _bsfirstp_checkInterrupt };
BsScript D_8080B484_bsfirstp[4] = { bsfirstp_fpEggFire_end, bsfirstp_fpEggFire_init, bsfirstp_fpEggFire_update, _bsfirstp_checkInterrupt };
BsScript D_8080B494_bsfirstp[4] = { bsfirstp_fpFrozen_end, bsfirstp_fpFrozen_init, bsfirstp_fpFrozen_update, func_80803828_bsfirstp };
s32 D_8080B4A4_bsfirstp[2] = { 0x0013052B, 0x00180000 };
f32 D_8080B4AC_bsfirstp[3] = { -1.75f, 74.0f, 3.8f };
f32 D_8080B4B8_bsfirstp[3] = { -0.32f, 34.3f, 1.32f };
f32 D_8080B4C4_bsfirstp[3] = { 4.1f, 40.0f, 120.0f };
BsScript D_8080B4D0_bsfirstp[4] = { bsfirstp_fpHurt_end, bsfirstp_fpHurt_init, bsfirstp_fpHurt_update, _bsfirstp_checkInterrupt };
BsScript D_8080B4E0_bsfirstp[4] = { bsfirstp_fpSmallDie_end, bsfirstp_fpSmallDie_init, bsfirstp_fpSmallDie_update, bsfirstp_updateInterruptState };
BsScript D_8080B4F0_bsfirstp[4] = { bsfirstp_fpExplodeDie_end, bsfirstp_fpExplodeDie_init, bsfirstp_fpExplodeDie_update, bsfirstp_updateInterruptState };
BsScript D_8080B500_bsfirstp[4] = { bsfirstp_fpEnterSlow_end, bsfirstp_fpEnterSlow_init, bsfirstp_fpEnterSlow_update, bsfirstp_handleInterrupt };
BsScript D_8080B510_bsfirstp[4] = { bsfirstp_fpEnterFast_end, bsfirstp_fpEnterFast_init, bsfirstp_fpEnterFast_update, bsfirstp_handleInterrupt };
BsScript D_8080B520_bsfirstp[4] = { bsfirstp_putAwayKazFast_end, bsfirstp_putAwayKazFast_init, bsfirstp_putAwayKazFast_update, bsfirstp_handleInterrupt };
BsScript D_8080B530_bsfirstp[4] = { bsfirstp_stateC9_end, bsfirstp_stateC9_init, bsfirstp_stateC9_update, bsfirstp_handleInterrupt };
BsScript D_8080B540_bsfirstp[4] = { bsfirstp_stateCD_end, bsfirstp_stateCD_init, bsfirstp_stateCD_update, _bsdrone_updateOptional };
BsScript D_8080B550_bsfirstp[4] = { bsfirstp_3pKazGunWalk_end, bsfirstp_3pKazGunWalk_init, bsfirstp_3pKazGunWalk_update, _bsdrone_updateOptional };
BsScript D_8080B560_bsfirstp[4] = { bsfirstp_stateD7_end, bsfirstp_stateD7_init, bsfirstp_stateD7_update, func_80806D90_bsfirstp };
BsScript D_8080B570_bsfirstp[4] = { bsfirstp_state139_end, bsfirstp_state139_init, bsfirstp_state139_update, bsfirstp_updateClockworkInterrupt };

void *D_8080B580_bsfirstp[4] = {
    bsfirstp_stateA1_end,
    bsfirstp_stateA1_init,
    bsfirstp_stateA1_update,
    NULL,
};

BsScript D_8080B590_bsfirstp[4] = { bsfirstp_stateCF_end, bsfirstp_stateCF_init, bsfirstp_stateCF_update, bsfirstp_updateActivationInterrupt };
BsScript D_8080B5A0_bsfirstp[4] = { bsfirstp_stateD0_end, bsfirstp_stateD0_init, bsfirstp_stateD0_update, bsfirstp_updateActivationInterrupt };
BsScript D_8080B5B0_bsfirstp[4] = { bsfirstp_beakBayonet_end, bsfirstp_beakBayonet_init, bsfirstp_beakBayonet_update, _bsfirstp_checkInterrupt };
BsScript D_8080B5C0_bsfirstp[4] = { bsfirstp_fpIdle_end, bsfirstp_fpIdle_init, bsfirstp_fpIdle_update, _bsfirstp_checkInterrupt };
BsScript D_8080B5D0_bsfirstp[4] = { bsfirstp_fpWalk_end, bsfirstp_fpWalk_init, bsfirstp_fpWalk_update, _bsfirstp_checkInterrupt };

BsFirstP* bsfirstp_newMemory(PlayerState* arg0)
{
	BsFirstP* temp_a0;
	_bastatemem_alloc(arg0, 0x2A8);
	temp_a0 = arg0->firstp;
	aligned8_memset(temp_a0, 0U, 0x2A8);
	return temp_a0;
}

void bsfirstp_freeMemory(PlayerState* self)
{
    _bastatemem_free(self);
}

typedef struct {
    u8 pad0[0xEC];
    s32 unkEC;
    u8 padF0[4];
    s32 unkF4;
    f32 unkF8[3];
    s32 unk104;
    s32 unk108;
    f32 unk10C;
} Struct_bsfirstp_8F38;
void baphysics_set_horizontal_velocity(PlayerState *, f32 yaw, f32 vel);
void baphysics_set_gravity(PlayerState *, f32);
void character_setControlsLocked(u32, s32);
void bsfirstp_setKnockbackPhase(PlayerState *arg0, s32 arg1);
void bsfirstp_startKnockback(PlayerState *);
void bsfirstp_updateViewModelTransform(PlayerState *self, f32 *arg1, f32 *arg2) {
    BsFirstP *firstp = self->firstp;
    FirstPViewParams *params = (FirstPViewParams *)bsfirstp_getViewParams(self);

    arg2[0] = params->unk1C[0];
    arg2[1] = params->unk1C[1];
    arg2[2] = params->unk1C[2];
    arg1[0] = params->unk10[0] + firstp->unk18[0];
    arg1[1] = params->unk10[1] + firstp->unk18[1];
    arg1[2] = params->unk10[2];
    bsfirstp_updateModelTint(self);
}

void bsfirstp_updateAnimation(PlayerState* self, s32 arg1)
{
	AnimCtrl* temp_s0;

	switch (arg1)
	{
		case 0:
			temp_s0 = baanim_getAnimCtrlPtr(self);
			bsfirstp_updateBodyPose(self);
			anctrl_updateAnimation(temp_s0);
			func_800DF41C(func_8008B4D4(temp_s0));
			return;
		case 1:
			temp_s0 = baanim_getViewModelAnimCtrl(self);
			if (bsfirstp_isViewPoseEnabled(self) != 0)
			{
				bsfirstp_poseViewModelBones(self);
			}
			anctrl_updateAnimation(temp_s0);
			func_800DF41C(func_8008B4D4(temp_s0));
			return;
	}
}

void bsfirstp_resetViewMovement(PlayerState* self)
{
	BsFirstP* temp = self->firstp;
	bsfirstp_setViewPoseEnabled(self, 0);
	ml_vec3f_clear(temp->unk2C);
	temp->unk50 = 0.0f;
}

void bsfirstp_resetIdleViewPose(PlayerState* self)
{
	bsfirstp_initIdleAnim(self);
	bsfirstp_setViewPoseEnabled(self, 0);
}

void bsfirstp_setViewModelPlayback(PlayerState* arg0) 
{
	anctrl_setPlaybackType(baanim_getViewModelAnimCtrl(arg0), 3);
}

s32 bsfirstp_isViewModelLooping(PlayerState* arg0)
{
	s32 var_v1;

	if (anctrl_getPlaybackType(baanim_getViewModelAnimCtrl(arg0)) == 3)
	{
		var_v1 = 1;
	}
	else
	{
		var_v1 = 0;
	}
	return var_v1;
}

void bsfirstp_setViewModelAnimTimer(PlayerState* arg0, f32 arg1)
{
	anctrl_setAnimTimer(baanim_getViewModelAnimCtrl(arg0), arg1);
}

void bsfirstp_playGaitAnimation(PlayerState* arg0, enum asset_e arg1, f32 arg2)
{
	baanim_playForDuration_loopStartingAt(arg0, arg1, arg2, baanim_getTimer(arg0));
}

void bsfirstp_playViewModelAnimFromOffset(PlayerState* arg0, enum asset_e arg1, f32 arg2, f32 arg3)
{
	AnimCtrl* temp_v0;

	temp_v0 = baanim_getViewModelAnimCtrl(arg0);
	anctrl_reset(temp_v0);
	anctrl_setIndex(temp_v0, arg1);
	anctrl_setDuration(temp_v0, arg2);
	anctrl_setStart(temp_v0, arg3);
	anctrl_setPlaybackType(temp_v0, 2);
	anctrl_start(temp_v0);
}

void bsfirstp_playViewModelAnimAtOffset(PlayerState* arg0, enum asset_e arg1, f32 arg2, f32 arg3)
{
	AnimCtrl* temp_v0;

	temp_v0 = baanim_getViewModelAnimCtrl(arg0);
	anctrl_reset(temp_v0);
	anctrl_setIndex(temp_v0, arg1);
	anctrl_setDuration(temp_v0, arg2);
	anctrl_setStart(temp_v0, arg3);
	anctrl_setPlaybackType(temp_v0, 1);
	anctrl_start(temp_v0);
}

void bsfirstp_playViewModelAnim(PlayerState* arg0, enum asset_e arg1, f32 arg2) {
	AnimCtrl* temp_v0;

	temp_v0 = baanim_getViewModelAnimCtrl(arg0);
	anctrl_reset(temp_v0);
	anctrl_setSmoothTransition(temp_v0, 0);
	anctrl_setIndex(temp_v0, arg1);
	anctrl_setDuration(temp_v0, arg2);
	anctrl_setPlaybackType(temp_v0, 1);
	anctrl_start(temp_v0);
}

void bsfirstp_playViewAnim(PlayerState* arg0, enum asset_e arg1, f32 arg2) {
	AnimCtrl* temp_v0;

	temp_v0 = baanim_getViewModelAnimCtrl(arg0);
	anctrl_reset(temp_v0);
	anctrl_setIndex(temp_v0, arg1);
	anctrl_setDuration(temp_v0, arg2);
	anctrl_setPlaybackType(temp_v0, 1);
	anctrl_start(temp_v0);
}

void bsfirstp_loopViewModelAnim(PlayerState* arg0, enum asset_e arg1, f32 arg2) {
	AnimCtrl* temp_v0;

	temp_v0 = baanim_getViewModelAnimCtrl(arg0);
	anctrl_reset(temp_v0);
	anctrl_setSmoothTransition(temp_v0, 0);
	anctrl_setIndex(temp_v0, arg1);
	anctrl_setDuration(temp_v0, arg2);
	anctrl_setPlaybackType(temp_v0, 2);
	anctrl_start(temp_v0);
}

void bsfirstp_updateAimPosition(PlayerState* arg0)
{
	BsFirstP* temp_v0;
	f32 sp18;

	temp_v0 = arg0->firstp;
	sp18 = temp_v0->pitch;
	ml_setVectorFromAngles(temp_v0->unk2C, sp18, yaw_get(arg0), 150.0f);
}

void bsfirstp_resetAimVelocity(PlayerState* arg0) {
	BsFirstP* sp1C;

	sp1C = arg0->firstp;
	bsfirstp_updateAimPosition(arg0);
	ml_vec3f_clear(sp1C->unk38);
}

void bsfirstp_updateAimMovement(PlayerState* arg0)
{
	BsFirstP* temp_s0;
	f32 sp40[3];
	f32 sp3C;
	f32 sp38;
	f32 sp34;
	f32 sp30;
	f32 temp;

	temp_s0 = arg0->firstp;
	sp3C = time_getUnclampedDelta();
	baphysics_get_cycleVelocity_vec3f(arg0, sp40);
	ml_vec3f_subtract(sp40, temp_s0->unk2C);
	bsfirstp_updateAimPosition(arg0);
	ml_vec3f_add(sp40, temp_s0->unk2C);
	ml_vec3f_apply_scale(sp40, 1.0f / sp3C);
	temp_s0->unk38[0] += (sp40[0] - temp_s0->unk38[0]) * 0.2f;
	temp_s0->unk38[2] += (sp40[2] - temp_s0->unk38[2]) * 0.2f;
	temp = ml_vec2f_magnitude(temp_s0->unk38);
	sp38 = bsfirstp_getSpeedRatio(arg0, temp);
	sp34 = ml_getSignedYawSine(temp_s0->unk38, temp_s0->unk2C);
	sp30 = sqrtf(1.0f - SQ(sp34));
	temp_s0->unk44[0] = ml_clamp_abs_f(sp38 * sp34, 1.0f);
	temp_s0->unk44[1] = ml_clamp_abs_f(sp38 * sp30, 1.0f);
	temp = bsfirstp_getTurnSpeedRatio(arg0);
	temp = ml_clamp_abs_f(temp, 1.0f);
	temp_s0->unk44[2] += (temp - temp_s0->unk44[2]) * 0.2f;
}

void bsfirstp_updateWeaponSway(PlayerState *self) {
    BsFirstP *firstp = self->firstp;
    f32 sp30;
    f32 sp2C;
    f32 speed;

    sp30 = mlAbsF(firstp->unk44[0]);
    sp2C = firstp->unk44[1];
    if (firstp->unk0 == 3) {
        sp30 *= 1.333f;
        sp2C *= 1.333f;
    }
    speed = sp2C * 0.75f < sp30 ? sp30 : sp2C * 0.75f;
    if (speed != 0.0f) {
        firstp->unk54 = ml_normalizeAngle_f(firstp->unk54 + speed * 12.5f);
        firstp->unk58 = func_80013970(firstp->unk54) * speed;
    } else {
        firstp->unk54 = 0.0f;
        firstp->unk58 = 0.0f;
    }
    speed = sp30 * 0.75f < sp2C ? sp2C : sp30 * 0.75f;
    if (speed != 0.0f) {
        firstp->unk5C = ml_normalizeAngle_f(firstp->unk5C + speed * 25.0f);
        firstp->unk60 = func_80013970(firstp->unk5C) * speed;
    } else {
        firstp->unk5C = 0.0f;
        firstp->unk60 = 0.0f;
    }
}

void bsfirstp_updateAimAndWeaponSway(PlayerState* self)
{
    bsfirstp_updateAimMovement(self);
    bsfirstp_updateWeaponSway(self);
}

void bsfirstp_setViewPoseEnabled(PlayerState* arg0, s32 arg1)
{
	BsFirstP* temp = arg0->firstp;
	temp->unk28 = arg1;
}

s32 bsfirstp_isViewPoseEnabled(PlayerState* arg0)
{
	BsFirstP* temp = arg0->firstp;
	s32 returnV0;
	if (temp->unk28 != 0)
	{
		returnV0 = 1;
	}
	else
	{
		returnV0 = 0;
	}
	return returnV0;
}

void func_80800888_bsfirstp(PlayerState* arg0, s32 arg1)
{
	BsFirstP* temp = arg0->firstp;
	temp->unk8C = arg1;
	func_80800900_bsfirstp(arg0, 1.0f);
}

s32 func_808008B0_bsfirstp(PlayerState* arg0)
{
	BsFirstP* temp = arg0->firstp;
	f32 var_f2 = temp->unk90 - time_getUnclampedDelta() * 5.5f;

	return func_80800900_bsfirstp(arg0, var_f2);
}

s32 func_80800900_bsfirstp(PlayerState* arg0, f32 arg1) {
	s32 var_a0;
	BsFirstP* temp_v1;

	temp_v1 = arg0->firstp;

	if (arg1 <= 0.0f)
	{
		var_a0 = 0;
		arg1 = 0.0f;
	}
	else
	{
		var_a0 = 1;
	}

	temp_v1->unk90 = arg1;

	temp_v1->unk18[0] = D_8080A5B0_bsfirstp[temp_v1->unk8C][0] * arg1;
	temp_v1->unk18[1] = D_8080A5B0_bsfirstp[temp_v1->unk8C][1] * arg1;
	temp_v1->unk20 = D_8080A5B0_bsfirstp[temp_v1->unk8C][2] * arg1;
	temp_v1->unk24 = D_8080A5B0_bsfirstp[temp_v1->unk8C][3] * arg1;

	return var_a0;
}

void bsfirstp_getAimBoneAngles(PlayerState *self, FirstPViewParams *params, f32 arg2[2], f32 arg3[2]) {
    BsFirstP *firstp = self->firstp;
    f32 x = firstp->cursorPitch * 0.02712968f;
    f32 y = firstp->cursorYaw * 0.017686592f;

    x *= (x > 0.0f) ? -params->unk34 : params->unk38;
    y *= (y > 0.0f) ? -params->unk3C : params->unk40;
    arg2[0] = params->unk30 * x;
    arg3[0] = params->unk30 * y;
    arg2[1] = x - arg2[0];
    arg3[1] = y - arg3[0];
}

void bsfirstp_getAimBoneAngles(PlayerState *, FirstPViewParams *, f32[2], f32[2]);

void func_80800A18_bsfirstp(PlayerState *self, Unkfunc_800E0960_1 *model) {
    FirstPViewParams *data;
    f32 sp3C[2];
    f32 sp34[2];
    s32 pad;
    f32 x;
    f32 y;

    data = (FirstPViewParams *)bsfirstp_getViewParams();
    bsfirstp_getAimBoneAngles(self, data, sp3C, sp34);
    boneList_addRotation(model, data->unk28, 1.0f, sp3C[0], sp34[0], 0.0f);
    boneList_addRotation(model, data->unk2C, 1.0f, 0.0f, sp34[1], -sp3C[1]);
    x = self->firstp->unk44[0] * 20.0f;
    y = self->firstp->unk60 * -15.0f;
    boneList_addRotation(model, 0x2D, 1.0f, 0.0f, x, y);
    boneList_addRotation(model, 0x2E, 1.0f, 0.0f, x, y);
    boneList_addRotation(model, 0x2F, 1.0f, 0.0f, x, y);
}

void func_80800B44_bsfirstp(PlayerState *self, Unkfunc_800E0960_1 *model) {
    FirstPViewParams *data;
    f32 sp54[2];
    f32 sp4C[2];
    f32 x;
    f32 y;

    data = (FirstPViewParams *)bsfirstp_getViewParams();
    bsfirstp_getAimBoneAngles(self, data, sp54, sp4C);
    boneList_addRotation(model, data->unk28, 1.0f, sp54[0], sp4C[0], 0.0f);
    boneList_addRotation(model, data->unk2C, 1.0f, sp54[1], sp4C[1], 0.0f);
    x = self->firstp->unk44[0] * 20.0f;
    y = self->firstp->unk60 * -15.0f;
    boneList_addRotation(model, 0x2B, 0.5f, 0.0f, x, y);
    boneList_addRotation(model, 0x2C, 0.5f, 0.0f, x, y);
    boneList_addRotation(model, 0x2D, 0.5f, 0.0f, x, y);
    boneList_addRotation(model, 0x2E, 0.5f, 0.0f, x, y);
}

void func_80800C88_bsfirstp(PlayerState *self, Unkfunc_800E0960_1 *model) {
    FirstPViewParams *data;
    f32 sp2C[2];
    f32 sp24[2];

    data = (FirstPViewParams *)bsfirstp_getViewParams();
    bsfirstp_getAimBoneAngles(self, data, sp2C, sp24);
    boneList_addRotation(model, data->unk28, 1.0f, sp2C[0], sp24[0], 0.0f);
    boneList_addRotation(model, data->unk2C, 1.0f, 0.0f, sp24[1], -sp2C[1]);
}

void func_80800D18_bsfirstp(PlayerState *self, Unkfunc_800E0960_1 *model) {
    FirstPViewParams *data;
    f32 sp64[2];
    f32 sp5C[2];
    f32 x;
    f32 y;
    s32 pad[2];

    data = (FirstPViewParams *)bsfirstp_getViewParams();
    bsfirstp_getAimBoneAngles(self, data, sp64, sp5C);
    boneList_addRotation(model, data->unk28, 1.0f, -sp64[0], sp5C[0], 0.0f);
    boneList_addRotation(model, data->unk2C, 1.0f, -sp64[1], sp5C[1], 0.0f);
    x = self->firstp->unk44[0] * -20.0f;
    y = self->firstp->unk60 * -15.0f;
    boneList_addRotation(model, 0x3C, 0.5f, 0.0f, x, -y);
    boneList_addRotation(model, 0x3E, 0.5f, 0.0f, x, -y);
    boneList_addRotation(model, 0x3F, 0.5f, 0.0f, x, y);
    boneList_addRotation(model, 0x40, 0.5f, 0.0f, x, y);
    boneList_addRotation(model, 0x54, 0.5f, y, x, 0.0f);
    boneList_addRotation(model, 0x5A, 0.5f, y, x, 0.0f);
    boneList_addRotation(model, 0x5B, 0.5f, y, x, 0.0f);
    boneList_addRotation(model, 0x5C, 0.5f, y, x, 0.0f);
    boneList_addRotation(model, 0x5D, 0.5f, y, x, 0.0f);
}

Unkfunc_800E0960_1 *player_getViewModelBoneOverrides(PlayerState *);
void func_80800B44_bsfirstp(PlayerState *, Unkfunc_800E0960_1 *);
void func_80800C88_bsfirstp(PlayerState *, Unkfunc_800E0960_1 *);
void func_80800D18_bsfirstp(PlayerState *, Unkfunc_800E0960_1 *);

void bsfirstp_poseViewModelBones(PlayerState *self) {
    BsFirstP *firstp = self->firstp;
    Unkfunc_800E0960_1 *model;

    model = player_getViewModelBoneOverrides(self);
    boneList_reset(model);
    boneList_setBlend(model, 1.0f);
    firstp->unk18[0] = firstp->unk58 * 0.02f;
    firstp->unk18[1] = firstp->unk60 * 0.03f;
    switch (player_getFirstPersonType(self)) {
    case 1:
    case 6:
        func_80800A18_bsfirstp(self, model);
        break;
    case 4:
        func_80800B44_bsfirstp(self, model);
        break;
    case 5:
        func_80800C88_bsfirstp(self, model);
        break;
    case 2:
    case 3:
        func_80800D18_bsfirstp(self, model);
        break;
    }
}

void bsfirstp_updateBodyPose(PlayerState *self) {
    BsFirstP *firstp = self->firstp;
    s32 pad0;
    f32 sp78[2];
    f32 sp70[2];
    f32 one = 1.0f;
    f32 temp;
    f32 x;
    Unkfunc_800E0960_1 *model;
    f32 a;
    s32 pad[2];
    f32 b;
    s32 pad2[2];
    f32 c;

    model = player_getBoneOverrides(self);
    boneList_reset(model);
    boneList_setBlend(model, one);
    sp78[0] = ml_clamp_abs_f(bsfirstp_getMoveAngle(self), 80.0f);
    temp = ml_mapNormal_f(bsfirstp_getMoveSpeed(self), 360.0f, 720.0f);
    bsfirstp_easeAngle(&firstp->unk50, sp78[0], temp, temp * 0.041666668f);
    sp78[0] = firstp->unk50;
    sp78[1] = ml_balancedNormalizeAngle_f(sp78[0] + firstp->cursorYaw);
    sp70[0] = firstp->pitch;
    sp70[1] = ml_balancedNormalizeAngle_f(firstp->pitch + firstp->cursorPitch);
    switch (firstp->unk0) {
        case 1:
        case 5:
            x = sp78[0];
            boneList_addRotation(model, (firstp->unk0 == 1) ? 0x2B : 3, one, 0.0f, x, 0.0f);
            a = -sp70[0] * 0.4f;
            x *= -0.5f;
            boneList_addRotation(model, 1, one, a, x, 0.0f);
            a = -sp70[0] * 0.6f;
            boneList_addRotation(model, 0x12, one, a, x, 0.0f);
            x = -0.25f * sp78[0] + sp78[1] * 0.125f;
            boneList_addRotation(model, 0x49, one, -sp70[1] * 0.1f, x, 0.0f);
            boneList_addRotation(model, 0x4B, one, -sp70[1] * 0.5f, x, 0.0f);
            x = sp78[1] * 0.125f;
            a = sp78[1] * 0.0625f;
            boneList_addRotation(model, 8, one, 0.0f, x, a);
            x = -sp70[1] * 0.0625f;
            a = sp70[1] * 0.125f;
            boneList_addRotation(model, 0xE, one, 0.0f, x, a);
            break;
        case 4:
            x = sp78[0] * 0.5f;
            if (x != 0.0f) {
                boneList_addRotation(model, 3, one, 0.0f, x, 0.0f);
                boneList_addRotation(model, 6, one, 0.0f, x, 0.0f);
                boneList_addRotation(model, 0x14, one, 0.0f, x, 0.0f);
            }
            b = -sp70[0] * 0.4f;
            x = -sp78[0] * 0.25f;
            boneList_addRotation(model, 1, one, b, x, 0.0f);
            b = -sp70[0] * 0.6f;
            boneList_addRotation(model, 0x12, one, b, x, 0.0f);
            b = sp70[1] * 0.25f;
            x = 0.25f * sp78[1] - sp78[0] * 0.5f;
            boneList_addRotation(model, 0x1E, one, 0.0f, b, x);
            boneList_addRotation(model, 0x3A, one, 0.0f, -b, x);
            break;
        case 2:
        case 3:
            boneList_addRotation(model, 3, one, 0.0f, sp78[0], 0.0f);
            boneList_addRotation(model, 1, one, -sp70[0] * 0.4f, -sp78[0] * 0.67f, 0.0f);
            boneList_addRotation(model, 0x12, one, -sp70[0] * 0.6f, -sp78[0] * 0.33f, 0.0f);
            x = sp70[1] * 0.25f;
            c = 0.25f * sp78[1] - sp78[0] * 0.33f;
            boneList_addRotation(model, 0x1E, one, 0.0f, x, c);
            boneList_addRotation(model, 0x3A, one, -x, c, 0.0f);
            break;
        case 0:
            boneList_addRotation(model, 3, one, 0, sp78[0], 0);
            boneList_addRotation(model, 0x6C, one, -sp70[0], -sp78[0], 0);
            break;
    }
}

void bsfirstp_getViewPose(PlayerState *arg0, f32 *arg1, f32 *arg2)
{
  s32 *sp1C;
  f32 temp_f18;
  sp1C = bsfirstp_getViewParams();
  player_getCoords(arg0, arg1);
  arg1[1] += *((f32 *) (((s8 *) sp1C) + 8));
  *((f32 *) (((s8 *) arg2) + 0)) = 0.0f;
  *((f32 *) (((s8 *) arg2) + 4)) = (temp_f18 = yaw_get(arg0) + 180.0f);
  *((f32 *) (((s8 *) arg2) + 8)) = 0.0f;
}

f32 bsfirstp_getCameraZoom(PlayerState* self)
{
    return camera_getZoom(camera_getViewport(self));
}

void bsfirstp_setCameraZoomTarget(PlayerState* arg0, f32 arg1) {

	BsFirstP* firstp = arg0->firstp;
	firstp->unk9C = bsfirstp_getCameraZoom(arg0);
	firstp->unk98 = arg1;
}

void bsfirstp_updateCameraZoom(PlayerState *self) {
    BsFirstP *firstp = self->firstp;
    f32 target = firstp->unk98;
    f32 current = firstp->unk9C;
    f32 distance;
    f32 sign;
    f32 step;

    if (target != current) {
        sign = func_800F2108(target - current);
        distance = mlAbsF(target - current);
        step = distance * 0.5f;
        if (step < 0.5f) {
            step = (distance > 0.5f) ? 0.5f : distance;
        }
        current += step * sign;
        firstp->unk9C = current;
        camera_setZoom(camera_getViewport(self), current);
    }
}

void bsfirstp_resetCameraZoom(PlayerState* arg0)
{
	BsFirstP* firstp;
	f32 sp18;

	firstp = arg0->firstp;
	sp18 = firstp->unk98;
	firstp->unk9C = sp18;
	camera_setZoom(camera_getViewport(arg0), sp18);
}

void func_80111590(PlayerState *, f32, f32, f32, f32);
void bsfirstp_getViewPose(PlayerState *, f32 *, f32 *);
void _ncba1p_entrypoint_2(PlayerState *);

void bsfirstp_initCamera(PlayerState *self) {
    s32 *data;
    s32 pad;
    f32 sp3C[3];
    f32 sp30[3];
    PlayerState *other;

    data = bsfirstp_getViewParams();
    other = bacamctrl_getPlayerCamera(self);
    func_80111590(other, 0.0f, 0.0f, 360.0f, 360.0f);
    bacamera_setSuspended(other, 1);
    bsfirstp_getViewPose(self, sp3C, sp30);
    _ncba1p_entrypoint_6(other, sp3C);
    _ncba1p_setTargetRotation(other, sp30);
    if (player_isFirstPersonActive(self)) {
        _ncba1p_entrypoint_2(other);
        _ncba1p_setSmoothing(other, 0);
    }
    camera_setClipOverride(bacamctrl_getBoundCamera(self), data[0]);
    bsfirstp_setCameraZoomTarget(self, ((f32 *)data)[1]);
}

void bsfirstp_enterFirstPerson(PlayerState* arg0)
{
	if (func_800A5090(arg0) == 0)
	{
		bacamctrl_enterFirstPerson(arg0);
		camera_setClipPlanes(func_800A5090(arg0), 1.0f, 1000.0f);
		bsfirstp_setCameraZoomTarget(arg0, bsfirstp_getCameraZoom(arg0));
	}
}

void bsfirstp_exitFirstPerson(PlayerState* arg0)
{
	bacamera_setSuspended(bacamctrl_getPlayerCamera(arg0), 0);
	func_8010FD38(bacamctrl_getBoundCamera(arg0), 0);
	bacamctrl_exitFirstPerson(arg0);
}

void bsfirstp_updateCamera(PlayerState *self) {
    BsFirstP *firstp;
    f32 position[3];
    f32 rotation[3];

    if (func_800A5090(self)) {
        firstp = self->firstp;
        bsfirstp_getViewPose(self, position, rotation);
        rotation[0] = firstp->pitch;
        _ncba1p_entrypoint_6(bacamctrl_getPlayerCamera(self), position);
        _ncba1p_setTargetRotation(bacamctrl_getPlayerCamera(self), rotation);
        bsfirstp_setCameraClipOverride(self);
    }
    bsfirstp_updateCameraZoom(self);
}

void bsfirstp_setCameraClipOverride(PlayerState* arg0)
{
	s32* temp = bsfirstp_getViewParams();
	camera_setClipOverride(bacamctrl_getBoundCamera(arg0), temp[0]);
}

void bsfirstp_updateCameraClip(PlayerState* arg0)
{
	if ((bacamctrl_isFirstPerson(arg0) != 0) && (func_800A5090(arg0) != 0))
	{
		bsfirstp_setCameraClipOverride(arg0);
		bsfirstp_resetCameraZoom(arg0);
	}
}

void bsfirstp_startCamera(PlayerState* self)
{
    bsfirstp_enterFirstPerson(self);
    bsfirstp_initCamera(self);
}

void bsfirstp_enterFirstPersonMode(PlayerState* arg0) {
	bsfirstp_enterFirstPerson(arg0);
	player_setFirstPersonActive(arg0, 1);
	bsfirstp_initCamera(arg0);
	bsfirstp_resetCameraZoom(arg0);
}

s32 func_80801A98_bsfirstp(PlayerState* arg0) {
	return _ncba1p_getState(bacamctrl_getPlayerCamera(arg0)) == 2;
}

void bsfirstp_resetCursorAim(PlayerState* arg0) {
	BsFirstP* firstp = arg0->firstp;
	firstp->cursorAim = 0;
	bsfirstp_setCursorMode(arg0, 0);
}

void bsfirstp_resetCursorMode(PlayerState* self)
{
    bsfirstp_setCursorMode(self,0);
}

void bsfirstp_getFireInput(PlayerState* arg0, s32* arg1, s32* arg2) {
	s32 temp_v0;

	if (player_canReadInput(arg0) != 0) {
		temp_v0 = bainput_func_80097B28(arg0);
		*arg1 = temp_v0;
		*arg2 = temp_v0;
		return;
	}
	*arg1 = 0;
	*arg2 = 0;
}

void bsfirstp_setCursorMode(PlayerState *self, s32 arg1) {
    switch (arg1) {
        case 0:
            bsfirstp_disableCursor(self);
            break;
        case 1:
            bsfirstp_enableCursor(self);
            break;
        case 2:
            bsfirstp_suspendCursor(self);
            break;
        case 3:
            bsfirstp_resumeCursor(self);
            break;
    }
}

void bsfirstp_disableCursor(PlayerState* arg0) {
	BsFirstP* sp1C;

	sp1C = arg0->firstp;
	_baeggcursor_setState(arg0, 1);
	bsfirstp_centerCursor(arg0);
	sp1C->unkA8 = 0;
}

void bsfirstp_suspendCursor(PlayerState* arg0) {
	BsFirstP* sp1C;

	sp1C = arg0->firstp;
	if ((sp1C->unkA8 != 0) && (sp1C->unkA8 != 2))
	{
		_baeggcursor_setState(arg0, 1);
		sp1C->unkAC = sp1C->unkA8;
		sp1C->unkA8 = 2;
		sp1C->unkA4 = sp1C->cursorAim;
		sp1C->cursorAim = 0;
	}
}

void bsfirstp_resumeCursor(PlayerState *self) {
    BsFirstP *firstp = self->firstp;

    if (firstp->unkA8 == 2) {
        switch (firstp->unkAC) {
            case 0:
                firstp->unkA8 = 0;
                break;
            case 1:
                firstp->unkA8 = 1;
                bsfirstp_centerCursor(self);
                switch (firstp->unkA4) {
                    case 1:
                        _baeggcursor_setState(self, 2);
                        bsfirstp_setCursorAiming(self, 1);
                        break;
                    case 0:
                        _baeggcursor_setState(self, 1);
                        bsfirstp_setCursorAiming(self, 0);
                        break;
                }
                break;
        }
    }
}

void bsfirstp_enableCursor(PlayerState* arg0) {
	BsFirstP* temp_v0;

	temp_v0 = arg0->firstp;
	temp_v0->unkA8 = 1;
	temp_v0->cursorState = 0;
	_baeggcursor_setState(arg0, 1);
	bsfirstp_setCursorAiming(arg0, 0);
}

void bsfirstp_centerCursor(PlayerState* arg0) {
	BsFirstP* temp_v0;

	temp_v0 = arg0->firstp;
	temp_v0->cursorPosition[0] = 152.0f;
	temp_v0->cursorPosition[1] = 114.0f;
	temp_v0->cursorAimBlend = 0.0f;
	temp_v0->cursorEdge[0] = 0.0f;
	temp_v0->cursorEdge[1] = 0.0f;
	_baeggcursor_setPosition(arg0, 152.0f, 114.0f);
}

void bsfirstp_updateCursor(PlayerState* arg0) {
	BsFirstP* sp1C;

	sp1C = arg0->firstp;
	if ((sp1C->unkA8 == 1) || (sp1C->unkA8 == 2))
	{
		bsfirstp_updateCursorButton(arg0);
		bsfirstp_updateCursorPosition(arg0, sp1C->stickMode);
		bsfirstp_updateAimAngles(arg0);
	}
}

void bsfirstp_updateCursorButton(PlayerState *self) {
    BsFirstP *firstp = self->firstp;
    s32 pressed;
    s32 held;

    bsfirstp_getFireInput(self, &pressed, &held);
    switch (firstp->cursorState) {
        case 0:
            if (pressed) {
                do {
                    firstp->cursorState = 1;
                } while (0);
                _baeggcursor_setPosition(self, firstp->cursorPosition[0], firstp->cursorPosition[1]);
                _baeggcursor_setState(self, 3);
                sfxsource_playPooled(0xC, -1, NULL, D_8080A630_bsfirstp);
            }
            break;
        case 1:
            if (_baeggcursor_isReadyToFire(self)) {
                firstp->cursorState = 2;
                bsfirstp_setCursorAiming(self, 1);
            } else if (!held) {
                firstp->cursorState = 3;
            }
            break;
        case 2:
            if (!held) {
                firstp->cursorState = 5;
                _baeggcursor_setState(self, 4);
                sfxsource_playPooled(0xC, -1, NULL, D_8080A640_bsfirstp);
            }
            break;
        case 3:
            if (_baeggcursor_isReadyToFire(self)) {
                firstp->cursorState = 4;
                bsfirstp_setCursorAiming(self, 1);
            }
            break;
        case 4:
            firstp->cursorState = 5;
            _baeggcursor_setState(self, 4);
            sfxsource_playPooled(0xC, -1, NULL, D_8080A640_bsfirstp);
            break;
        case 5:
            if (_baeggcursor_getState(self) != 4) {
                firstp->cursorState = 0;
                bsfirstp_setCursorAiming(self, 0);
            }
            break;
    }
}

/* moves the aiming cursor with the stick, in cursor mode it can go further from the middle */
void bsfirstp_updateCursorPosition(PlayerState *self, s32 arg1) {
    BsFirstP *firstp = self->firstp;
    FirstPCursorRange *range;
    f32 sp60[2];
    f32 sp58[2];
    f32 sp50[2];
    f32 t;
    f32 *position = firstp->cursorPosition;
    f32 *speed;
    f32 delta;
    f32 sp38[2];
    f32 sp30[2];
    f32 limit;

    t = firstp->cursorAimBlend;
    delta = time_getUnclampedDelta();
    switch (firstp->cursorAim) {
        case 0:
            t -= delta * 4.0f;
            limit = 0;
            if (t < limit) {
                t = limit;
            }
            break;
        case 1:
            t += delta * 4.0f;
            limit = 1.0f;
            if (t >= limit) {
                t = limit;
            }
            break;
    }
    firstp->cursorAimBlend = t;
    range = &D_8080A5D0_bsfirstp[arg1];
    sp60[0] = range->unk0[0] + (range->unk18[0] - range->unk0[0]) * t;
    sp60[1] = range->unk0[1] + (range->unk18[1] - range->unk0[1]) * t;
    sp58[0] = range->unk8[0] + (range->unk20[0] - range->unk8[0]) * t;
    sp58[1] = range->unk8[1] + (range->unk20[1] - range->unk8[1]) * t;
    sp50[0] = range->unk10[0] + (range->unk28[0] - range->unk10[0]) * t;
    sp50[1] = range->unk10[1] + (range->unk28[1] - range->unk10[1]) * t;
    if (firstp->unkA8 == 1) {
        sp30[0] = firstp->aimAxis[0].curved;
        sp30[1] = firstp->aimAxis[1].curved;
    } else {
        sp30[0] = 0.0f;
        sp30[1] = 0.0f;
    }
    sp38[0] = sp30[0] * sp60[0] + 152.0f;
    sp38[1] = sp30[1] * sp60[1] + 114.0f;
    position[0] = bsfirstp_easeCursorAxis(position[0], sp38[0], sp50[0]);
    position[1] = bsfirstp_easeCursorAxis(position[1], sp38[1], sp50[1]);
    _baeggcursor_setPosition(self, position[0], position[1]);
    speed = firstp->cursorEdge;
    speed[0] = bsfirstp_getCursorEdgePush(position[0] - 152.0f, sp60[0], sp58[0]);
    speed[1] = bsfirstp_getCursorEdgePush(position[1] - 114.0f, sp60[1], sp58[1]);
}

f32 bsfirstp_easeCursorAxis(f32 arg0, f32 arg1, f32 arg2) {
    f32 step;
    s32 i;

    for (i = 0; i < time_getFrameCount() * 5; i++) {
        step = ml_clamp_abs_f((arg1 - arg0) * 0.04f, arg2);
        arg0 += step;
    }
    if (mlAbsF(step) < 0.02f) {
        arg0 = arg1;
    }
    return arg0;
}

f32 bsfirstp_getCursorEdgePush(f32 arg0, f32 arg1, f32 arg2)
{
  f32 temp_f0;
  f32 temp_f2;
  f32 var_f20;
  var_f20 = (char) 0.0f;
  if (arg2 != 0.0f)
  {
    temp_f0 = arg1 - arg2;
    temp_f2 = 1.0f / arg2;
    if (temp_f0 < arg0)
    {
      var_f20 = (arg0 - temp_f0) * temp_f2;
    }
    else
      if (arg0 < (-temp_f0))
    {
      var_f20 = (arg0 + temp_f0) * temp_f2;
    }
    var_f20 = ml_clamp_abs_f(var_f20, 1.0f);
  }
  return var_f20;
}

void bsfirstp_updateAimAngles(PlayerState *self) {
    BsFirstP *firstp = self->firstp;
    f32 *position = firstp->cursorPosition;
    f32 fov;
    s32 pad;
    f32 x;

    fov = map_getViewportAspectRatio(camera_getViewport(self));
    x = 152.0f - position[0];
    x *= fov * 0.75f;
    firstp->cursorYaw = ml_balancedNormalizeAngle_f(func_80013B7C(x, 152.0f));
    firstp->cursorPitch = ml_balancedNormalizeAngle_f(func_80013B7C(114.0f - position[1], 114.0f));
}

void bsfirstp_setCursorAiming(PlayerState* arg0, s32 arg1) {
	BsFirstP* sp1C = arg0->firstp;
	sp1C->cursorAim = arg1;
}

s32 bsfirstp_isCursorAiming(PlayerState* arg0) {
	BsFirstP* sp1C = arg0->firstp;
	return sp1C->cursorAim == 1;
}

FirstPParams *bsfirstp_getMoveParams() {
    return (FirstPParams *)D_8080ABF0_bsfirstp[player_getFirstPersonType()];
}

s32* bsfirstp_getViewParams() {
	return D_8080A890_bsfirstp[player_getFirstPersonType()];
}

void* bsfirstp_getWalkSpeedRange() {
	return D_8080AFFC_bsfirstp[player_getFirstPersonType()];
}

s32 bsfirstp_getIdleAnimList(void) {
	return D_8080AFB4_bsfirstp[player_getFirstPersonType()];
}

void* bsfirstp_getIdleAnim(void) {
	return &D_8080AFCC_bsfirstp[player_getFirstPersonType()];
}

s16 bsfirstp_getViewAnim(void) {
	return D_8080B02C_bsfirstp[player_getFirstPersonType()];
}

void* bsfirstp_getWalkAnim() {
	return &D_8080B038_bsfirstp[player_getFirstPersonType()];
}

void* bsfirstp_getRunAnim() {
	return &D_8080B080_bsfirstp[player_getFirstPersonType()];
}

void bsfirstp_getBayonetAnims(PlayerState *self, FirstPAnimInfo **arg1, FirstPAnimInfo **arg2) {
    s32 index = player_getFirstPersonType(self) - 1;

    *arg1 = D_8080B1B8_bsfirstp + index;
    *arg2 = D_8080B1E0_bsfirstp + index;
}

void bsfirstp_getHeavyFireAnims(PlayerState *self, FirstPAnimInfo **arg1, FirstPAnimInfo **arg2) {
    s32 index = player_getFirstPersonType(self) - 1;

    *arg1 = D_8080B208_bsfirstp + index;
    *arg2 = D_8080B230_bsfirstp + index;
}

void bsfirstp_getFireAnim(PlayerState *self, FirstPAnimInfo **arg1) {
    *arg1 = D_8080B258_bsfirstp + (player_getFirstPersonType(self) - 1);
}

void bsfirstp_getHurtAnims(PlayerState *self, FirstPAnimInfo **arg1, FirstPAnimInfo **arg2) {
    s32 index = player_getFirstPersonType(self) - 1;

    *arg1 = D_8080B0C8_bsfirstp + index;
    *arg2 = D_8080B0F0_bsfirstp + index;
}

void bsfirstp_getSmallDieAnims(PlayerState *self, s32 *arg1, s32 *arg2) {
    s32 index = player_getFirstPersonType(self) - 1;

    *arg1 = (s32)(D_8080B118_bsfirstp + index);
    *arg2 = (s32)(D_8080B140_bsfirstp + index);
}

void bsfirstp_getExplodeDieAnims(PlayerState *self, s32 *arg1, s32 *arg2) {
    s32 index = player_getFirstPersonType(self) - 1;

    *arg1 = (s32)(D_8080B168_bsfirstp + index);
    *arg2 = (s32)(D_8080B190_bsfirstp + index);
}

Struct_FirstP_10 *bsfirstp_getEggFireParams(s32 arg0) {
    return &D_8080AC24_bsfirstp[arg0 - 1];
}

s32 bsfirstp_getMapActorValue(s32 arg0, s32 arg1, s32 arg2) {
    FirstPNibbles sp18;
    s32 pad[2];
    s32 result;

    if (arg1 == 0) {
        return 0;
    }
    switch (arg0) {
        case 0x165:
            sp18 = *(FirstPNibbles *)D_8080AD4C_bsfirstp[arg1 - 1];
            break;
        case 0x164:
            sp18 = *(FirstPNibbles *)D_8080ADA0_bsfirstp[arg1 - 1];
            break;
        case 0x166:
            sp18 = *(FirstPNibbles *)D_8080ACF8_bsfirstp[arg1 - 1];
            break;
    }
    switch (arg2 & 3) {
        case 0:
            result = sp18.unk0[arg2 >> 2].unk0_15;
            break;
        case 1:
            result = sp18.unk0[arg2 >> 2].unk0_11;
            break;
        case 2:
            result = sp18.unk0[arg2 >> 2].unk0_7;
            break;
        case 3:
            result = sp18.unk0[arg2 >> 2].unk0_3;
            break;
    }
    return result;
}

void bsfirstp_setDeathmatchCapacity(PlayerState *self, s32 arg1) {
    s32 i;

    for (i = 1; i < 8; i++) {
        _badeathmatch_setCapacity(self, i, D_8080AC94_bsfirstp[arg1][i - 1][0], D_8080AC94_bsfirstp[arg1][i - 1][1]);
    }
}

/* sets the starting health for a weapon game: arg1 is the game mode (1-3), arg2 the transformation */
void bsfirstp_setMinigameHealth(PlayerState *self, s32 arg1, s32 arg2) {
    s32 pad[2];
    s32 health = D_8080AC08_bsfirstp[arg2 - 1][arg1 - 1];

    player_setCharacterMaxHealth(self, health);
    player_setCurrentHealth(self, health);
}

s32 bsfirstp_playSound(PlayerState *arg0, s32 arg1) {
    Struct_bsfirstp_B45C *p = D_8080B460_bsfirstp[player_getFirstPersonType() - 1];

    p += arg1;

    if (p->unk2 == 0) {
        return 0;
    }
    basfx_playWithVolume(arg0, p->unk0, p->unk4, p->unk2);
    return 1;
}

void bsfirstp_getViewModelAssets(PlayerState *arg0, s16 arg1, s16 *arg2, s16 *arg3) {
    s32 i = player_getFirstPersonType(arg0);

    arg2[0] = D_8080AE44_bsfirstp[i - 1][arg1 * 2];
    arg2[1] = D_8080ADF4_bsfirstp[i - 1][arg1 * 2];
    arg3[0] = D_8080AE44_bsfirstp[i - 1][arg1 * 2 + 1];
    arg3[1] = D_8080ADF4_bsfirstp[i - 1][arg1 * 2 + 1];
}

void bsfirstp_getCylinderSize(PlayerState *self, f32 *arg1, f32 *arg2, f32 *arg3) {
    FirstPParams *params = bsfirstp_getMoveParams(self);

    *arg1 = params->unk14;
    *arg3 = params->unk18;
    *arg2 = params->unk1C;
    if (!game_isMultiplayer()) {
        *arg1 *= 0.67f;
    }
}

void bsfirstp_entrypoint_7(PlayerState *self, f32 *arg1, f32 *arg2) {
    FirstPParams *params = bsfirstp_getMoveParams(self);

    *arg1 = params->unkC;
    *arg2 = params->unk10;
}

void func_80802BD8_bsfirstp(PlayerState* self)
{
}
void func_80802BE0_bsfirstp(PlayerState* self)
{
}
void bsfirstp_setEggSelectionTimer(PlayerState *self, f32 arg1) {
    if (self->deathmatch == NULL) {
        player_setEggSelectionState(self, arg1);
    } else {
        _badeathmatch_setTimer(self, arg1);
    }
}

s32 bsfirstp_getEggType(PlayerState *self) {
    if (self->deathmatch == NULL) {
        return player_getCurrentEggType(self);
    } else {
        return _badeathmatch_getEggType(self);
    }
}

void bsfirstp_playNoEggsSound(PlayerState* self)
{
    soundEffect_play(0xF);
}

s32 bsfirstp_hasEggAmmo(PlayerState* self)
{
	if (self->deathmatch == 0)
	{
		return player_hasEggs(self);
	}
	return _badeathmatch_getCount(self, _badeathmatch_getEggType(self));
}

void bsfirstp_consumeEgg(PlayerState *self, s32 arg1) {
    if (self->deathmatch == NULL) {
        player_removeEgg(self);
    } else {
        _badeathmatch_updateInventory(self, arg1, -1);
    }
}

s32 bsfirstp_selectNextEgg(PlayerState* arg0)
{
	if (arg0->deathmatch == 0)
	{
		//Swap to the next egg type
		player_selectNextEgg(arg0);
		return;
	}
	_badeathmatch_selectEggType(arg0);
}

s32 bsfirstp_tryStartEggFire(PlayerState* arg0, BanjoStateId* arg1)
{
	BsFirstP* temp_a2;
	s32 var_v1;

	temp_a2 = arg0->firstp;
	if (bsfirstp_hasEggAmmo(arg0) != 0)
	{
		var_v1 = 1;
	}
	else
	{
		var_v1 = 0;
	}
	switch (temp_a2->unkE2)
	{
	case 0:
		return 0;
	case 1:
		if (var_v1 == 0)
		{
			temp_a2->unkE2 = 0;
			if (temp_a2->unkE6 == 0)
			{
				temp_a2->unkE6 = 1;
				bsfirstp_playNoEggsSound(arg0);
			}
			return 0;
		}
		break;
	case 2:
		if (var_v1 == 0)
		{

			temp_a2->unkE2 = 0;
			//Number of Times we failed to fire
			switch (temp_a2->unkE6)
			{
				case 0:
					temp_a2->unkE6 = 1;
					bsfirstp_playNoEggsSound(arg0);
					return 0;
				case 1:
					temp_a2->unkE8 = bsfirstp_selectNextEgg(arg0);
					bsfirstp_startFireCooldown(temp_a2);
				default:
					return 0;
			}
			break;
		}
		break;
	}
	switch (bsfirstp_startFireCooldown(temp_a2))
	{
	case 0:
		*arg1 = BS_STATE_D8_FP_EGG_FIRE;
		break;
	case 1:
		*arg1 = BS_STATE_D6_FP_HEAVY_EGG_FIRE;
		break;
	}
	return 1;
}

s32 bsfirstp_startFireCooldown(BsFirstP *firstp) {
    Struct_FirstP_10 *entry = bsfirstp_getEggFireParams(firstp->unkE8);

    firstp->unkE4 = firstp->unkE2;
    firstp->unkE0 = 2;
    firstp->unkE2 = 0;
    firstp->unkE6 = 0;
    firstp->unkD8 = entry->unk8;
    firstp->unkDC = entry->unkC;
    return entry->unk0;
}

void func_80802ED4_bsfirstp(PlayerState *self) {
    BsFirstP *firstp = self->firstp;

    firstp->unkE0 = 4;
    bsfirstp_resetFirePhase(self, 0);
}

void func_80802F00_bsfirstp(PlayerState* self)
{
    func_80802ED4_bsfirstp(self);
}

void bsfirstp_updateFireState(PlayerState *self) {
    BsFirstP *firstp = self->firstp;
    f32 delta;

    if (!bs_hasCurrentStateFlags(self, 0x10000)) {
        if (firstp->unkE0 != 4) {
            bsfirstp_resetFirePhase(self, 4);
        }
        return;
    }
    if (firstp->unkE0 == 4) {
        bsfirstp_resetFirePhase(self, 0);
    }
    if (bakey_pressed(self, 1)) {
        firstp->unkD4 = 1;
    }
    if (bakey_held(self, 1)) {
        firstp->unkD6 = 1;
    } else {
        firstp->unkD6 = 0;
    }
    delta = time_getUnclampedDelta();
    switch (firstp->unkE0) {
        case 0:
            if (firstp->unkD4) {
                bsfirstp_queueEggFire(self, 2);
            } else if (firstp->unkD6) {
                bsfirstp_queueEggFire(self, 1);
            }
            break;
        case 1:
            if (ml_timer_update(&firstp->unkDC, delta)) {
                firstp->unkE0 = 0;
            }
            if (firstp->unkD4) {
                bsfirstp_queueEggFire(self, 2);
            }
            break;
        case 2:
            if (ml_timer_update(&firstp->unkD8, delta)) {
                firstp->unkE0 = 1;
            }
            if (ml_timer_update(&firstp->unkDC, delta)) {
                firstp->unkE0 = 0;
            }
            break;
        case 3:
            ml_timer_update(&firstp->unkD8, delta);
            ml_timer_update(&firstp->unkDC, delta);
            firstp->unkD4 = 0;
            break;
    }
}

void bsfirstp_queueEggFire(PlayerState *self, s32 arg1) {
    BsFirstP *firstp = self->firstp;

    firstp->unkD4 = 0;
    if (firstp->unkE2 < arg1) {
        firstp->unkE2 = arg1;
        firstp->unkE8 = bsfirstp_getEggType(self);
    }
}

void bsfirstp_resetFirePhase(PlayerState *self, s32 arg1) {
    BsFirstP *firstp = self->firstp;

    firstp->unkE0 = 0;
}

void bsfirstp_fpHeavyEggFire_init(PlayerState *self) {
    BsFirstP *firstp = self->firstp;
    FirstPAnimInfo *sp28;
    FirstPAnimInfo *sp24;

    bsfirstp_init(self);
    bsfirstp_updateAimMode(self);
    self->unk15C.word = 0;
    bsfirstp_getHeavyFireAnims(self, (FirstPAnimInfo **)&sp28, (FirstPAnimInfo **)&sp24);
    bsfirstp_playViewAnim(self, sp28->anim_id, sp28->duration);
    baanim_playForDuration_onceSmooth(self, sp24->anim_id, sp24->duration);
    _baeggsetup_queueCharacterCallback(self, _bsfirstp_fireEgg);
    firstp->unkE0 = 3;
    func_800A0D94(self, 1);
}

void bsfirstp_fpHeavyEggFire_end(PlayerState *self) {
    BsFirstP *firstp = self->firstp;

    firstp->unkE0 = 0;
    func_800A0D94(self, 0);
    bsfirstp_end(self);
}

void bsfirstp_fpHeavyEggFire_update(PlayerState *arg0) {
    s32 temp_v0;

    func_80807D48_bsfirstp(arg0);
    bsfirstp_updateControls(arg0);
    bsfirstp_setMoveFromInput(arg0, 1.0f);
    temp_v0 = arg0->unk15C.word;
    switch (temp_v0) {                              /* irregular */
    case 0:
        if (anctrl_isAt(baanim_getViewModelAnimCtrl(arg0), 0.6f) != 0) {
            bsfirstp_resetFirePhase(arg0, 0);
            arg0->unk15C.word = 1;
            return;
        }
        return;
    case 1:
        if (bsfirstp_isViewModelLooping(arg0) != 0) {
            bs_setState(arg0, BS_STATE_CA_FP_IDLE);
        }
        break;
    }
}

s32 bsfirstp_fpHeavyEggFire_getScript(s32 arg0) {
    return D_8080B474_bsfirstp[arg0];
}

void bsfirstp_fpEggFire_init(PlayerState *self) {
    FirstPAnimInfo *anim;

    bsfirstp_init(self);
    bsfirstp_updateAimMode(self);
    bsfirstp_getFireAnim(self, &anim);
    bsfirstp_playViewAnim(self, anim->anim_id, anim->duration);
    _baeggsetup_queueCharacterCallback(self, _bsfirstp_fireEgg);
}

void bsfirstp_fpEggFire_end(PlayerState* self)
{
    bsfirstp_end(self);
}
typedef struct {
    u8 pad0[0x218];
    u8 unk218;
} Struct_80803340_bsfirstp;

extern void _bsfirstp_fireEgg(PlayerState *);
void _baeggsetup_queueCharacterCallback(PlayerState *, void (*)(PlayerState *));
void func_80807D48_bsfirstp(PlayerState *);
s32 bsfirstp_getMoveState(PlayerState *);

void bsfirstp_fpEggFire_update(PlayerState *self) {
    s32 next_state = 0;
    BanjoStateId sp38;
    FirstPAnimInfo *sp34;
    Struct_80803340_bsfirstp *mem;
    s16 state;

    func_80807D48_bsfirstp(self);
    bsfirstp_updateControls(self);
    bsfirstp_setMoveFromInput(self, 1.0f);
    if (bsfirstp_tryStartEggFire(self, &sp38)) {
        bsfirstp_getFireAnim(self, &sp34);
        bsfirstp_playViewAnim(self, sp34->anim_id, sp34->duration);
        _baeggsetup_queueCharacterCallback(self, _bsfirstp_fireEgg);
    }
    mem = (Struct_80803340_bsfirstp *)self->firstp;
    state = bsfirstp_getGait(self, mem->unk218);
    switch (state) {
        case 0:
            if (mem->unk218) {
                bsfirstp_playBaseIdleAnim(self);
                mem->unk218 = 0;
            }
            break;
        case 1:
            if (mem->unk218 != 1) {
                bsfirstp_setGait(self, 1);
            }
            bsfirstp_updateGaitAnimSpeed(self);
            break;
        case 2:
            if (mem->unk218 != 2) {
                bsfirstp_setGait(self, 2);
            }
            bsfirstp_updateGaitAnimSpeed(self);
            break;
    }
    if (bsfirstp_isViewModelLooping(self)) {
        next_state = bsfirstp_getMoveState(self);
    }
    if (next_state) {
        bs_setState(self, next_state);
    }
}

s32 bsfirstp_fpEggFire_getScript(s32 arg0) {
    return D_8080B484_bsfirstp[arg0];
}

void bsfirstp_getEggLaunchRay(PlayerState *, f32 *, f32 *);

void bsfirstp_fireEgg(s32 arg0) {
    PlayerState *self;
    BsFirstP *firstp;
    Struct_FirstP_10 *entry;
    f32 sp50[3];
    f32 sp44[3];
    f32 sp38[3];

    self = character_getPlayerState(arg0);
    firstp = self->firstp;
    entry = bsfirstp_getEggFireParams(firstp->unkE8);
    bsfirstp_getEggLaunchRay(self, sp50, sp38);
    ml_vec3f_set_length(sp38, 90.0f);
    ml_vec3f_sum(sp44, sp50, sp38);
    ml_vec3f_set_length(sp38, *(f32 *)&entry->unk4);
    ml_translateAngleDist(sp38, yaw_get(self) - 90.0f, firstp->unk1D4 * 0.33f);
    basfx_setPositional(self, 0);
    bsfirstp_playSound(self, firstp->unkE8);
    basfx_setPositional(self, 1);
    _baeggcursor_ensureValidState(self);
    _bainvisible_setAlpha(self, 3, 1.0f, 1.0f, 0.25f);
    _baeggsetup_spawnEggOfType(arg0, firstp->unkE8, sp50, sp44, sp38);
    bsfirstp_consumeEgg(self, firstp->unkE8);
}

typedef struct {
    u8 pad0[0x48];
    f32 unk48;
} Struct_bsfirstp_35EC;

void bsfirstp_getEggLaunchRay(PlayerState *ps, f32 *arg1, f32 *arg2) {
    f32 sp58[2];
    f32 sp50[2];
    f32 sp44[3];
    f32 sp38[3];
    Struct_bsfirstp_35EC *v = (Struct_bsfirstp_35EC *)bsfirstp_getViewParams();

    _baeggcursor_getPosition(ps, &sp58[0], &sp58[1]);
    camera_scaleViewportPoint(camera_getViewport(ps), sp58, sp50);
    ml_vec3f_assign_value(sp38, sp50[0], sp50[1], 100.0f);
    camera_unprojectPoint(camera_getViewport(ps), sp38, sp44);
    camera_setPlayerCameraPosition(ps, arg1);
    ml_getdiff_vec3f(arg2, sp44, arg1);
    player_getPrevCoords(ps, arg1);
    arg2[1] += (v->unk48 * 2.5f) / ml_vec3f_magnitude(arg2);
    arg1[1] += v->unk48;
    ml_vec3f_set_length(arg2, 1.0f);
}

void bsfirstp_setPhysicsMode(PlayerState *, s32);

void bsfirstp_fpFrozen_init(PlayerState *arg0) {
    bsfirstp_init(arg0);
    func_800A38F0(arg0, 0, 1);
    bsfirstp_setPhysicsMode(arg0, 0);
    anctrl_setPlaybackType(baanim_getAnimCtrlPtr(arg0), 3);
    bsfirstp_setViewModelPlayback(arg0);
    _chbaddiesetup_addCallbackWithArg(&_bsfirstp_startFreezeEffect, arg0->unk184);
}

void bsfirstp_startFireTimer(PlayerState *arg0) {
    _batimer_set(arg0, 0, 5.0f);
}

void bsfirstp_fpFrozen_end(PlayerState *self) {
    BsFirstP *firstp = self->firstp;

    if (firstp->unk114 != NULL) {
        event_sendToActorByMarker(firstp->unk114, 4, self->unk184);
        firstp->unk114 = NULL;
    }
    func_800A38F0(self, 1, 1);
    bsfirstp_end(self);
}

void bsfirstp_fpFrozen_update(PlayerState *self) {
    enum bs_state_e next_state = 0;

    if (_batimer_decrement(self, 0)) {
        next_state = BS_STATE_CA_FP_IDLE;
    }
    if (next_state) {
        bs_setState(self, next_state);
    }
}

void func_80803828_bsfirstp(PlayerState *self) {
    BsFirstP *firstp = self->firstp;

    if (bs_getInterruptType(self) == 0xF) {
        if (firstp->unk114) {
            firstp->unk114 = 0;
        }
    } else {
        bsfirstp_checkInterrupt(self);
    }
}

s32 bsfirstp_fpFrozen_getScript(s32 arg0) {
    return D_8080B494_bsfirstp[arg0];
}

void bsfirstp_startFreezeEffect(s32 arg0) {
    PlayerState *player = character_getPlayerState(arg0);
    BsFirstP *firstp;
    f32 position[3];

    if (bs_getCurrentState(player) == 0xD9) {
        firstp = player->firstp;
        firstp->unk114 = _ch1pfreeze_spawnOnCharacter(arg0);
        player_getCoords(player, position);
        sfxsource_playPooled(7, -1, position, D_8080B4A4_bsfirstp);
        _batimer_set(player, 0, 5.0f);
    }
}

f32 bsfirstp_getBayonetExtension(PlayerState *);

void bsfirstp_getHitSpherePosition(PlayerState *self, f32 *arg1, s16 arg2) {
    f32 sp3C[3];
    f32 sp30[3];
    f32 sp24[3];

    if (baflag_isTrue(self, 0x3B)) {
        switch (arg2) {
            case 1:
                arg2 = 3;
                break;
            case 3:
                arg2 = 1;
                break;
        }
    }
    if (bs_hasCurrentStateFlags(self, 0x20)) {
        arg2 = 2;
    }
    switch (arg2) {
        case 1:
            ml_vec3f_copy(arg1, D_8080B4AC_bsfirstp);
            break;
        case 2:
            ml_vec3f_copy(arg1, D_8080B4B8_bsfirstp);
            break;
        case 3:
            ml_vec3f_sum(sp30, D_8080B4AC_bsfirstp, D_8080B4B8_bsfirstp);
            ml_vec3f_apply_scale(sp30, 0.5f);
            ml_getdiff_vec3f(sp24, D_8080B4C4_bsfirstp, sp30);
            ml_vec3f_apply_scale(sp24, bsfirstp_getBayonetExtension(self));
            ml_vec3f_sum(arg1, sp30, sp24);
            break;
    }
    player_getCoords(self, sp3C);
    ml_vec3f_rotate_pitch(arg1, arg1, bapitch_get(self));
    ml_vec3f_rotate_yaw(arg1, arg1, yaw_get(self));
    ml_vec3f_add(arg1, sp3C);
}

void bsfirstp_initHitSpheres(PlayerState *self) {
    s32 i;

    for (i = 0; i < 2; i++) {
        player_setHitSpherePositionCallback(self, i, _bsfirstp_getHitSpherePosition);
    }
    player_setHitSpherePositionCallback(self, 2, NULL);
    bsfirstp_setBayonetExtension(self, 0.0f);
}

void bsfirstp_removeHitSphereCallbacks(PlayerState *self) {
    s32 i;

    for (i = 0; i != 3; i++) {
        player_setHitSpherePositionCallback(self, i, NULL);
    }
}

void bsfirstp_setBayonetExtension(PlayerState *self, f32 arg1) {
    BsFirstP *firstp = self->firstp;

    firstp->unk110 = arg1;
}

f32 bsfirstp_getBayonetExtension(PlayerState *self) {
    BsFirstP *firstp = self->firstp;

    return firstp->unk110;
}

f32 player_getHitSphereRadius(PlayerState *, s32);
void player_getHitSpherePosition(PlayerState *, s32, f32 *);
s32 character_checkInterruptWithValue(s32, s32, s32);
f32 ml_vec3f_distance_sq(f32 a[3], f32 b[3]);

void bsfirstp_checkNearbyPlayers(PlayerState *self) {
    s32 character;
    s32 i;
    f32 sp84[3];
    f32 radius;
    PlayerState *other;
    f32 sp70[3];
    f32 range2;
    f32 range1;
    f32 sp5C[3];
    f32 radius_sq;
    f32 range1_sq;

    character = self->unk184;
    player_getHitSpherePosition(self, 0, sp84);
    radius = player_getHitSphereRadius(self, 0);
    for (i = 0; i < character_getMaxCharacters(); i++) {
        if (i != character) {
            other = character_getPlayerStateBounded(i);
            if (other != NULL) {
                radius_sq = radius * radius;
                player_getHitSpherePosition(other, 2, sp70);
                player_getHitSpherePosition(other, 1, sp5C);
                range2 = player_getHitSphereRadius(other, 2);
                range1 = player_getHitSphereRadius(other, 1);
                range1_sq = range1 * range1 + radius_sq;
                if (ml_vec3f_distance_sq(sp84, sp70) < range2 * range2 + radius_sq || ml_vec3f_distance_sq(sp84, sp5C) < range1_sq) {
                    character_checkInterruptWithValue(i, 0x6D, character);
                }
            }
        }
    }
}

s32 bsfirstp_takeEggDamage(PlayerState *self, s32 arg1, s32 arg2, s32 arg3, f32 *arg4) {
    BsFirstP *firstp = self->firstp;
    s32 pad;
    s32 send;
    s32 result;

    if (bs_hasStateFlags(self, bs_getCurrentState(self), 4)) {
        return 0;
    }
    if (player_getDamageState(self) == 3) {
        return 0;
    }
    if (_gcstatusDll_isPlayerInDamageMatch() == 1) {
        if (_gcstatusDll_getGameStatus() == 5) {
            if (_gcstatusDll_getWinner() == self->unk184) {
                arg3 = 0;
                send = 1;
                result = 1;
            } else if (arg3) {
                send = 1;
                result = 2;
            } else {
                send = 0;
                result = 1;
            }
        } else {
            arg3 = 0;
            send = 1;
            result = 1;
        }
    } else {
        player_affectCurrentHealth(self, -arg3);
        if (player_getCurrentHealth(self)) {
            send = 0;
            result = 1;
        } else {
            send = 1;
            result = 2;
        }
    }
    if (send) {
        event_sendToActorsOfType(0x2C4, 0x70, (self->unk184 << 4) | arg2);
    }
    _bamotor_playEven(self, ml_map_f(arg3, 0.0f, 8.0f, 0.8f, 1.4f), 0.25f);
    firstp->unkEC = arg1;
    firstp->unkF0 = arg2;
    firstp->unkF4 = arg3;
    ml_vec3f_copy(firstp->unkF8, arg4);
    return result;
}

typedef struct {
    s32 unk0;
    s32 unk4;
} Struct_80803E84_bsfirstp;

void bsfirstp_fpHurt_init(PlayerState *self) {
    Struct_80803E84_bsfirstp *mem;
    AnimCtrl *anim_ctrl;
    FirstPAnimInfo *sp2C;
    FirstPAnimInfo *sp28;

    mem = self->stateMem;
    anim_ctrl = baanim_getAnimCtrlPtr(self);
    bsfirstp_init(self);
    bsfirstp_getHurtAnims(self, (FirstPAnimInfo **)&sp2C, (FirstPAnimInfo **)&sp28);
    bsfirstp_playViewAnim(self, sp2C->anim_id, sp2C->duration);
    baanim_playForDuration_onceSmooth(self, sp28->anim_id, sp28->duration);
    anctrl_setSubrange(anim_ctrl, 0.0f, 0.43f);
    if (!bsfirstp_playSound(self, 10)) {
        basfx_playNextHurtSound(self, 1);
    }
    _bainvisible_setAlpha(self, 3, 1.0f, 1.0f, 0.5f);
    bsfirstp_startKnockback(self);
    mem->unk4 = 0;
    player_setDamageTimer(self, 1.25f);
}

void bsfirstp_fpHurt_end(PlayerState* self)
{
    bsfirstp_endKnockback(self);
    bsfirstp_end(self);
}
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Struct_80803F94_bsfirstp;

int player_isAboutToLand(PlayerState *, s32);
void bsfirstp_updateInputAxes(PlayerState *, s32);
void func_80807D48_bsfirstp(PlayerState *);
void bsfirstp_interactWithNearbyCubes(PlayerState *);
void bsfirstp_updateTurn(PlayerState *);
s32 bsfirstp_getMoveState(PlayerState *);

void bsfirstp_fpHurt_update(PlayerState *self) {
    Struct_80803F94_bsfirstp *mem = (Struct_80803F94_bsfirstp *)self->firstp;
    s32 next_state = 0;
    AnimCtrl *anim_ctrl;

    func_80807D48_bsfirstp(self);
    bsfirstp_updateInputAxes(self, mem->unkC);
    bsfirstp_updateCamera(self);
    bsfirstp_updateCursor(self);
    bsfirstp_interactWithNearbyCubes(self);
    bsfirstp_updateFireState(self);
    bsfirstp_updateKnockback(self);
    switch (mem->unk4) {
        case 0:
            if (player_isAboutToLand(self, 0x5A)) {
                anim_ctrl = baanim_getAnimCtrlPtr(self);
                anctrl_setSubrange(anim_ctrl, 0.0f, 1.0f);
                anctrl_setPlaybackType(anim_ctrl, 1);
                mem->unk4 = 1;
            }
            break;
        case 1:
            if (player_isStable(self)) {
                mem->unk4 = 2;
                character_setControlsLocked(self->unk184, 0);
            }
            break;
        case 2:
            bsfirstp_updateAutoPitch(self);
            bsfirstp_updatePitch(self);
            bsfirstp_updateTurn(self);
            next_state = bsfirstp_getMoveState(self);
            if (next_state == 0xCA && !baanim_isStopped(self)) {
                next_state = 0;
            }
            break;
    }
    bs_setState(self, next_state);
}

s32 bsfirstp_fpHurt_getScript(s32 arg0) {
    return D_8080B4D0_bsfirstp[arg0];
}

void bsfirstp_startDeath(PlayerState *arg0, s32 arg1, s32 arg2) {
    s16 temp_a3;

    temp_a3 = (*(s16 *)((s8 *)(arg1) + 0));
    if (temp_a3 != 0) {
        bsfirstp_playViewAnim(arg0, (enum asset_e) temp_a3, (*(f32 *)((s8 *)(arg1) + 4)));
    }
    baanim_playForDuration_onceSmooth(arg0, (enum asset_e) (*(s16 *)((s8 *)(arg2) + 0)), (*(f32 *)((s8 *)(arg2) + 4)));
    soundEffect_play(0xB);
    if (bsfirstp_playSound(arg0, 0xB) == 0) {
        basfx_playNextHurtSound(arg0, 1.0f);
    }
    _bainvisible_reset(arg0);
    baphysics_set_target_horizontal_velocity(arg0, 0.0f);
    arg0->unk15C.word = 0;
    bsfirstp_startKnockback(arg0);
    if (game_isMultiplayer() == 0) {
        _basudie_startGlobalDeath(arg0);
    }
    if (map_hasSectionFlag(8) == 0) {
        character_setTransformation(arg0->unk184, TRANSFORM_1_BK);
    }
}

void bsfirstp_fpSmallDie_init(PlayerState *self) {
    s32 sp1C;
    s32 sp18;

    bsfirstp_init(self);
    bsfirstp_getSmallDieAnims(self, &sp1C, &sp18);
    bsfirstp_startDeath(self, sp1C, sp18);
}

void bsfirstp_fpSmallDie_end(PlayerState* self)
{
    bsfirstp_endKnockback(self);
    bsfirstp_end(self);
}

void bsfirstp_fpSmallDie_update(PlayerState *arg0) {
    s32 temp_v0;

    temp_v0 = arg0->unk15C.word;
    switch (temp_v0) {                              /* irregular */
    case 0:
        if (anctrl_isStopped(baanim_getAnimCtrlPtr(arg0)) != 0) {
            _batimer_set(arg0, 0, 3.0f);
            func_800A38F0(arg0, 0, 1);
            arg0->unk15C.word = 1;
        }
        break;
    case 1:
        if (_batimer_decrement(arg0, 0) != 0) {
            if (game_isMultiplayer() != 0) {
                event_sendToActorsOfType(0x2C4, 0x71, arg0->unk184);
            } else {
                _basudie_updateControlMode(arg0);
            }
            arg0->unk15C.word = 2;
        }
        break;
    }
    bsfirstp_updateKnockback(arg0);
    func_80807D48_bsfirstp(arg0);
    bsfirstp_updateDeathCamera(arg0);
}

s32 bsfirstp_fpSmallDie_getScript(s32 arg0) {
    return D_8080B4E0_bsfirstp[arg0];
}

void bsfirstp_fpExplodeDie_init(PlayerState *self) {
    s32 sp1C;
    s32 sp18;

    bsfirstp_init(self);
    bsfirstp_getExplodeDieAnims(self, &sp1C, &sp18);
    bsfirstp_startDeath(self, sp1C, sp18);
}

void bsfirstp_fpExplodeDie_end(PlayerState* self)
{
    bsfirstp_endKnockback(self);
    bsfirstp_end(self);
}

void bsfirstp_fpExplodeDie_update(PlayerState *arg0) {
    s32 temp_v0;

    temp_v0 = arg0->unk15C.word;
    switch (temp_v0) {                              /* irregular */
    case 0:
        if (anctrl_isStopped(baanim_getAnimCtrlPtr(arg0)) != 0) {
            _batimer_set(arg0, 0, 3.0f);
            func_800A38F0(arg0, 0, 1);
            arg0->unk15C.word = 1;
        }
        break;
    case 1:
        if (_batimer_decrement(arg0, 0) != 0) {
            if (game_isMultiplayer() != 0) {
                event_sendToActorsOfType(0x2C4, 0x71, arg0->unk184);
            } else {
                _basudie_updateControlMode(arg0);
            }
            arg0->unk15C.word = 2;
        }
        break;
    }
    bsfirstp_updateKnockback(arg0);
    bsfirstp_updateDeathCamera(arg0);
    func_80807D48_bsfirstp(arg0);
}

s32 bsfirstp_fpExplodeDie_getScript(s32 arg0) {
    return D_8080B4F0_bsfirstp[arg0];
}

void bsfirstp_updateButtonAxis(PlayerState *arg0, s32 arg1, s32 arg2, f32 *arg3) {
    s32 held;
    f32 target;
    f32 step;

    held = bakey_held(arg0, arg1) ? 1 : 0;
    held += bakey_held(arg0, arg2) ? 2 : 0;
    switch (held) {
        case 0:
        case 3:
            target = 0.0f;
            break;
        case 1:
            target = -1.0f;
            break;
        case 2:
            target = 1.0f;
            break;
    }
    if (target == -arg3[1]) {
        step = 0.667f;
    } else if (target == 0.0f) {
        step = 0.5f;
    } else {
        step = 0.333f;
    }
    if (mlAbsF(target - arg3[0]) < step) {
        arg3[0] = target;
        arg3[1] = target;
    } else if (arg3[0] < target) {
        arg3[0] += step;
    } else {
        arg3[0] -= step;
    }
}

/* new stick value for one axis; the response curve is ((1 + |value|)^3 - 1) / 7 */
void bsfirstp_updateStickAxis(BsFirstPAxis *axis, f32 value) {
    f32 sign;
    f32 temp;
    f32 cube;

    switch (axis->direction) {
        case -1:
            if (value < axis->value) {
                axis->lowest = value;
            }
            if (value == axis->value && value == 0.0f) {
                axis->direction = 0;
            }
            if (value > axis->value && value > axis->previous) {
                axis->highest = value;
                axis->direction = 1;
            }
            break;
        case 0:
            if (value < 0.0f) {
                axis->direction = -1;
                axis->lowest = value;
                axis->highest = 0.0f;
            } else if (value > 0.0f) {
                axis->direction = 1;
                axis->lowest = 0.0f;
                axis->highest = value;
            }
            break;
        case 1:
            if (value > axis->value) {
                axis->highest = value;
            }
            if (value == axis->value && value == 0.0f) {
                axis->direction = 0;
            }
            if (value < axis->value && value < axis->previous) {
                axis->lowest = value;
                axis->direction = -1;
            }
            break;
    }
    axis->previous = axis->value;
    axis->value = value;
    axis->range = axis->highest - axis->lowest;
    sign = func_800F2108(value);
    temp = value * sign + 1.0f;
    cube = temp * temp;
    axis->curved = (temp * cube - 1.0f) * (sign / 7.0f);
}

void bsfirstp_resetStickAxes(PlayerState *self) {
    BsFirstP *firstp = self->firstp;

    bzero(firstp->moveAxis, 0x38);
    bzero(firstp->aimAxis, 0x38);
    bsfirstp_updateInputAxes(self, firstp->stickMode);
}

void bsfirstp_setStickLooksUpDown(PlayerState *self, s32 arg1) {
    BsFirstP *firstp = self->firstp;

    firstp->stickLooksUpDown = arg1;
}

/* reads the stick and buttons: what moves and what aims depends on stickMode and stickLooksUpDown */
void bsfirstp_updateInputAxes(PlayerState *arg0, s32 arg1) {
    BsFirstP *firstp = arg0->firstp;
    f32 sp28;
    f32 sp24;
    f32 sp20;

    bsfirstp_updateButtonAxis(arg0, 0xA, 0xD, firstp->sideButtons);
    bsfirstp_updateButtonAxis(arg0, 0xB, 0xC, firstp->upDownButtons);
    switch (arg1) {
        case -1:
            bsfirstp_updateStickAxis(&firstp->moveAxis[0], 0.0f);
            bsfirstp_updateStickAxis(&firstp->moveAxis[1], 0.0f);
            bsfirstp_updateStickAxis(&firstp->aimAxis[0], 0.0f);
            bsfirstp_updateStickAxis(&firstp->aimAxis[1], 0.0f);
            break;
        case 0:
            sp28 = firstp->stickLooksUpDown ? 0.0f : bastick_getY(arg0);
            sp24 = firstp->stickLooksUpDown ? bastick_getY(arg0) : firstp->upDownButtons[0];
            bsfirstp_updateStickAxis(&firstp->moveAxis[0], firstp->sideButtons[0]);
            bsfirstp_updateStickAxis(&firstp->moveAxis[1], sp28);
            bsfirstp_updateStickAxis(&firstp->aimAxis[0], bastick_getX(arg0));
            bsfirstp_updateStickAxis(&firstp->aimAxis[1], sp24);
            break;
        case 1:
            sp20 = firstp->stickLooksUpDown ? 0.0f : firstp->upDownButtons[0];
            bsfirstp_updateStickAxis(&firstp->moveAxis[0], firstp->sideButtons[0]);
            bsfirstp_updateStickAxis(&firstp->moveAxis[1], sp20);
            bsfirstp_updateStickAxis(&firstp->aimAxis[0], bastick_getX(arg0));
            bsfirstp_updateStickAxis(&firstp->aimAxis[1], bastick_getY(arg0));
            break;
    }
}

void bsfirstp_enterFirstPersonForPlayer(s32 arg0, s32 arg1) {
    PlayerState *player = character_getPlayerState(arg1);

    bs_setState(player, BS_STATE_C8_FP_ENTER_SLOW);
    player->unk15C.word = 1;
}

void func_80804A34_bsfirstp(PlayerState* self)
{
}
void func_80804A3C_bsfirstp(PlayerState *self) {
    event_sendToAllActors(0x77, self->unk184);
}

void bsfirstp_handleInterrupt(PlayerState *self) {
    s32 result = 1;

    if (bs_getInterruptType(self) == 0x62) {
        if (!player_isFirstPersonActive(self)) {
            bsfirstp_activateFirstPerson(self);
            if (bs_getCurrentState(self) == 0xC8) {
                func_80800888_bsfirstp(self, 1);
            } else {
                func_80800888_bsfirstp(self, 0);
            }
            result = 2;
        }
    } else {
        bsfirstp_checkInterrupt(self);
        return;
    }
    bs_setInterruptResponse(self, result);
}

void bsfirstp_fpEnterSlow_init(PlayerState *arg0) {
    bsfirstp_init(arg0);
    player_setTransformation(arg0, TRANSFORM_9_FIRSTPERSON);
    bsfirstp_updateFirstPersonModels(arg0);
    player_setViewModelDrawEnabled(arg0, 0);
    baanim_playForDuration_onceSmooth(arg0, 0x30C, 2.0f);
    bsfirstp_playViewModelAnim(arg0, 0x310, 2.0f);
    func_80804A34_bsfirstp((PlayerState *)1);
    arg0->unk15C.word = 0;
}

void bsfirstp_fpEnterSlow_end(PlayerState* self)
{
    bsfirstp_end(self);
}
void player_setViewModelDrawEnabled(PlayerState *, s32);
void basfx_playWorldSound(PlayerState *, s32, f32, s32);
void basfx_play(PlayerState *, s32, f32);
void func_80804A3C_bsfirstp(PlayerState *);
void func_80807D48_bsfirstp(PlayerState *);

void bsfirstp_fpEnterSlow_update(PlayerState *self) {
    func_80807D48_bsfirstp(self);
    bsfirstp_updateAutoPitch(self);
    if (!player_isFirstPersonActive(self)) {
        if (baanim_isAt(self, 0.1081f)) {
            player_setViewModelDrawEnabled(self, 1);
        }
        if (baanim_isAt(self, 0.25f)) {
            basfx_play(self, 0x442E, 1.117f);
        }
        if (self->unk15C.word == 0 && baanim_isAt(self, 0.4f)) {
            bsfirstp_startCamera(self);
        }
        if (baanim_isAt(self, 0.5f)) {
            basfx_playWorldSound(self, 0x4639, 1.0f, 0x4E20);
        }
        if (baanim_isAt(self, 0.61f)) {
            basfx_playWorldSound(self, 0x463A, 1.0f, 0x4E20);
        }
        if (self->unk15C.word == 1) {
            if (baanim_isStopped(self)) {
                func_80804A3C_bsfirstp(self);
                self->unk15C.word = 2;
            }
            bsfirstp_updateCamera(self);
        }
    } else {
        bsfirstp_updateCamera(self);
        if (!func_808008B0_bsfirstp(self)) {
            bs_setState(self, 0xCA);
            func_80804A3C_bsfirstp(self);
        }
    }
}

s32 bsfirstp_fpEnterSlow_getScript(s32 arg0) {
    return D_8080B500_bsfirstp[arg0];
}

void bsfirstp_fpEnterFast_init(PlayerState *arg0) {
    bsfirstp_init(arg0);
    bsfirstp_updateFirstPersonModels(arg0);
    baanim_playForDuration_loopStartingAt(arg0, 0x30D, 2.0f, 0.5036f);
    bsfirstp_playViewModelAnimFromOffset(arg0, 0x311, 2.0f, 0.5036f);
    bsfirstp_startCamera(arg0);
}

void bsfirstp_fpEnterFast_end(PlayerState* self)
{
    bsfirstp_end(self);
}
void bsfirstp_fpEnterFast_update(PlayerState *arg0)
{
  func_80807D48_bsfirstp(arg0);
  bsfirstp_updateAutoPitch(arg0);
  if (player_isFirstPersonActive(arg0) != 0)
  {
    bsfirstp_updateCamera(arg0);
    if (func_808008B0_bsfirstp(arg0) == 0)
    {
      bs_setState(arg0, BS_STATE_CA_FP_IDLE);
      func_80804A3C_bsfirstp(arg0);
    }
  }
}

s32 bsfirstp_fpEnterFast_getScript(s32 arg0) {
    return D_8080B510_bsfirstp[arg0];
}

void bsfirstp_putAwayKazFast_init(PlayerState *self) {
    if (player_isFirstPersonActive(self) || _glcutDll_isTransitionActive()) {
        bsfirstp_init(self);
        bsfirstp_returnToIdle(self);
    } else {
        bsfirstp_init(self);
        bsfirstp_updateFirstPersonModels(self);
        baanim_playForDuration_loopStartingAt(self, 0x30D, 2.0f, 0.5036f);
        bsfirstp_playViewModelAnimFromOffset(self, 0x311, 2.0f, 0.5036f);
    }
}

void bsfirstp_putAwayKazFast_end(PlayerState* self)
{
    bsfirstp_end(self);
}
void bsfirstp_putAwayKazFast_update(PlayerState *self) {
    func_80807D48_bsfirstp(self);
    bs_setState(self, map_hasSectionFlag(8) ? BS_STATE_CB_FP_ENTER_FAST : BS_STATE_C9_PUTTING_AWAY_FP_KAZOOIE);
}

s32 bsfirstp_putAwayKazFast_getScript(s32 arg0) {
    return D_8080B520_bsfirstp[arg0];
}

void bsfirstp_stateC9_init(PlayerState *arg0) {
    bsfirstp_init(arg0);
    baanim_playForDuration_onceSmoothStartingAt(arg0, 0x30C, 2.0f, 0.375f);
    anctrl_setDirection(baanim_getAnimCtrlPtr(arg0), 0);
    bsfirstp_playViewModelAnimAtOffset(arg0, 0x310, 2.0f, 0.375f);
    anctrl_setDirection(baanim_getViewModelAnimCtrl(arg0), 0);
    func_80804A34_bsfirstp(NULL);
    bsfirstp_setPhysicsMode(arg0, 0);
}

void bsfirstp_stateC9_end(PlayerState* self)
{
    bsfirstp_end(self);
}
void bsfirstp_stateC9_update(PlayerState *arg0) {
    func_80807D48_bsfirstp(arg0);
    if (baanim_isAt(arg0, 0.3f) != 0) {
        basfx_playWorldSoundDefaultVolume(arg0, 0x45A5, 1.0f);
    }
    if (baanim_isStopped(arg0) != 0) {
        player_setTransformation(arg0, TRANSFORM_1_BK);
        bs_setState(arg0, BS_STATE_1_IDLE);
    }
}

s32 bsfirstp_stateC9_getScript(s32 arg0) {
    return D_8080B530_bsfirstp[arg0];
}

void bsfirstp_stateCD_init(PlayerState *self) {
    _bsdrone_initMode(self);
    bsfirstp_init(self);
    baanim_playForDuration_loopStartingAt(self, 0x30D, 2.0f, 0.5036f);
    bsfirstp_playViewModelAnimFromOffset(self, 0x311, 2.0f, 0.5036f);
}

void bsfirstp_stateCD_end(PlayerState* self)
{
    _bsdrone_endMode(self);
    bsfirstp_end(self);
}
void bsfirstp_stateCD_update(PlayerState* self)
{
    _bsdrone_updateMode(self);
    func_80807D48_bsfirstp(self);
    bsfirstp_updateAutoPitch(self);
}

s32 bsfirstp_stateCD_getScript(s32 arg0) {
    return D_8080B540_bsfirstp[arg0];
}

void bsfirstp_3pKazGunWalk_init(PlayerState *self) {
    _bsdrone_initMode(self);
    bsfirstp_init(self);
    if (player_isFirstPersonActive(self)) {
        bsfirstp_deactivateFirstPerson(self);
    }
    baanim_playForDuration_loop(self, 0x30E, 1.5f);
    baanim_setAnimTimer(self, 0.5f);
    bsfirstp_loopViewModelAnim(self, 0x312, 1.5f);
    bsfirstp_setViewModelAnimTimer(self, 0.5f);
}

void bsfirstp_3pKazGunWalk_end(PlayerState* self)
{
    _bsdrone_endMode(self);
    bsfirstp_end(self);
}
void bsfirstp_3pKazGunWalk_update(PlayerState* self)
{
    _bsdrone_updateMode(self);
    func_80807D48_bsfirstp(self);
    bsfirstp_updateAutoPitch(self);
}

s32 bsfirstp_3pKazGunWalk_getScript(s32 arg0) {
    return D_8080B550_bsfirstp[arg0];
}

void bsfirstp_updateAnimSpeed(PlayerState *this, f32 arg1)
{
  f32 d;
  f32 one;
  f32 f;
  f32 new_var;
  one = 1.0f;
  f = mlAbsF(arg1) * (1.0f / 300.0f);
  new_var = one;
  if (f > new_var)
  {
    f = new_var;
  }
  d = ((0.75f - one) * f) + one;
  anctrl_setDuration(baanim_getAnimCtrlPtr(this), d);
  anctrl_setDuration(baanim_getViewModelAnimCtrl(this), d);
}

void bsfirstp_filterDisplacementRemainder(f32 *arg0, f32 *arg1) {
    f32 half = *arg0 / 2;

    *arg0 = *arg1 + half;
    *arg1 = half;
}

f32 bsfirstp_rampSpeed(f32 *arg0, f32 arg1, f32 arg2, f32 arg3) {
    f32 sum = 0.0f;
    f32 next;
    f32 time;

    if (arg3 != 0.0f) {
        if (arg1 != *arg0) {
            if (arg1 < *arg0) {
                arg2 = -arg2;
            }
            time = (arg1 - *arg0) / arg2;
            if (time <= arg3) {
                next = arg1;
            } else {
                time = arg3;
                next = *arg0 + arg2 * arg3;
            }
            sum += (*arg0 + next) * 0.5f * time;
            *arg0 = next;
            arg3 -= time;
        }
        sum += *arg0 * arg3;
    }
    return sum;
}

f32 ml_clamp_f(f32 value, f32 min, f32 max);
f32 func_800F212C(f32, f32);

void bsfirstp_easeAngle(f32 *arg0, f32 arg1, f32 arg2, f32 arg3) {
    f32 temp_f0;
    f32 var_f20;
    s32 var_s0;

    var_s0 = time_getFrameCount();
    if (var_s0 != 0) {
        do {
            temp_f0 = ml_balancedNormalizeAngle_f(arg1 - *arg0);
            var_f20 = temp_f0 * arg3;
            if (var_f20 != 0.0f) {
                if (var_f20 < 0.0f) {
                    var_f20 = ml_clamp_f(var_f20, -arg2, -3.0f);
                } else {
                    var_f20 = ml_clamp_f(var_f20, 3.0f, arg2);
                }
            }
            *arg0 += func_800F212C(var_f20 * 0.016666668f, temp_f0);
        } while (--var_s0 != 0);
    }
    *arg0 = ml_balancedNormalizeAngle_f(*arg0);
}

f32 bsfirstp_decelerateLookSpeed(f32 *arg0, f32 arg1, f32 arg2, f32 *arg3, f32 arg4) {
    f32 amplitude;
    f32 remaining;
    f32 ratio;
    f32 startAngle;
    f32 maxRatio;
    f32 scale;
    f32 pad;
    f32 angle;
    f32 travelled;
    f32 temp;

    scale = arg4 * 0.6366198f;
    remaining = *arg3 / scale;
    amplitude = (*arg0 > 0.0f) ? arg2 : -arg2;
    maxRatio = arg1 / amplitude;
    ratio = *arg0 / amplitude;
    if (maxRatio < 0) {
        maxRatio = 0;
    }
    startAngle = func_80013AA0(1.0f - ratio);
    angle = func_80013AA0(1.0f - maxRatio);
    if (remaining < angle - startAngle) {
        angle = startAngle + remaining;
    }
    remaining -= angle - startAngle;
    if (remaining < 0.000001f) {
        remaining = 0.0f;
    }
    temp = func_80013798(angle);
    travelled = (angle + temp) - (func_800138BC(startAngle) + startAngle);
    if (travelled < 0.000001f) {
        travelled = 0.0f;
    }
    ratio = 1.0f - ml_sinf();
    if (ratio < maxRatio + 0.000001f) {
        ratio = maxRatio;
    }
    *arg3 = scale * remaining;
    *arg0 = amplitude * ratio;
    return scale * amplitude * travelled;
}

f32 bsfirstp_accelerateLookSpeed(f32 *arg0, f32 arg1, f32 arg2, f32 *arg3, f32 arg4) {
    f32 remaining;
    f32 ratio;
    f32 startAngle;
    f32 pad[2];
    f32 scale;
    f32 maxRatio;
    f32 angle;
    f32 travelled;
    f32 temp;

    scale = arg4 * 0.6366198f;
    remaining = *arg3 / scale;
    ratio = *arg0 / arg2;
    startAngle = func_80013A5C(1.0f - ratio);
    maxRatio = arg1 / arg2;
    angle = func_80013A5C(1.0f - maxRatio);
    if (remaining < angle - startAngle) {
        angle = startAngle + remaining;
    }
    remaining -= angle - startAngle;
    if (remaining < 0.000001f) {
        remaining = 0.0f;
    }
    temp = func_800137D4(angle);
    travelled = (angle - temp) - (startAngle - func_8001395C(startAngle));
    if (travelled < 0.000001f) {
        travelled = 0.0f;
    }
    ratio = 1.0f - ml_cos2f();
    if (maxRatio - 0.000001f < ratio) {
        ratio = maxRatio;
    }
    *arg3 = scale * remaining;
    *arg0 = arg2 * ratio;
    return scale * arg2 * travelled;
}

/* moves the speed *arg0 towards arg1 for arg3 seconds and returns the angle covered: arg2 is the top speed, arg4 the time to reach it */
f32 bsfirstp_advanceLookSpeed(f32 *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4) {
    f32 sum = 0.0f;
    f32 sign;
    f32 current;
    f32 *unused = &arg1;

    if (*arg0 * (arg1 - *arg0) < 0.0f) {
        sum = bsfirstp_decelerateLookSpeed(arg0, arg1, arg2, &arg3, arg4);
    }
    if (arg3 != 0.0f) {
        if (arg1 >= 0.0f) {
            sign = 1.0f;
        } else {
            sign = -1.0f;
        }
        current = sign * *arg0;
        if (current < arg1 * sign) {
            sum += sign * bsfirstp_accelerateLookSpeed(&current, arg1 * sign, arg2, &arg3, arg4);
            *arg0 = sign * current;
        }
    }
    sum += *arg0 * arg3;
    return sum;
}

void bsfirstp_updateInterruptState(PlayerState *self) {
    s32 nextState = 0;
    s32 type = bs_getInterruptType(self);
    s32 result = 1;

    if (type == 0x83) {
        result = 2;
        nextState = 0xCA;
        player_setDamageTimer(self, 1.5f);
        bsfirstp_resetControls(self);
        bsfirstp_enterFirstPersonMode(self);
        player_setOwnViewportModelEnabled(self, 0);
        player_setViewModelDrawEnabled(self, 1);
        player_setModelDrawEnabled(self, 1);
    }
    bs_setInterruptResponse(self, result);
    bs_setState(self, nextState);
}

void _baduo_spawnClockwork(PlayerState *, f32[3]);
s32 _suegg_getOwnerInfo(ActorMarker *, f32[3], s32 *);
s32 _gcegg_getDamage(s32);
void _sueggmisc_playEggEffect(f32[3], s32);
s32 bainterrupt_getThirdValue(PlayerState *);

void bsfirstp_checkInterrupt(PlayerState *self) {
    s32 nextState = 0;
    s32 type = bs_getInterruptType(self);
    s32 result = 1;

    switch (type) {
        default:
            bainterrupt_applyDefaultReaction(self);
            return;
        case 0x99:
            bsfirstp_updateCameraClip(self);
            break;
        case 0x4C: {
            f32 position[3];

            bainterrupt_getPosition(self, position);
            _baduo_spawnClockwork(self, position);
            nextState = 0xD7;
            result = 2;
            break;
        }
        case 0x4F:
            result = 2;
            break;
        case 0x61:
            switch (bainterrupt_getValue(self)) {
                case 0:
                    nextState = 0xCC;
                    break;
                case 1:
                    player_setFirstPersonActive(self, 0);
                    nextState = 0xC8;
                    break;
                case 2:
                    nextState = 0xC9;
                    break;
            }
            character_setTransformation(self->unk184, 9);
            result = 2;
            break;
        case 0x73:
            bsfirstp_activateFirstPerson(self);
            bsfirstp_enterFirstPersonMode(self);
            result = 2;
            break;
        case 0x62:
            if (!player_isFirstPersonActive(self)) {
                bsfirstp_activateFirstPerson(self);
                result = 2;
            }
            break;
        case 0x63:
            if (player_isFirstPersonActive(self)) {
                bsfirstp_deactivateFirstPerson(self);
                result = 2;
            }
            break;
        case 0x72:
            if (bs_getCurrentState(self) == 0xD2) {
                bsfirstp_startBayonetRecoil(self, (s32) bainterrupt_getMarker(self));
                result = 2;
            }
            break;
        case 0x5F:
            bsfirstp_setEggSelectionTimer(self, bainterrupt_getFloatValue(self));
            result = 2;
            break;
        case 0x47: {
            s32 pad;
            f32 position[3];
            s32 marker;
            s32 damage;
            s32 eggType;
            s32 hitState;
            s32 dieState;

            marker = _suegg_getOwnerInfo(bainterrupt_getMarker(self), position, &eggType);
            damage = _gcegg_getDamage(eggType);
            switch (eggType) {
                case 6:
                    damage = 0;
                case 4:
                case 5:
                    hitState = 0xDA;
                    dieState = 0xDC;
                    break;
                case 3:
                    if (bs_getCurrentState(self) != 0xD9) {
                        hitState = 0xD9;
                        dieState = 0;
                    } else {
                        bsfirstp_startFireTimer(self);
                        hitState = 0;
                        dieState = 0;
                    }
                    break;
                default:
                    hitState = 0xDA;
                    dieState = 0xDB;
                    break;
            }
            switch (bsfirstp_takeEggDamage(self, type, marker, damage, position)) {
                case 0:
                    break;
                case 2:
                    nextState = dieState;
                    result = 2;
                    break;
                case 1:
                    nextState = hitState;
                    if (eggType == 6) {
                        _badeathmatch_updateInventory(self, 6, 1);
                        _sueggmisc_playEggEffect(position, 6);
                    }
                    result = 2;
                    break;
            }
            break;
        }
        case 0x6D: {
            f32 position[3];
            s32 other = bainterrupt_getValue(self);

            character_getCoords(other, position);
            switch (bsfirstp_takeEggDamage(self, type, other, 1, position)) {
                case 1:
                    nextState = 0xDA;
                    result = 2;
                    break;
                case 2:
                    nextState = 0xDB;
                    result = 2;
                    break;
            }
            break;
        }
        case 0x4E: {
            s32 pad[2];
            s32 marker = bainterrupt_getThirdValue(self);
            s32 damage = bainterrupt_getValue(self);
            f32 position[3];

            bainterrupt_getPosition(self, position);
            switch (bsfirstp_takeEggDamage(self, type, marker, damage, position)) {
                case 1:
                    nextState = 0xDA;
                    result = 2;
                    break;
                case 2:
                    nextState = 0xDC;
                    result = 2;
                    break;
            }
            break;
        }
        case 0x20: {
            s32 pad;
            f32 position[3];

            bainterrupt_getPosition(self, position);
            switch (bsfirstp_takeEggDamage(self, type, -1, 1, position)) {
                case 1:
                    nextState = 0xDA;
                    result = 2;
                    break;
                case 2:
                    nextState = 0xDB;
                    result = 2;
                    break;
            }
            break;
        }
        case 0x51: {
            s32 pad[3];
            f32 position[3];

            player_getPrevCoords(self, position);
            switch (bsfirstp_takeEggDamage(self, type, -1, 1, position)) {
                case 1:
                    nextState = 0xDA;
                    result = 2;
                    break;
                case 2:
                    nextState = 0xDC;
                    result = 2;
                    break;
            }
            break;
        }
        case 0x45: {
            s32 pad[3];
            f32 position[3];

            ml_vec3f_clear(position);
            if (bsfirstp_takeEggDamage(self, type, -1, 8, position)) {
                nextState = 0xDB;
                result = 2;
            }
            break;
        }
        case 0x21:
        case 0x24: {
            s32 pad[5];
            f32 position[3];

            ml_vec3f_clear(position);
            switch (bsfirstp_takeEggDamage(self, type, -1, 1, position)) {
                case 1:
                    nextState = 0xDA;
                    result = 2;
                    break;
                case 2:
                    nextState = 0xDB;
                    result = 2;
                    break;
            }
            break;
        }
    }
    bs_setInterruptResponse(self, result);
    bs_setState(self, nextState);
}

void bsfirstp_initPhysics(PlayerState* self)
{
    bsfirstp_setPhysicsMode(self,0);
}

void bsfirstp_resetPhysics(PlayerState* self)
{
    baphysics_init(self);
}

void bsfirstp_updatePhysics(PlayerState *self) {
    BsFirstP *firstp = self->firstp;

    switch (firstp->unk19C) {
        default:
            bsfirstp_resetMovementPhysics(self);
            break;
        case 2:
            bsfirstp_updateStrafeMovement(self);
            break;
        case 3:
            bsfirstp_updateCircularMovement(self);
            break;
        case 1:
            break;
    }
    bsfirstp_updateLocalVelocity(self);
}

void bsfirstp_updateLocalVelocity(PlayerState *self) {
    BsFirstP *firstp = self->firstp;
    FirstPParams *params = bsfirstp_getMoveParams(self);
    f32 *velocity;
    f32 scale;
    f32 magnitude;
    f32 pad[2];
    f32 x;

    velocity = firstp->unk1B8;
    velocity[0] = firstp->unk1D4;
    velocity[1] = 0.0f;
    velocity[2] = baphysics_get_target_horizontal_velocity(self);
    ml_vec3f_rotate_yaw(velocity, velocity, -ml_balancedNormalizeAngle_f(baphysics_get_target_yaw(self) - yaw_get(self)));
    magnitude = ml_vec2f_magnitude(velocity);
    scale = 1.0f / ml_max_f(params->maxSpeed, magnitude);
    velocity[0] *= scale;
    velocity[2] *= scale;
    velocity[3] = magnitude * scale;
    x = mlAbsF(velocity[0]);
    x = func_80013B7C(x, mlAbsF(velocity[2]));
    if (velocity[0] < 0.0f) {
        velocity[4] = x;
    } else {
        velocity[4] = -x;
    }
}

f32 bsfirstp_getMoveAngle(PlayerState *self) {
    BsFirstP *firstp = self->firstp;

    return firstp->unk1C8;
}

f32 bsfirstp_getMoveSpeed(PlayerState *self) {
    BsFirstP *firstp = self->firstp;

    return firstp->unk1C4;
}

void bsfirstp_getLocalVelocity(PlayerState *self, f32 dst[3]) {
    BsFirstP *firstp = self->firstp;

    ml_vec3f_copy(dst, firstp->unk1B8);
}

f32 bsfirstp_getSpeedRatio(PlayerState *self, f32 arg1) {
    arg1 /= bsfirstp_getMoveParams(self)->maxSpeed;
    return ml_clamp_abs_f(arg1, 1.0f);
}

typedef struct {
    u8 pad0[0x12C];
    f32 unk12C;
    u8 pad130[0x6C];
    s32 unk19C;
    f32 unk1A0[3];
    f32 unk1AC[3];
    u8 pad1B8[0x1C];
    f32 unk1D4;
    f32 unk1D8;
    f32 unk1DC;
    f32 unk1E0;
    f32 unk1E4;
} Struct_bsfirstp_61AC;

f32 func_800138D0(f32);
void bsfirstp_resetMovementPhysics(PlayerState *);

void bsfirstp_setPhysicsMode(PlayerState *self, s32 arg1) {
    Struct_bsfirstp_61AC *firstp = (Struct_bsfirstp_61AC *)self->firstp;
    FirstPParams *params = bsfirstp_getMoveParams(self);
    f32 velocity;

    switch (arg1) {
        case 0:
            baphysics_set_gravity(self, params->unk20);
            bsfirstp_resetMovementPhysics(self);
            baphysics_set_type(self, 0);
            break;
        case 1:
            baphysics_set_gravity(self, params->unk20);
            baphysics_set_type(self, 0x10);
            baphysics_set_target_horizontal_velocity(self, 0);
            break;
        case 2:
            baphysics_set_gravity(self, params->unk24);
            firstp->unk1D4 = firstp->unk1D8 = 0.0f;
            baphysics_set_type(self, 0x10);
            break;
        case 3:
            baphysics_set_gravity(self, params->unk24);
            if (firstp->unk19C != 3) {
                player_getCoords_Dupe(self, firstp->unk1A0);
                ml_vec3f_copy(firstp->unk1AC, firstp->unk1A0);
                firstp->unk1DC = 0.0f;
                velocity = baphysics_get_horizontal_velocity(self);
                firstp->unk1E4 = -func_800138D0(ml_balancedNormalizeAngle_f(self->unkC8->targetYaw - yaw_get(self) - 90.0f)) * velocity;
                firstp->unk1E0 = firstp->unk12C * params->unk44;
            }
            baphysics_set_type(self, 0x11);
            break;
    }
    firstp->unk19C = arg1;
}

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    s32 unkC;
    u8 pad10[0xC];
    f32 unk1C;
} Struct_8080633C_input;
f32 func_800F122C(f32, f32, f32);

void bsfirstp_setMoveFromInput(PlayerState *self, f32 arg1) {
    BsFirstP *firstp = self->firstp;
    FirstPParams *params = bsfirstp_getMoveParams(self);
    Struct_8080633C_input *input;
    s32 pad;
    f32 sp34;
    f32 sp30;
    f32 yaw;
    f32 velocity;

    sp34 = 1.0f - mlAbsF(bsfirstp_getTurnSpeedRatio(self)) * params->unk30;
    sp30 = 1.0f - mlAbsF(bsfirstp_getTurnSpeedRatio(self)) * params->unk40;
    velocity = func_800F122C(((Struct_8080633C_input *)firstp->moveAxis)->unk1C, params->minSpeed, params->maxSpeed) * (sp34 * arg1);
    yaw = yaw_get(self);
    baphysics_set_target_horizontal_velocity(self, velocity);
    input = (Struct_8080633C_input *)firstp->moveAxis;
    baphysics_set_target_yaw(self, yaw);
    firstp->unk1CC = params->sideSpeed * input->unk0;
    firstp->unk1CC *= sp30 * arg1;
    if (input->unkC) {
        firstp->unk1D0 = (input->unk8 > 1.0f ? input->unk8 : 1.0f) * params->unk38;
    } else {
        firstp->unk1D0 = params->unk3C;
    }
}

void bsfirstp_updateStrafeMovement(PlayerState *self) {
    BsFirstP *firstp = self->firstp;
    f32 *speed = &firstp->unk1CC;
    f32 distance[2];
    s32 pad;
    f32 remaining;
    f32 yaw;
    f32 sp30[3];
    f32 sp24[3];

    remaining = time_getUnclampedDelta() - 0.033333335f;
    distance[1] = bsfirstp_rampSpeed(&speed[2], speed[0], speed[1], 0.033333335f);
    distance[0] = bsfirstp_rampSpeed(&speed[2], speed[0], speed[1], remaining);
    bsfirstp_filterDisplacementRemainder(&distance[0], &speed[3]);
    yaw = yaw_get(self) - 90.0f;
    ml_getHorizontalOffsetByYaw(sp30, yaw, distance[0] + distance[1]);
    sp30[1] = 0.0f;
    baphysics_get_target_coords(self, sp24);
    ml_vec3f_add(sp24, sp30);
    baphysics_set_target_coords(self, sp24);
}

void bsfirstp_updateCircularMovement(PlayerState *self) {
    BsFirstP *firstp = self->firstp;
    FirstPParams *params = bsfirstp_getMoveParams(self);
    f32 yaw;
    f32 speed;
    f32 delta = time_getUnclampedDelta();
    f32 *position = self->unkC8->targetPos;
    f32 *velocity = self->unkC8->velocity;
    f32 *movement = self->unkC8->cycleVelocity;
    f32 *radius = &firstp->unk1DC;
    f32 change;
    f32 cosine;
    f32 sine;
    f32 current;

    ml_vec3f_add(firstp->unk1A0, position);
    ml_vec3f_subtract(firstp->unk1A0, firstp->unk1AC);
    radius[1] = firstp->moveAxis[0].value * params->unk44;
    change = comusic_stepTowardsDistance(radius[1] - radius[0], &radius[2], params->unk4C, params->unk50, params->unk48, delta);
    radius[0] = radius[0] + change;
    current = radius[0];
    yaw = yaw_get(self);
    speed = 6.283185f * current * (firstp->turnSpeed * 0.0027777778f);
    cosine = ml_cosf(yaw);
    sine = ml_sinf();
    firstp->unk1AC[0] = firstp->unk1A0[0] - current * cosine;
    firstp->unk1AC[1] = position[1];
    firstp->unk1AC[2] = firstp->unk1A0[2] + current * sine;
    ml_getdiff_vec3f(movement, firstp->unk1AC, position);
    ml_vec3f_copy(position, firstp->unk1AC);
    ml_getScaledVec3f(velocity, movement, 1.0f / delta);
    if (mlAbsF(radius[2]) > 30.0f) {
        speed = ml_vec2f_magnitude(velocity);
        yaw = func_80013B70(velocity[0], velocity[2], speed);
    }
    baphysics_set_target_horizontal_velocity(self, speed);
    baphysics_set_target_yaw(self, yaw);
}

void bsfirstp_resetMovementPhysics(PlayerState *self) {
    BsFirstP *firstp = self->firstp;

    baphysics_reset_horizontal_velocity(self);
    firstp->unk1D8 = 0.0f;
    firstp->unk1CC = 0.0f;
    firstp->unk1D4 = 0.0f;
}

void bsfirstp_resetPitch(PlayerState *self) {
    BsFirstP *firstp = self->firstp;

    firstp->pitch = bsfirstp_getAutoPitchAngle(self);
    firstp->pitchSpeed = 0.0f;
    firstp->unk214 = 0.0f;
}

void bsfirstp_initPitchParams(PlayerState *self) {
    BsFirstP *firstp = self->firstp;

    bcopy(&bsfirstp_getMoveParams(self)->maxPitch, &firstp->maxPitch, 0x20);
    bsfirstp_resetPitch(self);
}

/* aims up/down, limited to minPitch..maxPitch */
void bsfirstp_updatePitch(PlayerState *self) {
    BsFirstP *firstp = self->firstp;
    f32 change;
    f32 limit;
    f32 max;

    switch (firstp->stickMode) {
        case 0:
            change = bsfirstp_getRatePitchStep(self);
            break;
        case 1:
            change = bsfirstp_getPositionalPitchStep(self);
            break;
    }
    firstp->pitch = ml_balancedNormalizeAngle_f(firstp->pitch + change);
    limit = bsfirstp_getAutoPitchAngle(self);
    limit = firstp->minPitch + limit;
    max = firstp->maxPitch;
    if (firstp->pitch < limit) {
        firstp->pitch = limit;
    }
    if (firstp->pitch > max) {
        firstp->pitch = max;
    }
}

f32 bsfirstp_getRatePitchStep(PlayerState *self) {
    if (bsfirstp_isAutoPitchActive(self)) {
        return bsfirstp_getAutoPitchStep(self);
    } else {
        return bsfirstp_getManualPitchStep(self);
    }
}

/* stickMode 1: the stick position is the pitch itself */
f32 bsfirstp_getPositionalPitchStep(PlayerState *self) {
    BsFirstP *firstp = self->firstp;
    f32 angle;
    f32 stick = -firstp->aimAxis[1].curved;

    if (stick < 0.0f) {
        angle = firstp->maxPitch * stick;
    } else {
        angle = -firstp->minPitch * stick;
    }
    if (firstp->unk10) {
        angle += bsfirstp_getAutoPitchAngle(self);
    }
    firstp->targetPitch = angle;
    return ml_balancedNormalizeAngle_f(angle - firstp->pitch) / 12.0f;
}

f32 bsfirstp_getAutoPitchStep(PlayerState *self) {
    BsFirstP *firstp = self->firstp;
    f32 angle;

    firstp->targetPitch = angle = bsfirstp_getAutoPitchAngle(self);
    return ml_balancedNormalizeAngle_f(angle - firstp->pitch) / 6.0f;
}

typedef struct {
    f32 value;
    f32 curved;
    f32 range;
    s32 direction;
} Struct_bsfirstp_69FC_180;
typedef struct {
    u8 pad0[0xA8];
    s32 unkA8;
    u8 padAC[0x18];
    f32 cursorEdgeY;
    u8 padC8[0xB8];
    Struct_bsfirstp_69FC_180 aimY;
    u8 pad190[0x60];
    f32 maxPitchSpeed;
    f32 maxPitchSpeedCursor;
    f32 pitchStartTime;
    f32 pitchStartTimeCursor;
    f32 pitchStopTime;
    f32 pitchStopTimeCursor;
} Struct_bsfirstp_69FC;
f32 func_800F122C(f32, f32, f32);

/* stickMode 0: the stick or the cursor at the edge sets the pitch speed */
f32 bsfirstp_getManualPitchStep(PlayerState *self) {
    Struct_bsfirstp_69FC *firstp;
    Struct_bsfirstp_69FC_180 *temp_v1;
    f32 var_f0;
    f32 var_f2;

    firstp = (Struct_bsfirstp_69FC *)self->firstp;
    if (firstp->unkA8 == 0) {
        var_f2 = func_800F122C(-firstp->aimY.value, 0.0f, firstp->maxPitchSpeed);
        temp_v1 = (Struct_bsfirstp_69FC_180 *)(((s32)firstp ^ 0) + 0x180);
        if (temp_v1->direction != 0) {
            var_f0 = firstp->pitchStartTime / (1.0f + temp_v1->range);
        } else {
            var_f0 = firstp->pitchStopTime;
        }
    } else {
        var_f2 = func_800F122C(-firstp->cursorEdgeY, 0.0f, firstp->maxPitchSpeedCursor);
        if (firstp->cursorEdgeY != 0.0f) {
            var_f0 = firstp->pitchStartTimeCursor;
        } else {
            var_f0 = firstp->pitchStopTimeCursor;
        }
    }
    return bsfirstp_integratePitchSpeed(self, var_f2, var_f0);
}

f32 bsfirstp_integratePitchSpeed(PlayerState *self, f32 arg1, f32 arg2) {
    BsFirstP *firstp = self->firstp;
    s32 pad[2];
    f32 remaining;
    f32 sp34;
    f32 sp30;

    remaining = time_getUnclampedDelta() - 0.033333335f;
    sp34 = bsfirstp_advanceLookSpeed(&firstp->pitchSpeed, arg1, firstp->maxPitchSpeed, 0.033333335f, arg2);
    if (remaining != 0.0f) {
        sp30 = bsfirstp_advanceLookSpeed(&firstp->pitchSpeed, arg1, firstp->maxPitchSpeed, remaining, arg2);
    } else {
        sp30 = 0.0f;
    }
    bsfirstp_filterDisplacementRemainder(&sp30, &firstp->unk214);
    return sp34 + sp30;
}

void bsfirstp_linkPartners(PlayerState *self, PlayerState *other) {
    BsFirstP *self_fp = self->firstp;
    BsFirstP *other_fp = other->firstp;

    self_fp->unk64 = other->unk184;
    other_fp->unk68 = self->unk184;
}

void bsfirstp_updateGaitAnim(PlayerState *self) {
    BsFirstP *firstp = self->firstp;

    switch (bsfirstp_getGait(self, firstp->unk218)) {
        case 0:
        default:
            if (firstp->unk218) {
                bsfirstp_playBaseIdleAnim(self);
                firstp->unk218 = 0;
            }
            return;
        case 1:
            if (firstp->unk218 != 1) {
                bsfirstp_setGait(self, 1);
            }
            break;
        case 2:
            if (firstp->unk218 != 2) {
                bsfirstp_setGait(self, 2);
            }
            break;
    }
    bsfirstp_updateGaitAnimSpeed(self);
}

void bsfirstp_stateD7_init(PlayerState *arg0) {
    bsfirstp_init(arg0);
    player_setViewModelDrawEnabled(arg0, 0);
    player_setOwnViewportModelEnabled(arg0, 1);
    baphysics_reset_horizontal_velocity(arg0);
    bsfirstp_setCursorMode(arg0, 2);
    bsfirstp_setPhysicsMode(arg0, 0);
    player_setHealthHudHidden(1);
}

void bsfirstp_stateD7_end(PlayerState *self) {
    BsFirstP *firstp = self->firstp;

    if (firstp->unk64 >= 0) {
        character_checkInterrupt(firstp->unk64, 0x4F);
        firstp->unk64 = -1;
    }
    bsfirstp_resetCameraZoom(self);
    player_setViewModelDrawEnabled(self, 1);
    player_setOwnViewportModelEnabled(self, 0);
    bsfirstp_setCursorMode(self, 3);
    firstp->unk8 = -1;
    bsfirstp_updateAimMode(self);
    bsfirstp_end(self);
    player_setHealthHudHidden(0);
    _bababykaz_stopClockworkMusic(self);
}

void bsfirstp_stateD7_update(PlayerState *arg0) {
    bsfirstp_setMoveFromInput(arg0, 1.0f);
    bsfirstp_updateCamera(arg0);
}

void func_80806D90_bsfirstp(PlayerState *self) {
    BsFirstP *firstp = self->firstp;

    if (bs_getInterruptType(self) == 0x4F) {
        firstp->unk64 = -1;
        bs_setState(self, 0xCA);
        bs_setInterruptResponse(self, 2);
    } else {
        bsfirstp_checkInterrupt(self);
    }
}

s32 bsfirstp_stateD7_getScript(s32 arg0) {
    return D_8080B560_bsfirstp[arg0];
}

void bsfirstp_state139_init(PlayerState *self) {
    BsFirstP *firstp;

    bsfirstp_init(self);
    firstp = self->firstp;
    func_800A34E4(self, 0);
    player_setFirstPersonType(self, 0);
    firstp->unk0 = 0;
    firstp->unk4 = 0;
    func_800936CC(self, 3);
    bsfirstp_setPhysicsMode(self, 1);
    firstp->unk218 = 0xFF;
    bsfirstp_updateGaitAnim(self);
    _bsbabykaz_configurePlayer(self);
    bsfirstp_startCamera(self);
}

void bsfirstp_state139_end(PlayerState* self)
{
    _bsbabykaz_restorePlayer(self);
    bsfirstp_end(self);
}
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    u8 pad10[0x58];
    s32 unk68;
} Struct_80806EC4_bsfirstp;

s32 _bababykaz_getTimerCount(PlayerState *);
s32 _bababykaz_isExitRequested(PlayerState *);
s32 event_sendToActorsOfType(s32, ActorEventId, s32);
void player_setViewModelDrawEnabled(PlayerState *, s32);
void player_setOwnViewportModelEnabled(PlayerState *, s32);
s32 func_80801A98_bsfirstp(PlayerState *);
void bsfirstp_updateModelTint(PlayerState *);
void bsfirstp_interactWithNearbyCubes(PlayerState *);
void bsfirstp_updateTurn(PlayerState *);

void bsfirstp_state139_update(PlayerState *self) {
    Struct_80806EC4_bsfirstp *mem = (Struct_80806EC4_bsfirstp *)self->firstp;
    s32 sp20;

    _bsbabykaz_update();
    bsfirstp_updateModelTint(self);
    if (game_isMultiplayer()) {
        sp20 = mem->unk68;
        event_sendToActorsOfType(0x2C4, 0x75, (_bababykaz_getTimerCount(self) << 0x10) | (sp20 & 0xFFFF));
    }
    if (_bababykaz_isExitRequested(self)) {
        bs_setState(self, 0xA1);
        return;
    }
    switch (mem->unk4) {
        case 0:
            if (func_80801A98_bsfirstp(self)) {
                player_setViewModelDrawEnabled(self, 1);
                player_setOwnViewportModelEnabled(self, 1);
                bsfirstp_updateAimMode(self);
                mem->unk4++;
            }
            break;
        case 1:
            bsfirstp_updateInputAxes(self, mem->unkC);
            bsfirstp_updateCursor(self);
            bsfirstp_updateAutoPitch(self);
            bsfirstp_updatePitch(self);
            bsfirstp_updateTurn(self);
            bsfirstp_setMoveFromInput(self, 1.0f);
            bsfirstp_interactWithNearbyCubes(self);
            if (bakey_pressed(self, 9)) {
                _bsbabykaz_requestExit(self);
            }
            break;
    }
    bsfirstp_updateCamera(self);
    bsfirstp_updateGaitAnim(self);
}

void bsfirstp_updateClockworkInterrupt(PlayerState *arg0) {
    s32 event = bs_getInterruptType(arg0);

    switch (event) {
        case 0x1F:
        case 0x21:
        case 0x24:
        case 0x47:
        case 0x4E:
            _bsbabykaz_requestExit(arg0);
            bs_setInterruptResponse(arg0, 2);
            break;
        case 0x4F:
            _bsbabykaz_requestExit(arg0);
            bs_setInterruptResponse(arg0, 2);
            _batimer_set(arg0, 0, 0.0f);
            break;
        case 0x8E:
            arg0->unk160.word = 0;
            bs_setState(arg0, 0xA1);
            bs_setInterruptResponse(arg0, 2);
            _batimer_set(arg0, 0, 0.0f);
            break;
        case 0x7D:
            if (arg0->deathmatch != NULL) {
                BsFirstP *firstp = arg0->firstp;
                PlayerState *other = character_getPlayerState(firstp->unk68);
                s32 temp1 = _badeathmatch_getInterruptItem(bainterrupt_getValue(arg0));
                s32 temp2 = bainterrupt_getSecondValue(arg0);

                _badeathmatch_updateInventory(other, temp1, temp2);
            } else {
                bainterrupt_applyDefaultReaction(arg0);
            }
            break;
        case 0x5F:
            if (arg0->deathmatch != NULL) {
                BsFirstP *firstp = arg0->firstp;
                PlayerState *other = character_getPlayerState(firstp->unk68);

                bsfirstp_setEggSelectionTimer(other, bainterrupt_getFloatValue(arg0));
            }
            break;
        default:
            bainterrupt_applyDefaultReaction(arg0);
            break;
    }
}

s32 bsfirstp_state139_getScript(s32 arg0) {
    return D_8080B570_bsfirstp[arg0];
}

void bsfirstp_stateA1_end(PlayerState* self)
{
    bs_popControlFlags(self);
    _bsbabykaz_restorePlayer(self);
    bsfirstp_end(self);
}

void bsfirstp_stateA1_init(PlayerState *self) {
    bsfirstp_init(self);
    _bsbabykaz_configurePlayer(self);
    _bsbabykaz_spawnClockworkKazooie(self);
    _bababykaz_stopClockworkMusic(self);
    bs_pushControlFlags(self, 0x20);
    _batimer_set(self, 0, 0.5f);
}

void bsfirstp_stateA1_update(PlayerState *self) {
    _batimer_decrement(self, 0);
    if (_batimer_isZero(self, 0)) {
        character_startSwapState(self->unk184, _bababykaz_getPlayerIndex(self));
    }
}

s32 bsfirstp_stateA1_getScript(s32 arg0) {
    return D_8080B580_bsfirstp[arg0];
}

void bsfirstp_updateVisibility(PlayerState *self) {
    s32 sp1C;

    if (player_isFirstPersonActive() && func_800DB9B0()) {
        sp1C = 0;
    } else {
        sp1C = 1;
    }
    player_setOwnViewportModelEnabled(self, 1);
    player_setViewModelDrawEnabled(self, sp1C);
}

void bsfirstp_updateViewState(PlayerState *arg0)
{
  func_80807D48_bsfirstp(arg0);
  bsfirstp_updateInputAxes(arg0, -1);
  bsfirstp_updateCamera(arg0);
  bsfirstp_updateCursor(arg0);
  bsfirstp_updateAimMode(arg0);
  bsfirstp_updateAutoPitch(arg0);
  bsfirstp_updatePitch(arg0);
  bsfirstp_updateTurn(arg0);
  bsfirstp_updateAimAndWeaponSway(arg0);
}

s32 _ncpoddialog_isFixedViewState(s32);

void bsfirstp_updateActivationInterrupt(PlayerState *self) {
    s32 pad;
    s32 sp20;

    sp20 = 1;
    switch (bs_getInterruptType(self)) {
        case 0x62:
            if (!player_isFirstPersonActive(self)) {
                bsfirstp_activateFirstPerson(self);
                sp20 = 2;
            }
            break;
        case 0x64:
            if (player_isFirstPersonActive(self) && !game_isMultiplayer()) {
                bsfirstp_deactivateFirstPerson(self);
                baanim_playForDuration_loop(self, 0x30D, 2.0f);
                bsfirstp_loopViewModelAnim(self, 0x311, 2.0f);
                sp20 = 2;
            }
            if (_ncpoddialog_isFixedViewState(bainterrupt_getValue(self))) {
                self->unk15C.word = 1;
                sp20 = 2;
            }
            break;
        case 0x63:
            if (player_isFirstPersonActive(self)) {
                bsfirstp_deactivateFirstPerson(self);
                sp20 = 2;
            }
            break;
        default:
            bsfirstp_checkInterrupt(self);
            return;
    }
    bs_setInterruptResponse(self, sp20);
    bs_setState(self, BS_STATE_0_INVALID);
}

void bsfirstp_stateCF_end(PlayerState *arg0) {
    player_setViewModelDrawEnabled(arg0, 1);
    _bsrest_resetOrientation(arg0);
    bsfirstp_end(arg0);
}

void bsfirstp_stateCF_init(PlayerState *self) {
    if (player_isFirstPersonActive()) {
        if (func_800DB9B0()) {
            self->unk15C.word = 2;
        } else {
            self->unk15C.word = 0;
        }
    } else if (bs_getPreviousState(self) == 0xC8) {
        self->unk15C.word = 3;
    } else {
        self->unk15C.word = 1;
    }
    bsfirstp_setPhysicsMode(self, 0);
    switch (self->unk15C.word) {
        case 2:
            _bsrest_startDefault(self);
            bsfirstp_init(self);
            baanim_playForDuration_loop(self, 0x272, 2.0f);
            player_setViewModelDrawEnabled(self, 0);
            player_setOwnViewportModelEnabled(self, 1);
            break;
        case 0:
            _bsrest_startDefault(self);
            bsfirstp_init(self);
            baanim_playForDuration_loop(self, 0x272, 2.0f);
            break;
        case 1:
            _bsrest_startDefault(self);
            bsfirstp_init(self);
            break;
        case 3:
            break;
    }
}

void bsfirstp_updateVisibility(PlayerState *);
void bsfirstp_updateViewState(PlayerState *);
void bsfirstp_returnToIdle(PlayerState *);

void bsfirstp_stateCF_update(PlayerState *self) {
    switch (self->unk15C.word) {
        case 0:
        case 2:
            bsfirstp_updateVisibility(self);
            bsfirstp_updateViewState(self);
            if (_bsrest_isReleasedDefault(self)) {
                bsfirstp_returnToIdle(self);
            }
            break;
        case 1:
            bsfirstp_updateViewState(self);
            if (_bsrest_isReleasedDefault(self)) {
                bsfirstp_returnToIdle(self);
            }
            break;
        case 3:
            if (baanim_isAt(self, 0.1081f)) {
                player_setViewModelDrawEnabled(self, 1);
            }
            if (baanim_isStopped(self)) {
                baanim_playForDuration_loopStartingAt(self, 0x30D, 2.0f, 0.5036f);
                bsfirstp_playViewModelAnimFromOffset(self, 0x311, 2.0f, 0.5036f);
                anctrl_setTransitionDuration(baanim_getAnimCtrlPtr(self), 0.75f);
                anctrl_setTransitionDuration(baanim_getViewModelAnimCtrl(self), 0.75f);
                _bsrest_startDefault(self);
                self->unk15C.word = 4;
            }
            bsfirstp_updateViewState(self);
            break;
        case 4:
            bsfirstp_updateViewState(self);
            if (_bsrest_isReleasedDefault(self)) {
                bsfirstp_activateFirstPerson(self);
                bsfirstp_returnToIdle(self);
            }
            break;
    }
}

s32 bsfirstp_stateCF_getScript(s32 arg0) {
    return D_8080B590_bsfirstp[arg0];
}

void bsfirstp_stateD0_end(PlayerState *self) {
    bsfirstp_setCursorMode(self, 3);
    _bsrest_resetOrientation(self);
    bsfirstp_end(self);
}

void bsfirstp_stateD0_init(PlayerState *self) {
    bsfirstp_setCursorMode(self, 2);
    bsfirstp_init(self);
    _bsrest_startDefault(self);
    if (player_isFirstPersonActive(self)) {
        baanim_playForDuration_loopSmooth(self, 0x272, 2.0f);
    } else {
        baanim_playForDuration_loop(self, 0x30D, 2.0f);
        bsfirstp_loopViewModelAnim(self, 0x311, 2.0f);
    }
    self->unk15C.word = 0;
}

void bsfirstp_stateD0_update(PlayerState *self) {
    if (!bs_getControlState(self)) {
        self->unk15C.word = 1;
    }
    switch (self->unk15C.word) {
        case 0:
            _bsrest_isReleasedDefault(self);
            yaw_update(self);
            bsfirstp_updateViewState(self);
            break;
        case 1:
            bsfirstp_returnToIdle(self);
            break;
    }
}

s32 bsfirstp_stateD0_getScript(s32 arg0) {
    return D_8080B5A0_bsfirstp[arg0];
}

void player_setViewModelScale(PlayerState *, f32);

void bsfirstp_loadViewModel(PlayerState *self) {
    FirstPParams *params;
    FirstPViewParams *view;
    s16 sp2C[2];
    s16 sp28[2];
    s16 model;
    f32 scale;

    view = (FirstPViewParams *)bsfirstp_getViewParams();
    params = bsfirstp_getMoveParams(self);
    if (!game_isMultiplayer()) {
        if (bs_getDragonKazooieState()) {
            sp2C[0] = 0x726;
            sp2C[1] = 0x725;
            sp28[0] = 0;
            sp28[1] = 0;
        } else {
            bsfirstp_getViewModelAssets(self, 0, &sp2C[0], &sp28[0]);
        }
    } else {
        model = gcbound_getViewport(self->unk184);
        bsfirstp_getViewModelAssets(self, model, &sp2C[0], &sp28[0]);
    }
    if (game_isMultiplayer()) {
        scale = view->unk44;
    } else {
        scale = 1.0f;
    }
    player_setModelAsset(self, sp2C[0]);
    if (sp28[0]) {
        player_setModelVariant(self, sp28[0]);
    }
    player_setModelScale(self, scale);
    baanim_initViewModelAnimCtrl(self);
    func_800936CC(self, 2);
    player_setViewModel(self, sp2C[1]);
    if (sp28[1]) {
        player_setViewModelVariant(self, sp28[1]);
    }
    player_setViewModelScale(self, view->unkC);
    player_setHitSphereRadius(self, 0, params->unk0);
    player_setHitSphereRadius(self, 1, params->unk4);
}

void bsfirstp_removeViewModel(PlayerState *arg0) {
    s32 *sp24;

    sp24 = (s32 *) arg0->firstp;
    if (*sp24 != -1) {
        func_800936CC(arg0, 0);
        player_setViewModel(arg0, 0);
        player_setModelScale(arg0, 1.0f);
        baanim_freeViewModelAnimCtrl(arg0);
        player_setModelDrawEnabled(arg0, 1);
        player_setOwnViewportModelEnabled(arg0, 1);
        *sp24 = -1;
    }
}

void bsfirstp_initFirstPersonState(PlayerState *self) {
    BsFirstP *firstp = self->firstp;
    s32 character = 1;

    if (game_isMultiplayer()) {
        if (map_hasSectionFlag(0x4000)) {
            character = _gcstatusDll_getPlayerCharacter(self->unk184);
        } else {
            _gcstatusDll_setPlayerStatus(self->unk184, 1);
        }
    }
    player_setFirstPersonType(self, character);
    firstp->unk0 = character;
    firstp->unk64 = -1;
    firstp->unk68 = -1;
    firstp->unk8 = -1;
    baphysics_reset_horizontal_velocity(self);
    player_setUpdateTypes(self, 1, 0, 0, 0x10);
    bainput_enable(self, 3, 0);
}

void bsfirstp_init(PlayerState *self) {
    BsFirstP *firstp;

    if (!bs_matchesPreviousStateType(self, 5)) {
        firstp = bsfirstp_newMemory(self);
        bsfirstp_initFirstPersonState(self);
        player_setFlag(self, 8, 1);
        firstp->stickMode = 0;
        firstp->unk10 = 1;
        bsfirstp_resetCursorAim(self);
        bsfirstp_initPhysics(self);
        func_80809CD8_bsfirstp(self);
        bsfirstp_initPitchParams(self);
        bsfirstp_initTurnParams(self);
        bsfirstp_initHitSpheres(self);
        bsfirstp_resetStickAxes(self);
        func_80802BD8_bsfirstp(self);
        func_80802F00_bsfirstp(self);
        func_80809C90_bsfirstp(self);
        _bafpctrl_setState(self, 1);
        bsfirstp_resetViewMovement(self);
        bsfirstp_initFloorTint(self);
    }
}

void bsfirstp_end(PlayerState *self) {
    BsFirstP *firstp = self->firstp;

    if (!bs_matchesNextStateType(self, 5)) {
        if (firstp->unk68 >= 0) {
            character_checkInterrupt(firstp->unk68, 0x4F);
            firstp->unk68 = -1;
        }
        bsfirstp_removeViewModel(self);
        bsfirstp_resetCursorMode(self);
        bsfirstp_resetPhysics(self);
        bainput_enable(self, 3, 1);
        player_setFlag(self, 8, 0);
        func_80809CB4_bsfirstp(self);
        bsfirstp_removeHitSphereCallbacks(self);
        bsfirstp_exitFirstPerson(self);
        bsfirstp_disableModelTint(self);
        bsfirstp_freeMemory(self);
    }
}

void func_80807D48_bsfirstp(PlayerState* self)
{
    func_80802BE0_bsfirstp(self);
    bsfirstp_updateModelTint(self);
}
void bsfirstp_resetControls(PlayerState *self) {
    bsfirstp_resetIdleViewPose(self);
    bsfirstp_setAutoPitchMode(self, 1);
    bsfirstp_resetPitch(self);
    bsfirstp_setCursorMode(self, 1);
    func_80802ED4_bsfirstp(self);
    func_800A34E4(self, 0);
    player_resetDamageState(self);
}

void bsfirstp_updateFirstPersonModels(PlayerState *arg0) {
    s16 sp26;
    s16 sp24;
    s16 sp22;
    s16 sp20;

    if (player_isFirstPersonActive() != 0) {
        bsfirstp_loadViewModel(arg0);
        bsfirstp_resetControls(arg0);
        bsfirstp_resetAimVelocity(arg0);
        baphysics_init(arg0);
        player_setViewModelDrawEnabled(arg0, 1);
        player_setOwnViewportModelEnabled(arg0, 0);
        player_setModelDrawEnabled(arg0, 1);
        return;
    }
    _bapreload_getTransformationModel(arg0, TRANSFORM_A_BANJO, &sp26, &sp24);
    _bapreload_getTransformationModel(arg0, TRANSFORM_B_KAZOOIE, &sp22, &sp20);
    func_800936CC(arg0, 1);
    player_setModelAsset(arg0, (s32) sp26);
    player_setModelScale(arg0, 1.0f);
    player_setOwnViewportModelEnabled(arg0, 1);
    player_setViewModel(arg0, sp22);
    player_setViewModelScale(arg0, 1.0f);
    player_setViewModelDrawEnabled(arg0, 1);
    func_800A34E4(arg0, 1);
    baanim_initViewModelAnimCtrl(arg0);
    bsfirstp_playViewModelAnim(arg0, 0x310, 2.0f);
}

void bsfirstp_activateFirstPerson(PlayerState *arg0) {
    if (player_isFirstPersonActive() == 0) {
        player_setFirstPersonActive(arg0, 1);
        bsfirstp_updateFirstPersonModels(arg0);
    }
}

void bsfirstp_deactivateFirstPerson(PlayerState *arg0) {
    if (player_isFirstPersonActive() != 0) {
        player_setFirstPersonActive(arg0, 0);
        bsfirstp_updateFirstPersonModels(arg0);
    }
}

void bsfirstp_returnToIdle(PlayerState *self) {
    player_setFirstPersonActive(self, 1);
    bsfirstp_updateFirstPersonModels(self);
    bsfirstp_enterFirstPersonMode(self);
    bs_setState(self, BS_STATE_CA_FP_IDLE);
}

void bsfirstp_initFloorTint(PlayerState* self)
{
    bsfirstp_updateFloorTint(self);
}

void bsfirstp_updateFloorTint(PlayerState *self) {
    BsFirstP *firstp = self->firstp;

    bsfirstp_getFloorTint(self, firstp->unk6C);
    bsfirstp_setModelTintAlpha(self, 0xFF);
    bsfirstp_setModelTint(self, firstp->unk6C, firstp->unk72);
}

void bsfirstp_updateModelTint(PlayerState *self) {
    s16 color[3];
    s32 i;
    BsFirstP *firstp = self->firstp;

    bsfirstp_getFloorTint(self, color);
    for (i = 0; i < 3; i++) {
        firstp->unk6C[i] = (firstp->unk6C[i] * 3 + color[i]) >> 2;
    }
    bsfirstp_setModelTint(self, firstp->unk6C, firstp->unk72);
}

void bsfirstp_disableModelTint(PlayerState* self)
{
    player_setModelTintEnabled(self,0);
}

void bsfirstp_setModelTintAlpha(PlayerState *self, u8 arg1) {
    BsFirstP *firstp = self->firstp;

    firstp->unk72 = arg1;
}

void bsfirstp_setModelTint(PlayerState *self, s16 *arg1, u8 arg2) {
    player_setModelTintEnabled(self, 1);
    player_setModelTint(self, arg1[0], arg1[1], arg1[2], arg2);
}

void bsfirstp_getFloorTint(PlayerState *self, s16 *arg1) {
    f32 sp1C[3];

    bsfirstp_sampleFloorColor(self, sp1C);
    bsfirstp_adjustFloorTint(sp1C, 20.0f);
    bsfirstp_desaturateColor(sp1C, 0.5f);
    bsfirstp_clampColor(sp1C, arg1);
}

void bsfirstp_sampleFloorColor(PlayerState *self, f32 *color) {
    f32 position[3];
    f32 toFloor[3];
    f32 diff[3];
    f32 temp;
    f32 dot;
    f32 distance;
    s32 i;
    s32 j;
    f32 normal[3];
    f32 edge[3];
    f32 projected[3];
    u8 colors[3][4];
    s32 rgb[3][3];
    s32 pad[2];
    f32 vertices[3][3];

    color[2] = color[1] = color[0] = 255.0f;
    player_getCoords(self, position);
    if (player_getFloorProperties(self) & 0x200000) {
        return;
    }
    player_getFloorVertices(self, &vertices[0]);
    player_getGroundVertexColors(self, colors);
    for (i = 0; i < 3; i++) {
        vertices[i][1] = 0.0f;
        for (j = 0; j < 3; j++) {
            rgb[i][j] = colors[i][j];
        }
    }
    if (ml_isColorEqual(rgb[0], rgb[1]) && ml_isColorEqual(rgb[0], rgb[2])) {
        ml_vec3i_to_vec3f(&color[0], rgb[0]);
    } else {
    position[1] = 0.0f;
    ml_getdiff_vec3f(toFloor, position, vertices[0]);
    toFloor[1] = 0.0f;
    ml_getdiff_vec3f(edge, vertices[0], vertices[1]);
    edge[1] = 0.0f;
    ml_getdiff_vec3f(normal, vertices[2], vertices[1]);
    normal[1] = 0.0f;
    temp = normal[0];
    normal[0] = -normal[2];
    normal[2] = temp;
    dot = ml_vec3f_dot_product(toFloor, normal);
    if (dot == 0.0f) {
        dot = 0.1f;
    }
    temp = -(edge[0] * normal[0] + edge[1] * normal[1] + edge[2] * normal[2]) / dot;
    ml_vec3f_assign_value(projected, vertices[0][0] + toFloor[0] * temp, 0, vertices[0][2] + toFloor[2] * temp);
    ml_getdiff_vec3f(diff, projected, vertices[1]);
    distance = ml_vec3f_magnitude(diff);
    dot = distance / (ml_vec3f_magnitude(normal) + 0.01f);
    for (i = 0; i < 3; i++) {
        color[i] = rgb[1][i] + (rgb[2][i] - rgb[1][i]) * dot;
    }
    ml_getdiff_vec3f(diff, projected, vertices[0]);
    distance = ml_vec3f_magnitude(toFloor);
    dot = 1.0f - distance / (ml_vec3f_magnitude(diff) + 0.01f);
    for (i = 0; i < 3; i++) {
        color[i] = color[i] + (rgb[0][i] - color[i]) * dot;
    }
    }
}

void bsfirstp_desaturateColor(f32 *color, f32 arg1) {
    f32 average = (color[0] + color[1] + color[2]) * 0.33333334f;
    s32 i;

    for (i = 0; i < 3; i++) {
        color[i] = ml_mapNormal_f(arg1, average, color[i]);
    }
}

void bsfirstp_adjustFloorTint(f32 *color, f32 arg1) {
    f32 scale = 1.0f - arg1 * 0.00390625f;
    s32 i;

    for (i = 0; i < 3; i++) {
        color[i] = color[i] * scale + arg1;
    }
}

void bsfirstp_clampColor(f32 *src, s16 *dst) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (src[i] < 0.0f) {
            dst[i] = 0;
        } else if (src[i] > 255.0f) {
            dst[i] = 0xFF;
        } else {
            dst[i] = src[i] + 0.5f;
        }
    }
}

s32 bsfirstp_isBayonetRequested(PlayerState *self) {
    if (ability_getValue(ABILITY_1A_BEAK_BAYONET) && bakey_pressed(self, BUTTON_B)) {
        return TRUE;
    }
    return FALSE;
}

void bsfirstp_startBayonetRecoil(PlayerState *self, s32 arg1) {
    bsfirstp_setBayonetPhase(self, 3);
    bsfirstp_setMoveFromInput(self, 0.15f);
}

void _bsfirstp_getHitSpherePosition(PlayerState *, s32, s32);

void bsfirstp_setBayonetPhase(PlayerState *self, s32 arg1) {
    FirstPParams *params = bsfirstp_getMoveParams(self);
    FirstPAnimInfo *sp30;
    FirstPAnimInfo *sp2C;

    switch (arg1) {
        case 1:
            baphysics_set_target_horizontal_velocity(self, baphysics_get_target_horizontal_velocity(self) * 0.3f);
            bsfirstp_playSound(self, 8);
            bsfirstp_getBayonetAnims(self, (FirstPAnimInfo **)&sp30, (FirstPAnimInfo **)&sp2C);
            bsfirstp_playViewAnim(self, sp30->anim_id, sp30->duration);
            baanim_playForDuration_onceSmooth(self, sp2C->anim_id, sp2C->duration);
            break;
        case 2:
            baphysics_set_target_horizontal_velocity(self, 1000.0f);
            player_setHitSphereRadius(self, 2, params->unk8);
            player_setHitSphereModelPoint(self, 2, 3);
            player_setHitSpherePositionCallback(self, 2, _bsfirstp_getHitSpherePosition);
            baflag_set(self, 0x3B);
            bsfirstp_playSound(self, 9);
            break;
        case 3:
            bsfirstp_setMoveFromInput(self, 0.3f);
            if (baphysics_get_target_horizontal_velocity(self) < 0.0f) {
                baphysics_set_target_horizontal_velocity(self, 0.0f);
            }
            player_setHitSphereModelPoint(self, 2, 2);
            player_setHitSphereRadius(self, 2, 0.0f);
            baflag_clear(self, 0x3B);
            break;
    }
    self->unk15C.word = arg1;
}

void bsfirstp_beakBayonet_init(PlayerState *self) {
    bsfirstp_init(self);
    bsfirstp_updateAimMode(self);
    _bainvisible_setAlpha(self, 3, 1.0f, 1.0f, 0.4f);
    bsfirstp_setBayonetPhase(self, 1);
}

void bsfirstp_beakBayonet_end(PlayerState* self)
{
    bsfirstp_setBayonetPhase(self,0x3);
    bsfirstp_end(self);
}

void bsfirstp_setBayonetPhase(PlayerState *, s32);
void bsfirstp_updateControls(PlayerState *);

void bsfirstp_beakBayonet_update(PlayerState *self) {
    s32 next_state = 0;
    AnimCtrl *anim_ctrl = baanim_getViewModelAnimCtrl(self);

    bsfirstp_updateControls(self);
    switch (self->unk15C.word) {
        case 1:
            if (anctrl_isAt(anim_ctrl, 0.285f)) {
                bsfirstp_setBayonetPhase(self, 2);
            }
            break;
        case 2:
            baphysics_set_target_yaw(self, yaw_get(self));
            if (anctrl_isAt(anim_ctrl, 0.8f)) {
                bsfirstp_setBayonetPhase(self, 3);
            }
            break;
        case 3:
            if (anctrl_isStopped(anim_ctrl)) {
                next_state = 0xCA;
            }
            break;
    }
    bsfirstp_setBayonetExtension(self, func_80013970((ml_clamp_f(anctrl_getAnimTimer(anim_ctrl), 0.285f, 0.8f) - 0.285f) * (1.0f / 0.515f) * 180.0f));
    bs_setState(self, next_state);
}

s32 bsfirstp_beakBayonet_getScript(s32 arg0) {
    return D_8080B5B0_bsfirstp[arg0];
}

void bsfirstp_fpIdle_init(PlayerState *self) {
    BsFirstP *firstp = self->firstp;

    bsfirstp_init(self);
    firstp->unk8 = -1;
    bsfirstp_updateAimMode(self);
    self->unk160.word = 0;
    bsfirstp_playNextIdleAnim(self, 1);
    bsfirstp_setViewPoseEnabled(self, 1);
    bsfirstp_playBaseIdleAnim(self);
}

void bsfirstp_fpIdle_end(PlayerState* self)
{
    bsfirstp_end(self);
}

void bsfirstp_fpIdle_update(PlayerState* arg0)
{
	BanjoStateId temp_v0;

	func_80807D48_bsfirstp(arg0);
	bsfirstp_updateControls(arg0);
	bsfirstp_setMoveFromInput(arg0, 1.0f);
	temp_v0 = bsfirstp_getIdleNextState(arg0);
	if (temp_v0 != BS_STATE_0_INVALID)
	{
		bs_setState(arg0, temp_v0);
		return;
	}
	bsfirstp_updateIdleAnim(arg0, temp_v0);
}

s32 bsfirstp_fpIdle_getScript(s32 arg0)
{
	return D_8080B5C0_bsfirstp[arg0];
}

BanjoStateId bsfirstp_getIdleNextState(PlayerState* arg0)
{
	BanjoStateId sp1C;

	if (bsfirstp_tryStartEggFire(arg0, &sp1C) != 0)
	{
		return sp1C;
	}
	if (bsfirstp_isBayonetRequested(arg0) != 0)
	{
		return BS_STATE_D2_BEAK_BAYONET;
	}
	if (bsfirstp_getGait(arg0, 0) != 0)
	{
		return BS_STATE_D1_FP_WALK;
	}
	return BS_STATE_0_INVALID;
}

void bsfirstp_updateIdleAnim(PlayerState *arg0) {
    if (bsfirstp_isCursorAiming(arg0) == 1) {
        if (*(s32 *)((u8 *)arg0 + 0x15C) >= 2) {
            *(s32 *)((u8 *)arg0 + 0x160) = 0;
            bsfirstp_playNextIdleAnim(arg0, 1);
        }
    } else {
        switch (*(s32 *)((u8 *)arg0 + 0x15C)) {
            case 0:
                break;
            case 1:
                *(f32 *)((u8 *)arg0 + 0x16C) -= time_getUnclampedDelta();
                if (*(f32 *)((u8 *)arg0 + 0x16C) < 0.0f) {
                    bsfirstp_playNextIdleAnim(arg0, 1);
                }
                break;
            default:
                if (bsfirstp_isViewModelLooping(arg0)) {
                    bsfirstp_playNextIdleAnim(arg0, 1);
                }
                break;
        }
    }
}

void bsfirstp_initIdleAnim(PlayerState *self) {
    self->unk160.object = NULL;
    self->unk16C = 5.0f;
    bsfirstp_playNextIdleAnim(self, 0);
    bsfirstp_playBaseIdleAnim(self);
    anctrl_updateAnimation(baanim_getAnimCtrlPtr(self));
    anctrl_updateAnimation(baanim_getViewModelAnimCtrl(self));
}

typedef struct {
    s16 unk0;
    s16 unk2;
    f32 unk4;
} Struct_bsfirstp_8CAC;

void bsfirstp_playNextIdleAnim(PlayerState *arg0, s32 arg1) {
    Struct_bsfirstp_8CAC *e = (Struct_bsfirstp_8CAC *)bsfirstp_getIdleAnimList() + (*(s32 *)((u8 *)arg0 + 0x160))++;

    if (arg1) {
        bsfirstp_playViewAnim(arg0, e->unk0, e->unk4);
    } else {
        bsfirstp_playViewModelAnim(arg0, e->unk0, e->unk4);
    }
    *(s32 *)((u8 *)arg0 + 0x15C) = 2;
    if (e->unk2 & 1) {
        bsfirstp_setViewModelPlayback(arg0);
        *(s32 *)((u8 *)arg0 + 0x15C) = 0;
    }
    if (e->unk2 & 2) {
        *(f32 *)((u8 *)arg0 + 0x16C) = e->unk4;
        *(s32 *)((u8 *)arg0 + 0x15C) = 1;
    }
    e++;
    if (e->unk0 == 0) {
        *(s32 *)((u8 *)arg0 + 0x160) = e->unk2;
    }
}

void bsfirstp_playBaseIdleAnim(PlayerState *self) {
    FirstPAnimInfo *info = bsfirstp_getIdleAnim();

    baanim_playForDuration_loopSmooth(self, info->anim_id, info->duration);
}

void bsfirstp_updateAimMode(PlayerState *self) {
    BsFirstP *firstp = self->firstp;
    s32 mode = bsfirstp_isCursorAiming(self);

    if (mode != firstp->unk8) {
        firstp->unk8 = mode;
        switch (bsfirstp_isCursorAiming(self)) {
            case 0:
                bsfirstp_setPhysicsMode(self, 2);
                bsfirstp_setAutoPitchMode(self, 0);
                bsfirstp_setStickLooksUpDown(self, 0);
                bsfirstp_setTurnMode(self, 1);
                break;
            case 1:
                bsfirstp_setPhysicsMode(self, 3);
                bsfirstp_setAutoPitchMode(self, -1);
                bsfirstp_setStickLooksUpDown(self, 1);
                bsfirstp_setTurnMode(self, 2);
                break;
        }
    }
}

void bsfirstp_updateControls(PlayerState *self) {
    BsFirstP *firstp = self->firstp;

    bsfirstp_updateInputAxes(self, firstp->stickMode);
    bsfirstp_updateCamera(self);
    bsfirstp_updateCursor(self);
    bsfirstp_updateAimMode(self);
    bsfirstp_updateAutoPitch(self);
    bsfirstp_updatePitch(self);
    bsfirstp_updateTurn(self);
    bsfirstp_updateAimAndWeaponSway(self);
    bsfirstp_interactWithNearbyCubes(self);
    bsfirstp_updateFireState(self);
}

void bsfirstp_interactWithNearbyCubes(PlayerState *self) {
    s32 pad;
    f32 position[3];

    if (bakey_pressed(self, BUTTON_A)) {
        player_getCoords(self, position);
        event_sendToNearbyCubes(position, 0x6F, self->unk184);
    }
}

void bsfirstp_startKnockback(PlayerState *self) {
    Struct_bsfirstp_8F38 *firstp = (Struct_bsfirstp_8F38 *)self->firstp;
    s32 index = 0;
    s32 pad;
    f32 yaw;
    f32 position[3];
    if ((game_isMultiplayer() && (_gcstatusDll_getGameStatus() == 5)) &&
        (_gcstatusDll_getWinner() != self->unk184)) {
        index = 1;
    }
    if (!self) {
    }
    player_disableCollision(self);
    character_setControlsLocked(self->unk184, 1);
    _bababykaz_unlockControls(self);
    if (index == 0) {
        if (firstp->unkEC == 0x45) {
            index = 2;
        } else {
            switch (firstp->unkF4) {
                case 1:

                default:
                    index = 3;
                    break;

                case 2:
                    index = 4;
                    break;

                case 4:
                    index = 5;
                    break;
            }
        }
    }
    player_getCoords(self, position);
    ml_getYawBetweenIfDistinct(firstp->unkF8, position, &yaw);
    baphysics_set_target_horizontal_velocity(self, D_8080A650_bsfirstp[index].unk0);
    baphysics_set_target_yaw(self, yaw);
    baphysics_set_horizontal_velocity(self, yaw, D_8080A650_bsfirstp[index].unk0);
    baphysics_set_vertical_velocity(self, D_8080A650_bsfirstp[index].unk4);
    baphysics_set_gravity(self, D_8080A650_bsfirstp[index].unk8);
    firstp->unk10C = D_8080A650_bsfirstp[index].unkC;
    bsfirstp_setKnockbackPhase(self, 0);
    yaw_applyIdeal(self);
}

void bsfirstp_endKnockback(PlayerState *self) {
    BsFirstP *firstp = self->firstp;

    firstp->unk8 = -1;
    bsfirstp_updateAimMode(self);
    player_enableCollision(self);
    character_setControlsLocked(self->unk184, 0);
}

void bsfirstp_setKnockbackPhase(PlayerState *arg0, s32 arg1) {
    u8 *p = *(u8 **)((u8 *)arg0 + 0x188);

    switch (arg1) {
        case 0:
            player_setUpdateTypes(arg0, 1, 1, 2, 3);
            break;
        case 1:
            player_setUpdateTypes(arg0, 1, 0, 0, 0x10);
            break;
    }
    *(s32 *)(p + 0x108) = arg1;
}

void bsfirstp_updateKnockback(PlayerState *arg0) {
    u8 *p = *(u8 **)((u8 *)arg0 + 0x188);

    switch (*(s32 *)(p + 0x108)) {
        case 0:
            if (ml_timer_update((f32 *)(p + 0x10C), time_getUnclampedDelta())) {
                bsfirstp_setKnockbackPhase(arg0, 1);
            }
            break;
        case 1:
            bsfirstp_setMoveFromInput(arg0, bs_hasCurrentStateFlags(arg0, 4) ? 0.0f : D_8080A650_bsfirstp[*(s32 *)(p + 0x104)].unk10);
            break;
    }
}

void bsfirstp_updateDeathCamera(PlayerState *self) {
    f32 bone[3][3];
    AnimCtrl *animCtrl;
    f32 timer;
    void *file;
    s32 pad;
    f32 rotation[3];
    f32 position[3];
    FirstPViewParams *view;

    animCtrl = baanim_getAnimCtrlPtr(self);
    timer = anctrl_getAnimTimer(animCtrl);
    file = asset_load(anctrl_getIndex(animCtrl));
    animation_getBoneTransform(file, timer, 3, bone);
    view = (FirstPViewParams *)bsfirstp_getViewParams(self);
    player_getCoords(self, position);
    position[1] += view->unk8;
    rotation[0] = -bone[0][0];
    rotation[1] = bone[0][1] + yaw_get(self) + 180.0f;
    rotation[2] = bone[0][2];
    _ncba1p_entrypoint_6(bacamctrl_getPlayerCamera(self), position);
    _ncba1p_setTargetRotation(bacamctrl_getPlayerCamera(self), rotation);
}

void bsfirstp_fpWalk_init(PlayerState *self) {
    bsfirstp_init(self);
    bsfirstp_updateAimMode(self);
    bsfirstp_startViewAnimation(self);
    bsfirstp_setViewPoseEnabled(self, 1);
    bsfirstp_setGait(self, 0);
}

void bsfirstp_fpWalk_end(PlayerState* self)
{
    bsfirstp_end(self);
}

void bsfirstp_fpWalk_update(PlayerState *self) {
    BsFirstP *firstp = self->firstp;
    s32 nextState;

    func_80807D48_bsfirstp(self);
    bsfirstp_updateControls(self);
    bsfirstp_setMoveFromInput(self, 1.0f);
    nextState = bsfirstp_getWalkNextState(self);
    if (!nextState) {
        switch (bsfirstp_getGait(self, firstp->unk218)) {
            case 0:
                nextState = 0xCA;
                break;
            case 1:
                if (firstp->unk218 != 1) {
                    bsfirstp_setGait(self, 1);
                }
                break;
            case 2:
                if (firstp->unk218 != 2) {
                    bsfirstp_setGait(self, 2);
                }
                break;
        }
        bsfirstp_updateGaitAnimSpeed(self);
    }
    if (nextState) {
        bs_setState(self, nextState);
    }
}

s32 bsfirstp_fpWalk_getScript(s32 arg0) {
    return D_8080B5D0_bsfirstp[arg0];
}

enum bs_state_e bsfirstp_getWalkNextState(PlayerState *self) {
    enum bs_state_e next_state;

    if (bsfirstp_tryStartEggFire(self, &next_state)) {
        return next_state;
    }
    if (bsfirstp_isBayonetRequested(self)) {
        return BS_STATE_D2_BEAK_BAYONET;
    }
    return BS_STATE_0_INVALID;
}

s32 bsfirstp_getMoveState(PlayerState *self) {
    switch (bsfirstp_getGait(self, 1)) {
        case 0:
            return BS_STATE_CA_FP_IDLE;
        case 1:
        case 2:
            return 0xD1;
        default:
            return 0;
    }
}

s32 bsfirstp_getGait(PlayerState *self, s32 arg1) {
    BsFirstP *firstp = self->firstp;
    f32 *range = bsfirstp_getWalkSpeedRange(self);
    f32 speed = bsfirstp_getMoveSpeed(self);
    f32 velocity = baphysics_get_target_horizontal_velocity(self);
    f32 temp = firstp->unk1CC;
    f32 total = mlAbsF(velocity) + mlAbsF(temp);

    switch (arg1) {
        case 0:
            if (total > 0.0f) {
                return 1;
            }
            break;
        case 1:
            if (total == 0.0f && speed < range[0]) {
                return 0;
            }
            if (speed > range[1] * 1.05f) {
                return 2;
            }
            break;
        case 2:
            if (speed < range[1] * 0.95f) {
                return 1;
            }
            break;
    }
    return arg1;
}

void bsfirstp_setGait(PlayerState *self, s32 arg1) {
    BsFirstP *firstp = self->firstp;
    f32 *range = bsfirstp_getWalkSpeedRange(self, arg1);
    FirstPWalkAnim *anim;

    firstp->unk218 = arg1;
    if (arg1) {
        switch (arg1) {
            case 1:
                anim = bsfirstp_getWalkAnim(self);
                break;
            case 2:
                anim = bsfirstp_getRunAnim(self);
                break;
        }
        bsfirstp_playGaitAnimation(self, anim->anim_id, anim->unk4);
        firstp->unk21C = anim->unk4;
        firstp->unk220 = anim->unk8;
        firstp->unk224 = range[0];
        firstp->unk228 = range[1];
    }
}

void bsfirstp_updateGaitAnimSpeed(PlayerState *self) {
    BsFirstP *firstp = self->firstp;
    AnimCtrl *animCtrl = baanim_getAnimCtrlPtr(self);
    f32 velocity[3];
    f32 speed;
    s32 pad;
    f32 min;
    f32 max;
    s32 pad2;

    bsfirstp_getLocalVelocity(self, velocity);
    if (velocity[2] >= 0.0f) {
        firstp->unk219 = 1;
    } else {
        firstp->unk219 = 0;
    }
    anctrl_setDirection(animCtrl, firstp->unk219);
    speed = bsfirstp_getMoveSpeed(self);
    switch (firstp->unk218) {
        case 0:
            min = 0.0f;
            max = firstp->unk224;
            break;
        case 1:
            min = firstp->unk224;
            max = firstp->unk228;
            break;
        case 2:
            min = firstp->unk228;
            max = 1.0f;
            break;
    }
    if (min != max) {
        speed = ml_clamp_f((speed - min) / (max - min), 0.0f, 1.0f);
    } else {
        speed = 1.0f;
    }
    min = firstp->unk21C;
    max = firstp->unk220;
    anctrl_setDuration(animCtrl, (max - min) * speed + min);
    if (!map_hasSectionFlag(0x20)) {
        switch (firstp->unk218) {
            case 1:
                player_playStepAtAnimTime(self, 0.45f, 4);
                player_playStepAtAnimTime(self, 0.9f, 3);
                break;
            case 2:
                player_playStepAtAnimTime(self, 0.45f, 4);
                player_playStepAtAnimTime(self, 0.95f, 3);
                break;
        }
    }
}

void bsfirstp_startViewAnimation(PlayerState *arg0) {
    bsfirstp_playViewAnim(arg0, bsfirstp_getViewAnim(), 1.0f);
    bsfirstp_setViewModelPlayback(arg0);
}

f32 bsfirstp_getTurnSpeedRatio(PlayerState *self) {
    BsFirstP *firstp = self->firstp;
    f32 ret;

    ret = (1.0f / firstp->maxTurnSpeed) * firstp->turnSpeed;
    return ret;
}

void bsfirstp_initTurnParams(PlayerState *self) {
    BsFirstP *firstp = self->firstp;

    bcopy(&bsfirstp_getMoveParams(self)->maxTurnSpeed, &firstp->maxTurnSpeed, 0x18);
    firstp->turnMode = 0;
    firstp->turnSpeed = 0.0f;
    firstp->unk250 = 0.0f;
}

void bsfirstp_setTurnMode(PlayerState *self, s32 arg1) {
    BsFirstP *firstp = self->firstp;

    firstp->turnMode = arg1;
}

void bsfirstp_updateTurn(PlayerState *self) {
    BsFirstP *firstp = self->firstp;

    switch (firstp->turnMode) {
        case 0:
            break;
        case 1:
            bsfirstp_updateStickTurn(self);
            break;
        case 2:
            bsfirstp_updateCursorEdgeTurn(self);
            break;
    }
}

/* turns left/right with the stick */
void bsfirstp_updateStickTurn(PlayerState *self) {
    BsFirstP *firstp = self->firstp;
    BsFirstPAxis *axis = firstp->aimAxis;
    f32 target = -firstp->maxTurnSpeed * axis->curved;
    f32 acceleration;

    if (axis->direction) {
        acceleration = firstp->turnStartTime / (1.0f + axis->range);
    } else {
        acceleration = firstp->turnStopTime;
    }
    bsfirstp_applyTurnSpeed(self, target, acceleration, firstp->maxTurnSpeed);
}

/* turns left/right while the cursor is at the edge of the screen */
void bsfirstp_updateCursorEdgeTurn(PlayerState *self) {
    BsFirstP *firstp = self->firstp;
    f32 target = func_800F122C(-firstp->cursorEdge[0], 5.0f, firstp->maxTurnSpeedCursor);

    bsfirstp_applyTurnSpeed(self, target, (0.0f != firstp->cursorEdge[0]) ? firstp->turnStartTimeCursor : firstp->turnStopTimeCursor, firstp->maxTurnSpeedCursor);
}

f32 bsfirstp_advanceLookSpeed(f32 *, f32, f32, f32, f32);

void bsfirstp_applyTurnSpeed(PlayerState *self, f32 arg1, f32 arg2, f32 arg3) {
    BsFirstP *firstp;
    f32 temp;
    f32 remaining;
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    f32 yaw;

    firstp = self->firstp;
    remaining = time_getUnclampedDelta() - 0.033333335f;
    sp30 = bsfirstp_advanceLookSpeed(&firstp->turnSpeed, arg1, arg3, 0.033333335f, arg2);
    if (remaining != 0.0f) {
        sp2C = bsfirstp_advanceLookSpeed(&firstp->turnSpeed, arg1, arg3, remaining, arg2);
    } else {
        sp2C = 0.0f;
    }
    bsfirstp_filterDisplacementRemainder(&sp2C, &firstp->unk250);
    sp28 = sp30 + sp2C;
    temp = yaw_get(self);
    yaw = ml_normalizeAngle_f(temp + sp28);
    yaw_setIdeal(self, yaw);
    yaw_set(self, yaw);
}

void bsfirstp_drawIfCurrentPlayer(PlayerState *self) {
    s32 sp1C = map_getActiveViewport();

    if (camera_getViewport(self) == sp1C) {
        bsfirstp_drawViewModel(self);
    }
}

void bsfirstp_drawViewModel(PlayerState *self) {
    if (player_isModelMode(self, 2) && player_isViewModelDrawEnabled(self) && func_8009239C(self)) {
        player_drawViewModel(self, graphics_getGraphicsBuffer());
    }
}

void func_80809C90_bsfirstp(PlayerState *arg0) {
    func_8009ADF0(arg0, 0xB, 1);
}

void func_80809CB4_bsfirstp(PlayerState *arg0) {
    func_8009ADF0(arg0, 0xB, 0);
}

void func_80809CD8_bsfirstp(PlayerState* self)
{
    func_80809CF8_bsfirstp(self);
}

void func_80809CF8_bsfirstp(PlayerState *self) {
    BsFirstP *firstp = self->firstp;

    firstp->unk29C = 162.5f;
    firstp->unk264 = 0;
    firstp->unk2A0 = 8.0f;
    firstp->unk25C = 0.0f;
}

void bsfirstp_updateAutoPitch(PlayerState *self) {
    bsfirstp_updateAutoPitchMode(self);
    func_80809F74_bsfirstp(self);
    bsfirstp_findAutoPitchFloor(self);
    bsfirstp_updateAutoPitchTarget(self);
    bsfirstp_updateAutoPitchZoom(self);
}

s32 bsfirstp_isAutoPitchActive(PlayerState *self) {
    BsFirstP *firstp = self->firstp;

    return (firstp->unk254 == 1) ? TRUE : FALSE;
}

f32 bsfirstp_getAutoPitchAngle(PlayerState *self) {
    BsFirstP *firstp = self->firstp;

    return firstp->unk25C;
}

void bsfirstp_setAutoPitchMode(PlayerState *self, s32 arg1) {
    BsFirstP *firstp = self->firstp;

    if (arg1 == 0) {
        if (firstp->unk254 < 0) {
            firstp->unk254 = arg1;
            firstp->unk258 = 0;
        }
    } else {
        firstp->unk254 = arg1;
        firstp->unk258 = 0;
    }
}

f32 mlAbsF(f32);

void bsfirstp_updateAutoPitchMode(PlayerState *self) {
    BsFirstP *fp = self->firstp;
    s32 mode;
    f32 aim;
    f32 a;
    f32 b;

    if (fp->cursorAim == 1) {
        mode = 0;
        aim = fp->cursorEdge[1];
    } else {
        mode = fp->unk10;
        aim = fp->aimAxis[1].value;
    }
    switch (mode) {
        case 0:
            fp->unk254 = 0;
            break;
        case 1:
            a = mlAbsF(fp->moveAxis[1].value);
            b = mlAbsF(aim);
            if (0.01f < b) {
                if (0.5f < a) {
                    fp->unk258 = 1;
                } else {
                    fp->unk258 = 0;
                }
                fp->unk254 = 0;
            } else if (fp->unk254 == 0) {
                if (fp->unk258 != 0) {
                    if (a < 0.25f) {
                        fp->unk254 = 1;
                    }
                } else if (0.75f < a) {
                    fp->unk254 = 1;
                }
            }
            break;
    }
}

s32 mapModel_checkFloorCollision(f32 *, f32 *, f32 *, s32);

Struct_bsfirstp_9EF8 *bsfirstp_findFloorAtPoint(f32 *arg0, f32 *arg1, f32 *arg2) {
    f32 tmp[3];

    ml_vec3f_copy(tmp, arg0);
    tmp[1] += 300.0f;
    ml_vec3f_copy(arg1, arg0);
    arg1[1] += -300.0f;
    return (Struct_bsfirstp_9EF8 *)mapModel_checkFloorCollision(tmp, arg1, arg2, 0x08020020);
}

void func_80809F74_bsfirstp(PlayerState *self) {
    BsFirstP *firstp = self->firstp;
    Struct_bsfirstp_254 *zoom = (Struct_bsfirstp_254 *)&firstp->unk254;
    f32 normal[3];
    f32 rotation[3];
    f32 yaw;
    s32 flags;

    flags = player_getFloorProperties(self);
    yaw = yaw_get(self);
    player_getFloorNormal(self, normal);
    if (ml_getSlopeRotation(rotation, normal, yaw, 1.0f) && !(flags & 0x8000000)) {
        zoom->unk1C = -rotation[0];
        if (flags & 0x10000000) {
            zoom->unk18 = 3;
        } else {
            zoom->unk18 = 1;
        }
    } else {
        zoom->unk1C = 0.0f;
        if (flags & 0x10000000) {
            zoom->unk18 = 2;
        } else {
            zoom->unk18 = 0;
        }
    }
}

void bsfirstp_findAutoPitchFloor(PlayerState *self) {
    BsFirstP *firstp = self->firstp;
    Struct_bsfirstp_254 *zoom = (Struct_bsfirstp_254 *)&firstp->unk254;
    f32 position[3];
    f32 direction[3];
    f32 distance;
    Struct_bsfirstp_9EF8 *floor;
    s32 flag;
    f32 diff[3];

    player_getCoords_Dupe(self, position);
    distance = zoom->unk48;
    direction[0] = ml_sin2f(yaw_get(self));
    direction[1] = 0.0f;
    direction[2] = ml_cos2f();
    ml_vec3f_scaled_sum(zoom->unk20, position, direction, distance);
    floor = bsfirstp_findFloorAtPoint(zoom->unk20, zoom->unk2C, zoom->unk38);
    if (floor) {
        flag = floor->unk8 & 0x10000000;
        zoom->unk14 = 1;
        if (ml_vec2f_magnitude_sq(zoom->unk38) > 0.01f) {
            if (flag) {
                zoom->unk50 = 3;
            } else {
                zoom->unk50 = 1;
            }
        } else {
            if (flag) {
                zoom->unk50 = 2;
            } else {
                zoom->unk50 = 0;
            }
        }
    } else {
        zoom->unk14 = 0;
        zoom->unk50 = 0;
    }
    ml_getdiff_vec3f(diff, zoom->unk2C, position);
    distance = ml_vec2f_magnitude(diff);
    zoom->unk44 = ml_clamp_abs_f(ml_balancedNormalizeAngle_f(func_80013B7C(diff[1], distance)), 30.0f);
}

void bsfirstp_updateAutoPitchTarget(PlayerState *self) {
    BsFirstP *firstp = self->firstp;
    Struct_bsfirstp_254 *zoom = (Struct_bsfirstp_254 *)&firstp->unk254;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 mode = zoom->unk18;
    s32 state = zoom->unk50;

    b = mode == 3;
    a = b;
    if (!b) {
        b = mode == 2;
    }
    c = state == 3;
    if (c && !b) {
        zoom->unk14 = 0;
    }
    d = c;
    if (!c) {
        d = state == 2;
    }
    if (!d & a) {
        zoom->unk14 = 0;
    }
    if (zoom->unk14) {
        zoom->unk8 = zoom->unk44;
    } else if (zoom->unk48 == 25.0f && zoom->unkC >= 5) {
        zoom->unk8 = zoom->unk1C;
    }
}

void bsfirstp_updateAutoPitchZoom(PlayerState *self) {
    BsFirstP *firstp = self->firstp;
    Struct_bsfirstp_254 *zoom = (Struct_bsfirstp_254 *)&firstp->unk254;

    switch (zoom->unkC) {
        case 0:
            zoom->unk4C *= 0.5f;
            if (zoom->unk4C < 1.0f) {
                zoom->unk4C = 1.0f;
            }
            break;
        case 1:
            break;
        default:
            zoom->unk4C *= 2.0f;
            if (zoom->unk4C > 32.0f) {
                zoom->unk4C = 32.0f;
            }
            break;
    }
    if (zoom->unk14 != 0) {
        zoom->unk48 += zoom->unk4C;
        if (zoom->unk48 > 300.0f) {
            zoom->unk48 = 300.0f;
        }
    } else {
        zoom->unk48 -= 8.0f;
        if (zoom->unk48 < 25.0f) {
            zoom->unk48 = 25.0f;
        }
    }
    if (zoom->unk10 == zoom->unk14) {
        zoom->unkC++;
    } else {
        zoom->unkC = 0;
        zoom->unk10 = zoom->unk14;
    }
    if (zoom->unkC >= 5 && zoom->unk14 == 0) {
        zoom->unk48 = 25.0f;
    }
}
