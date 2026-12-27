#ifndef __CORE2_1EDAEA0_H__
#define __CORE2_1EDAEA0_H__

#include "common.h"
#include "core2/1EDA900.h"
#include "core2/1EDCA30.h"

void func_801015C8(void);
s32 actor_preDraw(Actor*);
s32 actor_sendOnscreenEvent(Actor*);
void *actor_drawModelWithCallback(Actor* arg0, s32(*arg1)(Actor*));
void func_80101870(Actor* arg0, GraphicsBuffers* arg1);
void actor_drawWithOnscreenEvent(Actor *arg0, s32 arg1);
f32* actor_getScaledDrawOffset(Actor*);
void actor_setRenderSettings(Actor*);
#endif
