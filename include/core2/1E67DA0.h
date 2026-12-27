#ifndef __CORE2_1E67DA0_H__
#define __CORE2_1E67DA0_H__

#include <ultra64.h>

#include "ba/playerstate.h"
#include "ba/flag.h"
#include "ba/motor.h"
#include "bs/firstp.h"
#include "ch/bounce.h"
#include "gl/hittabledll.h"
#include "core2/1E66990.h"
#include "core2/1E6B700.h"
#include "core2/1E72EA0.h"
#include "core2/1E75620.h"
#include "core2/1E75920.h"
#include "core2/1E77A20.h"
#include "core2/1E7AB30.h"
#include "core2/1EA5130.h"
#include "core2/1EA6B20.h"
#include "core2/1EAD060.h"
#include "core2/1EC3810.h"
#include "core2/1EC4CC0.h"
#include "core2/1ECA640.h"
#include "core2/1ECD170.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDFED0.h"

void player_checkActorCollision(PlayerState*, ActorMarker*);
void player_initCollisionMarker(PlayerState*);
void player_freeCollisionMarker(PlayerState*);
void player_checkCollisions(PlayerState*);
ActorMarker* player_getHeldMarker(PlayerState*);
void player_disableCollision(PlayerState *);
void player_enableCollision(PlayerState *);
s32 player_isInterruptible(u8 *arg0);
s32 player_getHeldProp(PlayerState*);
s32 player_getHitSphereRadiiAndCount(PlayerState*, s32*);

#endif // __CORE2_1E67DA0_H__
