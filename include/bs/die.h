#ifndef __BS_DIE__
#define __BS_DIE__


#include <ultra64.h>
#include "common.h"
#include "ba/anim.h"
#include "ba/dust.h"
#include "ba/motor.h"
#include "ba/physics.h"
#include "ba/playerstate.h"
#include "ba/roll.h"
#include "ba/sudie.h"
#include "bs/die.h"
#include "bs/state.h"
#include "ba/sudie.h"
#include "core2/1E65B90.h"
#include "core2/1E66990.h"
#include "core2/1E75710.h"
#include "core2/1E76CC0.h"
#include "core2/1E77A20.h"
#include "core2/1E79FD0.h"
#include "core2/1ECA640.h"
#include "core2/anctrl.h"
#include "player.h"
#include "bs.h"
void bsdie_enterFall(PlayerState* self);
void bsdie_updateFall(PlayerState* self);
void bsdie_exit(PlayerState* self);
BsScript _bsdie_fallDeath_getScript(BsScriptType);
void bsdie_startDeath(PlayerState* self);
void bsdie_updateDeath(PlayerState* self);
void bsdie_exitDeath(PlayerState* self);
BsScript _bsdie_state102_getScript(BsScriptType);
void bsdie_state103_init(PlayerState* self);
void bsdie_state103_update(PlayerState* self);
void bsdie_state103_end(PlayerState* self);
BsScript _bsdie_state103_getScript(BsScriptType);


#endif // __BS_DIE__
