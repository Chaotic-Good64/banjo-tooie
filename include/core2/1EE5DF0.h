#ifndef __CORE2_1EE5DF0_H__
#define __CORE2_1EE5DF0_H__

#include "common.h"
#include "core1/1E2B200.h"
#include "core2/1E691A0.h"
#include "core2/1EB2840.h"
#include "core2/1EB45C0.h"
#include "core2/1EBCFC0.h"
#include "core2/1EC8070.h"
#include "core2/1EC9740.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECB9F0.h"
#include "core2/1ECE0B0.h"
#include "core2/1EDC070.h"
#include "core2/1EE27C0.h"

s32 actor_isWithinActiveRegion(void *arg0);
s32 player_getDistanceSqFromActor(Actor*);
void player_pushOutOfActorBody(Actor*, f32*);
void player_setClimbParams(Actor*, f32*, f32);
s32 func_8010C9B0(f32 *pos, s32 range);
s32 player_isPointInTargetCylinder(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 player_isCachedWithinRange(f32 *pos, s32 range);
s32 player_isCachedInCylinder(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 player_isCachedWithinHorizontalRange(f32 *pos, s32 range);
f32 func_8010CD28(Actor *);
f32 player_getCharacterYawFromActor(Actor*, u32);
int player_isInActorViewAngle(Actor*, f32, f32);
s32 player_isHitSphereNearPoint(f32*, s32, s32);
void player_predictPosition(s32, f32*, f32);
void player_cacheActiveState();
s16 player_hasTarget(void);
s16 player_canCachedPlayerReadInput(void);
void player_getCachedCoords(f32*);
s32 player_getCachedTransformation();
s32 player_findCharacterNotInMask(s32);
s32 player_findCharacterInCone(f32*, f32*, f32, f32, s32);
s32 func_8010D5DC(s32, s32);
void func_8010D600(f32*);
void player_pushAllOutOfActorSphere(Actor*);

#endif
