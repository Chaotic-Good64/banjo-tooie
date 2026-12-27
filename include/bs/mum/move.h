#ifndef __BS_MUM_MOVE_H__
#define __BS_MUM_MOVE_H__

#include "core2/anctrl.h"
#include "ba/anim.h"
#include "ba/drone.h"
#include "ba/dust.h"
#include "ba/key.h"
#include "ba/physics.h"
#include "ba/playerstate.h"
#include "ba/roll.h"
#include "ba/stick.h"
#include "ba/yaw.h"
#include "bs/mum.h"
#include "bs/state.h"
#include "core2/1E66990.h"
#include "core2/1E75710.h"
#include "core2/1E76880.h"
#include "core2/1E77A20.h"
#include "core2/1E78BF0.h"
#include "core2/1E7BFA0.h"
#include "common.h"
#include "player.h"
#include <ultra64.h>

void baanim_setDurationScale(PlayerState *self, f32 scale);
extern void player_tiltToFloorSlope(PlayerState *self, s32, f32);

extern s32 D_808005B0_bsmummove[];
extern s32 D_808005C0_bsmummove[];

f32 _bsmummove_getRunSpeed(PlayerState *self);
f32 _bsmummove_getWalkSpeed(PlayerState *self);
f32 _bsmummove_getMinSpeed(PlayerState *self);

#endif // __BS_MUM_MOVE_H__
