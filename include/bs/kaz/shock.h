#ifndef __BS_KAZ_SHOCK_H__
#define __BS_KAZ_SHOCK_H__

#include <ultra64.h>

#include "core2/anctrl.h"
#include "ba/anim.h"
#include "ba/input.h"
#include "ba/key.h"
#include "ba/physics.h"
#include "ba/playerstate.h"
#include "ba/stick.h"
#include "ba/yaw.h"
#include "bs/kaz.h"
#include "bs/kaz/move.h"
#include "core1/1E29B60.h"
#include "core2/1E66990.h"
#include "core2/1E6B900.h"
#include "core2/1E76CC0.h"
#include "core2/1E78BF0.h"
#include "core2/1E93440.h"
#include "core2/1E9A960.h"
#include "core2/1EA0690.h"
#include "player.h"

extern void _bskazshock_spawnImpact(PlayerState *self);
extern void _bskazshock_enterBounce(PlayerState *self);
extern void _bskazshock_updateBounce(PlayerState *self);
extern void _bskazshock_exit(PlayerState *self);
BsScript _bskazshock_stateC3_getScript(BsScriptType);

extern void _bskazshock_enterSpring(PlayerState *self);
extern void _bskazshock_updateSpring(PlayerState *self);
extern void _bskazshock_exitSpring(PlayerState *self);
BsScript _bskazshock_entrypoint_8(BsScriptType);

#endif // __BS_KAZ_SHOCK_H__
