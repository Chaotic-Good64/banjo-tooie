#ifndef __CORE2_1EBB4F0_H__
#define __CORE2_1EBB4F0_H__

#include "common.h"
#include "core1/mlmtx.h"
#include "core2/1E80A70.h"
#include "core2/1E88E90.h"
#include "core2/1EAF950.h"
#include "core2/1EBCFC0.h"
#include "core2/1EC8070.h"
#include "core2/1ECBCC0.h"
#include "AssetStructs.h"

void draw_resetRenderState(GraphicsBuffers*, s32);
void draw_setAlphaCompare(s32);
void draw_setAspectCorrectionEnabled(s32);
void draw_setPrimitiveColor(s32, s32, s32);
void draw_setScale(f32);
void draw_setScaleXY(f32, f32);
void draw_setImageSize(s32, s32);
void draw_setAlpha(s32);
//Control the drawing mode :0 = In Front, 1 is CLipping, 2 is also clipping, 3 is clipping and with alpha pixels omitted
void draw_setRenderMode(u32);
//Ready an image to be drawn
void draw_setImageRenderState(GraphicsBuffers*, ImageStruct*);
//Draw the image in 3d space billboarded to the player
s32 draw_drawImageAtPosition(GraphicsBuffers*, s32, s32, f32 pos[3], f32 size[3], s32);
void draw_finishImage(GraphicsBuffers*);
f32 draw_getScale();
void draw_drawImage2D(GraphicsBuffers*, ImageStruct*, s32, s32*);
void draw_2D_Image(GraphicsBuffers*, ImageStruct*, s32, s32*);

#endif
