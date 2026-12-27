#include "common.h"

typedef struct {
    /* 0x00 */ f32 position[3];
    /* 0x0C */ s16 radius;
    /* 0x0E */ s16 halfHeight;
    /* 0x10 */ f32 radiusSquared;
    /* 0x14 */ u32 unk14_21 : 11;
    /* 0x14 */ u32 unk14_20 : 1;
    /* 0x14 */ u32 unk14_17 : 3;
    /* 0x14 */ u32 unk14_16 : 1;
    /* 0x14 */ u32 pad14_0 : 16;
} BoundPoint_gcboundDll;

typedef struct {
    /* 0x0 */ s16 id;
    /* 0x2 */ s16 count;
} PointList_gcboundDll;

typedef struct {
    /* 0x00 */ u32 activeCount : 23;
    /* 0x00 */ u32 unk0_8 : 1;
    /* 0x00 */ u32 inactiveCount : 8;
    /* 0x04 */ f32 center[3];
    /* 0x10 */ f32 radiusSquared;
    /* 0x14 */ s32 id;
    /* 0x18 */ PointList_gcboundDll points;
} Bound_gcboundDll;

typedef struct {
    /* 0x00 */ s32 count0;
    /* 0x04 */ Bound_gcboundDll *bounds0;
    /* 0x08 */ s32 count1;
    /* 0x0C */ Bound_gcboundDll *bounds1;
    /* 0x10 */ s32 count2;
    /* 0x14 */ Bound_gcboundDll *bounds2;
    /* 0x18 */ u8 unk18[200];
    /* 0xE0 */ void *pool;
} BoundSet_gcboundDll;

typedef struct {
    f32 x;
    f32 z;
} Vec2f_gcboundDll;

f32 sqrtf(f32);
void *heap_alloc(s32);
void heap_free(void *);
void *heap_realloc(void *, s32);
void rare_memcpy(void *, void *, int);
int ml_vec3f_within_horizontal_distance(f32 *, f32, f32 *);
void ml_vec3s_to_vec3f(f32 dst[3], s16 src[3]);
void *fla_alloc(void **, PointList_gcboundDll *);
s32 fla_moveBlock(void **, PointList_gcboundDll *);
void fla_free(void **, PointList_gcboundDll *);
void fla_reset(PointList_gcboundDll *);
void *fla_getAllocation(void *, PointList_gcboundDll *);
void fla_freePool(void *);
void *fla_new(s32, s32);
void gcbound_shrinkPointPool(void **);
s16 fla_getCapacity(void *);

BoundPoint_gcboundDll *gcboundDll_getPointStart(BoundSet_gcboundDll *, Bound_gcboundDll *);
BoundPoint_gcboundDll *gcboundDll_getPointEnd(BoundSet_gcboundDll *, Bound_gcboundDll *);
void gcboundDll_swapPoints(BoundPoint_gcboundDll *, BoundPoint_gcboundDll *);
void gcboundDll_updatePointCounts(BoundSet_gcboundDll *, Bound_gcboundDll *);
void gcboundDll_mergeMatchingBounds(BoundSet_gcboundDll *, s32 *, Bound_gcboundDll **);
s32 gcboundDll_getPointFlags(s32);
Bound_gcboundDll *gcboundDll_findPointBound(BoundSet_gcboundDll *, s32, s32, Bound_gcboundDll *);
Bound_gcboundDll *gcboundDll_findRadiusBound(BoundSet_gcboundDll *, s32, Bound_gcboundDll *);
Bound_gcboundDll *gcboundDll_findSpecialBound(BoundSet_gcboundDll *, s32, Bound_gcboundDll *);
s32 gcboundDll_isPointOverlapping(BoundSet_gcboundDll *, Bound_gcboundDll *, s32, s16[3], s32);

Vec2f_gcboundDll D_808015B0_gcboundDll = { 0.0f, 0.0f };
Vec2f_gcboundDll D_808015B8_gcboundDll = { 0.0f, 0.0f };
Vec2f_gcboundDll D_808015C0_gcboundDll = { 0.0f, 0.0f };
Vec2f_gcboundDll D_808015C8_gcboundDll = { 0.0f, 0.0f };

void gcboundDll_init(BoundSet_gcboundDll *set) {
    s32 i;

    set->bounds0 = NULL;
    set->count0 = 0;
    set->bounds1 = NULL;
    set->count1 = 0;
    set->bounds2 = NULL;
    set->count2 = 0;
    for (i = 0; i < 200; i++) {
        set->unk18[i] = 1;
    }
    set->pool = NULL;
}

