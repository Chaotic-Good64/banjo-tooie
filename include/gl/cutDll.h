#ifndef __GL_CUT_DLL_H__
#define __GL_CUT_DLL_H__

#include "common.h"

#include "core2/1EB3750.h"
#include "core2/1EB45C0.h"
#include "core2/1EC3810.h"
#include "core2/1EB2B30.h"
#include "core2/1E80A70.h"
#include "core2/1ED68A0.h"
#include "core2/1EDB4D0.h"

#include "core2/1EA0AA0.h"
#include "core2/1E691A0.h"


void _glcutDll_init(void);
s32 _glcutDll_isTransitionActive(void);
void _glcutDll_entrypoint_2(void);
void _glcutDll_reset(void);
void _glcutDll_stop(void);
void _glcutDll_stopIfActive(void);
void _glcutDll_startCutscene(MapId, u32);
void _glcutDll_setTargetMap(MapId arg0);
s16 _glcutDll_getTargetMap(void);
s16 _glcutDll_getReturnMap(void);
void _glcutDll_setReturnMap(u32 arg0);
void _glcutDll_entrypoint_11(u32 arg0);
void _glcutDll_entrypoint_12(s32);
void _glcutDll_entrypoint_13(s32);
void _glcutDll_entrypoint_14(s32);
void _glcutDll_entrypoint_15(u32);
void _glcutDll_startUpdate(void);
void _glcutDll_finishMapTransition();
s32 _glcutDll_getCutsceneId();
s32 _glcutDll_isCutsceneActive(u32);
s32 _glcutDll_isSpecialCutsceneActive();
void _glcutDll_markCutsceneComplete(void);
void _glcutDll_setCutsceneId(u32);
void glcutDll_setCutsceneId(u32 arg0);
s32 _glcutDll_isMapTransitioning();
void _glcutDll_setCutscene(u32, u32, u32);
void glcutDll_update(u32);
void _glcutDll_setCutscene(u32, u32, u32);

#endif
