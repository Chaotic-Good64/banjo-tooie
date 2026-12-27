#include "core2/1EA78C0.h"
#include "gameflags.h"

// One 0x20-byte entry per meter/counter (value first). Meaning of most fields still unknown.
typedef struct {
    f32 value;
    f32 unk4;
    s16 unk8;
    s16 unkA;
    f32 unkC;
    s16 unk10;
    s8 unk12;
    s8 unk13;
    s8 unk14;
    s8 unk15;
    u8 pad16[2];
    s32 unk18;
    s32 unk1C;
} Meter;

// Per-meter static info, 0x14 bytes each (the symbol points 0xE bytes into each entry).
typedef struct {
    s16 unk0;
    u8 pad2[0x12];
} MeterInfo;

typedef struct {
    Meter meters[9];
    u8 soundSource;
    u8 musicActive;
} Struct_MeterList;
extern Struct_MeterList meter_list;
void func_800FC6B0(s32);
void comusic_stopTrack(u32);
void comusic_setTrackTempo(s32, s32);
s32 sfxsource_freeSfxsourceByIndex(u8);
void sfxsource_play(u8);
u8 sfxsource_playSoundList(u8, f32 *, s16 *);
extern s16 D_8011AA68[];
extern MeterInfo D_8011AA8E[];
// Returns meter/counter entry `id`.
Meter *meter_get(s32 id);
f32 ml_map_f(f32, f32, f32, f32, f32);
void meter_updateCount(Meter *, s32, s32);
// Everything the honey/air meter code remembers, seen as one block (MeterState plus the three variables behind it).
typedef struct { s16 limits[4]; s16 unk8; s16 unkA; s8 unkC; u8 padD[3]; f32 unk10; f32 unk14; f32 unk18; s32 unk1C; } Struct_8012B160;
typedef struct { s16 limits[4]; s16 unk8; s16 unkA; s8 unkC; f32 unk10; } MeterState;
MeterState D_8012B160;
f32 D_8012B174;
f32 D_8012B178;
s32 D_8012B17C;
s32 meter_isValueCrossingBelow(Meter *, f32);
void hud_setItemValue(u32, u32, u32);
void meter_updateValueFromCount(Meter *, s32);
s32 map_getUpdateState();
void meter_updateAirValue();
void meter_updateAirDamage();
s32 meter_isAirDrainAllowed();
s32 player_isHealthHudSwitchPending();
extern s16 D_8011AA30[][3];
extern f32 D_8011AA80[][5];
extern s16 D_8012B15E[];
f32 meter_getAirCapacity(s32);
s32 meter_getAirDrainType(void);
void meter_setCount(s32, s32);
// Meter 1's maximum: 10 once flag 0x1BF is set, otherwise 6 (an upgrade).
s32 meter_getMaxAirCount(void);

Meter *meter_get(s32 id) {
    return &meter_list.meters[id];
}

void meter_setHudCount(Meter *meter, s32 i) {
    hud_setItemValue(D_8011AA30[i][0], meter->unkA, 0);
}

void meter_updateValueFromCount(Meter *meter, s32 id) {
    meter->value = ml_map_f(meter->unkA, 0.0f, meter->unk10, 0.0f, meter->unkC);
    meter_setHudCount(meter, id);
}

void meter_updateCount(Meter *arg0, s32 arg1, s32 arg2) {
    arg0->unkA = (s16) (s32) (ml_map_f(arg0->value, 0.0f, arg0->unkC, 1.0f, (f32) arg0->unk10 + 1.0f) - 0.0001f);
    if (arg2 != 0) {
        meter_setHudCount(arg0, arg1);
    }
}

void meter_resetAll(void) {
    Meter *temp_v0;
    s32 var_s0;

    var_s0 = 0;
    do {
        temp_v0 = meter_get(var_s0);
        temp_v0->unk8 = 0;
        var_s0 += 1;
        temp_v0->value = 0.0f;
        temp_v0->unk4 = 0.0f;
        temp_v0->pad16[0] = 0;
        temp_v0->unk15 = 0;
        temp_v0->unk14 = 0;
        temp_v0->unk12 = 0;
        temp_v0->unk13 = 0;
        temp_v0->unk18 = 0;
        temp_v0->unk1C = 0;
        temp_v0->unkA = temp_v0->unk8;
    } while (var_s0 != 9);
}

