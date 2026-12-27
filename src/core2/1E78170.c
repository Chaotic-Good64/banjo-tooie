#include "core2/1E78170.h"


D_80127040_STRUCT D_80127040;
D_80127068_STRUCT D_80127068;

void bs_resetState(void) {
    D_80127068.unkC = 1;
    D_80127068.unkD = 0;
    D_80127040.unkC = 1;
    D_80127040.unk0[0] = 0.0f;
    D_80127040.unk0[1] = 0.0f;
    D_80127040.unk0[2] = 0.0f;
}

void func_8009E8B4(void)
{
    func_800C6E58();
}

void bs_resetStoredState(void) 
{
    //Setup BK Ability Flags
    ability_resetAll();
    D_80127040.unkC = game_getStartingProgress();
    D_80127068.unk18 = 0;
    D_80127068.unkC = 0;
    D_80127068.unkD = 0;
    D_80127068.unkE = 0;
    D_80127068.unkF = 0;
    D_80127068.unk10 = 1;
    D_80127040.unk0[0] = 0.0f;
    D_80127040.unk0[1] = 0.0f;
    D_80127040.unk0[2] = 0.0f;
    D_80127068.unk0[0] = 0.0f;
    D_80127068.unk0[1] = 0.0f;
    D_80127068.unk0[2] = 0.0f;
    flag_setValueFalse(FLAG_3EC_ABILITY_DRAGON_KAZOOIE);
    bs_setStoredRidePropId(0);
}

u8 bs_getStoredTransformation(void) {
    return D_80127040.unkC;
}

u8 bs_getStoredEggType(void) {
    return D_80127068.unk10;
}

f32 bs_getEggSelectionTimer(void) {
    return D_80127040.unk0[2];
}

f32 bs_getLongLegTimer(void) {
    return D_80127040.unk0[0];
}

f32 bs_getTurboTalonTimer(void) {
    return D_80127040.unk0[1];
}

u8 func_8009E994(void) {
    return D_80127068.unkD;
}

void func_8009E9A0(void) {
}

void bsStoredState_clearTimers(void) {
    bs_setLongLegTimer(0.0f);
    bs_setTurboTalonTimer(0.0f);
}

void bs_setStoredTransformation(TransformationId arg0) {
    D_80127040.unkC = arg0;
}

void bs_setStoredEggType(s32 arg0) {
    D_80127068.unk10 = arg0;
}


void bs_setEggSelectionTimer(f32 arg0) {
    D_80127040.unk0[2] = arg0;
}

void bs_setLongLegTimer(f32 arg0) {
    D_80127040.unk0[0] = arg0;
}

void bs_setStoredTorpedoTimer(f32 arg0) {
    D_80127068.unk0[2] = arg0;
}

f32 func_8009EA14(void) {
    return D_80127068.unk0[1];
}

u8 bs_getMumboCastState(void) {
    return D_80127068.unkF;
}

s32 bs_getDragonKazooieState()
{
    return flag_getValue(FLAG_3EC_ABILITY_DRAGON_KAZOOIE);
}

u8 func_8009EA4C(void) {
    return D_80127068.unkC;
}

s32 bs_getPackMode()
{
    return D_80127068.unk18;
}

s32 bs_getStoredRidePropId(void) {
    return D_80127068.unk14;
}

u8 bs_getShoeType(void) {
    return D_80127068.unkE;
}

f32 bs_getStoredMeterCount(void) {
    return D_80127068.unk0[0];
}

f32 bs_getStoredTorpedoTimer(void) {
    return D_80127068.unk0[2];
}

void func_8009EA94(f32 arg0) {
    D_80127068.unk0[1] = arg0;
}

void bs_setMumboCastState(s32 arg0) {
    D_80127068.unkF = arg0;
}

void bs_setDragonKazooieState(s32 arg0) {
    flag_setValue(FLAG_3EC_ABILITY_DRAGON_KAZOOIE, arg0);
}

s32 func_8009EAD0(s32 arg0) {
    D_80127068.unkC = arg0;
}

void bs_setPackMode(s32 arg0) {
    D_80127068.unk18 = arg0;
}

void bs_setStoredRidePropId(s32 arg0) {
    D_80127068.unk14 = arg0;
}

void bs_setShoeType(s32 arg0) {
    D_80127068.unkE = arg0;
}

void bs_setStoredMeterCount(f32 arg0) {
    D_80127068.unk0[0] = arg0;
}

void bs_setTurboTalonTimer(f32 arg0) {
    D_80127040.unk0[1] = arg0;
}

void func_8009EB18(s32 arg0) {
    D_80127068.unkD = arg0;
}

void bs_addReturnLocation(s16 arg0, s16 arg1) {
    s32 i;

    i = 3;
    while (i > 0) {
        D_80127040.unk10[i].both = D_80127040.unk10[i - 1].both;
        i--;
    }
    D_80127040.unk20++;
    bs_setCurrentReturnLocation(arg0, arg1);
}

void bs_setReturnLocation(s16 arg0, s16 arg1) {
    bs_clearReturnLocations();
    D_80127040.unk20 = D_80127040.unk20 + 1;
    bs_setCurrentReturnLocation(arg0, arg1);
}

void bs_removeReturnLocation(void) {
    s32 i;

    i = 0;
    while (i != 3) {
        D_80127040.unk10[i].both = D_80127040.unk10[i + 1].both;
        i++;
    }
    D_80127040.unk20 = D_80127040.unk20 - 1;
}

s32 bs_getReturnLocation(s16* arg0, s16* arg1) {
    s16 temp = D_80127040.unk10[0].value[0];
    if (temp != 0) {
        *arg0 = temp;
        *arg1 = D_80127040.unk10[0].value[1];
        return 1;
    }
    return 0;
}

void bs_clearReturnLocations(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_80127040.unk10[i].both = 0;
    }
    D_80127040.unk20 = 0;
}

void bs_setCurrentReturnLocation(s16 arg0, s16 arg1) {
    D_80127040.unk10[0].value[0] = arg0;
    D_80127040.unk10[0].value[1] = arg1;
}

u8 bs_getReturnCount(void) {
    return D_80127040.unk20;
}

s32 bs_replaceReturnLocation(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 i;

    for (i = 0; i < D_80127040.unk20; i++) {
        if (arg0 == D_80127040.unk10[i].value[0] && arg1 == D_80127040.unk10[i].value[1]) {
            D_80127040.unk10[i].value[0] = arg2;
            D_80127040.unk10[i].value[1] = arg3;
            return 1;
        }
    }

    return 0;
}
