#include "bs/tnt.h"


extern s32 D_80802230_bstnt;
extern s32 D_8080223C_bstnt;
extern s32 D_80802284_bstnt;
extern s32 D_808022CC_bstnt;
extern s32 D_808022FC_bstnt;
extern s32 D_80802328_bstnt;
extern s32 D_808023C8_bstnt;
extern s32 D_808023F8_bstnt[];
extern s32 D_80802408_bstnt[];
extern s32 D_80802418_bstnt;
extern s32 D_8080246C_bstnt;
extern s32 D_808024B8_bstnt;
extern s32 D_80802504_bstnt;
extern s32 D_8080254C_bstnt[];
extern s32 D_8080255C_bstnt[];
extern s32 D_8080256C_bstnt[];
extern s32 D_8080257C_bstnt[];
extern s32 D_8080258C_bstnt[];
extern s32 D_8080259C_bstnt[];
extern s32 D_808025AC_bstnt[];
extern s32 D_808025BC_bstnt[];
extern s32 D_808025CC_bstnt[];

void bstnt_updateFlash(PlayerState*);
s32 bstnt_canExplode(PlayerState*);

void bstnt_playSound(PlayerState* self) {
	basfx_playSecondWithVolume(self, 0x504, 1.0f, 0x7FFF);
}

void bstnt_freeSoundSource(PlayerState* self)
{
	if (self->unk160.bytes[0] != 0) {
		sfxsource_freeSfxsourceByIndex(self->unk160.bytes[0]);
	}
	self->unk160.bytes[0] = 0U;
}

void func_80800060_bstnt(PlayerState* self) {}

void func_80800068_bstnt(PlayerState* self) {
	self->unk160.bytes[0] = basfx_playSoundListAtPlayer(self, 0, &D_80802230_bstnt);
}

void func_8080009C_bstnt(PlayerState* self)
{
	if (self->unk160.bytes[0] != 0) {
		sfxsource_freeSfxsourceByIndex(self->unk160.bytes[0]);
	}
	self->unk160.bytes[0] = 0U;
}

void bstnt_startFlashTimer(PlayerState* self, f32 arg1) {
	if (_batimer_get(self, 2) == 0.0f) {
		_bapulse_entrypoint_3(self, 0.0f, 0.15f);
		player_setModelTintEnabled(self, 1);
		player_setModelTint(self, 0xFF, 0xFF, 0xFF, 0xFF);
	}
	_batimer_set(self, 2, arg1);
}

void bstnt_updateSpeed(PlayerState* self) {
	f32 sp1C;

	sp1C = bastick_getZonePosition(self);
	if (bastick_getZone(self) == BS_STICK_ZONE_ID_0) {
		baphysics_set_target_horizontal_velocity(self, 0.0f);
		return;
	}
	baphysics_set_target_horizontal_velocity(self, ml_mapNormal_f(sp1C, 30.0f, 600.0f));
}

s32 bstnt_getJumpState(PlayerState* self, s32 arg1)
{
	if (bakey_pressed(self, BUTTON_A) != 0)
	{
		arg1 = 0x107;
	}
	arg1 = arg1;
	arg1 = arg1;
	if (bstnt_canExplode(self) != 0)
	{
		arg1 = 0x10E;
	}
	return arg1;
}

BanjoStateId bstnt_getNextState(PlayerState* self, BanjoStateId arg1) {

	if (bainput_should_enter_first_person(self) != 0)
	{
		arg1 = _badrone_entrypoint_24(self);
	}
	if (bakey_pressed(self, BUTTON_A) != 0) {
		arg1 = 0x107;
	}
	if (bstnt_canExplode(self) != 0) {
		arg1 = 0x10E;
	}
	if ((self->unk168.bytes[0] != 0) && (player_isStable(self) != 0)) {
		arg1 = 0x10D;
	}
	return arg1;
}

void bstnt_spawnParticles(PlayerState* self, f32* arg1) {
	particleEmitter_spawnFromCommands(arg1, NULL, 1.0f, 8, &D_8080223C_bstnt);
	particleEmitter_spawnFromCommands(arg1, NULL, 1.0f, 0xC, &D_80802284_bstnt);
}

