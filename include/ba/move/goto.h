#ifndef __BA_MOVE_GOTO_H__
#define __BA_MOVE_GOTO_H__

#include <ultra64.h>
#include "ba/playerstate.h"
#include "ba/physics.h"
#include "core2/1E75920.h"
#include "core2/1EA3AA0.h"
#include "core2/1EB2840.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ECD170.h"

extern void _bamovegoto_init(PlayerState *self);
extern f32 _bamovegoto_getTargetDistance(PlayerState*);
extern s32 _bamovegoto_isFinished(PlayerState *self);
extern void _bamovegoto_start(PlayerState*);
extern void _bamovegoto_resetState(PlayerState*);
extern void _bamovegoto_setDuration(PlayerState *self, f32);
extern void _bamovegoto_setSpeed(PlayerState*, f32);
extern void _bamovegoto_setMovementCallbacks(PlayerState*, s32*, s32*);
extern void _bamovegoto_setTargetPosition(PlayerState *self, f32 *);
extern void _bamovegoto_startMovement(PlayerState *self);
void _bamovegoto_update(PlayerState*);
#endif // __BA_MOVE_GOTO_H__
