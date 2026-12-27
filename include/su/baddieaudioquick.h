#ifndef __SU_BADDIE_AUDIO_QUICK_H__
#define __SU_BADDIE_AUDIO_QUICK_H__

#include "common.h"

void _subaddieaudioquick_setListenerFilter(s32, s32);
u8 _subaddieaudioquick_newSoundSource(Actor*, f32*);
void _subaddieaudioquick_playSound(Actor*, f32[3], s32*);
s32 _subaddieaudioquick_playAtAnimTime(Actor*, f32*, u32*, f32);
s32 _subaddieaudioquick_playAtAnimTimes(Actor*, f32*, u32*, u32*);

#endif
