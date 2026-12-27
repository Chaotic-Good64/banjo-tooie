#include "common.h"

typedef struct {
    u8 pad0[0x2];
    u16 unk2;
} Struct_gs_worldDll_arg0;

typedef struct {
    s16 unk0;
    u16 unk2;
    s32 unk4;
    s16 unk8;
    u8 padA[4];
    u16 unkE;
} Struct_gsworldDll;

s32 _gcsectionDll_getSectionIndex(s32);
s32 _gcstatusDll_getPlayerCount();
void func_800D8800(void);
void graphics_resetPointProjections(void);
void func_800E8A60(void);
void map_setUpdateEnabled(s32);
void func_800EA34C(s32);
void func_800D9FFC(void);
void midiSoundPlayer_getState(void);
void func_8010052C(void);
void vtxList_initResourceSeed(void);
void collision_initProviders(void);
void idworldmake_entrypoint_4(void);
void light_init();
void mapModel_initCollision(void);
void collisions_resetColor(void);
void gldialog_resetState(void);
void mapRider_init(void);
void actor_initWorld(void);
void actorMarker_init(void);
void cube_initPropPools(void);
void gcgoto_resetTransitionState(void);
void spline_init(void);
void cadbmgr_init(void);
void spawnableActorList_new(void);
void pem_resetEmitterSlots(void);
void pem_initAll(void);
void graphics_resetWeatherEmitters(void);
void func_800BFCBC(void);
void sky_init();
void collision_initActiveTriangles(void);
void gcbound_initTables();
void cube_init();
void mapModel_reset(void);
void func_800D5250();
void func_800C00BC();
void flag_resetImmediateBits(void);
void glintrosyncDll_setMapSpeed(s32 arg0);
void spline_initSystem();
void glhittableDll_init(void);
void actor_cleanupWorld(void);
s32 character_initAll(s32 arg0);
void camShake_resetAll(void);
void comusic_initMapTheme(void);
void gccubesearch_init(void);
void chbounce_resetSpawnDefaults(void);
void camera_placeAllAtStart();
void func_800B5DFC(void);
void actor_updateManager(void);
void _glcutDll_stop(void);
s32 _cadbio_load(s32);                        /* extern */
s32 _gsmaker_free(s32);                       /* extern */
s32 _gsmaker_isExpectedTag(s32, s32);                 /* extern */
s32 _gsmaker_openMapAsset(s32);                     /* extern */
s32 gfxBuffers_sync();                                  /* extern */
s32 cube_initProps(s32);                               /* extern */
s32 cube_loadProps(s32);                               /* extern */
s32 light_loadMapAssets(s32);                               /* extern */

void func_8080054C_gsworldDll(s32 arg0, s32 arg1, s32 arg2);

void gsworldDll_loadMapAssets(s32 arg0, s32 arg1) {
    s32 temp_v0;

    gfxBuffers_sync();
    temp_v0 = _gsmaker_openMapAsset(arg0);
    if (_gsmaker_isExpectedTag(temp_v0, 0) == 0) {
        do {
            if (_gsmaker_isExpectedTag(temp_v0, 2) == 0) {
                if (_gsmaker_isExpectedTag(temp_v0, 1) != 0) {
                    cube_initProps(temp_v0);
                } else if (_gsmaker_isExpectedTag(temp_v0, 4) != 0) {
                    light_loadMapAssets(temp_v0);
                } else if (_gsmaker_isExpectedTag(temp_v0, 5) == 0) {
                    if (_gsmaker_isExpectedTag(temp_v0, 6) != 0) {
                        _cadbio_load(temp_v0);
                    } else if (_gsmaker_isExpectedTag(temp_v0, 7) != 0) {
                        cube_loadProps(temp_v0);
                    }
                }
            }
        } while (_gsmaker_isExpectedTag(temp_v0, 0) == 0);
    }
    _gsmaker_free(temp_v0);
}

