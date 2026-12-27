#ifndef __CORE2_1E875C0_H__
#define __CORE2_1E875C0_H__

#include "common.h"

s16 animMtxList_newId(void);
s32 animMtxList_getFromId(s16);
s32 animMtxList_getSize(s32);
void animMtxList_buildById(s16, s32, s32);
s32 animMtxList_getBonePosition(s32, void*, s32, f32[3]);
s32 animMtxList_getBoneOverrides(s32);
void animMtxList_setBoneOverrides(s32, s16);

#endif
