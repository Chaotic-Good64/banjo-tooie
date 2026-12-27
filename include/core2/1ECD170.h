#ifndef __CORE2_1ECD170_H__
#define __CORE2_1ECD170_H__

#include "common.h"
#include "ba/playerstate.h"
#include "ba/anim.h"
#include "ba/flag.h"
#include "ba/key.h"
#include "ba/roll.h"
#include "ba/shoes.h"
#include "ba/statetimer.h"
#include "ba/stick.h"
#include "ba/yaw.h"
#include "bs/jump.h"
#include "core1/heap.h"
#include "core2/1E66990.h"
#include "core2/1E67DA0.h"
#include "core2/1E68670.h"
#include "core2/1E6B900.h"
#include "core2/1E6F080.h"
#include "core2/1E72180.h"
#include "core2/1E75710.h"
#include "core2/1E75920.h"
#include "core2/1E76360.h"
#include "core2/1E76500.h"
#include "core2/1E77A20.h"
#include "core2/1E79FD0.h"
#include "core2/1E7BFA0.h"
#include "core2/1E7D460.h"
#include "core2/1E831D0.h"
#include "core2/1EAAD80.h"
#include "core2/1EC3810.h"
#include "core2/1EC8070.h"
#include "core2/1ECD170.h"
#include "core2/1ECE0B0.h"
#include "core2/1EDFED0.h"
#include "memory.h"
#include "vector.h"
#include "freelist.h"

void player_destroy(PlayerState*);
int player_isMoveCategoryAllowed(PlayerState*, s32);
s32 player_canPerformAction(PlayerState* , s32, s32);
s32 player_canStartAction(PlayerState*, s32, s32);
f32 player_getHitSphere(PlayerState*, f32*, s32);
void player_getFirstHitSphere(PlayerState*, f32*);
void player_getCoords_Dupe(PlayerState*, f32*);
void player_getBodyPointPosition(PlayerState*, s32, f32*);
//player_getRotation
void player_getRotation(PlayerState*, f32 [3]);
s32 player_getMoveCategory(PlayerState*);
s32 player_getMovementMode(PlayerState*);
void player_getPendingCoords(PlayerState* , f32*);
s32 player_isUpdateEnabled(PlayerState*);
s32 player_canReadInput(PlayerState*);
s32 player_getComponentSize(u32);
PlayerState* player_new(s32);
void player_setUpdateFlag(PlayerState*, s32);
void player_setUpdatesPaused(PlayerState*, s32);
void player_resetToPosition(PlayerState*, f32*);
void player_setControlState(PlayerState* , s32);
void player_setControlStateWithPosition(PlayerState*, s32, f32*);
void player_setRotation(PlayerState*, f32 [3]);
void player_setPendingCoords(PlayerState*, f32 [3]);
void player_update(PlayerState*);
//PlayerState defrag
PlayerState* player_defrag(PlayerState*);

#endif // __CORE2_1ECD170_H__
