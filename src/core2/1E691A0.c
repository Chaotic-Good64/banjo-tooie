#include "core2/1E691A0.h"


s32 activePlayer_launchToPositionWithParams(f32 *, f32, f32);
void character_pushOutOfBoxAroundPoint(u32, s32, s32, s32, f32);
void character_pushOutOfCylinder(u32, f32 *, f32, f32, f32);
s32 character_launchToPositionWithParams(u32, f32 *, f32, f32);
void character_setStateFlag(u32, s32);
typedef struct { u8 pad0[0x1A]; u16 unk1A_5 : 11; u16 unk1A_0 : 5; } Struct_80090038;


void activePlayer_resetDrone()
{
    character_resetDrone(character_getActiveIndex());
}

void func_8008F8D8(s32 arg0)
{
    func_800F49A8(character_getActiveIndex(),arg0);
}

void activePlayer_setDroneCallback(void* arg0,ActorMarker* arg1)
{
    character_setDroneCallback(character_getActiveIndex(),arg0,arg1);
}

void func_8008F938(s32 arg0)
{
    func_800F4A00(character_getActiveIndex(),arg0);
}

void activePlayer_setDroneTargetPosition(f32* arg0)
{
    character_setDroneTargetPosition(character_getActiveIndex(),arg0);
}

void activePlayer_droneToPositionAtSpeed(f32* arg0,f32 arg1)
{
    character_droneToPositionAtSpeed(character_getActiveIndex(),arg0,arg1);
}

void activePlayer_droneToPositionInTime(f32* arg0, f32 arg1)
{
    character_droneToPositionInTime(character_getActiveIndex(),arg0,arg1);
}

void activePlayer_droneToPositionAtAverageSpeed(f32* arg0,f32 arg1)
{
    character_droneToPositionAtAverageSpeed(character_getActiveIndex(),arg0,arg1);
}

s32 activePlayer_canPerformAction(s32 arg0,s32 arg1)
{
    return character_canPerformAction(character_getActiveIndex(),arg0,arg1);
}

s32 activePlayer_canStartAction(s32 arg0,s32 arg1)
{
    return character_canStartAction(character_getActiveIndex(),arg0,arg1);
}

void activePlayer_pushOutOfBox(s32 arg0,s32 arg1)
{
    character_pushOutOfBox(character_getActiveIndex(),arg0,arg1);
}

void activePlayer_pushOutOfBoxAroundPoint(s32 arg0, s32 arg1, s32 arg2, f32 arg3) {
    character_pushOutOfBoxAroundPoint(character_getActiveIndex(), arg0, arg1, arg2, arg3);
}

void activePlayer_pushOutOfCylinder(f32 *arg0, f32 arg1, f32 arg2, f32 arg3) {
    character_pushOutOfCylinder(character_getActiveIndex(), arg0, arg1, arg2, arg3);
}

s32 activePlayer_pushOutOfSphere(f32 arg0[3], f32 arg1, f32 arg2)
{
    return character_pushOutOfSphere(character_getActiveIndex(), arg0, arg1, arg2);
}

void activePlayer_affectCurrentHealth(s32 arg0)
{
    character_affectCurrentHealth(character_getActiveIndex(),arg0);
}

void activePlayer_decrementCurrentHealth(void) {
    activePlayer_affectCurrentHealth(-1);
}

void activePlayer_setHealthHudVisible(u32 arg0)
{
    player_setHealthHudVisible(arg0);
}

s32 activePlayer_getCurrentHealth()
{
    return character_getCurrentHealth(character_getActiveIndex());
}

s32 activePlayer_getMaxHealth()
{
    return character_getMaxHealth(character_getActiveIndex());
}

void activePlayer_incrementCurrentHealth()
{
    activePlayer_affectCurrentHealth(0x1);
}

void activePlayer_setCurrentHealth(s32 arg0)
{
    character_setCurrentHealth(character_getActiveIndex(),arg0);
}

void activePlayer_setStateAndControl(s32 arg0)
{
    character_setStateAndControl(character_getActiveIndex(),arg0);
}

s32 activePlayer_getActionForTarget(ActorMarker* arg0)
{
    return character_getActionForTarget(character_getActiveIndex(),arg0);
}

void func_8008FCF4(s32 arg0)
{
    character_getTargetAction(character_getActiveIndex(),arg0);
}

void activePlayer_getAnimCtrl()
{
    character_getAnimCtrl(character_getActiveIndex());
}

