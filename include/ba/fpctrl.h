#ifndef __BA_FPCONTROL_H__
#define __BA_FPCONTROL_H__

#include "ba/playerstate.h"
#include "ba/drone.h"
#include "ba/egg/aim.h"
#include "ba/flag.h"
#include "ba/fpctrl.h"
#include "ba/key.h"
#include "ba/physics.h"
#include "ba/roll.h"
#include "ba/stick.h"
#include "ba/yaw.h"
#include "bs/drone/look.h"
#include "core2/1E66990.h"
#include "core2/1E691A0.h"
#include "core2/1E6B900.h"
#include "core2/1E72EA0.h"
#include "core2/1E75710.h"
#include "core2/1E76500.h"
#include "core2/1E77A20.h"
#include "core2/1E7BFA0.h"
#include "core2/1E7D460.h"
#include "core2/1E7E9A0.h"
#include "core2/1E9E480.h"
#include "core2/1EA0690.h"
#include "core2/1EA3AA0.h"
#include "core2/1EB2840.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ECD170.h"
#include "core2/1ECE0B0.h"
#include "core2/1EE7080.h"
#include "core2/1EE9AB0.h"
#include "nc/ba/1p.h"
#include "player.h"
#include "pl/camera.h"

s32 bafpctrl_getStructSize(void);
// bafpctrl_shouldExitFirstPerson
// bafpctrl_setZoom
// bafpctrl_updateGogglesZoom
// bafpctrl_alignViewToPlayer
// bafpctrl_updateViewFromStick
// bafpctrl_syncYawToView
// bafpctrl_setViewMode
// bafpctrl_getEyePosition
// bafpctrl_exitFirstPerson
// bafpctrl_enterFirstPerson
// bafpctrl_applyForcedRotation
// bafpctrl_updateViewPosition
// bafpctrl_shouldToggleEggAim
// bafpctrl_updateFirstPerson
s32 _bafpctrl_isFollowingPlayerRotation(PlayerState*);
s32 _bafpctrl_entrypoint_2(PlayerState*);
f32 _bafpctrl_getZoomTurnScale(PlayerState*);
s32 _bafpctrl_getState(PlayerState *self);
s32 _bafpctrl_isEggAiming(PlayerState *self);
// bafpctrl_isEnabled
void _bafpctrl_entrypoint_7(PlayerState*);
void _bafpctrl_init(PlayerState*);
void _bafpctrl_setFollowPlayerRotation(PlayerState *self, s32);
void _bafpctrl_entrypoint_10(PlayerState *self, s32);
void _bafpctrl_setFlags(PlayerState *self, s32, s32);
// bafpctrl_setForcedRotation
// bafpctrl_setEnabled
void _bafpctrl_setState(PlayerState *self, s32);
// bafpctrl_shouldEnterFirstPerson
void _bafpctrl_update(PlayerState*); 
void _bafpctrl_setStateIfEnabled(PlayerState*, s32);
void _bafpctrl_resetEggAimState(PlayerState *self);
void _bafpctrl_setFirstPersonState(PlayerState*, s32);
void _bafpctrl_forceExitFirstPerson(PlayerState*);

#endif // __BA_FPCONTROL_H__
