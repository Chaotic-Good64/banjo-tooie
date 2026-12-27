#ifndef __BA_MOVE_SPLINE_H__
#define __BA_MOVE_SPLINE_H__

#include "ba/playerstate.h"
#include "ba/physics.h"
#include "ba/stick.h"
#include "core1/1E2B200.h"
#include "core2/1E75920.h"
#include "core2/1EA1270.h"
#include "core2/1EA3AA0.h"
#include "core2/1EAF950.h"
#include "core2/1EB2130.h"
#include "core2/1EB2840.h"
#include "core2/1EC8070.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECB9F0.h"
#include "core2/1ECD170.h"

void _bamovespline_getFacing(PlayerState*, f32*);
extern s32 _bamovespline_isNearStart(PlayerState *self, f32);
extern s32 _bamovespline_hasReachedForwardEnd(PlayerState *self);
extern s32 _bamovespline_entrypoint_3(PlayerState *self);
s32 _bamovespline_isActive(PlayerState*);
extern void _bamovespline_entrypoint_5(PlayerState*);
extern void _bamovespline_reset(PlayerState*);
void _bamovespline_setSpline(PlayerState*, s32);
void _bamovespline_start(PlayerState*);
void _bamovespline_setProgress(PlayerState*, f32);
extern void _bamovespline_update(PlayerState*);

#endif // __BA_MOVE_SPLINE_H__
