#ifndef __CORE2_1EAC810_H__
#define __CORE2_1EAC810_H__

#include "common.h"
#include "core2/1EAF950.h"

s32 graphics_getFontAsset(s32);
s32 graphics_getFontSpaceWidth(s32);
#ifndef MERGE_OWN_func_800D35BC
s32 graphics_getFontCellWidth(s32);
#endif
s32 graphics_getCharacterGlyphIndex(s32, s32);
void graphics_resetFontCache(void);
s32 graphics_getGlyphWidth(s32, s32);
s32 graphics_isFontLoaded(s32);
#endif
