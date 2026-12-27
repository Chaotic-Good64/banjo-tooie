#include "common.h"

// The map model's triangles are sorted into cubes ("cells"); each cell is a range of triangles.
typedef struct {
    u16 start_tri;
    u16 tri_count;
} CollisionCell;

typedef struct {
    u16 vtx[3];
    u16 unk6;
    s32 flags;
} CollisionTri;

typedef struct {
    s16 min[3];
    s16 max[3];
    u16 stride_y;
    u16 stride_z;
    u16 geo_count;
    s16 cube_scale;
    u16 tri_count;
    u16 pad16;
    CollisionCell data[1];
} CollisionList;

typedef struct {
    u8 pad0[0x14];
    u16 global_norm;
    u8 pad16[0x2];
    Vtx vtx[1];
} VertexList;

// A triangle near the moving sphere, with its edges and normal worked out once.
typedef struct {
    f32 edge_ab[3];
    f32 edge_ac[3];
    f32 normal[3];
    CollisionTri *tri;
    f32 coord[3][3];
} ActiveTri;

typedef struct ActiveTriChunk {
    struct ActiveTriChunk *prev;
    struct ActiveTriChunk *next;
    s32 unk8;
    s32 capacity;
    ActiveTri entries[1]; // capacity of them
} ActiveTriChunk;

// Triangles that collision_getTrianglesInBounds already returned.
typedef struct {
    s16 coord[3][3];
    s16 pad12;
} FoundTri;

typedef struct {
    FoundTri tris[64];
    FoundTri *end;
} Struct_80127990;

extern ActiveTriChunk *D_8012798C;
extern Struct_80127990 D_80127990;

f32 sqrtf(f32);
f32 mlAbsF(f32);
void ml_vec3f_clear(f32 vec[3]);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
void ml_vec3f_add(f32[3], f32[3]);
void ml_vec3f_assign_value(f32 dst[3], f32 x, f32 y, f32 z);
void ml_vec3f_normalizeMagnitude(f32[3]);
void ml_vec3f_getNormalized(f32[3], f32[3]);
void ml_getdiff_vec3f(f32 dst[3], f32 a[3], f32 b[3]);
void ml_vec3f_cross_product(f32 dst[3], f32 a[3], f32 b[3]);
f32 ml_vec3f_dot_product(f32 a[3], f32 b[3]);
f32 ml_vec3f_distance_sq(f32 a[3], f32 b[3]);
f32 ml_vec3f_magnitude_sq(f32[3]);
void ml_vec3s_to_vec3f(f32 dst[3], s16 src[3]);
void ml_vec3s_to_vec3i(s32 dst[3], s16 src[3]);
void ml_getdiff_vec3i(s32[3], s32[3], s32[3]);
void ml_vec3i_cross_product(f32 dst[3], s32 a[3], s32 b[3]);
Vtx *vtxList_getVertices(VertexList *);

void collision_getCellCoords(CollisionList *list, s32 arg1[3], f32 arg2[3]) {
    s32 i;

    if (list->cube_scale == 0) {
        arg1[0] = arg1[1] = arg1[2] = 0;
        return;
    }
    for (i = 0; i < 3; i++) {
        arg1[i] = (arg2[i] >= 0) ? (s32) arg2[i] / list->cube_scale : (s32) arg2[i] / list->cube_scale - 1;
        if (arg1[i] < list->min[i]) {
            arg1[i] = list->min[i];
        }
        if (arg1[i] > list->max[i]) {
            arg1[i] = list->max[i];
        }
    }
}

extern f32 D_80127938[3][3];

// D_80127938 is followed by one RGBA colour per triangle vertex.
typedef struct {
    f32 pos[3][3];
    f32 color[3][4];
} Struct_80127938;

void collision_setTriangleVertices(CollisionTri *tri, VertexList *arg1) {
    s32 i;
    s32 j;
    Vtx *vtx;
    Vtx *vertices;

    if (tri != NULL) {
        vertices = arg1->vtx;
        for (i = 0; i < 3; i++) {
            vtx = &vertices[tri->vtx[i]];
            ml_vec3s_to_vec3f(((Struct_80127938 *)D_80127938)->pos[i], vtx->v.ob);
            for (j = 0; j < 4; j++) {
                ((Struct_80127938 *)D_80127938)->color[i][j] = vtx->v.cn[j];
            }
        }
    }
}

typedef struct {
    CollisionCell *geos[100];
    CollisionCell **end;
} Struct_801277A0;

extern Struct_801277A0 D_801277A0;

void collision_getCellsInBounds(CollisionList *list, f32 arg1[3], f32 arg2[3], CollisionCell ***arg3, CollisionCell ***arg4) {
    s32 sp44[3];
    s32 sp38[3];
    s32 pad[2];
    s32 i;
    s32 x;
    s32 y;
    s32 z;

    if (list->cube_scale == 0) {
        D_801277A0.end = D_801277A0.geos;
        *D_801277A0.end++ = list->data;
        *arg3 = D_801277A0.geos;
        *arg4 = D_801277A0.end;
        return;
    }
    for (i = 0; i < 3; i++) {
        sp44[i] = (arg1[i] >= 0) ? (s32) arg1[i] / list->cube_scale : (s32) arg1[i] / list->cube_scale - 1;
        sp38[i] = (arg2[i] >= 0) ? (s32) arg2[i] / list->cube_scale : (s32) arg2[i] / list->cube_scale - 1;
        if (sp44[i] < list->min[i]) {
            sp44[i] = list->min[i];
        }
        if (sp44[i] > list->max[i]) {
            sp44[i] = list->max[i];
        }
        if (sp38[i] < list->min[i]) {
            sp38[i] = list->min[i];
        }
        if (sp38[i] > list->max[i]) {
            sp38[i] = list->max[i];
        }
        sp44[i] -= list->min[i];
        sp38[i] -= list->min[i];
    }
    D_801277A0.end = D_801277A0.geos;
    for (z = sp44[2]; z <= sp38[2]; z++) {
        for (y = sp44[1]; y <= sp38[1]; y++) {
            for (x = sp44[0]; x <= sp38[0]; x++) {
                if (D_801277A0.end < &D_801277A0.geos[100]) {
                    *D_801277A0.end = list->stride_z * z + list->data + x + y * list->stride_y;
                    D_801277A0.end++;
                }
            }
        }
    }
    *arg3 = D_801277A0.geos;
    *arg4 = D_801277A0.end;
}

