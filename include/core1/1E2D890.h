#ifndef __CORE1_1E2D890_H__
#define __CORE1_1E2D890_H__

#include "common.h"
#include "core1/1E2B200.h"
#include "core1/1E2D890.h"
#include "core2/1EB5980.h"

void controller_getFaceButtons(s32, s32*);
void controller_getSideButtons(s32, s32*);
s32 controller_getStartFrames(s32);
//Is Pause Button Pressed
#ifndef MERGE_OWN_controller_getStartFramesIfReady
s32 controller_getStartFramesIfReady(s32);
#endif
void controller_getDpad(s32, s32*);
#ifndef MERGE_OWN_controller_getStick
void controller_getStick(s32, f32*);
#endif
void controller_update();
void controller_initThread();
u8 controller_getError();
void controller_clearState();
//Get Number of Frames button held for
#ifndef MERGE_OWN_controller_getButtonFrames
s32 controller_getButtonFrames(u8, s32);
#endif
void controller_setChannels(s32);

#endif
