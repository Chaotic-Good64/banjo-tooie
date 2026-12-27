#ifndef __BS_KAZ_JUMP_H__
#define __BS_KAZ_JUMP_H__

#include "common.h"
#include <ultra64.h>

#include "core2/anctrl.h"
#include "ba/anim.h"
#include "ba/flag.h"
#include "ba/input.h"
#include "ba/key.h"
#include "ba/physics.h"
#include "ba/playerstate.h"
#include "ba/stick.h"
#include "ba/timer.h"
#include "ba/yaw.h"
#include "bs/kaz.h"
#include "bs/kaz/move.h"
#include "bs/kaz/shock.h"
#include "core2/1E66990.h"
#include "core2/1E67DA0.h"
#include "core2/1E6B900.h"
#include "core2/1E6EC70.h"
#include "core2/1E75710.h"
#include "core2/1E76880.h"
#include "core2/1E76CC0.h"
#include "core2/1E77A20.h"
#include "core2/1E78BF0.h"
#include "core2/1EA0690.h"

extern void _bskazjump_startJump(PlayerState *self);
extern void _bskazjump_updateJump(PlayerState *self);
extern void _bskazjump_resetJump(PlayerState *self);
BsScript _bskazjump_stateBD_getScript(BsScriptType);
extern void _bskazjump_stateDF_end(PlayerState *self);
extern void _bskazjump_startLanding(PlayerState *self);
extern void _bskazjump_updateLanding(PlayerState *self);
BsScript _bskazjump_stateDF_getScript(BsScriptType);
extern void _bskazjump_startFall(PlayerState *self);
extern void _bskazjump_updateFall(PlayerState *self);
extern void _bskazjump_exit(PlayerState *self);
BsScript _bskazjump_stateE1_getScript(BsScriptType);
extern void _bskazjump_resetTilt(PlayerState *self);
extern void _bskazjump_stateE0_init(PlayerState *self);
extern void _bskazjump_stateE0_update(PlayerState *self);
BsScript _bskazjump_stateE0_getScript(BsScriptType);

#endif // __BS_KAZ_JUMP_H__
