#ifndef __SU_EXPRESS_JOINT_H__
#define __SU_EXPRESS_JOINT_H__

#include "common.h"

s32 _suexpressjoint_getDataSize(s32);
void _suexpressjoint_setId(void*, s32);
void _suexpressjoint_resetWeights(void*, s16);
void _suexpressjoint_updateWeights(ActorMarker*, void*, u8);
void _suexpressjoint_applyPose(void*, Actor*);

#endif
