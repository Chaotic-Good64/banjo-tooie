#include "common.h"
#include "core2/1EAD6C0.h"

extern unkStructD_8011B5B8 D_8011B5C0[];
extern unkStructD_8011B5B8 D_8011B608;
extern unkStructD_8011B620 D_8011B620[];


// One cheat-table row: the flag that unlocks it, the flag that turns it on, and its active-state flag.
typedef struct {
    u16 unlockFlag;
    u16 enabledFlag;
    u16 activeFlag;
    u16 pad6;
} CheatEntry;
extern CheatEntry D_8011B5B8[];

extern s32 D_8011B5BE;



s32 cheat_isTypeable(s32 arg0) {
    u16 temp_v0;

    temp_v0 = D_8011B5C0[arg0 - 1].unk0;
    if (temp_v0 != 0) {
        return flag_getValue(temp_v0);
    }
    return 0;
}

s32 cheat_isAvailable(s32 arg0) {
    return flag_getValue(D_8011B5C0[arg0 - 1].unk2);
}

s32 cheat_isActive(u32 arg0) {
    return flag_getValue(D_8011B5C0[arg0 - 1].unk4);
}

s32 cheat_isUnavailable(s32 arg0) {
    u16 temp_v0;

    if (cheat_isAvailable(arg0) != 0) {
        return 0;
    }
    temp_v0 = D_8011B5C0[arg0 - 1].unk0;
    if (temp_v0) {
        return flag_getValue(temp_v0);
    }
    return 1;
}

s32 cheat_isLocked(s32 arg0) {
    if (cheat_isAvailable(arg0) != 0) {
        return 0;
    }
    return 1;
}

void cheat_setTypeable(s32 arg0) {
    u16 temp_v0;

    temp_v0 = D_8011B5C0[arg0 - 1].unk0;
    if (temp_v0 != 0) {
        flag_setValueTrue((enum flag_e) temp_v0);
    }
}

void cheat_setAvailable(s32 arg0) {
    flag_setValueTrue(D_8011B5C0[arg0 - 1].unk2);
}

void cheat_setActiveValue(s32 arg0, s32 arg1) {
    flag_setValue(D_8011B5C0[arg0 - 1].unk4, arg1);
     if (arg0 == CHEAT_9_HONEYKING) {
        if (arg1 != 0) {
            character_affectCurrentHealth(character_getActiveIndex(), 0x3E7);
        }
    }
}

u16 cheat_getUnlockFlag(s32 arg0) {
    return D_8011B5C0[arg0 - 1].unk6;
}

