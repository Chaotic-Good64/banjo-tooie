#ifndef __SU_BADDIE_FADE_H__
#define __SU_BADDIE_FADE_H__

#include "common.h"

s32 _subaddiefade_getAlpha(Actor*);
void _subaddiefade_setAlpha(Actor*, s32);
void _subaddiefade_startFadeIn(Actor*);
void _subaddiefade_startFadeOut(Actor*);
void _subaddiefade_setFadeInMode(Actor*);
#ifndef MERGE_OWN__subaddiefade_entrypoint_5
void _subaddiefade_startFadeOutAndHold(Actor*);
#endif
void _subaddiefade_updateAlpha(Actor*);
void _subaddiefade_setAlphaClamped(Actor*, s32);
void _subaddiefade_getColor(Actor*, s32*);
void _subaddiefade_setColor(Actor*, s32*);
void _subaddiefade_setGrayscaleColor(Actor*, s32, s32, s32);
void _subaddiefade_setColorFromIndex(Actor*);
#endif
