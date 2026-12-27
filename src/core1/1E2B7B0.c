#include "core2/1EC8070.h"

void ml_setLookAt(f32 mf[4][4], LookAt *lookAt, f32 eye[3], f32 at[3], f32 up[3]);

// The SDK's guLookAtReflect, on top of the game's own version of guLookAtReflectF.
void better_name(Mtx *m, LookAt *lookAt, f32 xEye, f32 yEye, f32 zEye, f32 xAt, f32 yAt, f32 zAt, f32 xUp, f32 yUp, f32 zUp) {
    f32 mf[4][4];
    f32 eye[3];
    f32 at[3];
    f32 up[3];

    ml_vec3f_assign_value(eye, xEye, yEye, zEye);
    ml_vec3f_assign_value(at, xAt, yAt, zAt);
    ml_vec3f_assign_value(up, xUp, yUp, zUp);
    ml_setLookAt(mf, lookAt, eye, at, up);
    guMtxF2L(mf, m);
}
