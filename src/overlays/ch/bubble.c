#include "common.h"
#include "AssetStructs.h"
#include "core1/mlmtx.h"


void camera_getCoords(f32 *);
f32 ml_vec3f_distance_sq(f32 *, f32 *);
void ml_vec3f_copy(f32 *, f32 *);
MtxF *coords_getModelViewMatrix(void);
void mlMtxSet(MtxF *);
void mlMtx_setTranslation(f32, f32, f32);
void mlMtxApply(Mtx *);
int coords_isOnScreen(f32 *, f32 *);
void *asset_load(s32);
void image_loadTexture(Gfx **, void *, s32, s32, s32, s32, s32, s32 *, s32 *);
u16 *func_80014F00(void);


s32 chbubble_draw(GraphicsBuffers *buf, f32 *position, f32 *size, f32 scale, f32 maxDistance) {
    Vtx *vtx;
    f32 camera[3];
    f32 center[3];
    f32 screen[2];
    s32 x;
    s32 y;
    s32 width;
    s32 height;
    s32 imageWidth;
    s32 imageHeight;
    Gfx *gfx;
    u16 *framebuffer;

    gfx = buf->gfx;
    vtx = buf->vtx;
    camera_getCoords(camera);
    if (maxDistance > 0.0f && ml_vec3f_distance_sq(position, camera) > maxDistance * maxDistance) {
        return 0;
    }
    ml_vec3f_copy(center, position);
    mlMtxSet(coords_getModelViewMatrix());
    mlMtx_setTranslation(center[0], center[1], center[2]);
    mlMtxApply(buf->mtx);
    gSPMatrix(gfx++, OS_K0_TO_PHYSICAL(buf->mtx), G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    buf->mtx++;
    width = size[0] * 200.0f * scale;
    height = size[1] * 200.0f * scale;
    coords_isOnScreen(position, screen);
    x = screen[0] + size[0] * 25.0f;
    y = screen[1] + size[1] * 25.0f;
    if (x < 0) {
        x = 0;
    } else if (x > 0x110) {
        x = 0x110;
    }
    if (y < 0) {
        y = 0;
    } else if (y > 0xC4) {
        y = 0xC4;
    }
    gDPPipeSync(gfx++);
    gSPClearGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH);
    gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gDPSetTextureLOD(gfx++, G_TL_TILE);
    gDPSetCycleType(gfx++, G_CYC_2CYCLE);
    gDPSetCombineLERP(gfx++, TEXEL1, 0, SHADE, 0, TEXEL0, 0, SHADE, 0, 0, 0, 0, COMBINED, 0, 0, 0, COMBINED);
    gDPSetRenderMode(gfx++, G_RM_PASS, G_RM_ZB_XLU_SURF2);
    image_loadTexture(&gfx, asset_load(0x9CC), 0, 0, 0, 0, 0, &imageWidth, &imageHeight);
    framebuffer = func_80014F00();
    framebuffer += y * 304;
    framebuffer += x & 0xFFFC;
    gDPSetTextureImage(gfx++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 304, OS_K0_TO_PHYSICAL(framebuffer));
    // gDPSetTile / gDPLoadTile written out: each word is on its own line
    {
        Gfx *_g = (Gfx *)(gfx++);
        _g->words.w0 = _SHIFTL(G_SETTILE, 24, 8) | _SHIFTL(G_IM_FMT_RGBA, 21, 3) | _SHIFTL(G_IM_SIZ_16b, 19, 2) | _SHIFTL(9, 9, 9) | _SHIFTL(0x80, 0, 9);
        _g->words.w1 = _SHIFTL(G_TX_LOADTILE, 24, 3) | _SHIFTL(G_TX_CLAMP, 18, 2) | _SHIFTL(G_TX_CLAMP, 8, 2);
    }
    gDPLoadSync(gfx++);
    {
        Gfx *_g = (Gfx *)(gfx++);
        _g->words.w0 = _SHIFTL(G_LOADTILE, 24, 8);
        _g->words.w1 = _SHIFTL(G_TX_LOADTILE, 24, 3) | _SHIFTL(35 << G_TEXTURE_IMAGE_FRAC, 12, 12) | _SHIFTL(31 << G_TEXTURE_IMAGE_FRAC, 0, 12);
    }
    gDPPipeSync(gfx++);
    {
        Gfx *_g = (Gfx *)(gfx++);
        _g->words.w0 = _SHIFTL(G_SETTILE, 24, 8) | _SHIFTL(G_IM_FMT_RGBA, 21, 3) | _SHIFTL(G_IM_SIZ_16b, 19, 2) | _SHIFTL(9, 9, 9) | _SHIFTL(0x80, 0, 9);
        _g->words.w1 = _SHIFTL(1, 24, 3) | _SHIFTL(G_TX_CLAMP, 18, 2) | _SHIFTL(G_TX_CLAMP, 8, 2);
    }
    gDPSetTileSize(gfx++, 1, (3 - x % 4) << 2, 0, (3 - x % 4 + 31) << 2, 31 << 2);
    gSPVertex(gfx++, vtx, 8, 0);
    gSP2Triangles(gfx++, 0, 1, 3, 0, 0, 3, 2, 0);
    image_loadTexture(&gfx, asset_load(0x9CB), 0, 0, 0, 2, 2, &imageWidth, &imageHeight);
    gDPPipeSync(gfx++);
    gDPSetCombineLERP(gfx++, TEXEL0, PRIMITIVE, TEXEL0, PRIMITIVE, TEXEL0, 0, SHADE, 0, COMBINED, 0, SHADE, 0, 0, 0, 0, COMBINED);
    gDPSetPrimColor(gfx++, 0, 0, 0x50, 0xF0, 0xFF, 0xFF);
    gSP2Triangles(gfx++, 7, 4, 5, 0, 6, 4, 7, 0);
    gDPPipeSync(gfx++);
    gDPSetTextureLUT(gfx++, G_TT_NONE);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    for (y = 0; y < 2; y++) {
        for (x = 0; x < 2; x++) {
            vtx->v.ob[0] = (width >> 1) - x * width;
            vtx->v.ob[1] = (height >> 1) - y * height;
            vtx->v.ob[2] = 0;
            vtx->v.tc[0] = (31 - x * 31) << 6;
            vtx->v.tc[1] = (y * 31) << 6;
            *(u32 *)vtx->v.cn = 0xB4F0FFA0;
            vtx++;
        }
    }
    for (y = 0; y < 2; y++) {
        for (x = 0; x < 2; x++) {
            vtx->v.ob[0] = (width >> 1) - x * width;
            vtx->v.ob[1] = (height >> 1) - y * height;
            vtx->v.ob[2] = 0;
            vtx->v.tc[0] = ((x ^ 1) * (imageWidth - 1)) << 6;
            vtx->v.tc[1] = ((imageHeight - 1) * y) << 6;
            *(u32 *)vtx->v.cn = 0xFFFFFFFF;
            vtx++;
        }
    }
    buf->gfx = gfx;
    buf->vtx = vtx;
    return 1;
}
