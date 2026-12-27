#ifndef __GC_GOTO_H__
#define __GC_GOTO_H__

#include "common.h"
#include "core2/1EB3750.h"
#include "core2/1EC3810.h"
#include "core2/1E80A70.h"

#include "su/templeboss.h"

void _gcgoto_resolveSpecialMap(MapId*, s32*);
void gcgoto_resolveSpecialMap(s32*, s32*);
u32 _gcgoto_warpToMap(u32, u32);
void _gcgoto_warpToMapWithStyle(MapId, s32, s32);
void _gcgoto_warpToExit(s32, MapId, s32);
void _gcgoto_entrypoint_8(s32, s32);
void gcgoto_setTransitionActive(s32);
s32 _gcgoto_isTransitionActive();
void gcgoto_warpToPackedExit(s32, s32);

#endif
