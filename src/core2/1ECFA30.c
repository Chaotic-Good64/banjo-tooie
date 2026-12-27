#include "core2/1ECE0B0.h"
extern Unk80135490 D_80135490;
extern u8 D_801354DA;
extern Vector* D_801354F0;
extern u32 D_801354DC;
extern unkStructD_801354F8 D_801354F8;
extern s8 D_801354B0;
extern unkStructD_80135520 D_80135520;
extern u8 D_8012762C;
extern u8 D_801354B8[];
extern u8 D_801354D9;
extern u8 D_80135521;
extern u8 D_80135522;
extern u8 D_80135498;
void character_runFuncOnAll(void (*arg0)(PlayerState*));
void transformation_destroy(TransformationId arg0);
void character_addVelocityToPosition(s32 arg0, f32* arg1);
void character_affectCurrentHealth(s32 charIndex,s32 a1);
void character_setAttachmentCallback(s32 arg0);
void character_resetDrone(s32 arg0);
void func_800F49A8(s32 arg0,s32 arg1);
void character_setDroneCallback(s32 arg0,void* arg1,ActorMarker* arg2);
void func_800F4A00(s32 arg0, s32 arg1);
void character_setDroneTargetPosition(s32 arg0,f32* arg1);
void character_droneToPositionAtSpeed(s32 arg0, f32* arg1, f32 arg2);
void character_droneToPositionInTime(s32 arg0, f32* arg1, f32 arg2);
void character_droneToPositionAtAverageSpeed(s32 arg0, f32* arg1, f32 arg2);
void character_setCameraOverrideState(s32 arg0,s32 arg1);
void character_clearCameraOverrideState(s32 arg0);
s32 func_800F4B4C(s32 arg0);
s32 character_canPerformAction(u32 a0, u32 a1, s32 a2);
s32 character_canStartAction(u32 arg0, u32 arg1, s32 arg2);
s32 func_800F4BE4(s32 arg0);
s32 func_800F4C24(s32 arg0);
void character_popControlFlags(s32 arg0);
void character_pushControlFlags(s32 arg0,u32 arg1);
void character_pushOutOfBox(s32 arg0, s32 arg1, s32 arg2);
void character_pushOutOfBoxAroundPoint(s32 arg0, Vec3f* arg1, f32 arg2, f32 arg3, f32 arg4);
void character_pushOutOfBoxAtSpeed(s32 arg0, f32* arg1, f32* arg2, f32* arg3, f32* arg4);
void character_pushOutOfCylinder(s32 arg0, f32 *arg1, f32 arg2, f32 arg3, f32 arg4);
s32 character_pushOutOfSphere(s32 arg0, f32* arg1, f32 arg2, f32 arg3);
void func_800F4F98(s32 arg0);
void character_interruptClockworkEgg(void);
void character_drawAll(GraphicsBuffers* arg0);
void character_drawPlayersByDistance(GraphicsBuffers* arg0);
void character_resetAllModelStates(void);
void func_800F51A8(void);
void character_drawFirstPersonView(void);
void character_transformPoint(s32 arg0, s32 arg1, s32 arg2);
void character_setStateAndControl(s32 arg0, s32 arg1);
s32 func_800F5268(s32 arg0);
s32 character_getActionForTarget(s32 arg0, ActorMarker* arg1);
void character_getTargetAction(s32 arg0,s32 arg1);
s32 character_getCount(void);
AnimCtrl* character_getAnimCtrl(s32 arg0);
void func_800F53A4(s32 arg0);
PlayerState* character_getPlayerState(s32 arg0);
PlayerState* character_getPlayerStateBounded(s32 arg0);
TransformationId character_getTransform(s32 arg0);
s32 character_getTransformBit(s32 arg0);
void character_getClimbBase_pos(s32 arg0,f32* arg1);
f32 character_statetimer_get(s32 arg0, BaStateTimerId arg1);
u32 character_getActiveIndex(void);
s32 character_getControllerIndex(s32 charIndex);
void character_getCylinderSize(s32 arg0, f32* arg1, f32* arg2, f32* arg3);
f32 character_getModelScale(s32 arg0);
s32 character_getCurrentHealth(s32 arg0);
s32 character_getMaxHealth(s32 arg0);
ActorMarker* character_getFloorMarker(s32 arg0);
s32 character_getFloorProperties(s32 arg0);
f32 character_getGroundHeight(s32 arg0);
void func_800F5654(s32 arg0);
void character_getFloorNormal(s32 arg0,f32 arg1[3]);
s32 character_getFloorSurfaceType(s32 arg0);
ActorMarker* character_getHeldMarker(s32 charIndex);
PropId character_getHeldProp(s32 charIndex);
u32 character_getHeldActorId(s32 charIdx);
void character_getHitSphere(s32 charIdx, s32 arg1, s32 arg2);
void character_getHitSphereCount(s32 charIdx);
void character_getFirstHitSpherePosition(s32 charIdx, f32* arg1);
s32 character_getWallFlags(s32 arg0);
void character_getBounds(s32 arg0,f32* arg1, f32* arg2);
s32 character_getMaxCharacters(void);
void func_800F58A0(s32 arg0);
void character_getMovementDelta(s32 arg0,f32* arg1);
s32 func_800F58F8(s32 arg0);
s32 func_800F5924(s32 arg0);
void character_getCylinderVerticalBounds(s32 arg0, f32* arg1, f32* arg2, f32* arg3);
void character_getPackMode(s32 arg0);
void character_getCoords(s32 charIdx,f32* a1);
void character_getBodyPointPosition(s32 charIdx, s32 arg1, f32* arg2);
void character_getCoords3s(s32 charIdx, s32* arg1);
f32 func_800F5AD0(s32 arg0);
f32 character_getPitch(s32 arg0);
s32 character_getControlState(s32 arg0);
void character_getRotation(s32 arg0, f32 arg1[3]);
f32 character_getBodyBounds(s32 arg0, f32 arg1[3]);
void character_getPlayerBoundingSphere(s32 arg0,f32* arg1);
f32 character_getBoundingSphere(s32 arg0, f32* arg1);
f32 character_getSnowballSize(s32 arg0);
void character_getMoveCategory(s32 arg0);
f32 character_bastickGetAngle(s32 arg0);
f32 character_bastickGetDistance(s32 arg0);
s32 character_getMovementMode(s32 arg0);
void func_800F5D44(s32 arg0, f32* arg1);
void character_get_velocity_vec3f(s32 arg0, f32* arg1);
void character_getPendingCoords(s32 arg0, f32* arg1);
void character_getIdealRotation(s32 arg0, Vec3f* arg1);
void func_800F5E24(s32 arg0);
void func_800F5E50(s32 arg0);
void character_getWaterSurfaceHeight(s32 arg0);
void character_getCameraViewport(s32 arg0);
s32 character_getCameraIndex(s32 arg0);
f32 character_getYaw(u32 arg0);
f32 character_getYawIdeal(s32 arg0);
f32 character_getCoordVertical(s32 charIndex);
s32 character_pressButtonB(s32 arg0);
s32 character_clearButtonB(s32 arg0);
void character_pressButtonA(s32 arg0);
void func_800F604C(PlayerState* arg0, s32 arg1);
void character_applySwapControlState(s32 arg0, s32 arg1);

s32 character_addInFreeSlot(s32 arg0) {
    s32 i = 0;
    s32 temp;

    for(i=0;i<8;i++) 
    {
        if (D_80135490.unk0[i] == NULL) 
        {
            temp = gcbound_addCharacter(i, arg0, -1);
            gcbound_getCharacterViewport(temp);
            gcbound_getCameraPosition(i);
            gcbound_getCamera(i);
            D_80135490.unk0[i] = player_new(i);
            D_80135490.unk20[i] = 0;
            bakey_setControllerIndex(D_80135490.unk0[i], temp);
            return i;
        }
    } 
    return 0;
}

s32 func_800F61E4(void) {
    character_addInFreeSlot(-1);
}

s32 func_800F6204(s32 arg0) {
    return character_addInFreeSlot(arg0);
}

s32 character_createNew(s32 arg0) {
    f32 sp3C[3];
    s32 i;

    for(i = 0;i<8;i++)
    {
        PlayerState* newPlayer;
        PlayerState* refPlayer;
        s32 temp;
        if (D_80135490.unk0[i] == NULL)
        {
            refPlayer = D_80135490.unk0[arg0];
            temp = gcbound_addCharacter(i, bakey_getControllerIndex(refPlayer), -1);
            newPlayer = player_new(i);
            D_80135490.unk0[i] = newPlayer;
            bakey_setControllerIndex(newPlayer, temp);
            player_getCoords_Dupe(refPlayer, sp3C);
            player_resetToPosition(newPlayer, sp3C);
            yaw_setIdeal(newPlayer, yaw_getIdeal(refPlayer));
            yaw_applyIdeal(newPlayer);
            gcbound_setCameraEnabled(2, 2);
            return i;
        }
    }
    return 0;
}

