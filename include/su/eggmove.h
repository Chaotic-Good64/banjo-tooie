#ifndef __SU_EGG_MOVE_H__
#define __SU_EGG_MOVE_H__

#include "common.h"

void _sueggmove_setBounceEnabled(Actor*, s32);
void _sueggmove_setGravityLimits(Actor*, f32, f32);
void _sueggmove_setPosition(Actor*, s32);
void _sueggmove_findCollision(s32);

#endif
