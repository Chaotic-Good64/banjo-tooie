#ifndef __SU_BADDIE_DIALOG_H__
#define __SU_BADDIE_DIALOG_H__
#include "common.h"
#include "core1/1E2D890.h"
#include "core2/1EB45C0.h"
#include "core2/1ECE0B0.h"
#include "core2/1EDA900.h"
#include "core2/1EE5DF0.h"
#include "core2/1EB3750.h"
#include "core2/1E99980.h"
#include "core2/1ECB9F0.h"
#include "core2/1ECB0F0.h"
#include "core2/1EDB4D0.h"


typedef struct {
	/* 0x00 */ u16 unk0;
	/* 0x02 */ u16 unk2;
	/* 0x04 */ u16 unk4;
	/* 0x06 */ u16 unk6;
	/* 0x08 */ u32 unk8;
	/* 0x0C */ u16 unkC;
	/* 0x0E */ u16 unkE;
	/* 0x10 */ s16 unk10;
	/* 0x12 */ u16 unk12;
	/* 0x14 */ u16 unk14;
	/* 0x16 */ u8 unk16;
	/* 0x17 */ u8 unk17;
	/* 0x18 */ u8 unk18;
}subaddiedialog_UnkStruct0;

typedef struct {
	/* 0x00 */ u32 TransformationType;
	/* 0x04 */ s16 unk4;
	/* 0x06 */ u8 unk6;
	/* 0x07 */ u8 unk7;
}subaddiedialog_UnkStruct1;

typedef struct {
	/* 0x00 */ u16 DialogFlag;//Dialog Flag
	/* 0x02 */ u16 unk2;
	/* 0x04 */ u16 unk4;
	/* 0x06 */ s16 unk6;
	/* 0x08 */ u16 unk8;
	/* 0x0A */ u16 unkA;
	/* 0x0C */ u8 unkC;
	/* 0x0D */ u8 unkD;
	/* 0x0E */ u8 unkE;

}subaddiedialog_UnkStruct2;

s32 subaddiedialog_isPlayerWithinRange(f32*, s32, s32);
s32 subaddiedialog_resolveDialogEvent(Actor* a0, s32 arg1, s32 arg2);
s32 subaddiedialog_isPlayerFacingPosition(f32*, s32, s32);
s32 subaddiedialog_isPositionFacingPlayer(f32*, s32, s32, s32);
s32 subaddiedialog_isPlayerPressingDialogButton(f32*, s32, s32, s32);
s32 subaddiedialog_canShowOnce(Actor*, s32, s32);
void subaddiedialog_markShown(Actor*, s32, u32);
s32 func_8080141C_subaddiedialog(void);
s32 _subaddiedialog_updatePlayerEligibility(Actor* arg0, s32 arg1, s32 arg2);
s32 subaddiedialog_canStartForPlayer(f32* a0, u32 a1, s32 arg2);
s32 _subaddiedialog_canStartForPlayer(f32*, s32, s32);
s32 _subaddiedialog_canStartAtYaw(f32*, s32, u32, u32, s32);
s32 _subaddiedialog_isPlayerPressingButton(f32*, s32, s32);
s32 _subaddiedialog_isPlayerPressingButtonInRange(f32*, u32, u32, u32);
s32 _subaddiedialog_isPlayerPressingChoiceButton(f32*, s32, u32, u32, s32);
s32 _subaddiedialog_tryStartConfiguredDialog(Actor*, s32, s32*);
s32 _subaddiedialog_tryStartDialogSet(Actor*, f32[3], s32, s32, s32);
s32 _subaddiedialog_findDialogOption(Actor*, s32, s32, s32);
u32 subaddiedialog_show(ActorMarker*, u32, u32, f32*, s16);
s32 _subaddiedialog_show(ActorMarker*, u32, u32, f32*, u32);
s32 _subaddiedialog_isPlayerAvailable();
#endif
