#ifndef __CORE2_1E77A20_H__
#define __CORE2_1E77A20_H__

#include "common.h"

#include <ultra64.h>
#include "ba/yaw.h"
#include "core1/1E2B200.h"
#include "core2/1E6B900.h"
#include "core2/1E6F080.h"
#include "core2/1E75710.h"
#include "core2/1E75920.h"
#include "core2/1E76360.h"
#include "core2/1EC8070.h"
#include "core2/1ECD170.h"
#include "memory.h"
#include "ba/playerstate.h"
#include "bs/state.h"

f32 player_getHitSphereRadius(PlayerState *, s32);
void player_getHitSpherePosition(PlayerState *, s32, f32 *);
void func_8009E388(s32);
void player_initHitSpheres(PlayerState*);
void player_restoreHitSpheres(PlayerState *);
void player_saveHitSpheres(PlayerState *);
void player_setHitSpherePositionCallback(PlayerState*, s32, void (*)(PlayerState*, s32, s32));
void player_setHitSphereAngledOffset(PlayerState*, s32, f32, f32, f32);
void player_setHitSphereHeightOffset(PlayerState *, s32, f32);
void player_setHitSphereRadius(PlayerState *, s32, f32);
void player_setHitSphereModelPoint(PlayerState *, s32, s32);
s32 bs_getStructSize(void);
void bs_setState(PlayerState*, BanjoStateId);
s32 bs_hasCurrentStateFlags(PlayerState*, s32);
s32 bs_hasNextStateFlags(PlayerState *, s32);
s32 bs_hasPreviousStateFlags(PlayerState *, s32);
s16 bs_getInterruptType(PlayerState *);
BanjoStateId bs_getCurrentState(PlayerState*);
BanjoStateId bs_getNextState(PlayerState*);
BanjoStateId bs_getPreviousState(PlayerState*);
s32 bs_matchesCurrentStateType(PlayerState*, BanjoStateType);
s32 bs_matchesNextStateType(PlayerState *, BanjoStateType);
s32 bs_matchesPreviousStateType(PlayerState *, BanjoStateType);
void bs_resetStates(PlayerState*);
s32 bs_checkInterrupt(PlayerState*, s32);
void bs_setInterruptResponse(PlayerState *, s32);
void bs_stateUpdate(PlayerState*);

#endif // __CORE2_1E77A20_H__
