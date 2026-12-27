#ifndef __BA_DRONE_H__
#define __BA_DRONE_H__

#include "common.h"
#include "ba/physics.h"
#include "ba/playerstate.h"
#include "ba/data.h"
#include "ba/drone.h"
#include "ba/flag.h"
#include "ba/move/goto.h"
#include "bs/state.h"
#include "core2/1E66990.h"
#include "core2/1E75920.h"
#include "core2/1E77A20.h"
#include "core2/1EC8070.h"
#include "player.h"

s32 _badrone_getStructSize();
s32 _badrone_entrypoint_1(PlayerState* self);
void _badrone_entrypoint_2(PlayerState* self, f32* arg1);
s32 _badrone_getState(PlayerState* self);
void _badrone_applyPendingState(PlayerState* self);
void _badrone_reset(PlayerState* self);
void _badrone_runCallback(PlayerState* self);
s32 _badrone_isGravityEnabled(PlayerState* self);
void _badrone_getGotoTarget(PlayerState* self, f32* arg1, f32* arg2, f32* arg3);
s32 _badrone_isReturnToControlEnabled(PlayerState* self);
void _badrone_setGravityEnabled(PlayerState* self, s32 arg1);
void _badrone_setCallback(PlayerState* self, s32 arg1, ActorMarker* arg2);
void _badrone_setReturnToControlEnabled(PlayerState* self, s32 arg1);
void _badrone_setTargetPosition(PlayerState* self, f32* arg1);
void _badrone_gotoPositionAtSpeed(PlayerState* self, f32* arg1, f32 arg2);
void _badrone_gotoPositionInTime(PlayerState* self, f32* arg1, f32 arg2);
void _badrone_gotoPositionAtAverageSpeed(PlayerState* self, f32* arg1, f32 arg2);
BanjoStateId _badrone_entrypoint_17(PlayerState* self);
BanjoStateId _badrone_entrypoint_18(PlayerState* self, s32 arg1);
BanjoStateId _badrone_entrypoint_19(PlayerState* self);
BanjoStateId _badrone_entrypoint_20(PlayerState* self, f32* arg1, s32 arg2);
BanjoStateId _badrone_entrypoint_21(PlayerState* self);
BanjoStateId _badrone_entrypoint_22(PlayerState* self, f32* arg1);
BanjoStateId _badrone_entrypoint_23(PlayerState* self, f32* arg1);
BanjoStateId _badrone_entrypoint_24(PlayerState* self);
BanjoStateId _badrone_entrypoint_25(PlayerState* self);
BanjoStateId _badrone_entrypoint_26(PlayerState* self);
BanjoStateId _badrone_entrypoint_27(PlayerState* self);
BanjoStateId _badrone_entrypoint_28(PlayerState* self);
BanjoStateId _badrone_entrypoint_29(PlayerState* self);
int _badrone_isDryMode(PlayerState* self);
s32 _badrone_isGoingToPosition(PlayerState* self);
void _badrone_initCurrentAndPendingState(PlayerState* self);
void _badrone_entrypoint_33(PlayerState* self, f32* arg1);

#endif // __BA_DRONE_H__
