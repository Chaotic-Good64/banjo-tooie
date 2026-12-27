#include "common.h"

f32 ml_min_f(f32, f32);
void ml_vec3f_add(f32 *, f32 *);
void ml_vec3f_assign_value(f32 *, f32, f32, f32);
void ml_vec3f_set_length(f32 *, f32);
f32 rand_f(void);
f32 sqrtf(f32);
f32 time_getDelta(void);
void bacamera_getOffsetPosition(s32, f32 *);
void bacamera_setOffsetPosition(s32, f32 *);

void ncbadeflect_pushFromCylinder(s32 arg0, f32 *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5) {
    f32 dist;
    f32 radius;
    s32 pad;
    f32 step;
    s32 pad2;
    f32 position[3];
    f32 diff[3];

    bacamera_getOffsetPosition(arg0, position);
    if (position[1] + 40.0f < arg1[1] + arg3) {
        return;
    }
    if (arg1[1] + arg2 < position[1] - 40.0f) {
        return;
    }
    ml_vec3f_assign_value(diff, position[0] - arg1[0], 0.0f, position[2] - arg1[2]);
    dist = diff[0] * diff[0] + diff[1] * diff[1] + diff[2] * diff[2];
    radius = arg4 + 80.0f;
    if (radius * radius < dist) {
        return;
    }
    dist = sqrtf(dist);
    step = ml_min_f(time_getDelta() * arg5, radius - dist);
    if (dist == 0.0f) {
        ml_vec3f_assign_value(diff, rand_f(), 0.0f, rand_f());
    }
    ml_vec3f_set_length(diff, step);
    ml_vec3f_add(position, diff);
    bacamera_setOffsetPosition(arg0, position);
}

f32 ml_min_f(f32, f32);
void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
void ml_vec3f_add(f32 *, f32 *);
void ml_vec3f_assign_value(f32 *, f32, f32, f32);
void ml_vec3f_set_length(f32 *, f32);
f32 rand_f(void);
f32 time_getDelta(void);
void bacamera_getOffsetPosition(s32, f32 *);
void bacamera_setOffsetPosition(s32, f32 *);

void ncbadeflect_pushFromSphere(s32 arg0, f32 *arg1, f32 arg2, f32 arg3, f32 arg4) {
    f32 dist;
    f32 radius;
    s32 pad;
    f32 step;
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];

    ml_vec3f_assign_value(sp34, arg1[0], arg1[1] + arg2, arg1[2]);
    bacamera_getOffsetPosition(arg0, sp4C);
    ml_getdiff_vec3f(sp40, sp4C, sp34);
    dist = sp40[0] * sp40[0] + sp40[1] * sp40[1] + sp40[2] * sp40[2];
    radius = arg3 + 80.0f;
    if (radius * radius < dist) {
        return;
    }
    dist = sqrtf(dist);
    step = ml_min_f(time_getDelta() * arg4, radius - dist);
    if (dist == 0.0f) {
        ml_vec3f_assign_value(sp40, rand_f(), rand_f(), rand_f());
    }
    ml_vec3f_set_length(sp40, step);
    ml_vec3f_add(sp4C, sp40);
    bacamera_setOffsetPosition(arg0, sp4C);
}
