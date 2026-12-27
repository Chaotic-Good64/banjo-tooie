#ifndef __BA_REACT_H__
#define __BA_REACT_H__

#include <ultra64.h>
#include "ba/playerstate.h"

void _bareact_selectReaction(PlayerState *self, s32);
s32 _bareact_getBounceReaction(PlayerState*);
f32 _bareact_getVerticalVelocity(PlayerState *self);
f32 _bareact_getHorizontalVelocity(PlayerState *self);
f32 _bareact_getGravity(PlayerState *self);

#endif // __BA_REACT_H__
