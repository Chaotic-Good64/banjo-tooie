#ifndef __SU_MUMBO_FX_H__
#define __SU_MUMBO_FX_H__

#include "common.h"

void _sumumbofx_init(Actor*, s32, s32, s16);
void _sumumbofx_free(Actor*, s32);
void _sumumbofx_initParticles(void*);
s32 _sumumbofx_updateParticleProgress(void*, s32);
void _sumumbofx_updateYawParticles(void*, f32, f32, s32, s32, f32[3], f32[3], f32[3]);
void _sumumbofx_updatePitchYawParticles(void*, f32, s32, s32, f32[3], f32[3], f32[3]);
void _sumumbofx_drawParticles(void*, GraphicsBuffers*);
s32 _sumumbofx_getParticleAlpha(void*);
void _sumumbofx_updateFade(void*);
void _sumumbofx_startFadeOut(void*, f32);
void _sumumbofx_startParticleAnimation(void*, f32);
void _sumumbofx_startFadeIn(void*, f32);
f32 _sumumbofx_getSize(void*);
void _sumumbofx_setParticleScale(void*, f32);

#endif
