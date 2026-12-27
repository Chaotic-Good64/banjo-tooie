#include "gc/newpause.h"
#include "gl/dbstring.h"
#include "fx/kern.h"
#include "core1/1E2F380.h"
#include "core2/1E91790.h"
#include "core2/1EAD060.h"
#include "core2/1EC2350.h"
#include "core2/1EC3810.h"
#include "core2/1ED4E30.h"
#include "core2/1ED68A0.h"
#include "core2/1E99980.h"
#include "core2/1EABAC0.h"
#include "core2/1ED3900.h"
#include "core1/1E2D890.h"
#include "core2/1E691A0.h"
#include "core2/1E82660.h"
#include "core2/1E9A960.h"
#include "core2/1EA78C0.h"
#include "core2/1EA0690.h"
#include "core2/1EA9160.h"
#include "core2/1EAAD80.h"
#include "core2/1EAF950.h"
#include "core2/1EB5E70.h"
#include "core2/1EB2840.h"
#include "core2/1EB45C0.h"
#include "core2/1EBB4F0.h"
#include "core2/1ED3900.h"
#include "core2/1EB3750.h"

#include "gc/level.h"
#include "gc/audiolist.h"


extern PauseOption D_80802070_gcnewpause[];
extern void* D_808021CC_gcnewpause;
extern void* D_808021E4_gcnewpause;

extern TotalsFlags D_808020A8_gcnewpause[];
extern InventoryDisplay D_808020D8_gcnewpause[];
extern s8 D_80802124_gcnewpause[];
extern s8 D_80802125_gcnewpause;
extern MemorySetupStruct D_80802126_gcnewpause[];
extern s8 D_8080212E_gcnewpause;
extern ItemCountDisplay D_80802130_gcnewpause[];
extern AbilityTracking D_8080215C_gcnewpause[];
extern unk80802190 D_80802190_gcnewpause[6];
extern u8 D_808021B4_gcnewpause[12];
extern void* D_808021C0_gcnewpause;
extern u8 D_8012762D;
extern s8 D_80802072_gcnewpause;

//Setup Pause Menu
PauseState* gcnewpause_create(u32 arg0)
{
	u8 dummy[0x8];
	PauseState* pauseMemory;
	s8* var_0;
	u32 index;
	pauseMemory = heap_alloc(_gcnewoption_getSize() + 0x30);
	bzero(pauseMemory, 0x30);
	pauseMemory->unkC = arg0;
	gcnewpause_setPage(pauseMemory, 1U);
	pauseMemory->HeaderAndButtonOffset += *D_80802124_gcnewpause;
	pauseMemory->HeaderAndButtonOffset += D_80802125_gcnewpause;
	index = 0;
	do
	{
		pauseMemory->HeaderAndButtonOffset += D_80802126_gcnewpause[index].a1;
		pauseMemory->HeaderAndButtonOffset += D_80802126_gcnewpause[index].a2;
		pauseMemory->HeaderAndButtonOffset += D_80802126_gcnewpause[index].a3;
		pauseMemory->HeaderAndButtonOffset += D_80802126_gcnewpause[index].a4;
		index++;
		var_0 = (&D_80802126_gcnewpause[index].a1);
	} while (&D_8080212E_gcnewpause != var_0);

	return pauseMemory;
}

//Close and Free Pause Menu
void gcnewpause_free(PauseState* a0)
{
	gcnewpause_setPage(a0,0x4);
	heap_free(a0);
}

