#ifndef __NC_PODUCAM_H__
#define __NC_PODUCAM_H__

#include "common.h"

s32 _ncpoducam_new();
s32 _ncpoducam_getById(s16);
void _ncpoducam_startAtNode(s32, s32, s32);
void _ncpoducam_setMarker(s32, s32);
void _ncpoducam_setFlags(s32, s32);
s32 _ncpoducam_getFlags(s32);
void _ncpoducam_free(s32);
s32 _ncpoducam_update(s32, s32);
s32 _ncpoducam_isWithinTimeRange(s32, s32);
s32 _ncpoducam_hasPassedTime(s32, s32);
f32 _ncpoducam_getTime(s32);
void _ncpoducam_setTarget(s32, f32[3]);

#endif