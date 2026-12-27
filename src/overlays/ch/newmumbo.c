#include "ch/newmumbo.h"

#define MUMBO_DATA(arg0) ((MumboActorData*)(arg0->actorData))

void chnewmumbo_startDialogCamera(Actor*, s32, s32);
void chnewmumbo_stopDialogCamera(Actor*);
void chnewmumbo_setState(Actor*, s32);
void chnewmumbo_lockPlayerControls(Actor*, s32);
void chnewmumbo_handleDialogResult(Actor*, s32, s32);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chnewmumbo_Anim;

void chnewmumbo_update(Actor* arg0);
void chnewmumbo_draw(Actor* arg0, s32 arg1);
void chnewmumbo_free(Actor* arg0);
void chnewmumbo_init(Actor* arg0);
s32 chnewmumbo_eventHandler(Actor* arg0, s32 arg1, s32 arg2);

s32 D_80801990_chnewmumbo[3] = { 0x00130441, 0x00161770, 0x00000000 };
s32 D_8080199C_chnewmumbo[3] = { 0x00130442, 0x00161770, 0x00000000 };
s32 D_808019A8_chnewmumbo[3] = { 0x0013054D, 0x00164650, 0x00000000 };
s32 D_808019B4_chnewmumbo[3] = { 0x00130404, 0x00165DC0, 0x00000000 };
s32 D_808019C0_chnewmumbo[2] = { 0x00130404, 0x00180000 };
s32 D_808019C8_chnewmumbo[3] = { 0x00130511, 0x00164650, 0x00000000 };
s32 D_808019D4_chnewmumbo[4] = { 0x0013062B, 0x000D00F3, 0x010C0016, 0x46500000 };
s32 D_808019E4_chnewmumbo[4] = { 0x001305AF, 0x000D00F3, 0x010C0016, 0x46500000 };
f32 D_808019F4_chnewmumbo[3] = { 0.0f, -30.0f, -275.0f };
f32 D_80801A00_chnewmumbo[3] = { 0.0f, 67.0f, -440.0f };
f32 D_80801A0C_chnewmumbo[3] = { 0.0f, -68.0f, -100.0f };

Struct_chnewmumbo_Anim D_80801A18_chnewmumbo[20] = {
    { 0.0f, 0, 0 },
    { 3.0f, 0x1AF, 1 },
    { 3.0f, 0x1AF, 1 },
    { 6.833f, 0x301, 1 },
    { 6.03f, 0xB5, 1 },
    { 3.0f, 0x1AF, 1 },
    { 4.0f, 0x1B0, 2 },
    { 1.5f, 0x1B1, 2 },
    { 3.83f, 0x1B2, 1 },
    { 3.11f, 0xFD, 2 },
    { 6.833f, 0x301, 1 },
    { 6.833f, 0x301, 1 },
    { 6.833f, 0x301, 1 },
    { 1.4f, 0x1B3, 2 },
    { 3.0f, 0x1AF, 1 },
    { 3.0f, 0x1AF, 1 },
    { 3.0f, 0x1AF, 1 },
    { 3.96f, 0xCE, 2 },
    { 1.8f, 0xCF, 514 },
    { 6.03f, 0xB5, 1 },
};

f32 D_80801AB8_chnewmumbo[4] = { 305.0f, 235.0f, 235.0f, 135.0f };
f32 D_80801AC8_chnewmumbo[3] = { 0.0f, 0.0f, -400.0f };
f32 D_80801AD4_chnewmumbo[3] = { 0.0f, -68.0f, -90.0f };
f32 D_80801AE0_chnewmumbo[4] = { 0.4798f, 0.52f, 0.56f, -1.0f };
f32 D_80801AF0_chnewmumbo[3] = { 0.2805f, 0.46f, -1.0f };
f32 D_80801AFC_chnewmumbo[3] = { -65.0f, 50.0f, -544.0f };
f32 D_80801B08_chnewmumbo[3] = { 65.0f, 70.0f, -410.0f };

