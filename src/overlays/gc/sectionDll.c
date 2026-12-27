#include "common.h"

s32 _gclevel_getLevelIndex();                        /* extern */
s32 _gcstatusDll_getPlayerCount();                   /* extern */
s32 player_initSectionHealthState(s32);                               /* extern */
s32 func_800F9178();                                  /* extern */
s32 gcsectionDll_getSectionIndex(s32);                 /* extern */
s32 gcsectionDll_hasSectionFlag(s32, s32);              /* extern */
s32 gfxBuffers_allocLarge(s32);                       /* extern */

void gcsectionDll_setupLevelState(s32 arg0, s32 arg1) {
    s32 temp_v0;

    temp_v0 = _gclevel_getLevelIndex();
    if ((temp_v0 >= 0xF) && (temp_v0 < 0x20)) {
        if (gcsectionDll_hasSectionFlag(gcsectionDll_getSectionIndex(arg0), 0x20) != 0) {
            gfxBuffers_allocLarge(_gcstatusDll_getPlayerCount());
        } else if (arg0 == 0x189) {
            gfxBuffers_allocLarge(0);
        }
        func_800F9178();
        player_initSectionHealthState(arg0);
    }
}

extern u8 D_8012762C;

void gcsectionDll_freeMapSystems(s32 reset) {
    s32 level = D_8012762C;

    if (reset) {
        game_savePendingProgress();
        _glglobalsettings_save();
    }
    if (level > 0 && level < 0x20) {
        gfxBuffers_freeLarge();
    }
    rumble_stopAll();
    func_800C0A2C();
}

typedef struct {
    s16 map;
    s16 flags;
    u8 level;
    u8 unk5;
} Struct_gcsectionDll_info;
extern Struct_gcsectionDll_info D_80800210_gcsectionDll[];
Struct_gcsectionDll_info *gcsection_getMapInfo(s32 map, s32 arg1) {
    Struct_gcsectionDll_info *info;

    for (info = &D_80800210_gcsectionDll[1]; info->map != 0; info++) {
        if (map == info->map) {
            return info;
        }
    }
    if (arg1) {
        return NULL;
    }
    return NULL;
}



s32 gcsectionDll_getSectionIndex(s32 map) {
    return gcsection_getMapInfo(map, 0) - D_80800210_gcsectionDll;
}

s32 gcsectionDll_hasSectionFlag(s32 index, s32 flags) {
    return (D_80800210_gcsectionDll[index].flags & flags) ? TRUE : FALSE;
}

u8 gcsectionDll_getMapLevel(s32 arg0) {
    return ((u8 *)gcsection_getMapInfo(arg0, 0))[4];
}

s32 gcsectionDll_entrypoint_5(s32 arg0) {
    if (gcsection_getMapInfo(arg0, 1)) {
        return 1;
    }
    return 0;
}
