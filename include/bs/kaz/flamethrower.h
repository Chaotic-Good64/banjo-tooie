#ifndef __BS_KAZ_FLAMETHROWER_H__
#define __BS_KAZ_FLAMETHROWER_H__

#include "common.h"
#include <ultra64.h>

#include "ba/timer.h"
#include "ba/anim.h"
#include "ba/key.h"
#include "ba/yaw.h"
#include "ba/playerstate.h"
#include "ba/flamethrower.h"
#include "bs/kaz/still.h"
#include "core2/1E75710.h"
#include "core2/1E75920.h"
#include "core2/1E76CC0.h"
#include "core2/1EC8070.h"

extern void _bskazflamethrower_getMuzzlePosition(PlayerState *self, f32 arg1[3], s32 arg2);
extern void _bskazflamethrower_stop(PlayerState *self);
extern void _bskazflamethrower_enter(PlayerState *self);
extern void _bskazflamethrower_updateAttack(PlayerState *self);
BsScript _bskazflamethrower_getScript(BsScriptType);

#endif // __BS_KAZ_FLAMETHROWER_H__
