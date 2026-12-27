#ifndef __SU_BADDIE_ITEM_H__
#define __SU_BADDIE_ITEM_H__

#include "common.h"

void _subaddieitem_init(s32, u32, s32, s32);
void _subaddieitem_setType(void*, s32);
void _subaddieitem_lockControls(s32);
s32 _subaddieitem_updateInteraction(Actor*, s32*, void*);

#endif