//Functionality update
u32 gcnewpause_update(PauseState* pauseMenu) {
	u32 PageHeaderState;
	u32 F2COutput;
	f32 joystick[2]; //X and Y of the Joystick I tried a struct but this matched better

	hud_updateItems();
	func_800C0438();
	func_800E8A68();
	switch (pauseMenu->PageIndex - 0x1)
	{
	case 0x0: //Startup Change Page to Main Page
		gcnewpause_setPage(pauseMenu, 0x2);
		break;
	case 0x1: //Main Page
		if (controller_getStartFramesIfReady(pauseMenu->unkC) == 1 && _gcnewoption_enterSelectionState(&pauseMenu->optionState, 0x1) != 0)
		{
			pauseMenu->unk3 = 0;
		}
		if (pauseMenu->unkE != 0 && timer_reachedZero(&pauseMenu->Timer) != 0)
		{
			gcnewpause_advanceConfirmText(pauseMenu, &pauseMenu->optionState);
		}
		gcnewpause_drawItemCount(pauseMenu, pauseMenu->unk3);
		_gcnewoption_update(&pauseMenu->optionState);
		break;
	case 0x2: //Totals Pages
		controller_getStick(pauseMenu->unkC, &joystick);
		timer_reachedZero(&pauseMenu->Timer);
		if (pauseMenu->SoundEffectTimerPageOpen != 0)
		{
			pauseMenu->SoundEffectTimerPageOpen--;
			if (pauseMenu->SoundEffectTimerPageOpen == 0)
			{
				_gcaudiolist_playAtVolume(0x2, 0x4650);
			}
		}
		if (pauseMenu->CanExitPage == 0 && pauseMenu->unk3 == 1)
		{
			if (controller_getStartFramesIfReady(pauseMenu->unkC) == 1)
			{
				func_808015F8_gcnewpause(pauseMenu, 0x1);
			}
			else
			{
				if (controller_getButtonFrames(pauseMenu->unkC, 1) == 1)
				{
					func_808015F8_gcnewpause(pauseMenu, 0x0);
				}
				else
				{
					if (pauseMenu->CanMoveLeft != 0 && joystick[0] < (-0.75f) && pauseMenu->Timer == 0)
					{
						gcnewpause_beginPageMovement(pauseMenu, -1);
					}
					else if (pauseMenu->CanMoveRight != 0 && 0.75f < joystick[0] && pauseMenu->Timer == 0)
					{
						gcnewpause_beginPageMovement(pauseMenu, 1);
					}
				}
			}
		}

		PageHeaderState = gcnewpause_updatePageHeader(pauseMenu, pauseMenu->SubPage, (pauseMenu->CanExitPage == 0 && pauseMenu->unk3 == -1) ? 1 : pauseMenu->unk3);

		gcnewpause_updateIndicators(pauseMenu);
		F2COutput = gcnewpause_drawCollectables(pauseMenu, pauseMenu->SubPage, pauseMenu->unk3);
		if (pauseMenu->CanExitPage == 0 && pauseMenu->unk3 == -1 && F2COutput == 0)
		{
			pauseMenu->unk3 = 0;
			pauseMenu->CanMoveLeft = pauseMenu->CanMoveRight = 0;
			F2COutput = 1;
			_gcaudiolist_playAtVolume(5, 0x4650);
		}
		if (F2COutput == 0)
		{
			if (PageHeaderState == 0)
			{
				if (pauseMenu->CanExitPage != 0)
				{
					gcnewpause_setSubPage(pauseMenu, gcnewpause_findUnlockedSubPage(pauseMenu->SubPage, pauseMenu->CanExitPage));
					pauseMenu->CanExitPage = 0;
					pauseMenu->unk3 = 1;
					pauseMenu->Timer = 0.2f;
					_gcaudiolist_playAtVolume(2, 0x4650);
					break;
				}
				else
				{
					if (pauseMenu->unk4 != 0)
					{
						pauseMenu->ExitType = 1;
						break;
					}
					else
					{
						gcnewpause_setPage(pauseMenu, 2);
					}
				}

			}
			else
			{
				break;
			}
		}
		else
		{
			break;
		}
		break;

	case 0x4:
		gcnewpause_updateGameOverFade(pauseMenu);
		if (timer_reachedZero(&pauseMenu->Timer) != 0)
		{
			pauseMenu->GameOverFadingIn = 0;
			comusic_fadeTrack(0x12, 0, 0xc8);
			comusic_stopTrackWhenSilent(0x12);
			game_setMapTransitionWithStyle(1, 0);
			pauseMenu->ExitType = 2;
			_gcfrontend_clearSaveSlot();
			break;
		}
		break;
	default:
		if (controller_getStartFramesIfReady(pauseMenu->unkC) == 1)
		{
			pauseMenu->ExitType = 1;
		}
	case 0x3:
		break;
	}
	return ((pauseMenu->ExitType ^ 1) == 0);
}
//Draw UI
void gcnewpause_draw(GraphicsBuffers* arg0, PauseState* pauseMenu)
{
	u8 temp_v0;

	temp_v0 = pauseMenu->PageIndex;
	switch (temp_v0)
	{
	case 2: //Draw Options
		_gcnewoption_draw(&pauseMenu->optionState, arg0);
		break;
	case 5: //Draw Gameover
		gcnewpause_drawGameOver(pauseMenu, arg0);
		break;
	}
	gcnewpause_drawIndicators(pauseMenu, arg0);
	gcnewpause_drawPageHeader(pauseMenu, arg0);
}

