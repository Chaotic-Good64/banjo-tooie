#include "core2/1E64F00.h"

static struct {
    AnimCacheEntry *begin;
    AnimCacheEntry *end;
} D_80126CC0;

void anim_initCache(void) {
    D_80126CC0.begin = heap_alloc(10 * sizeof(AnimCacheEntry));
    D_80126CC0.end = D_80126CC0.begin + 10;
    anim_clearCacheEntries(D_80126CC0.begin, D_80126CC0.end);
}

void anim_freeCache(void) {
    AnimCacheEntry *i;

    for (i = D_80126CC0.begin; i < D_80126CC0.end; i++) {
        if (i->unk4) {
            if (i->unk0) {
                boneTransformList_freeHandle(i->unk0);
                i->unk0 = 0;
            }
            i->unk4 = 0;
        }
    }
    heap_free(D_80126CC0.begin);
    D_80126CC0.end = NULL;
    D_80126CC0.begin = NULL;
}

void anim_freeStaleTransforms(void) {
    AnimCacheEntry *i;

    for (i = D_80126CC0.begin; i < D_80126CC0.end; i++) {
        if (i->unk4 && i->unk0 && i->unk2 < 0x3B) {
            boneTransformList_freeHandle(i->unk0);
            i->unk0 = 0;
        }
    }
}

void anim_shrinkCache(void) {
    AnimCacheEntry *i;
    s32 cnt = 0;

    for (i = D_80126CC0.begin; i < D_80126CC0.end; i++) {
        if (i->unk4) {
            i->unk2 = 0;
            boneTransformList_freeHandle(i->unk0);
            i->unk0 = 0;
            cnt = (i - D_80126CC0.begin) + 1;
        }
    }
    if (cnt < 10) {
        cnt = 10;
    }
    D_80126CC0.begin = heap_realloc(D_80126CC0.begin, cnt * sizeof(AnimCacheEntry));
    D_80126CC0.end = D_80126CC0.begin + cnt;
}

void anim_updateCache(void) {
    AnimCacheEntry *i;

    for (i = D_80126CC0.begin; i < D_80126CC0.end; i++) {
        if (!i->unk4) {
            continue;
        }
        if (i->unk0) {
            i->unk2--;
            if (i->unk2 <= 0) {
                boneTransformList_freeHandle(i->unk0);
                i->unk0 = 0;
            }
        }
    }
}

s16 anim_newCacheEntry(void) {
    s32 index;
    AnimCacheEntry *e = anim_addCacheEntry(&index);

    e->unk2 = 0;
    e->unk0 = 0;
    return index;
}

s32 anim_isTransformCached(s16 index) {
    AnimCacheEntry *e = &D_80126CC0.begin[index - 1];

    return (e->unk0) ? TRUE : FALSE;
}

void anim_freeTransform(s16 index) {
    AnimCacheEntry *e = &D_80126CC0.begin[index - 1];

    if (e->unk0) {
        boneTransformList_freeHandle(e->unk0);
        e->unk0 = 0;
    }
    e->unk2 = e->unk4 = 0;
}

s32 anim_newTransform(s16 index, s32 *arg1) {
    AnimCacheEntry *e = &D_80126CC0.begin[index - 1];

    e->unk2 = 0x3C;
    if (e->unk0) {
        *arg1 = boneTransformList_getFromHandle(e->unk0);
        return FALSE;
    }
    e->unk0 = boneTransformList_newHandle();
    *arg1 = boneTransformList_getFromHandle(e->unk0);
    return TRUE;
}

void anim_defragCache(void) {
    s32 cnt = D_80126CC0.end - D_80126CC0.begin;

    D_80126CC0.begin = defrag(D_80126CC0.begin);
    D_80126CC0.end = D_80126CC0.begin + cnt;
}

AnimCacheEntry *anim_addCacheEntry(s32 *index)
{
  AnimCacheEntry *i;
  s32 cnt;
  u32 old_cnt;
  s32 size;
  for (i = D_80126CC0.begin; i < D_80126CC0.end; i++)
  {
    if (!i->unk4)
    {
      break;
    }
  }

  if (i == D_80126CC0.end)
  {
    cnt = D_80126CC0.end - D_80126CC0.begin;
    old_cnt = cnt;
    size = old_cnt * 6;
 if (1) { }
    old_cnt = old_cnt;
    D_80126CC0.begin = heap_realloc(D_80126CC0.begin, (size + (10 * (sizeof(AnimCacheEntry)))) ^ 0);
    D_80126CC0.end = (D_80126CC0.begin + old_cnt) + 10;
    i = (AnimCacheEntry *) (((u8 *) D_80126CC0.begin) + (old_cnt = size));
    anim_clearCacheEntries(i, D_80126CC0.end);
  }
  i->unk4 = 1;
  *index = (i - D_80126CC0.begin) + 1;
  return i;
}

void anim_clearCacheEntries(AnimCacheEntry *begin, AnimCacheEntry *end);

void anim_clearCacheEntries(AnimCacheEntry *begin, AnimCacheEntry *end) {
    AnimCacheEntry *i;

    for (i = begin; i < end; i++) {
        i->unk0 = 0;
        i->unk2 = i->unk4 = 0;
    }
}

void anim_updateTransform(Animation *this, s32 arg1) {
    s32 sp1C;

    if (!anim_newTransform(this->unkA[arg1], &sp1C)) {
        boneTransformList_reset(sp1C);
    }
}

void anim_updateFrame(Animation *this) {
    anim_updateTransform(this, this->unk8);
}

