#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4[1];
} Struct_glidmake_2_mesh;

typedef struct {
    s32 unk0;
    u8 pad4[0x10];
    s32 unk14;
} Struct_glidmake_2;

typedef struct {
    u8 pad0[0x2];
    s16 unk2;
} Struct_gl_idmake_temp_v0;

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
    s32 unk0;
    s32 groupCount;
    f32 unk8[3];
    s32 unk14;
    s32 unk18;
    GlIdGroup groups[1];
} GlIdHeader;

typedef struct {
    s16 count;
    Struct_glidmake_2_mesh meshes[1];
} Struct_glidmake_meshList;

typedef struct {
    u8 pad0[0x18];
    Vtx entries[1];
} Struct_glidmake_vtxList;

void *modelbin_getVtxList(void *);
s32 _meshList_getVtxCount(void *);
s32 _dbid_getMeshRangeCount(void *, s32);
void aligned4_memcpy(void *, void *, s32);
void *_meshList_getMesh(void *, s32);
void *asset_load(s32);
void *modelbin_getTextureAnimationList(void *);
void *heap_alloc(s32);
void ml_vec3f_copy(f32 *, f32 *);
void ml_vec3f_clear(f32 vec[3]);
s32 ml_vec3f_is_zero(s32);

s32 glidmake_getMeshOffset(s32 arg0);
void model_getMeshCenter(s32 this, s32 mesh_id, s16 dst[3]);
void glidmake_getMeshBounds(s32 arg0, s32 arg1, s16 *arg2, s16 *arg3);

s32 glidmake_getMeshOffset(s32 arg0)
{
  s32 sp18;
  s32 temp_a0;
  s32 var_v1;
 do { temp_a0 = arg0 + 8; } while (0);
  sp18 = temp_a0;
  if (ml_vec3f_is_zero(temp_a0) != 0)
  {
    var_v1 = 0;
  }
  else
  {
    var_v1 = temp_a0;
  }
  return var_v1;
}

void model_getMeshCenter(s32 this, s32 mesh_id, s16 dst[3]) {
    s16 min[3];
    s16 max[3];

    glidmake_getMeshBounds(this, mesh_id, min, max);
    dst[0] = (min[0] + max[0]) / 2;
    dst[1] = (min[1] + max[1]) / 2;
    dst[2] = (min[2] + max[2]) / 2;
}

void glidmake_getMeshCount(s32 *arg0) {
    modelbin_getTextureAnimationList(asset_load(*arg0));
}

void glidmake_getMeshBounds(s32 arg0, s32 arg1, s16 *arg2, s16 *arg3) {
    Vtx *vtx;
    Vtx *v;
    Struct_glidmake_2_mesh *mesh;
    s16 *idx;
    s16 *end;
    s32 j;
    s32 offset;

    ml_vec3s_clear(arg2);
    ml_vec3s_clear(arg3);
    mesh = (Struct_glidmake_2_mesh *)_meshList_getMesh(modelbin_getTextureAnimationList(asset_load(((Struct_glidmake_2 *)arg0)->unk0)), arg1);
    if (mesh == NULL) {
        return;
    }
    vtx = (Vtx *)vtxList_getVertices(((Struct_glidmake_2 *)arg0)->unk14);
    end = mesh->unk2 + mesh->unk4;
    for (idx = mesh->unk4; idx < end; idx++) {
        v = &vtx[*idx];
        for (j = 0; j < 3; j++) {
            if (idx == mesh->unk4) {
                arg2[j] = arg3[j] = v->v.ob[j];
            } else {
                arg2[j] = (v->v.ob[j] < arg2[j]) ? v->v.ob[j] : arg2[j];
                arg3[j] = (arg3[j] < v->v.ob[j]) ? v->v.ob[j] : arg3[j];
            }
        }
    }
    offset = glidmake_getMeshOffset(arg0);
    if (offset != 0) {
        ml_vec3s_add_3f(arg2, offset);
        ml_vec3s_add_3f(arg3, offset);
    }
}

s16 glidmake_getMeshVertexCount(s32 *arg0, s32 arg1) {
    s16 var_v1;
    Struct_gl_idmake_temp_v0 *temp_v0;

    temp_v0 = _meshList_getMesh(modelbin_getTextureAnimationList(asset_load(*arg0)), arg1);
    if (temp_v0 != NULL) {
        var_v1 = temp_v0->unk2;
    } else {
        var_v1 = 0;
    }
    return var_v1;
}

void glidmake_freeRecord(void* arg0) 
{
    heap_free(arg0);
}

GlIdHeader *glidmake_createModelMeshData(s32 modelId, f32 *offset) {
    Struct_glidmake_meshList *list;
    Struct_glidmake_vtxList *vertices;
    GlIdHeader *header;
    void *model;
    Struct_glidmake_2_mesh *mesh;
    GlIdGroup *group;
    s32 size;
    s32 i;
    s32 j;
    s32 count;
    s32 start;
    GlIdRange *range;
    Vtx *out;

    model = asset_load(modelId);
    list = modelbin_getTextureAnimationList(model);
    if (list == NULL) {
        return NULL;
    }
    vertices = modelbin_getVtxList(model);
    size = _meshList_getVtxCount(list) * sizeof(Vtx) + list->count * 8 + 0x1C;
    mesh = list->meshes;
    for (i = 0; i < list->count; i++) {
        size += _dbid_getMeshRangeCount(list, mesh->unk0) * sizeof(GlIdRange);
        mesh = (Struct_glidmake_2_mesh *)(mesh->unk4 + mesh->unk2);
    }
    header = heap_alloc(size);
    header->unk0 = modelId;
    header->groupCount = list->count;
    if (offset != NULL) {
        ml_vec3f_copy(header->unk8, offset);
    } else {
        ml_vec3f_clear(header->unk8);
    }
    header->unk14 = (s32)vertices;
    header->unk18 = 0;
    group = header->groups;
    mesh = list->meshes;
    for (i = 0; i < list->count; i++) {
        group->id = mesh->unk0;
        group->rangeCount = _dbid_getMeshRangeCount(list, mesh->unk0);
        range = group->ranges;
        out = (Vtx *)(group->rangeCount + group->ranges);
        start = mesh->unk4[0];
        count = 1;
        aligned4_memcpy(out, start + vertices->entries, sizeof(Vtx));
        out++;
        for (j = 1; j < mesh->unk2; j++) {
            if (mesh->unk4[j] != mesh->unk4[j - 1] + 1) {
                range->start = start;
                range->count = count;
                count = 0;
                range++;
                start = mesh->unk4[j];
            }
            aligned4_memcpy(out, mesh->unk4[j] + vertices->entries, sizeof(Vtx));
            out++;
            count++;
        }
        range->start = start;
        range->count = count;
        group->size = (u8 *)out - (u8 *)group;
        mesh = (Struct_glidmake_2_mesh *)(mesh->unk4 + mesh->unk2);
        group = (GlIdGroup *)out;
    }
    return header;
}