PlayerState* character_createPlayer(s32 arg0, s32 arg1, f32* arg2) 
{
    PlayerState* newPlayer;

    gcbound_addCharacter(arg0, arg1, gcbound_addViewport());
    newPlayer = player_new(arg0);
    D_80135490.unk0[arg0] = newPlayer;
    bakey_setControllerIndex(newPlayer, arg1);
    player_resetToPosition(newPlayer, arg2);
    gcbound_setCameraEnabled(2, 2);
    return newPlayer;
}

void character_incrementInventByProp(s32 arg0, PropId arg1)
{
    inventory_incrementByProp(D_80135490.unk0[arg0],arg1);
}

void character_consumeHeldProp(s32 arg0)
{
    player_consumeHeldProp(D_80135490.unk0[arg0]);
}

void character_showInventByProp(s32 arg0, PropId arg1)
{
    inventory_showValueByProp(D_80135490.unk0[arg0],arg1);
}

s32 character_getInventByProp(s32 arg0, PropId prop)
{
    return inventory_getValueByProp(D_80135490.unk0[arg0],prop);
}

s32 func_800F6438(u32 arg0) {
    if (D_80135490.unk0[arg0] == NULL) {
        return 0;
    }

    return player_isUpdateEnabled(D_80135490.unk0[arg0]);
}

s32 character_canReadInput(s32 arg0)
{
    return player_canReadInput(D_80135490.unk0[arg0]);
}

//Tranformation Type is a bitfield so you can check multiple transformations at once
s32 character_includedInTransformMask(s32 characterIndex, AllowedTransformation transformationType)
{
    return character_getTransformBit(characterIndex) & transformationType ? 1 : 0;
}

void func_800F64DC(s32 arg0) {
    PlayerState* sp1C;

    sp1C = D_80135490.unk0[arg0];
    bs_hasStateFlags(sp1C, bs_getCurrentState(sp1C), 0x400000);
}

s32 character_isHorizontallyStopped(u32 arg0) {
    PlayerState* sp1C;
    sp1C = D_80135490.unk0[arg0];
    if (baphysics_get_target_horizontal_velocity(sp1C) == 0.0f) {
        return 1;
    }
    if (bs_getCurrentState(sp1C) == BS_STATE_1_IDLE) {
        return 1;
    }
    return bs_hasCurrentStateFlags(sp1C, 0x1000);
}

s32 character_inClimbingState(s32 arg0) {
    PlayerState* sp1C;
    sp1C = D_80135490.unk0[arg0];
    return bs_getStateType(sp1C, bs_getCurrentState(sp1C)) == BS_STATETYPE_A_CLIMB;
}

s32 character_isSelected(s32 arg0) {
    s32 var_v0;

    if (D_8012762C == 0x1B) {
        var_v0 = 1;
    } else {
        var_v0 = arg0 == D_801354DC;
    }
    return var_v0;
}

s32 character_isCoughingEnabled(s32 arg0) {
    return _bacough_getMode(D_80135490.unk0[arg0]) == 2;
}

s32 func_800F6634(s32 arg0) 
{
	return 0;
}

int character_isInControlState(s32 arg0) {
    PlayerState* temp_a0;

    temp_a0 = D_80135490.unk0[arg0];
    return player_isModelDrawEnabled(temp_a0) != 0 && bs_hasControlFlags(temp_a0, 1) != 0;
}

s32 func_800F6690(s32 charIndex)
{
    return player_isOwnViewportModelEnabled(D_80135490.unk0[charIndex]);
}

s32 character_isFacingPosition(s32 charIndex, f32* arg1, f32 arg2) {
    return player_isFacingPosition(D_80135490.unk0[charIndex], arg1, arg2);
}

s32 character_isInState(u32 charIndex) {
    return bs_getCurrentState(D_80135490.unk0[charIndex]) == 0x6F;
}

int character_isFlying(s32 arg0) {
    PlayerState* temp_a0;

    temp_a0 = D_80135490.unk0[arg0];
    return bs_matchesCurrentStateType(temp_a0, BS_STATETYPE_9_FLYING) != 0 || player_hasFlightFlag(temp_a0) != 0;
}

int func_800F6774(u32 arg0) {
    return character_isUncontrolled(arg0) == 0 &&
        character_areButtonsLocked(arg0) == 0 &&
        character_isUsingDrone(arg0) == 0 &&
        character_isUninterruptible(arg0) == 0 &&
        map_isInputLocked() == 0;
}

void func_800F67EC(s32 arg0) {
    PlayerState* sp1C;
    sp1C = D_80135490.unk0[arg0];
    bs_hasStateFlags(sp1C, bs_getCurrentState(sp1C), 0x200);
}

s32 character_canInterrupt(s32 arg0) {
    if (character_isUncontrolled(arg0) != 0) {
        return 0;
    }
    if (character_canReadInput(arg0) == 0) {
        return 0;
    }
    if (player_getDamageState(D_80135490.unk0[arg0]) == 3) {
        return 0;
    }
    if (character_hasStateInterruptHandler(arg0) == 0) {
        return 0;
    }
    return 1;
}

s32 character_isUsingDrone(s32 arg0) {
    PlayerState* sp1C;
    sp1C = D_80135490.unk0[arg0];
    if (bs_hasCurrentStateFlags(sp1C, 8) != 0) {
        return _badrone_getState(sp1C) == 1;
    }
    return 0;
}

s32 character_isInFirstPersonView(s32 arg0) {
    return baflag_isTrue(D_80135490.unk0[arg0], BA_FLAG_17_FIRST_PERSON_VIEW);
}

s32 character_isInFirstPersonState(s32 arg0)
{
    return player_inFirstPState(D_80135490.unk0[arg0]);
}

int character_isSwimmingDeep(s32 arg0) {
    PlayerState* temp_a0;
    s32 pad;
    f32 sp1C;

    temp_a0 = D_80135490.unk0[arg0];
    sp1C = player_getWaterHeight(temp_a0);
    return ((sp1C - player_getCoordVertical(temp_a0)) > 4.0f) != 0 && (player_getCollisionGroundFlags(temp_a0) & 0x2000) != 0;
}

int character_isStableOnFloor(s32 arg0) {
    PlayerState* sp1C;

    sp1C = D_80135490.unk0[arg0];
    return (player_isStable(sp1C) != 0) && (player_floorHasGivenProperty(sp1C, 0x2000) != 0);
}

s32 character_isInToxicWater(s32 arg0) {
    PlayerState* sp1C;
    s32 var_v1;

    sp1C = D_80135490.unk0[arg0];
    if (player_inWater(sp1C) == 0) {
        return 0;
    }
    if ((player_getCollisionGroundFlags(sp1C) & 0x22000) == 0x22000) {
        var_v1 = 1;
    } else {
        var_v1 = 0;
    }
    return var_v1;
}

int character_isUsingWonderwing(s32 charIndex) {
    BanjoStateId temp_v0;

    temp_v0 = bs_getCurrentState(D_80135490.unk0[charIndex]);
    return temp_v0 == BS_STATE_1B_WONDERWING_IDLE || temp_v0 == BS_STATE_1C_WONDERWING_WALK || temp_v0 == BS_STATE_1D_WONDERWING_JUMP || temp_v0 == BS_STATE_1E_WONDERWING_EXIT || temp_v0 == BS_STATE_1A_WONDERWING_START || temp_v0 == 0xA4 || temp_v0 == 0xA5;
}

s32 character_isDestroyingClockwork(void) {
	return D_801354DA;
}

s32 character_isInFirstPersonCamera(s32 arg0) {
    if (character_isInFirstPersonView(arg0) != 0) {
        return 1;
    }
    return _ncba1p_getState(bacamctrl_getPlayerCamera(D_80135490.unk0[arg0])) == 3;
}

int character_isLargeSnowball(s32 arg0) {
    PlayerState* sp1C;

    sp1C = D_80135490.unk0[arg0];
    return (player_getTransformation(sp1C) == TRANSFORM_2_SNOWBALL) && (player_getCurrentHealth(sp1C) >= 5);
}

