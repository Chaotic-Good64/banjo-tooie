#ifndef __CORE2_1ECE0B0_H__
#define __CORE2_1ECE0B0_H__

#include "ba/playerstate.h"
#include "player.h"
#include "vector.h"
#include "ba/yaw.h"
#include "transformations.h"
#include "core2/1E82660.h"
#include "core2/1E66990.h"
#include "core2/1E6B900.h"
#include "core2/1E7BFA0.h"
#include "core2/1E7AB30.h"
#include "core2/1EB2840.h"
#include "core2/1ECD170.h"
#include "core2/1E691A0.h"
#include "core2/1E78BF0.h"
#include "core2/1EC8070.h"
#include "core2/1E78BF0.h"
#include "core2/1E7BFA0.h"
#include "core2/1EDA900.h"
#include "core2/1E6F080.h"
#include "core2/1E75920.h"
#include "core2/1E72EA0.h"
#include "core2/1E71B00.h"
#include "core2/1E72180.h"
#include "core2/1E67DA0.h"
#include "core2/1E77A20.h"
#include "core2/1E75620.h"
#include "core2/1E78170.h"
#include "core2/1E76360.h"
#include "core2/1E80A70.h"
#include "core2/1E6B700.h"
#include "core2/1E68670.h"
#include "core2/1EAE6C0.h"
#include "ba/motor.h"
#include "ba/shoes.h"
#include "ba/anim.h"
#include "ba/key.h"
#include "ba/stick.h"
#include "ba/drone.h"
#include "ba/cough.h"
#include "pl/camera.h"
#include "ba/invisible.h"
#include "ba/hold.h"
#include "bs/babykaz.h"
#include "ba/snowball.h"
#include "pl/su.h"
#include "ba/data.h"

#include "su/restart.h"
#include "gl/cutDll.h"

#include <ultra64.h>

#include "core2/1E75710.h"

typedef enum
{
	ALLOW_TREXLARGE = 1 << (TRANSFORM_13_TREXLARGE + 0x1F),
	ALLOW_TREXSMALL = 1 << (TRANSFORM_12_TREXSMALL + 0x1F),
	ALLOW_CLOCKWORK = 1 << (TRANSFORM_11_CLOCKWORK + 0x1F),
	ALLOW_VAN = 1 << (TRANSFORM_10_VAN + 0x1F),
	ALLOW_DETONATOR = 1 << (TRANSFORM_F_DETONATOR + 0x1F),
	ALLOW_GOLDENGOLIATH = 1 << (TRANSFORM_E_GOLDENGOLIATH + 0x1F),
	ALLOW_MUMBO = 1 << (TRANSFORM_D_MUMBO + 0x1F),
	ALLOW_SUB = 1 << (TRANSFORM_C_SUB + 0x1F),
	ALLOW_KAZOOIE = 1 << (TRANSFORM_B_KAZOOIE + 0x1F),
	ALLOW_BANJO = 1 << (TRANSFORM_A_BANJO + 0x1F),
	ALLOW_FIRSTPERSON = 1 << (TRANSFORM_9_FIRSTPERSON + 0x1F),
	ALLOW_STONY = 1 << (TRANSFORM_8_STONY + 0x1F),
	ALLOW_WASHINGMACHINE = 1 << (TRANSFORM_7_WASHINGMACHINE + 0x1F),
	ALLOW_BEE = 1 << (TRANSFORM_6_BEE + 0x1F),
	ALLOW_SNOWBALL = 1 << (TRANSFORM_2_SNOWBALL + 0x1F),
	ALLOW_BK = 1 << (TRANSFORM_1_BK + 0x1F)
}AllowedTransformation;
typedef struct {
    u8 transform;
    u8 unk1;
    u8 unk2;
    u8 pad3;
    f32 unk4[3];
    f32 unk10[3];
    u8 unk1C;
    u8 unk1D;
    u8 pad1E[2];
    u8 unk20;
    u8 unk21;
    s16 homeMap;
    f32 currentPos[3]; //This is the position the character was last switched from
    f32 currentRot[3];
} MultiCharData; //Each character instance has this

typedef struct {
    u8 unk0;
    s8 unk1;
    s8 unk2;
} unkStructD_80135520;

typedef enum
{
    SPLIT_STATE_INVALID = 0,
    SPLIT_STATE_NOTSPLIT = 1,
    SPLIT_STATE_SPLIT = 2,
    SPLIT_STATE_TALON_TORPEDO = 3
}SPLITUP_STATUS;

typedef struct {
    u8 splitStatus;
    u8 unk1;
	u8 unk2;
	u8 unk3;
	u8 unk4;
	u8 unk5;
	u8 unk6;
	u8 unk7;
	f32 soloBanjoSpawn[3];
    f32 unk14;
    f32 soloKazSpawn[3];
    s32 splitUpMap; //8013551C
} unkStructD_801354F8;