void collision_getCellsInIntegerBounds(CollisionList *list, s32 arg1[3], s32 arg2[3], CollisionCell ***arg3, CollisionCell ***arg4) {
    s32 sp44[3];
    s32 sp38[3];
    s32 pad[2];
    s32 i;
    s32 x;
    s32 y;
    s32 z;

    if (list->cube_scale == 0) {
        D_801277A0.end = D_801277A0.geos;
        *D_801277A0.end++ = list->data;
        *arg3 = D_801277A0.geos;
        *arg4 = D_801277A0.end;
        return;
    }
    for (i = 0; i < 3; i++) {
        sp44[i] = (arg1[i] >= 0) ? arg1[i] / list->cube_scale : arg1[i] / list->cube_scale - 1;
        sp38[i] = (arg2[i] >= 0) ? arg2[i] / list->cube_scale : arg2[i] / list->cube_scale - 1;
        if (sp44[i] < list->min[i]) {
            sp44[i] = list->min[i];
        }
        if (sp44[i] > list->max[i]) {
            sp44[i] = list->max[i];
        }
        if (sp38[i] < list->min[i]) {
            sp38[i] = list->min[i];
        }
        if (sp38[i] > list->max[i]) {
            sp38[i] = list->max[i];
        }
        sp44[i] -= list->min[i];
        sp38[i] -= list->min[i];
    }
    D_801277A0.end = D_801277A0.geos;
    for (z = sp44[2]; z <= sp38[2]; z++) {
        for (y = sp44[1]; y <= sp38[1]; y++) {
            for (x = sp44[0]; x <= sp38[0]; x++) {
                if (D_801277A0.end < &D_801277A0.geos[100]) {
                    *D_801277A0.end = list->stride_z * z + list->data + x + y * list->stride_y;
                    D_801277A0.end++;
                }
            }
        }
    }
    *arg3 = D_801277A0.geos;
    *arg4 = D_801277A0.end;
}

void collision_getTriangleColors(u8 arg0[3][4]) {
    s32 i;
    s32 j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            arg0[i][j] = ((Struct_80127938 *)D_80127938)->color[i][j];
        }
    }
}

void collision_getTrianglePositions(f32 arg0[3][3]) {
    s32 i;

    for (i = 0; i < 3; i++) {
        ml_vec3f_copy(arg0[i], D_80127938[i]);
    }
}

s32 collision_countFlaggedTriangles(CollisionList *this) {
    CollisionTri *tri_start, *tri_end, *i_tri;
    s32 count;
    count = 0;
    tri_start = (CollisionTri *) (this->geo_count + this->data);
    tri_end = tri_start + this->tri_count;
    for (i_tri = tri_start; i_tri < tri_end; i_tri++) {
        if (i_tri->flags & 0x20020) {
            count++;
        }
    }
    return count;
}

u16 func_800AADE4(VertexList *obj) {
    return obj->global_norm;
}


s32 collision_isPointNearSegment(f32 arg0[3], f32 arg1[3], f32 arg2[3], f32 arg3) {
    f32 sp3C[3];
    f32 sp30[3];
    f32 sp24[3];
    f32 temp_f0;
    f32 temp_f2;

    ml_getdiff_vec3f(sp3C, arg1, arg0);
    temp_f0 = ml_vec3f_magnitude_sq(sp3C);
    if (temp_f0 < 0.01f) {
        return ml_vec3f_distance_sq(arg0, arg2) < arg3;
    }
    temp_f2 = 1.0f / sqrtf(temp_f0);
    sp3C[0] *= temp_f2;
    sp3C[1] *= temp_f2;
    sp3C[2] *= temp_f2;
    ml_getdiff_vec3f(sp30, arg2, arg0);
    ml_vec3f_cross_product(sp24, sp30, sp3C);
    return ml_vec3f_magnitude_sq(sp24) < arg3;
}

s32 collision_isSegmentNearSphere(f32 arg0[3], f32 arg1, f32 arg2[3], f32 arg3[3]) {
    f32 sp3C[3];
    f32 pad;
    f32 sp34;
    f32 temp_f0;
    f32 temp_f20;

    temp_f20 = arg1 * arg1;
    if (!collision_isPointNearSegment(arg2, arg3, arg0, temp_f20)) {
        return 0;
    }
    ml_vec3f_assign_value(sp3C, (arg2[0] + arg3[0]) * 0.5f, (arg2[1] + arg3[1]) * 0.5f, (arg2[2] + arg3[2]) * 0.5f);
    sp34 = ml_vec3f_distance_sq(sp3C, arg0);
    temp_f0 = ml_vec3f_distance_sq(sp3C, arg2);
    if (temp_f0 + temp_f20 + 2.0f * temp_f20 * temp_f0 <= sp34) {
        return 0;
    }
    return 1;
}

void collision_getSegmentBounds(f32 arg0[3], f32 arg1[3], s32 arg2[3], s32 arg3[3], f32 arg4[3]) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (arg0[i] < arg1[i]) {
            arg2[i] = arg0[i];
            arg3[i] = arg1[i];
        } else {
            arg2[i] = arg1[i];
            arg3[i] = arg0[i];
        }
        arg2[i]--;
        arg3[i]++;
    }
    ml_getdiff_vec3f(arg4, arg1, arg0);
}

