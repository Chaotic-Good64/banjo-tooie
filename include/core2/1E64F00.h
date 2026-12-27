#ifndef __CORE2_1E64F00_H__
#define __CORE2_1E64F00_H__

#include "common.h"
#include "ba/anim.h"
#include "ba/key.h"
#include "core1/heap.h"
#include "core2/1E875C0.h"
#include "core2/1EAAD80.h"
#include "core2/1EAF950.h"
#include "core2/1EDFED0.h"
#include "freelist.h"
#include "memory.h"
#include "vector.h"

void anim_freeCache(void);
void anim_shrinkCache();
void anim_defragCache(void);
f32 anim_getTimer(Animation *);

#include "core2/animation.h"

s16 anim_newCacheEntry(void);
s32 anim_isTransformCached(s16);
void anim_freeTransform(s16);
s32 anim_newTransform(s16, s32 *);
void animMtxList_poseById(s16, s32, s32);
void boneTransformList_freeHandle(s16);
s32 boneTransformList_getFromHandle(s16);
s16 boneTransformList_newHandle(void);
void boneTransformList_blend(s32, s32, s32, f32);
void animation_applyPose(void *, f32, s32, s32);
AnimCacheEntry *anim_addCacheEntry(s32 *);
void anim_clearCacheEntries(AnimCacheEntry *, AnimCacheEntry *);
void anim_updateFrame(Animation *);
void anim_setTransform(Animation *);
s32 anim_isCurrentTransformInUse(Animation *);
s32 anim_isTransitionReady(Animation *);
s32 anim_getOtherTransform(Animation *);
s32 anim_getTransitionTransform(Animation *);

void anim_updateTransform(Animation *, s32);
s32 __anim_transformInUse(Animation *, s32);
s32 anim_getTransform(Animation *, s32);
s32 anim_getCurrentTransform(Animation *);
void anim_applyTransitionPose(Animation *);
void anim_updateTransition(Animation *);
void anim_setIndex(Animation *, s32);
void anim_setTimer(Animation *, f32);
void anim_setCallback(Animation *, AnimationCallback);
void anim_setTransitionProgress(Animation *, f32);
s32 anim_getSize(void);
s16 anim_getIndex(Animation *);
void anim_update(Animation *);
void anim_release(Animation *);
void anim_setPlaybackSpeed(Animation *, s32);
s32 func_8008C27C(Animation *);
f32 anim_getTransitionProgress(Animation *);
void anim_enableSmoothTransition(Animation *, s32);
void anim_new(Animation *, s32);


#endif
