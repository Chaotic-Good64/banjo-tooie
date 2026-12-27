#include "common.h"

typedef struct {
    s16 unk0;
    s16 vtx_count;
    s16 vertices[1];
} DbMesh1;
typedef struct {
    s16 count;
    DbMesh1 data[1];
} DbMeshList1;


s32 dbid_getMeshRangeCount(DbMeshList1 *list, s32 mesh_id) {
    DbMesh1 *mesh = list->data;
    s32 i;
    for (i = 0; i < list->count; i++) {
        if (mesh->unk0 == mesh_id) {
            s32 ranges = 0;
            s32 j;
            for (j = 1; j < mesh->vtx_count; j++) {
                if (mesh->vertices[j] != mesh->vertices[j - 1] + 1) {
                    ranges++;
                }
            }
            return ranges + 1;
        }
        mesh = (DbMesh1 *)((s16 *)mesh + mesh->vtx_count + 2);
    }
    return 0;
}

s32 meshList_getVtxCount(DbMeshList1 *this) {
    int i;
    s32 vertex_count = 0;
    DbMesh1 *mesh = this->data;
    for (i = 0; i < this->count; ++i) {
        vertex_count += mesh->vtx_count;
        mesh = (DbMesh1 *) &mesh->vertices[mesh->vtx_count];
    }
    return vertex_count;
}

typedef struct {
    s16 unk0;
    s16 vtx_count;
    s16 vertices[1];
} DbMesh;

DbMesh *meshList_getMesh(s32 arg0, s32 mesh_id) {
    int i;
    DbMesh *mesh = (DbMesh *) (arg0 + 2);
    for (i = 0; i < *(s16 *) arg0; i++) {
        if (mesh->unk0 == mesh_id) {
            return mesh;
        }
        mesh = (DbMesh *) &mesh->vertices[mesh->vtx_count];
    }
    return NULL;
}

DbMesh *meshList_getMesh(s32, s32);

s32 meshList_meshContainsVtx(s32 this, s32 mesh_id, u16 *vtx_id) {
    int i;
    DbMesh *mesh = meshList_getMesh(this, mesh_id);

    if (mesh) {
        for (i = 0; i < mesh->vtx_count; i++) {
            if (mesh->vertices[i] == *vtx_id) {
                return TRUE;
            }
        }
    }
    return FALSE;
}
