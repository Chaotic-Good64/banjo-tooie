#include "nc/ba/1p.h"
#include "core2/1EB2840.h"
#include "core2/1ECE0B0.h"

typedef struct
{
	f32 position[3];
	f32 rotation[3];
	f32 unk18[3];
	f32 unk24[3];
	f32 unk30[3];
	f32 unk3C[3];
	f32 unk48;
	s32 unk4C;
	u8 unk50;
	u8 unk51;
} Struct_ncba1p;

typedef struct
{
	Struct_ncba1p* unk0;
} Struct_ncba1p_arg0;

s32 _plcamera_updateFirstPersonView(s32);
f32 ml_balancedNormalizeAngle_diff_f(f32, f32);
f32 ml_normalizeAngle_f(f32);
void ml_vec3f_clear(f32[3]);
void ml_vec3f_copy(f32[3], f32[3]);
f32 ml_vec3f_distance(f32[3], f32[3]);
f32 ml_mapEaseInOut(f32, f32, f32, f32, f32);
void bacamera_setFirstPersonEnabled(Struct_ncba1p_arg0*, s32);
void bacamera_getPosition(Struct_ncba1p_arg0*, f32[3]);
s32 func_80110840(Struct_ncba1p_arg0*);
void bacamera_easeRotationToTarget(Struct_ncba1p_arg0*, f32[3], f32[3], f32);
void func_80111590(Struct_ncba1p_arg0*, f32, f32, f32, f32);
void func_8011607C(Struct_ncba1p_arg0*, s32);
void func_801163A0(Struct_ncba1p_arg0*, f32);
void ncba1p_update(Struct_ncba1p_arg0*, f32[3], f32[3]);
void ncba1p_setState(Struct_ncba1p_arg0*, s32);

s32 ncba1p_getSize()
{
	return sizeof(Struct_ncba1p);
}

int func_80800008_ncba1p(Struct_ncba1p_arg0* arg0, f32 arg1[3], f32 arg2[3])
{
	return ml_vec3f_distance(arg1, arg2) < 40.0f;
}

void func_8080004C_ncba1p(Struct_ncba1p_arg0* arg0, s32 arg1)
{
	s32 temp_a0;

	temp_a0 = func_80110840(arg0);
	if (arg0->unk0->unk51 == 0)
	{
		character_checkInterrupt(temp_a0, arg1);
		arg0->unk0->unk51 = 1;
	}
}

void ncba1p_updateEnter(Struct_ncba1p_arg0* arg0, f32 arg1[3], f32 arg2[3])
{
	s32 i;
	f32 progress;
	f32 angle;

	timer_reachedZero(&arg0->unk0->unk48);
	progress = arg0->unk0->unk48 / 1.0f;
	func_801163A0(arg0, progress);
	for (i = 0; i < 3; i++)
	{
		arg0->unk0->position[i] = ml_mapEaseInOut(arg0->unk0->unk48, 1.0f, 0.0f, arg0->unk0->unk30[i], arg0->unk0->unk18[i]);
		angle = ml_mapEaseInOut(arg0->unk0->unk48, 0.5f, 0, 0, ml_balancedNormalizeAngle_diff_f(arg0->unk0->unk24[i], arg0->unk0->unk3C[i]));
		angle += arg0->unk0->unk3C[i];
		arg0->unk0->rotation[i] = ml_normalizeAngle_f(angle);
	}
	if (arg0->unk0->unk48 == 0.0f)
	{
		ncba1p_setState(arg0, 2);
	}
	if (func_80800008_ncba1p(arg0, arg0->unk0->position, arg0->unk0->unk18))
	{
		func_8080004C_ncba1p(arg0, 0x62);
	}
	ml_vec3f_copy(arg1, arg0->unk0->position);
	ml_vec3f_copy(arg2, arg0->unk0->rotation);
}

void ncba1p_updateExit(Struct_ncba1p_arg0* arg0, f32 arg1[3], f32 arg2[3])
{
	s32 i;
	f32 progress;
	f32 angle;

	timer_reachedZero(&arg0->unk0->unk48);
	progress = 1.0f - arg0->unk0->unk48 / 1.0f;
	func_801163A0(arg0, progress);
	for (i = 0; i < 3; i++)
	{
		arg0->unk0->position[i] = ml_mapEaseInOut(arg0->unk0->unk48, 1.0f, 0.0f, arg0->unk0->unk18[i], arg1[i]);
		angle = ml_mapEaseInOut(arg0->unk0->unk48, 1.0f, 0.5f, 0.0f, ml_balancedNormalizeAngle_diff_f(arg2[i], arg0->unk0->unk24[i]));
		angle += arg0->unk0->unk24[i];
		arg0->unk0->rotation[i] = ml_normalizeAngle_f(angle);
	}
	if (arg0->unk0->unk48 == 0.0f)
	{
		ncba1p_setState(arg0, 4);
	}
	if (!func_80800008_ncba1p(arg0, arg0->unk0->unk18, arg0->unk0->position))
	{
		func_8080004C_ncba1p(arg0, 0x63);
	}
	ml_vec3f_copy(arg1, arg0->unk0->position);
	ml_vec3f_copy(arg2, arg0->unk0->rotation);
}

