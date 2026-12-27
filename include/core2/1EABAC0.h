#ifndef __CORE2_1EABAC0_H__
#define __CORE2_1EABAC0_H__

#include "common.h"
#include "core2/1ED3900.h"

void hud_initItems();
void hud_setItemValue(u32 itemDisplayUI, u32 value,u32 a2);
s32 func_800D24E8(s32,s32,s32);
void hud_updateItems(void);
void hud_setItemIcon(s32, s32);
void func_800D2770(s32, s32);
s32 hud_getItemIcon(s32);
s32 hud_isOnScreen(s32);
int hud_hideItem(u32 a0);
u32 func_800D28E8(s32);

#endif