s32 character_existsAtIndex(s32 arg0) {
    if ((arg0 >= 0) && (arg0 < 8) && (D_80135490.unk0[arg0] != NULL)) {
        return 1;
    }
    return 0;
}

s32 character_hasStateInterruptHandler(s32 arg0) {
    PlayerState* sp1C;

    sp1C = D_80135490.unk0[arg0];
    return func_8009CB44(sp1C, bs_getCurrentState(sp1C)) != 0;
}

s32 character_isStable(s32 arg0)
{
    return player_isStable(D_80135490.unk0[arg0]);
}

s32 character_inLedgeState(s32 arg0) {
    PlayerState* sp1C;

    sp1C = D_80135490.unk0[arg0];
    return bs_getStateType(sp1C, bs_getCurrentState(sp1C)) == BS_STATETYPE_2_LEDGE;
}

s32 character_isUninterruptible(u32 arg0) {
    if (bs_hasCurrentStateFlags(D_80135490.unk0[arg0], 4) != 0) {
        return 1;
    }
    if (character_isSplitActive() != 0) {
        return 1;
    }
    return 0;
}

s32 character_isUncontrolled(s32 arg0)
{
    return bs_isUncontrolled(D_80135490.unk0[arg0]);
}

int character_isUncontrolledAndLocked(s32 arg0) {
    PlayerState* sp1C;

    sp1C = D_80135490.unk0[arg0];
    return (bs_isUncontrolled(sp1C) != 0) && (bs_hasCurrentStateFlags(sp1C, 0x10) != 0);
}

s32 character_inBanSackState(s32 arg0) {
    PlayerState* sp1C;

    sp1C = D_80135490.unk0[arg0];
    return bs_getStateType(sp1C, bs_getCurrentState(sp1C)) == BS_STATETYPE_12_BANSACK;
}

s32 character_isClockworkSpaceClear(f32* arg0)
{
    return _bsbabykaz_isSpaceClear(arg0);
}

void func_800F6E00(s32 arg0) {
    PlayerState* sp1C;

    sp1C = D_80135490.unk0[arg0];
    bs_hasStateFlags(sp1C, bs_getCurrentState(sp1C), 0x100000);
}

s32 character_inBanShackState(s32 arg0) {
    PlayerState* sp1C;

    sp1C = D_80135490.unk0[arg0];
    return bs_getStateType(sp1C, bs_getCurrentState(sp1C)) == BS_STATETYPE_13_BANSHACK;
}

void func_800F6E80(s32 arg0)
{
    func_800A336C(D_80135490.unk0[arg0]);
}

s32 character_isUsingDroneState(s32 arg0) {
    PlayerState* sp1C;

    sp1C = D_80135490.unk0[arg0];
    if (bs_hasCurrentStateFlags(sp1C, 8) != 0) {
        return _badrone_getState(sp1C) == 9;
    }
    return 0;
}

s32 character_isMotionless(s32 arg0) {
    f32 sp2C[3];
    f32 sp20[3];
    PlayerState* sp1C;

    sp1C = D_80135490.unk0[arg0];
    if (_badata_entrypoint_14(sp1C) == 0) {
        return 1;
    }
    character_getMovementDelta(arg0, sp2C);
    if (sp2C[0] != 0.0f || sp2C[2] != 0.0f) {
        return 0;
    }
    if (character_isStable(arg0) == 0) {
        return 0;
    }
    character_get_velocity_vec3f(arg0, sp20);
    if (character_getFloorProperties(arg0) & 0x8000) {
        if (sp20[1] < 0.0f && sp20[1] >= -1.0f) {
            return 1;
        }
        return 0;
    }
    if (sp20[1] != -1.0f) {
        return 0;
    }
    return 1;
}

s32 character_inStiltState(s32 arg0) {
    PlayerState* sp1C;
    PlayerState* temp_a0;
    sp1C = D_80135490.unk0[arg0];
    return bs_getStateType(sp1C, bs_getCurrentState(sp1C)) == BS_STATETYPE_8_STILT;
}

s32 character_getShoeType(s32 arg0) {
    PlayerState* sp1C;
    sp1C = D_80135490.unk0[arg0];
    if (bs_hasCurrentStateFlags(sp1C, 0x80) != 0) {
        return _bashoes_getType(sp1C) == SHOETYPE_TURBO_TRAINER ? 2 : 1;
    }
    return 0;
}

s32 character_inTaxiState(u32 arg0) {
    return bs_matchesCurrentStateType(D_80135490.unk0[arg0], BS_STATETYPE_E_TAXIPACK);
}

s32 func_800F70EC(s32 arg0) {
    return player_getDamageState(D_80135490.unk0[arg0]) != 3;
}

s32 character_isNotUsingDrone(s32 arg0) {
    return bs_hasCurrentStateFlags(D_80135490.unk0[arg0], 8) == 0;
}

s32 character_isUsingClockworkEgg(s32 arg0) {
    return player_getCurrentEggType(D_80135490.unk0[arg0]) == 7;
}

s32 character_isDroneSubstate(s32 arg0) {
    PlayerState* sp1C;
    sp1C = D_80135490.unk0[arg0];
    if (bs_hasCurrentStateFlags(sp1C, 8) != 0) {
        return _badrone_getState(sp1C) == 0xE;
    }
    return 0;
}

s32 character_isInSpecialState(u32 arg0)
{
    return func_8008E37C(D_80135490.unk0[arg0]);
}

s32 character_tryPickupPropInHorizontalRange(s32 charIndex, f32* point, f32 dist, s32 arg3, s32 arg4) 
{
    PlayerState* sp1C;
    sp1C = D_80135490.unk0[charIndex];
    if ((dist < 0.0f) || (player_within_horiz_dist(sp1C, point, dist) != 0))
	{
        return player_tryPickupProp(sp1C, arg3, arg4);
    }
    return 0;
}

s32 character_tryPickupPropInVerticalRange(s32 arg0, f32* arg1, f32 arg2, f32 arg3, s32 arg4, s32 arg5) {
    if (player_isInVerticalRange(D_80135490.unk0[arg0], arg1, arg3) != 0) {
        return character_tryPickupPropInHorizontalRange(arg0, arg1, arg2, arg4, arg5);
    }
    return 0;
}


int character_hasLanded(u32 arg0) {
    PlayerState* sp1C;

    sp1C = D_80135490.unk0[arg0];
    return (func_8009640C(sp1C) != 0) || (baflag_isTrue(sp1C, 0x26) != 0);
}

//Delete Clockwork
void character_destroyClockwork(void) {
    D_801354DA = 1;
    transformation_destroy(TRANSFORM_11_CLOCKWORK);
    transformation_destroy(0);
    D_801354DA = 0;
}

void character_clearCharacterActor(s32 arg0) {
    if (D_80135490.unk0[arg0] != NULL) {
        player_clearCharacterActor(D_80135490.unk0[arg0]);
    }
}

void character_learnAbility(s32 arg0, s32 arg1) {
    ability_setValueAndNotify(arg1, 1);
}

void _basetup_initPlayer(PlayerState*);

s32 character_initAll(s32 arg0) {
    s32 i;
    s32 count;
    s32 a;
    s32 b;
    s32 controller;
    s32 pad;

    D_80135490.unk4A = 0;
    D_80135490.unk49 = 0;
    for (i = 0; i < 8; i++) {
        D_80135490.unk0[i] = NULL;
        D_80135490.unk20[i] = 0;
    }
    D_80135490.unk52 = -1;
    D_80135490.unk50 = D_80135490.unk52;
    character_setSelected(0);
    if (func_800DB9B0() == 0 && _glcutDll_isTransitionActive() == 0 && character_isSwapInProgress() == 0) {
        for (i = 0; i < arg0; i++) {
            func_800F61E4();
        }
    }
    character_spawnStoredForMap();
    count = 0;
    for (i = 0; i < character_getMaxCharacters(); i++) {
        if (character_existsAtIndex(i) != 0) {
            count++;
        }
    }
    if (count == 0) {
        character_setTransformation(func_800F61E4(), 4);
    }
    if (bs_getSplitStatus() == SPLIT_STATE_SPLIT) {
        a = _character_findCharOfTransform(TRANSFORM_A_BANJO);
        b = _character_findCharOfTransform(TRANSFORM_B_KAZOOIE);
        if (a != -1 && b != -1) {
            if (character_isSelected(b) != 0) {
                controller = b;
            } else if (character_isSelected(a) != 0) {
                controller = a;
            } else {
                controller = _character_findCharOfTransform(TRANSFORM_11_CLOCKWORK);
            }
            character_switchSelectedTo(controller);
        }
    }

    for (i = 0; i < 8; i++) {
        if (D_80135490.unk0[i] != NULL) {
            _basetup_initPlayer(D_80135490.unk0[i]);
        }
    }
}

