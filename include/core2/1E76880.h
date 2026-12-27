#ifndef __CORE2_1E76880_H__
#define __CORE2_1E76880_H__

#include "common.h"

#include <ultra64.h>

#include "ba/playerstate.h"

void yaw_initStickControl(PlayerState*);
void yaw_setTurnThreshold(PlayerState *, f32);
void yaw_updateByStickMode(PlayerState*);
void yaw_setStickMode(PlayerState *, s32);
s32 yaw_getStickMode(PlayerState*);
void player_tiltToFloorSlope(PlayerState *, s32, f32);
void player_tiltToFullFloorSlope(PlayerState *, s32);

#endif // __CORE2_1E76880_H__
