#ifndef __CORE2_1EB5E70_H__
#define __CORE2_1EB5E70_H__

#include "common.h"
#include "gfx.h"
#include "AssetStructs.h"
#include "core1/mlmtx.h"
#include "core2/1E6B900.h"
#include "core2/1E80A70.h"
#include "core2/1EAF950.h"
#include "core2/1EB52C0.h"
#include "core2/1EB57A0.h"
#include "core2/1EB5E70.h"
#include "core2/1EBCFC0.h"
#include "core2/1EC8070.h"
#include "core2/1ECB9F0.h"

void* modelRender_drawModel(f32 position[3], f32 arg1[3], f32 scale, f32 arg3[3], s32 arg4);
void* modelRender_drawModelToBuffer(GraphicsBuffers*, f32[3], f32[3], f32, f32*, ModelBin*);
void modelRender_free(void);
void modelRender_clearAppendageVisibility();
//graphics_setModelAlpha
void modelRender_setEnvAlpha(s32 a0);
void func_800DF41C(s32);
f32 modelRender_swapMaxDrawDistance(f32);
void modelRender_setVisibilityCheck(s32);
void modelRender_setDrawDistanceScale(f32);
void modelRender_setPreDrawCallback(s32(*)(Actor*), Actor*);
void modelRender_setExtraRotation(f32[3]);
void modelRender_setAxisScale(f32, f32, f32);
void modelRender_setEnvColorAndAlpha(s32, s32, s32, s32);
void modelRender_setAlpha(s32, s32);
void modelRender_setAnimMtxList(s32);
void modelRender_setRefPoints(void*);
void modelRender_setAppendageVisibility(s32, s32);
void modelRender_setSecondaryModel(s32, f32, f32);
//graphics_setModelDrawLayer
void func_800DF830(s32);
void modelRender_defrag(void);
s32 modelRender_drawOnScreen(GraphicsBuffers*, f32*, f32, f32, f32*, s32, s32);

#endif // __CORE2_1EB5E60_H__