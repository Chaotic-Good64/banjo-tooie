#include "common.h"

typedef struct {
    u8 pad0[0x184];
    s16 unk184;
    s32 unk188;
} Struct_glsplinefind_List;

typedef struct {
    u8 pad0[2];
    u8 count;
    u8 pad3[0x11];
    f32 points[1][3];
} Struct_glsplinefind_Spline;

Struct_glsplinefind_List *spline_getContext(void);
void *heap_getHandlePointer(s16);
s32 ml_vec3f_is_equal(f32 *, f32 *);
void ml_vec3i_to_vec3f(f32 dst[3], s32 src[3]);
s32 _nodeprop_findPositionFromActorId(s32, s32 *);

s32 glsplinefind_getIndexAtIntegerPosition(s32 *arg0);
s32 glsplinefind_getIndexAtPosition(f32 *arg0);

s32 glsplinefind_getIndexFromActorId(s32 arg0, s32 arg1) {
    s32 position[3];
    if (_nodeprop_findPositionFromActorId(arg0, position) == 0) return -1;
    ml_vec3i_to_vec3f((f32 *)arg1, position);
    return glsplinefind_getIndexAtIntegerPosition(position);
}

s32 glsplinefind_findIndexByActorId(s32 arg0) {
    s32 sp1C[3];
    if (!_nodeprop_findPositionFromActorId(arg0, sp1C)) {
        return -1;
    }
    return glsplinefind_getIndexAtIntegerPosition(sp1C);
}

s32 glsplinefind_getIndexAtIntegerPosition(s32 *arg0) {
    f32 sp1C[3];

    ml_vec3i_to_vec3f(sp1C, arg0);
    return glsplinefind_getIndexAtPosition(sp1C);
}

s32 glsplinefind_getIndexAtPosition(f32 *arg0) {
    Struct_glsplinefind_List *list;
    Struct_glsplinefind_Spline *spline;
    s32 i;
    s32 j;
    s32 count;

    list = spline_getContext();
    for (i = 0; i < list->unk188; i++) {
        spline = heap_getHandlePointer(((s16 *)heap_getHandlePointer(list->unk184))[i]);
        count = spline->count;
        for (j = 0; j < count; j++) {
            if (ml_vec3f_is_equal(arg0, spline->points[j])) {
                return i;
            }
        }
    }
    return -1;
}

s32 glsplinefind_findBySegment(s32 *arg0, s32 *arg1) {
    Struct_glsplinefind_List *list;
    s32 count;
    s32 i;
    f32 start[3];
    f32 end[3];
    f32 *point;
    s32 j;
    Struct_glsplinefind_Spline *spline;

    list = spline_getContext();
    ml_vec3i_to_vec3f(start, arg0);
    ml_vec3i_to_vec3f(end, arg1);
    for (i = 0; i < list->unk188; i++) {
        spline = heap_getHandlePointer(((s16 *)heap_getHandlePointer(list->unk184))[i]);
        count = spline->count;
        point = spline->points[0];
        for (j = 0; j < count; j++, point += 3) {
            if (ml_vec3f_is_equal(start, point) && ml_vec3f_is_equal(end, point + 3)) {
                return i;
            }
        }
    }
    return -1;
}
