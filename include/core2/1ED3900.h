#ifndef __CORE2_1ED3900_H__
#define __CORE2_1ED3900_H__

#include "common.h"
#include "sc/infobar.h"

void hud_setItemVisible(s32, s32);
void hud_drawItemSlots(GraphicsBuffers*);
void hud_defragItems(void);
void hud_updateItemCount(s32, u32, u32);
//Draw Item Tag
s32 hud_assignItemSlot(u32 amount, s32 positionSlot, s32 icon, u32 style);
s32 hud_hideItemSlot(s32, s32);
s32 hud_isItemActive(s32, s32);
int hud_isItemHidden(s32, s32);
void hud_setItemCount(s32, u32);
#ifndef MERGE_OWN_func_800FA9F4
void hud_setItemFlag(s32, f32);
#endif
s32 hud_updateItemIcon(s32,s32);

#endif
