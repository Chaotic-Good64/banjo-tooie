#ifndef __CORE2_1E6E760_H__
#define __CORE2_1E6E760_H__

#include "common.h"
#include "ba/playerstate.h"

f32 player_getSpeed(PlayerState*);
void player_setSpeed(PlayerState*, s32, s32, f32);
void player_resetSpeeds(PlayerState*);

#endif