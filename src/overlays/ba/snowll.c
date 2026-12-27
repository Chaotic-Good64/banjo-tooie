#include "ba/snowball.h"

extern f32 D_80801020_basnowball[];
extern f32 D_80801038_basnowball[][2];
extern f32 D_80801068_basnowball[][2];
extern s32 D_80801098_basnowball;
extern f32 D_808010C0_basnowball[][3];
extern s32 D_808010F0_basnowball;
extern s32 D_8080110C_basnowball;



f32 ml_max_f(f32, f32);


s32 basnowball_getStructSize() 
{
    return sizeof(BaSnowball);
}

void basnowball_setSnowballState(PlayerState* self, s32 arg1)
{

    if (self->snowball->unk2D == 2)
    {
        baflag_clear(self, 0x3C);
        comusic_stopTrack(0x1CU);
    }
    self->snowball->unk2D = (u8)arg1;
    if (arg1 == 2)
    {
        baflag_set(self, 0x3C);
        soundEffect_play(0x1C);
    }
}

f32 basnowball_getSizeByHealth(s32 arg0)
{
    return D_80801020_basnowball[arg0];
}

void basnowball_getBodySizeParams(PlayerState* self, s32 arg1, f32* arg2, f32* arg3)
{
    *arg2 = D_80801038_basnowball[arg1][0];
    *arg3 = D_80801038_basnowball[arg1][1];
}

void basnowball_updateBodySize(PlayerState* self)
{
    f32 sp24;
    f32 sp20;

    basnowball_getBodySizeParams(self, player_getCurrentHealth(self), &sp24, &sp20);
    player_setBodySize(self, sp24, sp20);
    player_setGroundProbeHeight(self, sp24);
}

void basnowball_updateCameraZoom(PlayerState* self)
{
    s32 temp = player_getCurrentHealth(self);
    bacamctrl_setZoomScale(self, D_80801068_basnowball[temp][0], D_80801068_basnowball[temp][1]);
}

void func_80800150_basnowball(PlayerState* self, s32 arg1)
{
    if (arg1 != self->snowball->unk14)
    {
        if ((arg1 != 1) && (arg1 == 2))
        {
            self->snowball->unk10 = ml_max_f(self->snowball->unkC, 300.0f);
        }
        self->snowball->unk14 = arg1;
    }
}

void basnowball_setSizeState(PlayerState* self, s32 arg1)
{
	f32 sp2C;
	switch (self->snowball->unk28)
	{
	case 0:
		self->snowball->unk24 = basnowball_getSizeByHealth(player_getCurrentHealth(self));
		break;
	case 2:
		_bawobble_requestFadeOut(self);
		player_setHitSphereRadius(self, 0, self->snowball->unk1C * 50.0f);
		self->snowball->unk0 = 0.0f;
		self->snowball->unk4 = 7.5f;
		break;
	}
	self->snowball->unk28 = arg1;
	switch (arg1)
	{
	case 1:
		self->snowball->unk1C = self->snowball->unk24;
		break;
	case 2:
		self->snowball->unk18 = 1.0f;
		self->snowball->unk20 = self->snowball->unk1C;
		self->snowball->unk24 = basnowball_getSizeByHealth(player_getCurrentHealth(self));
		_bawobble_reset(self);
		_bawobble_setFadeDurations(self, 0.2f, 0.2f);
		sp2C = 1.2f + ml_map_f(self->snowball->unk24, 1, 3.0f, 0.0f, -0.5f);
		if (self->snowball->unk20 < self->snowball->unk24)
		{
			_bawobble_setScaleRange(self, 1, 1.2);
			basfx_playWorldSound(self, 0x65A, sp2C, 0x36B0);
		}
		else
		{
			_bawobble_setScaleRange(self, 1, 0.8);
			basfx_playWorldSound(self, 0x65B, sp2C, 0x36B0);
		}
		_bawobble_entrypoint_6(self);
		basnowball_updateBodySize(self);
		basnowball_updateCameraZoom(self);
		break;
	}
}

void basnowball_reset(PlayerState* self)
{
    basnowball_setSnowballState(self, 0);
    player_restoreHitSpheres(self);
    baflag_clear(self, 0x3C);
    player_setModelScale(self, 1.0f);
    player_resetBodySize(self);
    player_setGroundProbeHeight(self, 0.0f);
    _bawobble_entrypoint_2(self);
    bacamctrl_setZoomScale(self, 1.0f, 1.0f);
}

void basnowball_init(PlayerState* self) {
    _bawobble_init(self);
    self->snowball->unk0 = 0.0f;
    self->snowball->unk4 = 7.5f;
    self->snowball->unk2D = 0;
    self->snowball->unk2C = 0;
    basnowball_setSnowballState(self, 1);
    self->snowball->unkC = 0.0f;
    self->snowball->unk8 = 0.0f;
    self->snowball->unk14 = 0;
    func_80800150_basnowball(self, 2);
    self->snowball->unk28 = 0;
    basnowball_setSizeState(self, 1);
    player_setModelScale(self, self->snowball->unk1C);
    player_saveHitSpheres(self);
    player_setHitSphereRadius(self, 0, self->snowball->unk1C * 50.0f);
    player_setHitSphereRadius(self, 1, 0.0f);
    basnowball_updateBodySize(self);
    basnowball_updateCameraZoom(self);
}