void character_remove(s32 arg0) {
    if (D_801354D9 != 0) {
        character_markForRemoval(arg0);
        return;
    }
    event_sendToAllActors(0xB5, arg0);
    player_destroy(D_80135490.unk0[arg0]);
    gcbound_removeCharacter(arg0);
    D_80135490.unk0[arg0] = NULL;
	D_80135490.unk20[arg0] = 0;
}

void character_playMotorSound(s32 arg0, f32 arg1, f32 arg2, f32 arg3) {
    _bamotor_play(D_80135490.unk0[arg0], arg1, arg2, arg3);
}

void character_interruptWithValues(u32 arg0, s32 arg1, s32 arg2) {
    PlayerState* sp1C;
    sp1C = D_80135490.unk0[arg0];
    bainterrupt_setValue(sp1C, (s32) arg1);
    bainterrupt_setSecondValue(sp1C, (s32) arg2);
    bs_checkInterrupt(sp1C, 0x7D);
}

s32 character_interruptWithMarker(s32 arg0, s32 arg1, ActorMarker* arg2) {
    PlayerState* sp1C;

    sp1C = D_80135490.unk0[arg0];
    bainterrupt_setValue(sp1C, arg1);
    bainterrupt_setMarker(sp1C, arg2);
    return bs_checkInterrupt(sp1C, 0x24) == 2;
}

s32 character_interruptWithPosition(u32 arg0, s32 arg1, f32* arg2) {
    PlayerState* sp1C;
    sp1C = D_80135490.unk0[arg0];
    bainterrupt_setValue(sp1C, arg1);
    bainterrupt_setPosition(sp1C, arg2);
    return bs_checkInterrupt(sp1C, 0x23) == 2;
}

s32 character_tryLaunchToPosition(s32 arg0, f32* arg1, f32 arg2, f32 arg3, s32 arg4) {
    s32 sp24;
    PlayerState* temp_s0;

    temp_s0 = D_80135490.unk0[arg0];
    if (arg4 != 0) {
        sp24 = 0x98;
    } else {
        sp24 = 0x2D;
    }
    bainterrupt_setFloatValue(temp_s0, arg2);
    bainterrupt_setSecondFloat(temp_s0, arg3);
    bainterrupt_setValue(temp_s0, 0xE);
    bainterrupt_setPosition(temp_s0, arg1);
    return bs_checkInterrupt(temp_s0, sp24) == 2;
}

void character_launchToPosition(u32 arg0, f32* arg1) {
    character_tryLaunchToPosition(arg0, arg1, 840.0f, -1500.0f, 0);
}

void func_800F7814(s32 arg0, s32 arg1) {
    character_tryLaunchToPosition(arg0, arg1, 840.0f, -1500.0f, 1);
}


void character_launchToPositionWithParams(s32 arg0, s32 arg1, f32 arg2, f32 arg3) {
    character_tryLaunchToPosition(arg0, arg1, arg2, arg3, 0);
}

s32 character_interruptWithMarkerAndPosition(s32 arg0, ActorMarker* arg1, f32* arg2) {
    PlayerState* sp1C;
    sp1C = D_80135490.unk0[arg0];
    bainterrupt_setPosition(sp1C, arg2);
    bainterrupt_setMarker(sp1C, arg1);
    return bs_checkInterrupt(sp1C, 0x66) == 2;
}

void character_interruptWithValue(s32 arg0,s32 arg1)
{
    character_checkInterruptWithValue(arg0,0x17,arg1);
}

s32 character_startDroneLaunch(s32 arg0, f32* arg1, f32 arg2, f32 arg3) {
    PlayerState* temp_s0;

    temp_s0 = D_80135490.unk0[arg0];
    bainterrupt_setFloatValue(temp_s0, arg2);
    bainterrupt_setSecondFloat(temp_s0, arg3);
    bainterrupt_setValue(temp_s0, 0xE);
    bainterrupt_setPosition(temp_s0, arg1);
    return bs_checkInterrupt(temp_s0, 0x68) == 2;
}

void func_800F796C(s32 arg0,s32 arg1)
{
    character_tryDamageInterrupt(arg0,arg1,0x1);
}

s32 character_tryDamageInterrupt(s32 arg0, s32 arg1, s32 arg2) {
    PlayerState* sp1C;
    sp1C = D_80135490.unk0[arg0];
    bainterrupt_setValue(sp1C, arg1);
    bainterrupt_setSecondValue(sp1C, arg2);
    return bs_checkInterrupt(sp1C, 0x1F) == 2;
}

s32 character_tryActorDamageInterrupt(s32 arg0, s32 arg1, ActorMarker* arg2) {
    PlayerState* sp1C;
    sp1C = D_80135490.unk0[arg0];
    bainterrupt_setValue(sp1C, arg1);
    bainterrupt_setMarker(sp1C, arg2);
    return bs_checkInterrupt(sp1C, 0x21) == 2;
}


s32 func_800F7A2C(s32 arg0, s32 arg1, f32* arg2) {
    PlayerState* sp1C;

    sp1C = D_80135490.unk0[arg0];
    bainterrupt_setValue(sp1C, arg1);
    bainterrupt_setPosition(sp1C, arg2);
    return bs_checkInterrupt(sp1C, 0x20) == 2;
}

s32 character_tryPositionalDamageInterrupt(s32 arg0, s32 arg1, s32 arg2, s32 arg3, f32* arg4) {
    PlayerState* temp_s0;

    temp_s0 = D_80135490.unk0[arg0];
    func_8009AD38(temp_s0, arg1);
    bainterrupt_setValue(temp_s0, arg2);
    bainterrupt_setSecondValue(temp_s0, arg3);
    bainterrupt_setPosition(temp_s0, arg4);
    return bs_checkInterrupt(temp_s0, 0x4E) == 2;
}

void func_800F7AF4(s32 arg0, s32 arg1) {
    character_tryLaunchDamageInterrupt(arg0, arg1, 840.0f, -1500.0f);
}

s32 character_tryLaunchDamageInterrupt(s32 arg0, f32* arg1, f32 arg2, f32 arg3) {
    PlayerState* temp_s0;

    temp_s0 = D_80135490.unk0[arg0];
    bainterrupt_setFloatValue(temp_s0, arg2);
    bainterrupt_setSecondFloat(temp_s0, arg3);
    bainterrupt_setValue(temp_s0, 0x10);
    bainterrupt_setPosition(temp_s0, arg1);
    return bs_checkInterrupt(temp_s0, 0x2E) == 2;
}

s32 character_checkInterrupt(s32 arg0,u32 a1)
{
    return bs_checkInterrupt(D_80135490.unk0[arg0],a1);
}


s32 character_checkInterruptWithMarker(s32 arg0, s32 arg1, ActorMarker* arg2) {
    PlayerState* sp1C;

    sp1C = D_80135490.unk0[arg0];
    bainterrupt_setMarker(sp1C, arg2);
    return bs_checkInterrupt(sp1C, arg1);
}

s32 character_checkInterruptWithFloat(s32 arg0, s32 arg1, f32 arg2) {
    PlayerState* sp1C;

    sp1C = D_80135490.unk0[arg0];
    bainterrupt_setFloatValue(sp1C, arg2);
    return bs_checkInterrupt(sp1C, arg1);
}

s32 character_checkInterruptWithValue(s32 arg0, s32 arg1, s32 arg2) {
    PlayerState* sp1C;

    sp1C = D_80135490.unk0[arg0];
    bainterrupt_setValue(sp1C, arg2);
    return bs_checkInterrupt(sp1C, arg1);
}

s32 character_checkInterruptWithTwoValues(u32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    PlayerState* sp1C;

    sp1C = D_80135490.unk0[arg0];
    bainterrupt_setValue(sp1C, arg2);
    bainterrupt_setSecondValue(sp1C, arg3);
    return bs_checkInterrupt(sp1C, arg1);
}

s32 character_checkInterruptWithPosition(s32 arg0, s32 arg1, f32* arg2) {
    PlayerState* sp1C;

    sp1C = D_80135490.unk0[arg0];
    bainterrupt_setPosition(sp1C, arg2);
    return bs_checkInterrupt(sp1C, arg1);
}

