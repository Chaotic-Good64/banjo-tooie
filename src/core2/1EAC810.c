#include "core2/1EAC810.h"

typedef struct {
    s16 unk0[4];
} Cube_1EAC810;

typedef struct {
    Cube_1EAC810 *cubes;
    s32 min[3];
    s32 max[3];
    s32 stride[2];
    s32 count;
    s32 width[3];
    Cube_1EAC810 unk34; // props that are in no cube
} CubeList_1EAC810;

s16 cube_getSize(void);
f32 coords_getScale();
s32 coords_isBoxVisible(f32 *, f32 *);
void actor_clearDrawLists(void);
void camera_getCoords(f32 *);
void coords_getCameraRotation(f32 *);
void cube_getIndex(s32 *, f32 *);
s32 mapMirror_isReflectionVisible(void);
void actor_buildDrawLists(Cube_1EAC810 *, s32);
s16 cube_getPropCount(Cube_1EAC810 *);
void ml_getdiff_vec3i(s32[3], s32[3], s32[3]);
void ml_vec3i_clear(s32[3]);
void ml_vec3i_assign_value(s32[3], s32, s32, s32);
s32 ml_max_i(s32, s32);
f32 mlAbsF(f32);

s32 cube_getDrawDistance(void) {
    return cube_getSize() * 4;
}

// Whether a cube of the map can be seen.
s32 cube_isVisible(Cube_1EAC810 *arg0, s32 *index, s32 size, f32 *camera) {
    f32 min[3];
    f32 max[3];
    f32 delta[3];
    f32 reach;
    s32 i;

    reach = coords_getScale() * 4.0f * (1.4142135f * size);
    delta[0] = (index[0] * size + size / 2) - camera[0];
    delta[1] = (index[1] * size + size / 2) - camera[1];
    delta[2] = (index[2] * size + size / 2) - camera[2];
    if (reach * reach < delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2]) {
        return FALSE;
    }
    for (i = 0; i < 3; i++) {
        min[i] = index[i] * size - 0x96;
        max[i] = min[i] + (size + 0x12C);
    }
    return coords_isBoxVisible(min, max);
}

// Draws the props of all cubes near the camera.
void cube_buildVisiblePropLists(s32 arg0, CubeList_1EAC810 *arg1) {
    f32 camera[3];
    f32 direction[3];
    f32 temp;
    s32 cell[3];
    s32 min[3];
    s32 max[3];
    s32 axis;
    f32 largest;
    s32 y;
    s32 z;
    s32 size;
    s32 x;
    Cube_1EAC810 *cube;
    s32 index[3];

    actor_clearDrawLists();
    camera_getCoords(camera);
    coords_getCameraRotation(direction);
    cube_getIndex(cell, camera);
    ml_getdiff_vec3i(cell, cell, arg1->min);
    ml_vec3i_clear(min);
    ml_vec3i_assign_value(max, arg1->width[0] - 1, arg1->width[1] - 1, arg1->width[2] - 1);
    if (!mapMirror_isReflectionVisible()) {
        axis = 0;
        largest = mlAbsF(direction[0]);
        temp = mlAbsF(direction[1]);
        if (largest < temp) {
            largest = temp;
            axis = 1;
        }
        if (largest < mlAbsF(direction[2])) {
            axis = 2;
        }
        if (direction[axis] < 0.0f) {
            max[axis] = cell[axis];
        } else if (axis == 1) {
            min[axis] = ml_max_i(0, cell[axis] - 1);
        } else {
            min[axis] = cell[axis];
        }
    }
    for (axis = 0; axis < 3; axis++) {
        if (coords_getScale() * 4.0f < cell[axis] - min[axis]) {
            min[axis] = cell[axis] - coords_getScale() * 4.0f;
        }
        if (coords_getScale() * 4.0f < max[axis] - cell[axis]) {
            max[axis] = cell[axis] + coords_getScale() * 4.0f;
        }
    }
    actor_buildDrawLists(&arg1->unk34, arg0);
    size = cube_getSize();
    for (x = min[0]; x <= max[0]; x++) {
        for (y = min[1]; y <= max[1]; y++) {
            for (z = min[2]; z <= max[2]; z++) {
                cube = arg1->cubes + x + y * arg1->stride[0] + arg1->stride[1] * z;
                index[0] = arg1->min[0] + x;
                index[1] = arg1->min[1] + y;
                index[2] = arg1->min[2] + z;
                if (cube_getPropCount(cube) && cube_isVisible(cube, index, size, camera)) {
                    actor_buildDrawLists(cube, arg0);
                }
            }
        }
    }
}
