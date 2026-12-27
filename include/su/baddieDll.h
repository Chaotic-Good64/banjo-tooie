#ifndef __SU_BADDIE_DLL_H__
#define __SU_BADDIE_DLL_H__

#include "common.h"

s32 _subaddieDll_updateActorSurface(Actor*);
s32 _subaddieDll_updateSurfaceRegion(Actor*);
void _subaddieDll_entrypoint_4(Actor*, u32);
s32 _subaddieDll_isPlayerTargetingActor(Actor*, s32);
s32 _subaddieDll_offsetBoundsIfNotTargeted(Actor*, s32);
void _subaddieDll_offsetActorVerticalBounds(Actor*, s32);

#endif
