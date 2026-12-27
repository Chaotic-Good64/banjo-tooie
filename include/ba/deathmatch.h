#ifndef __BA_DEATHMATCH_H__
#define __BA_DEATHMATCH_H__

#include "common.h"
#include "ba/playerstate.h"
#include "ba/input.h"
#include "ba/timer.h"
#include "core1/heap.h"
#include "core2/1E77A20.h"
#include "core2/1E7BFA0.h"
#include "core2/1E7D460.h"
#include "core2/1EA1DA0.h"
#include "core2/1EC3810.h"
#include "core2/1ECA640.h"
#include "core2/1ED4E30.h"
#include "core2/1EDA900.h"
#include "gc/egg.h"
#include "memory.h"

void _badeathmatch_selectEggType(PlayerState*);
void _badeathmatch_init(PlayerState*);
void _badeathmatch_free(PlayerState*); 
void _badeathmatch_update(PlayerState*);
// badeathmatch_getInterruptItem
// badeathmatch_updateInventory
s32 _badeathmatch_getEggType(PlayerState*);
// badeathmatch_setEggType
// badeathmatch_setTimer
s32 _badeathmatch_getCount(PlayerState*, s32);
// badeathmatch_setCapacity
// badeathmatch_entrypoint_11

#endif // __BA_DEATHMATCH__