void bstnt_spawnDebris(PlayerState* self, f32* arg1)
{
	s32 pad;

	f32 sp78[3];
	f32 temp_f0;
	s32 temp_v0;
	s32 var_s0;
	f32 temp;
	temp_v0 = graphics_getWeatherEmitter(8);
	func_800BABB8(temp_v0, arg1, NULL, 1.0f, &D_808022CC_bstnt);
	temp = 0.43f;
	particleEmitter_setSizeRange((unkStruct800BA198*)temp_v0, temp, temp);
	temp_f0 = 19.0f / temp;
	particleEmitter_setFramerateRange((unkStruct800BA198*)temp_v0, temp_f0, temp_f0);

	for (var_s0 = 0; var_s0 != 0x168; var_s0 += 0x2D)
	{
		ml_vec3f_assign_value(sp78, 0.0f, var_s0, 480.0f);
		particleEmitter_setSphericalVelocityRange((unkStruct800BA198*)temp_v0, sp78[0], sp78[1], sp78[2], sp78[0], sp78[1], sp78[2]);
		particleEmitter_emitN(temp_v0, 1);
		ml_vec3f_assign_value(sp78, -45.0f, var_s0, 430.0f);
		particleEmitter_setSphericalVelocityRange((unkStruct800BA198*)temp_v0, sp78[0], sp78[1], sp78[2], sp78[0], sp78[1], sp78[2]);
		particleEmitter_emitN(temp_v0, 1);
	}
}

void bstnt_spawnImpact(PlayerState* self, f32* arg1) {
	f32 sp24[3];

	ml_vec3f_copy(sp24, arg1);
	camera_moveTowardPoint(camera_getPlayerPosition(self), sp24, 80.0f);
	particleEmitter_spawnFromCommands(sp24, NULL, 1.0f, 1, &D_808022FC_bstnt);
}

void bstnt_spawnBlast(PlayerState* self) {
	f32 sp2C[3];
	s32 sp28;
	s32 temp_v0;

	player_getCoords(self, &sp2C);
	camera_moveTowardPoint(camera_getPlayerPosition(self), sp2C, 20.0f);
	temp_v0 = graphics_getWeatherEmitter(8);
	sp28 = temp_v0;
	func_800BABB8(temp_v0, sp2C, NULL, 1.0f, &D_80802328_bstnt);
	camera_moveTowardPoint(camera_getPlayerPosition(self), sp2C, 45.0f);
	func_800BABB8(sp28, sp2C, NULL, 1.0f, &D_808023C8_bstnt);
}

void bstnt_startExplosion(PlayerState* self) {
	f32 sp24[3];

	player_getCoords(self, sp24);
	_bashake_playAtPlayer(self, 3, 2);
	basfx_playWorldSound(self, 0x413, 1.0f, 0x7FFF);
	bstnt_spawnImpact(self, sp24);
	bstnt_spawnDebris(self, sp24);
	bstnt_spawnParticles(self, sp24);
}

void bstnt_restoreHitSpheres(PlayerState* self) {
	player_restoreHitSpheres(self);
	baflag_clear(self, 0x32);
}

void bstnt_saveHitSpheres(PlayerState* self)
{
	player_saveHitSpheres(self);
}

void bstnt_setExplosionDamage(PlayerState* self, s32 arg1)
{
	self->unk168.bytes[1] = arg1;
	baflag_set(self, 0x32);
	player_setHitSphereRadius(self, 1, 200.0f);
}

void bstnt_clearExplosionDamage(PlayerState* self)
{
	player_setHitSphereRadius(self, 1, 28.0f);
	baflag_clear(self, 0x32);
}

void bstnt_updateExplosionDamage(PlayerState* self)
{
	u32 temp_t9;

	temp_t9 = (u32)ml_max_f((f32)(self->unk168.bytes[1] - 1), 0.0f);
	self->unk168.bytes[1] = (u8)temp_t9;
	if (!(self->unk168.bytes[1])) {
		bstnt_clearExplosionDamage(self);
	}
}

