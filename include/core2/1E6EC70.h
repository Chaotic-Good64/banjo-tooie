#ifndef __CORE2_1E6EC70_H__
#define __CORE2_1E6EC70_H__

#include <ultra64.h>

#include "common.h"
#include "ba/playerstate.h"

// Code
s32 func_80095380(void);
// player_getFallResponse
// player_getFallResponseForHeight
// player_updateFallResponse
s32 player_getCurrentFallResponse(PlayerState*, s32*);
// player_getFallDistance
s32 player_getFallState(PlayerState *);
void player_setFallState(PlayerState*, s32);
void player_resetFallState(PlayerState*);
void player_updateFallState(PlayerState*);
void player_setFallPosition(PlayerState *);

#endif // __CORE2_1E6EC70_H__
