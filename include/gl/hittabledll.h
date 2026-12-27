#ifndef __GL_HITTABLE_DLL_H__
#define __GL_HITTABLE_DLL_H__

#include "common.h"
#include "core2/1EB2130.h"
#include "core2/1EC3810.h"
#include "core2/1ECE0B0.h"

s32 _glhittableDll_isHitTypeValid(s32);
s32 _glhittableDll_dispatchHitType(ActorMarker*, ActorMarker*, s32);
s32 _glhittableDll_findHitRule(ActorMarker*, ActorMarker*);
s32 _glhittableDll_isSpecialHit(s32);

#endif
