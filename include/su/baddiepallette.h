#ifndef __SU_BADDIE_PALLETTE_H__
#define __SU_BADDIE_PALLETTE_H__

#include "common.h"

void _subaddiepalette_setModelPalette(Actor*, void*, s32);
void _subaddiepalette_updateBlend(Actor*, void*);
void _subaddiepalette_startBlend(Actor*, void*, s32, s32);
void _subaddiepalette_apply(Actor*, void*, s32);
void _subaddiepalette_setTimer(Actor*, void*);

#endif
