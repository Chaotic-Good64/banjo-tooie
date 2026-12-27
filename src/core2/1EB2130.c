#include "core2/1EB2130.h"

typedef struct { u8 unk0; u8 unk1; u8 pad2[2]; f32 unk4; } Struct_8011B960;
extern Struct_8011B960 D_8011B960[];
extern u8 D_8012C030[];

extern FreeList* D_8012C020;

// A point on a triangle of a model, kept so that it can follow the model when it moves.
typedef struct {
    f32 unk0[2]; // the place in the triangle, in units of two of its sides
    f32 position[3];
    s16 vertices[3];
    u8 isValid;
    u8 pad1B[1];
} Struct_1EB2130_28;

void *freelist_next(FreeList **, s32 *);
Struct_1EB2130_28 *mapRider_getTriangle(s16, s32);
f32 ml_vec3f_distance(f32[3], f32[3]);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void mlMtx_apply_vec3f(f32 *, f32 *);
void mlMtx_applyTransform(f32[3], f32[3], f32, f32[3]);
f32 mlAbsF(f32);
f32 ml_vec3f_magnitude(f32[3]);
void ml_getdiff_vec3f(f32[3], f32[3], f32[3]);
void ml_vec3f_cross_product(f32[3], f32[3], f32[3]);
void mlMtx_applyInverseTransform(f32[3], f32[3], f32, f32[3]);

f32 mapSpline_getVelocityScale(s32 i) {
    return D_8011B960[i].unk4;
}

s32 func_800D8854(s32 i) {
    return D_8011B960[i].unk1 & 1;
}

void mapRider_init(void) {
    D_8012C020 = freelist_new(0x70, 0);
}

void mapRider_free(void) {
    freelist_free(D_8012C020);
    D_8012C020 = NULL;
}

void mapRider_defrag(void) {
    if (D_8012C020 != 0) {
        D_8012C020 = freelist_defrag(D_8012C020);
    }
}

s16 mapRider_alloc(void) {
    s32 sp2C = 0;
    s32 i;
    Struct_1EB2130_28 *entry;
    freelist_next(&D_8012C020, &sp2C);
    for (i = 0; i < 4; i++) {
        entry = mapRider_getTriangle((s16)sp2C, i);
        entry->isValid = FALSE;
    }
    return (s16)sp2C;
}

void mapRider_remove(s16 arg0) {
    freelist_erase(D_8012C020, (s32) arg0);
}

Struct_1EB2130_28 *mapRider_getTriangle(s16 arg0, s32 arg1) {
    return arg1 + (Struct_1EB2130_28 *)freelist_at(D_8012C020, arg0);
}

typedef struct {
    u8 pad0[0x18]; // size of the header in front of the vertices
    s16 unk18[3];
} Struct_1EB2130_Vertices;

// Where the point is now that the model has moved.
s32 mapRider_getWorldPoint(s16 id, s32 index, f32 *position, f32 *rotation, f32 scale, f32 *arg5, s32 vertices, f32 *arg7, f32 *dst) {
    f32 side1[3];
    f32 side2[3];
    s32 i;
    s32 j;
    f32 points[3][3];
    s16 *vertex;
    Struct_1EB2130_28 *entry;

    entry = mapRider_getTriangle(id, index);
    if (!entry->isValid) {
        return FALSE;
    }
    entry->isValid = FALSE;
    if (ml_vec3f_distance(arg7, entry->position) > 0.1f) {
        return FALSE;
    }
    for (i = 0; i < 3; i++) {
        vertex = ((Struct_1EB2130_Vertices *) (entry->vertices[i] * 0x10 + vertices))->unk18;
        for (j = 0; j < 3; j++) {
            points[i][j] = vertex[j];
        }
    }
    ml_getdiff_vec3f(side1, points[1], points[0]);
    ml_getdiff_vec3f(side2, points[2], points[0]);
    ml_vec3f_assign_value(dst,
        points[0][0] + entry->unk0[0] * side1[0] + entry->unk0[1] * side2[0],
        points[0][1] + entry->unk0[0] * side1[1] + entry->unk0[1] * side2[1],
        points[0][2] + entry->unk0[0] * side1[2] + entry->unk0[1] * side2[2]);
    func_80019CD4();
    mlMtx_applyTransform(position, rotation, scale, arg5);
    mlMtx_apply_vec3f(dst, dst);
    return TRUE;
}

void mapRider_saveOffset(s16 id, s32 index, f32 *position, f32 *rotation, f32 scale, f32 *arg5, u16 *triangle, s32 vertices, f32 *point) {
    f32 side1[3];
    f32 side2[3];
    f32 local[3];
    f32 a[3];
    f32 b[3];
    s32 i;
    s32 j;
    s16 *vertex;
    s32 axis;
    f32 det;
    s32 next;
    f32 normal[3];
    f32 points[3][3];
    s32 pad;
    Struct_1EB2130_28 *entry;

    entry = mapRider_getTriangle(id, index);
    ml_vec3f_copy(entry->position, point);
    func_80019CD4();
    mlMtx_applyInverseTransform(position, rotation, scale, arg5);
    mlMtx_apply_vec3f(local, point);
    for (i = 0; i < 3; i++) {
        entry->vertices[i] = triangle[i];
    }
    for (i = 0; i < 3; i++) {
        vertex = ((Struct_1EB2130_Vertices *) (entry->vertices[i] * 0x10 + vertices))->unk18;
        for (j = 0; j < 3; j++) {
            points[i][j] = vertex[j];
        }
    }
    ml_getdiff_vec3f(side1, points[1], points[0]);
    ml_getdiff_vec3f(side2, points[2], points[0]);
    ml_vec3f_cross_product(normal, side1, side2);
    if (normal[0] > 100000.0f || normal[1] > 100000.0f || normal[2] > 100000.0f ||
        normal[0] < -100000.0f || normal[1] < -100000.0f || normal[2] < -100000.0f) {
        normal[0] *= 0.00001f;
        normal[1] *= 0.00001f;
        normal[2] *= 0.00001f;
    }
    if (ml_vec3f_magnitude(normal) < 0.001f) {
        entry->isValid = FALSE;
        return;
    }
    axis = (mlAbsF(normal[0]) > mlAbsF(normal[1])) ? 0 : 1;
    if (mlAbsF(normal[2]) > mlAbsF(normal[axis])) {
        axis = 2;
    }
    next = (axis + 1) % 3;
    ml_vec3f_assign_value(a, local[next] - points[0][next], side1[next], side2[next]);
    next = (axis + 2) % 3;
    ml_vec3f_assign_value(b, local[next] - points[0][next], side1[next], side2[next]);
    det = a[1] * b[2] - b[1] * a[2];
    entry->unk0[0] = (a[0] * b[2] - b[0] * a[2]) / det;
    entry->unk0[1] = (a[1] * b[0] - b[1] * a[0]) / det;
    entry->isValid = TRUE;
}

void *func_800D8F40(void) {
    return D_8012C030;
}
