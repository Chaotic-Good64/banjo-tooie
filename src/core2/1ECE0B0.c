#include "core2/1ECE0B0.h"
extern Unk80135490 D_80135490;
extern u8 D_801354DA;
//MultiChar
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

//Call a function on all active players
void character_runFuncOnAll(void (*arg0)(PlayerState*))
{
    PlayerState* temp_a0;
    s32 index;

    for (index = 0; index < 0x8; index++)
    {
        if (D_80135490.unk0[index] != NULL && D_80135490.unk0[index]->unk17C)
            arg0(D_80135490.unk0[index]);
    }
}

void transformation_destroy(TransformationId arg0)
{
    s32 index;

    for (index = 0; index < 8; index++)
    {
        if (D_80135490.unk0[index] != NULL)
        {
            if (arg0 == 0 || player_getTransformation(D_80135490.unk0[index]) == arg0)
            {
                player_destroy(D_80135490.unk0[index]);
                gcbound_removeCharacter(index);
                D_80135490.unk0[index] = NULL;
            }
        }
    }
}

void character_addVelocityToPosition(s32 arg0, f32* arg1)
{
    f32 sp2C[3];
    f32 sp20[3];
    PlayerState* sp1C;

    sp1C = D_80135490.unk0[arg0];
    player_getPendingCoords(sp1C, sp2C);
    ml_getScaledVec3f(sp20, arg1, time_getDelta());
    ml_vec3f_add(sp2C, sp20);
    player_setPendingCoords(sp1C, sp2C);
}

void character_affectCurrentHealth(s32 charIndex,s32 a1)
{
    player_affectCurrentHealth(D_80135490.unk0[charIndex],a1);
}

void character_setAttachmentCallback(s32 arg0)
{
    _baattach_setCallback(D_80135490.unk0[arg0]);
}

void character_resetDrone(s32 arg0)
{
    _badrone_reset(D_80135490.unk0[arg0]);
}

void func_800F49A8(s32 arg0,s32 arg1)
{
    _badrone_setGravityEnabled(D_80135490.unk0[arg0], arg1);
}

void character_setDroneCallback(s32 arg0,void* arg1,ActorMarker* arg2)
{
    _badrone_setCallback(D_80135490.unk0[arg0],arg1,arg2);
}

void func_800F4A00(s32 arg0, s32 arg1)
{
    _badrone_setReturnToControlEnabled(D_80135490.unk0[arg0],arg1);
}

void character_setDroneTargetPosition(s32 arg0,f32* arg1)
{
    _badrone_setTargetPosition(D_80135490.unk0[arg0],arg1);
}


void character_droneToPositionAtSpeed(s32 arg0, f32* arg1, f32 arg2) {
    _badrone_gotoPositionAtSpeed(D_80135490.unk0[arg0], arg1, arg2);
}

void character_droneToPositionInTime(s32 arg0, f32* arg1, f32 arg2) {
    _badrone_gotoPositionInTime(D_80135490.unk0[arg0], arg1, arg2);
}

void character_droneToPositionAtAverageSpeed(s32 arg0, f32* arg1, f32 arg2) {
    _badrone_gotoPositionAtAverageSpeed(D_80135490.unk0[arg0], arg1, arg2);
}

void character_setCameraOverrideState(s32 arg0,s32 arg1)
{
    bacamctrl_setOverrideState(D_80135490.unk0[arg0],arg1);
}

void character_clearCameraOverrideState(s32 arg0)
{
    bacamctrl_clearOverrideState(D_80135490.unk0[arg0]);
}

s32 func_800F4B4C(s32 arg0) {
    s32 var_v1;

    if (bs_hasCurrentStateFlags(D_80135490.unk0[arg0], 0x200000) != 0) {
        var_v1 = 0;
    } else {
        var_v1 = 1;
    }
    return var_v1;
}

s32 character_canPerformAction(u32 a0, u32 a1, s32 a2)
{
    return player_canPerformAction(D_80135490.unk0[a0],a1,a2);
}

s32 character_canStartAction(u32 arg0, u32 arg1, s32 arg2)
{
    return player_canStartAction(D_80135490.unk0[arg0],arg1,arg2);
}

s32 func_800F4BE4(s32 arg0) {
    s32 var_v1;

    if (bs_hasCurrentStateFlags(D_80135490.unk0[arg0], 0x20000) != 0) {
        var_v1 = 0;
    } else {
        var_v1 = 1;
    }
    return var_v1;
}