s32 character_checkInterruptWithPositionAndFloat(s32 arg0, s32 arg1, f32* arg2, f32 arg3) {
    PlayerState* sp1C;
    PlayerState* temp_a0;

    sp1C = D_80135490.unk0[arg0];
    bainterrupt_setPosition(sp1C, arg2);
    bainterrupt_setFloatValue(sp1C, arg3);
    return bs_checkInterrupt(sp1C, arg1);
}

s32 character_checkInterruptWithPositionAndValue(s32 arg0, s32 arg1, f32* arg2, s32 arg3) {
    PlayerState* sp1C;
    
    sp1C = D_80135490.unk0[arg0];
    bainterrupt_setPosition(sp1C, arg2);
    bainterrupt_setValue(sp1C, arg3);
    return bs_checkInterrupt(sp1C, arg1);
}

s32 character_interruptWithMarkerAndValue(s32 arg0, ActorMarker* arg1, s32 arg2) {
    PlayerState* sp1C;

    sp1C = D_80135490.unk0[arg0];
    bainterrupt_setValue(sp1C, arg2);
    bainterrupt_setMarker(sp1C, arg1);
    return bs_checkInterrupt(sp1C, 0x48) == 2;
}

s32 func_800F7E3C(s32 arg0, s32 arg1) {
    return character_checkInterruptWithValue(arg0, 0x84, arg1) == 2;
}

void character_setTransformation(s32 arg0, TransformationId arg1) {
    PlayerState* sp1C;

    sp1C = D_80135490.unk0[arg0];
    player_setTransformation(sp1C, arg1);
    player_updateTransformationModel(sp1C);
}

void character_startSplineCamera(s32 arg0, s32 arg1) {
    if (arg1 != 0) {
        bacamctrl_startSplineMode(D_80135490.unk0[arg0]);
    }
}

void character_statetimer_set(s32 arg0, BaStateTimerId arg1, f32 arg2) {
    bastatetimer_set(D_80135490.unk0[arg0], arg1, arg2);
}



void character_startLadderClimb(s32 charIndex, f32* bottom, f32* top, f32 thickness, s32 arg4, s32 arg5, f32 ladderAngle) {
    PlayerState* player;

	player = D_80135490.unk0[charIndex];
    player_startLadderClimb(player, bottom, top, thickness, arg4, arg5, ladderAngle);
}


void character_startPoleClimb(u32 charIndex, f32* bottom, f32* top, f32 thickness, s32 arg4, s32 arg5) {
    PlayerState* player;

	player = D_80135490.unk0[charIndex];
    player_startPoleClimb(player, bottom, top, thickness, arg4, arg5);
}

void character_setControlsLocked(u32 arg0, s32 arg1) {
    PlayerState* sp1C;

    sp1C = D_80135490.unk0[arg0];
    if (arg1 != 0) {
        bakey_setAllLocks(sp1C, 1);
        bastick_func_8009F18C(sp1C, 1);
    } else {
        bakey_setAllLocks(sp1C, 0);
        bastick_func_8009F18C(sp1C, 0);
    }
}

int character_isControlsLocked(s32 arg0) {
    s32 sp24;
    PlayerState* temp_s0;
    s32 var_a1_2;

    temp_s0 = D_80135490.unk0[arg0];
    sp24 = bakey_areAllButtonsLocked(temp_s0) != 0 || bakey_isAllLocked(temp_s0) != 0;
    var_a1_2 = bastick_func_8009F1A4(temp_s0) != 0 ||  bastick_func_8009EEF8(temp_s0) != 0;
    return sp24 != 0 && var_a1_2 != 0;
}

int character_areButtonsLocked(s32 arg0) {
    s32 sp24;
    s32 temp_v1;
    PlayerState* sp1C;

    sp1C = D_80135490.unk0[arg0];
    sp24 = bakey_areAllButtonsLocked(sp1C);
    temp_v1 = bastick_func_8009F1A4(sp1C);
    return sp24 != 0 && temp_v1 != 0;
}

void character_setSelected(u32 arg0) {
	D_801354DC = arg0;
}

void character_setFlag(s32 arg0, u32 arg1) {
    PlayerState* sp1C;
    s32 var_a2;

    sp1C = D_80135490.unk0[arg0];
    if (arg1 != 0) {
        var_a2 = 0;
    } else {
        var_a2 = 1;
    }
    player_setFlag(sp1C, 1, var_a2);
}

void character_switchSelectedTo(s32 arg0)
{
    character_setSelected(arg0);
    gcbound_selectViewport(arg0);
}
void character_setStateFlag(s32 arg0, s32 arg1)
{
    player_setModelDrawEnabled(D_80135490.unk0[arg0], arg1);
}

void func_800F817C(s32 arg0, s32 arg1)
{
    player_setOwnViewportModelEnabled(D_80135490.unk0[arg0], arg1);
}

void character_setCurrentHealth(s32 arg0)
{
    player_setCurrentHealth(D_80135490.unk0[arg0]);
}

void character_setForcedRotation(s32 arg0)
{
    _bafpctrl_setForcedRotation(D_80135490.unk0[arg0]);
}

void func_800F8200(s32 arg0,s32 arg1)
{
    player_setUpdatesPaused(D_80135490.unk0[arg0],arg1);
}

void character_setHeldOffsets(s32 arg0, f32 arg1, f32 arg2) {
    _bahold_setOffsets(D_80135490.unk0[arg0], arg1, arg2);
}

void func_800F8268(s32 arg0,s32 a1, s32 a2)
{
    func_800A38F0(D_80135490.unk0[arg0],a1,a2);
}

void character_warpToPosition(s32 arg0,f32* a1)
{
    player_resetToPosition(D_80135490.unk0[arg0],a1);
}
void character_markForRemoval(s32 arg0) {
	D_80135490.unk20[arg0] = 1;
}


void character_setControlState(s32 arg0,s32 arg1)
{
    player_setControlState(D_80135490.unk0[arg0],arg1);
}

void character_setControlStateWithPosition(s32 arg0, s32 arg1, f32* arg2)
{
    player_setControlStateWithPosition(D_80135490.unk0[arg0],arg1,arg2);
}

void character_setRotation(s32 arg0,f32* a1)
{
    player_setRotation(D_80135490.unk0[arg0],a1);
}

void character_setSplitDuoState(s32 arg0, s32 arg1) {
    _baduo_setState(D_80135490.unk0[arg0], 3);
}

void character_findPropPosition(s32 arg0)
{
    player_findPropPosition(D_80135490.unk0[arg0]);
}

void func_800F83B8(s32 arg0)
{
    func_800A3514(D_80135490.unk0[arg0]);
}

void character_set_vertical_velocity(s32 arg0, f32 arg1) {
    baphysics_set_vertical_velocity(D_80135490.unk0[arg0], arg1);
}

void character_setPendingCoords(s32 arg0, f32* arg1)
{
    player_setPendingCoords(D_80135490.unk0[arg0],arg1);
}

void character_setIdealRotation(s32 arg0, f32* arg1) {
    PlayerState* temp = D_80135490.unk0[arg0];
    bapitch_setIdeal(temp, arg1[0]);
    yaw_setIdeal(temp, arg1[1]);
    baroll_setIdeal(temp, arg1[2]);
}

void character_setScale(s32 arg0, f32 arg1) {
    baphysics_setFrameSpeedScale(D_80135490.unk0[arg0], arg1);
}

void character_floorHasProperty(s32 arg0,s32 arg1)
{
    player_floorHasGivenProperty(D_80135490.unk0[arg0],arg1);
}

void character_updateAll(void) {
    f32 out1; // sp6C
    f32 out2; // sp68
    f32 out3; // sp64
    f32 buf1[3]; // sp58
    s32 j;
    s32 i;
    s32 result;
    s32 newTransform;
    s32 k;

    for (i = 0; i < 8; i++) {
        if (D_80135490.unk0[i] == NULL) {
            continue;
        }
        if (func_800F5924(i) == 0) {
            continue;
        }
        character_getCoords(i, buf1);
        character_getCylinderVerticalBounds(i, &out1, &out2, &out3);
        for (j = 0; j < 8; j++) {
            if (D_80135490.unk0[j] == NULL) {
                continue;
            }
            if (i == j) {
                continue;
            }
            if (func_800F58F8(j) == 0) {
                continue;
            }
            character_pushOutOfCylinder(j, buf1, out1, out2, out3);
        }
    }

    D_80135490.unk49 = 1;

    //Loop through all of the active characters and trigger their update functions
    for (k = 0; k < 8; k++) 
    {
        if (D_80135490.unk0[k] != NULL) 
        {
            player_update(D_80135490.unk0[k]);
        }
    }

    D_80135490.unk49 = 0;
    character_updateSwapInitialization();

    result = character_getActiveIndex();
    newTransform = character_getTransform(result);
    if (D_80135490.unk50 != -1
        && (result != D_80135490.unk50 || newTransform != D_80135490.unk52)
        && transformation_isTransitionActive() == 0) {
        player_requestHealthHudSwitch(newTransform);
    }

    for (k = 0; k < 8; k++) {
        if (D_80135490.unk20[k] != 0) {
            character_remove(k);
        }
    }

    D_80135490.unk50 = result;
    D_80135490.unk52 = newTransform;
}

