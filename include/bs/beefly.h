#ifndef __BS_BEEFLY_H__
#define __BS_BEEFLY_H__

#include <ultra64.h>

#include "common.h"
#include "player.h"

#include "ba/anim.h"
#include "ba/bee.h"
#include "ba/flag.h"
#include "ba/key.h"
#include "ba/playerstate.h"
#include "ba/physics.h"
#include "ba/roll.h"
#include "ba/stick.h"

#include "bs/rest.h"
#include "bs/state.h"

#include "ba/boost.h"
#include "ba/buzz.h"
#include "ba/fly.h"
#include "ba/fpctrl.h"

#include "bs/bee.h"

#include "nc/ba/fly.h"

#include "core1/1E2B200.h"

#include "core2/anctrl.h"

#include "core2/1E6B900.h"
#include "core2/1E75710.h"
#include "core2/1E75920.h"
#include "core2/1E76360.h"
#include "core2/1E76CC0.h"
#include "core2/1E8F430.h"
#include "core2/1E93440.h"
#include "core2/1EB5980.h"
#include "core2/1ECA640.h"
#include "core2/1EB5980.h"

// Code
void bsbeefly_spawnParticles(PlayerState*);
void bsbeefly_spawnWeatherParticles(PlayerState*);
void bsbeefly_enterLaunch(PlayerState*);
void bsbeefly_updateLaunch(PlayerState*);
void bsbeefly_exitBeeMode(PlayerState*);
s32 bsbeefly_state8B_getScript(s32);
void bsbeefly_exit(PlayerState*);
void bsbeefly_enter(PlayerState*);
void bsbeefly_updateSteering(PlayerState*);
void bsbeefly_handleInterrupt(PlayerState*);
void bsbeefly_enterFlight(PlayerState*);
void bsbeefly_updateFlight(PlayerState*);
void bsbeefly_exitBeeFlight(PlayerState*);
s32 bsbeefly_state8C_getScript(s32);
void bsbeefly_enterRest(PlayerState*);
void bsbeefly_state8D_update(PlayerState*);
void bsbeefly_exitRest(PlayerState*);
s32 bsbeefly_state8D_getScript(s32);
void bsbeefly_resetGravity(PlayerState*);
void bsbeefly_enterFlightAction(PlayerState*);
void bsbeefly_selectFlightEndState(PlayerState*);
s32 bsbeefly_stateC0_getScript(s32);
void bsbeefly_state18C_end(PlayerState*);
void bsbeefly_startDive(PlayerState*);
void bsbeefly_selectLandingState(PlayerState*);
s32 bsbeefly_state18C_getScript(s32);

#endif // __BS_BEEFLY_H__
