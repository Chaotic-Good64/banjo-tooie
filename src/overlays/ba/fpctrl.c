#include "ba/fpctrl.h"	

void bafpctrl_updateGogglesZoom(PlayerState*);
void bafpctrl_setViewMode(PlayerState*, s32);
void bafpctrl_exitFirstPerson(PlayerState*);
void bafpctrl_enterFirstPerson(PlayerState*);
s32 bafpctrl_updateFirstPerson(PlayerState*);
int bafpctrl_shouldEnterFirstPerson(PlayerState*);
extern s32 D_808010A0_bafpctrl;
extern s32 D_808010B0_bafpctrl;
f32 bafpctrl_getZoomTurnScale(PlayerState*);
s32 bafpctrl_getState(PlayerState*);
s32 bafpctrl_isEnabled(PlayerState*);
void bafpctrl_setFollowPlayerRotation(PlayerState*, s32);
void bafpctrl_entrypoint_10(PlayerState*, s32);
void bafpctrl_setEnabled(PlayerState*, s32);
void bafpctrl_setState(PlayerState*, s32);




s32 bafpctrl_getStructSize() 
{
    return sizeof(BaFpCtrl);
}

s32 bafpctrl_shouldExitFirstPerson(PlayerState* self)
{
	if ((bakey_pressed(self, BUTTON_C_UP) != 0) && (bafpctrl_isEnabled(self) != 0) && !(self->fpctrl->unk0 & 2))
	{
		return 1;
	}
	if (player_inWater(self) != 0)
	{
		if ((activePlayer_getTransformation() == TRANSFORM_1_BK) && (func_8008FF94() == 0))
		{
			return 1;
		}
	}
	else if (player_isAboutToLand(self, 0x19) == 0)
	{
		if (bafpctrl_getState(self) != 1)
		{
			return 0;
		}
		else
		{
			return 1;
		}
	}
	return 0;
}

void bafpctrl_setZoom(PlayerState* self, f32 arg1, f32 arg2)
{
	self->fpctrl->unk18 = arg2;
	camera_setZoomScale(camera_getViewport(self), arg1);
}

void bafpctrl_updateGogglesZoom(PlayerState* arg0)
{
	f32 sp24;
	f32 f0;

	if (!baflag_isTrue(arg0, 0x3A) && !baflag_isTrue(arg0, 0x2E) && ability_getValue(ABILITY_2B_AMAZE_O_GAZE_GOGGLES))
	{
		sp24 = arg0->fpctrl->unk18;
		if (bakey_held(arg0, BUTTON_C_LEFT) && (sp24 < 40.0f))
		{
			sp24 += 1.5f;
		}
		if (bakey_held(arg0, BUTTON_C_RIGHT) && (sp24 > 5.21f))
		{
			sp24 -= 1.5f;
		}
		f0 = func_800139F8(sp24 * 0.5f);
		if (f0) {} // likely some sort of compiled out assert like assert(f0 > 0.000001)
		bafpctrl_setZoom(arg0, 0.36397022f / f0, sp24);
	}
}

void bafpctrl_alignViewToPlayer(PlayerState* self)
{
	f32 sp24[3];

	player_getRotation(self, sp24);
	sp24[0] = -bapitch_get(self);
	sp24[1] = yaw_getIdeal(self) + 180.0f;
	sp24[2] = -baroll_get(self);
	_ncba1p_setTargetRotation(bacamctrl_getPlayerCamera(self), sp24);
}

void bafpctrl_updateViewFromStick(PlayerState* self) 
{

	f32 sp34[3];
	f32 gameSpeed;
	f32 sp2C;
	f32 temp_f10;

	if (_ncba1p_getState(bacamctrl_getPlayerCamera(self)) == 2)
	{
		_ncba1p_getTargetRotation(bacamctrl_getPlayerCamera(self), sp34);
		if (baflag_isTrue(self, 0x25) == 0)
		{
			gameSpeed = time_getDelta();
			sp2C = bafpctrl_getZoomTurnScale(self) * 90.0f;
			sp34[0] -= bastick_getY(self) * sp2C * gameSpeed;
			sp34[1] = sp34[1] - ((bastick_getX(self) * sp2C) * gameSpeed);
			sp34[2] = 0.0f;
			sp34[0] = _bsdronelook_clampPitch(sp34[0]);
		}
		_ncba1p_setTargetRotation(bacamctrl_getPlayerCamera(self), sp34);
		yaw_setIdeal(self, sp34[1] + 180.0f);
	}
}
void bafpctrl_syncYawToView(PlayerState* self)
{
	f32 sp1C[3];

	if (_ncba1p_getState(bacamctrl_getPlayerCamera(self)) == 2)
	{
		_ncba1p_getTargetRotation(bacamctrl_getPlayerCamera(self), sp1C);
		yaw_setIdeal(self, sp1C[1] + 180.0f);
	}
}

