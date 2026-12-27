#include "core2/1E7AB30.h"


extern u8 D_80127090[];

void player_setHealthIcon(TransformationId arg0)
{

    D_80127090[9] = transformation_getIcon(arg0);
    D_80127090[6] = arg0;
    hud_setItemIcon(0xCF, D_80127090[9]);
    hud_setItemIcon(0xCD, D_80127090[9]);
}

void player_refreshHealthHud(s32 arg0)
{
    TransformationId activeTransformation;
    u32 maxHealth;

    if ((D_80127090[4] == 0) && (game_isMultiplayer() == 0)
        && (flag_getValue(FLAG2_6B6_UNK) == 0)
        && (cheat_isActive(9U) == 0) && (D_80127090[7] == 0))
    {
        activeTransformation = activePlayer_getTransformation();
        maxHealth = transformation_getMaxHealth(activeTransformation);
        if (maxHealth != 0)
        {
            if (arg0 != 0)
            {
                hud_setItemValue(0xCF, transformation_getCurrentHealth(activeTransformation), maxHealth);
                return;
            }
            func_800D24E8(0xCF, transformation_getCurrentHealth(activeTransformation), maxHealth);
        }
    }
}

void player_resetHealthState(void)
{
    D_80127090[1] = 0;
    D_80127090[0] = 0;
    transformation_setAllMaxHealth();
    player_setHealthIcon(bs_getStoredTransformation());
}

void player_initHealthState(void) {
    D_80127090[0] = 1;
}

void player_initSectionHealthState(s32 arg0)
{
    D_80127090[2] = _gcsectionDll_hasSectionFlag(_gcsectionDll_getSectionIndex(arg0), 0x1000);
    D_80127090[1] = 0;
    if (character_isSplitActive() != 0)
    {
        D_80127090[1] = 1;
        D_80127090[3] = 1;
    }
    if (character_isSwapInProgress() != 0)
    {
        D_80127090[1] = 1;
    }
    D_80127090[4] = 1;
    if (_gcsectionDll_hasSectionFlag(_gcsectionDll_getSectionIndex(arg0), 0x1000) != 0) {
        D_80127090[5] = 1;
        return;
    }
    D_80127090[5] = 0;
}

void player_setHealthHudVisible(s32);

void player_updateHealthHud(void) {
    s32 sp2C;
    s32 temp_v0;
    int sp24;

    sp2C = FALSE;
    if (D_80127090[3]) {
        transformation_transferHealth(0, activePlayer_getTransformation());
        D_80127090[3] = 0;
    }
    if (D_80127090[0]) {
        if (func_80090128() && D_80127090[2] == 0) {
            D_80127090[1] = 1;
        }
        D_80127090[0] = 0;
    }
    if (D_80127090[4]) {
        player_setHealthIcon(activePlayer_getTransformation());
        D_80127090[4] = 0;
    }
    if (D_80127090[1]) {
        if (func_800C95D4()) {
            sp2C = TRUE;
            D_80127090[1] = 0;
        }
    } else {
        temp_v0 = transformation_getCurrentHealth(activePlayer_getTransformation());
        if (temp_v0 != 0 && temp_v0 < 3) {
            sp2C = TRUE;
        }
    }
    if (D_80127090[7]) {
        sp2C = FALSE;
        player_setHealthHudVisible(0);
        meter_pauseForFrame(1);
        meter_updateAirHudVisibility(0);
        sp24 = func_800D2820(0xCF) || func_800D2820(0xCD);
        if (D_80127090[8] != 0x11) {
            hud_hideItem(0xC9);
            sp24 |= func_800D2820(0xC9);
        }
        if (!sp24) {
            temp_v0 = D_80127090[7];
            D_80127090[7] = 0;
            if (temp_v0 == 1) {
                player_setHealthIcon(D_80127090[8]);
                player_refreshHealthHud(1);
                D_80127090[8] = 0;
            } else {
                D_80127090[6] = 0;
            }
        }
    }
    if (func_80090128() && sp2C && D_80127090[5] == 0) {
        player_refreshHealthHud(0);
    }
}

void func_800A1618(s32 arg0) {
    D_80127090[2] = arg0;
}

void player_setHealthHudVisible(s32 arg0) {
    if (arg0 != 0) {
        player_refreshHealthHud(0);
        return;
    }
    hud_hideItem(0xCFU);
}

void player_requestHealthHudSwitch(s32 arg0) {
    if ((arg0 != (*(u8 *)((s8 *)(D_80127090) + 6))) || (((*(u8 *)((s8 *)(D_80127090) + 8)) != 0) && (arg0 != (*(u8 *)((s8 *)(D_80127090) + 8))))) {
        (*(s8 *)((s8 *)(D_80127090) + 7)) = 1;
        (*(u8 *)((s8 *)(D_80127090) + 8)) = (u8) arg0;
    }
}

extern s8 D_80127097;

void func_800A1694(void) {
    D_80127097 = 2;
}

u8 player_isHealthHudSwitchPending(void) {
    return D_80127090[7];
}

u8 func_800A16B0(void) {
    return D_80127090[9];
}

void player_setHealthHudHidden(s32 arg0)
{
    if (arg0 != 0)
    {
        D_80127090[5]++;
        return;
    }
    D_80127090[5]--;
}

void player_startHealthRegenTimer(PlayerState* self)
{
    _batimer_set(self, 0xE, 3.0f);
}

s32 player_getCurrentHealth(PlayerState* self)
{
    if (self->deathmatch != NULL)
    {
        return player_getCharacterHealth(self->unk184, self);
    }
    return transformation_getCurrentHealth(player_getTransformation(self));
}
s32 player_getMaxHealth(PlayerState* self)
{
    if (self->deathmatch != NULL)
    {
        return player_getCharacterMaxHealth(self->unk184, self);
    }
    return transformation_getMaxHealth(player_getTransformation(self));
}

void player_affectCurrentHealth(PlayerState* self, s32 arg1)
{
    TransformationId currentTransform;

    if (self->deathmatch != NULL)
    {
        player_adjustHealth(self->unk184, arg1);
        return;
    }
    currentTransform = player_getTransformation(self);
    if ((arg1 >= 0) || (D_80127090[2] == 0))
    {
        if (transformation_getMaxHealth(currentTransform))
        {
            if (cheat_isActive(9U))
            {
                arg1 = transformation_getMaxHealth(currentTransform);
            }
            transformation_affectCurrentHealth(currentTransform, arg1);
            player_refreshHealthHud(0);
            if (cheat_isActive(4U))
            {
                _batimer_set(self, 0xE, 3.0f);
            }
        }
    }
}

void player_setCurrentHealth(PlayerState* self, s32 arg1)
{
    if (self->deathmatch != NULL)
    {
        player_setCharacterHealth(self->unk184, arg1);
        return;
    }
    transformation_setCurrentHealth(player_getTransformation(self), arg1);
    player_refreshHealthHud(1);
}

void player_setCharacterMaxHealth(PlayerState* self) {
    player_setMaxHealth(self->unk184);
}

void player_updateHealthRegen(PlayerState *arg0) {
    s32 transformation;
    s32 health;

    if (_batimer_decrement(arg0, 0xE)) {
        transformation = player_getTransformation(arg0);
        health = transformation_getCurrentHealth(transformation);
        if ((health != 0) && (health < transformation_getMaxHealth(transformation))) {
            soundEffect_play(8);
            player_affectCurrentHealth(arg0, 1);
        }
    }
}
