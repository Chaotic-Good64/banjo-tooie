#include "common.h"

void mlwave_init(u8 *arg0, f32 arg1, f32 arg2)
{
  *((f32 *) (((s8 *) arg0) + 0xC)) = arg2;
  *((f32 *) (((s8 *) arg0) + 8)) = arg1;
  *((f32 *) (((s8 *) arg0) + 0x10)) = arg2;
  *((f32 *) (((s8 *) arg0) + 0)) = 0.0f;
  *((f32 *) (((s8 *) arg0) + 0x14)) = 100.0f;
  if (arg1)
  {
    *((f32 *) (((s8 *) arg0) + 4)) = (f32) (6.2831855f / arg1);
  }
  else
  {
    *((f32 *) (((s8 *) arg0) + 4)) = 0.0f;
  }
  *((f32 *) (((s8 *) arg0) + 0x18)) = 0.0f;
}

f32 time_getDelta(void);
f32 mlwave_getProgress(f32 *);
f32 ml_moveTowards_f(f32, f32, f32);

void mlwave_update(f32 *arg0) {
    f32 delta = time_getDelta();

    arg0[6] = mlwave_getProgress(arg0);
    arg0[3] = ml_moveTowards_f(arg0[3], arg0[4], arg0[5] * delta);
    arg0[0] += arg0[3] * delta;
}

f32 rand_fBounded(f32, f32);
f32 mlwave_getProgress(f32 *);

void mlwave_randomizePhase(f32 *arg0, f32 arg1, f32 arg2) {
    arg0[0] = rand_fBounded(arg1, arg2) * arg0[2];
    arg0[6] = mlwave_getProgress(arg0);
}

void mlwave_setRange(u8 *arg0, f32 arg1, f32 arg2) {
    *(f32 *)(arg0 + 0x10) = arg1;
    *(f32 *)(arg0 + 0x14) = arg2;
}

f32 ml_map_f(f32, f32, f32, f32, f32);
f32 func_8001395C(f32);

void mlwave_getWaveAtDistance(s32 arg0, f32 arg1, f32 arg2, f32 arg3) {
    f32 *values = (f32 *)arg0;

    ml_map_f(func_8001395C((arg1 - values[0]) * values[1]), -1.0f, 1.0f, arg2, arg3);
}

void mlwave_getWaveAtDistance(s32, f32, f32, f32);
void mlwave_getWaveValue(s32 arg0, f32 arg1, f32 arg2) {
    mlwave_getWaveAtDistance(arg0, 0.0f, arg1, arg2);
}

f32 ml_map_f(f32, f32, f32, f32, f32);
f32 ml_remainder_f(f32, f32);

f32 mlwave_getProgress(f32 *arg0) {
    f32 r = ml_remainder_f(arg0[0], arg0[2]);
    f32 max;

    if (arg0[0] < (0.0f * 1.0f)) {
        max = -arg0[2];
    } else {
        max = arg0[2];
    }
    return ml_map_f(r, 0.0f, max, 0.0f, 1.0f);
}

void mlwave_setProgress(f32 *arg0, f32 arg1) {
    arg0[6] = arg1;
    arg0[0] = arg0[2] * arg1;
}

s32 mlwave_isCrossing(f32 *arg0, f32 arg1) {
    f32 next;
    f32 prev;

    prev = arg0[6];
    next = mlwave_getProgress(arg0);
    if (arg0[3] > 0.0f) {
        return (prev < next) ? (prev <= arg1 && arg1 < next) : (prev <= arg1 || arg1 < next);
    }
    return (next < prev) ? (arg1 <= prev && next < arg1) : (arg1 <= prev || next < arg1);
}

s32 mlwave_isCrossingAny(f32 *arg0, f32 *arg1) {
    for (; *arg1 != -1.0f; arg1++) {
        if (mlwave_isCrossing(arg0, *arg1)) {
            return 1;
        }
    }
    return 0;
}