void bstnt_setExplosionState(PlayerState* self, s32 arg1) {
	f32 temp_f0;

	self->unk15C.word = arg1;
	switch (arg1) {                                 /* irregular */
	case 1:
		baanim_playForDuration_onceSmooth(self, 0xE6, 1.5f);
		player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_2_NORMAL);
		baphysics_set_target_horizontal_velocity(self, 0.0f);
		bstnt_startFlashTimer(self, 10.0f);
		return;
	case 2:
		bstnt_setExplosionDamage(self, 0xAU);
		bstnt_startExplosion(self);
		player_affectCurrentHealth(self, -1);
		player_setModelMode(self, 3);
		self->unk16C = 800.0f;
		temp_f0 = yaw_get(self);
		self->unk170 = temp_f0;
		player_setModelYaw(self, temp_f0);
		return;
	case 0:
		yaw_setIdeal(self, player_getModelYaw(self));
		yaw_applyIdeal(self);
		player_setModelMode(self, 1);
		bstnt_startFlashTimer(self, 0.1f);
		baphysics_reset_terminal_and_grav(self);
		bapitch_setIdeal(self, 0.0f);
		baroll_setIdeal(self, 0.0f);
		return;
	}
}

void bstnt_endExplosion(PlayerState* self) {
	bstnt_restoreHitSpheres(self);
	bstnt_freeSoundSource(self);
	bstnt_setExplosionState(self, 0);
}

void bstnt_state10E_init(PlayerState* self) {
	bstnt_saveHitSpheres(self);
	func_80800060_bstnt(self);
	self->unk15C.word = 0;
	bstnt_setExplosionState(self, 1);
}

void bstnt_updateExplosion(PlayerState* self) {
	BanjoStateId nextState;
	f32 sp20;
	f32 temp_f0;

	nextState = BS_STATE_0_INVALID;
	sp20 = time_getDelta();
	player_tiltToFullFloorSlope(self, 0);
	if (player_inWater(self) != 0) {
		baphysics_set_gravity(self, -10.0f);
		baphysics_set_terminal_velocity(self, -20.0f);
	}
	switch (self->unk15C.word) {
	case 1:
		if (baanim_isAt(self, 0.1587f) != 0) {
			func_80800068_bstnt(self);
		}
		if (baanim_isAt(self, 0.277f) != 0) {
			bstnt_playSound(self);
		}
		if (baanim_isAt(self, 0.434f) != 0) {
			bstnt_setExplosionState(self, 2);
		}
		break;
	case 2:
		func_8080009C_bstnt(self);
		temp_f0 = ml_normalizeAngle_f(self->unk170 + (self->unk16C * sp20));
		self->unk170 = temp_f0;
		player_setModelYaw(self, temp_f0);
		if (baanim_getTimer(self) > 0.78f) {
			self->unk16C = ml_max_f(0.0f, self->unk16C - (750.0f * sp20));
		}
		if (baanim_isAt(self, 0.5f) != 0) {
			bstnt_spawnBlast(self);
		}
		if (self->unk16C == 0.0f) {
			nextState = 0x10C;
		}
		break;
	}
	bstnt_updateExplosionDamage(self);
	bstnt_updateFlash(self);
	bs_setState(self, nextState);
}

s32 bstnt_state10E_getScript(s32 arg0) {
	return D_808023F8_bstnt[arg0];
}

void bstnt_startApproach(PlayerState* self, s32 arg1) {
	f32 sp44;
	f32 sp38[3];
	f32 sp2C[3];

	self->unk15C.word = arg1;
	switch (arg1) {
	case 1:
		baanim_playForDuration_onceSmooth(self, 0xE2, 0.7f);
		player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_0_NONE);
		event_sendToActorByMarker(self->unk164.word, 6, 0);
		event_getVector(sp2C);
		player_getCoords(self, sp38);
		ml_getYawBetweenIfDistinct(sp38, sp2C, &sp44);
		yaw_setIdeal(self, sp44);
		_bamovegoto_init(self);
		_bamovegoto_setTargetPosition(self, sp2C);
		_bamovegoto_setDuration(self, 0.7f);
		_bamovegoto_startMovement(self);
		return;
	case 2:
		baanim_playForDuration_onceSmooth(self, 0xE3, 3.4f);
		player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_6_AIRBORNE);
		baphysics_set_target_horizontal_velocity(self, 0.0f);
		player_getActorPosition(self->unk164.object, sp2C);
		player_getCoords(self, sp38);
		ml_getYawBetweenIfDistinct(sp2C, sp38, &sp44);
		yaw_setIdeal(self, sp44);
		return;
	}
}