void gcboundDll_initPool(BoundSet_gcboundDll *set) {
    set->bounds0 = heap_alloc(0);
    set->bounds1 = heap_alloc(0);
    set->bounds2 = heap_alloc(0);
    set->pool = fla_new(sizeof(BoundPoint_gcboundDll), 10);
}

void gcboundDll_freeBounds(BoundSet_gcboundDll *set, s32 *count, Bound_gcboundDll **bounds) {
    Bound_gcboundDll *bound;
    Bound_gcboundDll *end;

    if (*bounds != NULL) {
        end = *bounds + *count;
        for (bound = *bounds; bound < end; bound++) {
            fla_free(&set->pool, &bound->points);
        }
        heap_free(*bounds);
        *bounds = NULL;
        *count = 0;
    }
}

void gcboundDll_free(BoundSet_gcboundDll *set) {
    gcboundDll_freeBounds(set, &set->count0, &set->bounds0);
    gcboundDll_freeBounds(set, &set->count1, &set->bounds1);
    gcboundDll_freeBounds(set, &set->count2, &set->bounds2);
    fla_freePool(set->pool);
    set->pool = NULL;
}

void gcboundDll_initPoint(BoundSet_gcboundDll *set, Bound_gcboundDll *bound, s16 position[3], s32 radius, s32 height, s32 arg5, s32 arg6, s32 arg7, s32 arg8) {
    BoundPoint_gcboundDll *point = fla_alloc(&set->pool, &bound->points);

    ml_vec3s_to_vec3f(point->position, position);
    point->radius = radius;
    point->halfHeight = height * 0.5f;
    point->unk14_21 = arg5;
    point->unk14_16 = arg6;
    point->unk14_20 = arg7;
    point->unk14_17 = arg8;
}

Bound_gcboundDll *gcboundDll_addBound(s32 *count, Bound_gcboundDll **bounds, s32 id) {
    Bound_gcboundDll *bound;

    (*count)++;
    *bounds = heap_realloc(*bounds, *count * sizeof(Bound_gcboundDll));
    bound = &(*bounds)[*count - 1];
    bound->activeCount = 0;
    bound->inactiveCount = 0;
    bound->id = id;
    bound->unk0_8 = TRUE;
    fla_reset(&bound->points);
    return bound;
}

void gcboundDll_addBoundPoint(BoundSet_gcboundDll *set, s32 id, s16 position[3], s32 radius, s32 height, s32 arg5, s32 arg6, s32 arg7) {
    Bound_gcboundDll *bound;
    s32 added = FALSE;

    bound = gcboundDll_findPointBound(set, id, arg7, NULL);
    while (bound != NULL) {
        if (gcboundDll_isPointOverlapping(set, bound, id, position, radius)) {
            gcboundDll_initPoint(set, bound, position, radius, height, arg5, arg6, arg7, 0);
            if (!arg7) {
                return;
            }
            added = TRUE;
        }
        bound = gcboundDll_findPointBound(set, id, arg7, bound);
    }
    if (!arg7 || !added) {
        gcboundDll_initPoint(set, gcboundDll_addBound(&set->count0, &set->bounds0, id), position, radius, height, arg5, arg6, arg7, 0);
    }
}

void gcboundDll_addRadiusBoundPoint(BoundSet_gcboundDll *set, s32 id, s16 position[3], s32 radius, s32 arg4, s32 height) {
    Bound_gcboundDll *bound = gcboundDll_findRadiusBound(set, id, NULL);

    while (bound != NULL) {
        if (gcboundDll_isPointOverlapping(set, bound, id, position, radius)) {
            break;
        }
        bound = gcboundDll_findRadiusBound(set, id, bound);
    }
    if (bound == NULL) {
        bound = gcboundDll_addBound(&set->count1, &set->bounds1, id);
    }
    gcboundDll_initPoint(set, bound, position, radius, height, 0, 0, 0, gcboundDll_getPointFlags(arg4));
}

void gcboundDll_addSpecialBoundPoint(BoundSet_gcboundDll *set, s32 id, s16 position[3], s32 radius, s32 height, s32 arg5, s32 arg6) {
    Bound_gcboundDll *bound = gcboundDll_findSpecialBound(set, id, NULL);

    while (bound != NULL) {
        if (gcboundDll_isPointOverlapping(set, bound, id, position, radius)) {
            break;
        }
        bound = gcboundDll_findSpecialBound(set, id, bound);
    }
    if (bound == NULL) {
        bound = gcboundDll_addBound(&set->count2, &set->bounds2, id);
    }
    gcboundDll_initPoint(set, bound, position, radius, height, 0, arg6, 0, arg5);
}

