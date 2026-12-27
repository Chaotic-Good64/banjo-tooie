#ifndef __BS_REST_H__
#define __BS_REST_H__

#include <ultra64.h>
#include "core2/anctrl.h"
#include "ba/anim.h"
#include "ba/data.h"
#include "ba/drone.h"
#include "ba/flag.h"
#include "ba/fpctrl.h"
#include "ba/physics.h"
#include "ba/roll.h"
#include "ba/yaw.h"
#include "bs/state.h"
#include "core2/1E75710.h"
#include "core2/1E75920.h"
#include "core2/1E76500.h"
#include "core2/1E76880.h"
#include "core2/1E78BF0.h"
#include "core2/1E79FD0.h"
#include "core2/1E7D460.h"
#include "core2/1E7E9A0.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECD170.h"
#include "core2/1EE9AB0.h"
#include "core2/1EEF790.h"
#include "nc/ba/1p.h"
#include "common.h"
#include "player.h"

extern s32 D_80800910_bsrest[];
extern s32 D_80800920_bsrest[];
extern s32 D_80800930_bsrest[];

extern void _bsrest_updateYaw(PlayerState *self);
extern void _bsrest_playDefaultAnimation(PlayerState *self);
extern void _bsrest_updateState(PlayerState *self);
extern void _bsrest_state73_end(PlayerState *self);
BsScript _bsrest_state73_getScript(BsScriptType);
extern void _bsrest_playAlternateAnimation(PlayerState *self);
extern void _bsrest_updateAlternateState(PlayerState *self);
extern void _bsrest_stopAlternateAnimation(PlayerState *self);
BsScript _bsrest_state75_getScript(BsScriptType);
extern void _bsrest_startFirstPersonAnimation(PlayerState *self);
extern void _bsrest_updateFirstPersonState(PlayerState *self);
extern void _bsrest_stopFirstPersonAnimation(PlayerState *self);
BsScript _bsrest_state74_getScript(BsScriptType);
extern BanjoStateId _bsrest_getNextState(PlayerState *self);
extern void _bsrest_resetOrientation(PlayerState *self);
extern void _bsrest_start(PlayerState *self, s32 arg1);
extern void _bsrest_startDefault(PlayerState *self);
extern void _bsrest_initMovement(PlayerState *self, s32 arg1);
extern void _bsrest_initMovementDefault(PlayerState *self);
extern s32 _bsrest_isReleased(PlayerState *self, s32 arg1);
extern s32 _bsrest_isReleasedDefault(PlayerState *self);

#endif // __BS_REST_H__