s32 func_800F4C24(s32 arg0) {
    PlayerState* sp1C;
    s32 temp_v0;

    sp1C = D_80135490.unk0[arg0];
    if (character_isUncontrolled(arg0) != 0) {
        return 0;
    }
    if (character_isUsingDrone(arg0) != 0) {
        return 0;
    }
    if (character_isUninterruptible((u32) arg0) != 0) {
        return 0;
    }
    temp_v0 = bs_getCurrentState(sp1C);
    if ((temp_v0 == 0xED) || (temp_v0 == BS_STATE_157_START_TALON_TORPEDO)) {
        return 0;
    }
    return 1;
}

void character_popControlFlags(s32 arg0)
{
    bs_popControlFlags(D_80135490.unk0[arg0]);
}

void character_pushControlFlags(s32 arg0,u32 arg1)
{
    bs_pushControlFlags(D_80135490.unk0[arg0],arg1);
}

void character_pushOutOfBox(s32 arg0, s32 arg1, s32 arg2) {
    PlayerState* sp1C;

    sp1C = D_80135490.unk0[arg0];
    player_pushOutOfBox(sp1C, arg1, arg2, player_getSpeedModifier(sp1C) * 1000.0f);
}

void character_pushOutOfBoxAroundPoint(s32 arg0, Vec3f* arg1, f32 arg2, f32 arg3, f32 arg4) {
    f32 sp34[3];
    f32 sp28[3];
    PlayerState* sp24;

    sp24 = D_80135490.unk0[arg0];
    ml_vec3f_assign_value(sp34, arg1->pos.x - arg2, arg1->pos.y - arg3, arg1->pos.z - arg4);
    ml_vec3f_assign_value(sp28, arg1->pos.x + arg2, arg1->pos.y + arg3, arg1->pos.z + arg4);
    player_pushOutOfBox(sp24, sp34, sp28, player_getSpeedModifier(sp24) * 1000.0f);
}

void character_pushOutOfBoxAtSpeed(s32 arg0, f32* arg1, f32* arg2, f32* arg3, f32* arg4) {
    PlayerState* sp24;

    sp24 = D_80135490.unk0[arg0];
    player_pushOutOfRotatedBox(sp24, arg1, arg2, arg3, arg4, player_getSpeedModifier(sp24) * 1000.0f);
}

void character_pushOutOfCylinder(s32 arg0, f32 *arg1, f32 arg2, f32 arg3, f32 arg4) {
    PlayerState* sp24;

    sp24 = D_80135490.unk0[arg0];
    player_pushOutOfCylinder(sp24, arg1, arg2, arg3, arg4, player_getSpeedModifier(sp24) * 1000.0f);
}

s32 character_pushOutOfSphere(s32 arg0, f32* arg1, f32 arg2, f32 arg3) {
    PlayerState* sp24;

    sp24 = D_80135490.unk0[arg0];
    return player_pushOutOfSphere(sp24, arg1, arg2, arg3, player_getSpeedModifier(sp24) * 1000.0f);
}

void func_800F4F98(s32 arg0)
{
    _baattach_clearActive(D_80135490.unk0[arg0]);
}

void character_interruptClockworkEgg(void) {
    s32 temp_v0;

    temp_v0 = _character_findCharOfTransform(TRANSFORM_11_CLOCKWORK);
    if (temp_v0 != -1) {
        character_checkInterrupt(temp_v0, 0x1FU);
    }
    event_sendToActorsOfType(PROP_15E_CLOCKWORK_EGG, 0x2C, 0);
}


void character_drawAll(GraphicsBuffers* arg0)
{
    s32 temp;
    PlayerState* playerState;
    s32 count;
    s32 i;

    for (i = 0, count = 0; i < 8; i++) 
    {
        playerState = D_80135490.unk0[i];
        if (playerState != NULL && playerState->unk17C != 0) 
		{
            // yummy fake ^0
            if ((player_getModelAlpha(playerState)^0) == 0xFF) 
			{
                player_draw(playerState, arg0);
            } 
            else 
            {
                D_80135490.unk28[count] = playerState;
                count++;
            }
        }
    }
    D_80135490.unk48 = count;
}


void character_drawPlayersByDistance(GraphicsBuffers* arg0) {
    s32 pad[2];
    s32 var_s0;
    f32 sp38;

    if (D_80135490.unk48 != 0)
    {
        ml_vec3f_copy_reversed(map_getViewportView(map_getActiveViewport()), &sp38);
        _bainvisible_sortByDistance(D_80135490.unk28, D_80135490.unk48, &sp38);
        for (var_s0 = 0; var_s0 < D_80135490.unk48; var_s0++)
        {
            player_draw(D_80135490.unk28[var_s0], arg0);
        }
    }
}

