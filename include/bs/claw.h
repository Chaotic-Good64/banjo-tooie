#ifndef __BS_CLAW_H__
#define __BS_CLAW_H__


#include "common.h"
#include "ba/anim.h"
#include "ba/flag.h"
#include "ba/key.h"
#include "ba/physics.h"
#include "ba/timer.h"
#include "ba/yaw.h"
#include "bs/state.h"
#include "core2/1E66990.h"
#include "core2/1E76CC0.h"
#include "core2/1E77A20.h"
#include "core2/1E78BF0.h"
#include "core2/1E79FD0.h"
#include "core2/1EA0690.h"
#include "core2/anctrl.h"
#include "player.h"

void _bsclaw_resetAttack(PlayerState* arg0);
void _bsclaw_startAttack(PlayerState* arg0);
void _bsclaw_updateAttack(PlayerState* arg0);
BsScript _bsclaw_getScript(BsScriptType);

#endif // __BS_CLAW__
