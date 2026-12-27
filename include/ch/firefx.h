#ifndef __CH_FIREFX_H__
#define __CH_FIREFX_H__

#include "common.h"

void _chfirefx_initFlameData(Actor*, f32, f32, s32, s32);
void _chfirefx_updateFlameSpread(Actor*);
void _chfirefx_setDistances(Actor*, s32, s32);

#endif