BoundPoint_gcboundDll *gcboundDll_getPointStart(BoundSet_gcboundDll *set, Bound_gcboundDll *bound) {
    return fla_getAllocation(set->pool, &bound->points);
}

BoundPoint_gcboundDll *gcboundDll_getPointEnd(BoundSet_gcboundDll *set, Bound_gcboundDll *bound) {
    return gcboundDll_getPointStart(set, bound) + bound->points.count;
}

BoundPoint_gcboundDll *gcboundDll_getActivePointStart(BoundSet_gcboundDll *set, Bound_gcboundDll *bound) {
    return gcboundDll_getPointStart(set, bound);
}

BoundPoint_gcboundDll *gcboundDll_getActiveEnd(BoundSet_gcboundDll *set, Bound_gcboundDll *bound) {
    return gcboundDll_getActivePointStart(set, bound) + bound->activeCount;
}

BoundPoint_gcboundDll *gcboundDll_getInactivePointStart(BoundSet_gcboundDll *set, Bound_gcboundDll *bound) {
    return gcboundDll_getActiveEnd(set, bound);
}

BoundPoint_gcboundDll *gcboundDll_getInactivePointEnd(BoundSet_gcboundDll *set, Bound_gcboundDll *bound) {
    return gcboundDll_getPointEnd(set, bound);
}

void gcboundDll_updateBounds(BoundSet_gcboundDll *set, s32 count, Bound_gcboundDll *bounds) {
    Bound_gcboundDll *end = bounds + count;
    Bound_gcboundDll *bound;

    for (bound = bounds; bound < end; bound++) {
        gcboundDll_updatePointCounts(set, bound);
    }
}

void gcboundDll_update(BoundSet_gcboundDll *set) {
    BoundPoint_gcboundDll *begin;
    BoundPoint_gcboundDll *end;
    BoundPoint_gcboundDll *start;
    BoundPoint_gcboundDll *cur;
    BoundPoint_gcboundDll *next;
    Bound_gcboundDll *bound;
    s32 count;
    s32 i;

    count = set->count0;
    bound = set->bounds0;
    for (i = 0; i < count; i++, bound++) {
        begin = gcboundDll_getPointStart(set, bound);
        end = gcboundDll_getPointEnd(set, bound);
        for (start = end - 2; start >= begin; start--) {
            cur = start;
            next = start + 1;
            for (; cur < end && cur->unk14_20 && !next->unk14_20; cur++, next++) {
                gcboundDll_swapPoints(cur, next);
            }
        }
        gcboundDll_updatePointCounts(set, bound);
    }
    gcboundDll_updateBounds(set, set->count1, set->bounds1);
    gcboundDll_updateBounds(set, set->count2, set->bounds2);
}

void gcboundDll_updateBoundExtents(BoundSet_gcboundDll *set, s32 count, Bound_gcboundDll *bounds) {
    Bound_gcboundDll *bound;
    Bound_gcboundDll *endBound;
    BoundPoint_gcboundDll *begin;
    BoundPoint_gcboundDll *end;

    if (bounds != NULL && count != 0) {
        endBound = bounds + count;
        for (bound = bounds; bound < endBound; bound++) {
            Vec2f_gcboundDll min = D_808015B0_gcboundDll;
            Vec2f_gcboundDll max = D_808015B8_gcboundDll;
            Vec2f_gcboundDll low = D_808015C0_gcboundDll;
            Vec2f_gcboundDll high = D_808015C8_gcboundDll;
            BoundPoint_gcboundDll *point;
            f32 distance;
            f32 square;

            begin = gcboundDll_getActivePointStart(set, bound);
            end = gcboundDll_getActiveEnd(set, bound);
            for (point = begin; point < end; point++) {
                low.x = point->position[0] - point->radius;
                low.z = point->position[2] - point->radius;
                high.x = point->position[0] + point->radius;
                high.z = point->position[2] + point->radius;
                if (point == begin || low.x < min.x) {
                    min.x = low.x;
                }
                if (point == begin || low.z < min.z) {
                    min.z = low.z;
                }
                if (point == begin || max.x < high.x) {
                    max.x = high.x;
                }
                if (point == begin || max.z < high.z) {
                    max.z = high.z;
                }
                point->radiusSquared = (f32)point->radius * point->radius;
            }
            end = gcboundDll_getInactivePointEnd(set, bound);
            for (point = gcboundDll_getInactivePointStart(set, bound); point < end; point++) {
                point->radiusSquared = (f32)point->radius * point->radius;
            }
            bound->center[0] = (min.x + max.x) * 0.5f;
            bound->center[2] = (min.z + max.z) * 0.5f;
            bound->center[1] = 0;
            bound->radiusSquared = 0.0f;
            end = gcboundDll_getActiveEnd(set, bound);
            for (point = begin; point < end; point++) {
                low.x = point->position[0] - bound->center[0];
                low.z = point->position[2] - bound->center[2];
                distance = sqrtf(low.z * low.z + low.x * low.x);
                distance = point->radius + distance;
                square = distance * distance;
                if (bound->radiusSquared < square) {
                    bound->radiusSquared = square;
                }
            }
        }
    }
}

