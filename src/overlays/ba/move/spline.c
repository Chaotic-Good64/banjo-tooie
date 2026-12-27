#include "ba/move/spline.h"

void bamovespline_updateTarget(PlayerState*);

void bamovespline_updateVelocity(PlayerState* self)
{
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    f32 sp28[3];

    ml_vec3f_getVecFromYaw(self->unkC8->unk1C, self->unkC8->targetYaw, self->unkC8->targetHorizVelocity);
    sp34[0] = self->unkC8->velocity[0];
    sp34[1] = 0.0f;
    sp34[2] = self->unkC8->velocity[2];
    ml_vec3f_copy(sp28, self->unkC8->unk1C);
    sp28[1] = 0.0f;
    ml_getScaledVec3f(sp4C, sp28, mapSpline_getVelocityScale(2));
    ml_getScaledVec3f(sp40, sp34, mapSpline_getVelocityScale(2));
    ml_vec3f_subtract(sp4C, sp40);
    ml_vec3f_apply_scale(sp4C, time_getDelta() * 30.0f);
    ml_vec3f_add(self->unkC8->velocity, sp4C);
    func_800F2168(self->unkC8->velocity, 0.0001f);
}

void bamovespline_setMode(PlayerState* self, s32 arg1)
{
    switch (arg1)
    {
        case 2:
        case 4:
            break;
        case 1:
            self->unkC8->unk91 = 0;
            self->unkC8->unk92 = 0;
            self->unkC8->unkA8 = 0.0f;
            break;
        case 3:
            player_getCoords(self, self->unkC8->unk9C);
            break;
    }
    self->unkC8->unk90 = arg1;
}


void bamovespline_getFacing(PlayerState* self, f32* arg1)
{
    s32 pad;
    f32 sp20[3];

    if (self->unkC8->unk90 == 4)
    {
        spline_getFacing(spline_get(self->unkC8->unk94), self->unkC8->unk98, arg1, sp20);
        return;
    }
    ml_vec3f_assign_value(arg1, 0.0f, 1.0f, 0.0f);
}

s32 bamovespline_isNearStart(PlayerState* self, f32 arg1) {
    Unk800C7A68* sp34;
    f32 sp28[3];
    f32 sp1C[3];

    if (self->unkC8->unk90 != 4) {
        return 0;
    }
    if (self->unkC8->unkA8 >= 0.0f) {
        return 0;
    }
    sp34 = spline_get(self->unkC8->unk94);
    spline_getPointAtProgress(sp34, self->unkC8->unk98, sp28);
    spline_getPointAtProgress(sp34, 0.0f, sp1C);

    return ml_vec3f_distance_sq(sp28, sp1C) < SQ(arg1);
}

s32 bamovespline_hasReachedForwardEnd(PlayerState* self) {
    return self->unkC8->unk91;
}

s32 bamovespline_entrypoint_3(PlayerState* self) {
    return self->unkC8->unk92;
}

s32 bamovespline_isActive(PlayerState* self) {
    return self->unkC8->unk90 == 4;
}

void bamovespline_entrypoint_5(PlayerState* self)
{
}
void bamovespline_reset(PlayerState* self) {
    self->unkC8->unk90 = 0;
    bamovespline_setMode(self, 1);
}

void bamovespline_setSpline(PlayerState* self, s32 arg1) {
    self->unkC8->unk94 = arg1;
}

void bamovespline_start(PlayerState* self)
{
    bamovespline_setMode(self,0x2);
}

void bamovespline_setProgress(PlayerState* self, f32 arg1) {
    self->unkC8->unk98 = arg1;
    bamovespline_setMode(self, 4);
}
void bamovespline_updateTarget(PlayerState* self)
{
    f32 sp54;
    s32 sp50;
    f32 sp4C;
    f32 sp48;
    f32 sp3C[3];
    f32 sp30[3];
    Unk800C7A68* sp2C;
    f32 temp;

    sp2C = spline_get(self->unkC8->unk94);
    ml_vec3f_copy(sp30, self->unkC8->unk9C);
    spline_getPointAtProgress(sp2C, self->unkC8->unk98, sp3C);
    sp4C = ml_getYawBetween(sp30, sp3C);
    if (bastick_distance(self) != 0.0f)
    {
        temp = ml_balancedNormalizeAngle_diff_f(sp4C, bastick_getAngleRelativeToBanjo(self));
        if (mlAbsF(temp) < 90.0f)
        {
            baphysics_set_target_yaw(self, sp4C);
        }
        else
        {
            baphysics_set_target_yaw(self, ml_normalizeAngle_f(sp4C + 180.0f));
        }
    }
    bamovespline_updateVelocity(self);
    sp48 = ml_balancedNormalizeAngle_diff_f(sp4C, self->unkC8->targetYaw);

    self->unkC8->unk92 = mlAbsF(sp48) > 40.0f;
    sp54 = ml_vec2f_magnitude(self->unkC8->velocity) * time_getDelta();
    self->unkC8->unkA8 = sp54;
    ml_getdiff_vec3f(self->unkC8->cycleVelocity, sp3C, sp30);
    ml_vec3f_set_length(self->unkC8->cycleVelocity, sp54);
    if (mlAbsF(sp48) > 90.0f) {
        ml_vec3f_apply_scale(self->unkC8->cycleVelocity, -1.0f);
    }
    ml_vec3f_add(self->unkC8->targetPos, self->unkC8->cycleVelocity);
    if (ml_vec3f_distance(sp3C, sp30) < ml_vec3f_distance(self->unkC8->targetPos, sp30))
    {
        bamovespline_setMode(self, 4);
    }
}

void bamovespline_updateProgress(PlayerState* self)
{
    f32 sp3C;
    f32 sp30[3];
    Unk800C7A68* sp2C;

    if (bastick_distance(self) != 0.0f)
    {
        baphysics_set_target_yaw(self, bastick_getAngle(self));
    }
    bamovespline_updateVelocity(self);
    sp2C = spline_get(self->unkC8->unk94);
    spline_getPointAtProgress(sp2C, self->unkC8->unk98, sp30);
    sp3C = ml_vec2f_magnitude(self->unkC8->velocity);
    sp3C = sp3C;
    if (baphysics_get_target_yaw(self) > 180.0f) {
        sp3C = -sp3C;
    }
    sp3C = sp3C;
    self->unkC8->unk98 = spline_advanceProgress(sp2C, self->unkC8->unk98, sp3C);
    self->unkC8->unkA8 = sp3C;
    self->unkC8->unk91 = sp3C > 0.0f && self->unkC8->unk98 == 1.0f;
    self->unkC8->unk92 = sp3C < 0.0f && self->unkC8->unk98 == 0;
    spline_getPointAtProgress(sp2C, self->unkC8->unk98, self->unkC8->targetPos);
    ml_getdiff_vec3f(self->unkC8->cycleVelocity, self->unkC8->targetPos, sp30);
}

void bamovespline_update(PlayerState* self)
{
    f32 sp2C[3];
    s32 pad;

    switch (self->unkC8->unk90)
    {
        case 2:
            player_getCoords(self, sp2C);
            self->unkC8->unk98 = spline_findProgressAtPosition(spline_get(self->unkC8->unk94), sp2C);
            bamovespline_setMode(self, 3);
            return;
        case 3:
            bamovespline_updateTarget(self);
            return;
        case 4:
            bamovespline_updateProgress(self);
            return;
    }
}