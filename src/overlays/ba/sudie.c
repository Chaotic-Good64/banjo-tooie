#include "ba/sudie.h"

void basudie_startDeath(PlayerState*, f32, f32, f32, f32, f32);

void basudie_updateControlMode(PlayerState* self)
{
    player_updateControlMode(self);
}

void basudie_startGlobalDeath(PlayerState* self)
{
	if (character_isSplitActive() == 0)
	{
		event_sendToAllActors(0x9F, self->unk184);
		func_800F90F8(1);
		func_800C0658();
	}
}

void basudie_startFall(PlayerState* self, f32 arg1, f32 arg2, f32 arg3)
{
	basudie_startDeath(self, arg1, arg2, arg3, 30.0f, 3.5f);
}

void basudie_startCustomFall(PlayerState* self, f32 arg1, f32 arg2, f32 arg3, f32 arg4)
{
	basudie_startDeath(self, arg1, arg2, arg3, arg4, 3.5f);
}

void basudie_startDeath(PlayerState* self, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5)
{
	f32 sp4C;
	f32 sp40[3];
	f32 sp34[3];

	basudie_startGlobalDeath(self);
	player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 2, BA_PHYSICS_3_LOCKED_ROTATION);
	player_getCoords(self, sp40);
	func_800A32C4(self, sp34);
	ml_getYawBetweenIfDistinct(sp34, sp40, &sp4C);
	yaw_setIdeal(self, ml_normalizeAngle_f(sp4C + 180.0f));
	yaw_applyIdeal(self);
	baphysics_set_target_horizontal_velocity(self, arg1);
	baphysics_set_target_yaw(self, sp4C);
	baphysics_set_horizontal_velocity(self, sp4C, baphysics_get_target_horizontal_velocity(self));
	baphysics_set_vertical_velocity(self, arg2);
	baphysics_set_gravity(self, arg3);
	player_disableCollision(self);
	baeyes_close(self);
	bacamctrl_setForcedState(self, 0xA);
	camera_startLetterbox(camera_getViewport(self), 2);
	_ncbadie_setHeightOffset(bacamctrl_getPlayerCamera(self), arg4);
	player_startDeathMusic(self);
	_batimer_set(self, 9, arg5);
}

void basudie_updateDeath(PlayerState* self)
{
	player_tiltToFullFloorSlope(self, 0);
	if (_batimer_decrement(self, 9) != 0)
	{
		basudie_updateControlMode(self);
	}
}

void basudie_endDeath(PlayerState* self)
{
	baphysics_reset_gravity(self);
	bacamctrl_clearOverrideState(self);
	camera_stopLetterbox(camera_getViewport(self), 2);
	baeyes_open(self);
}

int basudie_isUnderwaterDeath(PlayerState* self)
{
	f32 sp24;
	f32 sp20;

	sp24 = player_getWaterHeight(self);
	sp20 = player_getGroundHeight(self);

	return _batimer_get(self, 9) != 0.0f && player_isOverWater(self) && player_inWater(self) && player_getCoordVertical(self) < sp24 - 150.0f && sp24 - sp20 > 100.0f;
}

void basudie_clearDeathCamera(PlayerState* self) {
	bs_popControlFlags(self);
	bacamctrl_clearOverrideState(self);
	camera_stopLetterbox(camera_getViewport(self), 2);
}

void basudie_startExplosiveDeath(PlayerState* self, f32 arg1) {
	bs_pushControlFlags(self, 0x20);
	basudie_startGlobalDeath(self);
	player_disableCollision(self);
	bacamctrl_setForcedState(self, 0xA);
	camera_startLetterbox(camera_getViewport(self), 2);
	_ncbadie_setHeightOffset(bacamctrl_getPlayerCamera(self), arg1);
	player_startDeathMusic(self);
	_batimer_set(self, 9, 3.6f);
	_bashake_playAtPlayer(self, 3, 2);
}

void basudie_updateExplosiveDeath(PlayerState* self) {
	if (_batimer_decrement(self, 9) != 0) {
		basudie_updateControlMode(self);
	}
}

void basudie_respondToInterrupt(PlayerState* self)
{
    bs_getInterruptType(self);
    bainterrupt_handleInterrupt(self);
}
void basudie_updateTerminalVelocity(PlayerState* self) {
	if (player_inWater(self) != 0) {
		baphysics_set_terminal_velocity(self, -250.0f);
		return;
	}
	baphysics_reset_terminal_velocity(self);
}