ActorData D_80801B14_chnewmumbo = {
    /*0x0*/ 0x225,
    /*0x2*/ 0x190,
    /*0x4*/ 0x665,
    /*0x6*/ 1,
    /*0x8*/ D_80801A18_chnewmumbo,
    /*0xC*/ chnewmumbo_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chnewmumbo_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2008,
    /*0x26*/ 0x164,
    /*0x28*/ chnewmumbo_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0x28,
    /*0x32*/ 0,
    /*0x34*/ chnewmumbo_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ chnewmumbo_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chnewmumbo_startDialogCamera(Actor* arg0, s32 arg1, s32 arg2)
{
	NewMumboStruct* temp_v0;

	temp_v0 = (NewMumboStruct*)actor_getAdditionalMem(arg0, 0U);
	switch (temp_v0->unk24)
	{
	case 0:
		_capod_entrypoint_2(arg0->marker, 0xAU, 0);
	case 1:
		_capod_entrypoint_8(1);
		temp_v0->unk24 = 2;
		_gcdialogcamera_updateActorFocus(arg0->marker);
		_gcdialogcamera_updatePlayerCamera();
	case 2:
		_capod_entrypoint_7(arg1, arg2);
		return;
	}
}

void chnewmumbo_stopDialogCamera(Actor* arg0) {
	NewMumboStruct* temp_v0;

	temp_v0 = (NewMumboStruct*)actor_getAdditionalMem(arg0, 0U);
	if (temp_v0->unk24 != 0) {
		_capod_entrypoint_3(0);
		temp_v0->unk24 = 0;
	}
}

void chnewmumbo_showDialog(Actor* arg0, u32 arg1, u32 arg2)
{
	arg0->unk74_30 = 1;
	_subaddiedialog_show(arg0->marker, arg1, arg2, arg0->position, 0x10U);
}

GameFlag chnewmumbo_getPaidFlag(void) {

	if (flag_getValue(0x9C5) == 0) {
		return 0;
	}
	switch (map_getCurrent())
	{
		case MAP_B7_MT_MUMBO:
			return FLAG_37F_PAID_GLOWBO_MUMBO_MT;
		case MAP_D9_GGM_MUMBO:
			return FLAG_380_PAID_GLOWBO_MUMBO_GGM;
		case MAP_176_WW_MUMBO:
			return FLAG_381_PAID_GLOWBO_MUMBO_WW;
		case MAP_EF_JRL_MUMBO:
			return FLAG_382_PAID_GLOWBO_MUMBO_JRL;
		case MAP_171_TDL_MUMBO:
			return FLAG_383_PAID_GLOWBO_MUMBO_TDL;
		case MAP_172_GI_MUMBO:
			return FLAG_387_PAID_GLOWBO_MUMBO_GI;
		case MAP_134_HP_MUMBO:
			return FLAG_384_PAID_GLOWBO_MUMBO_HFP;
		case MAP_13E_CCL_MUMBO:
		case MAP_13F_CCL_MINGY_JONGO:
			return FLAG_385_PAID_GLOWBO_MUMBO_CCL;
		case MAP_156_IOH_MUMBO:
			return FLAG_386_PAID_GLOWBO_MUMBO_IoH;
		default:
			return 0;
	}
}

void chnewmumbo_sendPlayerDrone(s32* arg0) {
	activePlayer_resetDrone();
	func_8008F8D8(1);
	func_8008F938(1);
	activePlayer_setDroneCallback(func_8010D5DC, *arg0);
	activePlayer_droneToPositionAtSpeed(D_80801A0C_chnewmumbo, 200.0f);
}

void chnewmumbo_setState(Actor* arg0, s32 arg1) {
	NewMumboStruct* temp_v1;

	temp_v1 = (NewMumboStruct*)actor_getAdditionalMem(arg0, 0U);
	if ((arg0->unk70_10) == 6)
	{
		arg0->unk74_0 = 1;
	}
	if (flag_getValue(FLAG3_9C6_UNK) != 0)
	{
		func_80102424(arg0, arg1);
		switch (arg0->unk70_10)
		{
		case 1:
			temp_v1->unk1 = 1;
			temp_v1->unk2 = 0;
			return;
		case 2:
		case 3:
		case 4:
			chnewmumbo_sendPlayerDrone((s32*)arg0);
			return;
		case 5:
			chnewmumbo_lockPlayerControls(arg0, activePlayer_includedInTransformMask(ALLOW_BK));
			chnewmumbo_startDialogCamera(arg0, 2, 1);
			return;
		case 6:
			arg0->unk74_0 = 1;
			arg0->unk7A_9 = 3;
			arg0->unk7A_12 = 7;
			arg0->unk6C_0 = 0;
			arg0->unk70_22 = 1;
			return;
		case 7:
			arg0->unk74_0 = 1;
			if (flag_getAndSetValue(FLAG_07D_FTT_MUMBO, 1) == 0)
			{
				chnewmumbo_showDialog(arg0, 0x11D6U, 7U);
			}
			else
			{
				chnewmumbo_showDialog(arg0, 0x11E4U, 7U);
			}
			_suexpression_setGazeAngleLimits(actor_getAdditionalMem(arg0, 1U), 60.0f, 0.0f);
			return;
		case 8:
			if (inventory_getValue(0x48) > 0)
			{
				chnewmumbo_showDialog(arg0, 0x11D7U, 0x46U);
				return;
			}
			chnewmumbo_showDialog(arg0, 0x11DAU, 7U);
			return;
		case 18:
			temp_v1->unk1 = 0;
			ml_vec3f_copy(arg0->position, D_808019F4_chnewmumbo);
			return;
		case 19:
			temp_v1->unk2 = 1;
			temp_v1->unk1 = 0;
			return;
		case 14:
			chnewmumbo_stopDialogCamera(arg0);
			activePlayer_checkInterrupt(0x8D);
			activePlayer_checkInterruptWithPosition(0x3C, arg0->position);
			temp_v1->unk0 = 1;
			if (flag_getAndSetValue(FLAG_429_FTT_MUMBO_USED, 1) == 0)
			{
				chnewmumbo_startDialogCamera(arg0, 5, 1);
				chnewmumbo_showDialog(arg0, 0x11E6U, 0xFU);
				return;
			}
			break;
		case 10:
		case 11:
			temp_v1->unk1 = 1;
			temp_v1->unk2 = 0;
			chnewmumbo_stopDialogCamera(arg0);
			break;
		}
	}
}

s32 chnewmumbo_eventHandler(Actor* arg0, s32 arg1, s32 arg2)
{
	u32 temp2;
	u32 temp;
	NewMumboStruct* sp24;

	switch (arg1)
	{
		case 0x32:
			switch (arg0->unk70_10)
			{
			case 2:
				chnewmumbo_setState(arg0, 5);
				break;
			case 3:
				if (flag_getValue(chnewmumbo_getPaidFlag()) != 0)
				{
					chnewmumbo_lockPlayerControls(arg0, 1);
					chnewmumbo_startDialogCamera(arg0, 2, 1U);
					chnewmumbo_showDialog(arg0, 0x11DBU, 0x4EU);
				}
				else
				{
					chnewmumbo_startDialogCamera(arg0, 2, 1U);
					chnewmumbo_lockPlayerControls(arg0, 1);
					chnewmumbo_setState(arg0, 7);
				}
				break;
			case 4:                                     /* switch 2 */
				chnewmumbo_startDialogCamera(arg0, 2, 1U);
				chnewmumbo_showDialog(arg0, 0x11DBU, 0x4EU);
				break;
			}
			break;
		case EVENT_2E_ACTOR_DIALOG_ENDED:
			chnewmumbo_handleDialogResult(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
			break;
		case 0x52:
			_gcdialogcamera_setScaledView(&D_80801AB8_chnewmumbo, arg0->scale);
			if ((s32)arg0->unk70_10 < 0xE)
			{
				_gcdialogcamera_setFocusPosition(&D_80801AC8_chnewmumbo);
			}
			break;
		case 0x57:
			temp2 = (arg2 & 0xFFFF);
			temp = (arg2 & 0xFFFF0000) >> 0x10;

			if (_gcdialogcamera_isDialogStateDifferent(temp2, temp) != 0)
			{
				chnewmumbo_startDialogCamera(arg0, temp2, temp);
			}
			break;
		case EVENT_1F_ACTOR_ONSCREEN:
			sp24 = (NewMumboStruct*)actor_getAdditionalMem(arg0, 0U);
			actor_preDraw(arg0);
			if (sp24->unk1 != 0)
			{
				modelRender_setAppendageVisibility(5, 1);
			}
			else
			{
				modelRender_setAppendageVisibility(5, 0);
			}
			if (sp24->unk2 != 0)
			{
				modelRender_setAppendageVisibility(4, 1);
			}
			else
			{
				modelRender_setAppendageVisibility(4, 0);
			}
			break;
		default:
			return 0;
	}
	return 1;
}

void chnewmumbo_lockPlayerControls(Actor* arg0, s32 arg1)
{
	if (!(arg0->unk64_19))
	{
		if (arg1 != 0)
		{
			character_checkInterrupt(_character_findCharOfTransform(TRANSFORM_1_BK), 0x8DU);
		}
		character_setControlStateWithPosition(character_getActiveIndex(), 2, arg0->position);
		arg0->unk64_19 = 1;
	}
}

void chnewmumbo_unlockPlayerControls(Actor* arg0)
{
	if (arg0->unk64_19)
	{
		character_setControlState(character_getActiveIndex(), 0);
		arg0->unk64_19 = 0;
	}
}

void chnewmumbo_draw(Actor* arg0, s32 arg1)
{
	NewMumboStruct* temp_v0;

	temp_v0 = (NewMumboStruct*)actor_getAdditionalMem(arg0, 0U);
	if (temp_v0->unk0 == 0)
	{
		actor_drawModelWithCallback(arg0, actor_sendOnscreenEvent);
		if ((temp_v0->unk1 != 0) && (arg0->unk7C_12)) {
			refPoints_getPosition(arg0->marker->unk4, 0xB, temp_v0->unk4);
		}
	}
}

void chnewmumbo_startStateE(Actor* arg0)
{
    chnewmumbo_setState(arg0,0xE);
}

void chnewmumbo_easeToPosition(Actor* arg0)
{
	s32 index;
	for (index = 0; index < 3; index++)
	{
		if (D_80801A00_chnewmumbo[index] != arg0->position[index])
		{
			arg0->position[index] += ((D_80801A00_chnewmumbo[index] - arg0->position[index]) * 0.25f);
		}
	}
	if (arg0->rotation[1] != 0.0f)
	{
		arg0->rotation[1] = (f32)(arg0->rotation[1] * 0.25f);
	}
	if (arg0->rotation[0] != 0.0f)
	{
		arg0->rotation[0] = (f32)(arg0->rotation[0] * 0.25f);
	}
}

void chnewmumbo_update(Actor* arg0)
{
	f32 sp6C[3] = D_80801AD4_chnewmumbo;
	f32 sp60[3];
	NewMumboStruct* sp5C;
	s32 temp_v0;
	f32 sp4C[3];
	Actor* temp_v0_5;
	f32 sp44;
	f32 sp38[3];
	f32 sp2C[3];

	sp5C = (NewMumboStruct*)actor_getAdditionalMem(arg0, 0U);
	if (func_800C0638() != 0)
	{
		MUMBO_DATA(arg0)->unkC = 1.5f;
	}
	else if (MUMBO_DATA(arg0)->unkC > 0.0f)
	{
		MUMBO_DATA(arg0)->unkC -= time_getDelta();
	}

	if ((flag_getValue(chnewmumbo_getPaidFlag()) == 0) && (MUMBO_DATA(arg0)->unkC <= 0.0f))
	{
		inventory_showValue(0x48);
	}
	if (player_getCachedTransformation() == 0xD)
	{
		player_getCachedCoords(sp4C);
		temp_v0 = _character_findCharOfTransform(TRANSFORM_1_BK);
		if (character_isUncontrolled(temp_v0) != 0)
		{
			character_setControlStatePosition(temp_v0, sp4C);
		}
	}
	if (sp5C->unk0 == 0)
	{
		activePlayer_pushOutOfCylinder(arg0->position, arg0->scale * 150.0f, arg0->scale * -75.0f, arg0->scale * 100.0f);
	}
	player_getCachedCoords(sp60);
	_suexpression_update(actor_getAdditionalMem(arg0, 1U), arg0->marker, 0U);
	switch (arg0->unk70_10)
	{
	case 19:
		switch (activePlayer_getTransformationBit())
		{
		case 0x1:
			if (!(arg0->unk74_30) && (_subaddiedialog_isPlayerPressingChoiceButton(arg0->position, (s32)arg0->rotation[1], 0x2EEU, 0x5AU, 6) != 0)) {
				chnewmumbo_setState(arg0, 4);
			}
			return;
		case 0x200:
		case 0x400:
			if (!(arg0->unk74_30) && (_subaddiedialog_isPlayerPressingChoiceButton(arg0->position, (s32)arg0->rotation[1], 0x2EEU, 0x5AU, 6) != 0)) {
				chnewmumbo_startDialogCamera(arg0, 2, 1);
				chnewmumbo_showDialog(arg0, 0x11EBU, 0xFU);
				return;
			}
			break;
		}
		break;
	case 1:
		arg0->unk74_0 = 2;
		if (actor_isAnimAt(arg0, 0.3f) != 0)
		{
			_subaddieaudioquick_playSound(arg0, arg0->position, D_80801990_chnewmumbo);
		}
		else if (actor_isAnimAt(arg0, 0.7f) != 0)
		{
			_subaddieaudioquick_playSound(arg0, arg0->position, D_8080199C_chnewmumbo);
		}
		switch (activePlayer_getTransformationBit())
		{
		case 0x1:
		case 0x200:
		case 0x400:
			if (_subaddiedialog_canStartAtYaw(arg0->position, (s32)arg0->rotation[1], 0x1F4U, 0x5AU, 6) != 0)
			{
				chnewmumbo_setState(arg0, 2);
				return;
			}
		}
		break;
	case 2:
		if (actor_isAnimAt(arg0, 0.3f) != 0) {
			_subaddieaudioquick_playSound(arg0, arg0->position, D_80801990_chnewmumbo);
			return;
		}
		if (actor_isAnimAt(arg0, 0.7f) != 0) {
			_subaddieaudioquick_playSound(arg0, arg0->position, D_8080199C_chnewmumbo);
			return;
		}
		break;
	case 5:
		if (actor_isAnimAt(arg0, 0.999f) != 0) {
			chnewmumbo_setState(arg0, 6);
			return;
		}
		break;
	case 6:
		if (actor_isAnimAt(arg0, 0.2f) != 0) {
			_subaddieaudioquick_playSound(arg0, arg0->position, D_808019A8_chnewmumbo);
		}
		if (arg0->unk6C_0 < 0x64U)
		{
			arg0->unk6C_0++;
			if (arg0->unk6C_0 < 0x14U)
			{
				arg0->unk7A_9 = 3;
			}
			else if (arg0->unk6C_0 < 0x28U)
			{
				arg0->unk7A_9 = 2;
			}
			else if (arg0->unk6C_0 < 0x3CU)
			{
				arg0->unk7A_9 = 1;
			}
			else
			{
				arg0->unk7A_9 = 0;
				arg0->unk7A_12 = 1;
			}
		}
		else if (rand_percentChance(0.3f) != 0 && arg0->unk7A_9 < 3)
		{
			arg0->unk7A_12 = 1;
		}
		else if (rand_percentChance(0.05f) != 0 && arg0->unk7A_9 > 0)
		{
			arg0->unk7A_12 = 2;
		}
		if (actor_isAnimAt(arg0, 0.999f) != 0)
		{
			switch (activePlayer_getTransformationBit())
			{
			case 0x1:
				chnewmumbo_setState(arg0, 7);
				return;
			case 0x200:
			case 0x400:
				chnewmumbo_unlockPlayerControls(arg0);
				chnewmumbo_showDialog(arg0, 0x11EBU, 0xFU);
				chnewmumbo_setState(arg0, 0xB);
				return;
			default:
				chnewmumbo_setState(arg0, 0xB);
				return;
			}
		}
		break;
	case 7:
		if (actor_isAnimAt(arg0, 0.999f) != 0)
		{
			chnewmumbo_setState(arg0, 8);
			return;
		}
		break;
	case 8:
		if (flag_getValue(chnewmumbo_getPaidFlag()) == 0)
		{
			switch (sp5C->unk3)
			{

			case 0:
				return;
			case 1:
				chnewmumbo_unlockPlayerControls(arg0);
				activePlayer_setControlsLocked(1);
				sp5C->unk3 = 2U;
				return;
			case 2:
				if ((arg0->unk7C_12) && (func_800902E4(arg0->position, 750.0f, 0x29F, &arg0) != 0) && (activePlayer_getHeldProp() == 0x29F) && (activePlayer_tryThrowHeldProp() != 0))
				{
					arg0->unk3C = activePlayer_getHeldMarker();
					func_80090768(sp5C->unk4);
					sp5C->unk3 = 3U;
					return;
				}
				break;
			case 3:
				temp_v0_5 = actorList_getFromMarker(arg0->unk3C);
				ml_vec3f_copy((f32*)&temp_v0_5->actorData[0], sp5C->unk4);
				temp_v0_5->unk74_30 = 1;
				temp_v0_5->unk64_19 = 1;
				sp5C->unk3 = 4U;
				chnewmumbo_lockPlayerControls(arg0, 1);
				activePlayer_setControlsLocked(0);
				return;
			case 4:
				chnewmumbo_setState(arg0, 0xD);
				sp5C->unk3 = 0U;
				return;
			}
		}
		break;
	case 13:
		if (actor_isAnimAt(arg0, 0.7f) != 0)
		{
			_subaddieaudioquick_playSound(arg0, arg0->position, &D_808019C0_chnewmumbo);
			_chjujubagfx_registerJujuSpawner();
		}
		if (actor_isAnimAt(arg0, 0.999f) != 0)
		{
			func_800FC6B0(0x10U);
			chnewmumbo_setState(arg0, 0x11);
			chnewmumbo_startDialogCamera(arg0, 2, 1);
			flag_setValueTrue(chnewmumbo_getPaidFlag());
			inventory_addValue(0x48, -1);
			return;
		}
		break;
	case 17:
		if (actor_isAnimAt(arg0, 0.05f) != 0)
		{
			flag_setValueTrue(FLAG3_9F3_UNK);
			return;
		}
		if (actor_isAnimStopped(arg0) != 0) {
			chnewmumbo_setState(arg0, 0x12);
			return;
		}
		if (actor_isAnimAt(arg0, 0.87f) != 0) {
			_subaddieaudioquick_playSound(arg0, arg0->position, D_808019B4_chnewmumbo);
			return;
		}
		if (actor_isAnimAt(arg0, 0.76f) != 0) {
			_subaddieaudioquick_playSound(arg0, arg0->position, D_808019C8_chnewmumbo);
			return;
		}
		if (actor_findReachedAnimTime(arg0, D_80801AE0_chnewmumbo) != 0) {
			_subaddieaudioquick_playSound(arg0, arg0->position, D_808019D4_chnewmumbo);
			return;
		}
		break;
	case 18:
		if (actor_isAnimAt(arg0, 0.79f) != 0) {
			sp5C->unk2 = 1;
			return;
		}
		if (actor_isAnimAt(arg0, 0.999f) != 0) {
			chnewmumbo_startStateE(arg0);
			return;
		}
		if (actor_findReachedAnimTime(arg0, D_80801AF0_chnewmumbo) != 0) {
			_subaddieaudioquick_playSound(arg0, arg0->position, D_808019E4_chnewmumbo);
			return;
		}
		break;
	case 14:
		if (player_isPointInTargetCylinder(arg0->position, 0x1C2, 0x1F4, 0x96) == 0) {
			chnewmumbo_setState(arg0, 0xF);
			return;
		}
		break;
	case 15:
		if ((ml_vec3f_within_bounds(D_80801AFC_chnewmumbo, D_80801B08_chnewmumbo, sp60) != 0) && (activePlayer_isStable() != 0))
		{
			player_getCachedCoords(sp38);
			character_checkInterrupt(_character_findCharOfTransform(TRANSFORM_1_BK), 0x3DU);
			sp5C->unk0 = 0U;
			chnewmumbo_setState(arg0, 0x10);
			ml_vec3f_copy(arg0->position, sp38);
			chnewmumbo_unlockPlayerControls(arg0);
			return;
		}
		break;
	case 16:
		arg0->rotation[1] = ml_balancedNormalizeAngle_f(activePlayer_getYaw());
		arg0->rotation[0] = activePlayer_getPitch();
		chnewmumbo_setState(arg0, 9);
		return;
	case 9:
		chnewmumbo_easeToPosition(arg0);
		if (actor_isAnimAt(arg0, 0.21f) != 0)
		{
			sp5C->unk2 = 0;
		}
		if (actor_isAnimAt(arg0, 0.83f) != 0)
		{
			sp5C->unk1 = 1;
		}
		if (actor_isAnimStopped(arg0) != 0)
		{
			chnewmumbo_setState(arg0, 0xA);
			_suexpression_setGazeAngleLimits(actor_getAdditionalMem(arg0, 1U), 0.0f, 0.0f);
			return;
		}
		break;
	case 10:
		player_getCachedCoords(sp2C);
		chnewmumbo_easeToPosition(arg0);
		chnewmumbo_setState(arg0, 0xB);
		return;
	case 11:
		switch (activePlayer_getTransformationBit())
		{
		case 0x1:
			if (!(arg0->unk74_30) && (_subaddiedialog_isPlayerPressingChoiceButton(arg0->position, (s32)arg0->rotation[1], 0x2EEU, 0x5AU, 6) != 0))
			{
				chnewmumbo_setState(arg0, 3);
				return;
			}
			break;
		case 0x200:
		case 0x400:
			if (!(arg0->unk74_30) && (_subaddiedialog_isPlayerPressingChoiceButton(arg0->position, (s32)arg0->rotation[1], 0x2EEU, 0x5AU, 6) != 0))
			{
				chnewmumbo_startDialogCamera(arg0, 2, 1);
				chnewmumbo_showDialog(arg0, 0x11EBU, 0xFU);
			}
			break;
		}
		break;
	}
}

void chnewmumbo_handleDialogResult(Actor* arg0, s32 arg1, s32 arg2)
{
	u32 temp_t1;
	u32 temp_t2;
	NewMumboStruct* temp_v0;

	temp_v0 = (NewMumboStruct*)actor_getAdditionalMem(arg0, 0U);
	arg0->unk74_30 = 0;
	switch (arg1)
	{
	case 0x11D7:
		if (arg2 > 0)
		{
			chnewmumbo_showDialog(arg0, 0x11D8U, 7U);
			return;
		}
		chnewmumbo_showDialog(arg0, 0x11D9U, 7U);
		return;
	case 0x11D9:                                    /* switch 1 */
		ml_vec3f_copy(arg0->actorDataf, arg0->position);
		chnewmumbo_unlockPlayerControls(arg0);
		chnewmumbo_setState(arg0, 0xA);
		return;
	case 0x11DA:                                    /* switch 1 */
		ml_vec3f_copy(arg0->actorDataf, arg0->position);
		chnewmumbo_unlockPlayerControls(arg0);
		chnewmumbo_setState(arg0, 0xA);
		return;
	case 0x11D8:                                    /* switch 1 */
		temp_v0->unk3 = 1;
		return;
	case 0x11EB:                                    /* switch 1 */
		chnewmumbo_stopDialogCamera(arg0);
		return;
	case 0x11DB:
		switch (arg0->unk70_10)
		{
		case 4:
			if (arg2 > 0)
			{
				chnewmumbo_startStateE(arg0);
				return;
			}
			chnewmumbo_showDialog(arg0, 0x11EAU, 0xFU);
			return;
		case 3:

			if (arg2 > 0)
			{
				chnewmumbo_startDialogCamera(arg0, 2, 1);
				chnewmumbo_setState(arg0, 0x11);
				return;
			}
			break;
		default:
			return;
		}
		chnewmumbo_showDialog(arg0, 0x11EAU, 0xFU);
		return;
	case 0x11EA:
		switch (arg0->unk70_10)
		{
		case 3:
			chnewmumbo_setState(arg0, 0xB);
			chnewmumbo_unlockPlayerControls(arg0);
			return;
		case 4:
			chnewmumbo_stopDialogCamera(arg0);
			chnewmumbo_unlockPlayerControls(arg0);
			chnewmumbo_setState(arg0, 0x13);
			return;
		}
		break;
	case 0x11E6:
		chnewmumbo_stopDialogCamera(arg0);
		break;
	}
}

void chnewmumbo_getStoredPosition(Actor* arg0, f32 arg1[3])
{
	ml_vec3f_copy(arg1, ((NewMumboStruct*)actor_getAdditionalMem(arg0, 0U))->unk4);
}

void chnewmumbo_free(Actor* arg0) 
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_free(arg0, 1);
    }
}

