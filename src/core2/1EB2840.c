#include "core2/1EB2840.h"

extern u32 D_8012C764;
extern f32 D_8012C760;
extern f32 D_80125D10;
extern f32 D_80125D14;
extern f32 D_80125D18;
extern f32 D_80125D1C;

void time_setDelta(f32 arg0)
{
    if (arg0 < 0.050000004f)
    {
        D_8012C760 = arg0;
        return;
    }
    D_8012C760 = 0.050000004f;
}

void timer_initFrameTiming(void) {
    D_8012C760 = 0.01f;
    D_8012C764 = 0;
}

void time_setFrameCount(s32 arg0)
{
    D_8012C764 = ml_clamp_i(arg0, 1, 15);
    time_setDelta((s32)D_8012C764 * 0.016666668f);
}

s32 time_getFrameCount()
{
	return D_8012C764;
}
//Get Gamespeed
f32 time_getDelta()
{
	return D_8012C760;
}

f32 time_getUnclampedDelta(void)
{
    return (s32)D_8012C764 * 0.016666668f;
}

f32 timer_getFrameDelta(void) {
    return time_getDelta() * 30.0f;
}

s32 timer_secondsToTicks(f32 arg0)
{
    return (s32)(arg0 * 30.0f);
}

s32 timer_reachedZero(f32* timer)
{
    return ml_timer_update(timer, time_getDelta());
}

s32 timer_reachedZero_dupe(f32* timer)
{
    if (*timer > 0.0f)
    {
        return ml_timer_update(timer, time_getDelta());
    }
    *timer = 0.0f;
    return TRUE;
}

s32 timer_reachedValueDec(f32* timer, f32 arg1)
{
    *timer -= time_getDelta();
    if (*timer < arg1)
    {
        *timer = arg1;
        return TRUE;
    }
    return FALSE;
}

s32 timer_countDownRepeating(f32* timer, f32 arg1)
{

    *timer -= time_getDelta();
    if (*timer < 0.0f)
    {
        *timer = *timer + arg1;
        return TRUE;
    }
    return FALSE;
}

f32 timer_countUp(f32* timer)
{
    *timer += time_getDelta();
    return *timer;
}

s32 timer_reachedValueInc(f32* timer, f32 timerLength)
{
    if (timerLength < timer_countUp(timer))
    {
        *timer = timerLength;
        return TRUE;
    }
    return FALSE;
}