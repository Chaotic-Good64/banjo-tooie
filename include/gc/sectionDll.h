#ifndef __GC_SECTION_DLL_H__
#define __GC_SECTION_DLL_H__

#include "common.h"
#include "gc/level.h"
#include "gl/globalsettings.h"

#include "core1/1E2F380.h"
#include "core1/1E31B40.h"
#include "core2/1E7AB30.h"
#include "core2/1E99980.h"
#include "core2/1EAD060.h"

s32 _gcsectionDll_setupLevelState(s32, s32);
s32 _gcsectionDll_freeMapSystems(s32);
s32 _gcsectionDll_getSectionIndex(s32);
s8 _gcsectionDll_hasSectionFlag(s32, s32);
s32 _gcsectionDll_getMapLevel(s32);

#endif
