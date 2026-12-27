#ifndef __BS_BKFLAMETHROWER_H__
#define __BS_BKFLAMETHROWER_H__

#include "common.h"

#include "ba/anim.h"
#include "ba/key.h"
#include "ba/physics.h"
#include "ba/playerstate.h"
#include "ba/timer.h"
#include "ba/yaw.h"

#include "bs/state.h"

#include "ba/flamethrower.h"

#include "bs/stand.h"

#include "core2/1E75710.h"
#include "core2/1E75920.h"
#include "core2/1E76CC0.h"
#include "core2/1E78BF0.h"
#include "core2/1E79FD0.h"
#include "core2/1EA0690.h"
#include "core2/1EC8070.h"
#include "bs.h"
// Code
void _bsbkflamethrower_getMuzzlePosition(PlayerState*, f32*, f32*);
void bsbkflamethrower_setPhase(PlayerState*, u32);
void bsbkflamethrower_stop(PlayerState*);
void bsbkflamethrower_enter(PlayerState*);
void bsbkflamethrower_update(PlayerState*);
s32 bsbkflamethrower_getScript(s32);
BsScript _bsbkflamethrower_getScript(BsScriptType);

#endif // __BS_BKFLAMETHROWER_H__
