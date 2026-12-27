#include "core2/1E7F4D0.h"

extern D_80127110_Data D_80127110;

void actor_initManager()
{
    _chbaddieDll_resetQueue(&D_80127110);
}

void actor_initWorld(void) {
    D_80127110.unk0 = heap_alloc(0x2C0);
}


void actor_cleanupWorld(void) {
    _gccollectDll_initLevelJiggies();
    _chbaddieDll_init(&D_80127110);
    _subaddietaxi_updateSavedLocations();
    _cosectionstor_load(map_getCurrent());
    actor_removeByGameFlags();
    actor_freeDeleted();
    if (func_8001E204() == 0) {
        cube_updateCollectables();
    }
}

extern u8 D_80127115;

void actor_updateManager(void) {
    if (D_80127115 != 0) {
        actor_initAndUnloadDistantOverlays();
    }
}


void actor_freeWorld(void) {
    _subaddietaxi_entrypoint_3();
    _chbaddieDll_free(&D_80127110);
}

void actor_setManagerActive(s32 arg0) {
    D_80127115 = arg0;
}

void func_800A5CFC()
{
    actor_updateAll();
}

extern u8 D_80127114;

void actor_updateWorld(void) {
    if (D_80127114 != 0) {
        player_cacheActiveState();
        _chbaddieDll_runQueue(&D_80127110);
    }
    actor_freeDeleted();
}

D_80127110_Data* actor_getManager(void)
{
    return &D_80127110;
}

void actor_defragManager(void) {
    if (D_80127110.unk0 != NULL) {
        D_80127110.unk0 = defrag(D_80127110.unk0);
    }
}