void ncba1p_updateLook(Struct_ncba1p_arg0* arg0, f32 arg1[3], f32 arg2[3])
{
	func_801163A0(arg0, 0.0f);
	ml_vec3f_copy(arg0->unk0->position, arg0->unk0->unk18);
	if (arg0->unk0->unk50)
	{
		bacamera_easeRotationToTarget(arg0, arg0->unk0->unk24, arg0->unk0->rotation, 120.0f);
	}
	else
	{
		ml_vec3f_copy(arg0->unk0->rotation, arg0->unk0->unk24);
	}
	ml_vec3f_copy(arg1, arg0->unk0->position);
	ml_vec3f_copy(arg2, arg0->unk0->rotation);
}

void ncba1p_init(Struct_ncba1p_arg0* arg0)
{
	if (_plcamera_updateFirstPersonView(func_80110840(arg0)) == 0)
	{
		ml_vec3f_clear(arg0->unk0->position);
		ml_vec3f_clear(arg0->unk0->rotation);
		ml_vec3f_clear(arg0->unk0->unk18);
		ml_vec3f_clear(arg0->unk0->unk24);
		ml_vec3f_clear(arg0->unk0->unk30);
		ml_vec3f_clear(arg0->unk0->unk3C);
		arg0->unk0->unk4C = 0;
		arg0->unk0->unk50 = 1;
		arg0->unk0->unk51 = 0;
		func_80111590(arg0, 10.0f, 20.0f, 120.0f, 300.0f);
	}
}

void ncba1p_entrypoint_2(Struct_ncba1p_arg0* arg0)
{
	f32 sp24[3];
	f32 sp18[3];

	arg0->unk0->unk4C = 2;
	arg0->unk0->unk50 = 0;
	ncba1p_update(arg0, sp24, sp18);
}

void ncba1p_update(Struct_ncba1p_arg0* arg0, f32 arg1[3], f32 arg2[3])
{
	if (arg0->unk0->unk4C != 4 && arg0->unk0->unk4C != 0)
	{
		func_8011607C(arg0, 0);
	}
	switch (arg0->unk0->unk4C)
	{
		case 1:
			ncba1p_updateEnter(arg0, arg1, arg2);
			break;
		case 2:
			ncba1p_updateLook(arg0, arg1, arg2);
			break;
		case 3:
			ncba1p_updateExit(arg0, arg1, arg2);
			break;
		case 4:
			break;
	}
}

void ncba1p_setSmoothing(Struct_ncba1p_arg0* arg0, s32 arg1)
{
	arg0->unk0->unk50 = arg1;
}

void ncba1p_setState(Struct_ncba1p_arg0* arg0, s32 arg1)
{
	switch (arg0->unk0->unk4C)
	{
		case 1:
			if (arg1 == 1)
			{
				break;
			}
			func_8080004C_ncba1p(arg0, 0x62);
			break;
		case 3:
			if (arg1 == 3)
			{
				break;
			}
			func_8080004C_ncba1p(arg0, 0x63);
			break;
	}
	switch (arg1)
	{
		case 1:
			bacamera_setFirstPersonEnabled(arg0, 1);
			if (arg0->unk0->unk4C == 3)
			{
				ml_vec3f_copy(arg0->unk0->unk30, arg0->unk0->position);
				ml_vec3f_copy(arg0->unk0->unk3C, arg0->unk0->rotation);
			}
			else
			{
				bacamera_getPosition(arg0, arg0->unk0->position);
				bacamera_getRotation(arg0, (Vec3f*)arg0->unk0->rotation);
				bacamera_getPosition(arg0, arg0->unk0->unk30);
				bacamera_getRotation(arg0, (Vec3f*)arg0->unk0->unk3C);
			}
			arg0->unk0->unk48 = 1.0f;
			arg0->unk0->unk51 = 0;
			break;
		case 3:
			arg0->unk0->unk48 = 1.0f;
			arg0->unk0->unk51 = 0;
			break;
		case 4:
			func_801163A0(arg0, 1.0f);
			bacamera_setFirstPersonEnabled(arg0, 0);
			break;
		case 2:
			break;
	}
	arg0->unk0->unk4C = arg1;
}

void ncba1p_entrypoint_6(Struct_ncba1p_arg0* arg0, f32 arg1[3])
{
	ml_vec3f_copy(arg0->unk0->unk18, arg1);
}

void ncba1p_setTargetRotation(Struct_ncba1p_arg0* arg0, f32 arg1[3])
{
	arg0->unk0->unk24[0] = ml_normalizeAngle_f(arg1[0]);
	arg0->unk0->unk24[1] = ml_normalizeAngle_f(arg1[1]);
	arg0->unk0->unk24[2] = ml_normalizeAngle_f(arg1[2]);
}

void ncba1p_getTargetRotation(Struct_ncba1p_arg0* arg0, f32 arg1[3])
{
	ml_vec3f_copy(arg1, arg0->unk0->unk24);
}

f32 ncba1p_getYaw(Struct_ncba1p_arg0* arg0)
{
	return arg0->unk0->rotation[1];
}

s32 ncba1p_getState(Struct_ncba1p_arg0* arg0)
{
	return arg0->unk0->unk4C;
}

f32 ncba1p_getTransitionTimer(Struct_ncba1p_arg0* arg0)
{
	return arg0->unk0->unk48;
}

void ncba1p_setTransitionTimer(Struct_ncba1p_arg0* arg0, f32 arg1)
{
	arg0->unk0->unk48 = arg1;
}

void ncba1p_getPositionRotation(Struct_ncba1p_arg0* arg0, f32 arg1[3], f32 arg2[3])
{
	ml_vec3f_copy(arg1, arg0->unk0->position);
	ml_vec3f_copy(arg2, arg0->unk0->rotation);
}
