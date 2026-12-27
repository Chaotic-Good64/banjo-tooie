#ifndef __CORE1_1E31B40_H__
#define __CORE1_1E31B40_H__

#include "common.h"
#include "gfx.h"

void zbuffer_alloc();
void func_8001A270(Gfx*, Gfx*);
void gfxBuffers_sync(void);
void gfxTask_init();
void gfxBuffers_alloc();
void gfxBuffers_flip(GraphicsBuffers*);
void func_8001A570();
void gfxBuffers_allocLarge(s32);
void gfxBuffers_freeLarge();



#endif
