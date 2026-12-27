#define MERGE_OWN_viewport_getAspectRatio
#define MERGE_OWN_viewport_applyAspectRatio
#define MERGE_OWN_viewport_getRect
#define MERGE_OWN_viewport_new
#define MERGE_OWN_viewport_free
#include "types.h"
#include "gfx.h"
#include "threads.h"
#include "core1/1E2C940.h"


extern s32 D_8003F5D0;

extern s16 D_8003F5E0;
extern f32 widescreen_aspectMultiplier;     // widescreen aspect-ratio multiplier
// Keeps a variable between two values
#define CLAMP_VALUE(value, min, max) \
    if ((value) < (min)) {           \
        (value) = (min);             \
    } else if ((value) > (max)) {    \
        (value) = (max);             \
    }

#define VI_THREAD_STACK_SIZE 0x380
#define VI_THREAD_PRI 80

typedef struct {
    OSMesgQueue* queue;
    OSMesg mesg;
} ViEventHandler;

s16 framebuffer_shownIndex;   // index of the frame buffer being shown
s16 D_80078F62;
s16 D_80078F64;
OSViMode *video_mode;         // the active video mode (timings, screen position)
s32 framebuffer_rawAllocs[4]; // raw allocations behind the 3 frame buffers
s32 framebuffers;             // the 3 frame buffers (64-byte aligned): 2 for the screen, 1 extra
s32 D_80078F84;
s32 D_80078F88;
ViEventHandler vi_handlers[8];
OSMesgQueue D_80078FD0;
OSMesg D_80078FE8[10];
OSMesgQueue D_80079010;
OSMesg D_80079028[1];
OSMesgQueue D_80079030;
OSMesg D_80079048[60];
volatile s32 vi_refreshCount;
s32 video_frameInterval;
OSThread D_80079140;
__OSThreadOddFpStorage D_800792F0;
u64 D_80079380[VI_THREAD_STACK_SIZE / sizeof(u64)]; // the video thread's stack
s32 D_80079700;               // counts down the frames until the picture is switched on

s16 framebuffer_getShownIndex(void);
s32 framebuffer_getDrawIndex(void);
void camera_setAspectRatio(s32, f32);
void vp_markForRefresh(s32);
#include "memory.h"
void gfxTask_checkInterrupts(void);
s32 crash_isActive(void);
void debugger_displayError(s32);
void vi_threadMain(s32);
void tidy_setPriority(OSPri);
void tidy_start(void);
void tidy_finish(void);
s32 tidy_isComplete(void);
s32 func_80081D28(void);
// Allocates one frame buffer (an image of the whole screen), aligned to 64 bytes.
s32 framebuffer_alloc(s32 index, s32 size) {
    s32 raw = (s32)heap_alloc_sided(size + 0x40, 1);
    s32 aligned;

    framebuffer_rawAllocs[index] = raw;
    aligned = raw;
    while (aligned & 0x3F) {
        aligned++;
    }
    return aligned;
}

// Allocates the 3 frame buffers: two full-size screens plus a smaller extra one.
void framebuffer_allocAll(void) {
    framebuffers = framebuffer_alloc(0, 0x21D80);
    D_80078F84 = framebuffer_alloc(1, 0x21D80);
    D_80078F88 = framebuffer_alloc(2, 0x10EC0);
}


// Size of one full-screen frame buffer in bytes.
u32 framebuffer_getSizeBytes() {
    return FRAMEBUFFER_SIZE_BYTES;
}


// The frame buffer being drawn into (the one not on screen).
s32 framebuffer_getDrawBuffer(void) {
    return (&framebuffers)[framebuffer_getDrawIndex()];
}

s32 func_80014F00(void) {
    return (&framebuffers)[framebuffer_getShownIndex() ^ D_80078F62];
}

// Index (0/1) of the frame buffer being drawn into.
s32 framebuffer_getDrawIndex(void) {
    return framebuffer_shownIndex ^ 1;
}


s16 video_getFrameCount(void) {
    return D_80078F64;
}


// Index (0/1) of the frame buffer on screen.
s16 framebuffer_getShownIndex(void) {
    return framebuffer_shownIndex;
}


// Asks to be sent a message on every screen refresh (vertical retrace).
void vi_registerHandler(OSMesgQueue* queue, OSMesg mesg) {
    s32 i;
    for (i = 0; i < ARRLEN(vi_handlers); i++) {
        if (vi_handlers[i].queue == NULL) {
            vi_handlers[i].queue = queue;
            vi_handlers[i].mesg = mesg;
            return;
        }
    }
}

