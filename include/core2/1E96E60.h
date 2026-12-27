#ifndef __CORE2_1E96E60_H__
#define __CORE2_1E96E60_H__
#include "common.h"
#include "ba/anim.h"
#include "ba/key.h"
#include "core2/1EAAD80.h"
#include "core2/1EC2FD0.h"
#include "core2/1EC3810.h"
#include "core2/1EC8070.h"
#include "core2/1ECBCC0.h"
#include "core2/1ECD170.h"
#include "core2/1EDFED0.h"
#include "freelist.h"
#include "memory.h"
#include "vector.h"

void cube_draw(s32 arg0);
void cube_defrag(void);
s32 cube_findIndex(s32[3]);
s32 cube_getFromIndex(s32);
void cube_getRange(s32 *start, s32 *end);

#endif
