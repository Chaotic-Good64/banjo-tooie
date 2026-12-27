#ifndef __CORE2_1EA0AA0_H__
#define __CORE2_1EA0AA0_H__

#include "common.h"
#include "core1/1E29B60.h"
#include "core2/1E9A960.h"
#include "core2/1ED4E30.h"
#include "core2/1ED68A0.h"

#include "gc/goto.h"
#include "gc/cubesearch.h"

f32 badrone_mapVolume(s32, f32);
s32 comusic_getTrackForMode(s32);
void comusic_resetMode();
void comusic_updateTrackMode(s32, s32);
void comusic_fadeTrackIn();
void comusic_fadeTrackOut();
void comusic_setMode(s32);
void comusic_updateModeFade(u32);
void comusic_updateQueuedTrack();
#endif // __CORE2_1EA0AA0_H__
