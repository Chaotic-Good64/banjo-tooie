#ifndef __CORE2_1E76CC0_H__
#define __CORE2_1E76CC0_H__

#include <ultra64.h>

#include "ba/playerstate.h"

s32 basfx_playSoundListAtPlayer(PlayerState *, u8, s16 *);
void basfx_init(PlayerState*);
void basfx_free(PlayerState*);
void basfx_updateSlideSound(PlayerState *);
void basfx_playNextSound(PlayerState*, f32, f32);
void basfx_playRandomSound(PlayerState *, f32);
void func_8009D874(PlayerState *);
void basfx_playNextHurtSound(PlayerState*, f32);
void basfx_playStateSoundSequence(PlayerState *);
void basfx_playReactionSound(PlayerState *);
void basfx_adjustForDragonKazooie(s32*, f32*);
void basfx_playWorldSound(PlayerState *, s32, f32, s32);
void basfx_playWorldSoundRandom(PlayerState*, s32, f32, f32, s32);
void basfx_playWorldSoundDefaultVolume(PlayerState *, s32, f32);
#ifndef MERGE_OWN_func_8009DC98
void basfx_playWorldSoundRandomDefaultVolume(PlayerState*, s32, f32, f32);
#endif
void basfx_updateSourcePosition(PlayerState *);
void basfx_play(PlayerState *, s32, f32);
void basfx_playRandom(PlayerState *, s32, f32, f32);
void basfx_playRandomPitchAndVolume(PlayerState *, s32, f32, f32, s32, s32);
void basfx_playWithVolume(PlayerState *, s32, f32, s32);
void basfx_playSecond(PlayerState *, s32, f32);
void basfx_playSecondWithVolume(PlayerState *, s32, f32, s32);
void basfx_playSecondRandomPitchAndVolume(PlayerState *, s32, f32, f32, s32, s32);
void basfx_playDeathSound(PlayerState *);
void basfx_playLandingSound(PlayerState*);
void basfx_setPositional(PlayerState*, s32);
void basfx_stopLoopingSound(PlayerState *);
void basfx_stopFlightSound(PlayerState *);

#endif // __CORE2_1E76CC0_H__