void anim_setTransform(Animation *arg0)
{
    anim_updateTransform(arg0,0x2);
}

s32 __anim_transformInUse(Animation *this, s32 arg1) {
    return anim_isTransformCached(this->unkA[arg1]);
}

s32 anim_isCurrentTransformInUse(Animation *this) {
    return __anim_transformInUse(this, this->unk8);
}

s32 anim_isTransitionReady(Animation *this) {
    return __anim_transformInUse(this, this->unk8 ? 0 : 1);
}

s32 anim_getTransform(Animation *this, s32 arg1) {
    s32 sp1C;

    anim_newTransform(this->unkA[arg1], &sp1C);
    return sp1C;
}

s32 anim_getCurrentTransform(Animation *this) {
    return anim_getTransform(this, this->unk8);
}

s32 anim_getOtherTransform(Animation *this) {
    return anim_getTransform(this, this->unk8 ? 0 : 1);
}

s32 anim_getTransitionTransform(Animation *arg0)
{
    return anim_getTransform(arg0,0x2);
}

void anim_applyTransitionPose(Animation *this) {
    if (this->unk1B == 1 && anim_isCurrentTransformInUse(this)) {
        this->unk8 = this->unk8 ? 0 : 1;
    }
    this->unk1B = 0;
    if (this->unk14 < 1.0f && anim_isTransitionReady(this)) {
        animation_applyPose(asset_load(this->index), this->timer, this->unk1E, anim_getCurrentTransform(this));
        boneTransformList_blend(anim_getCurrentTransform(this), anim_getOtherTransform(this), anim_getCurrentTransform(this), this->unk14);
    } else {
        animation_applyPose(asset_load(this->index), this->timer, this->unk1E, anim_getCurrentTransform(this));
    }
}

void anim_updateTransition(Animation *this) {
    if (this->unk1B == 1 && !this->unk1D) {
        if (anim_isCurrentTransformInUse(this)) {
            this->unk8 = this->unk8 ? 0 : 1;
            anim_setTransform(this);
        }
    } else if (this->unk1B == 2) {
        anim_updateFrame(this);
    }
    this->unk1B = 0;
    if ((this->unk14 < 1.0f || this->unk1A) && anim_isTransitionReady(this) && !this->unk1D) {
        this->unk1A = 0;
        animation_applyPose(asset_load(this->index), this->timer, this->unk1E, anim_getTransitionTransform(this));
        boneTransformList_blend(anim_getCurrentTransform(this), anim_getOtherTransform(this), anim_getTransitionTransform(this), this->unk14);
    } else {
        animation_applyPose(asset_load(this->index), this->timer, this->unk1E, anim_getCurrentTransform(this));
        if (this->unk1D && this->index) {
            this->unk1D = 0;
        }
    }
}

void anim_update(Animation *this) {
    if (this->unk1C == 1) {
        anim_updateTransition(this);
    } else {
        anim_applyTransitionPose(this);
    }
    if (this->unk0 != NULL) {
        this->unk0(anim_getCurrentTransform(this), this->unk4);
    }
}

void anim_startTransition(Animation *this) {
    this->unk1B = 1;
}

s32 anim_getSize(void)
{
	return 0x20;
}

s16 anim_getIndex(Animation *this) {
    return this->index;
}

f32 anim_getTimer(Animation *this) {
    return this->timer;
}

f32 anim_getTransitionProgress(Animation *this) {
    return this->unk14;
}

void anim_release(Animation *this) {
    anim_freeTransform(this->unkA[0]);
    anim_freeTransform(this->unkA[1]);
    if (this->unk1C == 1) {
        anim_freeTransform(this->unkA[2]);
    }
}

void anim_new(Animation *this, s32 arg1) {
    this->unk1C = arg1;
    anim_setIndex(this, 0);
    anim_setTimer(this, 0.0f);
    anim_setTransitionProgress(this, 1.0f);
    anim_setCallback(this, NULL);
    this->unk1B = 0;
    this->unk1D = 1;
    this->unk1A = 0;
    this->unk8 = 0;
    this->unkA[0] = anim_newCacheEntry();
    this->unkA[1] = anim_newCacheEntry();
    if (this->unk1C == 1) {
        this->unkA[2] = anim_newCacheEntry();
    }
}

void anim_setIndex(Animation *this, s32 index) {
    this->index = index;
}

void anim_setTimer(Animation *this, f32 timer) {
    this->timer = timer;
}

void anim_setTransitionMode(Animation *this, s32 arg1) {
    this->unk1E = arg1;
}

void anim_setCallback(Animation *this, AnimationCallback arg1) {
    this->unk0 = arg1;
}

void anim_setPlaybackSpeed(Animation *this, s32 arg1) {
    this->unk4 = arg1;
}

void anim_setTransitionProgress(Animation *this, f32 arg1) {
    this->unk14 = arg1;
}

void anim_enableSmoothTransition(Animation *this, s32 arg1) {
    this->unk1A = 1;
}

void anim_buildModelMatrices(s16 arg0, s32 arg1, Animation *arg2) {
    animMtxList_buildById(arg0, arg1, anim_getCurrentTransform(arg2));
}

void anim_poseModelMatrices(s16 arg0, s32 arg1, Animation *arg2) {
    animMtxList_poseById(arg0, arg1, anim_getCurrentTransform(arg2));
}

void anim_stopTransition(Animation *this) {
    this->unk1B = 2;
}

s32 func_8008C27C(Animation *this) {
    return anim_getCurrentTransform(this);
}
