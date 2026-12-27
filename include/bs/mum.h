#ifndef __BS_MUM_H__
#define __BS_MUM_H__

#include "core2/anctrl.h"
#include "core2/1E72EA0.h"
#include "ba/anim.h"
#include "ba/bounce.h"
#include "ba/flag.h"
#include "ba/key.h"
#include "ba/mum.h"
#include "ba/physics.h"
#include "ba/playerstate.h"
#include "ba/stick.h"
#include "ba/sudie.h"
#include "bs/drone.h"
#include "bs/mum/move.h"
#include "bs/rest.h"
#include "bs/state.h"
#include "core2/1E66990.h"
#include "core2/1E6B900.h"
#include "core2/1E6E870.h"
#include "core2/1E75710.h"
#include "core2/1E76CC0.h"
#include "core2/1E77A20.h"
#include "core2/1E78BF0.h"
#include "core2/1EB5980.h"
#include "core2/1ECA640.h"
#include "common.h"
#include "player.h"
#include <ultra64.h>

extern s32 D_80801140_bsmum[];
extern s32 D_80801150_bsmum[];
extern s32 D_80801160_bsmum[];
extern s32 D_80801170_bsmum[];
extern s32 D_80801180_bsmum[];
extern s32 D_80801190_bsmum[];
extern s32 D_808011A0_bsmum[];
extern s32 D_808011B0_bsmum[];

extern void _bsmum_handleInterrupt(PlayerState *self);
extern void _bsmum_exit(PlayerState *self);
extern void _bsmum_enter(PlayerState *self);
BsScript _bsmum_stateEB_getScript(BsScriptType);
BsScript _bsmum_stateF5_getScript(BsScriptType);
BsScript _bsmum_stateE9_getScript(BsScriptType);
BsScript _bsmum_stateE8_getScript(BsScriptType);
BsScript _bsmum_stateEA_getScript(BsScriptType);
extern void _bsmum_stateEC_end(PlayerState *self);
extern void _bsmum_stateEC_init(PlayerState *self);
extern void _bsmum_stateEC_update(PlayerState *self);
BsScript _bsmum_stateEC_getScript(BsScriptType);
BsScript _bsmum_stateF6_getScript(BsScriptType);
extern void _bsmum_updateSpeed(PlayerState *self);
BsScript _bsmum_stateEE_getScript(BsScriptType);
#endif // __BS_MUM_H__
