#include "common.h"

extern Gfx D_8011A6E0[];

void func_800B9990(Gfx **gfx) {
    gSPDisplayList((*gfx)++, OS_K0_TO_PHYSICAL(D_8011A6E0));
    mapFog_resetColor();
}

// Draw a coloured rectangle.
void graphics_drawColorOverlayRect(Gfx **gfx, s32 alpha, s32 *color, s32 x, s32 y, s32 width, s32 height);

void graphics_drawViewportColorOverlay(Gfx **gfx, s32 alpha, s32 *color) {
    s32 values[4];

    gfx_getScissor(values);
    graphics_drawColorOverlayRect(gfx, alpha, color, values[0], values[1], values[2], values[3]);
}

void graphics_drawColorOverlayRect(Gfx **gfx, s32 alpha, s32 *color, s32 x, s32 y, s32 width, s32 height) {
    gSPDisplayList((*gfx)++, OS_K0_TO_PHYSICAL(D_8011A6E0));
    gDPSetFogColor((*gfx)++, color[0], color[1], color[2], alpha);
    gSPTextureRectangle((*gfx)++, x << 2, y << 2, (x + width) << 2, (y + height) << 2, 0, 0, 0, 0x100, 0x100);
    mapFog_resetColor();
}