typedef struct {
    PlayerState* unk0[8];
    u8 unk20[8];
    PlayerState* unk28[2];
    u8 pad30[0x48 - 0x30];
    u8 unk48;
    u8 unk49;
    u8 unk4A;
    u8 pad4B[0x50 - 0x4B];
    s16 unk50;
    s16 unk52;
} Unk80135490;

void character_addVelocityToPosition(s32, f32*);
void character_resetDrone(s32);
void character_setDroneCallback(s32 arg0, void* arg1, ActorMarker* arg2);
void character_droneToPositionAtSpeed(s32, f32*,f32);
void character_droneToPositionInTime(s32, f32*, f32);
void character_droneToPositionAtAverageSpeed(s32, f32*, f32);
void character_setCameraOverrideState(s32, s32);
void character_clearCameraOverrideState(s32);
s32 func_800F4B4C(s32);
s32 character_canPerformAction(u32, u32, s32);
s32 character_canStartAction(u32, u32, s32);
s32 func_800F4BE4(s32);
void character_popControlFlags(s32);
void character_pushControlFlags(s32, u32);
void character_affectCurrentHealth(s32, s32);
void character_pushOutOfBoxAtSpeed(s32, f32*, f32*, f32*, f32*);
s32 character_pushOutOfSphere(s32, f32*, f32, f32);
void character_drawAll(GraphicsBuffers*);
void character_drawPlayersByDistance(GraphicsBuffers*);
void character_resetAllModelStates(void);
void func_800F51A8(void);
void character_drawFirstPersonView();
s32 character_getActionForTarget(s32, ActorMarker*);
void character_getTargetAction(s32,s32);
s32 character_getCount(void);
AnimCtrl* character_getAnimCtrl(s32);
void func_800F53A4(s32);
PlayerState* character_getPlayerState(s32 arg0);
PlayerState* character_getPlayerStateBounded(s32 arg0);
TransformationId character_getTransform(s32);
s32 character_getTransformBit(s32);
f32 character_statetimer_get(s32, BaStateTimerId);
//Get the character control index
u32 character_getActiveIndex(void);
s32 character_getControllerIndex(s32);
f32 character_getModelScale(s32);
s32 character_getCurrentHealth(s32);
s32 character_getMaxHealth(s32);
ActorMarker* character_getFloorMarker(s32);
s32 character_getFloorProperties(s32);
f32 character_getGroundHeight(s32);
s32 character_getFloorSurfaceType(s32);
ActorMarker* character_getHeldMarker(s32 charIndex);
PropId character_getHeldProp(s32 charIndex);
void character_getFirstHitSpherePosition(s32, f32*);
s32 character_getWallFlags(s32);
s32 character_getMaxCharacters();
void character_getCoords(s32, f32[3]);
void character_getBodyPointPosition(s32, s32, f32[3]);
void character_getCoords3s(s32, s32[3]);
f32 character_getPitch(s32);
s32 character_getControlState(s32);
#ifndef MERGE_OWN_character_getRotation
void character_getRotation(s32, f32[3]);
#endif
f32 character_getBodyBounds(s32, f32[3]);
f32 character_getBoundingSphere(s32, f32*);
void func_800F5D44(s32, f32*);
void character_get_velocity_vec3f(s32, f32*);
void character_getPendingCoords(s32, f32*);
s32 character_getCameraIndex(s32);
f32 character_getYaw(u32);
s32 character_pressButtonB(s32);
s32 character_clearButtonB(s32);
void character_applySwapControlState(s32, s32);
s32 character_createNew(s32);
void character_incrementInventByProp(s32, PropId);
void character_showInventByProp(s32, PropId);
s32 character_getInventByProp(s32, PropId);
s32 func_800F6438(u32);
s32 character_canReadInput(s32);
s32 character_includedInTransformMask(s32 characterIndex, AllowedTransformation transformationType);
s32 character_isHorizontallyStopped(u32);
s32 character_isFacingPosition(s32, f32*, f32);
s32 character_isSelected(s32);
s32 character_isInState(u32);
int character_isFlying();
int func_800F6774(u32);
//Does the character match the given transformation type
s32 character_isUsingDrone(s32);
s32 character_isInFirstPersonView();
s32 character_isInFirstPersonState(s32);
int character_isSwimmingDeep(s32);
int character_isStableOnFloor(s32);
s32 character_isInToxicWater(s32);
int character_isUsingWonderwing(s32);
s32 character_isDestroyingClockwork(void);
s32 character_isInFirstPersonCamera(s32);
int character_isLargeSnowball(s32);
s32 character_existsAtIndex(s32);
s32 character_hasStateInterruptHandler(s32 arg0);
s32 character_isStable(s32);
s32 character_inLedgeState(s32);
s32 character_isUninterruptible(u32);
s32 character_isUncontrolled(s32);
s32 character_isClockworkSpaceClear(f32*);
s32 character_inTaxiState(u32);
s32 character_isUsingClockworkEgg(s32);
s32 character_isDroneSubstate(s32);
s32 character_isInSpecialState(u32);
s32 character_tryPickupPropInHorizontalRange(s32 arg0, f32* arg1, f32 arg2, s32 arg3, s32 arg4);
int character_hasLanded(u32);
void character_remove(s32);
void character_interruptWithValues(u32, s32, s32);
s32 character_interruptWithPosition(u32, s32, f32*);
s32 character_tryLaunchToPosition(s32, f32[3], f32, f32, s32);
void character_launchToPosition(u32, f32[3]);
s32 character_interruptWithMarkerAndPosition(s32, ActorMarker*, f32[3]);
//The moving object is moved towards/away from the target
s32 character_startDroneLaunch(s32 moving, f32* target, f32 verticalSpeed, f32 horizontalSpeed);
s32 character_tryDamageInterrupt(s32 arg0, s32 arg1, s32 arg2);
s32 character_tryActorDamageInterrupt(s32, s32, ActorMarker*);
s32 func_800F7A2C(s32, s32, f32*);
s32 character_tryLaunchDamageInterrupt(s32, f32*, f32, f32);
s32 character_checkInterrupt(s32, u32);
s32 character_checkInterruptWithMarker(s32, s32, ActorMarker*);
s32 func_800F4BE4(s32);
s32 character_checkInterruptWithFloat(s32, s32, f32);
s32 character_checkInterruptWithValue(s32 arg0, s32 arg1, s32 arg2);
s32 character_checkInterruptWithTwoValues(u32, s32, s32, s32);
s32 character_checkInterruptWithPosition(s32, s32, f32*);
s32 character_checkInterruptWithPositionAndFloat(s32, s32, f32*, f32);
s32 func_800F7E3C(s32, s32);
void character_setTransformation(s32, TransformationId);
void character_statetimer_set(s32, BaStateTimerId, f32);
void character_startLadderClimb(s32, f32*, f32*, f32, s32, s32, f32);
void character_startPoleClimb(u32, f32*, f32*, f32, s32, s32);
void character_setControlsLocked(u32, s32);
int character_isControlsLocked(s32);
int character_areButtonsLocked(s32);
void character_setSelected(u32);
void character_setFlag(s32, u32);
void character_switchSelectedTo(s32);
void character_setHeldOffsets(s32, f32, f32);
void func_800F8268(s32, s32, s32);
void character_warpToPosition(s32, f32*);
void character_markForRemoval(s32);
void character_setControlState(s32, s32);
void character_setControlStateWithPosition(s32, s32, f32*);
void character_setRotation(s32, f32*);
void character_setPendingCoords(s32, f32*);
void character_setIdealRotation(s32, f32*);
void character_setLastSelected(s32, TransformationId);
void character_defragAll(void);
void character_setControlStatePosition(s32, f32*);
void character_checkAllInterrupts();
MultiCharData* transform_getMultiChar(TransformationId);
s32 bs_multiCharSetData(MultiCharData*, s32);
TransformationId character_getSplitTransformation(void);
MapId bs_getSoloSpawnPos(TransformationId, f32[3]);
f32 character_getSoloSpawnYaw();
MapId transform_multiCharGetMap(TransformationId);
s32 character_isSplitActive(void);
s32 func_800F8B7C();
SPLITUP_STATUS bs_getSplitStatus();
void character_spawnStoredForMap(void);
void character_setCameraFromStored(s32, MultiCharData*);
void character_freeStoredCharacters();
void bs_multiCharSetup();
void character_eraseStoredData(s32);
void bs_multiCharCreate(s32);
void bs_setSoloSpawnPos(TransformationId, f32[3]);
void character_setSoloSpawnYaw(f32);
void func_800F90F8(s32);
void func_800F9104(s32);
void func_800F9110(s32);
void bs_setSplitStatus(SPLITUP_STATUS);
void func_800F9178();
s32 func_800F9184(void);
// Might take in a PlayerState *
void character_updateSwapInitialization(void);
void character_defragStoredData(void);
s32 character_getFlightStorageMode(s32);
TransformationId character_getReturnTransformation(void);
void bs_getActiveCharAndTransform(s32*, TransformationId*);
int character_setSwapState(s32);
s32 character_isSwapInProgress(void);
s32 func_800F99FC();
s32 character_resetSwapState();
void character_initSwapState(void);
void character_startSwap();
void character_finishSwapState();
void character_returnToKazooie();
void character_returnToClockworkEgg();
void character_removeClockworkEgg();
void character_stopTalonTorpedo(void);
void character_updateSwapState(void);


#endif // __CORE2_1ECE0B0_H__