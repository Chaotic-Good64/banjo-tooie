#include "common.h"
#include "core1/heap.h"

// A job for the graphics chip (RCP), queued in a ring of 20.
typedef struct {
    s32 type;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} GfxTask; // size 0x18

// The three per-frame graphics buffers handed out each frame.
typedef struct {
    void *gfx;
    void *mtx;
    void *vtx;
} GfxBuffers;

extern s32 zbuffer;
extern void *zbuffer_rawAlloc;
extern void *gfxBuffers_gfx[2]; // display list buffers (one per frame, double-buffered)
extern void *gfxBuffers_mtx[2];
extern void *gfxBuffers_vtx[2];
extern void *gfxBuffers_gfxLarge[2]; // optional larger replacements for gfxBuffers_gfx
extern void *gfxBuffers_mtxLarge[2]; // optional larger replacements for gfxBuffers_mtx
extern GfxTask gfxTask_ring[20];
extern s16 gfxTask_nextIndex;
extern OSMesgQueue gfxTask_queueLock;
extern s16 gfxBuffers_frame;
extern OSMesg D_8007BEF8[1];

void gfxTask_lockQueue(void);
void gfxTask_unlockQueue(void);
void func_8001A570(void);
void gfxBuffers_freeLarge(void);
void gcbound_reset(void);
s32 game_isMultiplayer(void);
void gfxTask_initScheduler(void);
void framebuffer_show(s32);

void func_8001A010(void) {
}

// Allocates memory whose address is a multiple of 64 bytes (the raw block is kept in zbuffer_rawAlloc).
s32 heap_allocAligned64(s32 size) {
    s32 addr;

    addr = (s32)(zbuffer_rawAlloc = heap_alloc(size + 0x40));
    while (addr % 64) {
        addr += 2;
    }
    return addr;
}


// Allocates the z-buffer (depth buffer): one 16-bit depth value per screen pixel (304x228).
void zbuffer_alloc(void) {
    zbuffer = heap_allocAligned64(0x21D80);
}

// The z-buffer.
s32 zbuffer_get()
{
    return zbuffer;
}

// Size of the z-buffer in bytes (304 x 228 x 2).
s32 zbuffer_getSizeBytes(void) {
    return 0x21D80;
}

// Depth value of screen pixel (x, y). Useful for "is this point hidden behind something?" checks.
u16 zbuffer_getDepthAt(s32 x, s32 y) {
    return ((u16 *)zbuffer)[y * 304 + x];
}


// Takes the lock on the graphics-task ring.
void gfxTask_lockQueue(void) {
    osRecvMesg(&gfxTask_queueLock, NULL, 1);
}

// Releases the lock on the graphics-task ring.
void gfxTask_unlockQueue(void) {
    osSendMesg(&gfxTask_queueLock, NULL, 1);
}

void gfxBuffers_submitAudioTask(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    GfxTask *task;

    gfxTask_lockQueue();
    task = &gfxTask_ring[gfxTask_nextIndex];
    gfxTask_nextIndex = (gfxTask_nextIndex + 1) % ARRLEN(gfxTask_ring);
    gfxTask_unlockQueue();
    task->type = 0;
    task->unk8 = arg0;
    task->unkC = arg1;
    task->unk10 = arg2;
    task->unk14 = arg3;
    gfxTask_sendMessage(task);
}

void gfxBuffers_submitTask(s32 arg0, s32 arg1, s32 arg2) {
    GfxTask *task;

    gfxTask_lockQueue();
    task = &gfxTask_ring[gfxTask_nextIndex];
    gfxTask_nextIndex = (gfxTask_nextIndex + 1) % ARRLEN(gfxTask_ring);
    gfxTask_unlockQueue();
    task->type = 1;
    task->unk4 = arg2;
    task->unk8 = arg0;
    task->unkC = arg1;
    gfxTask_sendMessage(task);
}

void func_8001A270(s32 arg0, s32 arg1) {
    gfxBuffers_submitTask(arg0, arg1, 0x40000000);
}

void gfxBuffers_notifyTaskComplete()
{
    framebuffer_notifyTaskComplete();
}

void gfxBuffers_sync()
{
    gfxTask_sendMessage(0x3);
}

// Sets up the graphics-task ring and its lock.
void gfxTask_init(void) {
    gfxTask_nextIndex = 0;
    osCreateMesgQueue(&gfxTask_queueLock, D_8007BEF8, ARRLEN(D_8007BEF8));
    osSendMesg(&gfxTask_queueLock, NULL, OS_MESG_BLOCK);
    gfxTask_initScheduler();
}

