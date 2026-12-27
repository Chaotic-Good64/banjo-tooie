#include "common.h"

typedef struct {
    f32 scroll;
    f32 unk4;
    s16 scrollOffset;
    u8 count;
    s16 edges[8];
    f32 unk1C[8];
    f32 unk3C[8];
    f32 unk5C[8];
    f32 unk7C[8];
} Struct_idflame;
typedef struct {
    s16 *begin;
    s16 *end;
    s16 *capacityEnd;
} Struct_idflame_list;

extern Struct_idflame_list B_80800560_idflame;

f32 time_getDelta(void);
void _idflame_applyVertices();
void _idflame_insertEdge();
f32 func_8001395C(f32);
s16 _glidmake_getMeshVertexCount(s32, s32);
void _glidmake_getMeshBounds(s32, s32, s16 *, s16 *);
void *heap_alloc(s32);
void _glid_applyVertexCallbacks(s32, s32, void (*)(), void *);
void heap_free(void *);
f32 rand2_fBounded(f32, f32);

s32 idflame_findEdge(Struct_idflame *flame, s16 x) {
    s32 i;

    for (i = 0; i < flame->count; i++) {
        if (x < flame->edges[i]) {
            break;
        }
    }
    return i;
}

void idflame_applyVertices(s32 arg0, Vtx *src, Vtx *dst, s32 count, Struct_idflame *flame) {
    s32 scroll = flame->scrollOffset;
    Vtx *end = src + count;
    s32 i;

    for (; src < end; src++, dst++) {
        dst->v.tc[1] = src->v.tc[1] + scroll;
        i = idflame_findEdge(flame, src->v.ob[0]);
        dst->v.ob[0] = src->v.ob[0] + flame->unk7C[i] * func_8001395C((flame->unk1C[i] - src->v.ob[1]) * flame->unk3C[i]);
    }
}

void idflame_insertEdge(s32 arg0, Vtx *src, s32 arg2, s32 arg3) {
    s16 x = src->v.ob[0];
    s16 *from;
    s16 *position;
    s16 *to;

    for (position = B_80800560_idflame.begin; position < B_80800560_idflame.end; position++) {
        if (x < *position) {
            break;
        }
    }
    if (position == B_80800560_idflame.end) {
        *position = x;
        B_80800560_idflame.end++;
        return;
    }
    from = B_80800560_idflame.end - 1;
    to = B_80800560_idflame.end;
    while (position < to) {
        *to = *from;
        to--;
        from--;
    }
    *position = x;
    B_80800560_idflame.end++;
}

void idflame_entrypoint_2(s32 arg0) 
{
}

void idflame_init(Struct_idflame *flame, s32 arg1, s32 arg2, s32 arg3) {
    s32 pad;
    s32 count;
    f32 height;
    f32 width;
    f32 speed;
    s16 min[3];
    s16 max[3];
    s16 *x;
    f32 diff;
    f32 gap;
    s32 i;

    count = _glidmake_getMeshVertexCount(arg2, arg3);
    flame->scroll = 0.0f;
    flame->unk4 = arg1;
    _glidmake_getMeshBounds(arg2, arg3, min, max);
    B_80800560_idflame.begin = heap_alloc(count * sizeof(s16));
    B_80800560_idflame.end = B_80800560_idflame.begin;
    B_80800560_idflame.capacityEnd = count + B_80800560_idflame.begin;
    _glid_applyVertexCallbacks(arg2, arg3, _idflame_insertEdge, flame);
    gap = (max[0] - min[0]) * 0.11f;
    flame->count = 0;
    for (x = B_80800560_idflame.begin + 1; x < B_80800560_idflame.end; x++) {
        if ((diff = x[0] - x[-1]) <= gap) {
            continue;
        }
        if (flame->count < 8) {
            flame->edges[flame->count] = x[0];
            flame->count++;
        }
    }
    heap_free(B_80800560_idflame.begin);
    B_80800560_idflame.begin = B_80800560_idflame.end = B_80800560_idflame.capacityEnd = NULL;
    height = max[1] - min[1];
    width = (max[0] - min[0]) * 0.0125f;
    speed = arg1 * height * 0.03125f;
    for (i = 0; i <= flame->count; i++) {
        flame->unk1C[i] = 0;
        flame->unk3C[i] = 6.2831855f / rand2_fBounded(height * 0.5f, height);
        flame->unk5C[i] = rand2_fBounded(speed * 0.5f, speed);
        flame->unk7C[i] = rand2_fBounded(width * 2.0f, width * 5.0f);
    }
}

void idflame_updateScroll(Struct_idflame *arg0, s32 arg1, s32 arg2) {
    f32 dt = time_getDelta();
    s32 v;
    s32 i;

    arg0->scroll += arg0->unk4 * 64.0f * dt;
    v = arg0->scroll;
    if (v > 0x2000) {
        arg0->scroll -= 8192.0f;
        v = arg0->scroll;
    }
    arg0->scrollOffset = v;
    for (i = 0; i <= arg0->count; i++) {
        arg0->unk1C[i] += arg0->unk5C[i] * dt;
    }
    _glid_applyRangeCallbacks(arg1, arg2, _idflame_applyVertices, arg0);
}
