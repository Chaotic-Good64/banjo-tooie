#include "common.h"

s32 fxsplash25d_createEmitter();


void fxsplash25d_spawn(void) {
    particleEmitter_emitN(fxsplash25d_createEmitter(), 1);
}

extern s32 D_80800110_fxsplash25d[];
void collision_checkFloor(f32 *, s32 *, f32 *);
void func_800BA660(s32, s32, s16);

void camera_getCoords(f32[3]);
s32 graphics_getWeatherEmitter(s32);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
void ml_getdiff_vec3f(f32[3], f32[3], f32[3]);
void ml_vec3f_add(f32[3], f32[3]);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
void ml_vec3f_set_length(f32 vec[3], f32 target_length);

s32 fxsplash25d_createEmitter(f32 *arg0) {
    f32 diff[3];
    f32 camera[3];
    f32 position[3];
    f32 height;
    s32 pfx;
    s32 sp20;

    ml_vec3f_copy(position, arg0);
    collision_checkFloor(position, &sp20, &height);
    position[1] = height + 14.0f;
    camera_getCoords(camera);
    ml_getdiff_vec3f(diff, camera, position);
    diff[1] = 0.0f;
    ml_vec3f_set_length(diff, 20.0f);
    ml_vec3f_add(position, diff);
    pfx = graphics_getWeatherEmitter(4);
    if (sp20 != 0) {
        func_800BA660(pfx, sp20, position[1]);
    }
    return func_800BABB8(pfx, position, NULL, 1.0f, D_80800110_fxsplash25d);
}
