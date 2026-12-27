#include "ba/physics.h"

extern f32 D_80117EF0;
extern f32 D_80117EF4;

s32 func_8009AD70() 
{
    return 0xF;
}

s32 func_8009AD78(PlayerState* self, s32 arg1) {
    return self->unkC4[arg1];
}

void func_8009AD88(s32 arg0) 
{
}

void func_8009AD90(PlayerState* self)
{
	s32 var_v0;
	for (var_v0 = 0; var_v0 != 0xF; var_v0++)
	{
		self->unkC4[var_v0] = 0;
	}
}

void func_8009ADF0(PlayerState* self, s32 arg1, s32 arg2) {
    self->unkC4[arg1] = arg2;
}

s32 baphysics_getStructSize() 
{
    return sizeof(ba_unknown_C8_s);
}

void baphysics_regular_movement(PlayerState* self) {
	f32 sp7C[3];
	f32 sp70[3];
	f32 sp64[3];
	f32 sp58[3];
	f32 sp4C[3];
	f32 sp40[3];
	f32 sp3C;
	f32 sp38;
	f32 var_f12;

	ml_vec3f_getVecFromYaw(self->unkC8->unk1C, self->unkC8->targetYaw, self->unkC8->targetHorizVelocity*self->unkC8->unk50);
	sp64[0] = self->unkC8->velocity[0];
	sp64[1] = 0.0f;
	sp64[2] = self->unkC8->velocity[2];
	ml_vec3f_copy(sp58, self->unkC8->unk1C);
	sp58[1] = 0.0f;
	if (player_isTouchingFloor(self) != 0)
	{
		player_getFloorNormal(self, sp4C);
		ml_vec3f_getNormalized(sp40, sp58);
		sp3C = ml_vec3f_dot_product(sp40, sp4C);
		sp38 = bs_get_slope_tolerance(self);
		if (sp3C != 0.0f)
		{
			if (sp3C < 0.0f)
			{
				if (player_isOnSlope(self) != 0)
				{
					sp38 = ml_map_f(sp38, 0.0f, 1.0f, sp3C * 0.5f, -1.0f);
				}
				else
				{
					sp38 = sp3C * 0.5f;
				}
				ml_vec3f_apply_scale(sp58, 1.0f + sp38);
			}
			else
			{
				ml_vec3f_apply_scale(sp58, (0, 1.0f) + sp3C * 0.2f);
			}
		}
	}
	ml_getScaledVec3f(sp7C, sp58, player_getSpeed(self));
	ml_getScaledVec3f(sp70, sp64, player_getSpeed(self));
	ml_vec3f_subtract(sp7C, sp70);
	ml_vec3f_apply_scale(sp7C, time_getDelta() * 30.0f);
	ml_vec3f_add(self->unkC8->velocity, sp7C);
	self->unkC8->velocity[1] += (self->unkC8->gravity * time_getDelta());
	if (self->unkC8->velocity[1] < self->unkC8->terminalVelocity)
	{
		self->unkC8->velocity[1] = self->unkC8->terminalVelocity;
	}
	ml_getScaledVec3f(self->unkC8->cycleVelocity, self->unkC8->velocity, time_getDelta());
	ml_vec3f_add(self->unkC8->targetPos, self->unkC8->cycleVelocity);
	func_800F2168(self->unkC8->velocity, 0.0001f);
}

void baphysics_easeToTargetVelocity(PlayerState* self) {
	f32 sp2C[3];
	f32 gameSpeed;

	gameSpeed = time_getDelta();
	ml_getdiff_vec3f(sp2C, self->unkC8->unk1C, self->unkC8->velocity);
	ml_vec3f_apply_scale(sp2C, self->unkC8->unk44 * gameSpeed);
	if (((SQ(sp2C[0]) + SQ(sp2C[1]) + SQ(sp2C[2]))) < 0.02f)
	{
		ml_vec3f_copy(self->unkC8->velocity, self->unkC8->unk1C);
	}
	else
	{
		ml_vec3f_add(self->unkC8->velocity, sp2C);
	}
	ml_getScaledVec3f(self->unkC8->cycleVelocity, self->unkC8->velocity, gameSpeed);
	ml_vec3f_add(self->unkC8->targetPos, self->unkC8->cycleVelocity);
}

