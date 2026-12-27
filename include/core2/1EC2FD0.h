#ifndef __CORE2_1EC2FD0_H__
#define __CORE2_1EC2FD0_H__

#include "common.h"
#include "core2/1E7F4D0.h"
#include "core2/1EC3810.h"

void cube_clearPlatformRiders();
void map_updatePlatformRiders(void);
s32 cube_removeProp(s32 arg0, ActorMarker_2 *arg1);
Prop* cube_getNodeProps(s16*);
u32 cube_getNodePropsEnd(s16*);
s32 cube_getNodePropCount(s16*);

#endif