void cheat_applyAmmoCapacities(u32 arg0) {
    s32 sp2C;
    s32 sp28;
    s32 sp24;

    sp2C = 0;
    sp28 = 0;
    sp24 = 0;
    if (cheat_isActive(CHEAT_A_NESTKING) != 0) {
        cheat_setAmmoUnlimited(INVENTORY_40_EGGS_BLUE, arg0);
        cheat_setAmmoUnlimited(INVENTORY_41_EGGS_FIRE, arg0);
        cheat_setAmmoUnlimited(INVENTORY_42_EGGS_ICE, arg0);
        cheat_setAmmoUnlimited(INVENTORY_43_EGGS_GRENADE, arg0);
        cheat_setAmmoUnlimited(INVENTORY_44_EGGS_CLOCKWORK, arg0);
        cheat_setAmmoUnlimited(INVENTORY_46_FEATHERS_RED, arg0);
        cheat_setAmmoUnlimited(INVENTORY_47_FEATHERS_GOLD, arg0);
        sp2C = sp28 = sp24 = 1;
    } else {
        if (cheat_isActive(CHEAT_2_EGGS) != 0) {
            cheat_setAmmoDoubleCapacity(INVENTORY_40_EGGS_BLUE, arg0);
            cheat_setAmmoDoubleCapacity(INVENTORY_41_EGGS_FIRE, arg0);
            cheat_setAmmoDoubleCapacity(INVENTORY_42_EGGS_ICE, arg0);
            cheat_setAmmoDoubleCapacity(INVENTORY_43_EGGS_GRENADE, arg0);
            cheat_setAmmoDoubleCapacity(INVENTORY_44_EGGS_CLOCKWORK, arg0);
            sp2C = sp28 = 1;
        }
        if (cheat_isActive(CHEAT_1_FEATHERS) != 0) {
            cheat_setAmmoDoubleCapacity(INVENTORY_46_FEATHERS_RED, arg0);
            sp2C = 1;
            cheat_setAmmoDoubleCapacity(INVENTORY_47_FEATHERS_GOLD, arg0);
            sp24 = 1;
        }
    }
    if (sp2C == 0) {
        cheat_setAmmoDefaultCapacity(INVENTORY_40_EGGS_BLUE, arg0);
        sp24 = 1;
        sp28 = 1;
        cheat_setAmmoDefaultCapacity(INVENTORY_41_EGGS_FIRE, arg0);
        cheat_setAmmoDefaultCapacity(INVENTORY_42_EGGS_ICE, arg0);
        cheat_setAmmoDefaultCapacity(INVENTORY_43_EGGS_GRENADE, arg0);
        cheat_setAmmoDefaultCapacity(INVENTORY_44_EGGS_CLOCKWORK, arg0);
        cheat_setAmmoDefaultCapacity(INVENTORY_46_FEATHERS_RED, arg0);
        cheat_setAmmoDefaultCapacity(INVENTORY_47_FEATHERS_GOLD, arg0);
    }
    if (arg0 == 0) {
        sp24 = 0;
        sp28 = 0;
    }
    cheat_refreshAmmoDisplay(INVENTORY_40_EGGS_BLUE, sp28);
    cheat_refreshAmmoDisplay(INVENTORY_41_EGGS_FIRE, sp28);
    cheat_refreshAmmoDisplay(INVENTORY_42_EGGS_ICE, sp28);
    cheat_refreshAmmoDisplay(INVENTORY_43_EGGS_GRENADE, sp28);
    cheat_refreshAmmoDisplay(INVENTORY_44_EGGS_CLOCKWORK, sp28);
    cheat_refreshAmmoDisplay(INVENTORY_46_FEATHERS_RED, sp24);
    cheat_refreshAmmoDisplay(INVENTORY_47_FEATHERS_GOLD, 0);
}


AbilityId cheat_getAmmoAbility(InventoryId arg0) {
    s32 i;

    for (i = 0; i < 7; i++) {
        if (arg0 == D_8011B620[i].unk0) {
            return D_8011B620[i].unk2;
        }
    }
    return 0x3C;
}

void cheat_refreshAmmoDisplay(InventoryId arg0, s32 arg1) {
    AbilityId temp_v0;

    temp_v0 = cheat_getAmmoAbility(arg0);
    if ((temp_v0 != 0x3C) && (ability_getValue(temp_v0) == 0)) {
        arg1 = 0;
    }
    inventory_refreshValue(arg0, (u32) arg1);
}


void cheat_setAmmoUnlimited(InventoryId arg0, s32 arg1) {
    AbilityId temp_v0;

    temp_v0 = cheat_getAmmoAbility(arg0);
    if ((temp_v0 != 0x3C) && (ability_getValue(temp_v0) == 0)) {
        arg1 = 0;
    }
    inventory_setCapacity(arg0, -2, arg1);
}


void cheat_setAmmoDefaultCapacity(InventoryId arg0, s32 arg1) {
    AbilityId temp_v0;

    temp_v0 = cheat_getAmmoAbility(arg0);
    if ((temp_v0 != 0x3C) && (ability_getValue(temp_v0) == 0)) {
        arg1 = 0;
    }
    inventory_setCapacity(arg0, inventory_getDefaultCapacity(arg0), arg1);
}


void cheat_setAmmoDoubleCapacity(InventoryId arg0, s32 arg1) {
    AbilityId temp_v0;

    temp_v0 = cheat_getAmmoAbility(arg0);
    if ((temp_v0 != 0x3C) && (ability_getValue(temp_v0) == 0)) {
        arg1 = 0;
    }
    inventory_setCapacity(arg0, inventory_getDefaultCapacity(arg0) * 2, arg1);
}
