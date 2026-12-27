#ifndef __BA_FIRE_EGGFIRE_H__
#define __BA_FIRE_EGGFIRE_H__

#include "common.h"
#include "ba/playerstate.h"
#include "ba/egg/setup.h"
#include "ba/egg/cursor.h"
#include "core2/1E6B900.h"
#include "core2/1E76CC0.h"
#include "core2/1E7D460.h"
#include "core2/1E9E480.h"
#include "core2/1EA1DA0.h"
#include "core2/1ECE0B0.h"

s32 _baeggfire_getStructSize();
void _baeggfire_resetAndQueueSound(s32);
void _baeggfire_entrypoint_2(s32);
void baeggfire_getAimRay(PlayerState*, f32*, f32*);
void _baeggfire_getAimRay(PlayerState*, f32*, f32*);
void _baeggfire_setSoundPositional(PlayerState*);
void _baeggfire_reset(PlayerState*);
void _baeggfire_update(PlayerState*);
void _baeggfire_requestFire(PlayerState*);
s32 _baeggfire_isFiring(PlayerState*);

#endif // __BA_FIRE_EGGFIRE_H__
