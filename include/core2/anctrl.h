#ifndef __CORE2_ANCTRL_H__
#define __CORE2_ANCTRL_H__

#include <ultra64.h>

#include "ba/assets.h"
#include "core2/animation.h"

typedef struct anctrl_s {
    f32 unk0;
    f32 subrange_start;
    f32 subrange_end;
    f32 duration;
    f32 unk10;
    f32 start;
    s16 index;
    u8 playback_type;
    u32 unk1B_7 : 1;
    u32 smooth_transition : 1;
    u32 unk1B_5 : 1;
    u32 unk1B_3 : 2;
    u32 unk1B_2 : 1;
    u32 pad1B_0 : 2;
    Animation animation; // 0x1C
} AnimCtrl;

void anctrl_setIndex(AnimCtrl *, AssetId);
void anctrl_reset(AnimCtrl *);
void anctrl_setSmoothTransition(AnimCtrl *, s32);
void anctrl_setDuration(AnimCtrl *, f32);
void anctrl_setSubrange(AnimCtrl *, f32, f32);
void anctrl_setPlaybackType(AnimCtrl *, s32);
Animation *anctrl_getAnimation(AnimCtrl *);
void anctrl_setAnimTimer(AnimCtrl *, f32);
int anctrl_isAt(AnimCtrl *, f32);
void anctrl_setStart(AnimCtrl *, f32);
f32 anctrl_getAnimTimer(AnimCtrl *);
void anctrl_start(AnimCtrl *);
s32 anctrl_getPlaybackType(AnimCtrl*);
s32 anctrl_isStopped(AnimCtrl *);
AssetId anctrl_getIndex(AnimCtrl *);

AnimCtrl *anctrl_new(s32);
//Update Anim
void anctrl_update(AnimCtrl*);
AnimCtrl *anctrl_defrag(AnimCtrl *);
void anctrl_setTransitionDuration(AnimCtrl *, f32);
void anctrl_setDirection(AnimCtrl *, s32);
s32 anctrl_isPlayingForward(AnimCtrl *);
void anctrl_setTimeSource(AnimCtrl *, s32);
void anctrl_updateAnimation(AnimCtrl*);
void anctrl_setTransitionMode(AnimCtrl*, s32);
s32 func_8008B4D4(AnimCtrl *);

#endif
