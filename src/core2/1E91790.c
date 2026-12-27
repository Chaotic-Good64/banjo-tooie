#include "core2/1E91790.h"

extern Gfx D_8011A630[];
extern s8 D_8011A668;

extern s8 D_801282C5;
extern u8 D_801282C6;
extern s32 D_801282D0;
extern Gfx D_8011A690[];
extern u8 D_8011A6B0[];

typedef struct {
    u8 textureWidth;
    u8 yOffset;
    u8 size[2];
    s32 offset;
} FontGlyph;


typedef struct {
    f32 position[3];
    f32 velocity[3];
} Struct_80127128_Particle;

typedef struct {
    f32 unk0[3]; // last player position
    f32 unkC[3]; // how far the player moved in this frame
    u8 unk18;
    Struct_80127128_Particle *unk1C;
} Struct_80127128;

typedef struct {
    Struct_80127128 *unk0;
    s32 count;
    s32 unk8;
    s32 unkC;
    f32 playerPosition[3];
    f32 unk1C; // particles below this height are removed
    f32 cameraPosition[3];
    f32 cameraRotation[3];
    f32 unk38[3];
    f32 unk44[3];
    f32 unk50;
    Gfx *unk54;
    f32 *unk58;
} Struct_80127128_All;
extern Struct_80127128_All D_80127128;

f32 vtxList_getRadius(void *);
f32 coords_getYaw(void);
s32 coords_isPointVisibleWithMirror(f32, f32, f32);
void mlMtx_apply_vec3f_restricted(f32[3], f32[3]);
void mlMtx_set_translation(f32, f32, f32);
void weather_removeParticle(s32);
s32 weather_drawParticle(Gfx **, Mtx **, f32 *);


void graphics_loadTextPattern(s32 arg0, s32 arg1)
{
	s32 sp3C;
	s32 sp38;
	s32 sp34;

	image_loadTexture(arg0, asset_load(arg1), 0, 0x100, 1, 2, 2, &sp38, &sp34);
	D_801282C0.unkA = sp38;
	D_801282C0.unkB = sp34;
}

void graphics_startTextDraw(GraphicsBuffers* buf) {

	gSPDisplayList((buf->gfx)++, OS_K0_TO_PHYSICAL(D_8011A630));
	gDPSetTextureFilter((buf->gfx)++, D_801282C0.font == 1 ? G_TF_BILERP : G_TF_POINT);
	gDPSetPrimColor((buf->gfx)++, 0, 0, D_801282C0.red, D_801282C0.green, D_801282C0.blue, D_801282C0.alpha);

	if (D_801282C0.pattern != 0) {
		gDPSetCycleType((buf->gfx)++, G_CYC_2CYCLE);
		gDPSetCombineLERP((buf->gfx)++, TEXEL0, 0, TEXEL1, 0, 0, 0, 0, TEXEL0, COMBINED, 0, PRIMITIVE, 0, COMBINED, 0, PRIMITIVE, 0);
		gDPSetRenderMode((buf->gfx)++, IM_RD | CVG_DST_FULL | ZMODE_XLU | FORCE_BL | G_RM_PASS, IM_RD | CVG_DST_FULL | ZMODE_XLU | FORCE_BL | GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA));
		graphics_loadTextPattern(buf, D_801282C0.pattern + 0xC24);
	}
	else {
		gDPSetCycleType((buf->gfx)++, G_CYC_1CYCLE);
		gDPSetCombineMode((buf->gfx)++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
		gDPSetRenderMode((buf->gfx)++, IM_RD | CVG_DST_FULL | ZMODE_XLU | FORCE_BL | GBL_c1(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA), IM_RD | CVG_DST_FULL | ZMODE_XLU | FORCE_BL | GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA));
	}
	D_801282C0.unk5 = 1;
	D_801282C0.unkC = graphics_isFontLoaded(D_801282C0.font);
}

void graphics_setTextPrimColor(GraphicsBuffers *buf) {
    gDPSetPrimColor(buf->gfx++, 0, 0, D_801282C0.red, D_801282C0.green, D_801282C0.blue, D_801282C0.alpha);
}

