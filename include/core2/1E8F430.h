#ifndef __CORE2_1E8F430_H__
#define __CORE2_1E8F430_H__

#include "common.h"
#include "core2/1E8A640.h"
#include "core2/1E8EFC0.h"
#include "core2/1E91790.h"
#include "core2/1EAC810.h"
#include "core2/1EAF950.h"
#include "core2/1EB5980.h"
#include "core2/1EBB4F0.h"
#include "core2/1EC0300.h"
#include "fx/leaves.h"
#include "fx/rain.h"
#include "vector.h"

void dustEmitter_freeAll();
void dustEmitter_init();
void graphics_freeWeatherEmitters();
void graphics_initWeatherEmitters();
void func_800B5DF4();
void graphics_defragSimpleText(void);
s32 graphics_getWeatherEmitter(s32);
void graphics_drawText(GraphicsBuffers*);
void graphics_setSimpleTextKern(s32);
void graphics_setSimpleTextScale(f32);
void graphics_drawWeather();

#endif // __CORE2_1E8F430_H__
