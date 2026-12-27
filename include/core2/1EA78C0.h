#ifndef __CORE2_1EA78C0_H__
#define __CORE2_1EA78C0_H__

#include "common.h"
#include "ba/playerstate.h"

void gsPropCtrl_updateForActor(ActorMarker*);
void meter_resetAll();
void meter_freeWarningSounds();
void func_800CE88C(s32, s32);
void func_800CE8D8(s32, f32, s32);
void meter_setEmptyCallback(s32, s32, s32);
s16 meter_getCount(s32 id);
s32 meter_isActive(s32);
s32 meter_isEmpty(s32);
void meter_updateHudVisibility(s32, s32);
void meter_resetSavedAir();
void meter_initAir();
void meter_saveAirValue();
void meter_startAirDrain(s32);
void meter_stopAirDrain();
f32 meter_getAirFraction();
void meter_setAirUpgraded();
void meter_updateAirHudVisibility(u32 a0);
void func_800CF840(s32);
void badrone_enter();

#endif
