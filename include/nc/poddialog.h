#ifndef __NC_PODDIALOG_H__
#define __NC_PODDIALOG_H__

#include "common.h"

s32 _ncpoddialog_getFromHandle(s32);
s32 _ncpoddialog_updateByHandle(s32, s32);
s32 _ncpoddialog_new();
void _ncpoddialog_free(s32);
void _ncpoddialog_setSubjectBounds(s32, s32, s32);
void _ncpoddialog_setSubjectPosition(s32, s32, s32);
void _ncpoddialog_setSubjectRotation(s32, s32, s32);
void _ncpoddialog_setViewSideOverride(s32, s32);
s32 _ncpoddialog_setCameraNode(ActorMarker*, u8);
void _ncpoddialog_setState(s32, s32, s32, s32);

#endif
