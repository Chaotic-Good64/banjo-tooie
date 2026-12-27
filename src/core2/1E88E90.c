#include "core2/1E88E90.h"

// Texture formats in ImageStruct.unk2.
#define IMAGE_CI4 0x1
#define IMAGE_CI8 0x4
#define IMAGE_I4 0x20
#define IMAGE_I8 0x40
#define IMAGE_IA4 0x80
#define IMAGE_IA8 0x100
#define IMAGE_IA16 0x200
#define IMAGE_RGBA16 0x400
#define IMAGE_RGBA32 0x800

typedef struct {
    s16 x;
    s16 y;
    s16 dl_offset;
    s16 palette_offset;
    s32 texture_offset;
} ImageFrame;

#define SET_IMAGE_W0(fmt, siz) (_SHIFTL(G_SETTIMG, 24, 8) | _SHIFTL(fmt, 21, 3) | _SHIFTL(siz, 19, 2))
#define LOAD_IMAGE_BLOCK(fmt, siz) \
    gDPSetTile((*gfx)++, fmt, siz##_LOAD_BLOCK, 0, tmem, G_TX_LOADTILE, 0, cmt, maskt, G_TX_NOLOD, cms, masks, G_TX_NOLOD); \
    gDPLoadSync((*gfx)++); \
    gDPLoadBlock((*gfx)++, G_TX_LOADTILE, 0, 0, ((*width * *height + siz##_INCR) >> siz##_SHIFT) - 1, CALC_DXT(*width, siz##_BYTES))
#define LOAD_IMAGE_BLOCK_4B(fmt) \
    gDPSetTile((*gfx)++, fmt, G_IM_SIZ_16b, 0, tmem, G_TX_LOADTILE, 0, cmt, maskt, G_TX_NOLOD, cms, masks, G_TX_NOLOD); \
    gDPLoadSync((*gfx)++); \
    gDPLoadBlock((*gfx)++, G_TX_LOADTILE, 0, 0, ((*width * *height + 3) >> 2) - 1, CALC_DXT_4b(*width))
#define SET_IMAGE_TILE(fmt, siz) \
    gDPSetTile((*gfx)++, fmt, siz, ((*width * siz##_LINE_BYTES) + 7) >> 3, tmem, tile, 0, cmt, maskt, G_TX_NOLOD, cms, masks, G_TX_NOLOD); \
    gDPSetTileSize((*gfx)++, tile, 0, 0, (*width - 1) << G_TEXTURE_IMAGE_FRAC, (*height - 1) << G_TEXTURE_IMAGE_FRAC)
#define SET_IMAGE_TILE_4B(fmt) \
    gDPSetTile((*gfx)++, fmt, G_IM_SIZ_4b, ((*width >> 1) + 7) >> 3, tmem, tile, 0, cmt, maskt, G_TX_NOLOD, cms, masks, G_TX_NOLOD); \
    gDPSetTileSize((*gfx)++, tile, 0, 0, (*width - 1) << G_TEXTURE_IMAGE_FRAC, (*height - 1) << G_TEXTURE_IMAGE_FRAC)

s16 image_getFrameCount(s16 *arg0) {
    return *arg0;
}

s16 image_getFormat(ImageStruct *img) {
    return img->unk2;
}

void image_getDimensions(ImageStruct *img, s32 *w, s32 *h) {
    *w = img->unk4;
    *h = img->unk6;
}

void image_getWidthHeight(ImageStruct *img, s32 *arg1, s32 *arg2) {
    *arg1 = img->unk8;
    *arg2 = img->unkA;
}

typedef struct { u8 pad[0x12]; s16 unk12; } ImageStruct_12;
void *image_getDisplayList(ImageStruct *img) {
    return (u8 *)img + ((ImageStruct_12 *)img)->unk12;
}

void *image_getPalette(ImageStruct *img) {
    return (u8 *)img + img->unk14;
}

void *image_getTexture(ImageStruct *img) {
    return (u8 *)img + img->unk18;
}

s16* image_getFrame(ImageStruct* arg0, s32 frame) {
    return arg0->unk1C[frame];
}

// Each texture format below is a gDPLoadMultiBlock, written out because the order of the stores depends on the line breaks.
// Loads the texture (and palette) of one frame of an image into a tile.
void image_loadTexture(Gfx **gfx, ImageStruct *image, s32 frame, s32 tmem, s32 tile, s32 cms, s32 cmt, s32 *width, s32 *height) {
    ImageFrame *imageFrame;
    u8 *texture;
    s32 masks;
    s32 maskt;
    s32 size;

    imageFrame = (ImageFrame *)image_getFrame(image, frame);
    texture = (u8 *)image_getDisplayList(image) + imageFrame->texture_offset;
    *width = image->unk8;
    *height = image->unkA;
    if (image->unk2 & IMAGE_CI4) {
        gDPSetTextureLUT((*gfx)++, G_TT_RGBA16);
        gDPLoadTLUT_pal16((*gfx)++, 0, texture + imageFrame->palette_offset);
    } else if (image->unk2 & IMAGE_CI8) {
        gDPSetTextureLUT((*gfx)++, G_TT_RGBA16);
        gDPLoadTLUT_pal256((*gfx)++, texture + imageFrame->palette_offset);
    }
    // sizes that are a multiple of 8 can wrap or mirror: find the power of 2
    if ((*width & 7) == 0) {
        masks = 0;
        size = *width - 1;
        while (size) {
            masks++;
            size >>= 1;
        }
    } else {
        masks = 0;
    }
    if ((*height & 7) == 0) {
        maskt = 0;
        size = *height - 1;
        while (size) {
            maskt++;
            size >>= 1;
        }
    } else {
        maskt = 0;
    }
    if (image->unk2 & IMAGE_RGBA32) {
        { Gfx *_g = (*gfx)++; _g->words.w0 = SET_IMAGE_W0(G_IM_FMT_RGBA, G_IM_SIZ_32b_LOAD_BLOCK);
        _g->words.w1 = (u32)texture; }
        LOAD_IMAGE_BLOCK(G_IM_FMT_RGBA, G_IM_SIZ_32b);
        { Gfx *_g = (*gfx)++;
        _g->words.w0 = _SHIFTL(G_RDPPIPESYNC, 24, 8); _g->words.w1 = 0; }
        SET_IMAGE_TILE(G_IM_FMT_RGBA, G_IM_SIZ_32b);
    } else if (image->unk2 & IMAGE_RGBA16) {
        { Gfx *_g = (*gfx)++; _g->words.w0 = SET_IMAGE_W0(G_IM_FMT_RGBA, G_IM_SIZ_16b_LOAD_BLOCK);
        _g->words.w1 = (u32)texture; }
        LOAD_IMAGE_BLOCK(G_IM_FMT_RGBA, G_IM_SIZ_16b);
        { Gfx *_g = (*gfx)++;
        _g->words.w0 = _SHIFTL(G_RDPPIPESYNC, 24, 8); _g->words.w1 = 0; }
        SET_IMAGE_TILE(G_IM_FMT_RGBA, G_IM_SIZ_16b);
    } else if (image->unk2 & IMAGE_IA16) {
        { Gfx *_g = (*gfx)++; _g->words.w0 = SET_IMAGE_W0(G_IM_FMT_IA, G_IM_SIZ_16b_LOAD_BLOCK);
        _g->words.w1 = (u32)texture; }
        LOAD_IMAGE_BLOCK(G_IM_FMT_IA, G_IM_SIZ_16b);
        { Gfx *_g = (*gfx)++;
        _g->words.w0 = _SHIFTL(G_RDPPIPESYNC, 24, 8); _g->words.w1 = 0; }
        SET_IMAGE_TILE(G_IM_FMT_IA, G_IM_SIZ_16b);
    } else if (image->unk2 & IMAGE_CI8) {
        { Gfx *_g = (*gfx)++; _g->words.w0 = SET_IMAGE_W0(G_IM_FMT_CI, G_IM_SIZ_8b_LOAD_BLOCK);
        _g->words.w1 = (u32)texture; }
        LOAD_IMAGE_BLOCK(G_IM_FMT_CI, G_IM_SIZ_8b);
        { Gfx *_g = (*gfx)++;
        _g->words.w0 = _SHIFTL(G_RDPPIPESYNC, 24, 8); _g->words.w1 = 0; }
        SET_IMAGE_TILE(G_IM_FMT_CI, G_IM_SIZ_8b);
    } else if (image->unk2 & IMAGE_IA8) {
        { Gfx *_g = (*gfx)++; _g->words.w0 = SET_IMAGE_W0(G_IM_FMT_IA, G_IM_SIZ_8b_LOAD_BLOCK);
        _g->words.w1 = (u32)texture; }
        LOAD_IMAGE_BLOCK(G_IM_FMT_IA, G_IM_SIZ_8b);
        { Gfx *_g = (*gfx)++;
        _g->words.w0 = _SHIFTL(G_RDPPIPESYNC, 24, 8); _g->words.w1 = 0; }
        SET_IMAGE_TILE(G_IM_FMT_IA, G_IM_SIZ_8b);
    } else if (image->unk2 & IMAGE_I8) {
        { Gfx *_g = (*gfx)++; _g->words.w0 = SET_IMAGE_W0(G_IM_FMT_I, G_IM_SIZ_8b_LOAD_BLOCK);
        _g->words.w1 = (u32)texture; }
        LOAD_IMAGE_BLOCK(G_IM_FMT_I, G_IM_SIZ_8b);
        { Gfx *_g = (*gfx)++;
        _g->words.w0 = _SHIFTL(G_RDPPIPESYNC, 24, 8); _g->words.w1 = 0; }
        SET_IMAGE_TILE(G_IM_FMT_I, G_IM_SIZ_8b);
    } else if (image->unk2 & IMAGE_CI4) {
        { Gfx *_g = (*gfx)++; _g->words.w0 = SET_IMAGE_W0(G_IM_FMT_RGBA, G_IM_SIZ_16b);
        _g->words.w1 = (u32)texture; }
        LOAD_IMAGE_BLOCK_4B(G_IM_FMT_RGBA);
        { Gfx *_g = (*gfx)++;
        _g->words.w0 = _SHIFTL(G_RDPPIPESYNC, 24, 8); _g->words.w1 = 0; }
        SET_IMAGE_TILE_4B(G_IM_FMT_RGBA);
    } else if (image->unk2 & IMAGE_IA4) {
        { Gfx *_g = (*gfx)++; _g->words.w0 = SET_IMAGE_W0(G_IM_FMT_IA, G_IM_SIZ_16b);
        _g->words.w1 = (u32)texture; }
        LOAD_IMAGE_BLOCK_4B(G_IM_FMT_IA);
        { Gfx *_g = (*gfx)++;
        _g->words.w0 = _SHIFTL(G_RDPPIPESYNC, 24, 8); _g->words.w1 = 0; }
        SET_IMAGE_TILE_4B(G_IM_FMT_IA);
    } else if (image->unk2 & IMAGE_I4) {
        { Gfx *_g = (*gfx)++; _g->words.w0 = SET_IMAGE_W0(G_IM_FMT_I, G_IM_SIZ_16b);
        _g->words.w1 = (u32)texture; }
        LOAD_IMAGE_BLOCK_4B(G_IM_FMT_I);
        { Gfx *_g = (*gfx)++;
        _g->words.w0 = _SHIFTL(G_RDPPIPESYNC, 24, 8); _g->words.w1 = 0; }
        SET_IMAGE_TILE_4B(G_IM_FMT_I);
    }
}

s32 image_getDuration(ImageStruct *image) {
    s32 count;

    if (image == NULL) {
        return 1;
    }
    count = MAX(image->unkC, image->unkE);
    return MAX(1, count);
}