void baphysics_frictionless_movement(PlayerState* self)
{
    f32 gameSpeed;
    f32 temp_f2;

	gameSpeed = time_getDelta();
    self->unkC8->velocity[1] += self->unkC8->gravity * gameSpeed;
    temp_f2 = self->unkC8->terminalVelocity;
    if (self->unkC8->velocity[1] < temp_f2)
    {
        self->unkC8->velocity[1] = temp_f2;
    }
    ml_getScaledVec3f(self->unkC8->cycleVelocity, self->unkC8->velocity, gameSpeed);
    ml_vec3f_add(self->unkC8->targetPos, self->unkC8->cycleVelocity);
}

void baphysics_applyGravity(PlayerState* self) {
    f32 gameSpeed;
    f32 temp_f12;
    f32 var_f2;

    gameSpeed = time_getDelta();

    self->unkC8->velocity[1] += self->unkC8->gravity * gameSpeed;

    var_f2 = self->unkC8->velocity[1];
    temp_f12 = self->unkC8->terminalVelocity;

    if (var_f2 < temp_f12) {
        self->unkC8->velocity[1] = temp_f12;
        var_f2 = self->unkC8->velocity[1];
    }

    self->unkC8->cycleVelocity[1] = var_f2 * gameSpeed;
    self->unkC8->targetPos[1] += self->unkC8->cycleVelocity[1];
}

void baphysics_climbing_movement(PlayerState* self)
{
	f32 sp3C[3];
	f32 sp30[3];
	player_getClimbBase_pos(self, sp30);
	self->unkC8->targetPos[0] = sp30[0];
	self->unkC8->targetPos[2] = sp30[2];
	if (player_getClimbType(self) == 2)
	{
		ml_vec3f_getVecFromYaw(sp3C, ml_normalizeAngle_f(player_getLadderAngle(self) + 180.0f), -player_getPoleThickness(self));
	}
	else
	{
		ml_vec3f_getVecFromYaw(sp3C, yaw_get(self), -player_getPoleThickness(self));
	}

	self->unkC8->targetPos[0] += sp3C[0];
	self->unkC8->targetPos[1] += sp3C[1];
	self->unkC8->targetPos[2] += sp3C[2];
	self->unkC8->unk1C[0] = self->unkC8->unk1C[2] =
	self->unkC8->velocity[0] = self->unkC8->velocity[2] = 0.0f;
	baphysics_easeToTargetVelocity(self);
}

void baphysics_simple_velocity_movement(PlayerState* self)
{
    ml_vec3f_copy(self->unkC8->cycleVelocity, self->unkC8->velocity);
    ml_vec3f_apply_scale(self->unkC8->cycleVelocity, time_getDelta());
    ml_vec3f_add(self->unkC8->targetPos, self->unkC8->cycleVelocity);
}

void baphysics_updateCycleVelocity(PlayerState* self)
{
    f32 sp1C[3];

    player_getCoords(self, sp1C);
    ml_getdiff_vec3f(self->unkC8->cycleVelocity, self->unkC8->targetPos, sp1C);
}

void baphysics_updateTransformBob(PlayerState* self)
{
    self->unkC8->unk4C += time_getDelta();
    self->unkC8->targetPos[1] = self->unkC8->unk48 + (func_80013970(ml_quotient_fractional_f(self->unkC8->unk4C, 1.2f) * 360.0f) * 5.0f);
}

void baphysics_get_cycleVelocity_vec3f(PlayerState* self, f32 arg1[3]) 
{
    ml_vec3f_copy(arg1, self->unkC8->cycleVelocity);
}

