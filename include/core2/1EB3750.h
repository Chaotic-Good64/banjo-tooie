#ifndef __CORE2_1EB3750_H__
#define __CORE2_1EB3750_H__

#include "common.h"
#include "gameflags.h"

s32 flag_getValue(GameFlag index);
void flag_setValue(GameFlag index, s32 set);
void flag_setValueFalse(GameFlag);
void flag_setValueTrue(GameFlag);
s32 flag_getMultipleValue(GameFlag, s32);
void flag_setMultipleValue(GameFlag startIndex, s32 set, s32 length);
void func_800DA0B4();
void func_800DA0D8();
void flag_initLevelBuffer();
void scoreState_freeAll();
void scoreState_defrag(void);
s32 flag_incrementMultipleValue(GameFlag startIndex, s32 length);
s32 flag_countSet(GameFlag, s32);
s32 flag_getAndSetValue(GameFlag, s32);
s32 flag_getLevelIndex();
s32 flag_getFromSaveData(u8*, s32);
#endif
