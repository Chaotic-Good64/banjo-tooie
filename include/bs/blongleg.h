#ifndef __BS_BLONGLEG_H__
#define __BS_BLONGLEG_H__

#include "common.h"
#include "player.h"

#include "ba/alarm.h"
#include "ba/anim.h"
#include "ba/dust.h"
#include "ba/flag.h"
#include "ba/input.h"
#include "ba/key.h"
#include "ba/physics.h"
#include "ba/playerstate.h"
#include "ba/roll.h"
#include "ba/statetimer.h"
#include "ba/stick.h"
#include "ba/timer.h"

#include "bs/drone.h"
#include "bs/rest.h"
#include "bs/state.h"

#include "core2/1E66990.h"
#include "core2/1E6B900.h"
#include "core2/1E75710.h"
#include "core2/1E76880.h"
#include "core2/1E77A20.h"
#include "core2/1E78BF0.h"
#include "core2/1E79FD0.h"
#include "core2/1E76CC0.h"
#include "core2/1EA0AA0.h"
#include "core2/1ECA640.h"
#include "bs.h"
// Code
s32 bsblongleg_isInWater(PlayerState*);
void bsblongleg_playStepSound(PlayerState*, s32);
void bsblongleg_setSpeedFromStick(PlayerState*);
void bsblongleg_updateAlarm(PlayerState*);
void bsblongleg_enterStilt(PlayerState*);
void bsblongleg_exitStilt(PlayerState*);
void bsblongleg_startExtension(PlayerState*);
void bsblongleg_startRetraction(PlayerState*);
void bsblongleg_initStilt(PlayerState*);
void bsblongleg_updateExtension(PlayerState*);
void bsblongleg_freeStilt(PlayerState*);
s32 bsblongleg_wadingBootsStart_getScript(s32);
BsScript _bsblongleg_wadingBootsStart_getScript(BsScriptType);
void bsblongleg_enterWalk(PlayerState*);
void bsblongleg_updateWalk(PlayerState*);
void bsblongleg_state26_end(PlayerState*);
s32 bsblongleg_state26_getScript(s32);
BsScript _bsblongleg_state26_getScript(BsScriptType);

void bsblongleg_enterRun(PlayerState*);
void bsblongleg_updateRun(PlayerState*);
void bsblongleg_state27_end(PlayerState*);
s32 bsblongleg_state27_getScript(s32);
BsScript _bsblongleg_state27_getScript(BsScriptType);

void bsblongleg_startRetractionAnim(PlayerState*);
void bsblongleg_startRetractionLandingAnim(PlayerState*);
void bsblongleg_initRetraction(PlayerState*);
void bsblongleg_updateRetraction(PlayerState*);
void bsblongleg_state29_end(PlayerState*);
s32 bsblongleg_state29_getScript(s32);
BsScript _bsblongleg_state29_getScript(BsScriptType);

void bsblongleg_enterJump(PlayerState*);
void bsblongleg_updateJump(PlayerState*);
void bsblongleg_exitJump(PlayerState*);
s32 bsblongleg_state28_getScript(s32);
BsScript _bsblongleg_state28_getScript(BsScriptType);

void bsblongleg_enterSlide(PlayerState*);
void bsblongleg_updateSlide(PlayerState*);
void bsblongleg_state55_end(PlayerState*);
s32 bsblongleg_state55_getScript(s32);
BsScript _bsblongleg_state55_getScript(BsScriptType);
void bsblongleg_exitRest(PlayerState*);
void bsblongleg_startRest(PlayerState*);
void bsblongleg_updateRest(PlayerState*);
s32 bsblongleg_state62_getScript(s32);
BsScript _bsblongleg_state62_getScript(BsScriptType);

void bsblongleg_startDrone(PlayerState*);
void bsblongleg_updateDrone(PlayerState*);
void bsblongleg_exitDrone(PlayerState*);
s32 bsblongleg_state9B_getScript(s32);

#endif