extern OSViMode D_8003F4E0; // NTSC / MPAL video mode
extern OSViMode D_8003F530; // PAL video mode

// Starts the video system: picks the NTSC or PAL mode, blacks the screen, sets the
// hardware picture filters (dither filter on, gamma off, divot off) and starts the video thread.
void video_init(void) {
    s32 i;

    osCreateViManager(OS_PRIORITY_VIMGR);
    switch (osTvType) {
        case OS_TV_PAL:
        case OS_TV_NTSC:
            video_mode = &D_8003F4E0;
            break;
        case OS_TV_MPAL:
            video_mode = &D_8003F530;
            break;
    }
    osViSetMode(video_mode);
    osViBlack(TRUE);
    D_80079700 = 1;
    osViSetSpecialFeatures(OS_VI_DITHER_FILTER_ON);
    osViSetSpecialFeatures(OS_VI_GAMMA_OFF);
    osViSetSpecialFeatures(OS_VI_DIVOT_OFF);
    osCreateMesgQueue(&D_80078FD0, D_80078FE8, ARRLEN(D_80078FE8));
    osCreateMesgQueue(&D_80079010, D_80079028, ARRLEN(D_80079028));
    osCreateMesgQueue(&D_80079030, D_80079048, ARRLEN(D_80079048));
    osViSetEvent(&D_80078FD0, NULL, 1);
    framebuffer_shownIndex = 0;
    D_80078F64 = 1;
    for (i = 0; i < ARRLEN(vi_handlers); i++) {
        vi_handlers[i].queue = NULL;
    }
    vi_refreshCount = 0;
    video_setFrameInterval(2);
    thread_create(&D_80079140, &D_800792F0, 0, (void (*)(void *))vi_threadMain, NULL, &D_80079380[VI_THREAD_STACK_SIZE / sizeof(u64)], VI_THREAD_PRI);
    osStartThread(&D_80079140);
}

// FRAME RATE: how many screen refreshes each game frame lasts (2 = 30 fps on NTSC, 3 = 20 fps).
void video_setFrameInterval(s32 arg0) {
    video_frameInterval = arg0;
}


// Current frame interval (see video_setFrameInterval).
s32 video_getFrameInterval()
{
    return video_frameInterval;
}

void framebuffer_notifyTaskComplete(void) 
{
    osSendMesg(&D_80079010, NULL, 0);
}

// Shows the finished frame: waits until the last one has been on screen for the frame interval, then swaps the buffers.
void video_presentFrame(s32 waitForRender) {
    static s32 video_swapDelay; // refreshes that went by before the last swap took effect

    osSetThreadPri(NULL, 127);
    tidy_setPriority(35);
    tidy_start();
    if (waitForRender) {
        osRecvMesg(&D_80079010, NULL, OS_MESG_BLOCK);
    }
    while (vi_refreshCount < video_getFrameInterval() - video_swapDelay) {
        osRecvMesg(&D_80079030, NULL, OS_MESG_BLOCK);
    }
    while (MQ_GET_COUNT(&D_80079030)) {
        osRecvMesg(&D_80079030, NULL, OS_MESG_NOBLOCK);
    }
    if (D_80078F62 == 0) {
        if (D_80079700 != 0 && --D_80079700 == 0) {
            osViBlack(FALSE);
        }
        framebuffer_shownIndex = framebuffer_getDrawIndex();
        osViSwapBuffer((void *) (&framebuffers)[framebuffer_shownIndex]);
        video_swapDelay = 0;
        while (!(osDpGetStatus() & DPC_STATUS_FREEZE) && osViGetCurrentFramebuffer() != osViGetNextFramebuffer()) {
            osRecvMesg(&D_80079030, NULL, OS_MESG_BLOCK);
            video_swapDelay++;
        }
    } else {
        D_80078F62 = 0;
    }
    D_80078F64 = vi_refreshCount;
    vi_refreshCount = 0;
    tidy_finish();
    osSetThreadPri(NULL, 20);
    while (!tidy_isComplete() && func_80081D28()) {
        osYieldThread();
    }
    tidy_setPriority(10);
}

void framebuffer_present()
{
    video_presentFrame(0x1);
}

// Puts a frame buffer on screen (swaps buffers).
void framebuffer_show(s32 index) {
    framebuffer_shownIndex = index;
    osViSwapBuffer((void *)(&framebuffers)[framebuffer_shownIndex]);
}

