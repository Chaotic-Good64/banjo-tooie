#ifndef __FX_KERN_H__
#define __FX_KERN_H__

#include "common.h"
#include "core2/1E91790.h"
#include "core2/1EAC810.h"

void _fxkern_drawTextLeft(GraphicsBuffers* a1, u32 leftOffset, u32 offsetFromBottom, char* textToShow);
void _fxkern_drawTextCentered(GraphicsBuffers* arg1, u32 offsetFromTop, char* TextToShow);
void _fxkern_resetTextScale(void);
void _fxkern_setTextScale(f32);

#endif
