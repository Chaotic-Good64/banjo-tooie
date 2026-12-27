#ifndef __CORE2_1EA0690_H__
#define __CORE2_1EA0690_H__

#include "common.h"
#include "abilities.h"

void ability_markFirstUse(s32);
s32 ability_hasBeenUsed(s32);
s32 ability_getValue(AbilityId); 
void ability_resetAll(void);
void ability_setValueAndNotify(s32, s32);
void ability_setValue(AbilityId, s32 set); 
void ability_offsetSetValue(s32, s32 set);
void ability_resetCooldowns();
void sfxsource_reset(u8);
#endif // __CORE2_1EA0690_H__
