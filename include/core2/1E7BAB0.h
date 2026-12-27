#ifndef __CORE2_1E7BAB0_H__
#define __CORE2_1E7BAB0_H__

#include "common.h"

#include "ba/playerstate.h"

void player_initMapLights(PlayerState*);
void player_disableLights(PlayerState*);
void player_resetLightUpdate(PlayerState*);
void player_applyLighting(PlayerState*, s32);
s32 player_isLightingEnabled(PlayerState*);
void player_setLightsEnabled(PlayerState*, s32);
void player_defragLights(PlayerState*);

#endif
