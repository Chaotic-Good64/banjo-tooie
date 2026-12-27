#ifndef __CH_EXPLODER_H__
#define __CH_EXPLODER_H__

#include "common.h"

void _chexploder_queueAtPosition(void*, void*, u32);
void _chexploder_queueAtMarkerPosition(Actor*, s16*, s32);
void _chexploder_queueModelAtPosition(Actor*, s32, f32*, f32, f32, s32);
void _chexploder_setVelocityRange(Actor*, f32, f32);
void _chexploder_setVerticalVelocityRange(Actor*, f32, f32);
void _chexploder_setAppendageVisibility(Actor*, s32, s32);
void _chexploder_hidePieces(Actor*, s32*);
void _chexploder_setScaledCollisionRadius(Actor*, s32);
void _chexploder_setImpactSoundPreset(s32, u32);
void _chexploder_setParticleEffect(s32, u32, f32);

#endif