void character_setLastSelected(s32 arg0, TransformationId arg1) {
    D_80135490.unk50 = arg0;
    D_80135490.unk52 = arg1;
}

void character_defragAll(void) {
    PlayerState* temp;
    PlayerState** ptr;
    PlayerState** end;

    ptr = D_80135490.unk0; end = (PlayerState**) &D_801354B0;
    do {
        if (*ptr != NULL) {
            *ptr = (temp = player_defrag(*ptr));
        }
        ptr++;
    } while (ptr != end);
}

s32 character_requestTransformation(s32 arg0, s32 arg1) {
    PlayerState* sp1C;
    s32 sp18;

    sp1C = D_80135490.unk0[arg0];
    player_setRequestedTransformation(sp1C,arg1);
    sp18 = bs_checkInterrupt(sp1C, 0xA) == 2;
    if ((sp18 != 0) && (character_getTransform(arg0) != arg1)) {
        _surestart_setRespawn(arg1);
    }
    return sp18;
}

s32 character_tryThrowHeldProp(s32 arg0) {
    PlayerState* sp1C;

    sp1C = D_80135490.unk0[arg0];
    if ((character_getHeldMarker(arg0) != NULL) && (bs_hasCurrentStateFlags(sp1C, 0x400) != 0)) {
        return bs_checkInterrupt(sp1C, 0x16) == 2;
    }
    return 0;
}

void character_setControlStatePosition(s32 arg0,f32* arg1)
{
    bs_setControlPosition(D_80135490.unk0[arg0],arg1);
}

void func_800F8830(PlayerState* arg0)
{
    bs_checkInterrupt(arg0,0x99);
}

void character_checkAllInterrupts(void) {
    character_runFuncOnAll(func_800F8830);
}

void character_isModelDrawn(s32 arg0)
{
    player_isModelDrawn(D_80135490.unk0[arg0]);
}

MultiCharData* transform_getMultiChar(TransformationId arg0) {
    MultiCharData* sp1C;
    MultiCharData* temp_v0;

    sp1C = vector_begin(D_801354F0);
    temp_v0 = vector_end(D_801354F0);
    while (sp1C < temp_v0) 
    {
        if (arg0 == sp1C->transform)
        {
            return sp1C;
        }

        sp1C++;
    }

    return NULL;
}

s32 bs_multiCharSetData(MultiCharData* arg0, s32 charIndex)
{
    s32 temp;
    character_getCoords(charIndex, arg0->currentPos);
    character_getRotation(charIndex, arg0->currentRot);
    _plcamera_getPositionRotation(charIndex, arg0->unk4, arg0->unk10);
    arg0->unk2 = character_getFlightStorageMode(charIndex);
    arg0->transform = character_getTransform(charIndex);
    arg0->unk1 = character_isSelected(charIndex);
    arg0->homeMap = map_getCurrent();
    arg0->unk21 = map_getReturnMap();
    arg0->unk20 = 2;
    arg0->unk1D = func_800F58F8(charIndex);
    temp = func_800F5924(charIndex);
    arg0->unk1C = temp;
    return temp;
}

TransformationId character_getSplitTransformation(void) {
    if (D_801354F8.splitStatus == SPLIT_STATE_SPLIT) {
        return TRANSFORM_B_KAZOOIE;
    }
    return TRANSFORM_1_BK;
}

MapId bs_getSoloSpawnPos(TransformationId arg0, f32 arg1[3]) {
    s32 sp1C;

    if (arg0 == TRANSFORM_A_BANJO) {
        ml_vec3f_copy(arg1, D_801354F8.soloBanjoSpawn);
        sp1C = D_801354F8.splitUpMap;
    } else if (arg0 == TRANSFORM_B_KAZOOIE) {
        ml_vec3f_copy(arg1, D_801354F8.soloKazSpawn);
        sp1C = D_801354F8.splitUpMap;
    }
    return sp1C;
}


f32 character_getSoloSpawnYaw(void)
{
	return D_801354F8.unk14;
}

MapId transform_multiCharGetMap(TransformationId arg0) {
    return transform_getMultiChar(arg0)->homeMap;
}

s32 character_getStoredReturnMap(s32 arg0) {
	return transform_getMultiChar(arg0)->unk21;
}

s32 character_getStoredSelectedTransform(void)
{
	MultiCharData* iter;
	u32 end;

	iter = vector_begin(D_801354F0);
	end = vector_end(D_801354F0);
	while ((s32)iter < end)
	{
		if (iter->unk1 != 0)
		{
			return iter->transform;
		}
		iter++;
	}
	return 0;
}

void transform_multiCharGetPosition(TransformationId arg0, f32 arg1[3])
{
	ml_vec3f_copy(arg1, transform_getMultiChar(arg0)->currentPos);
}

void transform_multiCharGetRotation(TransformationId arg0, f32 arg1[3])
{
	ml_vec3f_copy(arg1, transform_getMultiChar(arg0)->currentRot);
}

s32 character_isSplitActive(void) {
    return (s32)D_801354F8.unk1;
}

s32 func_800F8B70(void) {
    return D_801354F8.unk4;
}

s32 func_800F8B7C(void) {
    return D_801354F8.unk5;
}

SPLITUP_STATUS bs_getSplitStatus(void) {
    return D_801354F8.splitStatus;
}

void character_spawnStoredForMap(void) 
{
	MultiCharData* begin;
	MultiCharData* end;
	MultiCharData* iter;
	s32 player;
	u8 val;

	begin = vector_begin(D_801354F0);
	end = vector_end(D_801354F0);
	for (iter = begin; iter < end; iter++)
	{
		if (map_getCurrent() == (s16)iter->homeMap)
		{
			player = func_800F6204(0);
			character_setTransformation(player, iter->transform);
			func_800F8268(player, iter->unk1D, iter->unk1C);
			if (D_801354F8.unk1 != 0 && (iter->transform == TRANSFORM_A_BANJO || iter->transform == TRANSFORM_B_KAZOOIE))
			{
				character_warpToPosition(player, (iter->transform == TRANSFORM_A_BANJO) ? D_801354F8.soloBanjoSpawn : D_801354F8.soloKazSpawn);
			}
			else
			{
				character_warpToPosition(player, iter->currentPos);
			}
			character_setRotation(player, iter->currentRot);
			if (iter->unk1 != 0)
			{
				character_setSelected(player);
			}
			if (D_801354F8.splitStatus != SPLIT_STATE_NOTSPLIT && (iter->transform == TRANSFORM_A_BANJO || iter->transform == TRANSFORM_B_KAZOOIE))
			{
				character_setSplitDuoState(player, 1);
			}
			val = iter->unk2;
			switch (iter->unk2)
			{
			case 1:
				break;
			case 2:
				character_applySwapControlState(player, 2);
				break;

			}
			if (iter->unk1 != 0) 
			{
				character_setCameraFromStored(player, iter);
			}
		}
	}
}

void character_restoreStoredCamera(s32 arg0, TransformationId arg1) {
    character_setCameraFromStored(arg0, transform_getMultiChar(arg1));
}

void character_setCameraFromStored(s32 arg0, MultiCharData* arg1) {
    _plcamera_entrypoint_12(arg0, arg1->unk4, arg1->unk10);
}

s32 character_hasStoredTransform(TransformationId arg0) {
    s32 var_v1;

    if (transform_getMultiChar(arg0) != 0) {
        var_v1 = 1;
    } else {
        var_v1 = 0;
    }
    return var_v1;
}

void character_freeStoredCharacters(void) {
    character_resetSwapState();
    vector_free(D_801354F0);
    D_801354F0 = NULL;
}


void bs_multiCharSetup(void) {
    D_801354F0 = vector_new(0x3C, 2);
    D_801354F8.unk1 = 0;
    D_801354F8.unk4 = 0;
    D_801354F8.unk5 = 0;
    D_801354F8.splitStatus = SPLIT_STATE_INVALID;
    bs_setSplitStatus(SPLIT_STATE_NOTSPLIT);
    ml_vec3f_clear(D_801354F8.soloBanjoSpawn);
    ml_vec3f_clear(D_801354F8.soloKazSpawn);
	D_801354F8.splitUpMap = 0;
    character_initSwapState();
}

