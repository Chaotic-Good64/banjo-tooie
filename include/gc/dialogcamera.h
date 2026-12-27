#ifndef __GC_DIALOG_CAMERA_H__
#define __GC_DIALOG_CAMERA_H__

#include "common.h"

s32 _gcdialogcamera_isDialogStateDifferent(s32, s32);
s32 _gcdialogcamera_updateEndEvent(s32, s32, s32);
void _gcdialogcamera_setScaledView(f32*, f32);
void _gcdialogcamera_setFocusPosition(f32*);
void _gcdialogcamera_setFocusRotation(f32*);
void _gcdialogcamera_updateActorFocus(ActorMarker*);
void _gcdialogcamera_updatePlayerCamera(void);

#endif
