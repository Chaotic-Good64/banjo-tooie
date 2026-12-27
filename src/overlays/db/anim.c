#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6[1];
} Struct_dbanim_0_entry;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4[1];
} Struct_dbanim_0;

typedef struct {
    s8 x;
    s8 y;
    s8 z;
    s8 pad3;
} Struct_dbanim_normal;

void *animMtxList_getBoneMtx(s32, s32);
void mlMtx_rotateNormals(s16 *, void *, f32 *, s32);
void mlMtx_transformVec3sArray(void *, s16 *, s16 *, s32);
Vtx *vtxList_getVertices(s32);
s32 vtxList_getVertexCount(s32);
s16 *vtxList_getScratchBuffer(s32, s32);

void dbanim_updateVertices(Struct_dbanim_0 *arg0, s32 arg1, s32 arg2) {
    Vtx *vtx;
    Struct_dbanim_0_entry *entry;
    s16 *var_s0;
    s16 *var_a0;
    s16 *coords;
    Vtx *v;
    s32 i;

    vtx = vtxList_getVertices(arg1);
    entry = (Struct_dbanim_0_entry *)arg0->unk4;
    for (i = 0; i < arg0->unk2; i++) {
        var_s0 = vtxList_getScratchBuffer(4, entry->unk2);
        coords = entry->unk6;
        mlMtx_transformVec3sArray(animMtxList_getBoneMtx(arg2, entry->unk0), coords, var_s0, entry->unk2);
        var_a0 = coords;
        var_a0 += entry->unk2 * 3;
        if (arg0->unk0) {
            var_a0 += entry->unk4 * 2;
        }
        while (*var_a0 >= -1) {
            if (*var_a0 == -1) {
                var_s0 += 3;
            } else {
                v = &vtx[*var_a0];
                v->v.ob[0] = var_s0[0];
                v->v.ob[1] = var_s0[1];
                v->v.ob[2] = var_s0[2];
            }
            var_a0++;
        }
        entry = (Struct_dbanim_0_entry *)(var_a0 + 1);
    }
    osWritebackDCache(vtx, vtxList_getVertexCount(arg1) * sizeof(Vtx));
}

void dbanim_applyBoneVertices(Struct_dbanim_0 *arg0, s32 arg1, s32 arg2, Struct_dbanim_normal *normals) {
    Vtx *vtx;
    Struct_dbanim_0_entry *entry;
    s16 *positions;
    f32 *rotated;
    s16 *list;
    s16 *coords;
    Vtx *v;
    Struct_dbanim_normal *normal;
    s32 count;
    s32 i;

    vtx = vtxList_getVertices(arg1);
    entry = (Struct_dbanim_0_entry *)arg0->unk4;
    for (i = 0; i < arg0->unk2; i++) {
        positions = vtxList_getScratchBuffer(4, entry->unk2);
        coords = entry->unk6;
        mlMtx_transformVec3sArray(animMtxList_getBoneMtx(arg2, entry->unk0), coords, positions, entry->unk2);
        list = coords; list += entry->unk2 * 3;
        rotated = (f32 *)vtxList_getScratchBuffer(2, entry->unk4);
        mlMtx_rotateNormals(list, animMtxList_getBoneMtx(arg2, entry->unk0), rotated, entry->unk4);
        list += entry->unk4 * 2;
        while (*list >= -1) {
            if (*list == -1) {
                positions += 3;
            } else {
                v = &vtx[*list];
                v->v.ob[0] = positions[0];
                v->v.ob[1] = positions[1];
                v->v.ob[2] = positions[2];
                normal = &normals[*list];
                normal->x = *rotated++ * 127.0f;
                normal->y = *rotated++ * 127.0f;
                normal->z = *rotated++ * 127.0f;
            }
            list++;
        }
        entry = (Struct_dbanim_0_entry *)(list + 1);
    }
    count = vtxList_getVertexCount(arg1);
    osWritebackDCache(vtx, count * sizeof(Vtx));
    osWritebackDCache(normals, count * sizeof(Struct_dbanim_normal));
}
