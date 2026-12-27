#include "common.h"

s32 mapModel_checkFloorCollision(f32 *, f32 *, f32 *, s32);

s32 subaddie3d_findVerticalCollision(f32 *arg0, f32 arg1, f32 arg2, f32 *arg3) {
    f32 out[3];
    f32 a[3];
    f32 b[3];

    ml_vec3f_copy(a, arg0);
    a[1] += arg1;
    ml_vec3f_copy(b, arg0);
    b[1] += arg2;
    if (mapModel_checkFloorCollision(a, b, out, 0x20020)) {
        *arg3 = b[1];
        return 1;
    }
    return 0;
}

s32 mapModel_checkFloorCollision(f32 *, f32 *, f32 *, s32);

s32 subaddie3d_findVerticalSurface(f32 *arg0, f32 arg1, f32 arg2, f32 *arg3) {
    f32 out[3];
    f32 a[3];
    f32 b[3];

    ml_vec3f_copy(a, arg0);
    a[1] += arg1;
    ml_vec3f_copy(b, arg0);
    b[1] += arg2;
    if (mapModel_checkFloorCollision(a, b, out, 0x1F00)) {
        *arg3 = b[1];
        return 1;
    }
    return 0;
}
