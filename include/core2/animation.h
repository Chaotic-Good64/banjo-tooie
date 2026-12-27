#ifndef __CORE2_ANIMATION_H__
#define __CORE2_ANIMATION_H__

#include <ultra64.h>

typedef struct anim_cache_entry_s {
    s16 unk0;   // handle from boneTransformList_newHandle, 0 = not loaded
    s16 unk2;   // lifetime in frames (reset to 0x3C on use)
    s16 unk4;   // in use
} AnimCacheEntry;

typedef void (*AnimationCallback)(s32, s32);

typedef struct animation_s {
    AnimationCallback unk0; // called with the current buffer's value and unk4
    s32 unk4;
    u8 unk8;      // which unkA slot is active
    // u8 pad9;
    s16 unkA[3];  // handles from anim_newCacheEntry
    f32 timer;
    f32 unk14;
    s16 index;    // animation asset id
    u8 unk1A;
    u8 unk1B;
    u8 unk1C;     // 1 = uses three slots
    u8 unk1D;
    u8 unk1E;
    // u8 pad1F;
} Animation; // size 0x20 (see anim_getSize)

#endif