void bs_multiCharErase(TransformationId arg0) {
    void* temp_v0;

    temp_v0 = transform_getMultiChar(arg0);
    if (temp_v0 != 0) {
        vector_erase(D_801354F0, vector_index_of(D_801354F0, temp_v0));
    }
}

void character_eraseStoredData(s32 a0)
{
    bs_multiCharErase(character_getTransform(a0));
}

void bs_multiCharCreate(s32 charIndex) {
    void* temp_v0;

    temp_v0 = transform_getMultiChar(character_getTransform(charIndex));
    if (temp_v0 != NULL) 
	{
        bs_multiCharSetData(temp_v0, charIndex);
        return;
    }
    bs_multiCharSetData(vector_push_back(&D_801354F0), charIndex);
}


void character_restoreSplitPositions(void)
{
	MultiCharData* end;
	MultiCharData* start;
	MultiCharData* iter;

	if (D_801354F8.splitStatus == SPLIT_STATE_SPLIT && D_801354F0 != 0)
	{
		start = vector_begin(D_801354F0);
		end = vector_end(D_801354F0);
		iter = start;

		while ((u32)iter < (u32)end)
		{
			if (iter->transform == TRANSFORM_A_BANJO)
			{
				ml_vec3f_copy(iter->currentPos, D_801354F8.soloBanjoSpawn);
				iter->homeMap = D_801354F8.splitUpMap;
				ml_vec3f_assign_value(iter->currentRot, 0.0f, D_801354F8.unk14, 0.0f);
			}
			else if (iter->transform == TRANSFORM_B_KAZOOIE)
			{
				ml_vec3f_copy(iter->currentPos, D_801354F8.soloKazSpawn);
				iter->homeMap = D_801354F8.splitUpMap;
				ml_vec3f_assign_value(iter->currentRot, 0.0f, D_801354F8.unk14, 0.0f);
			}
			iter++;
		}

	}
}

void character_setStoredSelected(TransformationId arg0, s32 arg1) {
    MultiCharData* result = transform_getMultiChar(arg0);
    result->unk1 = arg1;
}

void bs_setSoloSpawnPos(TransformationId arg0, f32 arg1[3]) {
    if (arg0 == TRANSFORM_A_BANJO) {
        ml_vec3f_copy(D_801354F8.soloBanjoSpawn, arg1);
    } else if (arg0 == TRANSFORM_B_KAZOOIE) {
        ml_vec3f_copy(D_801354F8.soloKazSpawn, arg1);
    }
	D_801354F8.splitUpMap = map_getCurrent();
}

void character_setSoloSpawnYaw(f32 arg0) {
	D_801354F8.unk14 = arg0;
}

void func_800F90F8(s32 arg0) {
    D_801354F8.unk1 = arg0;
}

void func_800F9104(s32 arg0) {
    D_801354F8.unk4 = arg0;
}

void func_800F9110(s32 arg0) {
	D_801354F8.unk5 = arg0;
}

void bs_setSplitStatus(SPLITUP_STATUS arg0) {
    if (D_801354F8.splitStatus == SPLIT_STATE_TALON_TORPEDO) {
        func_800CF840(0);
    }
    if ((D_801354F8.splitStatus = arg0) == SPLIT_STATE_TALON_TORPEDO) {
        func_800CF840(1);
    }
}

void func_800F9178(void) {
	D_801354F8.unk2 = 0;
}

s32 func_800F9184(void) {
    return D_801354F8.unk2 == 0;
}

void character_updateSwapInitialization(void) {
    if (D_801354F8.unk2 == 0) {
        func_800F90F8(0);
        func_800F9104(0);
        func_800F9110(0);
		D_801354F8.unk2 = 1;
    }
    character_updateSwapState();
}


void character_defragStoredData(void) {
    D_801354F0 = vector_defrag(D_801354F0);
}

s32 character_getFlightStorageMode(s32 arg0) {
    if (character_isFlying(arg0) != 0) {
        return 2;
    }
    return 1;
}

void character_getSwapSpawnPosition(f32* arg0, s32 arg1) {
    f32 buf[3];
    character_getCoords(arg1, buf);
    buf[0] += 200.0f;
    ml_vec3f_assign_value(arg0, buf[0], buf[1], buf[2] + 200.0f);
}


TransformationId character_getReturnTransformation(void) {
    if (bs_getSplitStatus() == SPLIT_STATE_SPLIT) {
        return TRANSFORM_B_KAZOOIE;
    }
    return TRANSFORM_1_BK;
}

void character_getSelectedAndPartner(u32* arg0, TransformationId* arg1, s32* arg2, TransformationId* arg3) {
    TransformationId temp_v0_2;
    u32 temp_v0;

    temp_v0 = character_getActiveIndex();
    *arg0 = temp_v0;
    temp_v0_2 = character_getTransform((s32) temp_v0);
    *arg1 = temp_v0_2;
    switch (temp_v0_2) {
    case TRANSFORM_A_BANJO:
        *arg3 = TRANSFORM_B_KAZOOIE;
        break;
    case TRANSFORM_B_KAZOOIE:
        *arg3 = TRANSFORM_A_BANJO;
        break;
    }
    *arg2 = _character_findCharOfTransform(*arg3);
}

void character_getActiveAndPartnerTransform(u32* arg0, TransformationId* arg1, TransformationId* arg2) {
    TransformationId temp_v0_2;
    u32 temp_v0;

    temp_v0 = character_getActiveIndex();
    *arg0 = temp_v0;
    temp_v0_2 = character_getTransform((s32) temp_v0);
    *arg1 = temp_v0_2;
    switch (temp_v0_2) {
    case TRANSFORM_A_BANJO:
        *arg2 = TRANSFORM_B_KAZOOIE;
        return;
    case TRANSFORM_B_KAZOOIE:
        *arg2 = TRANSFORM_A_BANJO;
        return;
    }
}

void bs_getActiveCharAndTransform(s32* arg0, TransformationId* arg1) {
    s32 temp = character_getActiveIndex();
    *arg0 = temp;
    *arg1 = character_getTransform(temp);
}

void character_setSwapSound(TransformationId arg0) {
    if ((arg0 == TRANSFORM_A_BANJO) || (arg0 == TRANSFORM_1_BK)) {
        gctransitionDll_startMapTransitionStyle(0xC);
        return;
    }
    gctransitionDll_startMapTransitionStyle(0xE);
}


void character_startSwapTransition(TransformationId arg0) {
    if ((arg0 == TRANSFORM_A_BANJO) || (arg0 == TRANSFORM_1_BK)) {
        gctransitionDll_startMapTransitionStyle(0xD);
        return;
    }
    gctransitionDll_startMapTransitionStyle(0xF);
}

