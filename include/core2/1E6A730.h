#ifndef __CORE2_1E6A730_H__
#define __CORE2_1E6A730_H__

#include "common.h"
#include <ultra64.h>

#include "ba/playerstate.h"

void func_80091054(PlayerState*);
void player_initWaterBubbles(PlayerState*);
void player_setWaterBubbleState(PlayerState *, s32);
void func_80091104(PlayerState*, s32);
void player_updateWaterBubbles(PlayerState*);
void player_spawnTrailBubbles(PlayerState *, f32, s32, s32);
void player_spawnSwimBubbles(PlayerState*, f32, s32);
#endif // __CORE2_1E6A730_H__
