#ifndef __SU_BADDIE_TAXI_H__
#define __SU_BADDIE_TAXI_H__

#include "common.h"

void _subaddietaxi_startTransition(Actor*, s32, f32*, s32);
s32 _subaddietaxi_isInteractionAllowed(Actor*, s32);
void _subaddietaxi_startRide(ActorMarker*);
void _subaddietaxi_updateRide(ActorMarker*, f32*, f32, f32, s32);
void _subaddietaxi_startFall(Actor*, s32, s32);
s32 _subaddietaxi_claimRouteAndSaveDestination(Actor*, s32, s32*, s32);
s32 _subaddietaxi_spawn();

#endif
