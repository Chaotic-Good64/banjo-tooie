#include "common.h"

typedef struct {
    u8 pad0[0x2C];
    s32 count;
    u32 entryOffsets[1];
} VplTable;

void *dbvpl_findEntry(VplTable *table, s32 id) {
    s32 i;

    for (i = 0; i < table->count; i++) {
        void *entry = (u8 *)table + table->entryOffsets[i];
        if (*(s32 *)entry == id) {
            return entry;
        }
    }
    return NULL;
}

typedef struct {
    s16 pos[3];
    u16 flag;
    s16 tc[2];
    u8 color[4];
} Struct_dbvpl_vtx;

void vtxList_getVertexRange(s32, Struct_dbvpl_vtx **, Struct_dbvpl_vtx **);
void aligned8_memcpy(void* dst, void* src, int size);

void dbvpl_copyVertices(s32 arg0, Struct_dbvpl_vtx *dst, s32 arg2, s32 *color) {
    Struct_dbvpl_vtx *start;
    Struct_dbvpl_vtx *v;
    Struct_dbvpl_vtx *end;
    Struct_dbvpl_vtx *d;
    s32 i;
    u32 idx;

    vtxList_getVertexRange(arg2, &start, &end);
    for (v = start; v < end; v++) {
        idx = v->flag & 0x7FFF;
        if (idx != 0x7FFF) {
            d = &dst[idx];
            if (!((color[0] == 0xFF) && (color[1] == 0xFF) && (color[2] == 0xFF))) {
                for (i = 0; i != 3; i++) {
                    v->color[i] = (v->color[i] * color[i]) >> 8;
                }
            }
            aligned8_memcpy(d, v, 0x10);
            d->flag &= 0x8000;
            d->flag |= (v - start) & 0x7FFF;
        }
    }
}
