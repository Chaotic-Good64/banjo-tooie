#ifndef __CORE1_1E2F380_H__
#define __CORE1_1E2F380_H__

#include "common.h"

void rumble_updateTimers();
void rumble_init();
void rumble_stopAll(void);
void rumble_play(s32, f32, f32, f32);
void rumble_playForced(s32, f32, f32, f32);
void rumble_playEven(s32, f32, f32);
void rumble_playEnvelope(s32, f32, f32, f32, f32, f32, f32);
#endif
