#include "common.h"
#include "AssetStructs.h"

typedef struct {
    s16 ob[3];
    s16 flag;
    s16 tc[2];
    u8 cn[4];
} Struct_dbmorph_vertex;
typedef struct {
    s16 count;
    s16 pad2;
    Struct_dbmorph_vertex vertices[1];
} Struct_dbmorph_target;
typedef struct {
    s16 unk0;
    u8 id;
    u8 targetCount;
    s16 firstVertex;
    s16 vertexCount;
    s32 size;
    Struct_dbmorph_target targets[1];
} Struct_dbmorph_entry;
typedef struct {
    s16 count;
    s16 unk2;
    Struct_dbmorph_entry entries[1];
} Struct_dbmorph;
typedef struct {
    u8 pad0[0x16];
    u16 unk16_1 : 15;
    u16 unk16_0 : 1;
} Struct_dbmorph_vertexStore;


Vtx *vtxList_getVertices(VertexStore *);
void aligned4_memcpy(void *, void *, s32);
void *animMtxList_getBoneMtx(s32, s32);
s16 *vtxList_getScratchBuffer(s32, s32, Vtx *);
void mlMtx_transformVec3sArray(void *, s16 *, s16 *, s32);

Struct_dbmorph_entry *dbmorph_findEntry(Struct_dbmorph *arg0, s32 id);

Struct_dbmorph_entry *dbmorph_findEntry(Struct_dbmorph *arg0, s32 id) {
    Struct_dbmorph_entry *entry = arg0->entries;
    s32 i;

    for (i = 0; i < arg0->count; i++) {
        if (entry->id == id) {
            return entry;
        }
        entry = (Struct_dbmorph_entry *)((u8 *)entry + entry->size);
    }
    return NULL;
}

s16 dbmorph_entrypoint_0(Struct_dbmorph *arg0) {
    return arg0->unk2;
}

s16 dbmorph_getEntryCount(Struct_dbmorph *arg0) {
    return arg0->count;
}

u8 dbmorph_getTargetCount(Struct_dbmorph *arg0, s32 id) {
    return dbmorph_findEntry(arg0, id)->targetCount;
}

void dbmorph_applyTargets(Struct_dbmorph *arg0, VertexStore *arg1, VertexStore *arg2, s32 id, f32 *weights) {
    Vtx *dstVertices;
    Vtx *srcVertices;
    Vtx *dst;
    Vtx *src;
    Struct_dbmorph_vertex *delta;
    Struct_dbmorph_target *target;
    s16 *index;
    s32 i;
    Struct_dbmorph_entry *entry;
    s32 isChanged;
    f32 weight;
    s16 x;
    s16 y;
    s16 z;
    s32 r;
    s32 g;
    s32 b;
    s32 a;
    s16 s;
    s16 t;

    isChanged = ((Struct_dbmorph_vertexStore *)arg1)->unk16_0;
    entry = dbmorph_findEntry(arg0, id);
    srcVertices = vtxList_getVertices(arg2);
    dstVertices = vtxList_getVertices(arg1);
    src = entry->firstVertex + srcVertices;
    dst = entry->firstVertex + dstVertices;
    if (isChanged) {
        for (i = entry->vertexCount; i != 0; dst++, src++) {
            if (src->v.flag & 0x4000) {
                aligned4_memcpy(dst, src, sizeof(Vtx));
                i--;
            }
        }
        isChanged = FALSE;
    }
    target = entry->targets;
    for (i = 0; i < entry->targetCount; i++) {
        weight = *weights++;
        if (weight != 0.0f) {
            delta = target->vertices;
            index = (s16 *)(target->count + target->vertices);
            x = delta->ob[0] * weight;
            y = delta->ob[1] * weight;
            z = delta->ob[2] * weight;
            r = delta->cn[0];
            g = delta->cn[1];
            b = delta->cn[2];
            a = delta->cn[3];
            s = delta->tc[0] * weight;
            t = delta->tc[1] * weight;
            isChanged = TRUE;
            while (*index >= -1) {
                if (*index == -1) {
                    delta++;
                    x = delta->ob[0] * weight;
                    y = delta->ob[1] * weight;
                    z = delta->ob[2] * weight;
                    r = delta->cn[0];
                    g = delta->cn[1];
                    b = delta->cn[2];
                    a = delta->cn[3];
                    s = delta->tc[0] * weight;
                    t = delta->tc[1] * weight;
                } else {
                    dst = &dstVertices[*index];
                    src = &srcVertices[*index];
                    dst->v.ob[0] += x;
                    dst->v.ob[1] += y;
                    dst->v.ob[2] += z;
                    dst->v.tc[0] += s;
                    dst->v.tc[1] += t;
                    dst->v.cn[0] += (r - src->v.cn[0]) * weight;
                    dst->v.cn[1] += (g - src->v.cn[1]) * weight;
                    dst->v.cn[2] += (b - src->v.cn[2]) * weight;
                    dst->v.cn[3] += (a - src->v.cn[3]) * weight;
                }
                index++;
            }
            index++;
        } else {
            index = (s16 *)&target->vertices[target->count];
            while (*index++ != -2) {}
        }
        if ((s32)index & 3) {
            index++;
        }
        target = (Struct_dbmorph_target *)index;
    }
    ((Struct_dbmorph_vertexStore *)arg1)->unk16_0 = isChanged;
}

void dbmorph_transformVertices(Struct_dbmorph *arg0, VertexStore *arg1, VertexStore *arg2, s32 id, s32 arg4) {
    s32 remaining;
    s16 *dst;
    s16 *buffer;
    s32 count;
    Vtx *verts;
    Vtx *vtx;
    Struct_dbmorph_entry *entry;

    entry = dbmorph_findEntry(arg0, id);
    count = entry->vertexCount;
    verts = vtxList_getVertices(arg1);
    if (arg1->unk16 & 1) {
        vtx = entry->firstVertex + verts;
    } else {
        vtx = vtxList_getVertices(arg2) + entry->firstVertex;
    }
    buffer = vtxList_getScratchBuffer(4, count, vtx);
    for (dst = buffer, remaining = count; remaining != 0; vtx++) {
        if (vtx->v.flag & 0x4000) {
            dst[0] = vtx->v.ob[0];
            dst[1] = vtx->v.ob[1];
            dst[2] = vtx->v.ob[2];
            dst += 3;
            remaining--;
        }
    }
    remaining = count;
    mlMtx_transformVec3sArray(animMtxList_getBoneMtx(arg4, entry->unk0), buffer, buffer, count);
    dst = buffer;
    for (vtx = entry->firstVertex + verts; remaining != 0; vtx++) {
        if (vtx->v.flag & 0x4000) {
            vtx->v.ob[0] = dst[0];
            vtx->v.ob[1] = dst[1];
            vtx->v.ob[2] = dst[2];
            dst += 3;
            remaining--;
        }
    }
}