void bstnt_endApproach(PlayerState* self)
{
    bstnt_freeSoundSource(self);
    baeyes_open(self);
}

void bstnt_state10D_init(PlayerState* self) {
	func_80800060_bstnt(self);
	self->unk15C.word = 0;
	bstnt_startApproach(self, 1);
}

void bstnt_updateApproach(PlayerState* self) {
	BanjoStateId nextState;
	s32 temp_v0;

	nextState = BS_STATE_0_INVALID;
	switch (self->unk15C.word)
	{
	case 1:
		if (_bamovegoto_isFinished(self) != 0) {
			bstnt_startApproach(self, 2);
		}
		break;
	case 2:
		if (baanim_isAt(self, 0.1183f) != 0) {
			func_80800068_bstnt(self);
		}
		if (baanim_isAt(self, 0.592f) != 0) {
			bstnt_playSound(self);
		}
		if (baanim_isAt(self, 0.65f) != 0) {
			baeyes_close(self);
		}
		if (baanim_isAt(self, 0.665f) != 0) {
			event_sendToActorByMarker(self->unk164.word, 5, self->unk184);
			func_8080009C_bstnt(self);
		}
		if (baanim_isAt(self, 0.85f) != 0) {
			baeyes_open(self);
		}
		if (baanim_isStopped(self) != 0) {
			nextState = 0x10C;
		}
		break;
	}
	bstnt_updateFlash(self);
	bs_setState(self, nextState);
}

s32 bstnt_state10D_getScript(s32 arg0) {
	return D_80802408_bstnt[arg0];
}

void bstnt_exit(PlayerState* self) {
	if (bs_matchesNextStateType(self, BS_STATETYPE_C_TNT) == 0) {
		player_setFlag(self, 1, 0);
		func_80092864(self, 1.0f);
		bapitch_resetAngularVelocity(self);
		baroll_resetAngularVelocity(self);
		bastick_popZone(self);
		player_resetBodySize(self);
		player_setModelTintEnabled(self, 0);
	}
}

void bstnt_enter(PlayerState* self) {
	if (bs_matchesPreviousStateType(self, BS_STATETYPE_C_TNT) == 0) {
		self->unk164.word = 0;
		self->unk168.bytes[0] = 0;
		self->unk168.bytes[2] = 0;
		_batimer_set(self, 2, 0.0f);
		func_80092864(self, 0.8999939f);
		bapitch_setAngularVelocity(self, 1000.0f, 12.0f);
		baroll_setAngularVelocity(self, 1000.0f, 12.0f);
		bastick_pushZone(self);
		bastick_setZoneMax(self, 0, 0.12f);
		bastick_setZoneMax(self, 1, 1.0f);
		player_setBodySize(self, 85.0f, 38.0f);
		player_setFlag(self, 1, 1);
	}
}

void bstnt_updateFlash(PlayerState* self) {
	s32 temp_f8;

	if (_batimer_decrement(self, 2) != 0) {
		player_setModelTintEnabled(self, 0);
		_bapulse_entrypoint_2(self);
	}
	else if (_batimer_get(self, 2) > 0.0f) {
		_bapulse_update(self);
		temp_f8 = (s32)ml_mapEaseInOut_f(_bapulse_getProgress(self), 0.0f, 1.0f, 0.0f, 255.0f);
		player_setModelTint(self, 0xFF, temp_f8, temp_f8, 0xFF);
	}
	self->unk168.bytes[0] = 0;
}

void bstnt_state104_end(PlayerState* self)
{
    _basudie_clearDeathCamera(self);
    bstnt_exit(self);
}