void graphics_stopTextDraw(GraphicsBuffers* arg0) {
	Gfx* temp_v1;

	temp_v1 = arg0->gfx;
	arg0->gfx++;
	temp_v1->words.w0 = 0xDE000000; temp_v1->words.w1 = (u32)(&D_8011A668 - 0x80000000);

	D_801282C0.unk5 = 0;
}

s32 graphics_findCharFont(u8* arg0) {
	s32 sp1C;
	s32 sp18;

	sp1C = graphics_getCharacterGlyphIndex(D_801282C6, *arg0);
	if (sp1C == -1) {
		return 0;
	}
	sp18 = graphics_getFontAsset((s32)D_801282C6);
	if (sp18 == 0) {
		return 0;
	}
	D_801282D0 = font_getFormat((unkStruct800B0D58*)sp18);
	*arg0 = (u8)sp1C;
	return sp18;
}

// rectangle on the screen in quarter pixels, and the texture step per pixel
#define GLYPH_X0 ((s32)(left * 4.0f))
#define GLYPH_Y0 ((s32)(top * 4.0f))
#define GLYPH_X1 ((s32)((left + width) * 4.0f))
#define GLYPH_Y1 ((s32)((top + height) * 4.0f))
#define GLYPH_STEP ((s32)(1024.0f / D_801282C0.size))
// texture coordinate where the visible part starts when the glyph sticks out at the left or top
#define GLYPH_CROP(isOutside, pos) \
    ((isOutside) ? (((s16)GLYPH_STEP < 0) ? (MAX((((s16)(pos) * (s16)GLYPH_STEP) >> 7), 0)) : (MIN((((s16)(pos) * (s16)GLYPH_STEP) >> 7), 0))) : 0)