CollisionTri *func_800AB0BC(CollisionList *list, VertexList *vtx_list, f32 line_start[3], f32 line_end[3], f32 normal[3], s32 flag_filter) {
    s32 i;
    CollisionCell **start_geo;
    CollisionCell **i_geo;
    CollisionCell **end_geo;
    s32 j;
    s32 min_bounds[3];
    s32 max_bounds[3];
    f32 direction[3];
    f32 vtx_radius;
    CollisionTri *hit;
    CollisionTri *start_tri;
    CollisionTri *i_tri;
    CollisionTri *end_tri;
    f32 edge_ab[3];
    f32 edge_ac[3];
    f32 local_start[3];
    f32 local_end[3];
    f32 t;
    f32 point[3];
    f32 a[3];
    f32 b[3];
    f32 start_dot;
    f32 end_dot;
    f32 plane;
    f32 inv;
    f32 u;
    f32 v;
    s32 axis;
    f32 tri_normal[3];
    Vtx *vertices;
    s32 pad;
    f32 coord[3][3];
    s32 pos0;
    s32 pos1;
    s32 pos2;
    s32 pad2;
    Vtx *vtx0;
    Vtx *vtx1;
    Vtx *vtx2;

    hit = NULL;
    vtx_radius = (u32) vtx_list->global_norm;
    collision_getSegmentBounds(line_start, line_end, min_bounds, max_bounds, direction);
    for (i = 0; i < 3; i++) {
        if (max_bounds[i] <= -vtx_radius || min_bounds[i] >= vtx_radius) {
            return NULL;
        }
    }
    collision_getCellsInIntegerBounds(list, min_bounds, max_bounds, &start_geo, &end_geo);
    for (i_geo = start_geo; i_geo < end_geo; i_geo++) {
        start_tri = (CollisionTri *) (list->data + list->geo_count) + (*i_geo)->start_tri;
        end_tri = start_tri + (*i_geo)->tri_count;
        for (i_tri = start_tri; i_tri < end_tri; i_tri++) {
            vertices = vtx_list->vtx;
            if (i_tri->flags & flag_filter) {
                continue;
            }
            vtx0 = &vertices[i_tri->vtx[0]];
            vtx1 = &vertices[i_tri->vtx[1]];
            vtx2 = &vertices[i_tri->vtx[2]];
            // Skip triangles that lie completely on one side of the line's box.
            pos0 = vtx0->v.ob[0];
            pos1 = vtx1->v.ob[0];
            pos2 = vtx2->v.ob[0];
            if (pos0 < min_bounds[0] && pos1 < min_bounds[0] && pos2 < min_bounds[0]) {
                continue;
            }
            if (pos0 > max_bounds[0] && pos1 > max_bounds[0] && pos2 > max_bounds[0]) {
                continue;
            }
            coord[0][0] = pos0;
            coord[1][0] = pos1;
            coord[2][0] = pos2;
            pos0 = vtx0->v.ob[1];
            pos1 = vtx1->v.ob[1];
            pos2 = vtx2->v.ob[1];
            if (pos0 < min_bounds[1] && pos1 < min_bounds[1] && pos2 < min_bounds[1]) {
                continue;
            }
            if (pos0 > max_bounds[1] && pos1 > max_bounds[1] && pos2 > max_bounds[1]) {
                continue;
            }
            coord[0][1] = pos0;
            coord[1][1] = pos1;
            coord[2][1] = pos2;
            pos0 = vtx0->v.ob[2];
            pos1 = vtx1->v.ob[2];
            pos2 = vtx2->v.ob[2];
            if (pos0 < min_bounds[2] && pos1 < min_bounds[2] && pos2 < min_bounds[2]) {
                continue;
            }
            if (pos0 > max_bounds[2] && pos1 > max_bounds[2] && pos2 > max_bounds[2]) {
                continue;
            }
            coord[0][2] = pos0;
            coord[1][2] = pos1;
            coord[2][2] = pos2;
            ml_getdiff_vec3f(edge_ab, coord[1], coord[0]);
            ml_getdiff_vec3f(edge_ac, coord[2], coord[0]);
            ml_vec3f_cross_product(tri_normal, edge_ab, edge_ac);
            if (mlAbsF(tri_normal[0]) > 100000.0f || mlAbsF(tri_normal[1]) > 100000.0f || mlAbsF(tri_normal[2]) > 100000.0f) {
                tri_normal[0] *= 0.00001f;
                tri_normal[1] *= 0.00001f;
                tri_normal[2] *= 0.00001f;
            }
            ml_getdiff_vec3f(local_start, line_start, coord[0]);
            ml_getdiff_vec3f(local_end, line_end, coord[0]);
            start_dot = ml_vec3f_dot_product(local_start, tri_normal);
            end_dot = ml_vec3f_dot_product(local_end, tri_normal);
            // Both ends on the same side of the plane.
            if ((start_dot >= 0.0f && end_dot >= 0.0f) || (start_dot <= 0.0f && end_dot <= 0.0f)) {
                continue;
            }
            if ((i_tri->flags & 0x10000) && start_dot < 0.0f) {
                tri_normal[0] = -tri_normal[0];
                tri_normal[1] = -tri_normal[1];
                tri_normal[2] = -tri_normal[2];
            }
            plane = -ml_vec3f_dot_product(coord[0], tri_normal);
            t = ml_vec3f_dot_product(tri_normal, direction);
            if (t >= 0.0f) {
                continue;
            }
            t = -(ml_vec3f_dot_product(tri_normal, line_start) + plane) / t;
            if (t <= 0.0f || t >= 1.0f) {
                continue;
            }
            ml_vec3f_assign_value(point, line_start[0] + direction[0] * t, line_start[1] + direction[1] * t, line_start[2] + direction[2] * t);
            axis = (mlAbsF(tri_normal[0]) > mlAbsF(tri_normal[1])) ? 0 : 1;
            axis = (mlAbsF(tri_normal[2]) > mlAbsF(tri_normal[axis])) ? 2 : axis;
            ml_vec3f_assign_value(a, point[(axis + 1) % 3] - coord[0][(axis + 1) % 3], edge_ab[(axis + 1) % 3], edge_ac[(axis + 1) % 3]);
            ml_vec3f_assign_value(b, point[(axis + 2) % 3] - coord[0][(axis + 2) % 3], edge_ab[(axis + 2) % 3], edge_ac[(axis + 2) % 3]);
            inv = 1.0f / (a[1] * b[2] - b[1] * a[2]);
            u = (a[0] * b[2] - b[0] * a[2]) * inv;
            if (u < 0.0f || u > 1.0f) {
                continue;
            }
            v = (a[1] * b[0] - b[1] * a[0]) * inv;
            if (v < 0.0f || v > 1.0f || u + v > 1.0f) {
                continue;
            }
            hit = i_tri;
            ml_vec3f_copy(line_end, point);
            ml_vec3f_copy(normal, tri_normal);
            collision_getSegmentBounds(line_start, line_end, min_bounds, max_bounds, direction);
        }
    }
    if (hit != NULL) {
        ml_vec3f_normalizeMagnitude(normal);
    }
    collision_setTriangleVertices(hit, vtx_list);
    return hit;
}

void mlMtx_apply_vec3f(f32 arg0[3], f32 arg1[3]);
void mlMtx_apply_vec3f_restricted(f32 arg0[3], f32 arg1[3]);
void mlMtx_applyInverseTransform(f32 position[3], f32 rotation[3], f32 scale, f32 arg3[3]);
void mlMtx_applyTransform(f32 arg0[3], f32 rotation[3], f32 scale, f32 arg3[3]);
void func_80019CD4();

