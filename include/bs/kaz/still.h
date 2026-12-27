#ifndef __BS_KAZ_STLL_H__
#define __BS_KAZ_STLL_H__

#include <ultra64.h>

#include "core2/anctrl.h"
#include "ba/anim.h"
#include "ba/drone.h"
#include "ba/duo.h"
#include "ba/input.h"
#include "ba/key.h"
#include "ba/physics.h"
#include "ba/playerstate.h"
#include "ba/shoes.h"
#include "ba/stick.h"
#include "ba/yaw.h"
#include "bs/kaz.h"
#include "bs/rest.h"
#include "core2/1E66990.h"
#include "core2/1E6E870.h"
#include "core2/1E6A190.h"
#include "core2/1E76CC0.h"
#include "core2/1E78BF0.h"
#include "player.h"
#include "bs.h"
extern void _bskazstill_exit(PlayerState *self);
extern void _bskazstill_enter(PlayerState *self);
extern void _bskazstill_update(PlayerState *self);
extern BsScript _bskazstill_stateBB_getScript(BsScriptType);
extern BanjoStateId _bskazstill_entrypoint_4(PlayerState *self, BanjoStateId arg1);
extern void _bskazstill_stateDE_end(PlayerState *self);
extern void _bskazstill_stateDE_init(PlayerState *self);
extern void _bskazstill_stateDE_update(PlayerState *self);
extern BsScript _bskazstill_stateDE_getScript(BsScriptType);

BsScript _bskazstill_state93_getScript(BsScriptType);
BsScript _bskazstill_entrypoint_10(BsScriptType);

#endif // __BS_KAZ_STLL_H__
