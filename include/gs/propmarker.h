#ifndef __GS_PROP_MARKER_H__
#define __GS_PROP_MARKER_H__

#include "common.h"

#include "core2/1EC2FD0.h"

Prop* _gspropmarker_find(s16* arg0, s32 arg1);
s32 _gspropmarker_findPropsByActorIds(s16* arg0, s32* arg1, s32* arg2, s32 arg3);
s32 _gspropmarker_findPositionsByActorId(s16* arg0, PropId arg1, f32 arg2[][3], s32 arg3);
f32 _gspropmarker_getScale(s32* arg0);

#endif