void bstnt_startDeath(PlayerState* self) {
	f32 sp2C[3];

	bstnt_enter(self);
	_basudie_startExplosiveDeath(self, 50.0f);
	bstnt_spawnBlast(self);
	player_getCoords(self, sp2C);
	bstnt_spawnImpact(self, sp2C);
	bstnt_spawnDebris(self, sp2C);
	bstnt_spawnParticles(self, sp2C);
	basfx_playWorldSound(self, 0x693, 1.0f, 0x7FFF);
	basfx_playStateSoundSequence(self);
	particleEmitter_spawnFromCommands(sp2C, NULL, 1.0f, 1, &D_80802418_bstnt);
	particleEmitter_spawnFromCommands(sp2C, NULL, 1.0f, 1, &D_8080246C_bstnt);
	particleEmitter_spawnFromCommands(sp2C, NULL, 1.0f, 1, &D_808024B8_bstnt);
	particleEmitter_spawnFromCommands(sp2C, NULL, 1.0f, 9, &D_80802504_bstnt);
}

void bstnt_updateDeath(PlayerState* self)
{
    _basudie_updateExplosiveDeath(self);
    bstnt_updateFlash(self);
}

s32 bstnt_state104_getScript(s32 arg0) {
	return D_8080254C_bstnt[arg0];
}

void bstnt_startDrone(PlayerState* self)
{
    bstnt_enter(self);
    _bsdrone_initMode(self);
}

void bstnt_updateDrone(PlayerState* self)
{
    _bsdrone_updateMode(self);
    bstnt_updateFlash(self);
}

void bstnt_endDrone(PlayerState* self)
{
    bstnt_exit(self);
    _bsdrone_endMode(self);
}

s32 bstnt_state105_getScript(s32 arg0) {
	return D_8080255C_bstnt[arg0];
}

void bstnt_startFall(PlayerState* self) {
	AnimCtrl* temp_v0;

	bstnt_enter(self);
	temp_v0 = baanim_getAnimCtrlPtr(self);
	anctrl_reset(temp_v0);
	anctrl_setIndex(temp_v0, 0xE5);
	anctrl_setStart(temp_v0, 0.5036f);
	anctrl_setDuration(temp_v0, 0.7f);
	anctrl_setPlaybackType(temp_v0, 3);
	anctrl_start(temp_v0);
	player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_6_AIRBORNE);
	self->unk15C.word = 0;
}

void bstnt_updateFall(PlayerState* self) {
	BanjoStateId nextState;
	AnimCtrl* sp30;
	f32 sp24[3];

	nextState = BS_STATE_0_INVALID;
	sp30 = baanim_getAnimCtrlPtr(self);
	player_tiltToFullFloorSlope(self, 0);
	bstnt_updateSpeed(self);
	baphysics_get_velocity_vec3f(self, sp24);
	switch (self->unk15C.word) {
	case 2:
		break;
	case 0:
		if (player_isAboutToLand(self, 0x82) != 0) {
			baanim_setEnd(self, 0.6538f);
			self->unk15C.word = 1;
		}
		break;
	case 1:
		if (player_isStable(self) != 0) {
			player_resetStepFx(self);
			baphysics_set_target_horizontal_velocity(self, 0.0f);
			baanim_setEndAndDuration(self, 1, 1.0f);
			self->unk15C.word = 2;
		}
		break;
	}
	if (player_inWater(self) != 0) {
		nextState = 0x111;
	}
	if ((player_isStable(self) != 0) && ((bastick_getZone(self) > 0) || ((self->unk15C.word == 2) && (anctrl_isStopped(sp30) != 0)))) {
		if (baflag_isTrue(self, BA_FLAG_19) != 0) {
			nextState = _badrone_entrypoint_28(self);
		}
		else {
			nextState = 0x10C;
		}
	}
	bstnt_updateFlash(self);
	bs_setState(self, nextState);
}

void bstnt_endFall(PlayerState* self)
{
	bapitch_setIdeal(self, 0.0f);
	baroll_setIdeal(self, 0.0f);
	bstnt_exit(self);
}

s32 bstnt_state106_getScript(s32 arg0)
{
	return D_8080256C_bstnt[arg0];
}

s32 bstnt_canExplode(PlayerState* self)
{
	if (bakey_pressed(self, BUTTON_B) == 0)
	{
		return 0;;
	}
	if (player_getCurrentHealth(self) >= 2)
	{
		return 1;
	}
	soundEffect_play(0xF);
	return 0;
}