CollisionTri *collision_findTransformedLineHit(CollisionList *arg0, VertexList *arg1, f32 position[3], f32 rotation[3], f32 scale, f32 arg5[3], f32 arg6[3], f32 arg7[3], s32 arg8) {
    f32 sp44[3];
    f32 sp38[3];
    CollisionTri *sp34;
    s32 i;

    func_80019CD4();
    mlMtx_applyInverseTransform(position, rotation, scale, NULL);
    mlMtx_apply_vec3f_restricted(sp44, arg5);
    mlMtx_apply_vec3f_restricted(sp38, arg6);
    sp34 = func_800AB0BC(arg0, arg1, sp44, sp38, arg7, arg8);
    if (sp34 == NULL) {
        return NULL;
    }
    func_80019CD4();
    mlMtx_applyTransform(position, rotation, scale, NULL);
    mlMtx_apply_vec3f_restricted(arg6, sp38);
    for (i = 0; i < 3; i++) {
        mlMtx_apply_vec3f(D_80127938[i], D_80127938[i]);
    }
    func_80019CD4();
    mlMtx_applyTransform(NULL, rotation, 1.0f, NULL);
    mlMtx_apply_vec3f(arg7, arg7);
    return sp34;
}

void collision_initActiveTriangles(void) {
    D_8012798C = heap_alloc(0x484);
    D_8012798C->prev = NULL;
    D_8012798C->next = NULL;
    D_8012798C->capacity = 15;
    D_8012798C->unk8 = 0x40000000;
}

void collision_freeActiveTriangles(void) {
    ActiveTriChunk *next;
    ActiveTriChunk *chunk;

    chunk = D_8012798C;
    if (chunk != NULL) {
        do {
            next = chunk->next;
            heap_free(chunk);
            chunk = next;
        } while (next != NULL);
    }
    D_8012798C = NULL;
}

void collision_defragActiveTriangles(void) {
    ActiveTriChunk *chunk;
    ActiveTriChunk *old;

    chunk = D_8012798C;
    while (chunk != NULL) {
        old = chunk;
        chunk = defrag(chunk);
        if (chunk != old) {
            if (chunk->prev != NULL) {
                chunk->prev->next = chunk;
            } else {
                D_8012798C = chunk;
            }
            if (chunk->next != NULL) {
                chunk->next->prev = chunk;
            }
        }
        chunk = chunk->next;
    }
}

void func_800ABA9C(void) {
    ActiveTriChunk *chunk;
    ActiveTriChunk *next;
    s32 limit;

    limit = func_8001211C() - 40;
    chunk = D_8012798C->next;
    while (chunk != NULL && limit < chunk->unk8) {
        chunk = chunk->next;
    }
    if (chunk != NULL) {
        chunk->prev->next = NULL;
        while (chunk != NULL) {
            next = chunk->next;
            heap_free(chunk);
            chunk = next;
        }
    }
}

void collision_advanceTriangleCursor(ActiveTri **cursor, ActiveTriChunk **chunk) {
    ActiveTriChunk *next;

    (*cursor)++;
    if ((*cursor - (*chunk)->entries) >= (*chunk)->capacity) {
        next = (*chunk)->next;
        if (next == NULL) {
            (*chunk)->next = heap_alloc(0xEE8);
            (*chunk)->next->prev = *chunk;
            (*chunk)->next->next = NULL;
            (*chunk)->next->capacity = 50;
            next = (*chunk)->next;
        }
        *chunk = next;
        (*chunk)->unk8 = func_8001211C();
        *cursor = (*chunk)->entries;
    }
}

void collision_advanceActiveTriangle(ActiveTri **cursor, ActiveTriChunk **chunk) {
    (*cursor)++;
    if ((*cursor - (*chunk)->entries) >= (*chunk)->capacity) {
        *chunk = (*chunk)->next;
        *cursor = (*chunk)->entries;
    }
}

void collision_getExpandedBounds(f32 start_point[3], f32 end_point[3], f32 margin, f32 min_bounds[3], f32 max_bounds[3]) {
    int i;

    for (i = 0; i < 3; i++) {
        if (start_point[i] < end_point[i]) {
            min_bounds[i] = start_point[i];
            max_bounds[i] = end_point[i];
        } else {
            min_bounds[i] = end_point[i];
            max_bounds[i] = start_point[i];
        }

        min_bounds[i] -= margin;
        max_bounds[i] += margin;
    }
}

s32 collision_findSweptTriangles(CollisionList *list, VertexList *vtx_list, f32 p1[3], f32 p2[3], f32 velocity[3], f32 margin, s32 flag_filter, ActiveTri **end_ptr) {
    CollisionCell **start_geo;
    CollisionCell **i_geo;
    CollisionCell **end_geo;
    f32 to_start[3];
    CollisionTri *start_tri;
    CollisionTri *end_tri;
    f32 min_bounds[3];
    f32 max_bounds[3];
    CollisionTri *i_tri;
    Vtx *vertices;
    s32 i;
    s32 j;
    Vtx *vtx;
    f32 tri_min[3];
    f32 tri_max[3];
    f32 vtx_radius;
    ActiveTriChunk *chunk;
    ActiveTri *cursor;

    collision_getExpandedBounds(p1, p2, margin, min_bounds, max_bounds);
    vtx_radius = (u32) vtx_list->global_norm;
    for (i = 0; i < 3; i++) {
        if (max_bounds[i] <= -vtx_radius || min_bounds[i] >= vtx_radius) {
            return FALSE;
        }
    }
    collision_getCellsInBounds(list, min_bounds, max_bounds, &start_geo, &end_geo);
    chunk = D_8012798C;
    cursor = chunk->entries;
    for (i_geo = start_geo; i_geo < end_geo; i_geo++) {
        start_tri = (CollisionTri *) (list->data + list->geo_count) + (*i_geo)->start_tri;
        end_tri = start_tri + (*i_geo)->tri_count;
        for (i_tri = start_tri; i_tri < end_tri; i_tri++) {
            vertices = vtx_list->vtx;
            if (i_tri->flags & flag_filter) {
                continue;
            }
            for (i = 0; i < 3; i++) {
                vtx = &vertices[i_tri->vtx[i]];
                ml_vec3s_to_vec3f(cursor->coord[i], vtx->v.ob);
            }
            ml_vec3f_copy(tri_min, cursor->coord[0]);
            ml_vec3f_copy(tri_max, cursor->coord[0]);
            for (i = 1; i < 3; i++) {
                for (j = 0; j < 3; j++) {
                    if (cursor->coord[i][j] < tri_min[j]) {
                        tri_min[j] = cursor->coord[i][j];
                    }
                    if (tri_max[j] < cursor->coord[i][j]) {
                        tri_max[j] = cursor->coord[i][j];
                    }
                }
            }
            if (max_bounds[0] < tri_min[0] || tri_max[0] < min_bounds[0]) {
                continue;
            }
            if (max_bounds[1] < tri_min[1] || tri_max[1] < min_bounds[1]) {
                continue;
            }
            if (max_bounds[2] < tri_min[2] || tri_max[2] < min_bounds[2]) {
                continue;
            }
            ml_getdiff_vec3f(cursor->edge_ab, cursor->coord[1], cursor->coord[0]);
            ml_getdiff_vec3f(cursor->edge_ac, cursor->coord[2], cursor->coord[0]);
            ml_vec3f_cross_product(cursor->normal, cursor->edge_ab, cursor->edge_ac);
            ml_vec3f_normalizeMagnitude(cursor->normal);
            if (i_tri->flags & 0x10000) {
                // Two-sided triangle: turn the normal towards the start point.
                ml_getdiff_vec3f(to_start, p1, cursor->coord[0]);
                if (ml_vec3f_dot_product(to_start, cursor->normal) < 0.0f) {
                    cursor->normal[0] = -cursor->normal[0];
                    cursor->normal[1] = -cursor->normal[1];
                    cursor->normal[2] = -cursor->normal[2];
                }
            }
            if (ml_vec3f_dot_product(cursor->normal, velocity) > 0.0f) {
                continue;
            }
            cursor->tri = i_tri;
            collision_advanceTriangleCursor(&cursor, &chunk);
        }
    }
    *end_ptr = cursor;
    return cursor != D_8012798C->entries;
}

