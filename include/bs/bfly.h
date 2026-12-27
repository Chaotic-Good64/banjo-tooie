#ifndef __BS_BFLY_H__
#define __BS_BFLY_H__

#include "common.h"

#include "ba/anim.h"
#include "ba/dust.h"
#include "ba/flag.h"
#include "ba/fpctrl.h"
#include "ba/input.h"
#include "ba/key.h"
#include "ba/motor.h"
#include "ba/physics.h"
#include "ba/playerstate.h"
#include "ba/roll.h"
#include "ba/statemem.h"
#include "ba/stick.h"
#include "ba/sudie.h"
#include "ba/timer.h"
#include "ba/yaw.h"

#include "bs/state.h"
#include "bs/drone.h"

#include "ch/usefeather.h"

#include "ba/boost.h"
#include "ba/fly.h"

#include "nc/ba/die.h"

#include "core1/1E29B60.h"
#include "core1/1E2B200.h"

#include "core2/anctrl.h"

#include "core2/1E66990.h"
#include "core2/1E67DA0.h"
#include "core2/1E6B900.h"
#include "core2/1E6F080.h"
#include "core2/1E72EA0.h"
#include "core2/1E75710.h"
#include "core2/1E76500.h"
#include "core2/1E76880.h"
#include "core2/1E76CC0.h"
#include "core2/1E77A20.h"
#include "core2/1E78BF0.h"
#include "core2/1E79FD0.h"
#include "core2/1E7BFA0.h"
#include "core2/1E7D460.h"
#include "core2/1E93440.h"
#include "core2/1EA0690.h"
#include "core2/1EA3AA0.h"
#include "core2/1EB2840.h"
#include "core2/1EB5980.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ECB9F0.h"
#include "bs.h"
// Code
void bsbfly_spawnFeathers(PlayerState*);
void bsbfly_setFlightControls(PlayerState*);
void bsbfly_enter(PlayerState*);
void bsbfly_exit(PlayerState*);
void bsbfly_enterLaunch(PlayerState*);
void bsbfly_updateLaunch(PlayerState*);
void bsbfly_exitLaunch(PlayerState*);
s32 bsbfly_flightLaunch_getScript(s32);
BsScript _bsbfly_flightLaunch_getScript(BsScriptType);
void func_8080042C_bsbfly(PlayerState*);
void bsbfly_exitAiming(PlayerState*);
void bsbfly_enterFly(PlayerState*);
void bsbfly_updateFlight(PlayerState*);
s32 bsbfly_flying_getScript(s32);
BsScript _bsbfly_flying_getScript(BsScriptType);
void bsbfly_setTargetPosition(PlayerState*);
void bsbfly_setDivePhase(PlayerState*, s32);
void bsbfly_updateVelocityFromStick(PlayerState*);
void bsbfly_enterDive(PlayerState*);
s32 bsbfly_getCollisionState(PlayerState*, s32);
void bsbfly_updateDive(PlayerState*);
void bsbfly_exitDive(PlayerState*);
s32 bsbfly_state2A_getScript(s32);
BsScript _bsbfly_state2A_getScript(BsScriptType);
void bsbfly_updateStateExit(PlayerState*);
void bsbfly_enterFall(PlayerState*);
void bsbfly_updateFall(PlayerState*);
s32 bsbfly_state57_getScript(s32);
BsScript _bsbfly_state57_getScript(BsScriptType);
void bsbfly_spawnDustRing(PlayerState*);
void bsbfly_enterHit(PlayerState*);
void bsbfly_updateHitEffects(PlayerState*);
void bsbfly_updateHit(PlayerState*);
void bsbfly_exitFall(PlayerState*);
s32 bsbfly_state58_getScript(s32);
BsScript _bsbfly_state58_getScript(BsScriptType);
void bsbfly_enterFlightAction(PlayerState*);
void bsbfly_state59_update(PlayerState*);
void bsbfly_exitFlight(PlayerState*);
s32 bsbfly_state59_getScript(s32);
BsScript _bsbfly_state59_getScript(BsScriptType);
void bsbfly_startDive(PlayerState*);
void bsbfly_state91_update(PlayerState*);
void bsbfly_state91_end(PlayerState*);
s32 bsbfly_state91_getScript(s32);
BsScript _bsbfly_state91_getScript(BsScriptType);
void bsbfly_startFlight(PlayerState*);
void bsbfly_selectFlightEndState(PlayerState*);
void bsbfly_exitGravity(PlayerState*);
s32 bsbfly_state18_getScript(s32);
BsScript _bsbfly_state18_getScript(BsScriptType);
void bsbfly_enterAim(PlayerState*);
void bsbfly_updateAim(PlayerState*);
void bsbfly_state76_end(PlayerState*);
s32 bsbfly_state76_getScript(s32);
BsScript _bsbfly_state76_getScript(BsScriptType);
void bsbfly_handleInterrupt(PlayerState*);
void bsbfly_enterDrone(PlayerState*);
void bsbfly_updateDrone(PlayerState*);
void bsbfly_exitDrone(PlayerState*);
s32 bsbfly_entrypoint_9(s32);
BsScript _bsbfly_entrypoint_9(BsScriptType);
#endif // __BS_BFLY_H__
