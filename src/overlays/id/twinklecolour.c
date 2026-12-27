#include "common.h"

typedef struct {
    f32 progress;
    s16 position[3];
    s8 unkA;
    s8 speed;
    u8 colorIndex;
    u8 unkD;
    u8 padE[6];
} Struct_idtwinklecolour_entry;
typedef struct {
    s16 min[3];
    s16 max[3];
    s16 unkC;
    s16 unkE[3];
    s32 unk14;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 entryIndex;
    s16 entryCount;
    Struct_idtwinklecolour_entry *entries;
} Struct_idtwinklecolour;

extern s32 _idtwinklecolour_addPoint;
extern s32 _idtwinklecolour_setCenter;
extern s32 _idtwinklecolour_applyColor;

void _glid_applyRangeCallbacks(s32, s32, s32 *, void *);
s32 _glid_applyVertexCallbacks(s32, s32, s32 *, void *);
void _glidmake_getMeshBounds(s32, s32, s16 *, s16 *);
s16 _glidmake_getMeshVertexCount(s32, s32);
s16 rand2_iBounded(s16, s16);
f32 sqrtf(f32);
void *heap_alloc(s32);
void heap_free(void *);
f32 time_getDelta(void);
s32 coords_isShortBoxVisibleWithMirror(s16 *, s16 *);

void idtwinklecolour_findPoints(Struct_idtwinklecolour *arg0, s32 arg1, s32 arg2, s32 entryIndex);

u8 D_80800970_idtwinklecolour[2][3] = {
    { 255, 255, 255 },
    { 0, 0, 0 },
};

void idtwinklecolour_addPoint(s32 arg0, Vtx *arg1, s32 arg2, Struct_idtwinklecolour *arg3) {
    s32 i;
    s32 distance;
    s32 diff[3];

    if (arg3->entries[arg3->entryIndex].unkD) {
        for (i = 0; i < 3; i++) {
            diff[i] = arg1->v.ob[i] - arg3->unkE[i];
        }
        distance = diff[0] * diff[0] + diff[1] * diff[1] + diff[2] * diff[2];
        if (arg3->unk14 >= distance) {
            for (i = 0; i < arg3->entryCount; i++) {
                if (arg3->entries[i].position[0] == arg1->v.ob[0] && arg3->entries[i].position[1] == arg1->v.ob[1] && arg3->entries[i].position[2] == arg1->v.ob[2]) {
                    return;
                }
            }
            arg3->entries[arg3->entryIndex].position[0] = arg1->v.ob[0];
            arg3->entries[arg3->entryIndex].position[1] = arg1->v.ob[1];
            arg3->entries[arg3->entryIndex].position[2] = arg1->v.ob[2];
            arg3->entries[arg3->entryIndex].progress = 0.0f;
            arg3->entries[arg3->entryIndex].speed = 10;
            arg3->entries[arg3->entryIndex].unkA = 1;
            arg3->entries[arg3->entryIndex].unkD = FALSE;
            arg3->entries[arg3->entryIndex].colorIndex = rand2_iBounded(0, 1);
        }
    }
}

void idtwinklecolour_setCenter(s32 arg0, Vtx *arg1, s32 arg2, Struct_idtwinklecolour *arg3) {
    if (arg3->unk1C == arg3->unk1E) {
        arg3->unkE[0] = arg1->v.ob[0];
        arg3->unkE[1] = arg1->v.ob[1];
        arg3->unkE[2] = arg1->v.ob[2];
    }
    arg3->unk1C++;
}

void idtwinklecolour_applyColor(s32 arg0, Vtx *src, Vtx *dst, s32 count, Struct_idtwinklecolour *arg4) {
    Vtx *end = src + count;
    s32 i;

    for (; src < end; src++, dst++) {
        for (i = 0; i < arg4->entryCount; i++) {
            if (src->v.ob[0] == arg4->entries[i].position[0] && src->v.ob[1] == arg4->entries[i].position[1] && src->v.ob[2] == arg4->entries[i].position[2]) {
                break;
            }
        }
        if (i != arg4->entryCount) {
            f32 progress = arg4->entries[i].progress;
            u8 *color = D_80800970_idtwinklecolour[arg4->entries[i].colorIndex];

            dst->v.cn[0] = src->v.cn[0] + (color[0] - src->v.cn[0]) * progress;
            dst->v.cn[1] = src->v.cn[1] + (color[1] - src->v.cn[1]) * progress;
            dst->v.cn[2] = src->v.cn[2] + (color[2] - src->v.cn[2]) * progress;
        }
    }
}

void idtwinklecolour_findPoints(Struct_idtwinklecolour *arg0, s32 arg1, s32 arg2, s32 entryIndex) {
    s16 radius;

    arg0->unk1E = rand2_iBounded(0, arg0->unkC);
    arg0->unk1C = 0;
    arg0->entryIndex = entryIndex;
    _glid_applyVertexCallbacks(arg1, arg2, &_idtwinklecolour_setCenter, arg0);
    radius = rand2_iBounded(arg0->unk18, arg0->unk1A);
    arg0->unk14 = radius * radius;
    _glid_applyVertexCallbacks(arg1, arg2, &_idtwinklecolour_addPoint, arg0);
}

void idtwinklecolour_free(Struct_idtwinklecolour *arg0) {
    heap_free(arg0->entries);
}

void idtwinklecolour_init(Struct_idtwinklecolour *arg0, s32 entryCount, s32 arg2, s32 arg3) {
    s16 size[3];
    s32 i;
    s32 sum = 0;

    _glidmake_getMeshBounds(arg2, arg3, arg0->min, arg0->max);
    arg0->unkC = _glidmake_getMeshVertexCount(arg2, arg3);
    for (i = 0; i < 3; i++) {
        size[i] = arg0->max[i] - arg0->min[i];
        sum += size[i] * size[i];
    }
    arg0->unk1A = (s32)sqrtf(sum) * 0.25f;
    arg0->unk18 = arg0->unk1A * 0.5f;
    arg0->entryCount = entryCount;
    if (arg0->entryCount <= 0 || arg0->entryCount > 20) {
        arg0->entryCount = 5;
    }
    arg0->entries = heap_alloc(arg0->entryCount * sizeof(Struct_idtwinklecolour_entry));
    bzero(arg0->entries, arg0->entryCount * sizeof(Struct_idtwinklecolour_entry));
    for (i = 0; i < arg0->entryCount; i++) {
        arg0->entries[i].unkD = TRUE;
        idtwinklecolour_findPoints(arg0, arg2, arg3, i);
    }
}

void idtwinklecolour_update(Struct_idtwinklecolour *arg0, s32 arg1, s32 arg2) {
    f32 delta = time_getDelta();
    s32 i;

    if (coords_isShortBoxVisibleWithMirror(arg0->min, arg0->max)) {
        for (i = 0; i < arg0->entryCount; i++) {
            arg0->entries[i].progress += arg0->entries[i].speed * delta;
            if (arg0->entries[i].progress >= 1.0f) {
                arg0->entries[i].progress = 1.0f;
                arg0->entries[i].speed = -arg0->entries[i].speed;
            } else if (arg0->entries[i].progress < 0.0f) {
                arg0->entries[i].progress = 0.0f;
                arg0->entries[i].unkD = TRUE;
            }
        }
        _glid_applyRangeCallbacks(arg1, arg2, &_idtwinklecolour_applyColor, arg0);
        for (i = 0; i < arg0->entryCount; i++) {
            if (arg0->entries[i].unkD) {
                idtwinklecolour_findPoints(arg0, arg1, arg2, i);
            }
        }
    }
}
