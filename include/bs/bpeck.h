#ifndef __BS_BPECK_H__
#define __BS_BPECK_H__

#include "common.h"
#include "player.h"

#include "ba/anim.h"
#include "ba/flag.h"
#include "ba/key.h"
#include "ba/physics.h"
#include "ba/playerstate.h"
#include "ba/timer.h"
#include "ba/yaw.h"

#include "bs/state.h"
#include "bs/walk.h"

#include "core2/1E76CC0.h"
#include "core2/1E6EC70.h"
#include "core2/1E77A20.h"
#include "core2/1E78BF0.h"
#include "core2/1E79FD0.h"
#include "core2/1EA0690.h"
#include "core2/1EB2840.h"

// CODE
void bsbpeck_enter(PlayerState*);
void bsbpeck_performPeck(PlayerState*);
void bsbpeck_update(PlayerState*);
void bsbpeck_exit(PlayerState*);
s32 bsbpeck_getScript(s32);
BsScript _bsbpeck_getScript(BsScriptType);
#endif // __BS_BPECK_H__
