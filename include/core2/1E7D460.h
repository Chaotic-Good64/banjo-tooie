#ifndef __CORE2_1E7D460_H__
#define __CORE2_1E7D460_H__

#include <ultra64.h>

#include "core2/1EE9AB0.h"
#include "core2/1E6A480.h"
#include "core2/1E82660.h"
#include "core2/1EE92B0.h"
#include "core2/1EA3AA0.h"
#include "core2/1E7F220.h"
#include "core2/1E7BFA0.h"
#include "core2/1ECD170.h"
#include "core2/1E76CC0.h"
#include "core2/1EEEC40.h"
#include "core2/1E7F3A0.h"
#include "core2/1E76360.h"
#include "core2/1E7EE40.h"
#include "core2/1ECB9F0.h"
#include "ba/timer.h"
#include "nc/ba/dolly.h"
#include "nc/ba/fixpos.h"
#include "nc/ba/spiral.h"
#include "nc/ba/spline.h"
#include "ca/dbfunc.h"

void bacamctrl_setCameraState(PlayerState*, s32);
void bacamctrl_updateZoomSettings(PlayerState*, s32);
void bacamctrl_setZoomLevel(PlayerState*, s32, s32);
void bacamctrl_setCameraNode(PlayerState*, s32, s32, s32, s32);
void func_800A3EC8(PlayerState*, s32);
void bacamctrl_setMode(PlayerState*, s32);
void bacamctrl_resetAfterWarp(PlayerState*);
void bacamctrl_init(PlayerState*, s32);
void func_800A4160(PlayerState*);
void bacamctrl_initPlayerCamera(PlayerState*);
void bacamctrl_updateZoomInput(PlayerState*);
s32 bacamctrl_updateCameraNode(PlayerState* arg0);
s32 bacamctrl_checkRotateInput(PlayerState*);
s32 bacamctrl_updateUnderwaterMode(PlayerState*);
void bacamctrl_updateModeTwo(PlayerState*);
void bacamctrl_updateSplineMode(PlayerState*);
void bacamctrl_update(PlayerState*);
f32* camera_getPlayerPosition(PlayerState*);
s32 camera_getViewport(PlayerState*);
s32 bacamctrl_getBoundCamera(PlayerState*);
PlayerState *bacamctrl_getPlayerCamera(PlayerState *);
void camera_setPlayerCameraPosition(PlayerState*, f32*);
s32 bacamctrl_isFirstPerson(PlayerState*);
void bacamctrl_setZoomScale(PlayerState*, f32, f32);
void bacamctrl_setOverrideState(PlayerState *, s32);
void bacamctrl_setForcedState(PlayerState *, s32);
void bacamctrl_clearOverrideState(PlayerState *);
void bacamctrl_startSplineMode(PlayerState*);
void bacamctrl_startFirstPerson(PlayerState*);
void bacamctrl_stopFirstPerson(PlayerState*);
void bacamctrl_setNearestZoomLevel(PlayerState*, f32);
void bacamctrl_enterFirstPerson(PlayerState*);
void bacamctrl_exitFirstPerson(PlayerState*);
s32 func_800A5090(PlayerState*);
void func_800A509C(PlayerState*);
#endif // __CORE2_1E7D460_H__
