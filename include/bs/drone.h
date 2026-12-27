#ifndef __BS_DRONE__
#define __BS_DRONE__


#include <ultra64.h>
#include "common.h"
#include "ba/drone.h"
#include "bs/drone/bitten.h"
#include "bs/drone/bubbled.h"
#include "bs/drone/falldie.h"
#include "bs/drone/goto.h"
#include "bs/drone/slide.h"
#include "bs/drone/suckunder.h"
#include "bs/drone/vanish.h"
#include "bs/drone/xform.h"
#include "ba/playerstate.h"

// bsdrone_findModeIndex
extern void _bsdrone_initMode(PlayerState *self);
extern void _bsdrone_updateMode(PlayerState *self);
extern void _bsdrone_endMode(PlayerState *self);
extern void _bsdrone_updateOptional(PlayerState *self);


#endif // __BS_DRONE__