int character_setSwapState(s32 arg0) {
    TransformationId sp5C;
    s32 sp58;
    TransformationId sp54;
    s32 sp50;
    f32 sp44[3];
    f32 sp38[3];
    f32 sp2C[3];
    f32 sp20[3];

    switch (D_80135520.unk0) 
    {
    case 3: 
        if (arg0 == 1) {
            character_getSelectedAndPartner((u32* ) &sp58, &sp5C, &sp50, &sp54);
            character_setControlState(sp58, 0);
            func_800F8268(sp58, 1, 1);
        }
        break;
    case 6: 
        if (arg0 == 1) {
            character_getActiveAndPartnerTransform((u32* ) &sp58, &sp5C, &sp54);
            character_eraseStoredData(sp58);
            func_800F8268(sp58, 1, 1);
            character_setControlState(sp58, 0);
        }
        break;
    case 9: 
        if (arg0 == 1) {
            bs_getActiveCharAndTransform(&sp58, &sp5C);
            character_eraseStoredData(sp58);
            func_800F8268(sp58, 1, 1);
            character_setControlState(sp58, 0);
        }
        break;
    case 15:
        if (arg0 == 1) {
            bs_getActiveCharAndTransform(&sp58, &sp5C);
            bs_multiCharErase(0xA);
        }
        break;
    }
    D_80135520.unk0 = (u8) arg0;
    switch (D_80135520.unk0) 
    {
    case 2: 
        character_getSelectedAndPartner((u32* ) &sp58, &sp5C, &sp50, &sp54);
        character_setControlState(sp58, 2);
        func_800F8268(sp58, 0, 1);
        character_startSwapTransition(sp5C);
        return;
    case 3: 
        character_getSelectedAndPartner((u32* ) &sp58, &sp5C, &sp50, &sp54);
        character_switchSelectedTo(sp50);
        bs_multiCharCreate(sp58);
        character_eraseStoredData(sp50);
        character_setSwapSound(sp54);
        return;
    case 4: 
        character_getActiveAndPartnerTransform((u32* ) &sp58, &sp5C, &sp54);
        character_setControlState(sp58, 2);
        character_startSwapTransition(sp5C);
        return;
    case 5: 
        character_getActiveAndPartnerTransform((u32* ) &sp58, &sp5C, &sp54);
        character_setStoredSelected(sp54, 1);
        func_800F8268(sp58, 0, 1);
        bs_multiCharCreate(sp58);
        character_setStoredSelected(sp5C, 0);
        map_startTransitionToMap(transform_multiCharGetMap(sp54), 0, 0);
        return;
    case 6: 
        character_getActiveAndPartnerTransform((u32* ) &sp58, &sp5C, &sp54);
        character_setControlState(sp58, 2);
        character_setSwapSound(sp5C);
        return;
    case 7: 
        character_startSwapTransition(character_getReturnTransformation());
        return;
    case 8: 
        sp54 = character_getReturnTransformation();
        character_setStoredSelected(sp54, 1);
        if (func_800DB9B0() == 0) {
            map_startTransitionToMap(transform_multiCharGetMap(sp54), 0, 0);
            return;
        }
    default:
        return;
    case 9: 
        bs_getActiveCharAndTransform(&sp58, &sp5C);
        character_setControlState(sp58, 2);
        character_setSwapSound(sp5C);
        return;
    case 10:
        bs_getActiveCharAndTransform(&sp58, &sp5C);
        sp50 = _character_findCharOfTransform(TRANSFORM_11_CLOCKWORK);
        character_switchSelectedTo(sp58);
        character_remove(sp50);
        func_800F8268(sp58, 1, 1);
        return;
    case 11:
        sp50 = (s32) D_80135522;
        sp58 = (s32) D_80135521;
        character_switchSelectedTo(sp50);
        character_remove(sp58);
        func_800F8268(sp50, 1, 1);
        return;
    case 13:
        bs_getActiveCharAndTransform(&sp58, &sp5C);
        character_setControlState(sp58, 2);
        character_startSwapTransition(TRANSFORM_B_KAZOOIE);
        return;
    case 14:
        character_setStoredSelected(TRANSFORM_A_BANJO, 1);
        map_startTransitionToMap(transform_multiCharGetMap(TRANSFORM_A_BANJO), 0, 0);
        return;
    case 15:
        bs_getActiveCharAndTransform(&sp58, &sp5C);
        sp50 = character_createNew(sp58);
        character_setTransformation(sp50, TRANSFORM_B_KAZOOIE);
        character_applySwapControlState(sp50, 1);
        character_getSwapSpawnPosition(sp44, sp58);
        character_checkInterruptWithPosition(sp50, 0x50, sp44);
        character_setSwapSound(TRANSFORM_A_BANJO);
        return;
    case 16:
        sp58 = _character_findCharOfTransform(TRANSFORM_B_KAZOOIE);
        sp50 = _character_findCharOfTransform(TRANSFORM_A_BANJO);
        character_getCoords(sp58, sp20);
        character_getCoords(sp50, sp2C);
        if (ml_vec3f_distance_sq(sp20, sp2C) < 48400.0f) {
            ml_vec3f_copy(sp38, sp20);
        } else {
            character_getSwapSpawnPosition(sp38, sp50);
        }
        character_checkInterruptWithPosition(sp58, 0x50, sp38);
        character_switchSelectedTo(sp50);
        character_eraseStoredData(sp50);
        func_800F8268(sp50, 1, 1);
        return;
    case 17:
        sp58 = _character_findCharOfTransform(TRANSFORM_B_KAZOOIE);
        sp50 = _character_findCharOfTransform(TRANSFORM_A_BANJO);
        character_remove(sp58);
        transformation_setTransitionActive(0);
        player_setHealthHudHidden(0);
        character_switchSelectedTo(sp50);
        character_eraseStoredData(sp50);
        character_checkInterrupt(sp50, 0x60U);
        func_800F8268(sp50, 1, 1);
        break;
    }
}



s32 character_isSwapInProgress(void) {
    return D_80135520.unk0 != 1;
}

s32 func_800F99FC(void) {
    if (D_80135520.unk0 == 0xE) {
        return 1;
    }
    return 0;
}

s32 character_resetSwapState(void) {
    character_setSwapState(0);
}

void character_initSwapState(void) {
    D_80135520.unk0 = 0;
    character_setSwapState(1);
}


void character_startSwap(void) {
    if (_character_soloCharactersExist() != 0) {
        character_setSwapState(2);
        return;
    }
    character_setSwapState(4);
}


extern unkStructD_80135520 D_80135520;

void character_startSwapState(s32 arg0, s32 arg1) {
    D_80135520.unk1 = arg0;
    D_80135520.unk2 = arg1;
    character_setSwapState(0xB);
}

void character_finishSwapState()
{
    character_setSwapState(0xC);
}

void character_returnToKazooie(void) {
    s32 sp24;
    s32 sp20;
    s32 sp1C;

    bs_getActiveCharAndTransform(&sp20, &sp24);
    sp1C = _character_findCharOfTransform(character_getReturnTransformation());
    character_switchSelectedTo(sp1C);
    character_eraseStoredData(sp1C);
    func_800F8268(sp1C, 1, 1);
}

void character_returnToClockworkEgg(void) {
    u32 sp1C;
    s32 sp18;

    sp1C = character_getActiveIndex();
    sp18 = _character_findCharOfTransform(TRANSFORM_11_CLOCKWORK);
    character_switchSelectedTo((s32) sp1C);
    func_800F8268((s32) sp1C, 1, 1);
    character_markForRemoval(sp18);
}


void character_removeClockworkEgg()
{
    multiChar_remove(0x11);
}

void character_stopTalonTorpedo(void) {
    if (bs_getSplitStatus() != SPLIT_STATE_TALON_TORPEDO) {
        return;
    }
    if (func_800DB9B0() != 0) {
        return;
    }
    switch (D_80135520.unk0) {
        case 0xD:
        case 0xE:
        case 0xF:
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x13:
            break;
        default:
            mapModel_resetCollision();
            character_setSwapState(0x12);
            break;
    }
}

void bsjig_jiggy_interrupt(void) {
    if (bs_getSplitStatus() == SPLIT_STATE_TALON_TORPEDO) {
        character_setSwapState(0x13);
    }
}

void character_updateSwapState(void) {
    s32 temp;
    s32 sp18;

    switch (D_80135520.unk0) {
    case 2:
        if (func_800C9510() == 0) {
            character_setSwapState(3);
            return;
        }
    default:
        return;
    case 3:
        if (func_800C95D4() != 0) {
            character_setSwapState(1);
            return;
        }
        break;
    case 4:
        if (func_800C9510() == 0) {
            character_setSwapState(5);
            return;
        }
        break;
    case 5:
        character_setSwapState(6);
        return;
    case 6:
        if (func_800C95D4() != 0) {
            character_setSwapState(1);
            return;
        }
        break;
    case 7:
        if (func_800C9510() == 0) {
            character_setSwapState(8);
            return;
        }
        break;
    case 8:
        character_setSwapState(9);
        return;
    case 9:
        if (func_800C95D4() != 0) {
            character_setSwapState(1);
            return;
        }
        break;
    case 10:
        character_setSwapState(1);
        return;
    case 11:
        character_setSwapState(1);
        return;
    case 12:
        if (_character_findCharOfTransform(character_getReturnTransformation()) == -1) {
            character_setSwapState(7);
            return;
        }
        character_setSwapState(0xA);
        return;
    case 13:
        if (func_800C9510() == 0) {
            character_setSwapState(0xE);
            return;
        }
        break;
    case 14:
        character_setSwapState(0xF);
        return;
    case 15:
        if (func_800C95D4() != 0) {
            character_setSwapState(1);
            return;
        }
        break;
    case 16:
        character_setSwapState(1);
        return;
    case 17:
        character_setSwapState(1);
        return;
    case 18:
        sp18 = transform_multiCharGetMap(0xA);
        if (map_getCurrent() == sp18) {
            character_setSwapState(0x10);
            return;
        }
        character_setSwapState(0xD);
        return;
    case 19:
        sp18 = transform_multiCharGetMap(0xA);
        if (map_getCurrent() == sp18) 
        {
            character_setSwapState(0x11);
        }
        break;
    }
}