s32 meter_isAllowedToRun(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u16 temp_v0;

    temp_v0 = D_8011AA30[arg0][2];
    if ((arg1 != 0) && (temp_v0 & 4)) {
        return 0;
    }
    if ((arg2 != 0) && (temp_v0 & 1)) {
        return 0;
    }
    if ((arg3 != 0) && (temp_v0 & 2)) {
        return 0;
    }
    if ((arg4 != 0) && (temp_v0 & 8)) {
        return 0;
    }
    return 1;
}

u32 character_getActiveIndex(void);
f32 time_getUnclampedDelta();
int func_800DB9B0(void);
s32 character_isUncontrolled(s32);
int character_isControlsLocked(s32);
s32 character_isUsingDrone(s32);
s32 meter_isAllowedToRun(s32, s32, s32, s32, s32);
void meter_updateWarningSounds(Meter *, s32, s32);
void meter_updateCount(Meter *, s32, s32);

void meter_updateAll(void) {
    f32 temp_f22;
    s32 temp_s0;
    s32 temp_s5;
    s32 temp_s6;
    s32 temp_s7;
    s32 temp_fp;
    s32 var_s1;
    s32 temp_v0;
    Meter *meter;
    void (*callback)(s32, s32);
    s32 arg;

    if (map_getUpdateState() != 2) {
        return;
    }
    temp_s0 = character_getActiveIndex();
    temp_f22 = time_getUnclampedDelta();
    temp_s5 = func_800DB9B0();
    temp_s6 = character_isUncontrolled(temp_s0);
    temp_s7 = character_isControlsLocked(temp_s0);
    temp_fp = character_isUsingDrone(temp_s0);
    for (var_s1 = 0; var_s1 < 9; var_s1++) {
        meter = meter_get(var_s1);
        temp_v0 = meter_isAllowedToRun(var_s1, temp_s5, temp_s6, temp_s7, temp_fp);
        if (meter->unk12 > 0 && (u8) meter->unk13 == 0 && (u8) meter->unk14 == 0 && temp_v0) {
            meter->unk4 = meter->value;
            meter->unk8 = meter->unkA;
            meter->value -= temp_f22;
            if (meter->value < 0.0f) {
                meter->value = 0.0f;
                if (meter->unk18 != 0) {
                    callback = (void (*)(s32, s32)) meter->unk18;
                    arg = meter->unk1C;
                    meter->unk18 = 0;
                    meter->unk1C = 0;
                    callback(var_s1, arg);
                }
                meter->unk12 = 0;
            }
            meter_updateCount(meter, var_s1, 1);
        }
        if (D_8011AA30[var_s1][1] != 0) {
            meter_updateWarningSounds(meter, var_s1, temp_v0);
        }
        meter->unk14 = 0;
    }
}


void meter_freeWarningSounds(void) {
    if (meter_list.soundSource != 0) {
        sfxsource_freeSfxsourceByIndex(meter_list.soundSource);
        meter_list.soundSource = 0U;
    }
    if (meter_list.musicActive != 0) {
        comusic_stopTrack(0x92);
        meter_list.musicActive = 0U;
    }
}

void meter_setPaused(s32 id, s32 arg1) {
    meter_get(id)->unk13 = arg1;
}

void meter_pauseForFrame(s32 id) {
    meter_get(id)->unk14 = TRUE;
}

void func_800CE88C(s32 id, s32 increase) {
    Meter *meter = meter_get(id);

    if (increase) {
        meter->unk12++;
    } else if (meter->unk12 != 0) {
        meter->unk12--;
    }
}

void func_800CE8D8(s32 id, f32 value, s32 arg2) {
    Meter *meter = meter_get(id);

    meter->unk15 = 0;
    meter->unk18 = 0;
    meter->unk10 = arg2;
    meter->unkA = arg2;
    meter->unk8 = arg2;
    meter->unkC = value;
    meter->unk4 = value;
    meter->value = value;
}

void meter_setEmptyCallback(s32 id, s32 arg1, s32 arg2) {
    Meter *m = meter_get(id);

    m->unk18 = arg1;
    m->unk1C = arg2;
}

s32 meter_getEmptyCallback(s32 id) {
    return meter_get(id)->unk18;
}

void meter_setValue(s32 arg0, f32 arg1, s32 arg2) {
    Meter *temp_v0;

    temp_v0 = meter_get(arg0);
    if (temp_v0->unkC < arg1) {
        temp_v0->unkC = arg1;
    }
    temp_v0->unk4 = arg1;
    temp_v0->value = arg1;
    meter_updateCount(temp_v0, arg0, arg2 == 0);
}

