#ifndef __CORE2_1EE4020_H__
#define __CORE2_1EE4020_H__

#include "common.h"
#include "core2/1ED8C80.h"
#include "core2/1EDCA30.h"
#include "core2/1EDFED0.h"

void func_8010A730(s32, s32);
void actor_drawModel(s32 arg0, void *arg1);
void actor_drawModelIfVisible(Actor*, GraphicsBuffers*);
void actor_setDrawListBit(Actor*, s32);
void actor_setDrawListMask(Actor*, u32);
void func_8010A85C(Actor*, s32);

#endif
