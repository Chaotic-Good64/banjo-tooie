#ifndef __GC_ZOOMBOX_H__
#define __GC_ZOOMBOX_H__
#include "common.h"
#include "core1/1E29B60.h"
#include "core1/heap.h"
#include "core2/1E80A70.h"
#include "core2/1E9A960.h"
#include "core2/1EAC810.h"
#include "core2/1EAF950.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1EB5980.h"
#include "core2/1EC4CC0.h"
#include "core2/1ECD170.h"
#include "core2/1ED4E30.h"
#include "core2/1EDA900.h"
#include "core2/1EAEB40.h"
#include "fx/dialog.h"
#include "fx/fontstring.h"
#include "gc/audiolist.h"
#include "gl/dialog.h"

typedef struct {
	u8 unk0[0x30];
	u8 unk30[0x30];
	u8 unk60[0x30];
	u8 unk90[0x30];
	u8 unkC0[0x30];
	u8 unkF0[0x40];
	ActorMarker *unk130;
	s16 unk134[3];
	s16 unk13A;
	s32 unk13C;
	u16 unk140;
	u16 unk142;
	u8 unk144[5];
	f32 unk14C[5];
	s16 unk160[5];
	s16 unk16A;
	void (*unk16C)(s32);
	u8 unk170;
	u8 unk171;
	s16 unk172;
	u8 unk174;
	u8 unk175;
	u8 unk176;
	u8 unk177;
	u8 unk178;
	u8 unk179;
	char *unk17C[8];
	u8 unk19C;
	u8 unk19D;
	u8 unk19E;
	char *unk1A0;
	f32 unk1A4;
	f32 unk1A8;
	s16 unk1AC;
	s16 unk1AE;
	s16 unk1B0;
	s16 unk1B2;
	u8 unk1B4;
	u8 unk1B5;
	u8 unk1B6;
	s8 unk1B7;
	s8 unk1B8;
	s8 unk1B9;
	s8 unk1BA;
	s16 unk1BC;
	f32 unk1C0;
	f32 unk1C4;
	f32 unk1C8;
	u8 unk1CC;
	u8 unk1CD;
	s8 unk1CE;
	s8 unk1CF;
	u8 unk1D0;
	u8 unk1D1;
	u8 unk1D2;
	u8 unk1D3;
	f32 unk1D4;
	f32 unk1D8;
	f32 unk1DC;
	f32 unk1E0;
	u32 unk1E4_31 : 1;
	u32 unk1E4_30 : 1;
	u32 unk1E4_29 : 1;
	u32 unk1E4_28 : 1;
	u32 unk1E4_27 : 1;
	u32 unk1E4_26 : 1;
	u32 unk1E4_25 : 1;
	u32 unk1E4_24 : 1;
	u32 unk1E4_23 : 1;
	u32 unk1E4_22 : 1;
	u32 unk1E4_21 : 1;
	u32 unk1E4_20 : 1;
	u32 unk1E4_19 : 1;
	u32 unk1E4_18 : 1;
	u32 unk1E4_17 : 1;
	u32 unk1E4_16 : 1;
	u32 unk1E4_15 : 1;
	u32 unk1E4_14 : 1;
	u32 unk1E4_13 : 1;
	u32 unk1E4_12 : 1;
	u32 unk1E4_11 : 1;
	u32 unk1E4_10 : 1;
	u32 unk1E4_9 : 1;
	u32 unk1E4_8 : 1;
	u32 unk1E4_7 : 1;
	u32 unk1E4_6 : 1;
	u32 unk1E4_5 : 1;
	u32 unk1E4_4 : 1;
	u32 unk1E4_3 : 1;
	u32 unk1E4_2 : 1;
	u32 unk1E4_1 : 1;
	u32 unk1E4_0 : 1;
	f32 unk1E8;
	f32 unk1EC;
	f32 unk1F0;
	f32 unk1F4;
} ZoomboxStruct;


s32 _gczoombox_free(s32);
s32 _gczoombox_draw();

#endif