void meter_setCount(s32 id, s32 arg1) {
    Meter *meter = meter_get(id);

    if (meter->unk10 < arg1) {
        meter->unk10 = arg1;
    }
    meter->unk8 = arg1;
    meter->unkA = arg1;
    meter_updateValueFromCount(meter, id);
}

void func_800CEA38(s32 id, s32 arg1) {
    meter_get(id)->unk15 = arg1;
}


// Returns a meter's current value.
f32 meter_getValue(s32 id) {
    return meter_get(id)->value;
}

s16 meter_getCount(s32 id) {
    return meter_get(id)->unkA;
}

s32 meter_isActive(s32 id) {
    return meter_get(id)->unk12 > 0;
}

// TRUE if the meter's value is 0.
s32 meter_isEmpty(s32 id) {
    return meter_getValue(id) == 0.0f;
}

s32 meter_isValueCrossingBelow(Meter *meter, f32 arg1) {
    if (meter->unk12 != 0 && arg1 <= meter->unk4 && meter->value < arg1) {
        return TRUE;
    }
    return FALSE;
}

void meter_hasDroppedBelow(s32 id, f32 arg1) {
    meter_isValueCrossingBelow(meter_get(id), arg1);
}

s32 func_800CEB80(s32 arg0, s32 arg1) {
    Meter *temp_v0;

    temp_v0 = meter_get(arg0);
    if ((temp_v0->unk12 != 0) && (arg1 < temp_v0->unk8) && (arg1 >= temp_v0->unkA)) {
        return 1;
    }
    return 0;
}

void meter_updateHudVisibility(s32 arg0, s32 arg1) {
    s32 idx = character_getActiveIndex();

    if (arg1 && meter_isAllowedToRun(arg0, func_800DB9B0(), character_isUncontrolled(idx), character_isControlsLocked(idx), character_isUsingDrone(idx))) {
        meter_setHudCount(meter_get(arg0), arg0);
        return;
    }
    hud_hideItem(D_8011AA30[arg0][0]);
}

void meter_updateWarningSounds(Meter *meter, s32 id, s32 arg2) {
    s32 isLow;
    s32 isCritical;
    s32 isActive;

    isLow = 1.0f < meter->value && meter->value < 5.0f;
    isCritical = 0.0f < meter->value && meter->value < 1.0f;
    isActive = meter->unk12 > 0 && !(u8) meter->unk13 && !(u8) meter->unk14 && (!arg2 || (u8) meter->unk15);
    if (!isActive) {
        isCritical = FALSE;
        isLow = FALSE;
    }
    if (isLow || isCritical || meter->pad16[0]) {
        if (isLow) {
            if (!meter_list.musicActive) {
                func_800FC6B0(0x92);
                meter_list.musicActive = TRUE;
            }
            comusic_setTrackTempo(0x92, (meter->value - 1.0f) * 200000.0f / (5.0f - 1.0f) + 200000.0f);
        } else if (meter_list.musicActive) {
            comusic_stopTrack(0x92);
            meter_list.musicActive = FALSE;
        }
        if (isCritical) {
            if (!meter_list.soundSource) {
                meter_list.soundSource = sfxsource_playSoundList(0, NULL, D_8011AA68);
            }
            sfxsource_play(meter_list.soundSource);
        } else if (meter_list.soundSource) {
            sfxsource_freeSfxsourceByIndex(meter_list.soundSource);
            meter_list.soundSource = 0;
        }
        meter->pad16[0] = isLow || isCritical;
    }
}

f32 meter_getAirCapacity(s32 i) {
    return D_8011AA80[i][0] * meter_getMaxAirCount();
}

f32 func_800CEF48(s32 id) {
    return D_8011AA8E[id].unk0;
}


void meter_resetSavedAir(void) {
    D_8012B160.unk10 = 0.0f;
}

void meter_initAir(void) {
    s32 i;

    func_800CE8D8(1, meter_getAirCapacity(0), meter_getMaxAirCount());
    if (D_8012B160.unk10 != 0.0f) {
        meter_setValue(1, D_8012B160.unk10, 1);
    }
    for (i = 0; i < 4; i++) {
        D_8012B160.limits[i] = 9;
    }
    D_8012B160.unk8 = 0;
    D_8012B160.unkA = meter_getCount(1);
    D_8012B160.unkC = 0;
}

f32 meter_getValue(s32);
void meter_pauseForFrame(s32);
void meter_setValue(s32, f32, s32);
s16 meter_getCount(s32);
s32 meter_isActive(s32);
f32 time_getDelta(void);
void sfxsource_playOneShot(s32, f32, s32);
void comusic_restartTrack(s32, s32);