//Change Page
void gcnewpause_setPage(PauseState* pauseMenu, u32 targetPage) 
{

	if (targetPage != pauseMenu->PageIndex) //Ensure our current page is not the target page
	{
		switch (pauseMenu->PageIndex)  //This handles destroying stuff from specific pages
		{
		case 2: //Main Option Page
			gcnewpause_drawItemCount(pauseMenu, 0U);
			_gcnewoption_free(&pauseMenu->optionState);
			break;
		case 3: //Any Totals Page
			_gldbstring_free(0x1864U);
			pauseMenu->textPointer = NULL;
			gcnewpause_freeIndicators(pauseMenu);
			break;
		}
		switch (targetPage) {
		case 1: //Setup Page
			comusic_fadeInactiveTracksWithMode(0, 0x7D0, 2);
			comusic_addSoundCategory(1);
			comusic_playPauseMenuTrack(0x24);
			gcnewpause_updateHudItems(1.1f);
			gcdialog_incrementYPositionModifier();
			rumble_stopAll();
			if (game_isReplayMinigame() != 0)
			{
				pauseMenu->ActivePauseMenuVariant = 4;
			}
			else if (game_isMultiplayer() != 0)
			{
				if (gcbound_getViewportCount() == 1)
				{
					pauseMenu->ActivePauseMenuVariant = 5;
				}
				else
				{
					pauseMenu->ActivePauseMenuVariant = 6;
				}
			}
			else
			{
				pauseMenu->ActivePauseMenuVariant = 0;
				if (gcnewpause_hasPauseInventory((s32)pauseMenu) != 0)
				{
					pauseMenu->ActivePauseMenuVariant += 1;
				}
				if (gcnewpause_hasCollectedJinjo((u32)pauseMenu) != 0)
				{
					pauseMenu->ActivePauseMenuVariant += 2;
				}
			}
			break;
		case 2: //Main Option Page
			gcnewpause_setupOptions(pauseMenu);
			pauseMenu->unk3 = *(&D_80802072_gcnewpause + (pauseMenu->ActivePauseMenuVariant * 8));
			break;
		case 3: //Totals Page
			pauseMenu->unk3 = 1;
			pauseMenu->CanExitPage = 0;
			pauseMenu->Timer = 0.2f;
			gcnewpause_loadPageTitle(pauseMenu);
			gcnewpause_createIndicators(pauseMenu);
			_gcaudiolist_playAtVolume(4U, 0x4650U);
			pauseMenu->SoundEffectTimerPageOpen = 0xB;
			break;
		case 4: //Close Pause Menu
			func_800FECB8(1);
			switch (pauseMenu->ExitType)
			{
			case 1:
				gcdialog_decrementYPositionModifier();
				gcnewpause_updateHudItems(0.9f);
				comusic_fadeInactiveTracksWithMode(-1, 0x7D0, 2);
				comusic_stopPauseMenuTrack();
				break;
			case 2:
			case 3:
			case 4:
				comusic_fadeInactiveTracksWithMode(-1, 0x7D0, 2);
				comusic_stopPauseMenuTrack();
				comusic_stopTracks();
				break;
			}
			break;
		case 5: //GameOver
			pauseMenu->Timer = 5.0f; //Set The amount of time in seconds to wait before the grunty fade out
			comusic_fadeTrack(0x24, 0, 0x7D0);
			comusic_stopTrackWhenSilent(0x24);
			soundEffect_play(0x12);
			gcnewpause_startGameOverFade(pauseMenu);
			break;
		}
		pauseMenu->PageIndex = (u8)targetPage;
	}
}
//Callback Function for interfacing with option menu
void gcnewpause_selectOption(u32 arg0, OptionState* arg1, u32 arg2, u32 arg3)
{
	PauseState* pauseMenu;

	pauseMenu = (PauseState*)(((u8*)arg1) - 0x30);
	switch (arg3)
	{
	case 0: //Setup Option Text
		gcnewpause_selectOptionAction(pauseMenu, arg1);
		break;

	case 3: //Execute Button Function
		gcnewpause_dispatchMainOption(pauseMenu, arg1, arg2);
		break;

	case 4: //Handle any Are You Sure Popups/Start Closing Options Page
		if ((D_80802070_gcnewpause[pauseMenu->ActivePauseMenuVariant].options[arg2].AreYouSure == 0) || (pauseMenu->unkE != 0))
		{
			if (_gcnewoption_enterSelectionState(arg1, 0))
			{
				if ((pauseMenu->unkE) == pauseMenu->unk11)
				{
					_gcaudiolist_play(6);
				}

				pauseMenu->unk3 = 0;
				pauseMenu->unkE = 0;
			}
		}
		else //If we have a confirmation warning
			if (_gcnewoption_enterCloseState(arg1, 0) != 0)
			{
				if (D_80802070_gcnewpause[pauseMenu->ActivePauseMenuVariant].options[arg2].Function == 2)
				{
					func_800FC6B0(0xE);
					game_savePendingProgress();
				}
				pauseMenu->LastOptionSelected = arg2;
				pauseMenu->unkE = 7;
				gcnewpause_advanceConfirmText(pauseMenu, &pauseMenu->optionState);
			}
		break;

	case 5: //Press B to Go Back
		if ((pauseMenu->unkE == 0))
		{
			if ((_gcnewoption_enterSelectionState(arg1, 1) != 0)) 
			{
				pauseMenu->unk3 = 0;
			}
		}
		else
		{
			if (_gcnewoption_enterCancelState(arg1) != 0)
			{
				if (pauseMenu->unkE == ((u8)pauseMenu->unk11))
				{
					_gcaudiolist_play(7);
				}
				pauseMenu->unkE = 0;
				_gcnewoption_setOptionText(arg1, arg2, D_80802070_gcnewpause[pauseMenu->ActivePauseMenuVariant].options[arg2].Text);
			}
		}
		break;

	case 2: //Try and Close Pause Menu
		pauseMenu->ExitType = 1;
		break;

	}

}

