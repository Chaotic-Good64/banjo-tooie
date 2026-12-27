#ifndef __CORE2_1E8A640_H__
#define __CORE2_1E8A640_H__

#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0x8 - 0x4];
    s32 unk8;
    u8 unkC[];
} unkStruct800B0D58;

s16 font_getGlyphWidth(unkStruct800B0D58*);
s16 font_getFormat(unkStruct800B0D58*);
u8* font_getData(unkStruct800B0D58*);
s32 font_getGlyph(unkStruct800B0D58*, s32);

#endif