#include "common.h"
#include "core2/1E8A640.h"

s16 font_getGlyphWidth(unkStruct800B0D58* arg0) {
    return arg0->unk0;
}

s16 font_getFormat(unkStruct800B0D58* arg0) {
    return arg0->unk2;
}

u8* font_getData(unkStruct800B0D58* arg0) {
    return (u8*)arg0 + arg0->unk8;
}

s32 font_getGlyph(unkStruct800B0D58* arg0, s32 arg1) {
    return (s32)&arg0->unkC[arg1 * 8];
}