// These are gDPLoadTextureTile, gDPLoadTextureTile_4b and gSPScisTextureRectangle written out:
// the instruction order depends on which commands share a source line.
s32 graphics_drawGlyph(GraphicsBuffers *buf, s32 x, s32 y, char charToPrint) {
    unkStruct800B0D58 *font;
    FontGlyph *glyph;
    Gfx *gfx;
    u8 *pixels;
    f32 left;
    f32 top;
    f32 width;
    f32 height;
    Gfx *rect;

    font = (unkStruct800B0D58 *)graphics_findCharFont((u8 *)&charToPrint);
    if (font == NULL) {
        return 0;
    }
    glyph = (FontGlyph *)font_getGlyph(font, (u8)charToPrint);
    pixels = font_getData(font) + glyph->offset;
    gfx = buf->gfx;
    if (D_801282C0.unk10 == 0x800) {
        gDPSetTextureImage(gfx++, G_IM_FMT_RGBA, G_IM_SIZ_32b, glyph->textureWidth, OS_K0_TO_PHYSICAL(pixels));
        gDPSetTile(gfx++, G_IM_FMT_RGBA, G_IM_SIZ_32b, (glyph->size[0] * G_IM_SIZ_32b_LINE_BYTES + 7) >> 3, 0, G_TX_LOADTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
        gDPLoadSync(gfx++); gDPLoadTile(gfx++, G_TX_LOADTILE, 0, 0, (glyph->size[0] - 1) << 2, (glyph->size[1] - 1) << 2); gDPPipeSync(gfx++);
        gDPSetTile(gfx++, G_IM_FMT_RGBA, G_IM_SIZ_32b, (glyph->size[0] * G_IM_SIZ_32b_LINE_BYTES + 7) >> 3, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
        gDPSetTileSize(gfx++, G_TX_RENDERTILE, 0, 0, (glyph->size[0] - 1) << 2, (glyph->size[1] - 1) << 2);
    } else if (D_801282C0.unk10 == 0x200) {
        gDPSetTextureImage(gfx++, G_IM_FMT_IA, G_IM_SIZ_16b, glyph->textureWidth, OS_K0_TO_PHYSICAL(pixels));
        gDPSetTile(gfx++, G_IM_FMT_IA, G_IM_SIZ_16b, (glyph->size[0] * G_IM_SIZ_16b_LINE_BYTES + 7) >> 3, 0, G_TX_LOADTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
        gDPLoadSync(gfx++); gDPLoadTile(gfx++, G_TX_LOADTILE, 0, 0, (glyph->size[0] - 1) << 2, (glyph->size[1] - 1) << 2); gDPPipeSync(gfx++);
        gDPSetTile(gfx++, G_IM_FMT_IA, G_IM_SIZ_16b, (glyph->size[0] * G_IM_SIZ_16b_LINE_BYTES + 7) >> 3, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
        gDPSetTileSize(gfx++, G_TX_RENDERTILE, 0, 0, (glyph->size[0] - 1) << 2, (glyph->size[1] - 1) << 2);
    } else if (D_801282C0.unk10 == 0x100) {
        gDPSetTextureImage(gfx++, G_IM_FMT_IA, G_IM_SIZ_8b, glyph->textureWidth, OS_K0_TO_PHYSICAL(pixels));
        gDPSetTile(gfx++, G_IM_FMT_IA, G_IM_SIZ_8b, (glyph->size[0] * G_IM_SIZ_8b_LINE_BYTES + 7) >> 3, 0, G_TX_LOADTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
        gDPLoadSync(gfx++); gDPLoadTile(gfx++, G_TX_LOADTILE, 0, 0, (glyph->size[0] - 1) << 2, (glyph->size[1] - 1) << 2); gDPPipeSync(gfx++);
        gDPSetTile(gfx++, G_IM_FMT_IA, G_IM_SIZ_8b, (glyph->size[0] * G_IM_SIZ_8b_LINE_BYTES + 7) >> 3, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
        gDPSetTileSize(gfx++, G_TX_RENDERTILE, 0, 0, (glyph->size[0] - 1) << 2, (glyph->size[1] - 1) << 2);
    } else if (D_801282C0.unk10 == 0x40) {
        gDPSetTextureImage(gfx++, G_IM_FMT_I, G_IM_SIZ_8b, glyph->textureWidth, OS_K0_TO_PHYSICAL(pixels));
        gDPSetTile(gfx++, G_IM_FMT_I, G_IM_SIZ_8b, (glyph->size[0] * G_IM_SIZ_8b_LINE_BYTES + 7) >> 3, 0, G_TX_LOADTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
        gDPLoadSync(gfx++); gDPLoadTile(gfx++, G_TX_LOADTILE, 0, 0, (glyph->size[0] - 1) << 2, (glyph->size[1] - 1) << 2); gDPPipeSync(gfx++);
        gDPSetTile(gfx++, G_IM_FMT_I, G_IM_SIZ_8b, (glyph->size[0] * G_IM_SIZ_8b_LINE_BYTES + 7) >> 3, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
        gDPSetTileSize(gfx++, G_TX_RENDERTILE, 0, 0, (glyph->size[0] - 1) << 2, (glyph->size[1] - 1) << 2);
    } else if (D_801282C0.unk10 == 0x20) {
        gDPSetTextureImage(gfx++, G_IM_FMT_I, G_IM_SIZ_8b, glyph->textureWidth >> 1, OS_K0_TO_PHYSICAL(pixels));
        gDPSetTile(gfx++, G_IM_FMT_I, G_IM_SIZ_8b, ((glyph->size[0] >> 1) + 7) >> 3, 0, G_TX_LOADTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
        gDPLoadSync(gfx++); gDPLoadTile(gfx++, G_TX_LOADTILE, 0, 0, (glyph->size[0] - 1) << 1, (glyph->size[1] - 1) << 2); gDPPipeSync(gfx++);
        gDPSetTile(gfx++, G_IM_FMT_I, G_IM_SIZ_4b, ((glyph->size[0] >> 1) + 7) >> 3, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
        gDPSetTileSize(gfx++, G_TX_RENDERTILE, 0, 0, (glyph->size[0] - 1) << 2, (glyph->size[1] - 1) << 2);
    } else {
        return 0;
    }
    left = x;
    width = glyph->size[0] * D_801282C0.size;
    height = glyph->size[1] * D_801282C0.size;
    if (D_801282C0.unk7 == 0 || D_801282C0.unk8 == 0) {
        left -= width * 0.5f;
    }
    top = y - glyph->yOffset * 0.5f;
    if (D_801282C0.shaky) {
        left += rand_fBounded(-2.0f, 2.0f);
        top += rand_fBounded(-2.0f, 2.0f);
    }
    rect = gfx++;
    rect->words.w0 = _SHIFTL(G_TEXRECT, 24, 8) | _SHIFTL(MAX((s16)GLYPH_X1, 0), 12, 12) | _SHIFTL(MAX((s16)GLYPH_Y1, 0), 0, 12);
    rect->words.w1 = _SHIFTL(G_TX_RENDERTILE, 24, 3) | _SHIFTL(MAX((s16)GLYPH_X0, 0), 12, 12) | _SHIFTL(MAX((s16)GLYPH_Y0, 0), 0, 12);
    gImmp1(gfx++, G_RDPHALF_1, _SHIFTL(-GLYPH_CROP((s16)GLYPH_X0 < 0, GLYPH_X0), 16, 16) | _SHIFTL(-GLYPH_CROP(GLYPH_Y0 < 0, GLYPH_Y0), 0, 16));
    gImmp1(gfx++, G_RDPHALF_2, _SHIFTL(GLYPH_STEP, 16, 16) | _SHIFTL(GLYPH_STEP, 0, 16));
    buf->gfx = gfx;
    return width;
}

void graphics_resetTextParams(void)
{
	D_801282C0.alpha = D_801282C0.red = D_801282C0.green = D_801282C0.blue = 255;
	D_801282C0.pattern = 0;
	D_801282C0.unk7 = 0;
	D_801282C0.shaky = 0; //Shakiness
	D_801282C0.font = 0; //Font
	D_801282C0.size = 1.0f; //Size
}

//Set Text Transparency
void graphics_setTextAlpha(s32 Transparency)
{
	D_801282C0.alpha = Transparency;
}

//Set Text Font
void graphics_setTextFont(s32 Font)
{
	D_801282C0.font = Font;
}

//Set Text Shakiness
void graphics_setTextShaky(s32 shakiness)
{
	D_801282C0.shaky = shakiness;
}

void graphics_setProportionalText(s32 unk)
{
	D_801282C0.unk7 = unk;
}

void graphics_setTextColors(s8 arg0, s8 arg1, s8 arg2)
{
	D_801282C0.red = arg0;
	D_801282C0.green = arg1;
	D_801282C0.blue = arg2;
}

//Set Text Pattern
void graphics_setTextPattern(s32 pattern)
{
	D_801282C0.pattern = pattern -0xC24;
}

//Set Text Size
void graphics_setTextScale(f32 size)
{
	D_801282C0.size = size;
}

s32 graphics_getStringWidth(char* text)
{
	f32 temp_f10;
	s32 temp_v0;
	s32 var_s1;
	s32 var_s2;
	s32 var_s3;

	var_s2 = 0;
	var_s3 = 0;
	var_s1 = 0;

	for (var_s1 = 0; var_s1 < string_length(text); var_s1++)
	{
		temp_v0 = graphics_getGlyphWidth(D_801282C0.font, text[var_s1]);
		temp_f10 = (f32)(temp_v0 + var_s3);
		var_s2 += (temp_f10 * 0.5f);
		var_s3 = temp_v0;
	}
	return var_s2 * D_801282C0.size;
}

void graphics_drawChar(GraphicsBuffers* arg0, s32 coordX, s32 coordY, char charToPrint)
{
	if (D_801282C0.unkC != 0)
	{
		D_801282C0.unk8 = 0;
		graphics_drawGlyph(arg0, coordX, coordY, charToPrint);
	}

}

//graphics_drawString
void graphics_drawString(GraphicsBuffers* buf, s32 xCoord, s32 yCoord, char* text)
{
	s32 var_s5;
	s32 var_s4;
	s32 var_v0;

	if (D_801282C0.unkC == 0)
	{
		return;
	}

	if (D_801282C0.unk7 != 0)
	{
		var_s4 = graphics_getFontSpaceWidth(D_801282C0.font) * D_801282C0.size;
	}
	else
	{
		var_s5 = graphics_getFontCellWidth(D_801282C0.font) * D_801282C0.size;
	}

	D_801282C0.unk8 = 0;
	while (*text != '\0')
	{
		var_v0 = graphics_drawGlyph(buf, xCoord, yCoord, *text);
		text++;
		if ((D_801282C0.unk7 != 0) && (D_801282C0.unk8 == 0))
		{
			xCoord += var_v0 / 2;
			D_801282C0.unk8 = 1;
		}
		else
		{
			xCoord += D_801282C0.unk7 != 0
				? (var_v0 != 0 ? var_v0 : var_s4)
				: var_s5;
		}
	}
}

//graphics_drawStringHorizCentered
void graphics_drawStringHorizCentered(GraphicsBuffers* buf, s32 verticalOffset, char* text)
{
	graphics_drawString(buf, (0x130 - graphics_getStringWidth(text)) / 2, verticalOffset, text);
}

void graphics_clearWeatherParticles(void) {
	D_80127128.count = 0;
}

void weather_free(void) {
    if (D_80127128.unk0 != NULL) {
        heap_free(D_80127128.unk0->unk1C);
        heap_free(D_80127128.unk0);
        D_80127128.unk0 = NULL;
        D_80127128.count = 0;
    }
}

void graphics_initWeatherParticles(void) {
    weather_free();
    D_80127128.unk0 = heap_alloc(sizeof(Struct_80127128));
    D_80127128.unk0->unk0[0] = D_80127128.unk0->unk0[1] = D_80127128.unk0->unk0[2] = 0.0f;
    D_80127128.unk0->unkC[0] = D_80127128.unk0->unkC[1] = D_80127128.unk0->unkC[2] = 0.0f;
    D_80127128.unkC = 0;
    D_80127128.unk0->unk1C = heap_alloc(100 * sizeof(Struct_80127128_Particle));
    D_80127128.unk0->unk18 = 0;
}

void weather_startSpawning(void) {
    if (D_80127128.unk0 != NULL) {
        D_80127128.unk0->unk18 = 1;
    }
}

void weather_stopSpawning(void) {
    if (D_80127128.unk0 != NULL) {
        D_80127128.unk0->unk18 = 2;
    }
}

void weather_removeParticle(s32 index) {
    D_80127128.count--;
    if (index < D_80127128.count) {
        aligned4_memcpy(&D_80127128.unk0->unk1C[index], &D_80127128.unk0->unk1C[D_80127128.count], sizeof(Struct_80127128_Particle));
    }
}

void graphics_updateWeatherParticles(void) {
    f32 dt;
    s32 i;
    s32 j;
    s32 axis;
    Struct_80127128_Particle *particle;
    f32 distance;
    f32 position[3];
    f32 range;
    s32 tries;
    Struct_80127128_Particle *newParticle;

    if (D_80127128.unk0 == NULL) {
        return;
    }
    if (camera_getActivePlayerFogIndex()) {
        D_80127128.count = 0;
        return;
    }
    dt = time_getDelta();
    axis = (func_8001211C() & 1) * 2;
    activePlayer_getCoords(D_80127128.playerPosition);
    D_80127128.unk0->unkC[0] = D_80127128.playerPosition[0] - D_80127128.unk0->unk0[0];
    D_80127128.unk0->unkC[1] = D_80127128.playerPosition[1] - D_80127128.unk0->unk0[1];
    D_80127128.unk0->unkC[2] = D_80127128.playerPosition[2] - D_80127128.unk0->unk0[2];
    D_80127128.unk0->unk0[0] = D_80127128.playerPosition[0];
    D_80127128.unk0->unk0[1] = D_80127128.playerPosition[1];
    D_80127128.unk0->unk0[2] = D_80127128.playerPosition[2];
    D_80127128.unk1C = D_80127128.playerPosition[1] - 300.0f;
    for (i = 0; i < D_80127128.count; i++) {
        particle = &D_80127128.unk0->unk1C[i];
        for (j = 0; j < 3; j++) {
            particle->position[j] += particle->velocity[j] * dt;
        }
        particle->velocity[axis] += rand_f() * 30.0f - 15.0f;
    }
    D_80127128.unkC++;
    if (D_80127128.unkC < D_80127128.count) {
        particle = &D_80127128.unk0->unk1C[D_80127128.unkC];
        if (ml_vec3f_distance(particle->position, D_80127128.playerPosition) > 1300.0f) {
            weather_removeParticle(D_80127128.unkC);
        }
    } else {
        D_80127128.unkC = 0;
    }
    if (D_80127128.unk0->unk18 == 1 && D_80127128.count < 100) {
        newParticle = &D_80127128.unk0->unk1C[D_80127128.count];
        D_80127128.count++;
        distance = rand_fBounded(100.0f, 1300.0f);
        ml_vec3f_assign_value(position, 0.0f, rand_f() * 200.0f + 200.0f, -distance);
        range = ml_vec3f_magnitude_sq(D_80127128.unk0->unkC) < 25.0f ? 100.0f : 70.0f;
        ml_vec3f_rotate_yaw(position, position, coords_getYaw() + rand_fBounded(-range, range));
        ml_vec3f_add(position, D_80127128.playerPosition);
        if (distance < 650.0f) {
            for (tries = 0; tries < 5 && coords_isPointVisibleWithMirror(position[0], position[1] - 10.0f, position[2]); tries++) {
                position[1] += 200.0f;
            }
        }
        ml_vec3f_copy(newParticle->position, position);
        ml_vec3f_assign_value(newParticle->velocity, 0.0f, rand_fBounded(-150.0f, -50.0f), 0.0f);
    }
}

void graphics_drawWeatherParticles(void) {
    GraphicsBuffers *buf;
    ModelBin *model;
    VertexStore *vertices;
    Gfx *gfx;
    Struct_80127128_Particle *particle;

    if (D_80127128.unk0 != NULL && D_80127128.count != 0) {
        buf = graphics_getGraphicsBuffer();
        model = asset_load(0x9F4);
        coords_setView((s32)D_80127128.cameraPosition, (s32)D_80127128.cameraRotation);
        D_80127128.unk54 = (Gfx *)((u8 *)model + model->unkC + 8);
        vertices = (VertexStore *)((u8 *)model + model->unk10);
        D_80127128.unk50 = vtxList_getRadius(vertices);
        gfx = buf->gfx;
        gSPSegment(gfx++, 1, osVirtualToPhysical(vertices + 1));
        gSPSegment(gfx++, 2, osVirtualToPhysical((u8 *)model + model->unk8 + 0x10));
        gSPSetGeometryMode(gfx++, G_ZBUFFER);
        gSPDisplayList(gfx++, OS_K0_TO_PHYSICAL(D_8011A690));
        gSPSegment(gfx++, 3, osVirtualToPhysical(D_8011A6B0));
        buf->gfx = gfx;
        D_80127128.unk58 = (f32 *)((u8 *)model + model->unk4);
        for (particle = D_80127128.unk0->unk1C; particle < D_80127128.unk0->unk1C + D_80127128.count; particle++) {
            if (!weather_drawParticle(&buf->gfx, &buf->mtx, particle->position) && particle->position[1] < D_80127128.unk1C) {
                weather_removeParticle(particle - D_80127128.unk0->unk1C);
                particle--;
            }
        }
    }
}

s32 weather_drawParticle(Gfx **gfx, Mtx **mtx, f32 position[3]) {
    ml_getdiff_vec3f(D_80127128.unk38, position, D_80127128.cameraPosition);
    if (-17000.0f < D_80127128.unk38[0] && D_80127128.unk38[0] < 17000.0f && -200.0f < position[1] && -17000.0f < D_80127128.unk38[2] &&
        D_80127128.unk38[2] < 17000.0f && coords_isSphereVisible((s32)position, D_80127128.unk50)) {
        mlMtx_set_translation(position[0], position[1], position[2]);
        mlMtxApply(*mtx);
        mlMtx_apply_vec3f_restricted(D_80127128.unk44, &D_80127128.unk58[3]);
        mlMtx_set_translation(D_80127128.unk44[0], D_80127128.unk44[1], D_80127128.unk44[2]);
        mlMtxRotYaw(D_80127128.cameraRotation[1]);
        mlMtxRotPitch(D_80127128.cameraRotation[0]);
        mlMtxTranslate(-D_80127128.unk58[3], -D_80127128.unk58[4], -D_80127128.unk58[5]);
        mlMtxApply(*mtx);
        gSPMatrix((*gfx)++, *mtx, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        (*mtx)++;
        gSPDisplayList((*gfx)++, osVirtualToPhysical(D_80127128.unk54));
        gSPPopMatrix((*gfx)++, G_MTX_MODELVIEW);
        return TRUE;
    }
    return FALSE;
}
