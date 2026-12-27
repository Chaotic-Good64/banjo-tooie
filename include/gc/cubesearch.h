#ifndef __GC_CUBESEARCH_H__
#define __GC_CUBESEARCH_H__

#include "common.h"
#include "props.h"
#include "gs/propmarker.h"
#include "core2/1E96E60.h"
#include "core2/1EA3AA0.h"
#include "core2/1EC2FD0.h"
#include "core2/1EC8070.h"

Prop* _nodeprop_findByActorIdAndActorPosition(PropId, Actor*);
Prop* _nodeprop_findByActorIdAndPosition_f32(PropId, f32[3]);
s32 _gccubesearch_getPositionFromActorId(s32, f32[3]);
Prop* _gccubesearch_findNearestProp(PropId*, f32*);
s16* _gccubesearch_findNearestPropHorizontal(s32*, s32);
//Find all props of type
s32 _gccubesearch_findPropsByActorId(PropId, Prop**, s32);
s32 _gccubesearch_findNearestPositionHorizontal(f32[3], PropId, f32[3]);
s32 _gccubesearch_findByActorIdNearPosition(PropId, s32);

#endif
