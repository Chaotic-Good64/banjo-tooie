#ifndef __CORE2_1ED37B0_H__
#define __CORE2_1ED37B0_H__

#include "common.h"


void player_adjustHealth(s32, s32);
s32 player_getCharacterHealth(s32, PlayerState*);
s32 player_getCharacterMaxHealth(s32, PlayerState*);
void player_setCharacterHealth(s32, s32);
void player_setMaxHealth(s32);
#endif
