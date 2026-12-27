#ifndef __CORE2_1E68670_H__
#define __CORE2_1E68670_H__

#include <ultra64.h>

#include "ba/playerstate.h"
#include "ba/flag.h"
#include "ba/hold.h"
#include "ba/physics.h"
#include "ba/yaw.h"
#include "bs/state.h"
#include "ch/baddiesetup.h"
#include "core2/1E66990.h"
#include "core2/1E67DA0.h"
#include "core2/1E691A0.h"
#include "core2/1E6B900.h"
#include "core2/1E75920.h"
#include "core2/1E77A20.h"
#include "core2/1E7BFA0.h"
#include "core2/1EA5130.h"
#include "core2/1EAAD80.h"
#include "core2/1EC8070.h"
#include "core2/1ECD170.h"
#include "core2/1ECE0B0.h"
#include "core2/1EDFED0.h"
#include "core2/1EE1510.h"
#include "gc/cubesearch.h"
#include "gs/propctrl.h"
#include "player.h"

void player_hitActorsInSphere(PlayerState *, f32);
void player_hitActorsWithSphere(PlayerState*, f32*, f32, s32);
s32 player_getActionForTarget(PlayerState*, ActorMarker*);
s32 player_tryPickupProp(PlayerState*, s32, s32);
void player_throwHeldActor(PlayerState*, s32);
void inventory_incrementByProp(s32, PropId);
s32 inventory_getValueByProp(s32, PropId);
void inventory_showValueByProp(s32, PropId);
void player_getActorPosition(ActorMarker*, f32*);

#endif // __CORE2_1E68670_H__
