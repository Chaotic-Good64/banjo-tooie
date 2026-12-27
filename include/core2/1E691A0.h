#ifndef __CORE2_1E691A0_H__
#define __CORE2_1E691A0_H__

#include "common.h"
#include "transformations.h"
#include "core2/1ECE0B0.h"

void activePlayer_resetDrone();
void func_8008F8D8(s32);
void activePlayer_setDroneCallback(void*, ActorMarker*);
void func_8008F938(s32);
void activePlayer_setDroneTargetPosition(f32*);
void activePlayer_droneToPositionAtSpeed(f32*, f32);
void activePlayer_droneToPositionAtAverageSpeed(f32*, f32);
s32 activePlayer_canPerformAction(s32, s32);
s32 activePlayer_canStartAction(s32, s32);
void activePlayer_pushOutOfCylinder(f32*, f32, f32, f32);
s32 activePlayer_pushOutOfSphere(f32[3], f32, f32);
void activePlayer_setHealthHudVisible(u32 a0);
s32 activePlayer_getCurrentHealth();
s32 activePlayer_getMaxHealth();
void activePlayer_incrementCurrentHealth();
s32 activePlayer_getActionForTarget(ActorMarker*);
TransformationId activePlayer_getTransformation();
s32 activePlayer_getTransformationBit();
s32 activePlayer_getFloorProperties();
ActorMarker* activePlayer_getHeldMarker();
PropId activePlayer_getHeldProp();
void activePlayer_getCoords(f32*);
void activePlayer_getBodyPointPosition(s32, f32*);
f32 activePlayer_getPitch();
void activePlayer_getRotation(f32*);
s32 func_8008FF94();
void activePlayer_get_velocity_vec3f(f32*);
s32 activePlayer_getCameraIndex();
f32 activePlayer_getYaw(void);
s32 activePlayer_isBButtonPressed();
void activePlayer_consumeHeldProp(s32);
s32 activePlayer_getInventByProp(PropId);
s32 func_80090128();
//Does the current character match given transformation
s32 activePlayer_includedInTransformMask(s32); 
s32 activePlayer_isFacingPosition(f32*, f32);
s32 activePlayer_isStable(void);
s32 func_80090270(void);
s32 func_800902E4(f32*, f32, s32, Actor**);
void activePlayer_learnAbility(s32);
s32 activePlayer_launchToPosition(f32[3]);
void activePlayer_checkInterrupt(s32);
s32 activePlayer_checkInterruptWithMarker(s32, ActorMarker*);
s32 activePlayer_checkInterruptWithPosition(s32, f32*);
void activePlayer_setControlsLocked(s32);
void activePlayer_setRotation(f32[3]);
void func_80090708(s32);
void activePlayer_setControlStateAtPosition(s32, f32[3]);
void func_80090768(void*);
void activePlayer_setPendingCoords(f32[3]);
void activePlayer_requestTransformation(TransformationId);
s32 activePlayer_tryThrowHeldProp();
#endif
