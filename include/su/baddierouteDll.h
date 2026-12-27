#ifndef __SU_BADDIE_ROUTE_DLL_H__
#define __SU_BADDIE_ROUTE_DLL_H__

#include "common.h"

void _subaddierouteDll_cacheRouteNodes(Actor*);
void _subaddierouteDll_initSearchResult(Actor*, void*, f32*);
s32 _subaddierouteDll_isUpdateFrame(Actor*);
void _subaddierouteDll_updateIdealYaw(Actor*, void*, s32, f32, f32, f32);
void _subaddierouteDll_updateRandomYaw(Actor*, void*, s32, u32, f32, s32, s32);
s32 _subaddierouteDll_findOpenRouteDirection(Actor*, void*, f32, f32, f32, s32);
#endif
