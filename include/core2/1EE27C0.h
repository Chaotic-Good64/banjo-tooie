#ifndef __CORE2_1EE27C0_H__
#define __CORE2_1EE27C0_H__

#include "common.h"
#include "core2/1EA0210.h"
#include "core2/1EB5980.h"
#include "core2/1EC4CC0.h"
#include "core2/1ECE0B0.h"
#include "core2/1EDA900.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDCA30.h"
#include "core2/1EDFED0.h"

void* func_80108ED0(void);
void* func_80108EDC(void);
void* func_80108EE8(void);
void actor_spawnHitParticles(f32*, f32);
s32 actor_hasFlags(Actor*, s32);
void actor_setFlags(Actor*, s32);
void actor_clearFlags(Actor*, s32);
void actor_addFlags(Actor*, s32);
void actor_sendTouchedEvent(ActorMarker*, s32);
void func_80109F40(ActorMarker*, s32);
void func_80109F68(ActorMarker*, s32);
void func_80109F90(ActorMarker*, s32);
void func_80109FB8(ActorMarker*, ActorMarker*);
void actor_setMarkerCollisionFlag(Actor*, s32);
void actor_setCollisionScale(Actor*, f32);
f32 actor_getCollisionScale(Actor*);
//Disable Actor Collision
s32 actor_disableCollision(Actor*);
//Enable Actor Collision
s32 actor_enableCollision(Actor*);
//Set Actor Collision
s32 actor_setCollision(Actor*, s32);
//Get Actor Collision State
u32 actor_getCollision(Actor*);
void actor_disableMarkerCollision(Actor*);
void actor_enableMarkerCollision(Actor*);
u32 actor_setMarkerCollision(Actor*, s32);
u32 actor_hasMarkerCollision(Actor*);
s32 actor_hasLineOfSightToPlayer(Actor*, s32);
#endif
