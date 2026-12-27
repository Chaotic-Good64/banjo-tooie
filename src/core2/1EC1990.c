#include "common.h"

extern s32 D_8012D5F0;

extern s32 D_8012D5F4;
void picturebox_init(void) {
    if (D_8012D5F4 == 0) {
        D_8012D5F0 = (s32) heap_alloc(0xA040);
        D_8012D5F4 = D_8012D5F0;
        while (D_8012D5F0 & 0x3F) {
            D_8012D5F0 += 2;
        }
    }
}

extern s32 D_8012D5F4;

void picturebox_freeBuffer(void) {
    if (D_8012D5F4 != 0) {
        heap_free(D_8012D5F4);
        D_8012D5F4 = 0;
    }
    gcbound_reset();
}


void picturebox_capture(void) {
    if (D_8012D5F4 != 0) {
        gcbound_setFramebuffer(D_8012D5F0, 0xA0, 0x80);
    }
}


void picturebox_draw(s32 arg0) {
    if (D_8012D5F4 != 0) {
        gcbound_reset();
        gfx_clearDepthBuffer(arg0);
        gfx_setColorImage(arg0);
        gfx_clearColorBuffer(arg0);
        map_setupViewport(arg0, 0);
    }
}

s32 picturebox_getSegment(void) {
    return D_8012D5F0;
}