void baphysics_init(PlayerState* self)
{
    self->unkC8->currentPhysicsType = 0;
    self->unkC8->unk50 = 1.0f;
    ml_vec3f_assign_value(self->unkC8->velocity, 0.0f, -1.0f, 0.0f);
    ml_vec3f_clear(self->unkC8->unk1C);
    ml_vec3f_clear(self->unkC8->cycleVelocity);
    ml_vec3f_clear(self->unkC8->targetPos);
    self->unkC8->unk44 = 2.0f;
    baphysics_reset_terminal_and_grav(self);
}
void baphysics_update(PlayerState* self)
{
	f32 temp_t6;
	player_getCoords(self, self->unkC8->targetPos);
	self->unkC8->unk50 *= player_getSpeedModifier(self);
	switch (self->unkC8->currentPhysicsType)
	{
		case BA_PHYSICS_0_NONE:
			break;
		case BA_PHYSICS_C_GOTO:
			_bamovegoto_update(self);
			break;
		case BA_PHYSICS_B_TRANSFORM:
			baphysics_updateTransformBob(self);
			break;
		case 8:
			baphysics_simple_velocity_movement(self);
			break;
		case BA_PHYSICS_1_NO_FRICTION:
			baphysics_frictionless_movement(self);
			break;
		case BA_PHYSICS_9_NO_GRAVITY:
			baphysics_easeToTargetVelocity(self);
			break;
		case BA_PHYSICS_2_NORMAL:
			baphysics_set_target_yaw(self, yaw_getIdeal(self));
			baphysics_regular_movement(self);
			break;
		case BA_PHYSICS_5_INVERTED_YAW:
			baphysics_set_target_yaw(self, ml_normalizeAngle_f(yaw_getIdeal(self) + 180.0f));
			baphysics_regular_movement(self);
			break;
		case BA_PHYSICS_3_LOCKED_ROTATION:
			baphysics_regular_movement(self);
			break;
		case 13:
			_bamoveledge_entrypoint_3(self);
			break;
		case BA_PHYSICS_6_AIRBORNE:
			if (bastick_distance(self) > 0.0f)
			{
				baphysics_set_target_yaw(self, bastick_getAngleRelativeToBanjo(self));
			}
			baphysics_regular_movement(self);
			break;
		case BA_PHYSICS_A_CLIMB:
			baphysics_climbing_movement(self);
			break;
		case 16:
			_bsfirstp_updatePhysics(self);
			baphysics_regular_movement(self);
			baphysics_updateCycleVelocity(self);
			break;
		case 17:
			_bsfirstp_updatePhysics(self);
			baphysics_applyGravity(self);
			break;
		case BA_PHYSICS_E_WIDETURN:
			baphysics_set_target_yaw(self, yaw_get(self));
			baphysics_regular_movement(self);
			break;
		case 15:
			_bamovethrust_update(self);
			break;
		case 18:
			_bamovespline_update(self);
			break;
		case 19:
			_bamovehover_updatePosition(self);
			break;
	}
	player_setCoords(self, self->unkC8->targetPos);
	self->unkC8->unk50 = 1.0f;
}
void baphysics_reset_horizontal_velocity(PlayerState* self)
{
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    self->unkC8->velocity[2] = 0.0f;
    self->unkC8->velocity[0] = self->unkC8->velocity[2];
}

void baphysics_set_type(PlayerState* self, BaPhysicsType nextType)
{
	BaPhysicsType currentType;
	currentType = self->unkC8->currentPhysicsType;
	if (currentType == nextType)
	{
		return;
	}

	switch (currentType)
	{
		case BA_PHYSICS_D_END:
			_bamoveledge_entrypoint_1(self);
			break;
		case 15:
			_bamovethrust_entrypoint_0(self);
			break;
		case BA_PHYSICS_C_GOTO:
			_bamovegoto_start(self);
			break;
		case 18:
			_bamovespline_entrypoint_5(self);
			break;
		case 19:
			_bamovehover_entrypoint_0(self);
			break;
		default:
			break;
		}
	self->unkC8->currentPhysicsType = nextType;
	switch (nextType)
	{
		case BA_PHYSICS_C_GOTO:
			_bamovegoto_resetState(self);
			return;
		case BA_PHYSICS_D_END:
			_bamoveledge_entrypoint_2(self);
			return;
		case BA_PHYSICS_B_TRANSFORM:
			if (currentType != nextType)
			{
				self->unkC8->unk48 = self->unkC8->targetPos[1];
				self->unkC8->unk4C = 0.0f;
				return;
			}
			break;
		case 15:
			_bamovethrust_initParams(self);
			return;
		case 18:
			_bamovespline_reset(self);
			return;
		case 19:
			_bamovehover_entrypoint_1(self);
			break;
		default:
			break;
	}
}

void baphysics_set_target_velocity(PlayerState* self, f32* arg1)
{
    if (arg1 != NULL)
    {
        ml_vec3f_copy(self->unkC8->unk1C, arg1);
        return;
    }
    ml_vec3f_clear(self->unkC8->unk1C);
}

void baphysics_set_target_coords(PlayerState* self, f32* arg1) {
    ml_vec3f_copy(self->unkC8->targetPos, arg1);
}

void baphysics_set_target_horizontal_velocity(PlayerState* self, f32 vel) {
    self->unkC8->targetHorizVelocity = vel;
}

void baphysics_set_target_yaw(PlayerState* self, f32 target_yaw) {
    self->unkC8->targetYaw = ml_normalizeAngle_f(target_yaw);
}