ActiveTri *collision_findSphereTriangle(ActiveTri *end_tri, f32 position[3], f32 radius, f32 normal[3]) {
    s32 i;
    ActiveTriChunk *chunk;
    ActiveTri *i_tri;
    f32 edge[3][3];
    f32 to_position[3][3];
    f32 length_sq;
    f32 along;
    f32 u;
    f32 v;
    f32 theta;
    f32 det;
    f32 a[3];
    f32 b[3];
    s32 axis;
    s32 pad[2];
    f32 projected[3];
    ActiveTri *hit;
    f32 radius_sq;

    hit = NULL;
    ml_vec3f_clear(normal);
    radius_sq = radius * radius;
    chunk = D_8012798C;
    for (i_tri = chunk->entries; i_tri != end_tri; collision_advanceActiveTriangle(&i_tri, &chunk)) {
        ml_getdiff_vec3f(to_position[0], position, i_tri->coord[0]);
        theta = ml_vec3f_dot_product(to_position[0], i_tri->normal);
        if (mlAbsF(theta) >= radius - 0.5f) {
            continue;
        }
        // Move the point onto the triangle's plane.
        projected[0] = position[0] - i_tri->normal[0] * theta;
        projected[1] = position[1] - i_tri->normal[1] * theta;
        projected[2] = position[2] - i_tri->normal[2] * theta;
        axis = (mlAbsF(i_tri->normal[0]) > mlAbsF(i_tri->normal[1])) ? 0 : 1;
        axis = (mlAbsF(i_tri->normal[2]) > mlAbsF(i_tri->normal[axis])) ? 2 : axis;
        ml_vec3f_assign_value(a, projected[(axis + 1) % 3] - i_tri->coord[0][(axis + 1) % 3], i_tri->edge_ab[(axis + 1) % 3], i_tri->edge_ac[(axis + 1) % 3]);
        ml_vec3f_assign_value(b, projected[(axis + 2) % 3] - i_tri->coord[0][(axis + 2) % 3], i_tri->edge_ab[(axis + 2) % 3], i_tri->edge_ac[(axis + 2) % 3]);
        det = a[1] * b[2] - b[1] * a[2];
        if (det == 0.0f) {
            continue;
        }
        det = 1.0f / det;
        u = (a[0] * b[2] - b[0] * a[2]) * det;
        v = (a[1] * b[0] - b[1] * a[0]) * det;
        if (0.0f <= u && u <= 1.0f && 0.0f <= v && v <= 1.0f && u + v <= 1.0f) {
            hit = i_tri;
            ml_vec3f_add(normal, i_tri->normal);
            continue;
        }
        // Outside the triangle: is a corner inside the sphere?
        for (i = 0; i < 3; i++) {
            ml_getdiff_vec3f(to_position[i], position, i_tri->coord[i]);
            if (ml_vec3f_magnitude_sq(to_position[i]) < radius_sq) {
                hit = i_tri;
                ml_vec3f_add(normal, i_tri->normal);
                break;
            }
        }
        if (i < 3) {
            continue;
        }
        // Or an edge?
        for (i = 0; i < 3; i++) {
            ml_getdiff_vec3f(edge[i], i_tri->coord[(i + 1) % 3], i_tri->coord[i]);
            length_sq = ml_vec3f_magnitude_sq(edge[i]);
            ml_vec3f_normalizeMagnitude(edge[i]);
            along = ml_vec3f_dot_product(edge[i], to_position[i]);
            if (along >= 0 && along * along <= length_sq) {
                projected[0] = to_position[i][0] - edge[i][0] * along;
                projected[1] = to_position[i][1] - edge[i][1] * along;
                projected[2] = to_position[i][2] - edge[i][2] * along;
                if (ml_vec3f_magnitude_sq(projected) < radius_sq) {
                    hit = i_tri;
                    ml_vec3f_add(normal, i_tri->normal);
                    break;
                }
            }
        }
    }
    return hit;
}

