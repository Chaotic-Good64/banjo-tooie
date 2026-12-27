#ifndef __CORE2_1EDDC40_H__
#define __CORE2_1EDDC40_H__

#include "common.h"
#include "freelist.h"

void actor_initShadowData();
void actor_removeShadowData(Actor*);
void actor_clearShadow(Actor*);
void actor_updateShadowColor(Actor*);
s32 actor_updateGroundShadow(Actor*);
void actor_updateGroundContact(Actor*, s32, s32);
s32 actor_updateShadowFromFloor(Actor*);
s32 actor_findFloor(Actor*, f32*, f32, f32, f32*);
s32 actor_playFootstep(Actor*, s32);

#endif
