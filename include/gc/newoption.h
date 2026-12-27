#ifndef __GC_NEWOPTION_H__
#define __GC_NEWOPTION_H__

#include "common.h"
#include "core1/1E2D890.h"
#include "core2/1EB2840.h"
#include "core2/1EB5980.h"
#include "core2/1ECB9F0.h"
#include "core2/1ED4E30.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "gc/zoombox.h"
#include "gl/dbstring.h"
#include "gl/dialog.h"

typedef struct {
	s16 unk0;
	s16 unk2;
	s16 unk4;
	s16 unk6;
	s16 unk8;
	s16 unkA;
	s16 unkC;
	s16 unkE;
	f32 unk10;
	f32 unk14;
	f32 unk18;
	u32 unk1C_31 : 1;
	u32 unk1C_30 : 1;
	u32 unk1C_29 : 1;
	u32 unk1C_28 : 1;
	u32 unk1C_27 : 1;
	u32 unk1C_24 : 3;
	u32 unk1C_23 : 1;
	u32 unk1C_22 : 1;
	u32 unk1C_21 : 1;
	u32 unk1C_20 : 1;
	u32 unk1C_19 : 1;
	u32 unk1C_18 : 1;
	u32 unk1C_17 : 1;
	u32 unk1C_0 : 17;
	s32 unk20;
	u8 unk24;
	u8 unk25;
	s16 unk26;
	s16 unk28;
	s16 unk2A;
	f32 unk2C;
	f32 unk30;
	s16 unk34;
	s16 unk36;
	f32 unk38;
	s32 unk3C[5];
	s16 unk50[5];
	s16 unk5A[5][3];
	u8 unk78[5];
	f32 unk80[5];
	s8 unk94[5];
	f32 unk9C[5];
	s16 unkB0[30];
	s16 unkEC[30];
	s16 unk128[30][3];
	s16 unk1DC[30];
	u8 unk218[30];
	s16 unk236;
	s16 unk238;
	char *unk23C;
	s16 unk240;//Text Asset Id
	void (*unk244)();
	void (*unk248)();
	ActorMarker *unk24C;
	s8 unk250;
	s8 unk251;
	s8 unk252;
	s8 unk253;
	s16 unk254;
	s16 unk256;
	f32 unk258;
	f32 unk25C;
} OptionState;

void _gcnewoption_update(OptionState*);
void _gcnewoption_draw(OptionState*, GraphicsBuffers*);

//Get Memory Size of option menu
int gcnewoption_getSize(void);
int _gcnewoption_getSize(void);

void _gcnewoption_initActor(Actor*, u32, u32*, u32, s32);
void _gcnewoption_init(OptionState*, void*, u8, s32, ActorMarker*);
void _gcnewoption_freeActor(OptionState*, u32);
void gcnewoption_free(OptionState* a0);
void _gcnewoption_free(OptionState* a0);
//Setup number of visible options
void _gcnewoption_setOptionCount(OptionState*, u32);

//Setup number of usable options
void _gcnewoption_setTotalOptionCount(OptionState*, u32);


void _gcnewoption_setMode(OptionState*, u8);
void _gcnewoption_start(OptionState*);


//Setup Option Text
void gcnewoption_setOptionText(OptionState* a0, u32 optionIndex, s16 textIndex);
void _gcnewoption_setOptionText(OptionState* a0, u32 optionIndex, s16 textIndex);
void _gcnewoption_setOptionColor(OptionState*, u32, u32*);
void _gcnewoption_setTitleScroll(OptionState*, u32, u32, u32, f32);

s32 _gcnewoption_isOptionOff();

s32 _gcnewoption_isOptionUnavailable(OptionState*, s32);
void _gcnewoption_setOptionOff(OptionState*, u32);
void _gcnewoption_setOptionUnavailable(OptionState*, u32);
void _gcnewoption_setAnimationSpeed(OptionState*);
void _gcnewoption_setSelectedHighlightOnly(OptionState*, s32);
void _gcnewoption_randomizeOptionTexts(OptionState*, s32*);
void _gcnewoption_setOptionTextId(OptionState*, s32, s16);
void _gcnewoption_setTitleTextId(OptionState*, u32);
void _gcnewoption_setTitleText(OptionState*, u32); 
u32 _gcnewoption_setNoTitle();
void _gcnewoption_entrypoint_36(OptionState*);

//Hide Options
u32 gcnewoption_enterSelectionState(OptionState* a0, u32 a1);
u32 _gcnewoption_enterSelectionState(OptionState* a0, u32 a1);

s32 _gcnewoption_enterCloseState(OptionState*, u32);
s32 _gcnewoption_enterCancelState(OptionState*);

void _gcnewoption_setLayout(OptionState*, s32, s32, s32, f32, f32);

void gcnewoption_setSelection(OptionState*, s32);
void _gcnewoption_setSelection(OptionState*, s32);

void _gcnewoption_setTransitionDelay(OptionState*, f32);
void _gcnewoption_setController(OptionState*, s32);
void _gcnewoption_entrypoint_49(OptionState*, u8);

#endif