void character_resetAllModelStates(void) {
    character_runFuncOnAll(player_resetModelState);
}

void func_800F51A8(void) {
    character_runFuncOnAll(func_80093584);
}

void character_drawFirstPersonView(void) {
    character_runFuncOnAll(player_drawFirstPersonView);
}

void character_transformPoint(s32 arg0, s32 arg1, s32 arg2)
{
    player_transformPoint(D_80135490.unk0[arg0], arg1, arg2);
}

void character_setStateAndControl(s32 arg0, s32 arg1) {
    PlayerState* sp1C;
    sp1C = D_80135490.unk0[arg0];
    bs_setState(sp1C, _badata_entrypoint_35(sp1C));
    player_setControlState(sp1C, arg1);
}

s32 func_800F5268(s32 arg0) {
    if (_bafpctrl_getState(D_80135490.unk0[arg0]) != 3) {
        return 0;
    }
    if (_bafpctrl_isEggAiming != NULL) {
        return 2;
    }
    return 1;
}

s32 character_getActionForTarget(s32 arg0, ActorMarker* arg1)
{
    return player_getActionForTarget(D_80135490.unk0[arg0],arg1);
}

void character_getTargetAction(s32 arg0,s32 arg1)
{
    player_getTargetAction(D_80135490.unk0[arg0],arg1);
}

s32 character_getCount(void) {
    int index;
    s32 count;
    count = 0;
    for (index = 0; index < 8; index++) 
    {
        if (D_80135490.unk0[index] != NULL)
        {
            count++;
        }
    }
    return count;
}

AnimCtrl* character_getAnimCtrl(s32 arg0)
{
    return baanim_getAnimCtrlPtr(D_80135490.unk0[arg0]);
}

void func_800F53A4(s32 arg0)
{
    player_getHeldMarker(D_80135490.unk0[arg0]);
}

PlayerState* character_getPlayerState(s32 arg0) {
    return D_80135490.unk0[arg0];
}

PlayerState* character_getPlayerStateBounded(s32 arg0) {
    if ((arg0 >= 0) && (arg0 < 8)) {
        return D_80135490.unk0[arg0];
    }
    return NULL;
}

TransformationId character_getTransform(s32 arg0)
{
    return player_getTransformation(D_80135490.unk0[arg0]);
}

s32 character_getTransformBit(s32 arg0)
{
    return 1 << (player_getTransformation(D_80135490.unk0[arg0]) + 0x1F);
}

void character_getClimbBase_pos(s32 arg0,f32* arg1)
{
    player_getClimbBase_pos(D_80135490.unk0[arg0],arg1);
}

f32 character_statetimer_get(s32 arg0, BaStateTimerId arg1) {
    PlayerState* temp_a2;

    temp_a2 = D_80135490.unk0[arg0];
    if (temp_a2 != NULL) {
        return bastatetimer_get(temp_a2, arg1);
    }
    return 0.0f;
}

//Get Which Character is in Control
u32 character_getActiveIndex(void) 
{
	return D_801354DC;
}

s32 character_getControllerIndex(s32 charIndex)
{
    return bakey_getControllerIndex(D_80135490.unk0[charIndex]);
}

void character_getCylinderSize(s32 arg0, f32* arg1, f32* arg2, f32* arg3) {
    player_getCylinderSize(D_80135490.unk0[arg0], arg1, arg2, arg3);
}

f32 character_getModelScale(s32 arg0)
{
    return player_getModelScale(D_80135490.unk0[arg0]);
}

s32 character_getCurrentHealth(s32 arg0)
{
    return player_getCurrentHealth(D_80135490.unk0[arg0]);
}

s32 character_getMaxHealth(s32 arg0)
{
    return player_getMaxHealth(D_80135490.unk0[arg0]);
}

ActorMarker* character_getFloorMarker(s32 arg0)
{
    return player_getFloorMarker(D_80135490.unk0[arg0]);
}

s32 character_getFloorProperties(s32 arg0)
{
    return player_getFloorProperties(D_80135490.unk0[arg0]);
}

f32 character_getGroundHeight(s32 arg0)
{
    return player_getGroundHeight(D_80135490.unk0[arg0]);
}

void func_800F5654(s32 arg0)
{
    func_80096670(D_80135490.unk0[arg0]);
}

void character_getFloorNormal(s32 arg0,f32 arg1[3])
{
    player_getFloorNormal(D_80135490.unk0[arg0],arg1);
}

s32 character_getFloorSurfaceType(s32 arg0)
{
    return player_getFloorSurfaceType(D_80135490.unk0[arg0]);
}

