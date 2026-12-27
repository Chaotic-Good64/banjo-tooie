#ifndef __CORE2_1E6B700_H__
#define __CORE2_1E6B700_H__

#include "common.h"
#include "ba/playerstate.h"

void func_80091E18(PlayerState*);
void bs_resetControlFlags(PlayerState*);
void bs_pushControlFlags(PlayerState*, s32);
void bs_popControlFlags(PlayerState*);
s32 bs_hasControlFlags(PlayerState*, s32);
void player_setControlMode(PlayerState*);
void bs_initControlMode(PlayerState*);
void player_updateControlMode(PlayerState*);
void bs_updateControlMode(PlayerState*);

#endif 
