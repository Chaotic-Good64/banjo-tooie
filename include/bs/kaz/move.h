#ifndef __BS_KAZ_MOVE_H__
#define __BS_KAZ_MOVE_H__

#include "common.h"
#include <ultra64.h>

#include "core2/anctrl.h"
#include "ba/anim.h"
#include "ba/drone.h"
#include "ba/duo.h"
#include "ba/dust.h"
#include "ba/input.h"
#include "ba/key.h"
#include "ba/physics.h"
#include "ba/playerstate.h"
#include "ba/roll.h"
#include "ba/shoes.h"
#include "ba/stick.h"
#include "ba/yaw.h"
#include "bs/kaz.h"
#include "bs/splat.h"
#include "core2/1E66990.h"
#include "core2/1E6F080.h"
#include "core2/1E75710.h"
#include "core2/1E76880.h"
#include "core2/1E77A20.h"
#include "core2/1E78BF0.h"
#include "core2/1E7BFA0.h"
#include "core2/1ECA640.h"
#include "player.h"

extern s32 D_80800C70_bskazmove[];
extern s32 D_80800C80_bskazmove[];

extern void _bskazmove_updateSpeed(PlayerState *self);
extern void _bskazmove_end(PlayerState *self);
extern void _bskazmove_initAnimation(PlayerState *self);
extern void _bskazmove_update(PlayerState *self);
extern BsScript _bskazmove_stateBC_getScript(BsScriptType);

extern void _bskazmove_setShoeAnimation(PlayerState *self, s32 arg1);
extern void _bskazmove_playFootsteps(PlayerState *self);
extern void _bskazmove_resetTilt(PlayerState *self);
extern void _bskazmove_init(PlayerState *self);
extern void _bskazmove_updateShoeMovement(PlayerState *self);
extern BsScript _bskazmove_stateC7_getScript(BsScriptType);
extern void _bskazmove_updateShoeEffect(PlayerState *self, s32 arg1);

#endif // __BS_KAZ_MOVE_H__