ActorMarker* character_getHeldMarker(s32 charIndex)
{
    return _bahold_getMarker(D_80135490.unk0[charIndex]);
}

PropId character_getHeldProp(s32 charIndex) {
    ActorMarker* temp;

    temp = _bahold_getMarker(D_80135490.unk0[charIndex]);
    if (temp != NULL) {
        return actorList_getFromMarker(temp)->unk6C_9;
    }
    return 0;
}

u32 character_getHeldActorId(s32 charIdx) {
    ActorMarker* temp;

    temp = _bahold_getMarker(D_80135490.unk0[charIdx]);
    if (temp != NULL) {
        return temp->unk24_22;
    }
    return 0;
}

void character_getHitSphere(s32 charIdx, s32 arg1, s32 arg2)
{
    player_getHitSphere(D_80135490.unk0[charIdx], arg1, arg2);
}

void character_getHitSphereCount(s32 charIdx) {
    s32 sp18[2];

    player_getHitSphereRadiiAndCount(D_80135490.unk0[charIdx], sp18);
}

void character_getFirstHitSpherePosition(s32 charIdx, f32* arg1)
{
    player_getFirstHitSphere(D_80135490.unk0[charIdx],arg1);
}

s32 character_getWallFlags(s32 arg0) {
    PlayerState* sp1C;
    s32 var_v1;
    sp1C = D_80135490.unk0[arg0];
    if (player_touchingWall(sp1C) != 0) {
        var_v1 = player_getWallFlags(sp1C);
    } else {
        var_v1 = 0;
    }
    return var_v1;
}

void character_getBounds(s32 arg0,f32* arg1, f32* arg2)
{
    player_getBounds(D_80135490.unk0[arg0],arg1,arg2);
}

s32 character_getMaxCharacters(void) 
{
	return 8;
}

void func_800F58A0(s32 arg0)
{
    _bswalk_entrypoint_0(D_80135490.unk0[arg0]);
}

void character_getMovementDelta(s32 arg0,f32* arg1)
{
    player_getMovementDelta(D_80135490.unk0[arg0],arg1);
}

s32 func_800F58F8(s32 arg0)
{
    return func_800A3354(D_80135490.unk0[arg0]);
}

s32 func_800F5924(s32 arg0)
{
    return func_800A3360(D_80135490.unk0[arg0]);
}

void character_getCylinderVerticalBounds(s32 arg0, f32* arg1, f32* arg2, f32* arg3) {
    f32 sp24;
    f32 sp20;
    f32 sp1C;

    player_getCylinderSize(D_80135490.unk0[arg0], &sp24, &sp20, &sp1C);
    *arg1 = (sp1C * 0.5f) + sp20;
    *arg2 = sp20 - (sp1C * 0.5f);
    *arg3 = sp24;
}

void character_getPackMode(s32 arg0)
{
    _bapackctrl_getMode(D_80135490.unk0[arg0]);
}

void character_getCoords(s32 charIdx,f32* a1)
{
    player_getCoords_Dupe(D_80135490.unk0[charIdx],a1);
}

void character_getBodyPointPosition(s32 charIdx, s32 arg1, f32* arg2)
{
    player_getBodyPointPosition(D_80135490.unk0[charIdx], arg1, arg2);
}

void character_getCoords3s(s32 charIdx, s32* arg1) {
    f32 sp1C[3];

    player_getCoords_Dupe(D_80135490.unk0[charIdx], sp1C);
    arg1[0] = (s32)sp1C[0];
    arg1[1] = (s32)sp1C[1];
    arg1[2] = (s32)sp1C[2];
}

f32 func_800F5AD0(s32 arg0) {
    return 4.0f;
}

f32 character_getPitch(s32 arg0)
{
    return bapitch_get(D_80135490.unk0[arg0]);
}

s32 character_getControlState(s32 arg0)
{
    return bs_getControlState(D_80135490.unk0[arg0]);
}

void character_getRotation(s32 arg0, f32 arg1[3])
{
    player_getRotation(D_80135490.unk0[arg0], arg1);
}

f32 character_getBodyBounds(s32 arg0, f32 arg1[3]) {
    f32 sp24;
    f32 sp20;
    PlayerState* sp1C;

    sp1C = D_80135490.unk0[arg0];
    player_getBodySize(sp1C, &sp20, &sp24);
    player_getCoords(sp1C, arg1);
    arg1[1] += sp20;
    return sp24;
}

void character_getPlayerBoundingSphere(s32 arg0,f32* arg1)
{
    player_getBoundingSphere(D_80135490.unk0[arg0],arg1);
}