void gcnewpause_setupOptions(PauseState* pauseMenu) 
{
	s32 i;
	s32 optionSize;
	s32 menuVariant;
	Option* options;

	bzero(&pauseMenu->optionState, _gcnewoption_getSize());
	_gcnewoption_init(&pauseMenu->optionState, _gcnewpause_selectOption, 0U, D_80802070_gcnewpause[pauseMenu->ActivePauseMenuVariant].unk1, 0);
	_gcnewoption_setMode(&pauseMenu->optionState, 2U);
	optionSize = D_80802070_gcnewpause[pauseMenu->ActivePauseMenuVariant].Size;
	options = D_80802070_gcnewpause[pauseMenu->ActivePauseMenuVariant].options;
	_gcnewoption_setOptionCount(&pauseMenu->optionState, optionSize);
	_gcnewoption_setTotalOptionCount(&pauseMenu->optionState, optionSize);
	_gcnewoption_setController(&pauseMenu->optionState, pauseMenu->unkC);

	for (i = 0; i < optionSize; i++) 
	{
		// @fake to swap s0 and s1
		if ((!pauseMenu->ActivePauseMenuVariant) && (!pauseMenu->ActivePauseMenuVariant)) {}
		_gcnewoption_setOptionTextId(&pauseMenu->optionState, i, options[i].Icon);
	}
	_gcnewoption_entrypoint_36(&pauseMenu->optionState);
	menuVariant = pauseMenu->ActivePauseMenuVariant;

	if ((menuVariant != 5) && (menuVariant == 6)) 
	{
		unk80802190 sp5C[6] = D_80802190_gcnewpause;
		u8 sp50[12] = D_808021B4_gcnewpause;
		s32 s1;
		s32 a0;

		a0 = _gcstatusDll_getPlayerCount();
		a0 = sp50[pauseMenu->unkC * 3 + a0 - 2];
		i = sp5C[a0].unk0;
		s1 = sp5C[a0].unk2;

		if (sp5C[a0].unk4 != 0) 
		{
			_gcnewoption_entrypoint_49(&pauseMenu->optionState, 1U);
		}

		_gcnewoption_setLayout(&pauseMenu->optionState, i, s1, 0x14U, 0.6f, 0.6f);
		pauseMenu->ConfirmTextStart = 5;
		pauseMenu->unk11 = 5;
		pauseMenu->ConfirmTextEnd = 8;
	}
	else 
	{
		_gcnewoption_setLayout(&pauseMenu->optionState, 0x3C, 0x25, 0x1AU, 0.65f, 0.99f);
		pauseMenu->ConfirmTextStart = 5;
		pauseMenu->unk11 = 6;
		pauseMenu->ConfirmTextEnd = 7;
	}
	_gcnewoption_setTransitionDelay(&pauseMenu->optionState, 0.1f);
	_gcnewoption_start(&pauseMenu->optionState);
}

void gcnewpause_selectOptionAction(PauseState* arg0, OptionState* arg1) 
{
	s32 index;
	Option* options;
	u8 var_s1;
	s32 size;
	size = D_80802070_gcnewpause[arg0->ActivePauseMenuVariant].Size;
	options = D_80802070_gcnewpause[arg0->ActivePauseMenuVariant].options;
	index = 0;
	for (index; index < size; index++)
	{
		_gcnewoption_setOptionText(arg1, index, options[index].Text);
	}
	_gcnewoption_setSelection(arg1, arg0->LastOptionSelected);
}

//Execute Button Function
void gcnewpause_dispatchMainOption(PauseState* pauseMenu, OptionState *arg1, s32 selectedOption)
{
	Option* new_var;
	new_var = D_80802070_gcnewpause[pauseMenu->ActivePauseMenuVariant].options;
	switch (new_var[selectedOption].Function)
	{
	case 0: //Return
		pauseMenu->ExitType = 1;
		break;

	case 1: //Open a Totals Page
		gcnewpause_setSubPage(pauseMenu, (new_var[selectedOption].SubOption < 0xE) ? (new_var[selectedOption].SubOption) : (gcnewpause_findCurrentSubPage()));
		gcnewpause_setPage(pauseMenu, 3U);
		break;

	case 2: //Game Over
		gcnewpause_setPage(pauseMenu, 5U);
		break;

	case 3: //Restart Game
		pauseMenu->ExitType = 3;
		_gcfrontend_resetAction();
		break;

	case 4: //Back to File Select
		pauseMenu->ExitType = 4;
		_gcfrontend_resetCollectedJiggies();
		break;

	}

	pauseMenu->LastOptionSelected = (u8)selectedOption;
}

void gcnewpause_updateHudItems(f32 a0) 
{
	sfxsource_setSoundListPitch(a0);
	func_800C4AF0(NULL, &D_808021C0_gcnewpause);
}

//Draw Main Screen Non Option UI
void gcnewpause_drawItemCount(PauseState* pauseMenu, u32 a1)
{
	gcnewpause_drawInventoryItems(0xC,0x7,a1,0x0);
	//Show Health
	activePlayer_setHealthHudVisible(a1);
	//Show Air
	meter_updateAirHudVisibility(a1);
	if (a1 != 0)
	{
		//Display the Jiggy Value
		hud_setItemValue(0xD6, collectable_getCollected(TYPE_1_JIGGY),0);
		//Display Note Value
		hud_setItemValue(0xD0, collectable_getCollected(TYPE_6_NOTE),0);
	}
	else
	{
		//Hide Jiggy UI Immediately
		hud_hideItem(0xD6);
		//Hide Note UI Immediately
		hud_hideItem(0xD0);
	}
}


s32 gcnewpause_drawInventorySummary(PauseState* arg0, u32 arg1)
{
	s32 sp24;
	s32 sp20;
	s32 temp_v0;
	sp24 = gcnewpause_drawInventoryItems(0U, 0xCU, arg1, 1U);
	temp_v0 = inventory_getValue(0x54);
	sp20 = temp_v0;
	if ((temp_v0 != 0) && (gcnewpause_animateIconCount((u32)sp20, 0x2F, hud_getItemIcon(inventory_getFlagId(0x54)), 5U, arg1) != 0))
	{
		sp24 = 1;
	}
	return sp24;
}