CollisionTri *collision_findSweptSphere(CollisionList *list, VertexList *vtx_list, f32 p1[3], f32 p2[3], f32 radius, f32 normal[3], s32 steps, s32 flag_filter) {
    ActiveTri *end_tri;
    f32 distance[3];
    f32 current;
    f32 start;
    f32 end;
    s32 i;
    f32 current_pos[3];
    f32 temp_normal[3];
    ActiveTri *hit;
    ActiveTri *new_hit;
    f32 velocity[3];

    ml_getdiff_vec3f(velocity, p2, p1);
    if (!collision_findSweptTriangles(list, vtx_list, p1, p2, velocity, radius + 0.5f, flag_filter, &end_tri)) {
        return NULL;
    }
    hit = collision_findSphereTriangle(end_tri, p2, radius, temp_normal);
    if (hit == NULL) {
        return NULL;
    }
    ml_vec3f_copy(normal, temp_normal);
    ml_getdiff_vec3f(distance, p2, p1);
    ml_vec3f_copy(p2, p1);
    start = 0.0f;
    end = 1.0f;
    // Halve the distance each step to find the point of first contact.
    for (i = 0; i < steps; i++) {
        current = (start + end) * 0.5f;
        current_pos[0] = p1[0] + distance[0] * current;
        current_pos[1] = p1[1] + distance[1] * current;
        current_pos[2] = p1[2] + distance[2] * current;
        new_hit = collision_findSphereTriangle(end_tri, current_pos, radius, temp_normal);
        if (new_hit != NULL) {
            end = current;
            hit = new_hit;
            ml_vec3f_copy(normal, temp_normal);
        } else {
            start = current;
            ml_vec3f_copy(p2, current_pos);
        }
    }
    if (hit == NULL) {
        return NULL;
    }
    ml_vec3f_normalizeMagnitude(normal);
    collision_setTriangleVertices(hit->tri, vtx_list);
    return hit->tri;
}

CollisionTri *collision_findTransformedSweep(CollisionList *arg0, VertexList *arg1, f32 position[3], f32 rotation[3], f32 scale, f32 arg5[3], f32 arg6[3], f32 arg7, f32 arg8[3], s32 arg9, s32 arg10) {
    f32 sp4C[3];
    f32 sp40[3];
    s32 pad;
    CollisionTri *sp38;
    s32 i;

    func_80019CD4();
    mlMtx_applyInverseTransform(position, rotation, scale, NULL);
    mlMtx_apply_vec3f(sp4C, arg5);
    mlMtx_apply_vec3f(sp40, arg6);
    sp38 = collision_findSweptSphere(arg0, arg1, sp4C, sp40, arg7 / scale, arg8, arg9, arg10);
    if (sp38 == NULL) {
        return NULL;
    }
    func_80019CD4();
    mlMtx_applyTransform(position, rotation, scale, NULL);
    mlMtx_apply_vec3f(arg6, sp40);
    for (i = 0; i < 3; i++) {
        mlMtx_apply_vec3f(D_80127938[i], D_80127938[i]);
    }
    func_80019CD4();
    mlMtx_applyTransform(NULL, rotation, 1.0f, NULL);
    mlMtx_apply_vec3f(arg8, arg8);
    return sp38;
}

CollisionTri *func_800AC978(CollisionList *list, VertexList *vtx_list, f32 position[3], f32 radius, f32 normal[3], s32 flag_filter) {
    CollisionCell **start_geo;
    CollisionCell **i_geo;
    CollisionCell **end_geo;
    s32 i;
    f32 min_bounds[3];
    f32 max_bounds[3];
    s32 j;
    f32 normal_sum[3];
    CollisionTri *hit;
    f32 vtx_radius;
    Vtx *vertices;
    CollisionTri *start_tri;
    CollisionTri *i_tri;
    CollisionTri *end_tri;
    s32 axis;
    Vtx *vtx;
    s32 pad;
    f32 edge[3][3];
    f32 to_position[3][3];
    f32 length_sq;
    f32 along;
    f32 theta;
    f32 tri_normal[3];
    f32 a[3];
    f32 b[3];
    f32 inv;
    f32 u;
    f32 v;
    f32 tri_min[3];
    f32 tri_max[3];
    f32 projected[3];
    f32 coord[3][3];
    s32 pad2[2];

    for (i = 0; i < 3; i++) {
        min_bounds[i] = position[i] - (radius + 0.5f);
        max_bounds[i] = position[i] + (radius + 0.5f);
    }
    vtx_radius = (u32) vtx_list->global_norm;
    for (i = 0; i < 3; i++) {
        if (max_bounds[i] <= -vtx_radius || min_bounds[i] >= vtx_radius) {
            return NULL;
        }
    }
    hit = NULL;
    ml_vec3f_clear(normal_sum);
    collision_getCellsInBounds(list, min_bounds, max_bounds, &start_geo, &end_geo);
    for (i_geo = start_geo; i_geo < end_geo; i_geo++) {
        start_tri = (CollisionTri *) (list->data + list->geo_count) + (*i_geo)->start_tri;
        end_tri = start_tri + (*i_geo)->tri_count;
        for (i_tri = start_tri; i_tri < end_tri; i_tri++) {
            if (i_tri->flags & flag_filter) {
                continue;
            }
            vertices = vtx_list->vtx;
            for (i = 0; i < 3; i++) {
                vtx = &vertices[i_tri->vtx[i]];
                ml_vec3s_to_vec3f(coord[i], vtx->v.ob);
            }
            ml_vec3f_copy(tri_min, coord[0]);
            ml_vec3f_copy(tri_max, coord[0]);
            for (i = 1; i < 3; i++) {
                for (j = 0; j < 3; j++) {
                    if (coord[i][j] < tri_min[j]) {
                        tri_min[j] = coord[i][j];
                    }
                    if (tri_max[j] < coord[i][j]) {
                        tri_max[j] = coord[i][j];
                    }
                }
            }
            if (max_bounds[0] < tri_min[0] || tri_max[0] < min_bounds[0]) {
                continue;
            }
            if (max_bounds[1] < tri_min[1] || tri_max[1] < min_bounds[1]) {
                continue;
            }
            if (max_bounds[2] < tri_min[2] || tri_max[2] < min_bounds[2]) {
                continue;
            }
            ml_getdiff_vec3f(edge[0], coord[1], coord[0]);
            ml_getdiff_vec3f(edge[1], coord[2], coord[0]);
            ml_vec3f_cross_product(tri_normal, edge[0], edge[1]);
            ml_vec3f_normalizeMagnitude(tri_normal);
            if (0.0f == tri_normal[0] && 0.0f == tri_normal[1] && 0.0f == tri_normal[2]) {
                continue;
            }
            ml_getdiff_vec3f(to_position[0], position, coord[0]);
            if ((i_tri->flags & 0x10000) && ml_vec3f_dot_product(to_position[0], tri_normal) < 0) {
                // Two-sided triangle: turn the normal towards the sphere.
                tri_normal[0] = -tri_normal[0];
                tri_normal[1] = -tri_normal[1];
                tri_normal[2] = -tri_normal[2];
            }
            theta = ml_vec3f_dot_product(to_position[0], tri_normal);
            if (mlAbsF(theta) >= radius - 0.5f) {
                continue;
            }
            // Move the point onto the triangle's plane.
            projected[0] = position[0] - tri_normal[0] * theta;
            projected[1] = position[1] - tri_normal[1] * theta;
            projected[2] = position[2] - tri_normal[2] * theta;
            axis = (mlAbsF(tri_normal[0]) > mlAbsF(tri_normal[1])) ? 0 : 1;
            axis = (mlAbsF(tri_normal[2]) > mlAbsF(tri_normal[axis])) ? 2 : axis;
            ml_vec3f_assign_value(a, projected[(axis + 1) % 3] - coord[0][(axis + 1) % 3], edge[0][(axis + 1) % 3], edge[1][(axis + 1) % 3]);
            ml_vec3f_assign_value(b, projected[(axis + 2) % 3] - coord[0][(axis + 2) % 3], edge[0][(axis + 2) % 3], edge[1][(axis + 2) % 3]);
            inv = 1.0f / (a[1] * b[2] - b[1] * a[2]);
            u = (a[0] * b[2] - b[0] * a[2]) * inv;
            v = (a[1] * b[0] - b[1] * a[0]) * inv;
            if (0 <= u && u <= 1.0f && 0 <= v && v <= 1.0f && u + v <= 1.0f) {
                hit = i_tri;
                ml_vec3f_add(normal_sum, tri_normal);
                continue;
            }
            // Outside the triangle: is a corner inside the sphere?
            for (i = 0; i < 3; i++) {
                ml_getdiff_vec3f(to_position[i], position, coord[i]);
                if (ml_vec3f_magnitude_sq(to_position[i]) < radius * radius) {
                    hit = i_tri;
                    ml_vec3f_add(normal_sum, tri_normal);
                    break;
                }
            }
            if (i < 3) {
                continue;
            }
            // Or an edge?
            for (i = 0; i < 3; i++) {
                ml_getdiff_vec3f(edge[i], coord[(i + 1) % 3], coord[i]);
                length_sq = ml_vec3f_magnitude_sq(edge[i]);
                ml_vec3f_normalizeMagnitude(edge[i]);
                along = ml_vec3f_dot_product(edge[i], to_position[i]);
                if (along >= 0.0f && along * along <= length_sq) {
                    projected[0] = to_position[i][0] - edge[i][0] * along;
                    projected[1] = to_position[i][1] - edge[i][1] * along;
                    projected[2] = to_position[i][2] - edge[i][2] * along;
                    if (ml_vec3f_magnitude_sq(projected) < radius * radius) {
                        hit = i_tri;
                        ml_vec3f_add(normal_sum, tri_normal);
                        break;
                    }
                }
            }
        }
    }
    if (hit != NULL) {
        ml_vec3f_getNormalized(normal, normal_sum);
    }
    collision_setTriangleVertices(hit, vtx_list);
    return hit;
}

