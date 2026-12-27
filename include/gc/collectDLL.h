#ifndef __GC_COLLECT_DLL_H__
#define __GC_COLLECT_DLL_H__

#include "common.h"
#include "props.h"
#include "memory.h"

#include "gc/gamefix.h"
#include "gl/reflight.h"

#include "core2/1EA9160.h"
#include "core2/1EB3750.h"
#include "core2/1EB45C0.h"
#include "core2/1EC2FD0.h"
#include "core2/1EC3810.h"

#include "core2/1EC8070.h"

#include "core2/1EE1510.h"
#include "core2/1EE27C0.h"



void gccollectDll_clearTypeFlags(CollectableId);
void gccollectDll_clearAllFlags();
void _gccollectDll_resetFlags();
void _gccollectDll_entrypoint_3();

s32 gccollectDll_saveJiggies(s32*, s32*);
void gccollectDll_spawnJiggy(u32, Prop*);
s32 gccollectDll_loadJiggies(s16*, s32*);
void gccollectDll_updateJiggyProp(Prop*);
#endif