// The video thread: wakes on every screen refresh, runs per-frame video work and
// forwards the refresh to everyone registered with vi_registerHandler.
void vi_threadMain(s32 arg0) {
    s32 i;
    OSMesg msg;
    s32 pending;
    s32 ten_seconds;
    s32 idle;

    while (TRUE) {
        osRecvMesg(&D_80078FD0, &msg, OS_MESG_BLOCK);
        gfxTask_checkInterrupts();
        vi_refreshCount++;
        ten_seconds = vi_refreshCount == 600;
        idle = crash_isActive() == 0;
        pending = D_8003F5D0;
        if (ten_seconds && idle && pending) {
            debugger_displayError(2);
            D_8003F5D0 = 0;
        }
        osSendMesg(&D_80079030, NULL, OS_MESG_NOBLOCK);
        for (i = 0; i < ARRLEN(vi_handlers); i++) {
            if (vi_handlers[i].queue != NULL) {
                osSendMesg(vi_handlers[i].queue, vi_handlers[i].mesg, OS_MESG_NOBLOCK);
            }
        }
    }
}

// Blacks the screen out (1) or back on (0).
void video_setBlack(s32 black) {
    osViBlack(black);
}

void framebuffer_clearAll(void) {
    if ((void *)framebuffers != NULL) {
        aligned8_memset((void *)framebuffers, 0x10001, 0x21D80);
        osWritebackDCache((void *)framebuffers, 0x21D80);
    }
    if ((void *)D_80078F84 != NULL) {
        aligned8_memset((void *)D_80078F84, 0x10001, 0x21D80);
        osWritebackDCache((void *)D_80078F84, 0x21D80);
    }
    if ((void *)D_80078F88 != NULL) {
        aligned8_memset((void *)D_80078F88, 0x10001, 0x10EC0);
        osWritebackDCache((void *)D_80078F88, 0x10EC0);
    }
}

// Moves the picture on the screen (the option for TVs that show it off-centre).
void video_setScreenOffset(s32 x, s32 y) {
    u32 *vStart0 = &video_mode->fldRegs[0].vStart;
    u32 *vStart1 = &video_mode->fldRegs[1].vStart;
    u16 *hStart = (u16 *) &video_mode->comRegs.hStart;
    OSIntMask mask;
    u16 *vStartTop = (u16 *) &video_mode->fldRegs[0].vStart;
    u16 *vStartBottom = (u16 *) &video_mode->fldRegs[0].vStart + 1;

    CLAMP_VALUE(x, -32, 32);
    CLAMP_VALUE(y, -40, 24);
    mask = osSetIntMask(OS_IM_VI);
    hStart[0] = x + 128;
    hStart[1] = x + 736;
    *vStartTop = y + 48;
    *vStartBottom = y + 500;
    *vStart1 = *vStart0;
    osSetIntMask(mask);
}

s32 framebuffer_getShadowBuffer()
{
    return D_80078F88;
}

void framebuffer_setAlternateBuffer(void) {
    D_80078F62 = 1;
}

void wait_one_frame(void) {
    while (osViGetCurrentLine() < 5) {
    }
    while (osViGetCurrentLine() > 5) { 
    }
}

// Everything about viewports
s32 D_80079708;         // unused
u8 viewport_inUse[8];   // per Viewport record: in use
Viewport viewports[8];
s16 vp_state[32]; // per Vp: 0 = free, -1 = reserved, 1 = needs refresh
Vp vp_list[32];    // N64 viewports
s16 widescreen_enabled;

void set_widescreen(s32 enabled) {
    widescreen_enabled = enabled;
}

// Adds a "set viewport" command to the display list.
void viewport_gfxSetVp(s32 *vp_index, Gfx **gfx) {
    gSPViewport((*gfx)++, (u32)&vp_list[*vp_index] + 0x80000000);
}

// Finds a free N64 viewport slot, marks it reserved and returns its index.
s32 vp_reserve(void) {
    s32 i;

    for (i = 0; i < 32; i++) {
        if (vp_state[i] == 0) {
            break;
        }
    }
    vp_state[i] = -1;
    return i;
}

// Marks an N64 viewport slot as needing a refresh.
void vp_markForRefresh(s32 vp_index) {
    vp_state[vp_index] = 1;
}

// Clears every "needs refresh" mark.
void vp_clearRefreshFlags(void) {
    s32 i;

    for (i = 0; i < 32; i++) {
        if (vp_state[i] > 0) {
            vp_state[i] = 0;
        }
    }
    D_8003F5E0 = -1;
}

// Releases a viewport record.
void viewport_free(Viewport *viewport) {
    vp_markForRefresh(viewport->vp_index);
    viewport_inUse[viewport - viewports] = FALSE;
}

