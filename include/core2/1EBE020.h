#ifndef __CORE2_1EBE020_H__
#define __CORE2_1EBE020_H__

#include <common.h>
#include "ba/anim.h"
#include "ba/key.h"
#include "core1/heap.h"
#include "core2/1EAAD80.h"
#include "core2/1EDFED0.h"
#include "freelist.h"
#include "memory.h"
#include "vector.h"

s32 inflate_findState();
void inflate_freeState(s32);
void inflate_defrag(void);
void asset_initInflate();


#endif
