#ifndef __CORE1_1E2C940_H__
#define __CORE1_1E2C940_H__

#include "common.h"
#include "gfx.h"

s32 framebuffer_alloc(s32, s32);
void framebuffer_allocAll();
s32 func_80014F00();
s16 video_getFrameCount(void);
s16 framebuffer_getShownIndex(void);
void video_init();
void video_setFrameInterval(s32);
s32 video_getFrameInterval();
void framebuffer_present(void);
void framebuffer_setAlternateBuffer(void);
void viewport_gfxSetVp(s32 *vp_index, Gfx **gfx);
void vp_clearRefreshFlags(void);
#ifndef MERGE_OWN_viewport_free
void viewport_free(s32);
#endif
#ifndef MERGE_OWN_viewport_new
s32 viewport_new(s32, s32, s32, s32);
#endif
#ifndef MERGE_OWN_viewport_getRect
void viewport_getRect(s32, s32*, s32*, s32*, s32*);
#endif
#ifndef MERGE_OWN_viewport_applyAspectRatio
void viewport_applyAspectRatio(s32, void*);
#endif
#ifndef MERGE_OWN_viewport_getAspectRatio
void viewport_getAspectRatio(s32);
#endif


// A rectangle of the screen that a camera draws into.
typedef struct {
    s32 vp_index;  // which N64 viewport (Vp) this uses
    s16 x;
    s16 y;
    s16 width;
    s16 height;
} Viewport;




#endif