f32 character_getBoundingSphere(s32 arg0, f32* arg1) {
    f32 sp2C;
    f32 sp20[3];
    PlayerState* sp1C;

    sp1C = D_80135490.unk0[arg0];
    sp2C = player_getBoundingSphere(sp1C, arg1);
    player_getCoords(sp1C, sp20);
    ml_vec3f_add(arg1, sp20);
    return sp2C;
}

f32 character_getSnowballSize(s32 arg0) {
    PlayerState* sp1C;

    sp1C = D_80135490.unk0[arg0];
    if (player_getTransformation(sp1C) != TRANSFORM_2_SNOWBALL) {
        return 0.0f;
    }
    return _basnowball_getSize(sp1C);
}

void character_getMoveCategory(s32 arg0)
{
    player_getMoveCategory(D_80135490.unk0[arg0]);
}

f32 character_bastickGetAngle(s32 arg0)
{
    return bastick_getAngle(D_80135490.unk0[arg0]);
}

f32 character_bastickGetDistance(s32 arg0)
{
    return bastick_distance(D_80135490.unk0[arg0]);
}

s32 character_getMovementMode(s32 arg0)
{
    return player_getMovementMode(D_80135490.unk0[arg0]);
}

void func_800F5D44(s32 arg0, f32* arg1) 
{
    func_800A33CC(D_80135490.unk0[arg0],arg1);
}

void character_get_velocity_vec3f(s32 arg0, f32* arg1)
{
    baphysics_get_velocity_vec3f(D_80135490.unk0[arg0],arg1);
}

void character_getPendingCoords(s32 arg0, f32* arg1)
{
    player_getPendingCoords(D_80135490.unk0[arg0],arg1);
}

void character_getIdealRotation(s32 arg0, Vec3f* arg1) {
    PlayerState* sp1C;

    sp1C = D_80135490.unk0[arg0];
    arg1->pos.x = bapitch_getIdeal(sp1C);
    arg1->pos.y = yaw_getIdeal(sp1C);
    arg1->pos.z = baroll_getIdeal(sp1C);
}

void func_800F5E24(s32 arg0)
{
    player_getCollisionGroundFlags(D_80135490.unk0[arg0]);
}

void func_800F5E50(s32 arg0)
{
    player_getGroundTriangleData(D_80135490.unk0[arg0]);
}

void character_getWaterSurfaceHeight(s32 arg0) {
    PlayerState* sp1C;

    sp1C = D_80135490.unk0[arg0];
    if (player_isOverWater(sp1C) != 0) {
        player_getWaterHeight(sp1C);
        return;
    }
    player_getCoordVertical(sp1C);
}

void character_getCameraViewport(s32 arg0)
{
    camera_getViewport(D_80135490.unk0[arg0]);
}

s32 character_getCameraIndex(s32 arg0)
{
    return bacamctrl_getBoundCamera(D_80135490.unk0[arg0]);
}

f32 character_getYaw(u32 arg0)
{
    return yaw_get(D_80135490.unk0[arg0]);
}

f32 character_getYawIdeal(s32 arg0)
{
    return yaw_getIdeal(D_80135490.unk0[arg0]);
}

f32 character_getCoordVertical(s32 charIndex)
{
    return player_getCoordVertical(D_80135490.unk0[charIndex]);
}

s32 character_pressButtonB(s32 arg0) {
    bakey_setState(D_80135490.unk0[arg0], BUTTON_B, 2);
    return 1;
}

s32 character_clearButtonB(s32 arg0) {
    bakey_setState(D_80135490.unk0[arg0], BUTTON_B, 0);
    return 1;
}

void character_pressButtonA(s32 arg0) {
    bakey_setState(D_80135490.unk0[arg0], BUTTON_A, 2);
}

void func_800F604C(PlayerState* arg0, s32 arg1) {
    func_8009EAD0(arg1);
    bs_setState(arg0, _badata_entrypoint_35(arg0));
    func_8009EAD0(1);
}

void character_applySwapControlState(s32 arg0, s32 arg1) {
    PlayerState* refPlayer = D_80135490.unk0[arg0];
    switch (arg1) {
        case 1:
            bs_setState(refPlayer, _badata_entrypoint_35(refPlayer));
            break;
        case 2:
            func_800F604C(refPlayer, 4);
            break;
        case 3:
            func_800F604C(refPlayer, 3);
            break;
        case 4:
            func_800F604C(refPlayer, 2);
            break;
        case 5:
            func_800F604C(refPlayer, 5);
            break;
    }
}