s32 gcnewpause_drawCollectables(PauseState* arg1, u32 arg2, u32 arg3)
{
	s32 temp;
	PauseState* new_var;
	switch (arg2)
	{
		new_var = arg1;

	case 0:
		return gcnewpause_drawInventorySummary(arg1, arg3);

	case 1:
		return gcnewpause_drawJinjoCounts(arg3);
	case 2:
		return gcnewpause_drawInventoryTotals(arg3);
	default:
		return gcnewpause_drawLevelTotals(gcnewpause_getLevelForSubPage(arg2), arg3);
	}
}

s32 gcnewpause_drawJinjoCounts(u32 arg0) {
	s32 temp_s2;
	s32 temp_s3;
	s32 var_s3 = 0;
	u32 temp_v0;
	u32 index;

	var_s3 = 0;
	for (index = 0; index != 9; index++)
	{
		if (1) {}
		temp_v0 = collectable_getNumJinjoCollectedColor(index);
		if (temp_v0 != 0)
		{
			temp_s2 = hud_getItemIcon(index + 0xE1);
			if (gcnewpause_animateCollectableCount(temp_v0, collectable_getNumJinjoOfColor(index), index + 0x11, temp_s2, 1, arg0) != 0)
			{
				var_s3 = 1;
			}
		}
	}
	return var_s3;
}

//Display the Inventory Counts For Ability Dependent Items
s32 gcnewpause_drawInventoryItems(s32 a0, s32 a1, u32 a2, u32 a3)
{
	s32 temp_s0;
	s32 temp_v0_2;
	u32 temp_v0_3;
	u32 new_var;
	s32 index;
	u8 temp_a0;
	u8 temp_s3;
	u32 ret;
	ret = a0 + a1;
	ret = 0;
	
	for (index = a0; index < (a0 + a1); index++)
	{
		if ((D_808020D8_gcnewpause[index].AbilityID != 0x3C) && (ability_getValue(D_808020D8_gcnewpause[index].AbilityID) == 0))
		{
			continue;
		}
		new_var = inventory_getValue(D_808020D8_gcnewpause[index].PropID);
		if (a3 != 0)
		{
			if (new_var == 0)
			{
				continue;
			}
		}
		temp_s3 = D_808020D8_gcnewpause[index].uiPosition;
		temp_v0_2 = inventory_getFlagId(D_808020D8_gcnewpause[index].PropID);
		temp_s0 = hud_getItemIcon(temp_v0_2);
		temp_v0_3 = func_800D28E8(temp_v0_2);
		if (temp_v0_3 == 1)
		{
			if (gcnewpause_animateCollectableCount(new_var, inventory_getCapacity(D_808020D8_gcnewpause[index].PropID), temp_s3, temp_s0, 1, a2) != 0)
			{
				ret = 1;
				continue;
			}
		}
		else
			if (gcnewpause_animateIconCount(new_var, temp_s3, temp_s0, temp_v0_3, a2) != 0)
			{
				ret = 1;
			}
	}

	
	return ret;
}

//Try and go to the subpage for the current level when opening view totals
u32 gcnewpause_findCurrentSubPage(void)
{
	TotalsFlags* var_v0;
	s32 var_v1;
	s32 temp_v0;
	s32 var_a0;
	u32 var_a1;

	temp_v0 = map_getCurrent();
	if ((temp_v0 == MAP_D0_CHUFFYS_CAB) || (temp_v0 == MAP_121_INSIDE_CHUFFY_WAGON))
	{
		var_a1 = _chchuffycont_setCameraSection();
	}
	else
	{
		var_a1 = D_8012762D;
	}
	var_a0 = 0;
	var_v1 = D_808020A8_gcnewpause[var_a0].unk1;
	while (D_808020A8_gcnewpause[var_a0].unk1 != 0)
	{
		if (var_a1 == D_808020A8_gcnewpause[var_a0].unk1)
		{
			break;
		}
		var_a0++;
	}
	return D_808020A8_gcnewpause[var_a0].SubPage;
}

u8 gcnewpause_stepSlideOffset(s16* a0, u8* a1, u32 a2) {
	u8 temp_t1;
	u8 var_v1;

	var_v1 = 1;
	if (a2 == 1)
	{
		if (*a1 < 0xAU)
		{
			*a0 += D_80802124_gcnewpause[*a1];
			*a1 += 1;
		}
	}
	else if (*a1 > 0)
	{
		temp_t1 = *a1 - 1;
		*a1 = temp_t1;
		*a0 -= D_80802124_gcnewpause[temp_t1 & 0xFF];
	}
	else
	{
		var_v1 = 0;
	}
	return var_v1;
}
//Draw Page Titles
void gcnewpause_drawPageHeader(PauseState* pauseMenu, GraphicsBuffers* a1)
{
	if (pauseMenu->DrawPageHeader != 0)
	{
		_fxkern_resetTextScale();
		graphics_setTextPattern(0xC28);
		_fxkern_drawTextCentered(a1,pauseMenu->pageTitleOffset+0x20, _gldbstring_getLine((u32 *)pauseMenu->textPointer, pauseMenu->SubPage));
	}
	return;
}

u8 gcnewpause_updatePageHeader(PauseState* pauseMenu, u32 a1,u32 a2)
{
	pauseMenu->DrawPageHeader = gcnewpause_stepSlideOffset((&(pauseMenu->pageTitleOffset)), &(pauseMenu->MovePageHeaderTrigger), a2);
	return pauseMenu->DrawPageHeader;
}

