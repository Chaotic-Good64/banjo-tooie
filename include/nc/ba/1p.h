#ifndef __NC_BA_1P_H__
#define __NC_BA_1P_H__

#include <ultra64.h>
#include "player.h"

void _ncba1p_setSmoothing(PlayerState*, s32);
extern void _ncba1p_entrypoint_6(PlayerState *self, f32[3]);
extern void _ncba1p_setTargetRotation(PlayerState *self, f32[3]);
void _ncba1p_getTargetRotation(PlayerState*, f32*);
extern s32 _ncba1p_getState(PlayerState* self);
f32 _ncba1p_getTransitionTimer(PlayerState*);
void _ncba1p_setTransitionTimer(PlayerState*, s32);
#endif // __NC_BA_1P_H__
