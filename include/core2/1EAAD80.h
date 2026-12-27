#ifndef __CORE2_1EAAD80_H__
#define __CORE2_1EAAD80_H__

#include "common.h"
#include "memory.h"
#include "core1/1E29B60.h"
#include "core2/1EABAC0.h"

void inventory_setup();
void inventory_free();
void inventory_defrag(void);
void func_800D162C();
s32 inventory_getIndex(s32 arg0);
void inventory_setValue(s32 inventoryIndex, s32 newValue);
void inventory_addValue(s32, s32);
void inventory_decrementValue(s32);
//Inventory Item by 0 to show item value
void inventory_showValue(s32);
//Increment Inventory Value
void inventory_incrementValue(s32);
void inventory_setValueById(u32, u32, u32);
//Get Inventory Value
s32 inventory_getValue(s32 a0);
void inventory_refreshValue(s32, u32);
void inventory_setCapacity(s32, s32, s32);
u32 inventory_getCapacity(u32);
s32 inventory_getInventIdFromPropId(PropId);
s32 inventory_hasZeroItems(s32);
s32 inventory_getDefaultCapacity(s32);
s32 inventory_getFlagId(u32);

#endif
