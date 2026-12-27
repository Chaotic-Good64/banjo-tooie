#ifndef __CORE2_1E82660_H__
#define __CORE2_1E82660_H__

#include "common.h"
#include "core1/1E2C940.h"
#include "core2/1E80A70.h"
#include "core2/1EA3AA0.h"
#include "core2/1EBCFC0.h"
#include "core2/1EC8070.h"
#include "core2/1ECE0B0.h"
#include "core2/1EE92B0.h"
#include "gc/sectionDll.h"
#include "gc/statusDll.h"

s32 gcbound_init(s32, s32);
void gcbound_draw(GraphicsBuffers*, s32);
void gcbound_free();
s32 gcbound_addViewport(void);
s32 gcbound_addCharacter(s32, s32, s32);
void gcbound_selectViewport(s32);
void gcbound_removeCharacter(s32);
void gcbound_setCameraEnabled(s32, s32);
void gcbound_updateClipPlanes(void);
s32 gcbound_getCamera(s32);
f32* gcbound_getCameraPosition(s32);
s32 gcbound_getViewport(s32);
s32 gcbound_isCameraSelected(s32);
s32 gcbound_getViewportCount();
void gcbound_defrag(void);
void gcbound_setFramebuffer(s32, s32, s32);

#endif // __CORE2_1E82660_H__