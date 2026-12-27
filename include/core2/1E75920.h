#ifndef __CORE2_1E75920_H__
#define __CORE2_1E75920_H__

#include <ultra64.h>

#include "ba/playerstate.h"
#include "core2/1EC8070.h"


s32 player_getPositionInfoSize();

//Clear Position History
void player_resetPositionInfo(PlayerState*);

void player_resetFrameDisplacement(PlayerState*);
void player_setPositionInfo(PlayerState*, f32*);

//Set Player Coordinates
void player_setCoords(PlayerState*, f32[3]);

//Set Player Vertical
void player_setCoordVertical(PlayerState*, f32);

//Get_Player_Coordinates
void player_getCoords(PlayerState *, f32[3]);

//Get Player Vertical Coordinate
f32 player_getCoordVertical(PlayerState*);

void player_getPrevCoords(PlayerState*, f32[3]);

//Get Older Player Coordinates
void player_getOlderCoords(PlayerState*, f32*);

//Add Vertical to Player
void player_addVertical(PlayerState*, f32);
void player_getPendingDisplacement(PlayerState*, f32*);
void player_setPendingDisplacement(PlayerState *, f32[3]);

//Decay Position To Storage
void player_oldCoordsToStorage(PlayerState*);
void player_applyPendingDisplacement(PlayerState*);

#endif // __CORE2_1E75920_H__
