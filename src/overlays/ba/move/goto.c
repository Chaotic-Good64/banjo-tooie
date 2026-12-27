#include "ba/move/goto.h"

void bamovegoto_setState(PlayerState* self, s32 arg1)
{
    if ((arg1 == 0) || (arg1 == 6))
    {
        baphysics_set_target_horizontal_velocity(self, 0.0f);
        baphysics_set_velocity(self, NULL);
    }
    self->unkC8->unk54 = arg1;
}

void bamovegoto_init(PlayerState* self) {
    self->unkC8->unk80 = 0;
    self->unkC8->unk7C = 0;
    self->unkC8->unk78 = 0;
    self->unkC8->unk55 = 1;
    self->unkC8->unk56 = 0;
    self->unkC8->unk54 = 0;
    self->unkC8->unk70 = 1.0f;
    self->unkC8->unk74 = 0.0f;
    ml_vec3f_clear(self->unkC8->unk58);
    ml_vec3f_clear(self->unkC8->unk64);
}

void bamovegoto_teleportToTarget(PlayerState* self)
{
    ml_vec3f_copy(self->unkC8->targetPos, self->unkC8->unk64);
    player_setCoords(self, self->unkC8->unk64);
    bamovegoto_setState(self, 6);
}

f32 bamovegoto_getElapsedTime(PlayerState* self) {
    return self->unkC8->unk74;
}

void bamovegoto_getTargetDistance(PlayerState* self) {
    ml_vec3f_distance(self->unkC8->unk58, self->unkC8->unk64);
}

s32 bamovegoto_isFinished(PlayerState* self) {
    return self->unkC8->unk54 == 6;
}

void bamovegoto_start(PlayerState* self)
{
    bamovegoto_setState(self,0);
}

void bamovegoto_resetState(PlayerState* self) {
    self->unkC8->unk54 = 0;
}

void bamovegoto_setDuration(PlayerState* self, f32 arg1) {
    self->unkC8->unk70 = arg1;
}

void bamovegoto_setSpeed(PlayerState* self, f32 arg1) {
    self->unkC8->unk78 = arg1;
}

void bamovegoto_setMovementMode(PlayerState* self, s32 arg1) {
    self->unkC8->unk55 = arg1;
}

void bamovegoto_setGravityEnabled(PlayerState* self, s32 arg1) {
    self->unkC8->unk56 = arg1;
}

void bamovegoto_setMovementCallbacks(PlayerState* self, s32 arg1, s32 arg2) {
    self->unkC8->unk80 = arg1;
    self->unkC8->unk7C = arg2;
}

void bamovegoto_setTargetPosition(PlayerState* self, f32* arg1) {
    ml_vec3f_copy(self->unkC8->unk64, arg1);
}

void bamovegoto_startMovement(PlayerState* self)
{
    baphysics_set_type(self, BA_PHYSICS_C_GOTO);
    if (self->unkC8->unk55 == 1)
    {
        bamovegoto_setState(self, 2);
        return;
    }
    bamovegoto_setState(self, 4);
}

void bamovegoto_update(PlayerState* self)
{
    f32 sp64;
    f32 sp60;
    f32 sp54[3];
    f32 sp48[3];
    f32 sp44;
    f32 sp38[3];

    switch (self->unkC8->unk54)
    {
    case 2:
        player_getCoords(self, self->unkC8->unk58);
        if (self->unkC8->unk78 != 0/*.0f*/)
        {
            ml_getdiff_vec3f(sp54, self->unkC8->unk64, self->unkC8->unk58);
            self->unkC8->unk70 = ml_vec2f_magnitude(sp54) / self->unkC8->unk78;
        }
        self->unkC8->unk74 = 0.0f;
        baphysics_set_velocity(self, NULL);
        baphysics_set_target_horizontal_velocity(self, 0/*.0f*/);
        bamovegoto_setState(self, 3);
        break;
    case 3:
        self->unkC8->unk74 += time_getDelta();
        sp64 = ml_map_f(self->unkC8->unk74, 0.0f, self->unkC8->unk70, 0.0f, 1.0f);
        if (self->unkC8->unk80 != 0)
        {
            sp60 = self->unkC8->unk80(self, sp64);
        }
        else
        {
            sp60 = sp64;
        }
        ml_vec3f_copy(sp48, self->unkC8->targetPos);
        self->unkC8->targetPos[0] = ml_mapNormal_f(sp60, self->unkC8->unk58[0], self->unkC8->unk64[0]);
        self->unkC8->targetPos[1] = ml_mapNormal_f(sp60, self->unkC8->unk58[1], self->unkC8->unk64[1]);
        self->unkC8->targetPos[2] = ml_mapNormal_f(sp60, self->unkC8->unk58[2], self->unkC8->unk64[2]);
        if (self->unkC8->unk7C != NULL)
        {
            self->unkC8->unk7C(self, self->unkC8->targetPos, sp64);
        }
        ml_getdiff_vec3f(self->unkC8->velocity, self->unkC8->targetPos, sp48);
        ml_vec3f_apply_scale(self->unkC8->velocity, 1.0f / time_getDelta());
        baphysics_set_target_horizontal_velocity(self, ml_vec3f_magnitude(self->unkC8->velocity));
        if (sp64 == 1.0f)
        {
            bamovegoto_setState(self, 6);
        }
        break;
    case 4:
        player_getCoords(self, self->unkC8->unk58);
        bamovegoto_setState(self, 5);
        break;
    case 5:
        sp44 = time_getDelta();
        ml_getdiff_vec3f(sp38, self->unkC8->unk64, self->unkC8->targetPos);
        sp38[1] = 0/*.0f*/;
        if (ml_vec2f_magnitude(sp38) <= (self->unkC8->unk78 * sp44))
        {
            bamovegoto_setState(self, 6);
        }
        else
        {
            ml_vec3f_set_length(sp38, self->unkC8->unk78);
        }
        self->unkC8->velocity[0] = sp38[0];
        self->unkC8->velocity[2] = sp38[2];
        if (self->unkC8->unk56 != 0)
        {
            self->unkC8->velocity[1] += self->unkC8->gravity * sp44;
            if (self->unkC8->velocity[1] < self->unkC8->terminalVelocity)
            {
                self->unkC8->velocity[1] = self->unkC8->terminalVelocity;
            }
        }
        ml_getScaledVec3f(self->unkC8->cycleVelocity, self->unkC8->velocity, sp44);
        baphysics_set_target_horizontal_velocity(self, ml_vec3f_magnitude(self->unkC8->velocity));
        ml_vec3f_add(self->unkC8->targetPos, self->unkC8->cycleVelocity);
        break;
    case 0:
        break;
    case 1:
        break;
    case 6:
        break;
    }
}