void gcnewpause_createIndicators(PauseState* pauseMenu) 
{
	s16 temp_t7;
	u8 temp_v0;
	u8 temp_v0_2;

	temp_v0 = func_800E8B74(0xB59);
	pauseMenu->ShowBButton = temp_v0;
	func_800E8D28(temp_v0, 0.6f);
	func_800E8D5C(pauseMenu->ShowBButton, &D_808021CC_gcnewpause, 3);
	temp_v0_2 = func_800E8B74(0xB57);
	pauseMenu->JoystickIndicator = temp_v0_2;
	func_800E8D28(temp_v0_2, 0.8f);
	func_800E8D5C(pauseMenu->JoystickIndicator, &D_808021E4_gcnewpause, 3);
	pauseMenu->MoveRightJoystickTrigger = 0;
	pauseMenu->MoveLeftJoystickTrigger = 0;
	temp_t7 = -pauseMenu->HeaderAndButtonOffset;
	pauseMenu->RightJoystickPos = temp_t7;
	pauseMenu->LeftJoystickPos = temp_t7;
	pauseMenu->B_Button_Pos = temp_t7;
	pauseMenu->MoveBButtonTrigger = 0;
}

void gcnewpause_drawIndicators(PauseState* pauseMenu, GraphicsBuffers* arg1)
{
	Coords2D sp30;
	ImageStruct* imageData;
	s32 sp28;
	s32 pad;

	if (pauseMenu->ShowBButton != 0)
	{
		sp30.x = 0x260;
		sp30.y = (-pauseMenu->B_Button_Pos * 4) + 0x340;
		imageData = asset_load(ASSET_B59_SPRITE_B_BUTTON);

		sp28 = func_800E8C58(pauseMenu->ShowBButton);
		draw_2D_Image(arg1, imageData, sp28, &sp30);
	}

	if (pauseMenu->JoystickIndicator != 0)
	{
		imageData = asset_load(ASSET_B57_SPRITE_ANALOG_STICK);
		sp28 = func_800E8C58(pauseMenu->JoystickIndicator);

		sp30.x = 0x78;
		sp30.y = (-pauseMenu->LeftJoystickPos * 4) + 0x340;
		draw_setImageSize(imageData->unk8 * -4, imageData->unkA * 4);
		draw_2D_Image(arg1, imageData, sp28, &sp30);

		sp30.x = 0x448;
		sp30.y = (-pauseMenu->RightJoystickPos * 4) + 0x340;
		draw_2D_Image(arg1, imageData, sp28, &sp30);
	}
}

void gcnewpause_freeIndicators(PauseState* pauseMenu)
{
	if (pauseMenu->ShowBButton != 0)
	{
		func_800E8C08(pauseMenu->ShowBButton);
		pauseMenu->ShowBButton = 0;
	}
	if (pauseMenu->JoystickIndicator != 0)
	{
		func_800E8C08(pauseMenu->JoystickIndicator);
		pauseMenu->JoystickIndicator = 0;

	}
}

void gcnewpause_updateIndicators(PauseState* pauseMenu)
{
	s32 a2; 
	if (pauseMenu->unk3 != 0 || pauseMenu->CanExitPage != 0)
    {
        a2 = 1;
    }
    else
    {
        a2 = 0;
    }
	gcnewpause_stepSlideOffset(&(pauseMenu->B_Button_Pos), &(pauseMenu->MoveBButtonTrigger), a2);
	gcnewpause_stepSlideOffset(&(pauseMenu->LeftJoystickPos), &(pauseMenu->MoveLeftJoystickTrigger), pauseMenu->CanMoveLeft);
	gcnewpause_stepSlideOffset(&(pauseMenu->RightJoystickPos), &(pauseMenu->MoveRightJoystickTrigger), pauseMenu->CanMoveRight);
}

void func_808015F8_gcnewpause(PauseState* pauseMenu, u32 a1)
{
	pauseMenu->unk4 = a1;
	pauseMenu->unk3 = -1;
	pauseMenu->SoundEffectTimerPageOpen = 0x0;
	_gcaudiolist_playAtVolume(0x3, 0x4650);
}

void gcnewpause_beginPageMovement(PauseState* pauseMenu,u32 a1)
{
	pauseMenu->CanExitPage = a1;
	pauseMenu->unk3 = -1;
	pauseMenu->SoundEffectTimerPageOpen = 0x0;
	_gcaudiolist_playAtVolume(0x3, 0x4650);
}

//Setup the File for the Page titles
void gcnewpause_loadPageTitle(PauseState* pauseMenu)
{
	pauseMenu->textPointer=_gldbstring_load(pauseMenu->textPointer, 0x1864);
	pauseMenu->pageTitleOffset = -pauseMenu->HeaderAndButtonOffset;
	pauseMenu->MovePageHeaderTrigger = 0;
}

