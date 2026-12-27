#ifndef __CORE2_1ED4440_H__
#define __CORE2_1ED4440_H__

#include "common.h"
#include "core2/1E97EF0.h"
#include "core2/1EA0210.h"
#include "core2/1EA1270.h"
#include "core2/1EC8070.h"

s32 collision_moveAlongSegment(f32[3], f32[3], f32[3], s32, f32);
s32 collision_moveAlongOffsetSegment(f32[3], f32[3], f32[3], s32, f32, f32);
void collision_snapDown(f32[3], f32, s32);
void collision_resolveSphereHit(f32[3], f32, f32, s32, s32);
void collision_resolveEdge(f32[3], f32[3], f32[3], f32[3], f32[3]);
void func_800FB040(f32[3], f32[3], f32[3], f32[3], f32[3], s32);
s32 collision_isSegmentBlocked(f32[3], f32[3], s32);
f32 collision_findClearScale(f32[3], f32, f32[3], s32);
s32 collision_snapToFloor(f32[3], f32);
s32 func_800FB338(f32*, s32, s32*, f32*);
#ifndef MERGE_OWN_func_800FB508
void collision_copyTriangle(u8*, s32);
#endif

#endif