//Get Transformation state of active character
TransformationId activePlayer_getTransformation()
{
    return character_getTransform(character_getActiveIndex());
}

//Return the bit mask for the Allow transformation value for the active character
s32 activePlayer_getTransformationBit()
{
    return character_getTransformBit(character_getActiveIndex());
}

f32 activePlayer_statetimer_get(BaStateTimerId arg0)
{
    return character_statetimer_get(character_getActiveIndex(),arg0);
}

s32 activePlayer_getFloorProperties()
{
    return character_getFloorProperties(character_getActiveIndex());
}

ActorMarker* activePlayer_getHeldMarker()
{
    return character_getHeldMarker(character_getActiveIndex());
}

PropId activePlayer_getHeldProp()
{
    return character_getHeldProp(character_getActiveIndex());
}

void activePlayer_getFirstHitSpherePosition(s32 arg0)
{
    character_getFirstHitSpherePosition(character_getActiveIndex(),arg0);
}

void activePlayer_getCoords(f32* arg0)
{
    character_getCoords(character_getActiveIndex(),arg0);
}

void activePlayer_getBodyPointPosition(s32 arg0,f32* arg1)
{
    character_getBodyPointPosition(character_getActiveIndex(),arg0,arg1);
}

void func_8008FEC8()
{
    func_800F58A0(character_getActiveIndex());
}

f32 activePlayer_getPitch()
{
    return character_getPitch(character_getActiveIndex());
}

s32 activePlayer_getControlState()
{
    return character_getControlState(character_getActiveIndex());
}

void activePlayer_getRotation(f32* arg0)
{
    character_getRotation(character_getActiveIndex(),arg0);
}

void activePlayer_getMoveCategory()
{
    character_getMoveCategory(character_getActiveIndex());
}

s32 func_8008FF94()
{
    return character_getMovementMode(character_getActiveIndex());
}

void activePlayer_get_velocity_vec3f(f32* arg0)
{
    character_get_velocity_vec3f(character_getActiveIndex(),arg0);
}

s32 activePlayer_getCameraIndex()
{
    return character_getCameraIndex(character_getActiveIndex());
}

f32 activePlayer_getYaw()
{
    return character_getYaw(character_getActiveIndex());
}

void func_80090038(s16 *pos, Struct_80090038 *arg1) {
    f32 fpos[3];

    ml_vec3s_to_vec3f(fpos, pos);
    character_checkInterruptWithPosition(arg1->unk1A_5, 0x58, fpos);
}

s32 activePlayer_isBButtonPressed()
{
    return character_pressButtonB(character_getActiveIndex());
}

void activePlayer_pressButtonA()
{
    character_pressButtonA(character_getActiveIndex());
}

void activePlayer_consumeHeldProp(s32 arg0)
{
    character_consumeHeldProp(character_getActiveIndex(),arg0);
}

s32 activePlayer_getInventByProp(PropId arg0)
{
    return character_getInventByProp(character_getActiveIndex(),arg0);
}

s32 func_80090128()
{
    func_800F6438(character_getActiveIndex());
}

void activePlayer_canReadInput()
{
    character_canReadInput(character_getActiveIndex());
}

s32 activePlayer_includedInTransformMask(s32 arg0)
{
    return character_includedInTransformMask(character_getActiveIndex(),arg0);
}

void func_800901A4()
{
    func_800F6634(character_getActiveIndex());
}

s32 activePlayer_isFacingPosition(f32* arg0,f32 arg1)
{
    return character_isFacingPosition(character_getActiveIndex(),arg0,arg1);
}

s32 activePlayer_getCount()
{
	return character_getCount();
}

void activePlayer_hasStateInterruptHandler()
{
    character_hasStateInterruptHandler(character_getActiveIndex());
}

s32 activePlayer_isStable()
{
    character_isStable(character_getActiveIndex());
}

s32 func_80090270()
{
    character_isUninterruptible(character_getActiveIndex());
}

s32 activePlayer_isUncontrolled(void) {
    return activePlayer_getControlState() != 0;
}

void func_800902BC()
{
    func_800F70EC(character_getActiveIndex());
}

s32 func_800902E4(f32 *arg0, f32 arg1, s32 arg2, Actor **arg3) {
    return character_tryPickupPropInHorizontalRange(character_getActiveIndex(), arg0, arg1, arg2, (s32)arg3);
}

