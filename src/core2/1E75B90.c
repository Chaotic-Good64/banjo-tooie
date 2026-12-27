#include "core2/1E75B90.h"
extern s16 D_80117F02[][2];

void refPoint_getPosition(s32 arg0, s32 arg1, s32 arg2) 
{
    refPoints_getPosition(arg0, (s32)D_80117F02[arg1][0], (void*)arg2);
}