f32 basnowball_getAngle(PlayerState* self) {
    return self->snowball->unk8;
}

f32 basnowball_getSize(PlayerState* self) {
    return self->snowball->unk1C;
}

void basnowball_getHealthRatio(PlayerState* self) {
    ml_map_f((f32)player_getCurrentHealth(self), 1.0f, 5.0f, 0.0f, 1.0f);
}

s32 basnowball_hasFullHealth(PlayerState* self) {
    return player_getCurrentHealth(self) >= 5;
}

void basnowball_enableStickSpeed(PlayerState* self) {
    self->snowball->unk2C = 1;
}

void basnowball_setGrowthEnabled(PlayerState* self, s32 arg1) {
    if (arg1 != 0) {
        func_80800150_basnowball(self, 2);
        return;
    }
    func_80800150_basnowball(self, 1);
}

void basnowball_setRollSpeed(PlayerState* self, f32 arg1) {
    self->snowball->unkC = arg1;
}

void basnowball_spawnLandingEffects(PlayerState* self) {
	s32 pad[2];
	s32 var_s0;
	f32 var_fs0;
	f32 sp5C[3];
	f32 sp50[3];
	s32 temp_s0;
	unkStruct800BA198* temp_v0;

	temp_s0 = graphics_getWeatherEmitter(7);
	var_fs0 = self->snowball->unk1C;
	player_getCoords(self, sp5C);
	sp5C[1] += 50.0f * var_fs0;
	temp_v0 = func_800BABB8(temp_s0, sp5C, NULL, 1.0f, &D_80801098_basnowball);
	particleEmitter_setStartSizeRange(temp_v0, 0.5f * var_fs0, 0.5f * var_fs0);
	particleEmitter_setAlphaRange(temp_v0, 1.1f * var_fs0, 1.1f * var_fs0);
	particleEmitter_setSizeRange(temp_v0, (0.175f * var_fs0) + 0.6f, (0.175f * var_fs0) + 0.6f);
	for (var_s0 = 0; var_s0 < 4; var_s0++)
	{
		ml_vec3f_copy(sp50, sp5C);
		sp50[0] += D_808010C0_basnowball[var_s0][0] * var_fs0;
		sp50[2] += D_808010C0_basnowball[var_s0][1] * var_fs0;
		particleEmitter_setPosition(temp_v0, sp50);
		particleEmitter_setRotation(temp_v0, 0, 0, D_808010C0_basnowball[var_s0][2]);
		particleEmitter_emitN(temp_v0, 1);
	}
}

void basnowball_spawnParticles(PlayerState* self)
{
	f32 sp54;
	f32 spA0;
	f32 temp_f20;
	f32 sp98;
	f32 temp_f24;
	f32 sp88[3];
	f32 sp7C[3];
	s32 temp_s3;
	s32 var_s0;

	temp_s3 = graphics_getWeatherEmitter(9);
	player_getCoords(self, sp7C);
	sp98 = self->snowball->unk1C * 58.0f;
	sp7C[1] += sp98;
	sp54 = (self->snowball->unk1C * 0.15f) + 0.3f;
	particleEmitter_setStartSizeRange((unkStruct800BA198*)temp_s3, sp54, sp54);
	spA0 = yaw_get(self) + 90.0f;
	//For some reason this is a float I don't think it should be
	temp_f24 = (f32)(player_getCurrentHealth(self) + 1);
	for (var_s0 = 0; var_s0 < temp_f24; var_s0++) {
		ml_vec3f_copy(sp88, sp7C);
		temp_f20 = rand_fBounded(0, 90);
		ml_translateAngleDist_3D(sp88, temp_f20, ml_normalizeAngle_f(rand_fBounded(0/*.0f*/, 180.0f) + spA0), sp98);
		func_800BABB8(temp_s3, sp88, NULL, 1.0f, &D_808010F0_basnowball);
	}
}

void basnowball_spawnTrail(PlayerState* self)
{
	f32 temp_f2;
	s32 temp_s0;
	f32 sp4C;
	f32 sp48;
	f32 sp3C[3];

	temp_s0 = graphics_getWeatherEmitter(7);
	player_getCoords(self, sp3C);
	temp_f2 = (self->snowball->unk1C * 30.0f) + 5.0f;
	sp48 = (self->snowball->unk1C * 100.0f) + 200.0f;
	sp4C = (self->snowball->unk1C * 0.5f) + 0.6f;
	particleEmitter_setSpawnCylinder(temp_s0, (s16)temp_f2, (s16)(temp_f2 + 10.0f), 0x41, 0x3C);
	particleEmitter_setVelocityRange((unkStruct800BA198*)temp_s0, -0xA, (s16)sp48, -0xA, 0xA, (s16)(sp48 + 50.0f), 0xA);
	particleEmitter_setAlphaRange((unkStruct800BA198*)temp_s0, sp4C, sp4C);
	particleEmitter_setRotation(temp_s0, 0, 0, (s16)(s32)rand_fBounded(0.0f, 359.0f));
	func_800BABB8(temp_s0, sp3C, NULL, 1.0f, &D_8080110C_basnowball);
}

