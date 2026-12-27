#include "common.h"
#include "core2/1E7F220.h"

typedef struct {
    s16 map;
    s16 id;
    s16 near[3];
    s16 medium[3];
    s16 far[3];
} CameraNodeType4Vectors;
extern CameraNodeType4Vectors *D_801270F0;

CameraNodeType4Vectors *camera_findNodeVectors(s32 id) {
    s32 map = map_getCurrent();
    s32 i;
    for (i = 0; D_801270F0[i].map != 0; i++) {
        if (map == D_801270F0[i].map && id == D_801270F0[i].id) {
            return &D_801270F0[i];
        }
    }
    return &D_801270F0[i];
}


void camera_getNodeVectors(s32 id, s32 *vec11, s32 *vec12, s32 *vec13, s32 *vec21, s32 *vec22, s32 *vec23, s32 *vec31, s32 *vec32, s32 *vec33) {
    CameraNodeType4Vectors *entry = camera_findNodeVectors(id);

    *vec11 = entry->near[0];
    *vec12 = entry->near[1];
    *vec13 = entry->near[2];
    *vec21 = entry->medium[0];
    *vec22 = entry->medium[1];
    *vec23 = entry->medium[2];
    *vec31 = entry->far[0];
    *vec32 = entry->far[1];
    *vec33 = entry->far[2];
}

typedef struct {
    s32 map;
    CameraNodeType4Vectors *vectors;
} Struct_80119BD8;

extern u8 D_8012762C;
extern CameraNodeType4Vectors D_80119BC0[];
extern Struct_80119BD8 D_80119BD8[];

void camera_loadNodeVectors(void) {
    s32 map;
    s32 i;

    map = D_8012762C;
    D_801270F0 = D_80119BC0;
    for (i = 0; D_80119BD8[i].map != 0; i++) {
        if (map == D_80119BD8[i].map) {
            D_801270F0 = D_80119BD8[i].vectors;
        }
    }
}
