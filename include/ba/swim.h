#ifndef __BA_SWIM__
#define __BA_SWIM__

#include "common.h"
#include "ba/playerstate.h"
#include "ba/fpctrl.h"
#include "ba/key.h"
#include "ba/physics.h"
#include "ba/roll.h"
#include "ba/stick.h"
#include "ba/swim.h"
#include "ba/yaw.h"
#include "core2/1E6F080.h"
#include "core2/1E75710.h"
#include "core2/1E75920.h"
#include "core2/1E7BFA0.h"
#include "core2/1EA0690.h"
#include "core2/1EB2840.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"

s32 baswim_getStructSize();
s32 _baswim_isNearWaterSurface(PlayerState*);
s32 _baswim_isAboveWater(PlayerState*);
s32 _baswim_getInput(PlayerState*);
void _baswim_resetStickZones(PlayerState*);
void _baswim_initControls(PlayerState*);
void _baswim_setAimEnabled(PlayerState*, s32);
void _baswim_setFollowRotation(PlayerState*, s32, s32);
void _baswim_setDeceleration(PlayerState*, f32);
void _baswim_setSpeed(PlayerState*, f32);
void _baswim_raiseMinimumSpeed(PlayerState*, f32);
void _baswim_updateYaw(PlayerState*);
void _baswim_updatePitch(PlayerState*);
void _baswim_updateVelocity(PlayerState*);
// baswim_getSpeed

#endif // __BA_SWIM__