extern s32 D_808010C0_bafpctrl;
extern s32 D_808010D0_bafpctrl;

void bafpctrl_setViewMode(PlayerState *self, s32 arg1) {
    s32 prev = self->fpctrl->unk14;
    s32 flying;
    s32 swimming;
    int grounded;
    s32 airAim;
    s32 waterAim;

    switch (prev) {
        case 0:
            self->fpctrl->unk16 = 0;
            break;
        case 2:
            if (arg1 == 1) {
                sfxsource_playPooled(0xC, bs_hasCurrentStateFlags(self, 2), NULL, &D_808010D0_bafpctrl);
            }
            _baeggaim_stop(self);
            break;
    }
    self->fpctrl->unk14 = arg1;
    switch (arg1) {
        case 2:
            if (self->fpctrl->unk16) {
                sfxsource_playPooled(0xC, bs_hasCurrentStateFlags(self, 2), NULL, &D_808010C0_bafpctrl);
            } else {
                self->fpctrl->unk16++;
            }
            _baeggaim_start(self);
            break;
        case 1:
            flying = bs_matchesCurrentStateType(self, BS_STATETYPE_9_FLYING);
            swimming = bs_matchesCurrentStateType(self, BS_STATETYPE_B_SWIM);
            grounded = !flying && !swimming;
            airAim = ability_getValue(ABILITY_1B_AIRBORNE_EGG_AIM);
            waterAim = ability_getValue(ABILITY_1F_SUB_AQUA_EGG_AIM);
            arg1 = ability_getValue(ABILITY_16_EGG_AIM);
            arg1 = (flying && airAim) || (swimming && waterAim) || (grounded && arg1);
            if (prev == 0 && arg1 && !(self->fpctrl->unk0 & 4)) {
                self->fpctrl->unk15 = 1;
            } else {
                self->fpctrl->unk15 = 0;
            }
            break;
    }
}

void bafpctrl_getEyePosition(PlayerState* self, f32* arg1) {
	f32 sp1C[3];

	player_getBodyPointPosition(self, 5, arg1);
	ml_vec3f_getVecFromYaw(sp1C, yaw_get(self), 5.0f);
	ml_vec3f_add(arg1, sp1C);
}

void bafpctrl_exitFirstPerson(PlayerState* self)
{
	if (bs_getControlState(self) == 0) {
		sfxsource_playPooled(0xC, bs_hasCurrentStateFlags(self, 2), NULL, &D_808010B0_bafpctrl);
	}
	bacamera_stopFirstPerson(bacamctrl_getPlayerCamera(self));
	baflag_clear(self, 0x24);
	baflag_clear(self, 0x25);
	baflag_clear(self, 0x2E);
	baflag_clear(self, BA_FLAG_17_FIRST_PERSON_VIEW);
	baflag_clear(self, 0x3A);
	bafpctrl_setViewMode(self, 0);
	bafpctrl_setZoom(self, 1.0f, 40.0f);
}

void bafpctrl_enterFirstPerson(PlayerState* self)
{
	f32 sp3C[3];
	f32 sp30[3];
	f32 sp24[3];

	if (!(self->fpctrl->unk0 & 8))
	{
		sfxsource_playPooled(0xC, bs_hasCurrentStateFlags(self, 2), NULL, &D_808010A0_bafpctrl);
	}
	bacamera_startFirstPerson(bacamctrl_getPlayerCamera(self));
	bafpctrl_getEyePosition(self, sp3C);
	_ncba1p_entrypoint_6(bacamctrl_getPlayerCamera(self), sp3C);
	if (baflag_isTrue(self, 0x25) != 0)
	{
		bainterrupt_getPosition(self, sp24);
		_badrone_entrypoint_33(self, sp24);
		camera_getLookRotation(sp30, sp24, sp3C);
	}
	else
	{
		player_getRotation(self, sp30);
		sp30[0] = 0.0f;
		sp30[2] = 0.0f;
		sp30[1] += 180.0f;
	}
	_ncba1p_setTargetRotation(bacamctrl_getPlayerCamera(self), sp30);
	yaw_setIdeal(self, sp30[1] + 180.0f);
	if (self->fpctrl->unk0 & 8) {
		yaw_applyIdeal(self);
		_ncba1p_setTransitionTimer(bacamctrl_getPlayerCamera(self), 0x3C23D70A);
	}
	baflag_set(self, BA_FLAG_17_FIRST_PERSON_VIEW);
	self->fpctrl->unk14 = 0;
	bafpctrl_setViewMode(self, 1);
}

