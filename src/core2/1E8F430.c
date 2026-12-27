#include "core2/1E8F430.h"


typedef struct {
    /* 0x0 */   s16 coordX;
    /* 0x2 */   s16 coordY;
    /* 0x4 */   s16 unk4;
    /* 0x6 */   u8 font : 4;
    /* 0x6 */   u8 kern : 1;
    /* 0x6 */   u8 background : 1;
    /* 0x6 */   u8 shaky : 1;
    /* 0x6 */   u8 unk6_0 : 1;
    /* 0x7 */   u8 unk7;
    /* 0x8 */   f32 scale;
    /* 0xC */   char* text;
    /* 0x10 */  u8 red;
    /* 0x11 */  u8 green;
    /* 0x12 */  u8 blue;
    /* 0x13 */  u8 alpha;
} UNKTEXTSTRUCT;

typedef struct {
    Vector* unk0;
    s32 unk4;
    s32 unk8; // last row of the gradient
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
    u8 background;
    u8 font;
    u8 kern;
    u8 shaky;
    s16 unk14;
    f32 scale;
    // state of the string that is being drawn
    u8 formatState; // which byte of a format code comes next
    u8 unk1D;
    u8 isShaky;
    u8 unk1F;
    u8 currentFont;
    u8 isMonospaced;
    s16 unk22;
    u8 color[4];
    s16 unk28; // asset id of a sprite in the text
    s16 unk2A; // frame of that sprite, starting at 1
    s32 pad2C;
} UNK80128180;
extern UNK80128180 D_80128180;

extern s32 D_80127128;
extern u8 D_8011A620[4];
extern u8 D_801281B0[]; // 8-bit gradient texture, 32 pixels wide

typedef struct {
    u8 textureWidth;
    u8 yOffset;
    u8 size[2];
    s32 offset;
} FontGlyph;

void image_getDimensions(ImageStruct *, s32 *, s32 *);
void graphics_resetTextStyle(void);
void gfx_requirePipeSync(void);
void gfx_setCombiner(Gfx **, s32);
void gfx_setCycleType(Gfx **, u32);
void gfx_setPrimitiveColor(Gfx **, u8 [4]);
void gfx_setTextureFilter(Gfx **, u32);
void gfx_setTextureLut(Gfx **, u32);
void gfx_setTexturePerspective(Gfx **, u32);
void gfx_initState(Gfx **);
void gfx_resetInlineImageState(Gfx **);
void gfx_setDefaultTextureState(Gfx **);
void ml_vec4u8_copy(u8 [4], u8 [4]);
extern s32 D_801282B0[2];

extern u8 D_8011A5C2[][2];
extern u8 D_80128151[];

void graphics_freeWeatherEmitters(void)
{
    int index;
    for (index = 0; index < 0x28; index++)
    {
        pem_free(D_80128151[index]);
        D_80128151[index] = 0;
    }
}

void graphics_initWeatherEmitters(void)
{
    int index;
    for (index = 0; index < 0x28; index++)
    {
        D_80128151[index] = pem_allocEmitterSlot(D_8011A5C2[index][1]);
    }
}

s32 graphics_getWeatherEmitter(s32 arg0) {
    return pem_getEmitterByIndex(D_80128151[arg0-1]);
}

void* graphics_getFontGlyph(s32 arg0, s32 arg1, s32* arg2, s32* arg3)
{
    s32 temp_v0;
    s32* sp18;

    temp_v0 = graphics_getFontAsset(arg0);
    sp18 = font_getGlyph(temp_v0, arg1);
    *arg2 = font_getFormat(temp_v0);
    *arg3 = sp18[1] + font_getData(temp_v0);
    return sp18;
}

void graphics_initFadeTable(s32 rows) {
    s32 i;
    s32 j;
    s32 offset;
    u8 *row;

    D_80128180.unk8 = rows - 1;
    for (i = 0, offset = 0; i < rows; i++, offset += 32) {
        row = offset + D_801281B0;
        for (j = 0; j < 32; j++) {
            row[j] = (i * 0xFF) / D_80128180.unk8;
        }
    }
    osWritebackDCache(D_801281B0, rows * 32);
}

void graphics_resetFadeTable()
{
    graphics_initFadeTable(0x8);
}