CollisionTri *collision_findTransformedSphereHit(CollisionList *arg0, VertexList *arg1, f32 position[3], f32 rotation[3], f32 scale, f32 arg5[3], f32 arg6, f32 arg7[3], s32 arg8) {
    f32 sp3C[3];
    s32 pad;
    CollisionTri *sp34;
    s32 i;

    func_80019CD4();
    mlMtx_applyInverseTransform(position, rotation, scale, NULL);
    mlMtx_apply_vec3f(sp3C, arg5);
    sp34 = func_800AC978(arg0, arg1, sp3C, arg6 / scale, arg7, arg8);
    if (sp34 == NULL) {
        return NULL;
    }
    func_80019CD4();
    mlMtx_applyTransform(position, rotation, scale, NULL);
    mlMtx_apply_vec3f(arg5, sp3C);
    for (i = 0; i < 3; i++) {
        mlMtx_apply_vec3f(D_80127938[i], D_80127938[i]);
    }
    func_80019CD4();
    mlMtx_applyTransform(NULL, rotation, 1.0f, NULL);
    mlMtx_apply_vec3f(arg7, arg7);
    return sp34;
}

s32 collision_getTrianglesInBounds(CollisionList *list, VertexList *vtx_list, f32 arg2[3], f32 arg3[3], f32 arg4[3], s16 (**arg5)[3], s32 max_count, f32 arg7) {
    s32 i;
    s32 j;
    s32 count;
    CollisionCell **start_geo;
    CollisionCell **end_geo;
    CollisionCell **i_geo;
    CollisionTri *start_tri;
    CollisionTri *end_tri;
    CollisionTri *i_tri;
    s32 min_bounds[3];
    s32 max_bounds[3];
    s32 offset[3];
    s32 tri_min[3];
    s32 tri_max[3];
    s32 coord[3][3];
    s32 edge_ab[3];
    s32 edge_ac[3];
    Vtx *vertices;
    Vtx *vtx;
    FoundTri *found;
    f32 normal[3];

    count = 0;
    for (i = 0; i < 3; i++) {
        min_bounds[i] = arg2[i] - arg4[i];
        max_bounds[i] = arg3[i] - arg4[i];
        offset[i] = arg4[i];
    }
    collision_getCellsInIntegerBounds(list, min_bounds, max_bounds, &start_geo, &end_geo);
    vertices = vtxList_getVertices(vtx_list);
    D_80127990.end = D_80127990.tris;
    for (i_geo = start_geo; i_geo < end_geo; i_geo++) {
        start_tri = (CollisionTri *) (list->data + list->geo_count) + (*i_geo)->start_tri;
        end_tri = start_tri + (*i_geo)->tri_count;
        for (i_tri = start_tri; count < max_count && i_tri < end_tri; i_tri++) {
            if (i_tri->flags & 0x20020) {
                continue;
            }
            vtx = &vertices[i_tri->vtx[0]];
            tri_min[0] = tri_max[0] = vtx->v.ob[0];
            tri_min[1] = tri_max[1] = vtx->v.ob[1];
            tri_min[2] = tri_max[2] = vtx->v.ob[2];
            ml_vec3s_to_vec3i(coord[0], vtx->v.ob);
            for (i = 1; i < 3; i++) {
                vtx = &vertices[i_tri->vtx[i]];
                for (j = 0; j < 3; j++) {
                    if (vtx->v.ob[j] < tri_min[j]) {
                        tri_min[j] = vtx->v.ob[j];
                    }
                    if (tri_max[j] < vtx->v.ob[j]) {
                        tri_max[j] = vtx->v.ob[j];
                    }
                }
                ml_vec3s_to_vec3i(coord[i], vtx->v.ob);
            }
            if (tri_max[0] < min_bounds[0] || max_bounds[0] < tri_min[0]) {
                continue;
            }
            if (tri_max[1] < min_bounds[1] || max_bounds[1] < tri_min[1]) {
                continue;
            }
            if (tri_max[2] < min_bounds[2] || max_bounds[2] < tri_min[2]) {
                continue;
            }
            for (found = D_80127990.tris; found < D_80127990.end; found++) {
                if (coord[0][0] == found->coord[0][0] && coord[0][1] == found->coord[0][1] && coord[0][2] == found->coord[0][2]
                    && coord[1][0] == found->coord[1][0] && coord[1][1] == found->coord[1][1] && coord[1][2] == found->coord[1][2]
                    && coord[2][0] == found->coord[2][0] && coord[2][1] == found->coord[2][1] && coord[2][2] == found->coord[2][2]) {
                    break;
                }
            }
            if (found != D_80127990.end) {
                continue;
            }
            ml_getdiff_vec3i(edge_ab, coord[1], coord[0]);
            ml_getdiff_vec3i(edge_ac, coord[2], coord[0]);
            ml_vec3i_cross_product(normal, edge_ab, edge_ac);
            if (normal[1] <= 0.0f) {
                continue;
            }
            ml_vec3f_normalizeMagnitude(normal);
            if (normal[1] < arg7) {
                continue;
            }
            if (D_80127990.end - D_80127990.tris < 64) {
                D_80127990.end->coord[0][0] = coord[0][0];
                D_80127990.end->coord[0][1] = coord[0][1];
                D_80127990.end->coord[0][2] = coord[0][2];
                D_80127990.end->coord[1][0] = coord[1][0];
                D_80127990.end->coord[1][1] = coord[1][1];
                D_80127990.end->coord[1][2] = coord[1][2];
                D_80127990.end->coord[2][0] = coord[2][0];
                D_80127990.end->coord[2][1] = coord[2][1];
                D_80127990.end->coord[2][2] = coord[2][2];
                D_80127990.end++;
            }
            if (count < max_count) {
                for (i = 0; i < 3; i++) {
                    for (j = 0; j < 3; j++) {
                        (*arg5)[i][j] = coord[i][j] + offset[j];
                    }
                }
                *arg5 += 3;
                count++;
            }
        }
    }
    return count;
}