void bafpctrl_applyForcedRotation(PlayerState* self)
{
	if (self->fpctrl->unk0 & 1)
	{
		_ncba1p_setTargetRotation(bacamctrl_getPlayerCamera(self), self->fpctrl->unk4);
	}
}

void bafpctrl_updateViewPosition(PlayerState* self)
{
	f32 sp1C[3];

	bafpctrl_getEyePosition(self, sp1C);
	_ncba1p_entrypoint_6(bacamctrl_getPlayerCamera(self), sp1C);
}

int bafpctrl_shouldToggleEggAim(PlayerState* self)
{
	return (bakey_pressed(self, BUTTON_C_DOWN) && ability_getValue(ABILITY_16_EGG_AIM) && bafpctrl_isEnabled(self) && (self->fpctrl->unk0 & 4) == 0);
}

s32 bafpctrl_updateFirstPerson(PlayerState* self)
{
	s32 sp24;

	sp24 = 0;
	switch (self->fpctrl->unk14)
	{
	case 1:
		if ((bafpctrl_shouldToggleEggAim(self) != 0) || (baflag_isTrue(self, 0x24) != 0))
		{
			self->fpctrl->unk15 = 1;
		}
		if ((self->fpctrl->unk15 != 0) && (_baeggcursor_getState(self) == 1) && (_ncba1p_getTransitionTimer(bacamctrl_getPlayerCamera(self)) < 0.25f))
		{
			bafpctrl_setViewMode(self, 2);
		}
		else if ((bafpctrl_shouldExitFirstPerson(self) != 0) && (_ncba1p_getState(bacamctrl_getPlayerCamera(self)) == 2))
		{
			sp24 = 1;
		}
		else if (bafpctrl_isEnabled(self) != 0)
		{
			if (self->fpctrl->unk11 != 0)
			{
				bafpctrl_alignViewToPlayer(self);
			}
			else
			{
				bafpctrl_updateViewFromStick(self);
			}
			bafpctrl_applyForcedRotation(self);
			bafpctrl_updateViewPosition(self);
		}
		break;
	case 2:
		player_showEggInventory(self);
		if ((bafpctrl_shouldToggleEggAim(self) != 0) && (_baeggcursor_getState(self) == 2))
		{
			if (baflag_isTrue(self, 0x24) != 0)
			{
				sp24 = 1;
			}
			else
			{
				bafpctrl_setViewMode(self, 1);
			}
		}
		else if (bafpctrl_shouldExitFirstPerson(self) != 0)
		{
			sp24 = 1;
		}
		else if (bafpctrl_isEnabled(self) != 0)
		{
			if (self->fpctrl->unk11 != 0)
			{
				bafpctrl_alignViewToPlayer(self);
			}
			else
			{
				bafpctrl_syncYawToView(self);
			}
			bafpctrl_updateViewPosition(self);
			bafpctrl_applyForcedRotation(self);
			_baeggaim_update(self);
		}
		break;
	}
	bafpctrl_updateGogglesZoom(self);
	return sp24;
}

s32 bafpctrl_isFollowingPlayerRotation(PlayerState* self)
{
	return self->fpctrl->unk11;
}

s32 bafpctrl_entrypoint_2(PlayerState* self)
{
	return self->fpctrl->unk12;
}

f32 bafpctrl_getZoomTurnScale(PlayerState* self)
{
	return ml_map_f(self->fpctrl->unk18, 10.0f, 40.0f, 0.2f, 1.0f);
}

s32 bafpctrl_getState(PlayerState* self)
{
	return self->fpctrl->unk10;
}

s32 bafpctrl_isEggAiming(PlayerState* self)
{
	return self->fpctrl->unk14 == 2;
}

s32 bafpctrl_isEnabled(PlayerState* self)
{
	return self->fpctrl->unk13;
}
void bafpctrl_entrypoint_7(s32 self) 
{
}