void func_800B5DF4(void) {
}

void func_800B5DFC(void) {
}

void graphics_freeSimpleText(void) {
    if (D_80128180.unk0 != NULL) {
        vector_free(D_80128180.unk0);
        D_80128180.unk0 = NULL;
    }
}

void graphics_defragSimpleText(void) {
    if (D_80128180.unk0 != 0) {
        D_80128180.unk0 = vector_defrag(D_80128180.unk0);
    }
}

// handles a format code, returns 0x21 when the character is not part of one
s32 graphics_parseTextFormat(u8 character) {
    u8 state;

    state = D_80128180.formatState;
    D_80128180.formatState = 0;
    switch (state) {
        case 2:
            D_80128180.color[0] = character;
            D_80128180.formatState = 3;
            break;
        case 3:
            D_80128180.color[1] = character;
            D_80128180.formatState = 4;
            break;
        case 4:
            D_80128180.color[2] = character;
            break;
        case 5:
            D_80128180.color[3] = character;
            break;
        case 6:
            D_80128180.unk28 = character;
            D_80128180.formatState = 7;
            break;
        case 7:
            D_80128180.unk28 |= character << 8;
            D_80128180.formatState = 8;
            break;
        case 8:
            D_80128180.unk2A = character;
            break;
        case 1:
            switch (character) {
                case 'l':
                    D_80128180.isShaky = 0;
                    break;
                case 'h':
                    D_80128180.isShaky = 1;
                    break;
                case 'j':
                    D_80128180.currentFont = 2;
                    D_80128180.unk1D = 0;
                    break;
                case 'a':
                    D_80128180.formatState = 5;
                    break;
                case 'c':
                    D_80128180.formatState = 2;
                    break;
                case 'i':
                    D_80128180.formatState = 6;
                    break;
                case 'p':
                    break;
                default:
                    return 0;
            }
            break;
        default:
            switch (character) {
                case 0xFD:
                    D_80128180.formatState = 1;
                    break;
                case 0xFE:
                    D_80128180.unk1D = 1;
                    break;
                case 0xFF:
                    D_80128180.unk1D = 2;
                    break;
                default:
                    return 0x21;
            }
            break;
    }
    return 1;
}

// glyph index of a character, or -1 for spaces and format codes
s32 graphics_getGlyphIndex(u8 character, f32 *xPtr, f32 *yPtr, f32 scale) {
    s32 glyphIndex;
    s32 width;

    if (D_80128180.formatState == 0) {
        glyphIndex = graphics_getCharacterGlyphIndex(D_80128180.currentFont, character);
        if (glyphIndex != -1) {
            return glyphIndex;
        }
        if (character == ' ') {
            width = D_80128180.isMonospaced ? graphics_getFontCellWidth(D_80128180.currentFont) : graphics_getFontSpaceWidth(D_80128180.currentFont);
            *xPtr += width * scale;
            return -1;
        }
    }
    if (graphics_parseTextFormat(character)) {
        return -1;
    }
    return -1;
}

// draws the sprite of an 'i' format code
void graphics_drawInlineImage(GraphicsBuffers *buf, f32 *xPtr, f32 *yPtr, f32 scale) {
    f32 x;
    f32 y;
    s32 quarterWidth;
    s32 quarterHeight;
    s32 width;
    s32 height;
    ImageStruct *sprite;
    s32 position[2];

    sprite = asset_load(D_80128180.unk28);
    image_getDimensions(sprite, &width, &height);
    quarterWidth = width / 4;
    quarterHeight = height / 4;
    if (D_80128180.unk1F == 0) {
        *xPtr -= quarterWidth * 0.5f * scale;
        D_80128180.unk1F = 1;
    }
    x = *xPtr;
    y = *yPtr;
    if (D_80128180.isShaky) {
        x += rand_fBounded(-1.0f, 1.0f) * scale;
        y += rand_fBounded(-1.0f, 1.0f) * scale;
    }
    y -= quarterHeight * 0.5f * scale;
    position[0] = x * 4.0f;
    position[1] = y * 4.0f;
    draw_setAlpha(D_80128180.color[3]);
    draw_setPrimitiveColor(D_80128180.color[0], D_80128180.color[1], D_80128180.color[2]);
    draw_setImageSize(width, height);
    draw_setScale(scale);
    gfx_setTexturePerspective(&buf->gfx, G_TP_PERSP);
    draw_drawImage2D(buf, sprite, D_80128180.unk2A - 1, position);
    *xPtr += quarterWidth * scale;
    gfx_resetInlineImageState(&buf->gfx);
    gfx_setTexturePerspective(&buf->gfx, G_TP_NONE);
    D_80128180.unk28 = D_80128180.unk2A = 0;
}

