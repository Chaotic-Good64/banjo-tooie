#ifndef __BA_SHOES_H__
#define __BA_SHOES_H__

#include <ultra64.h>

#include "ba/playerstate.h"
#include "ba/alarm.h"
#include "ba/flag.h"
#include "ba/physics.h"
#include "ba/statetimer.h"
#include "core2/1E66990.h"
#include "core2/1E691A0.h"
#include "core2/1E6B900.h"
#include "core2/1E75920.h"
#include "core2/1E76CC0.h"
#include "core2/1E77A20.h"
#include "core2/1E78170.h"
#include "core2/1E79FD0.h"
#include "core2/1E7BFA0.h"
#include "core2/1E8DFA0.h"
#include "core2/1E93440.h"
#include "core2/1EA0AA0.h"
#include "core2/1EB2840.h"
#include "core2/1EC3810.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ECD170.h"
#include "core2/1ED4E30.h"

typedef enum ShoeTypes {

	SHOETYPE_NO_SHOES = 0x2,
	SHOETYPE_TURBO_TRAINER = 0x3,
	SHOETYPE_CLAW_CLAMBER = 0x4,
	SHOETYPE_SPRINGY_STEP = 0x5
} ShoeType;

//Get Type of shoe being worn
ShoeType _bashoes_getType(PlayerState *self);
s32 _bashoes_entrypoint_2(PlayerState *self);
void _bashoes_reset(PlayerState*);
void _bashoes_init(PlayerState*);
void _bashoes_setExpirySuppressed(PlayerState *self, s32);
void _bashoes_setState(PlayerState *self, s32);
void _bashoes_setEffectCallback(s32, s32 *);
void _bashoes_setEffectUpdater(s32, s32 *);
s32 _bashoes_isSplineTimerActive(PlayerState*);
void _bashoes_setSplineTimer(PlayerState*, f32);
void _bashoes_entrypoint_11(PlayerState*, f32*);
void _bashoes_updateState(PlayerState*);
void _bashoes_resetOutsideShoeState(PlayerState *self);
void _bashoes_initActiveState();
void _bashoes_spawnShoeEffect(PlayerState *self);
void _bashoes_spawnJumpEffect(PlayerState *self);
void _bashoes_entrypoint_18(PlayerState *self);
void _bashoes_entrypoint_19(PlayerState *self);
void _bashoes_spawnShoeDust(PlayerState *self);

#endif // __BA_SHOES_H__
