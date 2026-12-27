#ifndef __CORE2_1ED9D70_H__
#define __CORE2_1ED9D70_H__

#include "common.h"
#include "core2/1EAF950.h"

void vtxList_defragBuffers(void);
s32 vtxList_getVertexBuffer(s16, s32);
s16 vtxList_createBuffers(void*, s32, s32, s32, s32, s32);
void vtxList_markBuffersForFree(s16);
void vtxList_defragAll(void);

#endif
