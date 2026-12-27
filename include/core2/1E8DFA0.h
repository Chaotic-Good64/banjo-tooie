#ifndef __CORE2_1E8DFA0_H__
#define __CORE2_1E8DFA0_H__

#include "common.h"
#include "ba/anim.h"
#include "ba/key.h"
#include "core1/heap.h"
#include "core2/emitter.h"
#include "core2/1E95650.h"
#include "core2/1E97EF0.h"
#include "core2/1E9A960.h"
#include "core2/1EAAD80.h"
#include "core2/1EB2840.h"
#include "core2/1EB5980.h"
#include "core2/1EC8070.h"
#include "core2/1ECB9F0.h"
#include "core2/1EDFED0.h"
#include "freelist.h"
#include "memory.h"
#include "vector.h"

void particleEmitter_update(UNKD_80127F10*);
void partEmitMgr_drawLayerFour(GraphicsBuffers*);
void partEmitMgr_drawLayerZero(GraphicsBuffers*);
s32 func_800B53A4(s32);
void partEmitMgr_freeEmitter(UNKD_80127F10*);
#ifndef MERGE_OWN_func_800B5534
void particleEmitter_disableAutoFree(s32);
#endif
s32 partEmitMgr_defragEmitter(s32);
void partEmitMgr_defragList(void);

#endif
