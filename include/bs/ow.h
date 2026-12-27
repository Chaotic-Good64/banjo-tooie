#ifndef __BS_OW_H__
#define __BS_OW_H__

#include "ba/anim.h"
#include "ba/bounce.h"
#include "ba/physics.h"
#include "ba/playerstate.h"
#include "bs/state.h"
#include "bs/walk.h"
#include "core2/1E66990.h"
#include "core2/1E6E870.h"
#include "common.h"
#include "player.h"
#include <ultra64.h>

extern s32 D_80800150_bsow[];

extern void _bsow_startBounce(PlayerState *self);
extern void _bsow_updateBounce(PlayerState *self);
extern void _bsow_restoreBouncePhysics(PlayerState *self);
extern BsScript _bsow_getScript(BsScriptType);


#endif // __BS_OW_H__
