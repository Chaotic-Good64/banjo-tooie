#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 unk6;
    u8 unk7;
    u8 unk8;
    u8 unk9;
} Struct_glpackvtx_Vtx;

typedef struct {
    s16 pos[3];
    u16 unk6;
    s16 uv[2];
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
} Struct_glpackvtx_Src;

s32 vtxList_getVertexCount(void *);
void *heap_alloc(s32);
Struct_glpackvtx_Src *vtxList_getVertices(void *);
void _dbpalette_getColor(s32, s32, s32 *);

Struct_glpackvtx_Vtx *glpackvtx_createColoredVertices(void *arg0, s32 arg1, s32 *arg2) {
    Struct_glpackvtx_Vtx *end;
    Struct_glpackvtx_Vtx *start;
    Struct_glpackvtx_Vtx *dst;
    Struct_glpackvtx_Src *src;
    s32 count;
    s32 pad;
    s32 color[3];

    count = vtxList_getVertexCount(arg0);
    start = heap_alloc(count * sizeof(Struct_glpackvtx_Vtx));
    end = count + start;
    src = vtxList_getVertices(arg0);
    for (dst = start; dst < end; dst++, src++) {
        if (arg1) {
            _dbpalette_getColor(arg1, src->unk6 & 0x1FF, color);
            dst->unk6 = (color[0] * src->unkC) >> 8;
            dst->unk7 = (color[1] * src->unkD) >> 8;
            dst->unk8 = (color[2] * src->unkE) >> 8;
        } else {
            dst->unk6 = src->unkC;
            dst->unk7 = src->unkD;
            dst->unk8 = src->unkE;
        }
        if (arg2 != NULL && (arg2[0] != 0xFF || arg2[1] != 0xFF || arg2[2] != 0xFF)) {
            dst->unk6 = (arg2[0] * dst->unk6) >> 8;
            dst->unk7 = (arg2[1] * dst->unk7) >> 8;
            dst->unk8 = (arg2[2] * dst->unk8) >> 8;
        }
        dst->unk0 = dst->unk2 = dst->unk4 = 0;
    }
    return start;
}


void glpackvtx_freeVertices(void) {
    heap_free();
}
