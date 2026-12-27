#ifndef __CORE2_1E76500_H__
#define __CORE2_1E76500_H__

#include <ultra64.h>

#include "common.h"
#include "ba/playerstate.h"
#include "core2/1E75620.h"
#include "core2/1E77A20.h"
#include "core2/1EC8070.h"

s32 bs_getControlPosition(PlayerState *self, f32[3]);
s32 bs_getControlState(PlayerState *self);
void bs_resetControlPosition(PlayerState*);
void bs_popControlState(PlayerState*);
void bs_pushControlState(PlayerState*, s32);
void bs_clearControlInterrupt(PlayerState*);
void bs_setControlPosition(PlayerState*, f32*);
void bs_setControlInterrupt(PlayerState*, s32);
void bs_updateControlInterrupt(PlayerState*);
#endif // __CORE2_1E76500_H__