#define LETTER_X0 ((s32)(x * 4.0f))
#define LETTER_Y0 ((s32)(y * 4.0f))
#define LETTER_X1 ((s32)((x + glyph->size[0] * scale) * 4.0f))
#define LETTER_Y1 ((s32)((y + glyph->size[1] * scale) * 4.0f))
#define LETTER_STEP ((s32)(1024.0f / scale))
// texture coordinate where the visible part starts when the letter sticks out at the left or top
#define LETTER_CROP(isOutside, pos) \
    ((isOutside) ? (((s16)LETTER_STEP < 0) ? (MAX((((s16)(pos) * (s16)LETTER_STEP) >> 7), 0)) : (MIN((((s16)(pos) * (s16)LETTER_STEP) >> 7), 0))) : 0)

// The end of this function is gSPScisTextureRectangle written out: some commands have to share a source
// line for the compiler to keep the original order.
// draws one character and moves x to the next one
void graphics_drawCharacter(GraphicsBuffers *buf, u8 character, f32 *xPtr, f32 *yPtr, f32 scale) {
    FontGlyph *glyph;
    s32 glyphIndex;
    s32 format;
    s32 pixels;
    f32 x;
    f32 y;
    f32 centerY;
    f32 letterWidth;
    Gfx *gfx;
    Gfx *rect;

    glyphIndex = graphics_getGlyphIndex(character, xPtr, yPtr, scale);
    if (D_80128180.unk28 != 0 && D_80128180.unk2A != 0) {
        graphics_drawInlineImage(buf, xPtr, yPtr, scale);
        D_80128180.unk4 = graphics_isFontLoaded(D_80128180.currentFont);
    } else if (glyphIndex >= 0) {
        gfx_setPrimitiveColor(&buf->gfx, D_80128180.color);
        gfx = buf->gfx;
        glyph = graphics_getFontGlyph(D_80128180.currentFont, glyphIndex, &format, &pixels);
        if (D_80128180.isMonospaced) {
            letterWidth = graphics_getFontCellWidth(D_80128180.currentFont);
        } else {
            letterWidth = glyph->size[0];
        }
        if (D_80128180.unk1F == 0) {
            *xPtr -= letterWidth * 0.5f * scale;
            D_80128180.unk1F = 1;
        }
        x = *xPtr;
        y = *yPtr;
        if (D_80128180.isShaky) {
            x += rand_fBounded(-1.0f, 1.0f) * scale;
            y += rand_fBounded(-1.0f, 1.0f) * scale;
        }
        centerY = y;
        x += (letterWidth - glyph->size[0]) * 0.5f * scale;
        y -= glyph->yOffset * 0.5f * scale;
        if (format == 0x800) {
            gDPSetTextureImage(gfx++, G_IM_FMT_RGBA, G_IM_SIZ_32b, glyph->textureWidth, OS_K0_TO_PHYSICAL(pixels));
            gDPSetTile(gfx++, G_IM_FMT_RGBA, G_IM_SIZ_32b, (glyph->size[0] * G_IM_SIZ_32b_LINE_BYTES + 7) >> 3, 0, G_TX_LOADTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
            gDPLoadSync(gfx++); gDPLoadTile(gfx++, G_TX_LOADTILE, 0, 0, (glyph->size[0] - 1) << 2, (glyph->size[1] - 1) << 2); gDPPipeSync(gfx++);
            gDPSetTile(gfx++, G_IM_FMT_RGBA, G_IM_SIZ_32b, (glyph->size[0] * G_IM_SIZ_32b_LINE_BYTES + 7) >> 3, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
            gDPSetTileSize(gfx++, G_TX_RENDERTILE, 0, 0, (glyph->size[0] - 1) << 2, (glyph->size[1] - 1) << 2);
        } else if (format == 0x200) {
            gDPSetTextureImage(gfx++, G_IM_FMT_IA, G_IM_SIZ_16b, glyph->textureWidth, OS_K0_TO_PHYSICAL(pixels));
            gDPSetTile(gfx++, G_IM_FMT_IA, G_IM_SIZ_16b, (glyph->size[0] * G_IM_SIZ_16b_LINE_BYTES + 7) >> 3, 0, G_TX_LOADTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
            gDPLoadSync(gfx++); gDPLoadTile(gfx++, G_TX_LOADTILE, 0, 0, (glyph->size[0] - 1) << 2, (glyph->size[1] - 1) << 2); gDPPipeSync(gfx++);
            gDPSetTile(gfx++, G_IM_FMT_IA, G_IM_SIZ_16b, (glyph->size[0] * G_IM_SIZ_16b_LINE_BYTES + 7) >> 3, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
            gDPSetTileSize(gfx++, G_TX_RENDERTILE, 0, 0, (glyph->size[0] - 1) << 2, (glyph->size[1] - 1) << 2);
        } else if (format == 0x100) {
            gDPSetTextureImage(gfx++, G_IM_FMT_IA, G_IM_SIZ_8b, glyph->textureWidth, OS_K0_TO_PHYSICAL(pixels));
            gDPSetTile(gfx++, G_IM_FMT_IA, G_IM_SIZ_8b, (glyph->size[0] * G_IM_SIZ_8b_LINE_BYTES + 7) >> 3, 0, G_TX_LOADTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
            gDPLoadSync(gfx++); gDPLoadTile(gfx++, G_TX_LOADTILE, 0, 0, (glyph->size[0] - 1) << 2, (glyph->size[1] - 1) << 2); gDPPipeSync(gfx++);
            gDPSetTile(gfx++, G_IM_FMT_IA, G_IM_SIZ_8b, (glyph->size[0] * G_IM_SIZ_8b_LINE_BYTES + 7) >> 3, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
            gDPSetTileSize(gfx++, G_TX_RENDERTILE, 0, 0, (glyph->size[0] - 1) << 2, (glyph->size[1] - 1) << 2);
        } else if (format == 0x40) {
            gDPSetTextureImage(gfx++, G_IM_FMT_I, G_IM_SIZ_8b, glyph->textureWidth, OS_K0_TO_PHYSICAL(pixels));
            gDPSetTile(gfx++, G_IM_FMT_I, G_IM_SIZ_8b, (glyph->size[0] * G_IM_SIZ_8b_LINE_BYTES + 7) >> 3, 0, G_TX_LOADTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
            gDPLoadSync(gfx++); gDPLoadTile(gfx++, G_TX_LOADTILE, 0, 0, (glyph->size[0] - 1) << 2, (glyph->size[1] - 1) << 2); gDPPipeSync(gfx++);
            gDPSetTile(gfx++, G_IM_FMT_I, G_IM_SIZ_8b, (glyph->size[0] * G_IM_SIZ_8b_LINE_BYTES + 7) >> 3, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
            gDPSetTileSize(gfx++, G_TX_RENDERTILE, 0, 0, (glyph->size[0] - 1) << 2, (glyph->size[1] - 1) << 2);
        } else if (format == 0x20) {
            gDPSetTextureImage(gfx++, G_IM_FMT_I, G_IM_SIZ_8b, glyph->textureWidth >> 1, OS_K0_TO_PHYSICAL(pixels));
            gDPSetTile(gfx++, G_IM_FMT_I, G_IM_SIZ_8b, ((glyph->size[0] >> 1) + 7) >> 3, 0, G_TX_LOADTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
            gDPLoadSync(gfx++); gDPLoadTile(gfx++, G_TX_LOADTILE, 0, 0, (glyph->size[0] - 1) << 1, (glyph->size[1] - 1) << 2); gDPPipeSync(gfx++);
            gDPSetTile(gfx++, G_IM_FMT_I, G_IM_SIZ_4b, ((glyph->size[0] >> 1) + 7) >> 3, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
            gDPSetTileSize(gfx++, G_TX_RENDERTILE, 0, 0, (glyph->size[0] - 1) << 2, (glyph->size[1] - 1) << 2);
        } else if (format == 4) {
            gDPSetTextureImage(gfx++, G_IM_FMT_CI, G_IM_SIZ_8b, glyph->textureWidth, OS_K0_TO_PHYSICAL(pixels));
            gDPSetTile(gfx++, G_IM_FMT_CI, G_IM_SIZ_8b, (glyph->size[0] * G_IM_SIZ_8b_LINE_BYTES + 7) >> 3, 0, G_TX_LOADTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
            gDPLoadSync(gfx++); gDPLoadTile(gfx++, G_TX_LOADTILE, 0, 0, (glyph->size[0] - 1) << 2, (glyph->size[1] - 1) << 2); gDPPipeSync(gfx++);
            gDPSetTile(gfx++, G_IM_FMT_CI, G_IM_SIZ_8b, (glyph->size[0] * G_IM_SIZ_8b_LINE_BYTES + 7) >> 3, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
            gDPSetTileSize(gfx++, G_TX_RENDERTILE, 0, 0, (glyph->size[0] - 1) << 2, (glyph->size[1] - 1) << 2);
        }
        if (D_80128180.unk22 != -0x7FFF) {
            s32 row;
            s32 firstRow;

            row = D_80128180.unk22 - centerY - D_80128180.unk8;
            firstRow = -row;
            if (firstRow < 0) {
                firstRow = 0;
            }
            if (D_80128180.unk8 < firstRow) {
                firstRow = D_80128180.unk8;
            }
            if (row < 0) {
                row = 0;
            }
            gDPSetTextureImage(gfx++, G_IM_FMT_I, G_IM_SIZ_8b, 32, OS_K0_TO_PHYSICAL(D_801281B0));
            gDPSetTile(gfx++, G_IM_FMT_I, G_IM_SIZ_8b, (glyph->size[0] + 8) >> 3, 0x100, G_TX_LOADTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
            gDPLoadSync(gfx++); gDPLoadTile(gfx++, G_TX_LOADTILE, 0, firstRow << 2, glyph->size[0] << 2, D_80128180.unk8 << 2);
            gDPPipeSync(gfx++);
            gDPSetTile(gfx++, G_IM_FMT_I, G_IM_SIZ_8b, (glyph->size[0] + 8) >> 3, 0x100, 1, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD); gDPSetTileSize(gfx++, 1, 0, (firstRow + row) << 2, glyph->size[0] << 2, (D_80128180.unk8 + row) << 2);
        }
        rect = gfx++;
        rect->words.w0 = _SHIFTL(G_TEXRECT, 24, 8) | _SHIFTL(MAX((s16)LETTER_X1, 0), 12, 12) | _SHIFTL(MAX((s16)LETTER_Y1, 0), 0, 12);
        rect->words.w1 = _SHIFTL(0, 24, 3) | _SHIFTL(MAX((s16)LETTER_X0, 0), 12, 12) | _SHIFTL(MAX((s16)LETTER_Y0, 0), 0, 12);
        gImmp1(gfx++, G_RDPHALF_1, _SHIFTL(0 - LETTER_CROP((s16)LETTER_X0 < 0, LETTER_X0), 16, 16) | _SHIFTL(0 - LETTER_CROP(LETTER_Y0 < 0, LETTER_Y0), 0, 16));
        {
            Gfx *step = gfx++;
            step->words.w0 = _SHIFTL(G_RDPHALF_2, 24, 8); step->words.w1 = _SHIFTL(LETTER_STEP, 16, 16) | _SHIFTL(LETTER_STEP, 0, 16);
        }
        *xPtr += letterWidth * scale;
        buf->gfx = gfx;
        gfx_requirePipeSync();
    }
}

void graphics_setTextState(UNKTEXTSTRUCT *text) {
    D_80128180.unk1F = D_80128180.formatState = D_80128180.unk1D = 0;
    D_80128180.currentFont = text->font;
    D_80128180.unk22 = text->unk4;
    D_80128180.isMonospaced = text->kern;
    D_80128180.isShaky = text->shaky;
    D_80128180.unk28 = D_80128180.unk2A = 0;
    ml_vec4u8_copy(D_80128180.color, &text->red);
}

void graphics_setupTextRendering(Gfx **gfx, UNKTEXTSTRUCT *text) {
    s32 font;
    s32 format;
    u8 *palette;

    gfx_setTextureFilter(gfx, text->font == 1 ? G_TF_BILERP : G_TF_POINT);
    if (text->unk4 != -0x7FFF) {
        gfx_setCycleType(gfx, G_CYC_2CYCLE);
        gfx_setCombiner(gfx, 1);
    } else {
        gfx_setCycleType(gfx, G_CYC_1CYCLE);
        gfx_setCombiner(gfx, 0);
    }
    gfx_setPrimitiveColor(gfx, &text->red);
    font = graphics_getFontAsset(text->font);
    format = font_getFormat(font);
    if (format & 5) {
        palette = font_getData(font);
        gfx_setTextureLut(gfx, G_TT_RGBA16);
        if (format & 1) {
            gDPLoadTLUT_pal16((*gfx)++, 0, palette);
        } else {
            gDPLoadTLUT_pal256((*gfx)++, palette);
        }
    } else {
        gfx_setTextureLut(gfx, G_TT_NONE);
    }
}

void graphics_drawText(GraphicsBuffers *buf) {
    UNKTEXTSTRUCT *text;
    f32 x;
    f32 y;
    s32 i;
    UNKTEXTSTRUCT *start;
    UNKTEXTSTRUCT *end;
    s32 letterWidth;
    f32 width;

    if (D_80128180.unk0 != NULL && vector_size(D_80128180.unk0) > 0) {
        gfx_initState(&buf->gfx);
        gfx_setTexturePerspective(&buf->gfx, G_TP_NONE);
        start = vector_begin(D_80128180.unk0);
        end = vector_end(D_80128180.unk0);
        for (text = start; text < end; text++) {
            D_80128180.unk4 = graphics_isFontLoaded(text->font);
            if (D_80128180.unk4 != 0) {
                x = text->coordX;
                y = text->coordY;
                if (text->background) {
                    letterWidth = graphics_getFontCellWidth(text->font);
                    width = (string_length(text->text) - 1) * letterWidth;
                    gfx_setPrimitiveColor(&buf->gfx, D_8011A620);
                    gfx_setCycleType(&buf->gfx, G_CYC_1CYCLE);
                    gfx_setCombiner(&buf->gfx, 2);
                    gDPScisFillRectangle(buf->gfx++, x - letterWidth / 2 - 1.0f, y - letterWidth / 2 - 1.0f, x + width + letterWidth / 2, y + letterWidth / 2 + 1.0f);
                    gfx_requirePipeSync();
                }
                graphics_setupTextRendering(&buf->gfx, text);
                graphics_setTextState(text);
                for (i = 0; text->text[i] != 0 || D_80128180.unk1D != 0 || D_80128180.formatState != 0; i++) {
                    graphics_drawCharacter(buf, text->text[i], &x, &y, text->scale);
                    if (D_80128180.unk4 == 0) {
                        break;
                    }
                }
            }
        }
        gfx_setDefaultTextureState(&buf->gfx);
        vector_clear(D_80128180.unk0);
    }
    graphics_resetTextStyle();
}

void graphics_addSimpleText(s32 coordX, s32 coordY, char* text)
{
    UNKTEXTSTRUCT* textStruct;

    if (text != 0)
    {
        if (D_80128180.unk0 == NULL)
        {
            D_80128180.unk0 = vector_new(sizeof(UNKTEXTSTRUCT), 8U);
        }
        textStruct = vector_push_back(&D_80128180);
        textStruct->coordX = coordX;
        textStruct->coordY = coordY;
        textStruct->text = text;
        textStruct->font = D_80128180.font;
        textStruct->kern = D_80128180.kern;
        textStruct->background = D_80128180.background;
        textStruct->shaky = D_80128180.shaky;
        textStruct->unk4 = D_80128180.unk14;
        textStruct->scale = D_80128180.scale;
        textStruct->red = D_80128180.red;
        textStruct->green = D_80128180.green;
        textStruct->blue = D_80128180.blue;
        textStruct->alpha = D_80128180.alpha;
    }
}

void graphics_resetTextStyle(void)
{
  u8 new_var;
  new_var = (D_80128180.green = (D_80128180.blue = (D_80128180.alpha = 0xFF)));
  D_80128180.red = new_var;
  D_80128180.shaky = 0;
  D_80128180.background = 0;
  D_80128180.kern = 0;
  D_80128180.font = 0;
  D_80128180.unk14 = -0x7FFF;
  D_80128180.scale = 1.0f;
}

void graphics_setSimpleTextAlpha(s32 arg0) {
    D_80128180.alpha = arg0;
}

void graphics_setSimpleTextBackground(s32 arg0) {
    if (arg0 != 0) {
        D_80128180.background = 1;
    }
    else {
        D_80128180.background = 0;
    }
    if (arg0 != 0) {
        graphics_setSimpleTextKern(1);
    }
}

void graphics_setTextOffset(s32 arg0) {
    D_80128180.unk14 = arg0;
}

void graphics_setSimpleTextFont(s32 arg0) {
    D_80128180.font = arg0;
}

void graphics_setSimpleTextShaky(s32 arg0)
{
    if (arg0 != 0)
    {
        D_80128180.shaky = 1;
        return;
    }
    D_80128180.shaky = 0;
}

void graphics_setSimpleTextKern(s32 arg0)
{
    if (arg0 != 0)
    {
        D_80128180.kern = 1;
        return;
    }
    D_80128180.kern = 0;
}

//Set Text Colors
void graphics_setSimpleTextColors(s32 arg0, s32 arg1, s32 arg2) {
    D_80128180.red = arg0;
    D_80128180.green = arg1;
    D_80128180.blue = arg2;
}

//set text scale
void graphics_setSimpleTextScale(f32 arg0) {
    D_80128180.scale = arg0;
}

void graphics_drawWeather(void) {
    if (D_801282B0[0] != 0) {
        _fxleaves_draw(D_801282B0[0]);
    }
    if (D_801282B0[1] != 0) {
        _fxrain_drawDrops(D_801282B0[1]);
    }
    if (D_80127128 != 0) {
        graphics_drawWeatherParticles();
    }
}

s32 graphics_getLeafEmitter(void)
{
    if (D_801282B0[0] == 0) {
        D_801282B0[0] = _fxleaves_init(0x32);
    }
    return D_801282B0[0];
}

s32 graphics_getRainEmitter(void) {
    if (D_801282B0[1] == 0) {
        D_801282B0[1] = _fxrain_init(0x1E);
    }
    return D_801282B0[1];
}

s32 graphics_getRainIntensity()
{
    return D_801282B0[1];
}

void graphics_initWeather()
{
    graphics_initWeatherParticles();
}

void graphics_freeWeather(void) {
    if (D_801282B0[0] != 0) {
        _fxleaves_free(D_801282B0[0]);
    }
    if (D_801282B0[1] != 0) {
        _fxrain_free(D_801282B0[1]);
    }
    weather_free();
}

void graphics_resetWeatherEmitters(void) {
    D_801282B0[0] = 0;
    D_801282B0[1] = 0;
}

void graphics_startWeather(void) {
    if (D_801282B0[0] != 0) {
        _fxleaves_start(D_801282B0[0]);
    }
    if (D_801282B0[1] != 0) {
        _fxrain_start(D_801282B0[1]);
    }
    weather_startSpawning();
}

void graphics_stopWeather(void) {
    if (D_801282B0[0] != 0) {
        _fxleaves_stop(D_801282B0[0]);
    }
    if (D_801282B0[1] != 0) {
        _fxrain_stop(D_801282B0[1]);
    }
    weather_stopSpawning();
}

void graphics_resetWeather(void) {
    if (D_801282B0[0] != 0) {
        _fxleaves_clear(D_801282B0[0]);
        _fxleaves_stop(D_801282B0[0]);
    }
    if (D_801282B0[1] != 0) {
        _fxrain_clearDrops(D_801282B0[1]);
        _fxrain_stop(D_801282B0[1]);
    }
    graphics_clearWeatherParticles();
    weather_stopSpawning();
}

void graphics_updateWeather(void)
{
    if (D_801282B0[0] != 0) {
        _fxleaves_update(D_801282B0[0]);
    }
    if (D_801282B0[1] != 0) {
        _fxrain_update(D_801282B0[1]);
    }
    if (D_80127128 != 0) {
        graphics_updateWeatherParticles();
    }
}