#include "common.h"

typedef struct {
    s16 start;
    s16 count;
} GlIdRange;

typedef struct {
    s16 id;
    s16 rangeCount;
    s32 size;
    GlIdRange ranges[1];
} GlIdGroup;

typedef struct {
    u8 pad0[4];
    s32 groupCount;
    u8 pad8[0xC];
    s32 unk14;
    s32 unk18;
    GlIdGroup groups[1];
} GlIdHeader;

typedef void (*GlIdRangeCallback)(s32, Vtx *, Vtx *, s32, void *);

Vtx *vtxList_getVertices(s32);

void glid_applyRangeCallbacks(GlIdHeader *arg0, s32 id, GlIdRangeCallback callback, void *arg3) {
    s32 i;
    Vtx *base;
    GlIdGroup *group;
    GlIdRange *range;
    GlIdRange *rangeEnd;
    Vtx *out;

    base = vtxList_getVertices(arg0->unk14);
    group = arg0->groups;
    for (i = 0; i < arg0->groupCount; i++) {
        if (id == group->id) {
            rangeEnd = group->rangeCount + group->ranges;
            out = (Vtx *)rangeEnd;
            for (range = group->ranges; range < rangeEnd; range++) {
                callback(group->id, out, &base[range->start], range->count, arg3);
                out += range->count;
            }
            return;
        }
        group = (GlIdGroup *)((u8 *)group + group->size);
    }
}

typedef void (*GlIdPairCallback)(Vtx *, Vtx *, Vtx *, s32, void *);

void glid_applyPairedVertexRanges(GlIdHeader *arg0, s32 id, GlIdPairCallback callback, void *arg3) {
    s32 i;
    Vtx *base;
    Vtx *base2;
    GlIdGroup *group;
    GlIdRange *range;
    GlIdRange *rangeEnd;
    Vtx *out;
    Vtx *vtx;

    base = vtxList_getVertices(arg0->unk14);
    base2 = vtxList_getVertices(arg0->unk18);
    group = arg0->groups;
    for (i = 0; i < arg0->groupCount; i++) {
        if (id == group->id) {
            rangeEnd = group->rangeCount + group->ranges;
            out = (Vtx *)rangeEnd;
            for (range = group->ranges; range < rangeEnd; range++) {
                vtx = &base[range->start];
                callback(out, vtx, &base2[range->start], range->count, arg3);
                out += range->count;
            }
            return;
        }
        group = (GlIdGroup *)((u8 *)group + group->size);
    }
}

typedef void (*GlIdCallback)(s32, Vtx *, Vtx *, void *);

void glid_applyVertexCallbacks(GlIdHeader *arg0, s32 id, GlIdCallback callback, void *arg3) {
    s32 i;
    Vtx *base;
    GlIdGroup *group;
    GlIdRange *range;
    GlIdRange *rangeEnd;
    Vtx *out;
    Vtx *vtx;
    Vtx *vtxEnd;

    base = vtxList_getVertices(arg0->unk14);
    group = arg0->groups;
    for (i = 0; i < arg0->groupCount; i++) {
        if (id == group->id) {
            rangeEnd = group->rangeCount + group->ranges;
            out = (Vtx *)rangeEnd;
            for (range = group->ranges; range < rangeEnd; range++) {
                vtx = &base[range->start];
                vtxEnd = &vtx[range->count];
                for (; vtx < vtxEnd; vtx++) {
                    callback(group->id, out, vtx, arg3);
                    out++;
                }
            }
            return;
        }
        group = (GlIdGroup *)((u8 *)group + group->size);
    }
}

void *asset_load(s32);
s32 *_dbvtxnormal_get(void *, s32);
void *modelbin_getVtxNormalList(void *);

typedef void (*GlIdNormalCallback)(Vtx *, Vtx *, void *, s32 *);

void glid_applyNormalCallbacks(GlIdHeader *arg0, s32 id, GlIdNormalCallback callback, void *arg3) {
    Vtx *base;
    s32 i;
    GlIdGroup *group;
    GlIdRange *range;
    GlIdRange *rangeEnd;
    Vtx *out;
    Vtx *vtx;
    Vtx *vtxEnd;
    s32 *normal;
    void *normals;

    base = vtxList_getVertices(arg0->unk14);
    normals = modelbin_getVtxNormalList(asset_load(*(s32 *)arg0->pad0));
    group = arg0->groups;
    for (i = 0; i < arg0->groupCount; i++) {
        if (id == group->id) {
            rangeEnd = group->rangeCount + group->ranges;
            out = (Vtx *)rangeEnd;
            for (range = group->ranges; range < rangeEnd; range++) {
                vtx = &base[range->start];
                vtxEnd = &vtx[range->count];
                normal = _dbvtxnormal_get(normals, range->start);
                for (; vtx < vtxEnd; vtx++) {
                    callback(out, vtx, arg3, normal);
                    out++;
                    normal++;
                }
            }
            return;
        }
        group = (GlIdGroup *)((u8 *)group + group->size);
    }
}

void glid_applyAllVertexCallbacks(GlIdHeader *arg0, GlIdCallback callback, void *arg2) {
    s32 pad[4];
    s32 i;
    Vtx *base;
    GlIdGroup *group;
    GlIdRange *range;
    GlIdRange *rangeEnd;
    Vtx *out;
    Vtx *vtx;
    Vtx *vtxEnd;

    base = vtxList_getVertices(arg0->unk14);
    group = arg0->groups;
    for (i = 0; i < arg0->groupCount; i++) {
        rangeEnd = group->rangeCount + group->ranges;
        out = (Vtx *)rangeEnd;
        for (range = group->ranges; range < rangeEnd; range++) {
            vtx = &base[range->start];
            vtxEnd = &vtx[range->count];
            for (; vtx < vtxEnd; vtx++) {
                callback(group->id, out, vtx, arg2);
                out++;
            }
        }
        group = (GlIdGroup *)((u8 *)group + group->size);
    }
}

void glid_setVertexList(u8 *arg0, s32 arg1) {
    *(s32 *)(arg0 + 0x14) = arg1;
}

void glid_setSecondaryVertexList(u8 *arg0, s32 arg1) {
    *(s32 *)(arg0 + 0x18) = arg1;
}