// Frees the per-frame graphics buffers.
void gfxBuffers_free(void) {
    if (gfxBuffers_gfx[0] != NULL) {
        heap_free(gfxBuffers_gfx[0]);
        heap_free(gfxBuffers_gfx[1]);
        heap_free(gfxBuffers_mtx[0]);
        heap_free(gfxBuffers_mtx[1]);
        heap_free(gfxBuffers_vtx[0]);
        heap_free(gfxBuffers_vtx[1]);
        gfxBuffers_gfx[0] = NULL;
    }
    gfxBuffers_freeLarge();
}

// Allocates two sets of per-frame graphics buffers: display list (0x76C0), matrices (0x12C00) and vertices (0x1AE0).
void gfxBuffers_alloc(void) {
    if (gfxBuffers_gfx[0] == NULL) {
        gfxBuffers_gfx[0] = heap_alloc(0x76C0);
        gfxBuffers_gfx[1] = heap_alloc(0x76C0);
        gfxBuffers_mtx[0] = heap_alloc(0x12C00);
        gfxBuffers_mtx[1] = heap_alloc(0x12C00);
        gfxBuffers_vtx[0] = heap_alloc(0x1AE0);
        gfxBuffers_vtx[1] = heap_alloc(0x1AE0);
        func_8001A570();
    }
    gfxBuffers_frame = 0;
    gcbound_reset();
}

void gfxBuffers_showFramebuffer(s32 arg0) {
    GfxTask *task;

    gfxTask_lockQueue();
    framebuffer_show(arg0);
    task = &gfxTask_ring[gfxTask_nextIndex];
    gfxTask_nextIndex = (gfxTask_nextIndex + 1) % ARRLEN(gfxTask_ring);
    gfxTask_unlockQueue();
    task->type = 7;
    gfxTask_sendMessage(task);
}

// Switches to the other buffer set and returns its display list, matrix and vertex buffers. The larger buffers are used when allocated.
void gfxBuffers_flip(GfxBuffers *buffers) {
    gfxBuffers_frame = 1 - gfxBuffers_frame;
    if (gfxBuffers_gfxLarge[0] != NULL) {
        buffers->gfx = gfxBuffers_gfxLarge[gfxBuffers_frame];
    } else {
        buffers->gfx = gfxBuffers_gfx[gfxBuffers_frame];
    }
    if (gfxBuffers_mtxLarge[0] != NULL) {
        buffers->mtx = gfxBuffers_mtxLarge[gfxBuffers_frame];
    } else {
        buffers->mtx = gfxBuffers_mtx[gfxBuffers_frame];
    }
    buffers->vtx = gfxBuffers_vtx[gfxBuffers_frame];
}

void func_8001A570(void) {
}

// Allocates larger display-list and matrix buffers for multiplayer, sized by `count`.
void gfxBuffers_allocLarge(s32 count) {
    void *gfx0;
    void *gfx1;
    void *mtx0;
    void *mtx1;
    s32 numGfx;
    s32 numMtx;

    if (game_isMultiplayer()) {
        if (count != 0) {
            numGfx = count * 3584;
            numMtx = count * 475;
        } else {
            numGfx = 5000;
            numMtx = 0;
        }
        if (numGfx != 0) {
            gfx0 = heap_alloc(numGfx * sizeof(Gfx));
            gfx1 = heap_alloc(numGfx * sizeof(Gfx));
            gfxBuffers_gfxLarge[0] = gfx0;
            gfxBuffers_gfxLarge[1] = gfx1;
        }
        if (numMtx != 0) {
            mtx0 = heap_alloc(numMtx * sizeof(Mtx));
            mtx1 = heap_alloc(numMtx * sizeof(Mtx));
            gfxBuffers_mtxLarge[0] = mtx0;
            gfxBuffers_mtxLarge[1] = mtx1;
        }
    }
}

// Frees the optional larger display-list/matrix buffers.
void gfxBuffers_freeLarge(void) {
    s32 pad;
    void *mtx = gfxBuffers_mtxLarge[0];

    if (gfxBuffers_gfxLarge[0] != NULL) {
        heap_free(gfxBuffers_gfxLarge[0]);
        heap_free(gfxBuffers_gfxLarge[1]);
        gfxBuffers_gfxLarge[0] = NULL;
    }
    if (mtx != NULL) {
        heap_free(gfxBuffers_mtxLarge[0]);
        heap_free(gfxBuffers_mtxLarge[1]);
        gfxBuffers_mtxLarge[0] = NULL;
    }
}
