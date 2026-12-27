#ifndef __CORE2_1EC1380_H__
#define __CORE2_1EC1380_H__

#include "common.h"
#include "gfx.h"
#include "core2/1E80A70.h"

void gfx_setupBuffers(Gfx**);
void gfx_syncFrameScissor(Gfx**);
void gfx_endFrameDisplayList(Gfx**);
void gfx_resetScissor();
void gfx_setFrameScissorBounds(s32, s32, s32, s32);

#endif
