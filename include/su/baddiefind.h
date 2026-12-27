#ifndef __SU_BADDIE_FIND_H__
#define __SU_BADDIE_FIND_H__

#include "common.h"
#include "core2/1EC8070.h"
#include "core2/1EDFED0.h"
#include "props.h"

//Find the actor currently present in the scene
Actor* _subaddiefind_findNearestActor(f32*, s32 propId, s32, s32);
Actor* _subaddiefind_findNearestOtherActor(Actor*, u32, s32, s32);
Actor* _subaddiefind_findActorByPropId(s32 propId, s32);
Actor* _subaddiefind_findNextActorByPropId(s32 propId, s32*);
void _subaddiefind_findActorsNearPosition(s32, Actor*, s32, f32*, f32, f32(*)(f32*, f32*));//Not sure about arg1 being an actor
void _subaddiefind_linkNearestActor(Actor*, s32, s32);
s32 _subaddiefind_linkActorByVariant(Actor*, s32, s32);
Actor* _subaddiefind_findActorByVariant(s32, s32);
Actor* _subaddiefind_findActorBySplineId(s32);
#endif
