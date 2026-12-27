#ifndef __CORE2_1EDB4D0_H__
#define __CORE2_1EDB4D0_H__

#include "common.h"
#include "core2/anctrl.h"
#include "core2/1EB5980.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"

s32 actor_setStateAnimation(Actor*, u32);
void actor_setAnimDuration(Actor*, f32);
void actor_playAnimOnce(Actor*);
void func_80101DAC(Actor*, s32);
s32 actor_isAnimStopped(Actor*);
s32 actor_isAnimAt(Actor*, f32);
s32 actor_findReachedAnimTime(Actor*, f32*);
void actor_setAnimTimer(Actor*, f32);
f32 actor_getAnimTimer(Actor *);
s32 actor_isStateAnimDifferent(Actor*, u32);
void func_80101FDC(Actor*, u32);
f32 actor_getStateDuration(Actor *actor, s32 i);
void actor_setAnimSmoothTransition(Actor*, s32);
void actor_setAnimPaused(Actor*, s32);
s32 actor_getAnimIndex(Actor*);
s32 actor_isAnimTimerInRange(Actor*, f32, f32);
//Set actor state 
void func_80102424(Actor*, s32);
s32 actor_getBoneOverrides(ActorMarker*, u32);

// How an animation gets faster with the distance: duration = max(base + (distance - 100) * step, min).
typedef struct {
    f32 base;
    f32 step;
    f32 min;
} Struct_801026CC;
void actor_setAnimDurationByDistance(Actor*, Struct_801026CC, f32);
AnimCtrl* actor_getAnimCtrl(Actor*);

#endif
