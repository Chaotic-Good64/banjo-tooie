#include "ba/invisible.h"

void bainvisible_setState(PlayerState*, BaInvisible_2*, s32);
void bainvisible_updateMotion(PlayerState*);
void bainvisible_setMotionThresholds(PlayerState*, f32, f32);

void bainvisible_setState(PlayerState* self, BaInvisible_2* arg1, s32 arg2)
{
	BaInvisible_2* first;
	BaInvisible_2* second;

	arg1->unk0 = arg2;
	first = &self->invisible->unk1C[0];
	second = &self->invisible->unk1C[1];
	switch (arg2)
	{
		case 0:
			if (first->unk0 == 0 && second->unk0 == 0)
			{
				func_8009ADF0(self, 0xC, 0);
			}
			break;
		case 2:
			if (func_8009AD78(self, 0xC) == 0)
			{
				func_8009ADF0(self, 0xC, 1);
				bainvisible_setMotionThresholds(self, 750.0f, 135.0f);
				baphysics_get_target_coords(self, self->invisible->unk0);
				self->invisible->unkC = yaw_get(self);
				second->unk1C = 0;
				second->unkC = 1.0f;
				second->unk4 = 0.67f;
				first->unk1C = 0;
				first->unkC = 1.0f;
				first->unk4 = 0.67f;
				self->invisible->unk10 = 0.0f;
				bainvisible_updateMotion(self);
			}
			break;
		case 3:
			if (arg1 == first)
			{
				basfx_playWorldSoundDefaultVolume(self, 0x65E, 1.0f);
			}
			break;
		case 4:
			if (func_8009AD78(self, 0xC) == 0)
			{
				func_8009ADF0(self, 0xC, 1);
				second->unkC = 1.0f;
				first->unkC = 1.0f;
			}
			arg1->unk24 = arg1->unkC;
			arg1->unk28 = 0.0f;
			break;
		case 1:
			arg1->unk1C = 0;
			arg1->unk8 = 1.0f;
			break;
	}
}

void bainvisible_updateMotion(PlayerState* self)
{
	BaInvisible_2* entry = self->invisible->unk1C;
	f32 speed;
	f32 turn;
	f32 rate;
	f32 position[3];
	f32 yaw;
	f32 max;
	s32 i;

	rate = 1.0f / time_getDelta();
	baphysics_get_target_coords(self, position);
	speed = ml_get_dist_horiz_vec3f(position, self->invisible->unk0) * rate;
	ml_vec3f_copy(self->invisible->unk0, position);
	speed = (self->invisible->unk14 < speed) ? 1.0f : speed / self->invisible->unk14;
	yaw = yaw_get(self);
	turn = mlAbsF(ml_balancedNormalizeAngle_f(yaw - self->invisible->unkC));
	self->invisible->unkC = yaw;
	turn *= rate;
	turn = (self->invisible->unk18 < turn) ? 1.0f : turn / self->invisible->unk18;
	self->invisible->unk10 = (turn < speed) ? speed : turn;
	max = (turn < speed) ? speed : turn;
	if (entry[0].unk0 == 3)
	{
		entry[0].unk8 = 0.051f * 5 * max + 0.015f * 5;
	}
	if (entry[1].unk0 == 3)
	{
		entry[1].unk8 = 0.04f * 5 * max + 0.08f * 5;
	}
	for (i = 0; i < 2; i++)
	{
		if (entry[i].unk1C)
		{
			if (entry[i].unk8 < entry[i].unk10)
			{
				entry[i].unk8 = entry[i].unk10;
			}
			if (entry[i].unk14 < entry[i].unk8)
			{
				entry[i].unk8 = entry[i].unk14;
			}
		}
	}
}

int bainvisible_updateAlpha(BaInvisible_2* arg0)
{
	f32 temp_f12;
	s32 var_v0;

	temp_f12 = arg0->unk8 - arg0->unkC;
	arg0->unkC = arg0->unkC + (temp_f12 * 0.25f);
	return func_800F214C(temp_f12, 0.01f) == 0.0f;
}

s32 bainvisible_getStructSize() 
{
    return sizeof(BaInvisible);
}

void bainvisible_setMotionThresholds(PlayerState* self, f32 arg1, f32 arg2)
{
	self->invisible->unk14 = arg1;
	self->invisible->unk18 = arg2;
}

f32 bainvisible_getAlpha(PlayerState* self, s32 arg1)
{
	return self->invisible->unk1C[arg1].unkC;
}

