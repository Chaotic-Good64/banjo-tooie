#ifndef __CORE2_1EB5C70_H__
#define __CORE2_1EB5C70_H__

#include "common.h"

void midiSoundPlayer_play(s32, f32, u16, u8, s32, s32);
void midiSoundPlayer_setChannelPitch(s32, f32);
void midiSoundPlayer_setVolume(s32, s32);
void midiSoundPlayer_setChannelFxMix(s32, s32);
s32 midiSoundPlayer_setPan(s32, s32);
void midiSoundPlayer_stopActiveSoundChain(s32);
s32 midiSoundPlayer_isSoundFree(s32, s32, s32);

#endif
