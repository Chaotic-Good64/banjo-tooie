#ifndef __CORE2_1EA6B20_H__
#define __CORE2_1EA6B20_H__

#include "common.h"
#include "core2/1EC2FD0.h"
#include "core2/1EC4CC0.h"
#include "core2/1EC8070.h"
#include "core2/1EDFED0.h"

ActorMarker* actor_findNearestAlongPath(ActorMarker*, f32*, f32*, f32);
s32 actor_findWithinSpheres(ActorMarker*, f32 (*)[3], f32*, s32);
ActorMarker* player_getContactActor(s32, s32*);

#endif