typedef struct {
    f32 unk0;
    s16 unk4;
    s16 unk6;
    f32 unk8;
    s16 unkC;
    f32 unk10;
} Struct_1EA78C0_AA80;

void meter_updateAirValue(void) {
    s32 sp24;
    s32 sp20;
    f32 sp1C;
    f32 sp18;
    Struct_1EA78C0_AA80 *entry;
    f32 value;
    s32 a;
    s32 b;

    sp24 = meter_isActive(1) + D_8012B160.unk8;
    sp1C = meter_getValue(1);
    sp18 = meter_getAirCapacity(0);
    if (meter_isAirDrainAllowed() == 0) {
        meter_pauseForFrame(1);
        return;
    }
    if ((sp24 == 0) && (sp1C < sp18)) {
        sp1C += time_getDelta();
        if (sp18 < sp1C) {
            sp1C = sp18;
        }
        meter_setValue(1, sp1C, 0);
    }
    sp20 = meter_getCount(1);
    if (sp20 != D_8012B160.unkA) {
        entry = (Struct_1EA78C0_AA80 *)D_8011AA80[meter_getAirDrainType()];
        value = entry->unk8;
        a = entry->unk4;
        b = entry->unk6;
        if (value >= 0.0f) {
            sfxsource_playOneShot(a, value, b);
        } else {
            comusic_restartTrack(a, b);
        }
        D_8012B160.unkA = sp20;
    }
}

void func_800CF160(f32 arg0, s32 arg1) {
    ((Struct_8012B160 *) &D_8012B160)->unkC = TRUE;
    ((Struct_8012B160 *) &D_8012B160)->unk14 = arg0;
    ((Struct_8012B160 *) &D_8012B160)->unk1C = arg1;
    ((Struct_8012B160 *) &D_8012B160)->unk18 = 0.0f;
}


void meter_stopAirDamage(void) {
    D_8012B160.unkC = 0;
}

void activePlayer_setHealthHudVisible(u32 a0);
s32 timer_reachedZero(f32*);
s32 activePlayer_getCurrentHealth();
s32 character_checkInterrupt(s32, u32);

void activePlayer_decrementCurrentHealth(void);
void meter_updateAirDamage(void) {
    if (meter_getAirFraction() != 0.0f) {
        meter_stopAirDamage();
        return;
    }
    if (meter_isAirDrainAllowed() != 0) {
        meter_updateAirHudVisibility(1U);
        activePlayer_setHealthHudVisible(1);
        timer_reachedZero(&D_8012B178);
        if (((Struct_8012B160 *) &D_8012B160)->unk18 <= 0.0f) {
            D_8012B178 = D_8012B174;
            activePlayer_decrementCurrentHealth();
            if (activePlayer_getCurrentHealth() == 0) {
                character_checkInterrupt(character_getActiveIndex(), D_8012B17C);
                meter_stopAirDamage();
            }
        }
    }
}

void meter_updateAir(void) {
    if (map_getUpdateState() == 2) {
        meter_updateAirValue();
        if ((u8)D_8012B160.unkC) {
            meter_updateAirDamage();
        }
    }
}

void meter_saveAirValue(void) {
    D_8012B160.unk10 = meter_getValue(1);
}

s32 cheat_isActive(u32);
s32 character_checkInterrupt(s32, u32);
void func_800CF734(s32, s32);
void meter_startAirDrain(s32 arg0) {
    s32 pad;
    f32 sp20;
    f32 sp1C;

    if (cheat_isActive(9) == 0) {
        ((Struct_8012B160 *) &D_8012B160)->limits[meter_isActive(1)] = (s16) arg0;
        sp20 = meter_getAirFraction();
        sp1C = meter_getAirCapacity(arg0);
        func_800CE8D8(1, sp1C, meter_getMaxAirCount());
        meter_setValue(1, sp20 * sp1C, 0);
        meter_setEmptyCallback(1, (s32) func_800CF734, 0);
        func_800CE88C(1, 1);
        if (character_isCoughingEnabled(character_getActiveIndex()) != 0) {
            if (func_800CEF48(arg0) == 0.0f) {
                character_checkInterrupt(character_getActiveIndex(), 0x57);
            }
        } else if (func_800CEF48(arg0) != 0.0f) {
            character_checkInterrupt(character_getActiveIndex(), 0x56);
        }
    }
}

