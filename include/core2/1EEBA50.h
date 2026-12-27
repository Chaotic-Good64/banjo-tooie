#ifndef __CORE2_1EEBA50_H__
#define __CORE2_1EEBA50_H__

#include "common.h"
#include "ba/playerstate.h"

f32 bacamera_getCharacterYawAndPosition(PlayerState*, f32*);
void func_801121B8(PlayerState* arg0, f32* arg1);
void bacamera_setFocusMode(PlayerState* arg0, s32 arg1);
void bacamera_getFocusPosition(PlayerState*, f32[3]);
f32 bacamera_getCharacterFocus(PlayerState*, f32[3]);


#endif // __CORE2_1EEBA50_H__
