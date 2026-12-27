#ifndef __GC_transitionDll_DLL_H__
#define __GC_transitionDll_DLL_H__
#include "common.h"

void _gctransitionDll_draw(void*, s32);
void _gctransitionDll_startMapStyle(void*);
s32 _gctransitionDll_isIdle(void*);
s32 _gctransitionDll_isActive(void*);
s32 _gctransitionDll_isBlocking(void*);
void _glzone_setTransitionState(void*);
void _comusic_applyMapStyle(void*);
void _gctransitionDll_startStyle(void*, s32);
void _gctransitionDll_initInstance(void*, s32);
void _gctransitionDll_update(void*);

#endif
