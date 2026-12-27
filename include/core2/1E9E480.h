#ifndef __CORE2_1E9E480_H__
#define __CORE2_1E9E480_H__

#include "common.h"

s32 camera_projectPoint(s32, s32, s32, s32*);
void camera_unprojectPoint(s32, f32*, f32*);
void camera_scaleViewportPoint(s32, f32*, f32*);
void camera_setZoom(s32, f32);
f32 camera_getZoom(s32);
f32 camera_getZoomScale(s32);
void camera_setZoomScale(s32, f32);
void camera_startLetterbox(s32, s32);
void camera_stopLetterbox(s32, s32);
void camera_resetZoom();
void camera_setZoomDefaults(s32, f32, f32);
void camera_updateViewport(s32);
void camera_drawLetterbox(s32, GraphicsBuffers*);

#endif