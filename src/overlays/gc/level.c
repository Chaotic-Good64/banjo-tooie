#include "gc/level.h"

extern u8 D_8012762C;
extern s8 D_8012762D;
extern u8 D_808003C0_gclevel[];

void gclevel_setReturnLocations(s32, s32, s32, s32);
s32 gclevel_updateCompletion(s32, s32, s32);

void gclevel_init(s32 arg0, s32 arg1)
{
    s32 sp1C;
    s32 sp18;

    sp1C = D_8012762C;
    sp18 = gclevel_getLevelIndex(arg0);
    if (map_isTransitionLocked() != 0)
    {
        map_clearTransitionLock();
        return;
    }
    if (gclevel_updateCompletion(arg0, arg1, sp18) != 0)
    {
        D_8012762D = sp18;
    }
    _cosectionstor_clear();
    player_initHealthState();
    meter_resetAll();
    meter_initAir();
    flag_initLevelBuffer();
    bsStoredState_clearTimers();
    gclevel_setReturnLocations(sp1C, sp18, arg0, arg1);
    comusic_resetMode();
}

void gclevel_free(void)
{
    if (map_isTransitionLocked() == 0)
    {
        func_8009E9A0();
        meter_saveAirValue();
        meter_freeWarningSounds();
        _cosectionstor_free();
        badrone_enter();
    }
}

s32 gclevel_getLevelIndex(s32 arg0)
{
    return D_8012762C = _gcsectionDll_getMapLevel(arg0);
}

s32 *gclevel_findLevelEntry(s32);
u32 gclevel_isLevelComplete(u32 arg0) {
    u16 *entry = gclevel_findLevelEntry(arg0);
    if (entry == NULL) {
        return 1U;
    }
    return flag_getValue((enum flag_e) entry[1]);
}


void gclevel_setReturnLocations(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    s16 var_a0;
    s16 var_a1;
    void *unused = &arg3;

    if (arg0 != arg1 && (bs_getStoredTransformation() == 1 || game_isReplayMinigame()))
    {
        if (arg1 == 0xD)
        {
            return;
        }
        if (arg1 != 0x19)
        {
            if (arg1 == 0x1A)
            {
                arg2 = 0x142;
                arg3 = 3;
            }
        }
        else if (arg0 == 0xD)
        {
            return;
        }
        bs_setReturnLocation(arg2, arg3);
    }
    if (!bs_getReturnCount())
    {
        var_a0 = arg2;
        if (arg2 == 0x194)
        {
            arg3 = 1;
            var_a0 = 0x15D;
            var_a1 = 1;
        }
        else
        {
            var_a1 = arg3;
        }
        bs_setReturnLocation(var_a0, var_a1);
    }
}

s32 gclevel_hasLevelFlag(s32 arg0)
{
    if (D_8012762C >= 0xD && D_8012762C < 0x1C)
    {
        return (D_808003C0_gclevel[D_8012762C - 0xD]) & arg0;
    }
    return 0;
}

s32 gclevel_updateCompletion(s32 arg0, s32 arg1, s32 arg2)
{
    u16 *entry = gclevel_findLevelEntry(arg2);
    if (entry == NULL) return 1;
    if (((s16 *)entry)[2] == -1) {
        flag_setValueTrue(entry[1]);
        goto success;
    }
    if (arg0 == ((s16 *)entry)[2] && (arg1 == ((s8 *)entry)[6] || arg1 == ((s8 *)entry)[7])) {
        flag_setValueTrue(entry[1]);
        goto success;
    }
    return flag_getValue(entry[1]);
success:
    return 1;
}

typedef struct {
    s16 unk0;
    u16 flag;
    s16 map;
    s8 exit[2];
} Struct_gclevel_3D0;
extern Struct_gclevel_3D0 D_808003D0_gclevel[10];
s32 *gclevel_findLevelEntry(s32 arg0) {
    s32 i;

    for (i = 0; i < 10; i++) {
        if (arg0 == D_808003D0_gclevel[i].unk0) {
            return (s32 *)&D_808003D0_gclevel[i];
        }
    }
    return NULL;
}