void bstnt_startJump(PlayerState* self) {
	AnimCtrl* sp34;
	s32 pad;
	f32 sp2C;

	bstnt_enter(self);
	sp34 = baanim_getAnimCtrlPtr(self);
	anctrl_reset(sp34);
	anctrl_setSmoothTransition(sp34, 0);
	anctrl_setIndex(sp34, 0xE2);
	anctrl_setSubrange(sp34, 0.0f, 0.4008f);
	anctrl_setDuration(sp34, 1.0f);
	anctrl_setPlaybackType(sp34, 1);
	anctrl_start(sp34);
	player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_3_BOUNDED, 1, BA_PHYSICS_6_AIRBORNE);
	yaw_setVelocityBounded(self, 1200.0f, 10.0f);
	if (bastick_distance(self) != 0.0f) {
		yaw_setIdeal(self, bastick_getAngleRelativeToBanjo(self));
	}
	baphysics_set_target_yaw(self, yaw_getIdeal(self));
	bstnt_updateSpeed(self);
	sp2C = yaw_getIdeal(self);
	baphysics_set_horizontal_velocity(self, sp2C, baphysics_get_target_horizontal_velocity(self));
	baphysics_set_vertical_velocity(self, 693.5f);
	baphysics_set_gravity(self, -1200.0f);
	basfx_playNextSound(self, 1.35f, 1.45f);
	self->unk15C.word = 0;
}

void bstnt_updateJump(PlayerState* self) {
	BanjoStateId sp24;
	AnimCtrl* sp20;

	sp24 = BS_STATE_0_INVALID;
	sp20 = baanim_getAnimCtrlPtr(self);
	bstnt_updateSpeed(self);
	if ((bakey_released(self, BUTTON_A) != 0) && (baphysics_get_vertical_velocity(self) > 0.0f)) {
		baphysics_reset_gravity(self);
	}
	switch (self->unk15C.word)
	{
	case 0:
		if (player_isAboutToLand(self, 0x82) != 0)
		{
			baanim_setEndAndDuration(self, 1, 0.7f);
			self->unk15C.word = 2;
		}
		else if (anctrl_isStopped(sp20) != 0)
		{
			baanim_setEndAndDuration(self, 0.651f, 3.0f);
			self->unk15C.word = 1;
		}
		break;
	case 1:
		if (player_isAboutToLand(self, 0x82) != 0) {
			baanim_setEndAndDuration(self, 1, 1.0f);
			self->unk15C.word = 2;
		}
		break;
	case 2:
		player_tiltToFullFloorSlope(self, 0);
		if (player_isStable(self) != 0) {
			player_resetStepFx(self);
			baanim_setEndAndDuration(self, 1, 1.0f);
			self->unk15C.word = 3;
		}
		break;
	case 3:
		baphysics_set_target_horizontal_velocity(self, baphysics_get_horizontal_velocity(self) * 0.25f);
		yaw_setStickMode(self, 3);
		player_tiltToFullFloorSlope(self, 0);
		if (anctrl_isStopped(sp20) != 0) {
			if (baphysics_get_horizontal_velocity(self) > 0.0f) {
				sp24 = 0x108;
			}
			else {
				sp24 = 0x10C;
			}
		}
		break;
	}
	if ((baphysics_get_vertical_velocity(self) < 0.0f) && (player_inWater(self) != 0)) {
		sp24 = 0x111;
	}
	if (bstnt_canExplode(self) != 0) {
		sp24 = 0x10E;
	}
	if ((player_isStable(self) != 0) && (bakey_pressed(self, BUTTON_A) != 0)) {
		sp24 = 0x107;
	}
	bstnt_updateFlash(self);
	bs_setState(self, sp24);
}

void bstnt_endJump(PlayerState* self) {
	baphysics_reset_gravity(self);
	bapitch_setIdeal(self, 0.0f);
	baroll_setIdeal(self, 0.0f);
	bstnt_exit(self);
}

s32 bstnt_state107_getScript(s32 arg0) {
	return D_8080257C_bstnt[arg0];
}

void bstnt_setInterruptMarker(PlayerState* self) {
	if (bs_getInterruptType(self) == 0x42) {
		self->unk164.object = bainterrupt_getMarker(self);
		self->unk168.bytes[0] = 1;
		bs_setInterruptResponse(self, 2);
		return;
	}
	bainterrupt_applyDefaultReaction(self);
}

