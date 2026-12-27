#ifndef __CORE2_1EB2840_H__
#define __CORE2_1EB2840_H__

#include <ultra64.h>
#include "core2/1ECA640.h"

void time_setDelta(f32);
void time_setFrameCount(s32);
s32 time_getFrameCount();
f32 time_getDelta(void); //time_getDelta()
f32 time_getUnclampedDelta();
f32 timer_getFrameDelta(void);
s32 timer_secondsToTicks(f32);
s32 timer_reachedZero(f32*);
s32 timer_reachedZero_dupe(f32*);
s32 timer_reachedValueDec(f32*, f32);
s32 timer_countDownRepeating(f32*, f32);
f32 timer_countUp(f32*);
s32 timer_reachedValueInc(f32*, f32);

#endif // __CORE2_1EB2840_H__