void bainvisible_reset(PlayerState* self)
{
	BaInvisible_2* temp = self->invisible->unk1C;
	bainvisible_setState(self, temp, 1);
	temp++;
	bainvisible_setState(self, temp, 1);
	bastatetimer_clear(self, BA_STATE_TIMER_ID_9_UNKNOWN);
}

void bainvisible_free(PlayerState* self)
{
	BaInvisible_2* temp = self->invisible->unk1C;
	bainvisible_setState(self, temp, 0);
	temp++;
	bainvisible_setState(self, temp, 0);
	bastatetimer_clear(self, BA_STATE_TIMER_ID_9_UNKNOWN);
}

void bainvisible_start(PlayerState* self, f32 arg1)
{
	BaInvisible_2* temp = self->invisible->unk1C;
	bainvisible_setState(self, temp, 2);
	temp++;
	bainvisible_setState(self, temp, 2);
	bastatetimer_set(self, BA_STATE_TIMER_ID_9_UNKNOWN, arg1);
}

void bainvisible_update(PlayerState* self)
{
	BaInvisible_2* entry;
	s32 i;
	f32 progress;

	if (self->invisible->unk1C[0].unk0 == 3)
	{
		bainvisible_updateMotion(self);
	}
	for (i = 0; i < 2; i++)
	{
		entry = &self->invisible->unk1C[i];
		switch (entry->unk0)
		{
			case 2:
				entry->unk4 -= time_getDelta();
				if (entry->unk4 < 0.0f)
				{
					bainvisible_setState(self, entry, 3);
				}
				break;
			case 3:
				bainvisible_updateAlpha(entry);
				if (bastatetimer_isDone(self, BA_STATE_TIMER_ID_9_UNKNOWN))
				{
					bainvisible_setState(self, entry, 1);
					basfx_playWorldSoundDefaultVolume(self, 0x65D, 1.0f);
				}
				if (entry->unk1C)
				{
					entry->unk18 -= time_getDelta();
					if (entry->unk18 <= 0.0f)
					{
						entry->unk1C = 0;
					}
				}
				break;
			case 4:
				entry->unk28 += time_getDelta();
				progress = (entry->unk28 < entry->unk2C) ? entry->unk28 / entry->unk2C : 1.0f;
				entry->unkC = entry->unk24 + (entry->unk20 - entry->unk24) * progress;
				break;
			case 1:
				if (bainvisible_updateAlpha(entry))
				{
					bainvisible_setState(self, entry, 0);
				}
				break;
		}
	}
}

void bainvisible_setAlpha(PlayerState* self, s32 arg1, f32 arg2, f32 arg3, f32 arg4)
{
	BaInvisible_2* entry;
	s32 enabled = (arg4 != 0.0f) ? TRUE : FALSE;

	if (arg1 & 1)
	{
		entry = &self->invisible->unk1C[0];
		entry->unk1C = enabled;
		entry->unk18 = arg4;
		entry->unk10 = arg2;
		entry->unk14 = arg3;
	}
	if (arg1 & 2)
	{
		entry = &self->invisible->unk1C[1];
		entry->unk1C = enabled;
		entry->unk18 = arg4;
		entry->unk10 = arg2;
		entry->unk14 = arg3;
	}
}

void bainvisible_startEntryAlphaTransition(PlayerState* self, BaInvisible_2* arg1, f32 arg2, f32 arg3)
{
	bainvisible_setState(self, arg1, 4);
	arg1->unk20 = arg2;
	arg1->unk2C = arg3;
}

void bainvisible_setTransitionAlpha(PlayerState* self, s32 arg1, f32 arg2, f32 arg3)
{
	if (arg1 & 1)
	{
		bainvisible_startEntryAlphaTransition(self, &self->invisible->unk1C[0], arg2, arg3);
	}
	if (arg1 & 2)
	{
		bainvisible_startEntryAlphaTransition(self, &self->invisible->unk1C[1], arg2, arg3);
	}
}

void bainvisible_sortByDistance(PlayerState** arg0, s32 arg1, f32* arg2)
{
	f32 position[3];
	f32 distances[8];
	PlayerState* player;
	f32 distance;
	s32 i;
	s32 j;

	for (i = 0; i < arg1; i++)
	{
		baphysics_get_target_coords(arg0[i], position);
		distance = ml_get_dist_sq_horiz_vec3f(position, arg2);
		player = arg0[i];
		for (j = i; j > 0 && distance > distances[j - 1]; j--)
		{
			arg0[j] = arg0[j - 1];
			distances[j] = distances[j - 1];
		}
		arg0[j] = player;
		distances[j] = distance;
	}
}
