#ifndef __CORE2_1EBCFC0_H__
#define __CORE2_1EBCFC0_H__

#include "common.h"
#include "core2/1EA3AA0.h"
#include "core2/1E80A70.h"
#include <ultra64.h>
#include <PR/gbi.h>
#include "core1/mlmtx.h"
#include "gfx.h"

void coords_setCameraDistance(f32);
void camera_getCoords(f32[3]);
void coords_setView(s32 arg0, s32 arg1);
void coords_setPositionComponents(f32, f32, f32);
void coords_setPitchYawRoll(f32, f32, f32);
void coords_update();
s32 coords_isSphereVisible(s32, f32);
void coords_resetCameraState(void);
void coords_setCamera(unkStruct800CA334*);
void coords_setProjectionTransform(MtxF*, f32[3], f32);
void coords_setProjection(GraphicsBuffers*);
void coords_resetProjection(void);
void coords_applyProjection(GraphicsBuffers*);

#endif