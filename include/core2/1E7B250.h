#ifndef __CORE2_1E7B250_H__
#define __CORE2_1E7B250_H__

#include <ultra64.h>

#include "common.h"
#include "ba/playerstate.h"

void player_initTint(PlayerState*);
extern void player_setTintMode(PlayerState *, s32);
void func_800A2058(PlayerState*);
void player_updateTint(PlayerState*);

#endif // __CORE2_1E7B250_H__
