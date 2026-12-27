#include "core2/1EC1380.h"

extern Gfx D_80123340[];
extern s16 D_80127750;
extern s16 D_80127752;

typedef struct {
    s16 x;
    s16 y;
    s16 width;
    s16 height;
} ScissorRect;

typedef struct {
    // Scissor of the frame as a whole.
    ScissorRect frame_scissor;
    // Current active scissor.
    ScissorRect active_scissor;
} ScissorState;

extern ScissorState D_8012D5D0;
extern u32 D_8012D5E0;

// get_depth_buffer
void* zbuffer_get();
// get_framebuffer? If so, why is it in core2 instead of core1 like from get_depth_buffer?
void* gcbound_getFramebuffer();


void gfx_setFrameScissorBounds(s32 x, s32 y, s32 width, s32 height);
void gfx_setGeometryMode(Gfx** gfx, u32 geometry_mode);

void gfx_setScissor(Gfx** gfx, s32 x, s32 y, s32 width, s32 height) {
    if ((x != D_8012D5D0.active_scissor.x) || (y != D_8012D5D0.active_scissor.y) || (width != D_8012D5D0.active_scissor.width) || (height != D_8012D5D0.active_scissor.height)) {
        gDPSetScissor((*gfx)++, G_SC_NON_INTERLACE, x, y, x + width, y + height);
        D_8012D5D0.active_scissor.x = x;
        D_8012D5D0.active_scissor.y = y;
        D_8012D5D0.active_scissor.width = width;
        D_8012D5D0.active_scissor.height = height;
    }
}

void gfx_setBackFaceCulling(Gfx** gfx) {
    gSPDisplayList((*gfx)++, OS_K0_TO_PHYSICAL(D_80123340));
    gfx_setGeometryMode(gfx, G_CULL_BACK);
}

void gfx_setDepthImage(Gfx** gfx) {
    void* depth_buffer = zbuffer_get();
    if (depth_buffer != NULL && func_800A8184() != 4) {
        gDPSetDepthImage((*gfx)++, OS_K0_TO_PHYSICAL(depth_buffer));
    }
}

void gfx_clearDepthBuffer(Gfx** gfx) {
    void* depth_buffer = zbuffer_get();
    if (depth_buffer != NULL && (func_800A8184() != 4 || map_isDrawEnabled() != 0)) {
        gDPSetColorImage((*gfx)++, G_IM_FMT_RGBA, G_IM_SIZ_16b, D_80127750, OS_K0_TO_PHYSICAL(depth_buffer));
        gfx_setScissor(gfx, 0, 0, D_80127750, D_80127752);
        gfx_clearDepthRect(gfx, 0, 0, D_80127750, D_80127752);
    }
}

void gfx_setColorImage(Gfx** gfx) {
    gDPSetColorImage((*gfx)++, G_IM_FMT_RGBA, G_IM_SIZ_16b, D_80127750, OS_K0_TO_PHYSICAL(gcbound_getFramebuffer()));
}

void gfx_clearColorBuffer(Gfx** gfx) {
    gfx_setScissor(gfx, 0, 0, D_80127750, D_80127752);
    gfx_clearRect(gfx, 0, 0, D_80127750, D_80127752);
}

// apply_frame_scissor_impl
void gfx_setFrameScissor(Gfx** gfx) {
    gfx_setScissor(gfx, D_8012D5D0.frame_scissor.x, D_8012D5D0.frame_scissor.y, D_8012D5D0.frame_scissor.width, D_8012D5D0.frame_scissor.height);
}

void gfx_drawDepthRect(Gfx** gfx, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    void* depth_buffer = zbuffer_get();
    if (depth_buffer != NULL) {
        gDPSetColorImage((*gfx)++, G_IM_FMT_RGBA, G_IM_SIZ_16b, D_80127750, OS_K0_TO_PHYSICAL(depth_buffer));
        gfx_clearDepthRect(gfx, arg1, arg2, arg3, arg4);
        gfx_setColorImage(gfx);
    }
}

void gfx_setupBuffers(Gfx** gfx) {
    gfx_setBackFaceCulling(gfx);
    gfx_setDepthImage(gfx);
    gfx_clearDepthBuffer(gfx);
    gfx_setColorImage(gfx);
    gfx_clearColorBuffer(gfx);
    gfx_setFrameScissor(gfx);
}

// apply_frame_scissor
void gfx_syncFrameScissor(Gfx** gfx) {
    gDPPipeSync((*gfx)++);
    gfx_setFrameScissor(gfx);
}

// end_frame_displaylist
void gfx_endFrameDisplayList(Gfx** gfx) {
    gDPFullSync((*gfx)++);
    gSPEndDisplayList((*gfx)++);
    gcbound_reset();
}

void gfx_endDisplayList(Gfx** gfx) {
    gfxTask_endDisplayList(gfx);
}

// reset_scissor
void gfx_resetScissor() {
    // Seems like a chained assignment for x and y from the codegen, but doesn't work as one.
    D_8012D5D0.active_scissor.width = D_8012D5D0.active_scissor.height = 0;
    D_8012D5D0.active_scissor.y = D_8012D5D0.active_scissor.height;
    D_8012D5D0.active_scissor.x = D_8012D5D0.active_scissor.height;
    gfx_setFrameScissorBounds(0, 0, D_80127750, D_80127752);
}

// set_frame_scissor
void gfx_setFrameScissorBounds(s32 x, s32 y, s32 width, s32 height) {
    D_8012D5D0.frame_scissor.x = x;
    D_8012D5D0.frame_scissor.y = y;
    D_8012D5D0.frame_scissor.width = width;
    D_8012D5D0.frame_scissor.height = height;
}

// get_active_scissor
void gfx_getScissor(s32* arg0) {
    arg0[0] = D_8012D5D0.active_scissor.x;
    arg0[1] = D_8012D5D0.active_scissor.y;
    arg0[2] = D_8012D5D0.active_scissor.width;
    arg0[3] = D_8012D5D0.active_scissor.height;
}

// backface_culling_dl
extern Gfx D_80123418[];
// frontface_culling_dl
extern Gfx D_80123428[];

// set_face_culling_mode
void gfx_setGeometryMode(Gfx** gfx, u32 geometry_mode) {
    D_8012D5E0 = geometry_mode;
    gSPSetGeometryMode((*gfx)++, geometry_mode);
    gSPSegment((*gfx)++, RSP_SEGMENT_FACE_CULLING, osVirtualToPhysical(geometry_mode == G_CULL_BACK ? D_80123418 : D_80123428));
}

// restore_face_culling_mode
void gfx_clearCullSegment(Gfx** gfx) {
    gSPDisplayList((*gfx)++, RSP_SEGMENT_FACE_CULLING << 24);
}
