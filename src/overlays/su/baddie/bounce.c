#include "common.h"

void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
void ml_vec3f_apply_scale(f32 *, f32);
void subaddiebounce_initVelocity(Actor *actor)
{
    f32 velocity = *(f32 *)((u8 *)actor + 0x24);
    f32 time = 0.0f;
    f32 y = actor->position[1];
    f32 *dest = (f32 *)((u8 *)actor + 0x28);
    f32 step = 1.0f / 60.0f;

    while (velocity > 0.0f || *(f32 *)((u8 *)actor + 0x1C) < y) {
        time += step;
        y += velocity * step;
        velocity += *(f32 *)((u8 *)actor + 0x34) * step;
    }
    ml_getdiff_vec3f(dest, (f32 *)((u8 *)actor + 0x18), actor->position);
    ml_vec3f_apply_scale(dest, 1.0f / time);
    *(f32 *)((u8 *)actor + 0x2C) = *(f32 *)((u8 *)actor + 0x24);
}

f32 time_getDelta(void);
void ml_getScaledVec3f(f32 *, f32 *, f32);
void ml_vec3f_add(f32 *, f32 *);

s32 subaddiebounce_update(Actor *this) {
    f32 dt = time_getDelta();
    f32 step[3];

    if (this->actorDataf[1] < this->position[1] || this->actorDataf[5] > 0.0f) {
        ml_getScaledVec3f(step, &this->actorDataf[4], dt);
        ml_vec3f_add(this->position, step);
        if (this->position[1] < this->actorDataf[1]) {
            this->position[1] = this->actorDataf[1];
            this->actorDataf[4] = 0.0f;
            this->actorDataf[6] = 0.0f;
            this->actorDataf[5] *= -0.5f;
            return 1;
        }
        this->actorDataf[5] += this->actorDataf[7] * dt;
        return 0;
    }
    return 1;
}

f32 time_getDelta(void);

s32 subaddiebounce_updateVertical(Actor *this) {
    f32 dt = time_getDelta();
    f32 floor = *(f32 *)((u8 *)this + 0x1C);

    if ((floor < this->position[1]) || (0.0f < *(f32 *)((u8 *)this + 0x2C))) {
        this->position[1] += *(f32 *)((u8 *)this + 0x2C) * dt;
        if (this->position[1] < floor) {
            this->position[1] = floor;
            *(f32 *)((u8 *)this + 0x2C) *= -0.5f;
            return 1;
        }
        *(f32 *)((u8 *)this + 0x2C) += *(f32 *)((u8 *)this + 0x34) * dt;
        return 0;
    }
    return 1;
}
