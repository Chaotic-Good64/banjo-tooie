#ifndef __CORE2_1EAD6C0_H__
#define __CORE2_1EAD6C0_H__

#include "common.h"
#include "cheats.h"
#include "inventory.h"
#include "core2/1EB3750.h"
#include "core2/1EA0690.h"
#include "core2/1EAAD80.h"
#include "core2/1ECE0B0.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
} unkStructD_8011B5B8;

typedef struct {
    s16 unk0;
    s16 unk2;
} unkStructD_8011B620;



s32 cheat_isTypeable(s32);
s32 cheat_isAvailable(s32);
//Is Cheat Active
s32 cheat_isActive(u32);
s32 cheat_isUnavailable(s32);
s32 cheat_isLocked(s32);
void cheat_setTypeable(s32);
void cheat_setAvailable(s32);
void cheat_setActiveValue(s32, s32);
u16 cheat_getUnlockFlag(s32);
void cheat_applyAmmoCapacities(u32);
AbilityId cheat_getAmmoAbility(InventoryId);
void cheat_refreshAmmoDisplay(InventoryId, s32);
void cheat_setAmmoUnlimited(InventoryId, s32);
void cheat_setAmmoDefaultCapacity(InventoryId, s32);
void cheat_setAmmoDoubleCapacity(InventoryId, s32);

#endif
