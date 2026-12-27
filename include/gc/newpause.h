#ifndef __GC_NEWPAUSE_H__
#define __GC_NEWPAUSE_H__

#include "common.h"
#include "memory.h"
#include "maps.h"

#include "gc/newoption.h"

typedef struct {
	u8 PageIndex; //0x0
	u8 SubPage; //0x1
	u8 ExitType; //Flag for exiting the pause Menu
	s8 unk3;
	u8 unk4;
	u8 LastOptionSelected;//0x5
	s8 HeaderAndButtonOffset; //0x6
	s8 CanExitPage; //0x7
	f32 Timer; //Used for timing various pause menu events
	u8 unkC; //0xC
	s8 ActivePauseMenuVariant;//0xD
	u8 unkE;
	u8 SoundEffectTimerPageOpen;
	u8 ConfirmTextStart;
	u8 unk11;
	u8 ConfirmTextEnd;
	s8 unk13;
	u32* textPointer;//0x14
	s16 pageTitleOffset; //0x18
	u8 MovePageHeaderTrigger; //0x1A
	u8 DrawPageHeader; //0x1B
	u8 ShowBButton;//0x1C
	u8 JoystickIndicator;//0x1D
	u8 CanMoveLeft;//0x1E
	u8 CanMoveRight;//0x1F
	u8 MoveLeftJoystickTrigger;//0x20
	u8 MoveRightJoystickTrigger; //0x21
	u8 MoveBButtonTrigger; //0x22
	s8 unk23;
	s16 LeftJoystickPos; //0x24
	s16 RightJoystickPos; //0x26
	s16 B_Button_Pos; //0x28
	s16 GameOverTransparency; //0x2A
	s16 GameOverFadingIn; //0x2C
	u16 unk2E;
	OptionState optionState;
} PauseState;

typedef struct {
	s16 PropID;
	u8 uiPosition;
	u8 AbilityID;
} InventoryDisplay;

typedef struct {
	s16 unk1;
	s16 SubPage;
} TotalsFlags;

typedef struct {
	s16 itemType;
	s16 itemIcon;
	s16 uiPosition;
} ItemCountDisplay;

typedef struct {
	s8 SubPageToShow;
	u8 AbilityId;
} AbilityTracking;

typedef struct {
	s32 x;
	s32 y;
} Coords2D;

typedef struct {
	u16 Icon; //0x0
	u8 Text; //0x2
	u8 Function; //0x3
	u8 SubOption; //0x4
	u8 AreYouSure; //0x5
} Option;

//Information about a given pause menu state, how many options there are
typedef struct {
	s16 unk1;
	s8 unk3;
	u8 Size;
	Option* options;
} PauseOption;

typedef struct {
	s8 a1, a2, a3, a4;
} MemorySetupStruct;

// most likely xyz coords
typedef struct unk80802190 {
	s16 unk0;
	s16 unk2;
	s16 unk4;
} unk80802190;

PauseState* gcnewpause_create(u32 arg0);
PauseState* _gcnewpause_create(u32 arg0);
void gcnewpause_free(PauseState* a0);
void _gcnewpause_free(PauseState* a0);
u32 gcnewpause_update(PauseState* a0);
u32 _gcnewpause_update(PauseState* a0);
void gcnewpause_draw(GraphicsBuffers* arg0, PauseState* pauseMenu);
void _gcnewpause_draw(GraphicsBuffers* arg0, PauseState* pauseMenu);
void gcnewpause_selectOption(u32 arg0, OptionState* arg1, u32 arg2, u32 arg3);
void _gcnewpause_selectOption(u32 arg0, OptionState* arg1, u32 arg2, u32 arg3);

void gcnewpause_setPage(PauseState* a0, u32 a1);
void gcnewpause_setupOptions(PauseState*);
void gcnewpause_selectOptionAction(PauseState* arg0, OptionState* arg1);
void gcnewpause_dispatchMainOption(PauseState* pauseMenu, OptionState *arg1, s32 selectedOption);
void gcnewpause_updateHudItems(f32 a0);
void gcnewpause_drawItemCount(PauseState* a0, u32 a1);
s32 gcnewpause_drawInventorySummary(PauseState* arg1, u32);
s32 gcnewpause_drawCollectables(PauseState* arg1, u32 arg2, u32 arg3);
s32 gcnewpause_drawJinjoCounts(u32);
s32 gcnewpause_drawInventoryItems(s32 a0, s32 a1, u32 a2, u32 a3);
u32 gcnewpause_findCurrentSubPage(void);
u8 gcnewpause_stepSlideOffset(s16* a0, u8* a1, u32 a2);

void gcnewpause_drawPageHeader(PauseState* a0, GraphicsBuffers* a1);
u8 gcnewpause_updatePageHeader(PauseState* a0, u32 a1, u32 a2);
void gcnewpause_createIndicators(PauseState* pauseMenu);
void gcnewpause_drawIndicators(PauseState* pauseMenu, GraphicsBuffers* arg1);
void gcnewpause_freeIndicators(PauseState* pauseMenu);
void gcnewpause_updateIndicators(PauseState* pauseMenu);
void func_808015F8_gcnewpause(PauseState* pauseMenu, u32 a1);
void gcnewpause_beginPageMovement(PauseState* a0, u32 a1);
void gcnewpause_loadPageTitle(PauseState* pauseMenu);
s32 gcnewpause_getLevelForSubPage(s32 a0);
s32 gcnewpause_isSubPageUnlocked(s32 a0);
s32 gcnewpause_findUnlockedSubPage(s32, s32);
void gcnewpause_setSubPage(PauseState* pauseMenu, u32 arg1);
s32 gcnewpause_animateCollectableCount(u32 arg0, u32 arg1, s32 arg2, s32 arg3, s32 arg4, u32 arg5);
s32 gcnewpause_animateIconCount(u32 arg0, s32 arg1, s32 arg2, u32 arg3, u32 arg4);
s32 gcnewpause_drawLevelTotals(u32 arg0, u32 arg1);
s32 gcnewpause_drawInventoryTotals(u32 arg0);
u32 gcnewpause_countMoves(u32 a0);
s32 gcnewpause_countUnlockedAbilities(s32 a0);
void gcnewpause_startGameOverFade(PauseState* a0);
void gcnewpause_updateGameOverFade(PauseState* a0);
void gcnewpause_drawGameOver(PauseState* pauseMenu, u32 a1);
void gcnewpause_advanceConfirmText(PauseState* a0, OptionState* a1);
s32 gcnewpause_hasInventoryItems(s32 a0, s32 a1);
s32 gcnewpause_hasPauseInventory(s32 a0);

u32 gcnewpause_hasCollectedJinjo(u32 a0);



#endif
