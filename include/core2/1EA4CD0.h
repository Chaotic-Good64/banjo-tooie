#ifndef __CORE2_1EA4CD0_H__
#define __CORE2_1EA4CD0_H__

#include "common.h"
s32 taxi_getState(s32);
void taxi_setMovingState(s32, f32*, f32);
void taxi_setWaitingState(s32, f32*, f32);
void func_800CB610();
void taxi_initRoutes();
void taxi_setState(s32, s32);
s32 taxi_updateArrival(s32, f32*, f32*);
#endif