void gcboundDll_mergeBounds(BoundSet_gcboundDll *set) {
    gcboundDll_mergeMatchingBounds(set, &set->count0, &set->bounds0);
    gcboundDll_mergeMatchingBounds(set, &set->count1, &set->bounds1);
    gcboundDll_mergeMatchingBounds(set, &set->count2, &set->bounds2);
}

Bound_gcboundDll *gcboundDll_findNextBound(s32 count, Bound_gcboundDll *bounds, s32 id, s32 *nextId) {
    Bound_gcboundDll *bound;
    Bound_gcboundDll *best = NULL;
    Bound_gcboundDll *end;

    if (bounds == NULL || id == *nextId) {
        return NULL;
    }
    for (bound = bounds, end = bounds + count; bound < end; bound++) {
        if (bound->points.id >= id) {
            if (*nextId == 0 || bound->points.id < *nextId) {
                *nextId = bound->points.id;
                best = bound;
            }
            if (id == bound->points.id) {
                return bound;
            }
        }
    }
    return best;
}

void gcboundDll_freePoints(BoundSet_gcboundDll *set) {
    s32 id;
    Bound_gcboundDll *bound;
    s32 nextId;
    Bound_gcboundDll *found;

    id = fla_getCapacity(set->pool);
    if (id != 0) {
        do {
            nextId = 0;
            found = NULL;
            bound = gcboundDll_findNextBound(set->count0, set->bounds0, id, &nextId);
            if (bound != NULL) {
                found = bound;
            }
            bound = gcboundDll_findNextBound(set->count1, set->bounds1, id, &nextId);
            if (bound != NULL) {
                found = bound;
            }
            bound = gcboundDll_findNextBound(set->count2, set->bounds2, id, &nextId);
            if (bound != NULL) {
                found = bound;
            }
            if (found != NULL) {
                fla_moveBlock(&set->pool, &found->points);
                id = nextId + 1;
            }
        } while (found != NULL);
    }
    gcbound_shrinkPointPool(&set->pool);
}

void gcboundDll_updateAllBounds(BoundSet_gcboundDll *set) {
    gcboundDll_updateBoundExtents(set, set->count0, set->bounds0);
    gcboundDll_updateBoundExtents(set, set->count1, set->bounds1);
    gcboundDll_updateBoundExtents(set, set->count2, set->bounds2);
    gcboundDll_freePoints(set);
}

void gcboundDll_swapPoints(BoundPoint_gcboundDll *arg0, BoundPoint_gcboundDll *arg1) {
    BoundPoint_gcboundDll temp;

    rare_memcpy(&temp, arg0, sizeof(BoundPoint_gcboundDll));
    rare_memcpy(arg0, arg1, sizeof(BoundPoint_gcboundDll));
    rare_memcpy(arg1, &temp, sizeof(BoundPoint_gcboundDll));
}

void gcboundDll_updatePointCounts(BoundSet_gcboundDll *set, Bound_gcboundDll *bound) {
    BoundPoint_gcboundDll *begin;
    BoundPoint_gcboundDll *point;
    s32 inactive = 0;

    begin = gcboundDll_getPointStart(set, bound);
    for (point = gcboundDll_getPointEnd(set, bound) - 1; point >= begin && point->unk14_20; point--) {
        inactive++;
    }
    bound->activeCount = bound->points.count - inactive;
    bound->inactiveCount = inactive;
}