void baphysics_snap_horizontal_velocity(PlayerState* self, f32 arg1)
{
    baphysics_set_target_horizontal_velocity(self, arg1);
    ml_vec3f_getVecFromYaw(self->unkC8->unk1C, self->unkC8->targetYaw, self->unkC8->targetHorizVelocity);
    self->unkC8->unk1C[1] = 0.0f;
    self->unkC8->velocity[0] = self->unkC8->unk1C[0];
    self->unkC8->velocity[2] = self->unkC8->unk1C[2];
}

void baphysics_set_vertical_velocity(PlayerState* self, f32 arg1) {
    self->unkC8->velocity[1] = arg1;
}

void baphysics_set_horizontal_velocity(PlayerState* self, f32 yaw, f32 vel) {
    ml_vec3f_getVecFromYaw(self->unkC8->velocity, yaw, vel);
}

void baphysics_set_velocity(PlayerState* self, f32* arg1)
{
    if (arg1 != NULL)
    {
        ml_vec3f_copy(self->unkC8->velocity, arg1);
        return;
    }
    ml_vec3f_clear(self->unkC8->velocity);
}

f32 baphysics_get_gravity(PlayerState* self) {
    return self->unkC8->gravity;
}

f32 baphysics_get_terminal_velocity(PlayerState* self) {
    return self->unkC8->terminalVelocity;
}

BaPhysicsType baphysics_get_physics_type(PlayerState* self) {
    return self->unkC8->currentPhysicsType;
}

f32 baphysics_get_target_horizontal_velocity(PlayerState* self) {
    return self->unkC8->targetHorizVelocity;
}
f32 baphysics_get_target_vertical_velocity(PlayerState* self) {
    return self->unkC8->unk1C[1];
}

f32 baphysics_get_target_yaw(PlayerState* self) {
    return self->unkC8->targetYaw;
}

void baphysics_get_velocity_vec3f(PlayerState* self, f32* arg1) { ml_vec3f_copy(arg1, self->unkC8->velocity); }

f32 baphysics_get_vertical_velocity(PlayerState* self) {
    return self->unkC8->velocity[1];
}
f32 baphysics_get_horizontal_velocity(PlayerState* self)
{
    f32 temp_f0;
    f32 temp_f2;
    temp_f0 = self->unkC8->velocity[2];
    temp_f2 = self->unkC8->velocity[0];
    return sqrtf(SQ(temp_f0) + SQ(temp_f2));
}

f32 baphysics_get_velocity(PlayerState* self) {
    return ml_vec3f_magnitude(self->unkC8->velocity);
}

f32 baphysics_get_horizontal_velocity_percentage(PlayerState* self) {
    f32 currentVel;
    f32 targetVel;
    f32 var_f12;

	currentVel = baphysics_get_horizontal_velocity(self);
	targetVel = baphysics_get_target_horizontal_velocity(self);
    if (currentVel < targetVel) {
        var_f12 = currentVel / targetVel;
    }
    else {
        var_f12 = 1.0f;
    }
    return var_f12;
}

void baphysics_get_target_coords(PlayerState* self, f32* arg1) {
    ml_vec3f_copy(arg1, self->unkC8->targetPos);
}

void baphysics_reset_terminal_and_grav(PlayerState* self)
{
    baphysics_reset_gravity(self);
    baphysics_reset_terminal_velocity(self);
}

void baphysics_set_velocity_ease_rate(PlayerState* self, f32 arg1) {
    self->unkC8->unk44 = arg1;
}

void baphysics_reset_gravity(PlayerState* self) {
    baphysics_set_gravity(self, D_80117EF0);
}

void baphysics_reset_terminal_velocity(PlayerState* self) {
    baphysics_set_terminal_velocity(self, D_80117EF4);
}

void baphysics_set_gravity(PlayerState* self, f32 arg1)
{
    self->unkC8->gravity = arg1;
}

void baphysics_set_terminal_velocity(PlayerState* self, f32 arg1) {
    self->unkC8->terminalVelocity = arg1;
}

s32 baphysics_is_horizontal_speed_within(PlayerState* self, f32 arg1)
{
    f32 temp_f0;
    f32 temp_f2;
    s32 var_v0;

    var_v0 = 0;
    temp_f0 = self->unkC8->velocity[2];
    temp_f2 = self->unkC8->velocity[0];
    return ((SQ(temp_f0) + SQ(temp_f2)) <= SQ(arg1));
}

void baphysics_setFrameSpeedScale(PlayerState* self, f32 arg1) {
    self->unkC8->unk50 = arg1;
}