//Get the level for the subpage
s32 gcnewpause_getLevelForSubPage(s32 a0)
{
	u32 index;
	for (index=0;D_808020A8_gcnewpause[index].unk1 != 0; index++)
	{
		if (D_808020A8_gcnewpause[index].SubPage == a0)
		{
			break;
		}
	}
	return D_808020A8_gcnewpause[index].unk1;
}
//Can See Totals Page For a Given Level
s32 gcnewpause_isSubPageUnlocked(s32 a0)
{
	return _gclevel_isLevelComplete(gcnewpause_getLevelForSubPage(a0));
}
//Return the subpage you can go to when trying to go to a page from a direction
s32 gcnewpause_findUnlockedSubPage(s32 subPage, s32 movementDirection) {
	s32 temp_v0;
	s32 var_s0;

	temp_v0 = subPage + movementDirection;
	var_s0 = temp_v0;

	if (movementDirection < 0) //Moving Left
	{

		for (var_s0; var_s0 >= 3; var_s0--)
		{
			if (gcnewpause_isSubPageUnlocked(var_s0) != 0)
			{
				break;
			}
		}
		if (var_s0 < 2) //Check if the next page would be 0x2 and return the current page which indicates you cannot go in that direction
		{
			var_s0 = subPage;
		}
	}
	else if (movementDirection > 0) //Moving Right
	{
		for (var_s0; var_s0 < 0xE; var_s0++)
		{
			if (gcnewpause_isSubPageUnlocked(var_s0) != 0) //If we can access the next level page, break
			{
				break;
			}

		}
		if (var_s0 == 0xE) //Check if the next page would be 0xE and return the current page which indicates you cannot go in that direction
		{
			var_s0 = subPage;
		}
	}
	return var_s0;
}

//Set Subpage
void gcnewpause_setSubPage(PauseState* pauseMenu, u32 subPageTarget)
{
	u32 temp;
	temp = subPageTarget;
	pauseMenu->SubPage = subPageTarget & 0xff;
	if ((pauseMenu->SubPage == 0) || (pauseMenu->SubPage == 1)) //If we're on the Objects and Items Page/Jinjo Page disable the left/right movement
	{
		pauseMenu->CanMoveRight = 0;
		pauseMenu->CanMoveLeft = 0;
	}
	else //Check if we can move in either direction and enable the left/right movement if we can
	{
		pauseMenu->CanMoveLeft = (gcnewpause_findUnlockedSubPage(pauseMenu->SubPage, -1) != pauseMenu->SubPage);
		pauseMenu->CanMoveRight = (gcnewpause_findUnlockedSubPage(pauseMenu->SubPage, 1) != pauseMenu->SubPage);
	}
}

//Draw Item Counts for Level Pages
s32 gcnewpause_animateCollectableCount(u32 arg0, u32 arg1, s32 arg2, s32 arg3, s32 arg4, u32 arg5) 
{
	if (arg5 == 1) {
		if (arg1 != 0) {
			hud_setItemCount(arg2, arg1);
			hud_assignItemSlot(arg0, (s32)arg2, (s32)arg3, (u32)arg4);
			return 1;
		}
		hud_updateItemIcon((s32)arg2, (s32)arg3);
		return 1;
	}
	if (arg5 == -1U) {
		hud_updateItemIcon((s32)arg2, (s32)arg3);
		return hud_isItemHidden((s32)arg2, (s32)arg3) == 0;
	}
	hud_hideItemSlot((s32)arg2, (s32)arg3);
	return hud_isItemActive((s32)arg2, (s32)arg3) == 1;
}

//Draw Game Totals Inventory Items UI and the timer on non level pages
s32 gcnewpause_animateIconCount(u32 arg0, s32 arg1, s32 arg2, u32 arg3, u32 arg4) 
{
	if (arg4 == 1) {
		hud_assignItemSlot(arg0, arg1, arg2, arg3);
		return 1;
	}
	if (arg4 == -1) {
		hud_updateItemIcon((s32)arg1, (s32)arg2);
		return hud_isItemHidden((s32)arg1, (s32)arg2) == 0;
	}
	hud_hideItemSlot((s32)arg1, (s32)arg2);
	return hud_isItemActive((s32)arg1, (s32)arg2) == 1;
}

s32 gcnewpause_drawLevelTotals(u32 arg0, u32 arg1)
{
	u32 temp_s1;
	u32 temp_v0;
	u32 var_s5;
	u32 temp_a1;
	u32 index = 0;

	var_s5 = 0;
	while (D_80802130_gcnewpause[index].itemType != -1)
	{
		temp_s1 = collectable_getCollectedInLevel(D_80802130_gcnewpause[index].itemType, arg0);
		temp_a1 = collectable_getTotalInLevel(D_80802130_gcnewpause[index].itemType, arg0);
		if (((arg1 != 1) || (temp_s1 != 0)) && (gcnewpause_animateCollectableCount(temp_s1, temp_a1, D_80802130_gcnewpause[index].uiPosition, D_80802130_gcnewpause[index].itemIcon, 6, arg1) != 0))
		{
			var_s5 = 1;
		}
		index++;
	}
	if (gcnewpause_animateIconCount(itemscore_timeScores_get(arg0), 0x22, 0x1B, 4, arg1) != 0)
	{
		var_s5 = 1;
	}
	temp_v0 = gcnewpause_countUnlockedAbilities(arg0);
	temp_s1 = temp_v0;
	if (((arg1 != 1) || (temp_s1 != 0)) && (gcnewpause_animateCollectableCount(temp_s1, gcnewpause_countMoves((u32)arg0), 0x21, 0x1E, 6, arg1) != 0))
	{
		var_s5 = 1;
	}
	return var_s5;
}

