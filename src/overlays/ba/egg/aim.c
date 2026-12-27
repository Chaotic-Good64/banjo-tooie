#include "ba/egg/aim.h"

s32 baeggaim_getStructSize() 
{
    return 0x4;
}

f32 baeggaim_easeCursorAxis(f32 arg0, f32 arg1, f32 arg2)
{
    s32 var_s0;
    for (var_s0 = 0; var_s0 < time_getFrameCount() * 5; var_s0++)
    {
        arg0 += ml_clamp_abs_f((arg1 - arg0) * 0.04f, arg2);
    }
    return arg0;
}

void baeggaim_updateCursorFromStick(PlayerState* arg0, f32* arg1)
{
    f32 sp24;
    f32 sp20;
    f32 temp_f0;

    _baeggcursor_getPosition(arg0, arg1, &arg1[1]);
    sp24 = (bastick_getX(arg0) * 114.0f) + 114.0f + 38.0f;
    sp20 = (bastick_getY(arg0) * 85.5f) + 85.5f + 28.5f;
    arg1[0] = baeggaim_easeCursorAxis(arg1[0], sp24, 7.4f);
    temp_f0 = baeggaim_easeCursorAxis(arg1[1], sp20, 5.5f);
    arg1[1] = temp_f0;
    _baeggcursor_setPosition(arg0, arg1[0], temp_f0);
}

void baeggaim_getEdgeTurnSpeed(f32* arg0, f32* arg1, f32 arg2)
{
    f32 temp_f0;
    f32 var_f12;
    f32 var_f18;

    temp_f0 = 78.0f - arg0[0];
    var_f18 = 0.0f;
    var_f12 = 0.0f;
    if (temp_f0 > 0)
    {
        var_f12 = temp_f0;
    }
    temp_f0 = 226.0f - arg0[0];
    if (temp_f0 < 0)
    {
        var_f12 = temp_f0;
    }
    temp_f0 = 61.0f - arg0[1];
    if (temp_f0 > 0)
    {
        var_f18 = temp_f0;
    }
    temp_f0 = 167.0f - arg0[1];
    if (temp_f0 < 0)
    {
        var_f18 = temp_f0;
    }
    arg1[0] = ml_mapRangeAbs_f(var_f12, 0.0f, 40.0f, 0, arg2);
    arg1[1] = ml_mapRangeAbs_f(var_f18, 0.0f, 32.5f, 0, arg2);
}

void baeggaim_turnViewAtEdges(PlayerState* arg0, f32* arg1)
{
	f32 temp;
	f32 gameSpeed;
	f32 sp24[3];
	f32 sp1C[2];
	PlayerState* temp_v0;

	temp_v0 = bacamctrl_getPlayerCamera(arg0);
	_ncba1p_getTargetRotation(temp_v0, sp24);
	temp = _bafpctrl_getZoomTurnScale(arg0) * 70.0f;
	baeggaim_getEdgeTurnSpeed(arg1, sp1C, temp);
	gameSpeed = time_getDelta();
	sp24[1] += sp1C[0] * gameSpeed;
	if (baflag_isTrue(arg0, 0x3A) == 0)
	{
		sp24[0] += sp1C[1] * gameSpeed;
		sp24[0] = _bsdronelook_clampPitch(sp24[0]);
	}
	sp24[2] = 0.0f;
	_ncba1p_setTargetRotation(temp_v0, sp24);
}

void baeggaim_stop(PlayerState* self)
{
    _baeggcursor_setState(self,0x4);
    _baeggfire_setSoundPositional(self);
}

void baeggaim_start(PlayerState* self)
{
    _baeggcursor_setState(self,0x3);
    _baeggfire_reset(self);
}

void baeggaim_update(PlayerState* self)
{
	f32 sp28[2];
	s32 sp24;

	if (_bafpctrl_entrypoint_2(self) == 0)
	{
		player_showEggInventory(self);
	}
	baeggaim_updateCursorFromStick(self, sp28);
	if ((baflag_isTrue(self, 0x2E) == 0) && (_bafpctrl_isFollowingPlayerRotation(self) == 0))
	{
		baeggaim_turnViewAtEdges(self, sp28);
	}
	sp24 = 0;
	if (player_getCurrentEggType(self) == 7)
	{
		if (bakey_held(self, BUTTON_Z) != 0)
		{
			sp24 = 1;
		}
	}
	else if (bakey_pressed(self, BUTTON_Z) != 0)
	{
		sp24 = 1;
	}
	if ((sp24 != 0) && (_bafpctrl_entrypoint_2(self) == 0) && (player_canFireEgg(self) != 0))
	{
		_baeggfire_requestFire(self);
	}
	_baeggfire_update(self);
}