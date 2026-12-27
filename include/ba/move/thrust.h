#ifndef __BA_MOVE_THRUST_H__
#define __BA_MOVE_THRUST_H__

#include <ultra64.h>
#include "ba/playerstate.h"
#include "ba/yaw.h"
#include "core2/1E75710.h"
#include "core2/1EA3AA0.h"
#include "core2/1EB2840.h"
#include "core2/1EC8070.h"

extern void _bamovethrust_entrypoint_0(PlayerState*);
extern void _bamovethrust_initParams(PlayerState*);
extern void _bamovethrust_setVelocity(PlayerState *self, f32);
extern void _bamovethrust_setThrustSpeed(PlayerState *self, f32);
extern void _bamovethrust_setVelocityRetention(PlayerState *self, f32);
extern void _bamovethrust_update(PlayerState*);
#endif // __BA_MOVE_THRUST_H__
