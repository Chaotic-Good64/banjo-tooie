#ifndef __GC_LEVEL_H__
#define __GC_LEVEL_H__

#include "common.h"
#include "core2/1E78170.h"
#include "core2/1E7AB30.h"
#include "core2/1EA78C0.h"
#include "core2/1EA0AA0.h"
#include "core2/1E80A70.h"
#include "core2/1EB3750.h"

#include "gc/sectionDll.h"
#include "co/sectionstor.h"

s32 _gclevel_init(s32, s32);
void gclevel_free(void);
void _gclevel_free(void);
s32 gclevel_getLevelIndex(s32);
s32 _gclevel_getLevelIndex(s32);

u32 gclevel_isLevelComplete(u32 a0);
u32 _gclevel_isLevelComplete(u32 a0);
s32 _gclevel_hasLevelFlag(s32);
s32 gclevel_hasLevelFlag(s32);
s32 _gclevel_hasLevelFlag(s32);
#endif