void basnowball_entrypoint_11(s32 arg0)
{
    func_800F796C(arg0, 0x3);
}

void basnowball_update(PlayerState* self)
{
	f32 sp6C;
	Unkfunc_800E0960_1* sp68;
	s32 pad64;
	f32 sp58[3];
	f32 sp54;
	s32 sp50;
	f32 sp4C;
	f32 sp48;
	s32 sp44;
	f32 sp40;
	s32 temp_v0;
	f32 temp;

	sp6C = time_getDelta();
	if ((map_hasSectionFlag(1) != 0) && (bs_hasCurrentStateFlags(self, 0x10) == 0))
	{
		temp_v0 = player_getCurrentHealth(self);
		if (temp_v0 > 0)
		{

			if (self->snowball->unk28 == 1)
			{
				self->snowball->unk4 -= sp6C;

				if (self->snowball->unk4 < 0.0f)
				{
					if (temp_v0 == 1)
					{
						player_setUpdateCallback(self, &_basnowball_entrypoint_11, self->unk184);
					}
					else
					{
						self->snowball->unk4 = 7.5f;
						player_affectCurrentHealth(self, -1);
					}
				}
			}
		}
	}
	else if ((func_8008DE50(self) != 0) && (player_isStable(self) != 0) && (self->snowball->unkC > 100.0f))
	{
		basnowball_spawnTrail(self);
		if ((player_getCurrentHealth(self) < player_getMaxHealth(self)) && (self->snowball->unk28 == 1))
		{
			player_getMovementDelta(self, sp58);
			self->snowball->unk0 += ml_vec3f_magnitude(sp58);
			if (self->snowball->unk0 > 1000.0f)
			{
				self->snowball->unk0 = 0.0f;
				player_affectCurrentHealth(self, 1);
				soundEffect_play(8);
			}
		}
	}
	switch (self->snowball->unk28)
	{
	case 1:
		sp50 = player_getCurrentHealth(self);
		sp54 = basnowball_getSizeByHealth(sp50);
		if (sp54 != self->snowball->unk1C)
		{
			basnowball_getBodySizeParams(self, sp50, &sp4C, &sp48);
			sp44 = 0;
			if (sp54 < self->snowball->unk1C)
			{
				sp44 = 1;
			}
			else
			{
				if (player_hasSphereCollisionAtHeight(self, sp4C, sp48) == 0)
				{
					sp44 = 1;
				}
			}
			if (sp44 != 0)
			{
				basnowball_setSizeState(self, 2);
			}
		}
		break;
	case 2:
		self->snowball->unk1C = ml_map_f(self->snowball->unk18, 0.0f, 1.0f, self->snowball->unk24, self->snowball->unk20);
		player_setHitSphereRadius(self, 0, self->snowball->unk1C * 50.0f);
		if (timer_reachedZero(&self->snowball->unk18) != 0)
		{
			basnowball_setSizeState(self, 1);
		}
		break;
	}
	switch (self->snowball->unk14)
	{
	case 1:
		self->snowball->unk8 = ml_normalizeAngle_f(self->snowball->unk8 + ((self->snowball->unkC / self->snowball->unk1C) * sp6C));
		break;
	case 2:
		sp40 = self->snowball->unk8;
		if (self->snowball->unk8 != 0.0f)
		{
			temp = ml_max_f(ml_min_f(self->snowball->unk10 / self->snowball->unk1C, (360.0f - sp40) * 7.0f) * sp6C, 1.5f);
			self->snowball->unk8 = ml_normalizeAngle_f(self->snowball->unk8 + temp);

			if (self->snowball->unk8 < sp40)
			{
				self->snowball->unk8 = 0.0f;
			}
		}
		break;
	}
	sp68 = player_getBoneOverrides(self);
	boneList_setBlend(sp68, 1.0f);
	boneList_addRotation(sp68, 0x43, 1.0f, self->snowball->unk8, 0.0f, 0.0f);
	player_setModelScale(self, self->snowball->unk1C);
	_bawobble_update(self);
	if (self->snowball->unk2D == 2)
	{
		if (self->snowball->unk2C == 0)
		{
			basnowball_setSnowballState(self, 1);
		}
		else
		{
			basnowball_spawnParticles(self);
			self->snowball->unk2C = 0;
		}
	}
	else if (self->snowball->unk2C != 0)
	{
		basnowball_setSnowballState(self, 2);
		self->snowball->unk2C = 0;
	}
}