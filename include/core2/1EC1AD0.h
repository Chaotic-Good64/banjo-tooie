#ifndef __CORE2_1EC1AD0_H__
#define __CORE2_1EC1AD0_H__

#include "common.h"


s32 graphics_addProjectedPoint(s32);
void graphics_removeProjectedPoint(u8);
void graphics_setProjectedPosition(u8, f32*);
void graphics_setProjectionTolerance(u8, f32);
void graphics_updateProjectedPoints(void);
void graphics_defragProjectedPoints(void);

#endif