void meter_addAirByCount(s32 arg0) {
    f32 value;
    f32 maximum;
    value = meter_getValue(1);
    maximum = meter_getAirCapacity(meter_getAirDrainType());
    value += ((f32)arg0 * maximum) / (f32)meter_getMaxAirCount();
    if (maximum < value) {
        value = maximum;
    }
    meter_setValue(1, value, 0);
}

s32 cheat_isActive(u32);
s32 character_checkInterrupt(s32, u32);

void meter_stopAirDrain(void) {
    s32 pad;
    f32 sp20;
    f32 sp1C;
    s32 temp_a0;
    s32 temp_v0;

    if (cheat_isActive(9) == 0) {
        temp_v0 = meter_isActive(1);
        temp_a0 = temp_v0;
        if (((Struct_8012B160 *) &D_8012B160)->unk8 != 0) {
            ((Struct_8012B160 *) &D_8012B160)->unk8 = (s16) (((Struct_8012B160 *) &D_8012B160)->unk8 - 1);
            return;
        }
        if (temp_v0 > 0) {
            ((Struct_8012B160 *) &D_8012B160)->limits[temp_a0] = 9;
            sp20 = meter_getAirFraction();
            func_800CE88C(1, 0);
            sp1C = meter_getAirCapacity(meter_getAirDrainType());
            func_800CE8D8(1, sp1C, meter_getMaxAirCount());
            meter_setValue(1, sp20 * sp1C, 0);
            if (character_isCoughingEnabled(character_getActiveIndex()) != 0) {
                character_checkInterrupt(character_getActiveIndex(), 0x57);
            }
        }
    }
}


s32 meter_isAirDrainAllowed(void) {
    s32 sp1C;
    s32 temp_v0;

    if (game_isDemoActive() != 0) {
        return 0;
    }
    if (cheat_isActive(9) != 0) {
        return 0;
    }
    temp_v0 = character_getActiveIndex();
    sp1C = temp_v0;
    if (character_existsAtIndex(temp_v0) == 0) {
        return 0;
    }
    if (character_isUncontrolled(sp1C) != 0) {
        return 0;
    }
    if (character_includedInTransformMask(sp1C, 0x1A000) != 0) {
        return 0;
    }
    if (bs_getSplitStatus() == 3) {
        return 0;
    }
    return 1;
}

s32 meter_getAirDrainType(void) {
    s32 i = meter_isActive(1);
    s16 ret;

    if (i != 0) {
        ret = D_8012B15E[i];
    } else {
        ret = 0;
    }
    return ret;
}

// Meter 1's value as a fraction of its maximum (for drawing a bar).
f32 meter_getAirFraction(void) {
    s32 pad;
    f32 value = meter_getValue(1);

    return value / meter_getAirCapacity(meter_getAirDrainType());
}

void meter_getAirCount()
{
    meter_getCount(0x1);
}


s32 meter_getMaxAirCount(void) {
    s32 var_v1;

    if (flag_getValue(FLAG_1BF_PROGRESS_ROYSTEN_RESCUED) != 0) {
        var_v1 = 0xA;
    } else {
        var_v1 = 6;
    }
    return var_v1;
}

// Sets flag 0x1BF (the upgrade) and raises meter 1's maximum to match.
void meter_setAirUpgraded(void) {
    flag_setValueTrue(FLAG_1BF_PROGRESS_ROYSTEN_RESCUED);
    meter_setCount(1, meter_getMaxAirCount());
}


void func_800CF734(s32 arg0, s32 arg1) {
    f32 *temp_v0_2;
    s32 temp_v0;
    s32 temp_v0_3;
    s32 var_s0;

    temp_v0 = meter_getAirDrainType();
    if (D_8011AA80[temp_v0][4] > 0.0f) {
        temp_v0_2 = D_8011AA80[temp_v0];
        func_800CF160(temp_v0_2[4], (s32) (*(s16 *)((s8 *)(temp_v0_2) + 0xC)));
    }
    temp_v0_3 = meter_isActive(1);
    var_s0 = 0;
    if (temp_v0_3 > 0) {
        do {
            meter_stopAirDrain();
            var_s0 += 1;
        } while (var_s0 < temp_v0_3);
    }
    D_8012B160.unk8 = (s16) temp_v0_3;
    meter_setEmptyCallback(1, (s32) func_800CF734, 0);
}

void meter_updateAirHudVisibility(u32 arg0) {
    if ((meter_isAirDrainAllowed() && !player_isHealthHudSwitchPending()) || arg0 == 0) {
        meter_updateHudVisibility(1, arg0);
    }
}

void func_800CF840(s32 arg0) {
    meter_setPaused(1, arg0);
}