void gsworldDll_free(Struct_gs_worldDll_arg0 *arg0) {
    _gccollectDll_clearPendingSpawns();
    map_setUpdateState(3);
    func_800C00E0();
    _sufade_freeColors();
    _subaddierouteDll_free();
    gccubesearch_cleanup();
    func_800D8800();
    spline_freeSystem();
    actor_freeWorld();
    mapRider_free();
    _glcutDll_stopIfActive();
    character_destroyClockwork();
    graphics_freeSimpleText();
    hud_clearItemSlots();
    _chbounce_entrypoint_1();
    camShake_stopAll();
    cadbmgr_free();
    pem_freeWorldEmitters();
    pem_freeAll();
    partEmitMgr_freeAllEmitters();
    graphics_freeWeather();
    _gcgoto_entrypoint_12();
    cube_free();
    func_800CB9AC();
    func_800C5770();
    mapModel_free();
    func_800BFCB4();
    light_freeAll();
    sky_free();
    _idworldmake_free();
    vtxList_freeBuffers();
    vtxList_freeAllResources();
    _sulights_free();
    spline_free();
    collision_freeActiveTriangles();
    actor_freeAllModelResources();
    sfxsource_freeAllPools();
    inflate_freeAll();
    map_freeWorldResources();
    func_800C6A60();
    mapCubeCount_free();
    func_800EBC04();
    _gldialog_entrypoint_3();
    comusic_unloadMapSong(arg0->unk2);
    modelRender_freeTextureAnims();
    func_800E8B04();
    mapFog_reset();
    graphics_freeProjectedPoints();
    mapMirror_free();
}

void gsworldDll_load(Struct_gsworldDll *world, s32 map, s32 arg2, s32 arg3) {
    world->unkE = world->unk2;
    world->unk0 = 3;
    world->unk2 = map;
    world->unk4 = _gcsectionDll_getSectionIndex(map);
    world->unk8 = arg2;
    game_setMapMemoryLimit(map);
    func_800D8800();
    mapMirror_initForCurrentMap();
    graphics_resetPointProjections();
    func_800E8A60();
    map_setUpdateEnabled(1);
    func_800EA34C(1);
    func_800D9FFC();
    func_800A5320();
    mapFog_loadMapZones();
    midiSoundPlayer_getState();
    func_8010052C();
    vtxList_initResourceSeed();
    collision_initProviders();
    _idworldmake_entrypoint_4();
    light_init();
    mapModel_initCollision();
    _gcwater_updateFlag();
    collisions_resetColor();
    _gldialog_resetState();
    mapRider_init();
    actor_initWorld();
    actorMarker_init();
    cube_initPropPools();
    _gcgoto_resetTransitionState();
    spline_init();
    cadbmgr_init();
    spawnableActorList_new();
    pem_resetEmitterSlots();
    pem_initAll();
    graphics_resetWeatherEmitters();
    func_800BFCBC();
    sky_init();
    collision_initActiveTriangles();
    gcbound_initTables();
    cube_init();
    hud_initItemSlots();
    if (arg3 != 0xF) {
        gsworldDll_loadMapAssets(map, arg3);
    }
    mapModel_reset();
    mapCubeCount_init();
    func_800D5250();
    func_800C00BC();
    flag_resetImmediateBits();
    _glintrosyncDll_setMapSpeed(map);
    spline_initSystem();
    _glhittableDll_init();
    sfxsource_initPools();
    actor_cleanupWorld();
    character_initAll(_gcstatusDll_getPlayerCount());
    camShake_resetAll();
    comusic_initMapTheme();
    gccubesearch_init();
    _chbounce_resetSpawnDefaults();
    camera_placeAllAtStart(world->unk8);
    func_800B5DFC();
    actor_updateManager();
    _glcutDll_stop();
}

void gsworldDll_setUpdateState(s16 *arg0, s32 arg1) { gfxBuffers_sync(); camera_enableAll(*arg0,arg1); func_800C2A5C(*arg0,arg1); comusic_updateMusicMode(*arg0,arg1); gccubesearch_setEnabled(*arg0,arg1); partEmitMgr_setUpdateEnabled(*arg0,arg1); *arg0=arg1; }

void func_8080054C_gsworldDll(s32 arg0, s32 arg1, s32 arg2) {
}

void gsworldDll_loadWorldFile(void *arg0) {
    func_8080054C_gsworldDll(1, (s32) (*(u16 *)((s8 *)(arg0) + 2)), (s32) "world.gs");
}