//Show Game Total Values
s32 gcnewpause_drawInventoryTotals(u32 arg0) 
{
	s16 var_a0;
	s32 temp_v0_2;
	s32 var_s3;
	u32 temp_v0;
	u32 index = 0;

	var_s3 = 0;
	var_a0 = D_80802130_gcnewpause[index].itemType;
	while (D_80802130_gcnewpause[index].itemType != -1)
	{
		temp_v0 = collectable_getCollected(D_80802130_gcnewpause[index].itemType);

		if (temp_v0 != 0 && (gcnewpause_animateIconCount(temp_v0, D_80802130_gcnewpause[index].uiPosition, D_80802130_gcnewpause[index].itemIcon, 5U, (s32)arg0) != 0))
		{
			var_s3 = 1;
		}
		var_a0 = D_80802130_gcnewpause[index].itemType;
		index++;
	}
	if (gcnewpause_animateIconCount(itemscore_timeScores_getTotal(), 0x22, 0x1B, 4U, (s32)arg0) != 0)
	{
		var_s3 = 1;
	}
	temp_v0_2 = gcnewpause_countUnlockedAbilities(0);
	if ((temp_v0_2 != 0) && (gcnewpause_animateIconCount((u32)temp_v0_2, 0x21, 0x1E, 5U, (s32)arg0) != 0))
	{
		var_s3 = 1;
	}
	return var_s3;
}

//Get The Max Amount of Moves for a page
u32 gcnewpause_countMoves(u32 a0)
{
	u32 MoveCount = 0;
	u32 index = 0;
	while (D_8080215C_gcnewpause[index].SubPageToShow != -1)
	{
		if (a0 == 0x0 || D_8080215C_gcnewpause[index].SubPageToShow == a0)
		{
			MoveCount++;
		}
		index++;
	}
	return MoveCount;
}

//Get The Collected Moves for the Jamjars Fraction in the totals page
s32 gcnewpause_countUnlockedAbilities(s32 a0)
{
	s32 MoveCount = 0;
	u32 index = 0;
	while (D_8080215C_gcnewpause[index].SubPageToShow != -1)
	{
		if (a0 == 0x0||D_8080215C_gcnewpause[index].SubPageToShow == a0)
		{
			if (ability_getValue(D_8080215C_gcnewpause[index].AbilityId))
			{
				MoveCount++;
			}
		}
		index++;
	}
	return MoveCount;
}

//Set Gameover initial state
void gcnewpause_startGameOverFade(PauseState* pauseMenu)
{
	pauseMenu->GameOverTransparency = 0;
	pauseMenu->GameOverFadingIn = 0x1;
}

//Handle the Fade in/out speed of the gameover text
void gcnewpause_updateGameOverFade(PauseState* pauseMenu)
{
	f32 speed = time_getDelta();
	s16 temp_v0;
	if (pauseMenu->GameOverFadingIn != 0) {
		temp_v0 = pauseMenu->GameOverTransparency;
		if (temp_v0 < 0xFF) {
			pauseMenu->GameOverTransparency = temp_v0 + (speed * 200.0f);
		}
		temp_v0 = pauseMenu->GameOverTransparency;
		if (temp_v0 >= 0x100) {
			pauseMenu->GameOverTransparency = 0xFF;
		}
	}
	else {
		temp_v0 = pauseMenu->GameOverTransparency;
		if (temp_v0 > 0) {
			pauseMenu->GameOverTransparency = temp_v0 - (speed * 200.0f);
		}
		temp_v0 = pauseMenu->GameOverTransparency;
		if (temp_v0 < 0) {
			pauseMenu->GameOverTransparency = 0;
		}
	}
}

//Draw Gameover Text
void gcnewpause_drawGameOver(PauseState* pauseMenu,u32 a1)
{
	f32 coord[2];
	coord[0] = 152.0f;
	coord[1] = 171.0f;

	modelRender_setEnvAlpha(pauseMenu->GameOverTransparency);
	modelRender_drawOnScreen(a1, coord, 0.0f, 0.25f, 0, 1, asset_load(0x640));
}

//Handle Switching between are you sure and the button prompts
void gcnewpause_advanceConfirmText(PauseState* pauseMenu, OptionState* a1)
{
	pauseMenu->unkE = pauseMenu->unkE + 1;

	if (pauseMenu->unkE >= pauseMenu->ConfirmTextEnd)
	{
		pauseMenu->unkE = pauseMenu->ConfirmTextStart;
	}

	_gcnewoption_setOptionText(a1, pauseMenu->LastOptionSelected, pauseMenu->unkE);
	pauseMenu->Timer = 1.5f;
}

//Is there any inventory items between a0 and a1
s32 gcnewpause_hasInventoryItems(s32 a0, s32 a1)
{
	s32 s0 = 0;
	for (s0 = a0; s0 < a0 + a1;s0++)
	{
		if (inventory_getValue(D_808020D8_gcnewpause[s0].PropID) != 0)
		{
			return 0x1;
		}

	}
	return 0x0;
}

s32 gcnewpause_hasPauseInventory(s32 a0)
{
	return gcnewpause_hasInventoryItems(0,0xC);
}

//Check if any Jinjo is collected
u32 gcnewpause_hasCollectedJinjo(u32 a0)
{
	u32 s0;
	for (s0 = 0; s0 < 9; s0++)
	{
		if (collectable_getNumJinjoCollectedColor(s0) != 0)
		{
			return 0x1;
		}
	}
	return 0x0;
}