void gcboundDll_mergeMatchingBounds(BoundSet_gcboundDll *set, s32 *count, Bound_gcboundDll **bounds) {
    Bound_gcboundDll *bound;
    Bound_gcboundDll *other;
    s32 searching;
    BoundPoint_gcboundDll *point;
    BoundPoint_gcboundDll *otherPoint;
    BoundPoint_gcboundDll *end;
    BoundPoint_gcboundDll *otherEnd;
    BoundPoint_gcboundDll *moved;

    if (bounds == NULL || count == NULL) {
        return;
    }

    for (bound = *bounds; bound < *bounds + *count; bound++) {
        for (other = bound + 1; other < *bounds + *count; other++) {
            if (bound->id == other->id && bound->points.count != 0 && other->points.count != 0) {
                end = gcboundDll_getPointEnd(set, bound);
                searching = TRUE;
                for (point = gcboundDll_getPointStart(set, bound); point < end && searching; point++) {
                    otherEnd = gcboundDll_getPointEnd(set, other);
                    for (otherPoint = gcboundDll_getPointStart(set, other); otherPoint < otherEnd && searching; otherPoint++) {
                        if (ml_vec3f_within_horizontal_distance(point->position, point->radius + otherPoint->radius, otherPoint->position)) {
                            for (moved = gcboundDll_getPointStart(set, other); moved < otherEnd; moved++) {
                                rare_memcpy(fla_alloc(&set->pool, &bound->points), moved, sizeof(BoundPoint_gcboundDll));
                            }
                            searching = FALSE;
                            fla_free(&set->pool, &other->points);
                            other->activeCount = other->inactiveCount = 0;
                            other = bound;
                        }
                    }
                }
            }
        }
    }
    for (bound = *bounds; bound < *bounds + *count; bound++) {
        if (bound->points.count == 0) {
            searching = TRUE;
            for (other = bound + 1; other < *bounds + *count && searching; other++) {
                if (other->points.count != 0) {
                    rare_memcpy(bound, other, sizeof(Bound_gcboundDll));
                    searching = FALSE;
                    fla_reset(&other->points);
                }
            }
        }
    }
    for (bound = *bounds; bound < *bounds + *count && bound->points.count != 0; bound++) {
    }
    *count = bound - *bounds;
    *bounds = heap_realloc(*bounds, *count * sizeof(Bound_gcboundDll));

}

s32 gcboundDll_getPointFlags(s32 arg0) {
    switch (arg0) {                                 /* irregular */
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 4;
    default:
        return 7;
    }
}

Bound_gcboundDll *gcboundDll_findBound(s32 count, Bound_gcboundDll *bounds, Bound_gcboundDll *previous, s32 id, s32 any) {
    Bound_gcboundDll *end = bounds + count;

    if (previous == NULL) {
        previous = bounds - 1;
    }
    for (previous++; previous < end; previous++) {
        if (previous->id == id || any) {
            return previous;
        }
    }
    return NULL;
}

Bound_gcboundDll *gcboundDll_findPointBound(BoundSet_gcboundDll *set, s32 id, s32 any, Bound_gcboundDll *previous) {
    return gcboundDll_findBound(set->count0, set->bounds0, previous, id, any);
}

Bound_gcboundDll *gcboundDll_findRadiusBound(BoundSet_gcboundDll *set, s32 id, Bound_gcboundDll *previous) {
    return gcboundDll_findBound(set->count1, set->bounds1, previous, id, 0);
}

Bound_gcboundDll *gcboundDll_findSpecialBound(BoundSet_gcboundDll *set, s32 id, Bound_gcboundDll *previous) {
    return gcboundDll_findBound(set->count2, set->bounds2, previous, id, 0);
}

s32 gcboundDll_isPointOverlapping(BoundSet_gcboundDll *set, Bound_gcboundDll *bound, s32 id, s16 position[3], s32 radius) {
    BoundPoint_gcboundDll *point;
    BoundPoint_gcboundDll *end;
    f32 center[3];
    f32 dy;

    ml_vec3s_to_vec3f(center, position);
    end = gcboundDll_getPointEnd(set, bound);
    for (point = gcboundDll_getPointStart(set, bound); point < end; point++) {
        dy = position[1] - point->position[1];
        if (dy * dy < 250000.0f && ml_vec3f_within_horizontal_distance(center, point->radius + radius, point->position)) {
            return 1;
        }
    }
    return 0;
}