void bstnt_setMoveState(PlayerState* self, u32 arg1) {
	AnimCtrl* sp3C;
	f32 sp38;
	f32 sp34;
	f32 sp30;
	s32 pad;
	f32 sp28;
	f32 temp_f0;

	sp3C = baanim_getAnimCtrlPtr(self);
	self->unk15C.word = (s32)arg1;
	switch (arg1) {
	case 1:
		basfx_playWorldSound(self, 0x3F0, rand_fBounded(0.96f, 1.04f), 0x2710);
		player_playFootstep(self, 4);
		player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
		if (bastick_distance(self) != 0.0f) {
			yaw_setIdeal(self, bastick_getAngleRelativeToBanjo(self));
		}
		baphysics_set_target_yaw(self, yaw_getIdeal(self));
		bstnt_updateSpeed(self);
		sp28 = yaw_getIdeal(self);
		baphysics_set_horizontal_velocity(self, sp28, baphysics_get_target_horizontal_velocity(self));
		temp_f0 = baphysics_get_target_horizontal_velocity(self);
		sp38 = temp_f0;
		sp34 = ml_map_f(temp_f0, 30.0f, 600.0f, 0.35f, 0.7f);
		sp30 = ml_map_f(sp38, 30.0f, 600.0f, 346.75f, 693.5f);
		anctrl_reset(sp3C);
		anctrl_setIndex(sp3C, 0xE2);
		anctrl_setSubrange(sp3C, 0.0f, 0.4008f);
		anctrl_setDuration(sp3C, sp34);
		anctrl_setPlaybackType(sp3C, 1);
		anctrl_start(sp3C);
		baphysics_set_vertical_velocity(self, sp30);
		return;
	case 2:
		baanim_setEndAndDuration(self, 0.651f, 3.0f);
		return;
	case 3:
		baanim_setEndAndDuration(self, 0.93f, 0.7f);
		return;
	case 4:
		self->unk16C = baphysics_get_horizontal_velocity(self) * 0.25f;
		yaw_setStickMode(self, 3);
		baphysics_set_target_horizontal_velocity(self, self->unk16C);
		player_setStepFxType(self, 0);
		baanim_setEndAndDuration(self, 0.93f, 0.7f);
		return;
	case 0:
		bapitch_setIdeal(self, 0.0f);
		baroll_setIdeal(self, 0.0f);

	default:
		return;
	}
}

void bstnt_startMove(PlayerState* self) {
	bstnt_enter(self);
	self->unk15C.word = 0;
	bstnt_setMoveState(self, 1U);
}

void bstnt_updateMove(PlayerState* self) {
	BanjoStateId nextState;
	AnimCtrl* sp30;
	f32 sp24[3];

	nextState = BS_STATE_0_INVALID;
	sp30 = baanim_getAnimCtrlPtr(self);
	bstnt_updateSpeed(self);
	baphysics_get_velocity_vec3f(self, sp24);
	switch (self->unk15C.word)
	{
	case 1:
		if (player_isAboutToLand(self, 0x82) != 0) {
			bstnt_setMoveState(self, 3U);
		}
		else if (anctrl_isStopped(sp30) != 0) {
			bstnt_setMoveState(self, 2U);
		}
		nextState = bstnt_getJumpState(self, 0);
		break;
	case 2:
		if (player_isAboutToLand(self, 0x82) != 0) {
			bstnt_setMoveState(self, 3U);
		}
		nextState = bstnt_getJumpState(self, 0);
		break;
	case 3:
		player_tiltToFullFloorSlope(self, 0);
		if (player_isStable(self) != 0) {
			bstnt_setMoveState(self, 4U);
		}
		nextState = bstnt_getJumpState(self, 0);
		break;
	case 4:
		if ((self->unk168.bytes[0] != 0) && (player_isStable(self) != 0)) {
			nextState = 0x10D;
		}
		player_tiltToFullFloorSlope(self, 0);
		if (anctrl_isStopped(sp30) != 0) {
			if (baphysics_get_target_horizontal_velocity(self) > 0.0f) {
				bstnt_setMoveState(self, 1U);
			}
			else {
				nextState = 0x10C;
			}
		}
		else {
			baphysics_set_target_horizontal_velocity(self, self->unk16C);
		}
		nextState = bstnt_getNextState(self, nextState);
		break;
	}
	if (player_inWater(self) != 0) {
		nextState = 0x111;
	}
	bstnt_updateFlash(self);
	bs_setState(self, nextState);
}

