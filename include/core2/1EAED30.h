#ifndef __CORE2_1EAED30_H__
#define __CORE2_1EAED30_H__

#include "common.h"
#include "ba/anim.h"
#include "ba/key.h"
#include "core1/heap.h"
#include "core2/1EAAD80.h"
#include "core2/1EDFED0.h"
#include "freelist.h"
#include "memory.h"
#include "vector.h"

s32 asset_release(void*);
void func_800D58AC(void);
void func_800D58CC(void);
s32 asset_getType(s32);
s32 asset_loadById(s32);
void asset_init();
#ifndef MERGE_OWN_func_800D5E54
s32 asset_freeDeferred(void*);
#endif
#endif
