#ifndef __CORE2_1E700B0_H__
#define __CORE2_1E700B0_H__

#include "common.h"
#include "ba/playerstate.h"
#include "ba/hitspline.h"
#include "ba/statetimer.h"
#include "ba/yaw.h"
#include "ba/hitspline.h"
#include "core2/1ECB9F0.h"
#include "core2/1E6F080.h"
#include "core2/1E75920.h"
#include "core2/1E97EF0.h"
#include "core2/1E9F060.h"
#include "core2/1EA0210.h"
#include "core2/1EC3810.h"
#include "core2/1EA1DA0.h"
#include "core2/1EC8070.h"
#include "core2/1ECB0F0.h"
#include "core2/1EADCF0.h"
#include "core2/1EC9740.h"
#include "core2/1ED4440.h"
#include "core2/1E97EF0.h"
#include "core1/1E2B200.h"

s32 player_findWallCrossing(f32[3], f32[3], f32[3], f32[3]);
s32 player_hasWallCrossing(f32[3], f32[3], f32[3], f32[3]);
s32 player_checkLedge(ba_unknown_98_s*, f32*, f32*, f32, f32, f32);
s32 player_hasVerticalCollision(PlayerState*, f32*, f32*, f32, f32);
s32 player_hasSideCollision(f32*, f32*, f32);
s32 player_checkSideClearance(PlayerState*, f32*, f32);
s32 player_updateLedgeCollision(PlayerState*, f32*);
f32 player_getCollisionYaw(PlayerState*);
u8 func_80097524(PlayerState*);
s32 player_hasClimbClearance(PlayerState*);
s32 player_checkGripGrabCollision(PlayerState*);
void player_startGripCooldown(PlayerState*);
void player_startGripCollision(PlayerState*);
void player_updateGripCollision(PlayerState*);

#endif
