#ifndef __BS_KAZ_STILT_H__
#define __BS_KAZ_STILT_H__

#include <ultra64.h>

#include "core2/anctrl.h"
#include "ba/playerstate.h"
#include "ba/anim.h"
#include "ba/yaw.h"
#include "ba/roll.h"
#include "ba/stick.h"
#include "ba/statetimer.h"
#include "ba/flag.h"
#include "bs/kaz.h"
#include "ba/alarm.h"
#include "ba/timer.h"
#include "ba/physics.h"
#include "bs/rest.h"
#include "ba/input.h"
#include "core2/1E66990.h"
#include "core2/1E6F080.h"
#include "core2/1E75710.h"
#include "core2/1E75920.h"
#include "core2/1E76880.h"
#include "core2/1E76CC0.h"
#include "core2/1E77A20.h"
#include "core2/1E78BF0.h"
#include "core2/1E79FD0.h"
#include "core2/1E7BFA0.h"
#include "core2/1E9A960.h"
#include "core2/1EA0AA0.h"
#include "core2/1ECA640.h"
#include "core2/1ECB0F0.h"
#include "player.h"
#include "bs.h"
extern void _bskazstilt_enterExtend(PlayerState *self);
extern void _bskazstilt_updateExtend(PlayerState *self);
extern void _bskazstilt_exitAndFreeSound(PlayerState *self);
BsScript _bskazstilt_kazWadingBootsStart_getScript(BsScriptType);
extern void _bskazstilt_enterWalk(PlayerState *self);
extern void _bskazstilt_updateWalk(PlayerState *self);
extern void _bskazstilt_state48_end(PlayerState *self);
BsScript _bskazstilt_state48_getScript(BsScriptType);
extern void _bskazstilt_enterRun(PlayerState *self);
extern void _bskazstilt_updateRun(PlayerState *self);
extern void _bskazstilt_state49_end(PlayerState *self);
BsScript _bskazstilt_state49_getScript(BsScriptType);
extern void _bskazstilt_startRetract(PlayerState *self);
extern void _bskazstilt_updateRetract(PlayerState *self);
extern void _bskazstilt_state4B_end(PlayerState *self);
extern BsScript _bskazstilt_state4B_getScript(BsScriptType);
extern void _bskazstilt_enterJump(PlayerState *self);
extern void _bskazstilt_state4A_update(PlayerState *self);
extern void _bskazstilt_exitJump(PlayerState *self);
BsScript _bskazstilt_state4A_getScript(BsScriptType);
extern void _bskazstilt_enterSlide(PlayerState *self);
extern void _bskazstilt_updateSlide(PlayerState *self);
extern void _bskazstilt_state4D_end(PlayerState *self);
extern BsScript _bskazstilt_state4D_getScript(BsScriptType);
extern void _bskazstilt_exitRest(PlayerState *self);
extern void _bskazstilt_state4E_init(PlayerState *self);
extern void _bskazstilt_updateRest(PlayerState *self);
extern BsScript _bskazstilt_state4E_getScript(BsScriptType);
extern void _bskazstilt_startDrone(PlayerState *self);
extern void _bskazstilt_updateDrone(PlayerState *self);
extern void _bskazstilt_exitDrone(PlayerState *self);
extern BsScript _bskazstilt_state5C_getScript(BsScriptType);

#endif // __BS_KAZ_STILT_H__
