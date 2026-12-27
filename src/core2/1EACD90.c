#define MERGE_OWN_func_800D35BC
#include "core2/1EAC810.h"

//Seems to be the font table
typedef struct {
	s16 unk0;
	u8 unk2;
	u8 unk3;
	s32 unk4;
}D_8011B560Struct;
D_8011B560Struct D_8011B560[4] = {
    { 0xC21, 8, 0, 0 },
    { 0xC22, 16, 0, 0 },
    { 0xC20, 16, 0, 0 },
    { 0xC23, 6, 0, 0 },
};

// Which characters font 1 has, in the order of its glyphs.
char D_8011B580[] = "0123456789:ABCDEFGHIJKLMNOPQRSTUVWXYZ@%?()<>\".;-!/'";
extern s8 D_8012B370[0x80];

s32 asset_isLoaded(s32);

void graphics_initCharacterMap(void)
{
	s32 temp_v0;
	s32 i;
	s32 j;

	temp_v0 = string_length(D_8011B580);
	for (i = 0; i < ARRLEN(D_8012B370); i++)
	{
		for (j = 0; j < temp_v0; j++)
		{
			if (i == D_8011B580[j])
			{
				D_8012B370[i] = j;
				break;
			}
		}

		if (j == temp_v0)
		{
			D_8012B370[i] = -1;
		}
	}
}

s32 graphics_getFontAsset(s32 font)
{
	if (D_8011B560[font].unk4 == 0)
	{
		D_8011B560[font].unk4 = asset_load(D_8011B560[font].unk0);
	}
	return D_8011B560[font].unk4;
}

s32 graphics_getFontSpaceWidth(s32 font)
{
	return (D_8011B560[font].unk2 * 0.8f);
}

u8 graphics_getFontCellWidth(s32 i) {
    return D_8011B560[i].unk2;
}

s32 graphics_getCharacterGlyphIndex(s32 arg0, s32 arg1) {
    s8 temp_v1;

    if (arg0 != 2 && arg0 != 0 && arg1 >= 'a' && arg1 <= 'z') {
        arg1 -= 0x20;
    }
    switch (arg0) {
        case 0:
            if (arg1 > ' ' && arg1 <= 'z') {
                return arg1 - 0x21;
            }
            break;
        case 1:
            if (arg1 < 0x80) {
                temp_v1 = D_8012B370[arg1];
                if (temp_v1 >= 0) {
                    return temp_v1;
                }
            }
            break;
        case 2:
            if (arg1 > 0 && arg1 < 0xFD) {
                return arg1;
            }
            break;
        case 3:
            if (arg1 >= '0' && arg1 <= ':') {
                return arg1 - '0';
            }
            return 0xB;
    }
    return -1;
}

void graphics_resetFontCache(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_8011B560[i].unk4 = 0;
    }
}

s32 graphics_getGlyphWidth(s32 index, s32 c) {
    s32 pad;
    s32 glyph = graphics_getCharacterGlyphIndex(index, c);
    s32 font = graphics_getFontAsset(index);

    if (glyph < 0 || !font) {
        return graphics_getFontSpaceWidth(index);
    }
    return ((u8 *)font_getGlyph((unkStruct800B0D58 *)font, glyph))[2];
}

s32 graphics_isFontLoaded(s32 font) {
    s32 result;

    if (D_8011B560[font].unk4 != 0) {
        result = asset_isLoaded(D_8011B560[font].unk0);
    } else {
        result = 1;
    }
    return result;
}