// Creates a viewport record for a screen rectangle (in pixels) and returns it.
Viewport *viewport_new(s32 x, s32 y, s32 width, s32 height) {
    s32 i;
    Viewport *viewport;
    Vp *vp;

    for (i = 0; i < ARRLEN(viewport_inUse); i++) {
        if (!viewport_inUse[i]) {
            break;
        }
    }
    viewport_inUse[i] = TRUE;
    viewport = &viewports[i];
    viewport->vp_index = vp_reserve();
    vp = &vp_list[viewport->vp_index];
    viewport->width = width;
    viewport->x = x;
    viewport->height = height;
    viewport->y = y;
    vp->vp.vscale[0] = width * 2;
    vp->vp.vscale[1] = height * 2;
    vp->vp.vscale[2] = G_MAXZ / 2;
    vp->vp.vscale[3] = 0;
    vp->vp.vtrans[2] = G_MAXZ / 2;
    vp->vp.vtrans[3] = 0;
    vp->vp.vtrans[0] = (x + width * 0.5f) * 4.0f;
    vp->vp.vtrans[1] = (y + height * 0.5f) * 4.0f;
    osWritebackDCache(vp, 0x200);
    return viewport;
}

// Points a viewport slot at a fresh N64 viewport with the given scale and centre (in pixels).
void vp_set(s32 *vp_index, f32 scale_x, f32 scale_y, f32 trans_x, f32 trans_y) {
    Vp *vp;

    vp_markForRefresh(*vp_index);
    *vp_index = vp_reserve();
    vp = &vp_list[*vp_index];
    vp->vp.vscale[2] = G_MAXZ / 2;
    vp->vp.vscale[3] = 0;
    vp->vp.vtrans[2] = G_MAXZ / 2;
    vp->vp.vtrans[3] = 0;
    vp->vp.vscale[0] = scale_x * 4.0f;
    vp->vp.vscale[1] = scale_y * 4.0f;
    vp->vp.vtrans[0] = trans_x * 4.0f;
    vp->vp.vtrans[1] = trans_y * 4.0f;
    osWritebackDCache(vp, 0x200);
}

// Moves a viewport to a new screen rectangle (cut off at the edges of the screen).
void viewport_setRect(Viewport *viewport, s32 x, s32 y, s32 width, s32 height) {
    s32 right;
    s32 bottom;
    s32 vp_index;
    Vp *vp;

    vp_markForRefresh(viewport->vp_index);
    vp_index = vp_reserve();
    viewport->vp_index = vp_index;
    right = x + width;
    bottom = y + height;
    CLAMP_VALUE(x, 0, 304);
    CLAMP_VALUE(y, 0, 228);
    CLAMP_VALUE(right, 0, 304);
    CLAMP_VALUE(bottom, 0, 228);
    width = right - x;
    height = bottom - y;
    vp = &vp_list[vp_index];
    viewport->width = width;
    viewport->x = x;
    viewport->height = height;
    viewport->y = y;
    vp->vp.vscale[0] = width * 2;
    vp->vp.vscale[1] = height * 2;
    vp->vp.vscale[2] = G_MAXZ / 2;
    vp->vp.vscale[3] = 0;
    vp->vp.vtrans[2] = G_MAXZ / 2;
    vp->vp.vtrans[3] = 0;
    vp->vp.vtrans[0] = (x + width * 0.5f) * 4.0f;
    vp->vp.vtrans[1] = (y + height * 0.5f) * 4.0f;
    if (vp_index) {
    }
    osWritebackDCache(&vp_list[vp_index], 0x200);
}

// Gets a viewport's position and size on screen.
void viewport_getRect(Viewport *viewport, s32 *x, s32 *y, s32 *width, s32 *height) {
    *x = viewport->x;
    *y = viewport->y;
    *width = viewport->width;
    *height = viewport->height;
}

f32 viewport_getAspectRatio(Viewport *viewport);
// Gives a camera the viewport's aspect ratio.
void viewport_applyAspectRatio(Viewport *viewport, s32 arg1) {
    camera_setAspectRatio(arg1, viewport_getAspectRatio(viewport));
}

// Width / height of a viewport. WIDESCREEN: multiplied by widescreen_aspectMultiplier when the game's widescreen option is on.
f32 viewport_getAspectRatio(Viewport *viewport) {
    f32 aspect = (f32)viewport->width / (f32)viewport->height;

    if (widescreen_enabled) {
        aspect *= widescreen_aspectMultiplier;
    }
    return aspect;
}