void bstnt_endMove(PlayerState* self)
{
    bstnt_setMoveState(self,0);
    bstnt_exit(self);
}

s32 bstnt_state108_getScript(s32 arg0) {
	return D_8080258C_bstnt[arg0];
}

void bstnt_startBounce(PlayerState* self) {
	bstnt_enter(self);
	_babounce_start(self, 1);
	_babounce_startAnimation(self, 0xE9, 0.4082f);
}

void bstnt_updateBounce(PlayerState* self) {
	BanjoStateId nextState;

	nextState = BS_STATE_0_INVALID;
	if (baanim_isAt(self, 0.5f) != 0) {
		baeyes_open(self);
	}
	if (_babounce_isReaction(self) != 0) {
		bstnt_updateSpeed(self);
	}
	if (_babounce_updateAnimation(self) != 0) {
		nextState = 0x10C;
	}
	bstnt_updateFlash(self);
	bs_setState(self, nextState);
}

void bstnt_endBounce(PlayerState* self)
{
    _babounce_restorePhysics(self);
    bstnt_exit(self);
}

s32 bstnt_state109_getScript(s32 arg0) {
	return D_8080259C_bstnt[arg0];
}

void bstnt_enterBounce(PlayerState* self) {
	bstnt_enter(self);
	_babounce_start(self, 2);
	_babounce_startAnimation(self, 0xE9, 0.4082f);
}

void bstnt_state10A_update(PlayerState* self) {
	BanjoStateId nextState;

	nextState = BS_STATE_0_INVALID;
	if (_babounce_isReaction(self) != 0) {
		bstnt_updateSpeed(self);
	}
	if (_babounce_updateAnimation(self) != 0) {
		nextState = 0x10C;
	}
	bstnt_updateFlash(self);
	bs_setState(self, nextState);
}

void bstnt_exitBounce(PlayerState* self)
{
    _babounce_restorePhysics(self);
    bstnt_exit(self);
}

s32 bstnt_state10A_getScript(s32 self) {
	return D_808025AC_bstnt[self];
}

void bstnt_endRest(PlayerState* self)
{
    _bsrest_resetOrientation(self);
    bstnt_exit(self);
}

void bstnt_enterRest(PlayerState* self)
{
    bstnt_enter(self);
    _bsrest_startDefault(self);
}

void bstnt_updateRest(PlayerState* self) {
	BanjoStateId sp1C;

	sp1C = BS_STATE_0_INVALID;
	if (_bsrest_isReleasedDefault(self) != 0) {
		sp1C = _bsrest_getNextState(self);
	}
	bstnt_updateFlash(self);
	bs_setState(self, sp1C);
}

s32 bstnt_state10B_getScript(s32 arg0) {
	return D_808025BC_bstnt[arg0];
}

void bstnt_endIdle(PlayerState* self)
{
    bstnt_exit(self);
    bablink_stop(self);
}

void bstnt_startIdle(PlayerState* self) {
	bstnt_enter(self);
	baanim_playForDuration_loopSmooth(self, 0xE5, 6.5f);
	player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
	baphysics_set_target_horizontal_velocity(self, 0.0f);
	bablink_startDefaultSequence(self);
}

void bstnt_updateIdle(PlayerState* self) {
	BanjoStateId nextState;

	nextState = BS_STATE_0_INVALID;
	if (bastick_getZone(self) > 0) {
		nextState = 0x108;
	}
	if (player_inWater(self) != 0) {
		nextState = 0x111;
	}
	nextState = bstnt_getNextState(self, nextState);
	bstnt_updateFlash(self);
	bs_setState(self, nextState);
}

s32 bstnt_state10C_getScript(s32 arg0) {
	return D_808025CC_bstnt[arg0];
}
