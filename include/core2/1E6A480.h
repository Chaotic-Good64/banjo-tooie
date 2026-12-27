#ifndef __CORE2_1E6A480_H__
#define __CORE2_1E6A480_H__

#include <ultra64.h>
#include "ba/playerstate.h"

void player_setCameraTracking(PlayerState *self, s32 arg1);
void player_updateCameraTracking(PlayerState*);
s32 player_getCameraNode(PlayerState*);
s32 player_getZoomLevel(PlayerState*);

#endif