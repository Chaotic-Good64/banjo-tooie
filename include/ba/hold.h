#ifndef __BA_HOLD_H__
#define __BA_HOLD_H__

#include "common.h"
#include "ba/playerstate.h"
#include "core1/1E2B200.h"
#include "core2/1E691A0.h"
#include "core2/1E6B900.h"
#include "core2/1EDFED0.h"

#include "ba/hold.h"

s32 _bahold_getStructSize();
void _bahold_init(PlayerState*);
void _bahold_entrypoint_2(PlayerState*);
void _bahold_update(PlayerState*);
void _bahold_release(PlayerState*);
//Get Held
ActorMarker* _bahold_getMarker(PlayerState*);
//Set Held
void _bahold_attach(PlayerState*, ActorMarker*);
void _bahold_setOffsets(PlayerState*, f32, f32);

#endif