s32 collision_checkSegmentTriangles(CollisionList *list, VertexList *vtx_list, f32 arg2[3], f32 arg3[3], f32 arg4[3], f32 arg5[3], f32 arg6) {
    s32 i;
    s32 j;
    CollisionCell **start_geo;
    CollisionCell **end_geo;
    CollisionCell **i_geo;
    CollisionTri *start_tri;
    CollisionTri *end_tri;
    CollisionTri *i_tri;
    s32 a[3];
    s32 b[3];
    s32 min_bounds[3];
    s32 max_bounds[3];
    s32 tri_min[3];
    s32 tri_max[3];
    s32 coord[3][3];
    s32 edge_ab[3];
    s32 edge_ac[3];
    Vtx *vertices;
    Vtx *vtx;
    f32 normal[3];

    for (i = 0; i < 3; i++) {
        a[i] = arg2[i] - arg5[i];
        b[i] = arg3[i] - arg5[i];
    }
    for (i = 0; i < 3; i++) {
        if (a[i] < b[i]) {
            min_bounds[i] = a[i];
        } else {
            min_bounds[i] = b[i];
        }
    }
    for (i = 0; i < 3; i++) {
        if (a[i] > b[i]) {
            max_bounds[i] = a[i];
        } else {
            max_bounds[i] = b[i];
        }
    }
    collision_getCellsInIntegerBounds(list, min_bounds, max_bounds, &start_geo, &end_geo);
    vertices = vtxList_getVertices(vtx_list);
    for (i_geo = start_geo; i_geo < end_geo; i_geo++) {
        start_tri = (CollisionTri *) (list->data + list->geo_count) + (*i_geo)->start_tri;
        end_tri = start_tri + (*i_geo)->tri_count;
        for (i_tri = start_tri; i_tri < end_tri; i_tri++) {
            vtx = &vertices[i_tri->vtx[0]];
            tri_min[0] = tri_max[0] = vtx->v.ob[0];
            tri_min[1] = tri_max[1] = vtx->v.ob[1];
            tri_min[2] = tri_max[2] = vtx->v.ob[2];
            ml_vec3s_to_vec3i(coord[0], vtx->v.ob);
            for (i = 1; i < 3; i++) {
                vtx = &vertices[i_tri->vtx[i]];
                for (j = 0; j < 3; j++) {
                    if (vtx->v.ob[j] < tri_min[j]) {
                        tri_min[j] = vtx->v.ob[j];
                    }
                    if (tri_max[j] < vtx->v.ob[j]) {
                        tri_max[j] = vtx->v.ob[j];
                    }
                }
                ml_vec3s_to_vec3i(coord[i], vtx->v.ob);
            }
            if (tri_max[0] < min_bounds[0] || max_bounds[0] < tri_min[0]) {
                continue;
            }
            if (tri_max[1] < min_bounds[1] || max_bounds[1] < tri_min[1]) {
                continue;
            }
            if (tri_max[2] < min_bounds[2] || max_bounds[2] < tri_min[2]) {
                continue;
            }
            ml_getdiff_vec3i(edge_ab, coord[1], coord[0]);
            ml_getdiff_vec3i(edge_ac, coord[2], coord[0]);
            ml_vec3i_cross_product(normal, edge_ab, edge_ac);
            ml_vec3f_normalizeMagnitude(normal);
            if (normal[1] <= arg6 && ml_vec3f_dot_product(normal, arg4) > 0.0f) {
                continue;
            }
            // The segment is an edge of this triangle.
            if (ml_vec3i_is_equal(b, coord[0]) && ml_vec3i_is_equal(a, coord[1])) {
                return FALSE;
            }
            if (ml_vec3i_is_equal(b, coord[1]) && ml_vec3i_is_equal(a, coord[2])) {
                return FALSE;
            }
            if (ml_vec3i_is_equal(b, coord[2]) && ml_vec3i_is_equal(a, coord[0])) {
                return FALSE;
            }
        }
    }
    return TRUE;
}
