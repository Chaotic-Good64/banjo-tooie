#include "ch/gobicommon.h"

void chgobicommon_playLandingSounds(Actor*);
void chgobicommon_playRunningSounds(Actor*);
void chgobicommon_playTurnSounds(Actor*);

extern u32 D_80800200_chgobicommon;
extern u32 D_80800210_chgobicommon;
extern u32 D_8080021C_chgobicommon;
extern u32 D_8080022C_chgobicommon;
extern u32 D_80800238_chgobicommon;
extern u32 D_80800244_chgobicommon;
extern u32 D_80800254_chgobicommon;
extern u32 D_80800264_chgobicommon;
extern u32 D_80800270_chgobicommon;

void chgobicommon_playAnimationSounds(Actor* arg0)
{
	s32 temp_v0;

	temp_v0 = actor_getAnimIndex(arg0);
	switch (temp_v0)
	{
		case 0x221:
			chgobicommon_playLandingSounds(arg0);
			return;
		case 0x222:
			chgobicommon_playRunningSounds(arg0);
			return;
		case 0x223:
			chgobicommon_playTurnSounds(arg0);
			return;
	}
}

void chgobicommon_playLandingSounds(Actor* arg0)
{

	_subaddieaudioquick_playAtAnimTimes(arg0, arg0->position, &D_8080021C_chgobicommon, &D_80800244_chgobicommon);
	_subaddieaudioquick_playAtAnimTimes(arg0, arg0->position, &D_8080022C_chgobicommon, &D_80800254_chgobicommon);
	if (func_800C0638() == 0)
	{
		_subaddieaudioquick_playAtAnimTime(arg0, arg0->position, &D_80800238_chgobicommon, 0.03f);
	}
}
void chgobicommon_playRunningSounds(Actor* arg0)
{

	if (func_800C0638() == 0)
	{
		_subaddieaudioquick_playAtAnimTimes(arg0, arg0->position, &D_80800264_chgobicommon, &D_80800270_chgobicommon);
	}
	_subaddieaudioquick_playAtAnimTime(arg0, arg0->position, &D_80800200_chgobicommon, 0.26f);
	_subaddieaudioquick_playAtAnimTime(arg0, arg0->position, &D_80800210_chgobicommon, 0.41f);
	_subaddieaudioquick_playAtAnimTime(arg0, arg0->position, &D_80800200_chgobicommon, 0.55f);
	_subaddieaudioquick_playAtAnimTime(arg0, arg0->position, &D_80800200_chgobicommon, 0.62f);
}

void chgobicommon_playTurnSounds(Actor* arg0)
{
	_subaddieaudioquick_playAtAnimTime(arg0, arg0->position, &D_80800200_chgobicommon, 0.65f);
	_subaddieaudioquick_playAtAnimTime(arg0, arg0->position, &D_80800210_chgobicommon, 0.0f);
}