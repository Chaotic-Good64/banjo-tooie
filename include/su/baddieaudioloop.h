#ifndef __SU_BADDIE_AUDIO_LOOP_H__
#define __SU_BADDIE_AUDIO_LOOP_H__

#include "common.h"

void _subaddieaudioloop_setPitch(Actor*, f32);
void _subaddieaudioloop_freeActorSource(Actor*);
s8 _subaddieaudioloop_freeSource(u8);
s32 _subaddieaudioloop_update(Actor*, f32*, u32, u32*);
void _subaddieaudioloop_updateNear(Actor*, s32, s32, s32, s32*);
u8 _subaddieaudioloop_setActiveInRange(u8, f32*, s32, s32, s32*, s32);
u8 _subaddieaudioloop_setActive(u8, f32*, s32, s32*, s32);
f32 _subaddieaudioloop_updateRepeating(Actor*, f32*, s32, f32);

#endif