void activePlayer_learnAbility(s32 arg0)
{
    character_learnAbility(character_getActiveIndex(),arg0);
}

void activePlayer_startTimedDrone(s32 arg0, f32 arg1, void *arg2, s32 arg3) {
    activePlayer_resetDrone();
    activePlayer_setDroneCallback(arg2, arg3);
    activePlayer_droneToPositionInTime(arg0, arg1);
}

void activePlayer_interruptWithPosition(s32 arg0,s32 arg1)
{
    character_interruptWithPosition(character_getActiveIndex(),arg0,arg1);
}

s32 activePlayer_launchToPosition(f32 *arg0) {
    return activePlayer_launchToPositionWithParams(arg0, 840.0f, -1500.0f);
}

s32 activePlayer_launchToPositionWithParams(f32 *arg0, f32 arg1, f32 arg2) {
    return character_launchToPositionWithParams(character_getActiveIndex(), arg0, arg1, arg2);
}

void func_80090434(s32 arg0)
{
    func_800F796C(character_getActiveIndex(),arg0);
}

void func_80090460(s32 arg0,s32 arg1)
{
    character_tryActorDamageInterrupt(character_getActiveIndex(),arg0,arg1);
}

void func_80090494(s32 arg0,s32 arg1)
{
    func_800F7A2C(character_getActiveIndex(),arg0,arg1);
}

void activePlayer_checkInterrupt(s32 arg0)
{
    character_checkInterrupt(character_getActiveIndex(),arg0);
}

s32 activePlayer_checkInterruptWithMarker(s32 arg0, ActorMarker* arg1)
{
    return character_checkInterruptWithMarker(character_getActiveIndex(),arg0,arg1);
}

s32 activePlayer_checkInterruptWithFloat(s32 arg0,f32 arg1)
{
    return character_checkInterruptWithFloat(character_getActiveIndex(),arg0,arg1);
}

s32 func_8009055C(s32 arg0,s32 arg1)
{
    return character_checkInterruptWithValue(character_getActiveIndex(),arg0,arg1);
}

s32 activePlayer_checkInterruptWithPosition(s32 arg0,f32* arg1)
{
    return character_checkInterruptWithPosition(character_getActiveIndex(),arg0,arg1);
}

void activePlayer_interruptWithMarkerAndValue(s32 arg0,s32 arg1)
{
    character_interruptWithMarkerAndValue(character_getActiveIndex(),arg0,arg1);
}

void activePlayer_setTransformation(TransformationId arg0)
{
    character_setTransformation(character_getActiveIndex(),arg0);
}

void activePlayer_statetimer_set(BaStateTimerId arg0,f32 arg1)
{
    character_statetimer_set(character_getActiveIndex(),arg0,arg1);
}

void activePlayer_setControlsLocked(s32 arg0)
{
    character_setControlsLocked(character_getActiveIndex(),arg0);
}

void func_80090684(s32 arg0)
{
    func_800F8200(character_getActiveIndex(),arg0);
}

void activePlayer_warpToPosition(s32 arg0)
{
    character_warpToPosition(character_getActiveIndex(),arg0);
}

void activePlayer_setRotation(f32* arg0)
{
    character_setRotation(character_getActiveIndex(),arg0);
}

void func_80090708(s32 arg0)
{
    character_setControlState(character_getActiveIndex(),arg0);
}

void activePlayer_setControlStateAtPosition(s32 arg0,f32* arg1)
{
    character_setControlStateWithPosition(character_getActiveIndex(),arg0,arg1);
}

void func_80090768(void* arg0)
{
    func_800F83B8(character_getActiveIndex(),arg0);
}

void activePlayer_getPendingCoords(f32* arg0)
{
    character_getPendingCoords(character_getActiveIndex(),arg0);
}

void activePlayer_setPendingCoords(f32* arg0)
{
    character_setPendingCoords(character_getActiveIndex(),arg0);
}

void activePlayer_requestTransformation(TransformationId arg0)
{
    character_requestTransformation(character_getActiveIndex(),arg0);
}

s32 activePlayer_tryThrowHeldProp()
{
    return character_tryThrowHeldProp(character_getActiveIndex());
}

void activePlayer_setControlStatePosition(s32 arg0)
{
    character_setControlStatePosition(character_getActiveIndex(),arg0);
}

void activePlayer_setStateFlag(s32 arg0) {
    character_setStateFlag(character_getActiveIndex(), arg0);
}
