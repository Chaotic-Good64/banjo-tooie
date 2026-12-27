#include "common.h"

void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void ml_vec3f_rotate_pitch(f32[3], f32[3], f32);

extern f32 D_801270A0[3];
extern f32 D_801270B0[3];
extern f32 D_801270C0[3];
extern f32 D_801270D0[3];
extern f32 D_801270E0[3];

// The middle and the four corners of a 4:3 view.
void func_800A5320(void) {
    f32 forward[3];
    f32 side[3];
    f32 up[3];

    ml_vec3f_assign_value(forward, 0.0f, -1.0f, 0.0f);
    ml_vec3f_rotate_pitch(up, forward, 68.0f);
    ml_vec3f_assign_value(side, up[1] * 1.3333334f, 0.0f, up[2]);
    D_801270E0[0] = up[0];
    D_801270E0[1] = up[1];
    D_801270E0[2] = up[2];
    D_801270A0[0] = side[0] + up[0];
    D_801270A0[1] = side[1] + up[1];
    D_801270A0[2] = up[2];
    D_801270B0[0] = side[0] - up[0];
    D_801270B0[1] = side[1] - up[1];
    D_801270B0[2] = up[2];
    D_801270C0[0] = -side[0] - up[0];
    D_801270C0[1] = -side[1] - up[1];
    D_801270C0[2] = up[2];
    D_801270D0[0] = -side[0] + up[0];
    D_801270D0[1] = -side[1] + up[1];
    D_801270D0[2] = up[2];
}

void ml_rotateOffsetPitchYaw(f32[3], f32, f32, f32, f32, f32);
void ml_vec3f_sum(f32 dst[3], f32 a[3], f32 b[3]);

void ml_getBackwardOffsetPosition(f32 rotation[3], f32 position[3], f32 arg2, f32 dest[3]) {
    f32 sp24[3];
    ml_rotateOffsetPitchYaw(sp24, rotation[0], rotation[1], 0.0f, 0.0f, -arg2);
    ml_vec3f_sum(dest, sp24, position);
}


void camera_getActivePlayerFogIndex(void) {
    camera_getFogIndex(activePlayer_getCameraIndex());
}
