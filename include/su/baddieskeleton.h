#ifndef __SU_BADDIE_SKELETON_H__
#define __SU_BADDIE_SKELETON_H__

#include "common.h"
#include "core2/1E6B900.h"
#include "core2/1E875C0.h"

#include "core2/1EA3AA0.h"
#include "core2/1EB57A0.h"
#include "core2/1EC8070.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDCA30.h"
#include "core2/1EDD9C0.h"
#include "core2/1EDFED0.h"
#include "db/skeleton.h"

s32 _subaddieskeleton_getBonePosition(Actor*, s32, f32[3]);
s32 _subaddieskeleton_tryGetReferencePosition(ActorMarker*, s32, f32[3]);
void _subaddieskeleton_getReferenceOrActorPosition(ActorMarker*, s32, f32[3]);
#endif