void bafpctrl_init(PlayerState* self)
{
	self->fpctrl->unk10 = 0;
	bafpctrl_setState(self, 1);
	ml_vec3f_clear(self->fpctrl->unk4);
	self->fpctrl->unk0 = 0;
	bafpctrl_setFollowPlayerRotation(self, 0);
	bafpctrl_entrypoint_10(self, 0);
	bafpctrl_setEnabled(self, 1);
	self->fpctrl->unk18 = 40.0f;
}

void bafpctrl_setFollowPlayerRotation(PlayerState* self, s32 arg1)
{
	self->fpctrl->unk11 = arg1;
}

void bafpctrl_entrypoint_10(PlayerState* self, s32 arg1)
{
	self->fpctrl->unk12 = arg1;
}

void bafpctrl_setFlags(PlayerState* self, s32 arg1, s32 arg2)
{
	s32* temp_v0;
	s32* temp_v0_2;

	if (arg2 != 0) {
		temp_v0 = self->fpctrl;
		*temp_v0 |= arg1;
		return;
	}
	temp_v0_2 = self->fpctrl;
	*temp_v0_2 &= ~arg1;
}

void bafpctrl_setForcedRotation(PlayerState* self, f32* arg1)
{
	ml_vec3f_copy(self->fpctrl->unk4, arg1);
}

void bafpctrl_setEnabled(PlayerState* self, s32 arg1)
{
	self->fpctrl->unk13 = arg1;
	_baeggcursor_setDrawAllowed(self);
}

void bafpctrl_setState(PlayerState* self, s32 arg1)
{

	switch (self->fpctrl->unk10)
	{
		case 1:
			if (arg1 == 1) {
				return;
			}
			break;
		case 3:
			bafpctrl_exitFirstPerson(self);
			break;

		default:
			break;
	}
	self->fpctrl->unk10 = arg1;
	switch (arg1)
	{
		case 1:
			bafpctrl_setFollowPlayerRotation(self, 0);
			bafpctrl_entrypoint_10(self, 0);
			self->fpctrl->unk0 = 0;
			func_8009ADF0(self, 7, 0);
			break;
		case 2:
			func_8009ADF0(self, 7, 1);
			break;
		case 3:
			func_8009ADF0(self, 7, 1);
			bafpctrl_enterFirstPerson(self);
			break;
	}
}

int bafpctrl_shouldEnterFirstPerson(PlayerState* self)
{
	return bakey_pressed(self, BUTTON_C_UP) != 0 && bafpctrl_isEnabled(self) != 0 && func_800F6774(self->unk184) != 0 && _ncba1p_getState(bacamctrl_getPlayerCamera(self)) != 3;
}

void bafpctrl_update(PlayerState* self)
{

	switch (self->fpctrl->unk10)
	{
	case 2:
		if (bafpctrl_shouldEnterFirstPerson(self) != 0)
		{
			bafpctrl_setState(self, 3);
			return;
		}
	case 1:
		return;
	case 3:
		if (bafpctrl_updateFirstPerson(self) != 0)
		{
			bafpctrl_setState(self, 2);
		}
		break;
	}
}

void bafpctrl_setStateIfEnabled(PlayerState* self, s32 arg1)
{
	BaFpCtrl* temp_v0;

	temp_v0 = self->fpctrl;
	if ((temp_v0->unk13 != 0) && (temp_v0->unk10 != 3))
	{
		bafpctrl_setState(self, arg1);
	}
}

void bafpctrl_resetEggAimState(PlayerState* self)
{
	if (self->fpctrl->unk13 != 0)
	{
		bafpctrl_setState(self, 1);
	}
}

void bafpctrl_setFirstPersonState(PlayerState* self, s32 arg1) 
{
	if (arg1 != 0) {
		bafpctrl_setState(self, 2);
		bafpctrl_setFollowPlayerRotation(self, 1);
		bafpctrl_entrypoint_10(self, 1);
		player_setFlag(self, 1, 1);
		player_setFlag(self, 2, 1);
		return;
	}
	bafpctrl_setState(self, 1);
	player_setFlag(self, 1, 0);
	player_setFlag(self, 2, 0);
}

void bafpctrl_forceExitFirstPerson(PlayerState* self)
{
	if (bafpctrl_getState(self) == 3)
	{
		bafpctrl_setState(self, 1);
		player_setFirstPersonActive(self, 0);
		player_setOwnViewportModelEnabled(self, 1);
		bacamctrl_stopFirstPerson(self);
		_plcamera_resetToCurrentView(self->unk184);
	}
}