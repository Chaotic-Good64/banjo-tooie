#ifndef __BS_TIMEOUT__
#define __BS_TIMEOUT__


#include <ultra64.h>
#include "common.h"
#include "ba/playerstate.h"
#include "ba/anim.h"
#include "ba/physics.h"
#include "ba/timer.h"
#include "ba/yaw.h"
#include "core2/1E67DA0.h"
#include "core2/1E6E870.h"
#include "core2/1E76CC0.h"
#include "core2/1E78BF0.h"
#include "core2/1E79FD0.h"
#include "core2/1E7D460.h"
#include "core2/1ED4E30.h"
#include "core2/anctrl.h"
#include "nc/ba/die.h"
#include "bs.h"
void _bstimeout_startDeath(PlayerState* self);
void _bstimeout_updateDeath(PlayerState* self);
void _bstimeout_resetDeath(PlayerState* self);
BsScript _bstimeout_state53_getScript(BsScriptType);
void _bstimeout_startWaitDeath(PlayerState* self);
void _bstimeout_updateWaitDeath(PlayerState* self);
void _bstimeout_resetWaitDeath(PlayerState* self);
extern BsScript _bstimeout_stateD_getScript(BsScriptType);

#endif // __BS_TIMEOUT__
