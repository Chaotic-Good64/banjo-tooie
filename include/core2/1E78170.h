#ifndef __CORE2_1E78170_H__
#define __CORE2_1E78170_H__

#include "common.h"
#include "gameflags.h"
#include "core2/1EA0690.h"
#include "core2/1EAD060.h"
#include "core2/1EB3750.h"

typedef union {
    s32 both;
    s16 value[2];
} UNK_80127040_UNK10;

typedef struct {
    f32 unk0[3];
    u8 unkC;
    UNK_80127040_UNK10 unk10[4];
    u8 unk20;
} D_80127040_STRUCT;

typedef struct {
    f32 unk0[3];
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
    u8 unk10;
    s8 unk11;
    s8 unk12;
    s8 unk13;
    s16 unk14;
    s8 unk16;
    s8 unk17;
    s32 unk18;
} D_80127068_STRUCT;

void bs_resetState();
void func_8009E8B4();
void bs_resetStoredState();
u8 bs_getStoredTransformation(void);
u8 bs_getStoredEggType(void);
f32 bs_getEggSelectionTimer(void);
f32 bs_getLongLegTimer(void);
f32 bs_getTurboTalonTimer(void);
u8 func_8009E994(void);
void func_8009E9A0();
void bsStoredState_clearTimers();
void bs_setStoredTransformation(TransformationId);
void bs_setStoredEggType(s32);
void bs_setEggSelectionTimer(f32);
void bs_setLongLegTimer(f32);
void bs_setStoredTorpedoTimer(f32);
f32 func_8009EA14(void);
u8 bs_getMumboCastState(void);
s32 bs_getDragonKazooieState(void);
u8 func_8009EA4C(void);
s32 bs_getPackMode(void);
s32 bs_getStoredRidePropId(void);
u8 bs_getShoeType(void);
f32 bs_getStoredMeterCount(void);
f32 bs_getStoredTorpedoTimer(void);
void func_8009EA94(f32);
void bs_setMumboCastState(s32);
void bs_setDragonKazooieState(s32);
s32 func_8009EAD0(s32);
void bs_setPackMode(s32);
void bs_setStoredRidePropId(s32);
void bs_setShoeType(s32);
void bs_setStoredMeterCount(f32);
void bs_setTurboTalonTimer(f32);
void func_8009EB18(s32);
void bs_addReturnLocation(s16, s16);
void bs_setReturnLocation(s16, s16);
void bs_removeReturnLocation(void);
s32 bs_getReturnLocation(s16*, s16*);
void bs_clearReturnLocations(void);
void bs_setCurrentReturnLocation(s16, s16);
u8 bs_getReturnCount(void);
s32 bs_replaceReturnLocation(s32, s32, s32, s32);

#endif // __CORE2_1E78170_H__
