#ifndef __BA_KAZTORPEDO_H__
#define __BA_KAZTORPEDO_H__

#include "common.h"
#include "ba/playerstate.h"
#include "core1/1E2B200.h"
#include "core2/1E66990.h"
#include "core2/1E6B900.h"
#include "core2/1E75920.h"
#include "core2/1E76CC0.h"
#include "core2/1E78170.h"
#include "core2/1E9A960.h"
#include "core2/1EA1DA0.h"
#include "core2/1EABAC0.h"
#include "core2/1EB2840.h"
#include "core2/1EBA250.h"
#include "core2/1ECA640.h"
#include "core2/1ECD170.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED4E30.h"
#include "player.h"

extern f32 _bakaztorpedo_getTimer(PlayerState *self);
extern void _bakaztorpedo_freeTimerAndSound(PlayerState *self);
void _bakaztorpedo_setTimer(PlayerState*);
extern void _bakaztorpedo_init(PlayerState *self);
extern void _bakaztorpedo_setMovement(PlayerState *self, f32, f32);
extern void _bakaztorpedo_setPhase(PlayerState *self, s32);
extern void _bakaztorpedo_setSpinSpeed(PlayerState *self, f32);
extern void _bakaztorpedo_update(PlayerState *self);

#endif // __BA_KAZTORPEDO_H__
