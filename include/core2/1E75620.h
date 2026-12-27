#ifndef __CORE2_1E75620_H__
#define __CORE2_1E75620_H__

#include <ultra64.h>

#include "ba/playerstate.h"

s32 player_getDamageState(PlayerState*);
void player_resetDamageState(PlayerState*);
void player_startDamageTimer(PlayerState *);
void player_setDamageTimer(PlayerState *, f32);
void player_updateDamageTimer(PlayerState*);

#endif // __CORE2_1E75620_H__
