#ifndef __CORE2_1E71B00_H__
#define __CORE2_1E71B00_H__

#include <ultra64.h>

#include "common.h"
#include "core2/1E71B00.h"
#include "core2/1E75920.h"
#include "core2/1E77A20.h"
#include "core2/1EA0690.h"
#include "core2/1EB2840.h"
#include "core2/1EB93C0.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ECD170.h"
#include "gc/cubesearch.h"
#include "gs/propctrl.h"
#include "ba/playerstate.h"

void player_initModelPose(PlayerState*);
void player_setModelPoseFlags(PlayerState*, s32, s32);
void player_setModelPoseValues(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4);
void player_setModelPoseOffset(PlayerState*, f32*);
void player_setModelPoseColor(u8 *arg0, f32 *arg1);
void player_setModelPoseScale(PlayerState*, f32);
void bs_resetClimbState(PlayerState*);
void player_getClimbBase_pos(PlayerState*, f32*);
f32 player_getClimbBase_height(PlayerState*);
s32 bs_findClimbSurface(PlayerState*, f32*);
f32 player_getLadderAngle(PlayerState*);
s32 player_getClimbType(PlayerState*);
f32 player_getPoleThickness(PlayerState*);
s32 func_80098634();
s32 func_80098640(PlayerState*);
f32 player_getClimbTop_height(PlayerState*);
void bs_setClimbSurface(PlayerState*, f32*, f32*, f32, s32, s32);
void player_startPoleClimb(PlayerState*, f32*, f32*, f32, s32, s32);
void player_startLadderClimb(PlayerState*, f32*, f32*, f32, s32, s32, f32);
void bs_updateClimbState(PlayerState*);
void player_exitPoleClimb(PlayerState*);

#endif // __CORE2_1E71B00_H__
