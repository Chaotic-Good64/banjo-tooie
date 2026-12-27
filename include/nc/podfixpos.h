#ifndef __NC_PODFIXPOS_H__
#define __NC_PODFIXPOS_H__

#include "common.h"

s32 _ncpodfixpos_new();
void _ncpodfixpos_free(s32);
s32 _ncpodfixpos_getPointer(s32);
void _ncpodfixpos_setActor(s32, s32, s32);
void _ncpodfixpos_setTarget(s32, s32);
void _ncpodfixpos_setFlags(s32, s32);
s32 _ncpodfixpos_updateCamera(s32, s32);
#endif