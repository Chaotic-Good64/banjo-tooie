#ifndef __CORE2_1E8BFE0_H__
#define __CORE2_1E8BFE0_H__

#include "common.h"
#include "ba/playerstate.h"
#include "core2/1EAF950.h"
#include "AssetStructs.h"

VertexStore* modelbin_getVtxList(ModelBin*);
void player_applyLighting(PlayerState*, s32);
s32 player_isLightingEnabled(PlayerState*);

#endif