void chnewmumbo_init(Actor* arg0)
{
	NewMumboStruct* sp2C;

	sp2C = (NewMumboStruct*)actor_getAdditionalMem(arg0, 0U);
	ml_vec3f_copy(arg0->position, &D_80801A00_chnewmumbo);
	arg0->scale = 0.5f;
	_suexpression_initActorData(arg0, 1U, 0x10U);
	if (player_getCachedTransformation() == 0xD)
	{
		sp2C->unk0 = 1;
		chnewmumbo_setState(arg0, 0xF);
	}
	else
	{
		sp2C->unk0 = 0;
		if ((flag_getValue(chnewmumbo_getPaidFlag()) != 0) || (_glcutDll_isSpecialCutsceneActive() != 0))
		{
			ml_vec3f_copy(arg0->position, D_808019F4_chnewmumbo);
			chnewmumbo_setState(arg0, 0x13);
		}
		else if (flag_getValue(FLAG_07D_FTT_MUMBO) != 0)
		{
			chnewmumbo_setState(arg0, 0xA);
		}
		else
		{
			chnewmumbo_setState(arg0, 1);
		}
	}
	arg0->rotation[0] = 0.0f;
}

ActorData* chnewmumbo_getActorData(void) {
	return &D_80801B14_chnewmumbo;
}
