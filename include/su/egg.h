#ifndef __SU_EGG_H__
#define __SU_EGG_H__

#include "common.h"
void* _suegg_getActorData();
void _suegg_setAnimationSpeed(Actor*, f32);
void _suegg_free(Actor*);
void _suegg_destroy(Actor*);
void _suegg_removeActor(Actor*, s32);
void _suegg_init();
s32 _suegg_updateCollisionWithHits(Actor*);
s32 _suegg_updateCollision(Actor*, s32);
Actor* _suegg_spawn(s32, s32, s32);
s32 _suegg_isNearPlayerAbove(Actor*);
s32 _suegg_isFuseExpired(Actor*);
s32 _suegg_isEggTimedOut(Actor*);
void _suegg_update(Actor*);
void* _suegg_eventHandler(Actor*, s32, s32);

void _suegg_getPosition(Actor*, s32*);
void _suegg_createLight(Actor*, s32*);
void _suegg_playSound(Actor*);

#endif
