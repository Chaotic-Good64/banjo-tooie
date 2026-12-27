#include "core2/1E80A70.h"
#include "gameflags.h"

extern s32 D_8011A3F0;
extern s32 D_8011A3F4;
extern D_80127630_unk D_80127630;
extern s16 D_80127632;
extern GraphicsBuffers D_80127658;
extern s32 D_80127674;
extern unkStruct800CA334* D_801276BC;
extern f32 D_80127638;
extern s32 D_80127650;
extern u8 D_8012762C;
extern f32 D_8012763C;
extern u8 D_80127647;
extern s32 D_80127678;
extern s16 D_80127634;
extern s32 D_8011A3F8[];
extern s32 D_8011A418;

extern s16 D_8011A420[][4];

extern unk_D_80127688 D_80127688[];
extern unk_D_80127670 D_80127670;


void coords_setPositionComponents(f32, f32, f32);
void coords_setPitchYawRoll(f32, f32, f32);
void coords_setCameraDistance(f32);
void coords_update(void);

void func_800A7A18(s32, s32);

void func_800A7A6C(s32, s32);

void light_applyMapMusicStyle(void);
void modelRender_defrag(void);

void camera_updateViewport(s32);

s32 map_getViewportLayout();
void map_getViewportBounds();



GraphicsBuffers* graphics_getGraphicsBuffer(void)
{
    return &D_80127658;
}

void map_initCamera(void)
{
    coords_setPositionComponents(0, 0, 0);
    coords_setPitchYawRoll(-30.0f, 30.0f, 0);
    coords_setCameraDistance(6000.0f);
    coords_update();
}

void map_defragResources(void) {
    s32 i;

    func_800D58CC();
    func_8001A570();
    defrag_resetState();
    for (i = 0; i < 15; i++) {
        heap_defragHandles(1);
        modelRender_defrag();
        _cosectionstor_defragment();
        transition_defragAll();
        graphics_defragSimpleText();
        func_800D58AC();
        inflate_defrag();
        timedFunc_defrag();
        comusic_defragRequestLists();
        func_800A9D00();
        transition_defragAll();
        vector_defragLightLists();
        anim_defragCache();
        scoreState_defrag();
        inventory_defrag();
    }
}

void map_load(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 sp1C;
    s32 sp18;

    sp1C = (s32) D_8012762C;
    sp18 = _gcsectionDll_getMapLevel(arg0);
    cube_clearPlatformRiders();
    _gcsectionDll_freeMapSystems(1);
    if ((arg3 != 0) || (arg2 != 0) || (sp18 != sp1C)) {
        _gclevel_free();
        if (arg3 != 0) {
            _clearScoreStates();
            _gcgame_reset(1);
        }
        _gclevel_init(arg0, arg1);
    }
    _gcsectionDll_setupLevelState(arg0, arg1);
    func_801101C0();
    gcbound_init(arg0, arg1);
    ovl_unloadAll();
    map_loadWorld(arg0, arg1, 0);
    map_initCamera();
}

void map_freeSystems(s32 arg0) {
    map_freeWorld();
    gcbound_free();
    sfxsource_freeFinishedSounds();
    comusic_update();
    gfxBuffers_sync();
    asset_freeUnused();
    func_800D58CC();
    anim_shrinkCache();
    ovl_unloadAll();
    if (arg0 != 0) {
        map_defragResources();
    }
}

void map_drawFrame(s32 arg0, s32 arg1) {
    Mtx* sp24;
    Vtx* sp20;

    sp24 = D_80127658.mtx;
    sp20 = D_80127658.vtx;
    do {} while (0);
    map_updateViewCameras();
    gcbound_updateClipPlanes();
    character_resetAllModelStates();
    map_beginViewportDraw(&D_80127658, arg1);
    while (map_drawNextViewport(&D_80127658, -1, arg1) != 0) {
        map_drawWorld(map_getActiveViewport(), arg1);
    }
    map_endViewportDraw(&D_80127658, arg1);
    if (D_80127632 == 5) {
        bsDroneGoTo_update(&D_80127658);
    }
    if (map_isDrawEnabled() != 0) {
        actor_drawProps(3, &D_80127658);
    }
    func_800C0984(&D_80127658);
    gctransitionDll_drawAll(&D_80127658, arg1);
    func_800C0130(&D_80127658);
    if (map_isDrawEnabled() != 0) {
        actor_drawProps(4, &D_80127658);
    }
    hud_drawItemSlots(&D_80127658);
    graphics_drawText(&D_80127658);
    gctransitionDll_drawMapTransition(&D_80127658, arg1);
    gfx_endFrameDisplayList(&D_80127658);
    osWritebackDCache(sp24, (D_80127658.mtx - sp24) * sizeof(Mtx));
    osWritebackDCache(sp20, (D_80127658.vtx - sp20) * sizeof(Vtx));
    func_800F51A8();
    graphics_resetFontCache();
    func_800FFC90();
    map_setActiveViewport(0);
}

void map_setPendingMode(s32 arg0, s32 arg1)
{
    D_80127630.unk1A = arg0 + 1;
    D_80127630.unk1B = arg1;
}

void map_setGameMode(s32 arg0, s32 arg1) {
    s32 sp1C;

    sp1C = D_80127632;
    if (((D_80127632 == 3) && (arg0 != 4)) || ((D_80127632 == 4) && (arg0 != 3))) {
        timedFunc_clearAll();
    }
    if ((D_80127632 == 4) && (arg0 != 4)) {
        func_800C0920();
    }
    if (D_80127632 == 5) {
        game_restoreProgress();
    }
    D_80127632 = arg0;
    switch (D_80127632) {
    case 2:
        map_setUpdateState(3);
        break;
    case 5:
        game_initAttractMode();
    case 3:
        if (sp1C != 4) {
            map_setUpdateState(2);
        }
        if ((arg1 != 0) && (D_80127647 == 0)) {
            gctransitionDll_startDefaultMapStyle();
        }
        D_8012763C = 0.0f;
        break;
    case 4:
        map_setUpdateEnabled(0);
        controller_update();
        func_800C08F8();
        break;
    }
}

void map_loadWithMode(s32 arg0) {
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;

    comusic_update();
    _glintrosyncDll_start(D_80127630.mapValue);
    gfxBuffers_sync();
    sp34 = D_80127630.unk16;
    sp30 = D_80127630.unk15;
    sp2C = D_80127630.unk14;
    sp28 = D_80127630.mapValue;
    sp24 = (u8)D_80127630.entranceIndex;
    sp20 = D_80127630.unk0;
    D_80127630.unk16 = 0;
    D_80127630.unk15 = 0;
    D_80127630.unk14 = 0;
    D_80127630.mapValue = 0;
    D_80127630.entranceIndex = 0;
    map_setGameMode(2, 0);
    D_80127630.unk1C = arg0;
    actor_setManagerActive(0);
    if ((flag_getAndSetValue(FLAG2_647_UNK, 0) == 0) || (_gcsectionDll_getMapLevel(D_80127630.mapValue) == D_8012762C)) {
        if (flag_getValue(FLAG2_650_UNK) == 0) {
            _cosectionstor_save(map_getCurrent());
        }
    }
    map_freeSystems(1);
    map_load(sp28, sp24, sp30, sp34);
    actor_setManagerActive(1);
    actor_updateManager();
    ovl_unloadAll();
    _glintrosyncDll_update();
    D_80127630.unk0 = sp20;
    D_80127630.unk1C = 2;
    map_setGameMode(arg0, sp2C);
    framebuffer_setAlternateBuffer();
}

void map_updateAndDraw(s32 arg0) {
    Gfx* sp1C;
    Gfx* sp18;

    gfxBuffers_flip(&D_80127658);
    if (D_80127634 != 0) {
        gfxBuffers_flip(&D_80127658);
    }
      sp1C = D_80127658.gfx;
    map_drawFrame(framebuffer_getShownIndex(), arg0);
    if (D_80127634 == 0) {
        sp18 = D_80127658.gfx;
        framebuffer_present();
        if (D_80127650 == 0) {
            if (heap_isFragmented(0.4f) != 0) {
                map_defragAll();
            }
        }
        graphics_updateProjectedPoints();
        func_8001A270(sp1C, sp18);
    }
    vp_clearRefreshFlags();
    coords_resetProjection();
    D_80127634 = 0;
    D_80127650 = 0;
}

void map_travelToTarget(MapId arg0, s32 arg1, s32 arg2)
{
    map_setTarget(arg0, arg1);
    map_setTransition(arg2);
    map_activateTransition(1U);
}

void map_startTransitionToTarget(s32 arg0, s32 arg1, s32 arg2) {
    comusic_updateThemeForTransition();
    func_800A7A18(arg0, arg1);
    map_setTransition(arg2);
    map_activateTransition(1U);
}

void map_startTransitionToMap(s32 arg0, s32 arg1, s32 arg2) {
    comusic_updateThemeForTransition();
    func_800A7A6C(arg0, arg1);
    map_setTransition(arg2);
    map_activateTransition(1U);
}

void map_setTarget(MapId arg0, s32 arg1) {
    comusic_stopTracks();
    D_80127630.unk16 = 1;
    D_80127630.unk15 = 0;
    D_80127630.mapValue = (s16) arg0;
    D_80127630.entranceIndex = (s8) arg1;
}

void func_800A7A18(s32 arg0, s32 arg1) {
    comusic_updateThemeForTransition();
    D_80127630.unk16 = 0;
    D_80127630.unk15 = 1;
    D_80127630.mapValue = (s16) arg0;
    D_80127630.entranceIndex = (s8) arg1;
}

void map_setKeepPosition(void) 
{
    D_80127630.unk18 = 1;
}

void func_800A7A6C(s32 arg0, s32 arg1) {
    D_80127630.unk16 = 0;
    D_80127630.mapValue = arg0;
    D_80127630.entranceIndex = arg1;
    D_80127630.unk15 = D_80127630.unk18;
    D_80127630.unk18 = 0;
}

void map_setTransition(s32 arg0) {
    D_80127630.unk14 = (u8) arg0;
    D_80127630.unk17 = 0;
    if ((arg0 != 0) && (func_800C9510() == 0)) {
        light_applyMapMusicStyle();
    }
}

void game_setMapTransitionWithStyle(s32 arg0, s32 arg1) {
    D_80127630.unk14 = arg0;
    D_80127630.unk17 = arg1;
    if ((arg0 != 0) && (func_800C9510() == 0)) {
        gctransitionDll_startMapTransitionStyle(arg1);
    }
}

//Set Warp Bit To On
void map_activateTransition(u32 warpVal)
{
    D_80127630.unk12 = warpVal;
}

void map_shutdown(void) {
    map_setGameMode(2, 0);
    tidy_free();
    func_800B5DF4();
    timedFunc_free();
    modelRender_free();
    map_freeSystems(0);
    _gcsectionDll_freeMapSystems(0);
    _gclevel_free();
    _clearScoreStates();
    anim_freeCache();
    comusic_free();
    sfxsource_stopAllAudio();
    map_freeViewports();
    coords_resetCameraState();
    _glcutDll_entrypoint_2();
}

void map_init(s32 arg0) {
    actor_setManagerActive(1);
    D_80127630.unk12 = 0;
    D_80127630.mapValue = D_80127630.unk12 & 0xFF & 0xFF & 0xFF & 0xFF;
    D_80127630.unk16 = 0;
    D_80127630.unk15 = 0;
    D_80127630.unk17 = 0;
    D_80127630.unk14 = 0;
    D_80127630.entranceIndex = 0;
    D_80127630.unk1A = 0;
    D_80127630.unk1B = 0;
    D_80127630.unk4 = 0;
    map_clearTransitionLock();
    func_800DA238();
    func_800DA268();
    _glglobaldata_entrypoint_0();
    _glglobalsettings_loadCurrentSettings();
    _glgamedata_getSize();
    game_resetForNewGame();
    coords_initCameraState();
    map_initViewports();
    sfxsource_initSystem();
    comusic_init();
    _glcutDll_reset();
    func_800CA098();
    graphics_initCharacterMap();
    graphics_resetFadeTable();
    tidy_init();
    modelRender_init();
    anim_initCache();
    rand_setInitSeed();
    gfxBuffers_notifyTaskComplete();
    timer_initFrameTiming();
    _gsattract_setCategory();
    func_800EBB5C();
    _gcgame_reset(0);
    D_80127630.unk2 = 2;
    D_80127630.unk8 = 0.0f;
    time_setFrameCount(0);
    _gclevel_init(arg0, 0);
    _gcsectionDll_setupLevelState(arg0, 0);
    map_defragResources();
    map_load(arg0, 0, 0, 0);
    D_80127630.unk0 = 0;
    map_setGameMode(3, 1);
}


void map_updateFrameCount(void) {
    if (D_80127638 == 0.0f) {
        time_setFrameCount(0);
        return;
    }
    time_setFrameCount(video_getFrameCount());
}

s32 map_updateState(void)
{
    s32 sp1C;
    s32 temp_v0;

    D_80127630.unk8 += time_getDelta();


    if (func_800C9510() == 0)
    {

        temp_v0 = D_80127630.unk12;
        D_80127630.unk12 = 0U;
        if (temp_v0 != 0)
        {
            switch (temp_v0)
            {
            case 1:
                map_loadWithMode(3);
                return 0;
            case 2:
                map_loadWithMode(D_80127630.unk2);
                return 0;
            case 3:
                game_saveProgress(D_80127630.mapValue, D_80127630.entranceIndex);
                map_loadWithMode(5);
                return 0;
            }
        }
        temp_v0 = D_80127630.unk1A;
    }

    if (D_80127630.unk1A != 0)
    {
        map_setGameMode(D_80127630.unk1A - 1, D_80127630.unk1B);
        D_80127630.unk1A = 0U;
    }
    sp1C = map_update();

    if ((D_8011A3F4 != 0) && (D_8011A3F0 == 0))
    {
        map_checkSkipSequence();
    }
    comusic_updateQueuedTrack();
    func_800C427C();
    comusic_update();
    switch (D_80127630.unk2)
    {
        case 5:
            game_updateAttractMode();
            break;
        case 3:
            D_80127630.unkC += time_getDelta();
            if ((0.6f < D_80127630.unkC) && (func_800C0A34() != 0))
            {
                map_setGameMode(4, 0U);
            }
            else if (sp1C == 0)
            {
                map_setGameMode(3, 1U);
            }
            break;
        case 4:
            if (func_800C0948() != 0)
            {
                map_setUpdateEnabled(1);
                func_800EA34C(1);
                map_setGameMode(3, 0U);
                func_800FFC14();
                character_checkAllInterrupts();
            }
    }
    if (func_800A819C() != 0)
    {
        timedFunc_update();
    }
    gctransitionDll_updateAll();
    return 1;

}

void func_800A7FB4(s32 arg0, s32 arg1)
{
    map_setPendingMode(arg0,arg1);
}



// do_tidy
void map_defragAll(void) {
    D_80127650 = 1;
    defrag_resetActive();
    defrag_resetState();
    defragment_overlays();
    heap_defragHandles(0);
    func_801015C8();
    func_80017840();
    spline_defrag();
    anim_defragCache();
    pem_defragAll();
    cadbmgr_reset();
    modelRender_defrag();
    gcbound_defrag();
    character_defragAll();
    character_defragStoredData();
    partEmitMgr_defragList();
    mapModel_defrag();
    cube_defrag();
    gcbound_defragTables();
    actor_defragManager();
    graphics_defragSimpleText();
    scoreState_defrag();
    inventory_defrag();
    map_defragState();
    func_800C075C();
    if (D_80127630.unk2 == 4) {
        func_800C08C0();
    }
    vtxList_defragBuffers();
    asset_defragSome();
    vtxList_defragAll();
    gcdialog_defrag();
    light_defragList();
    modelRender_defragTextureAnims();
    func_800E8B3C();
    map_defragView();
    dialog_defrag();
    collision_defragActiveTriangles();
    hud_defragItems();
    graphics_defragProjectedPoints();
    func_800A9D00();
    transition_defragAll();
    vector_defragLightLists();
    actor_defragDrawLists();
    mapRider_defrag();
    actor_defrag();
    defrag_isActive();
}

void map_requestProgressBackup(void) {
    D_80127630.unk4 = 1;
}

s16 func_800A8178(void) {
    return D_80127630.unk4;
}

s16 func_800A8184(void) {
    return D_80127630.unk2;
}

u8 func_800A8190(void) {
    return D_80127630.unk1C;
}

int func_800A819C(void) {
    return D_80127630.unk2 == 3 || D_80127630.unk2 == 5;
}

int map_isTargetLevelDifferent(void) {
    s32 a, b;
    if (D_80127630.mapValue == 0) {
        return 0;
    }
    a = _gcsectionDll_getMapLevel(D_80127630.mapValue);
    b = _gcsectionDll_getMapLevel(map_getCurrent());
    return b != a && D_80127630.unk6 == 0;
}

void map_setTransitionLock(void) {
    D_80127630.unk6 = 1;
}

void map_clearTransitionLock(void) {
    D_80127630.unk6 = 0;
}

s16 map_isTransitionLocked(void) {
    return D_80127630.unk6;
}

f32 map_getElapsedTime(void) {
    return D_80127630.unk8;
}

int map_isInputLocked(void) {
    return D_80127630.unk12 != 0;
}

void map_checkSkipSequence(void) {
    s32 i;
    s32 temp_a0;
    s32 sp28[14];

    D_8011A3F4--;
    controller_getFaceButtons(0, sp28);
    controller_getSideButtons(0, &sp28[6]);
    controller_getDpad(0, &sp28[9]);
    sp28[13] = controller_getStartFrames(0);
    temp_a0 = D_8011A3F8[D_8011A418];
    if (sp28[temp_a0] == 1) {
        D_8011A418++;
    }
    for (i = 0; i != 14; i++) {
        if ((i != temp_a0) && (sp28[i] == 1)) {
            D_8011A418 = 0;
            break;
        }
    }
    if (D_8011A3F8[D_8011A418] == -1) {
        D_8011A3F0 = 1;
    }
}


s32 map_getViewportLayout(s32 arg0) {
    s32 var_v1;
    s32 var_a0;
    s32* new_var;

    if (D_80127670.unk8 == 0) {
        var_v1 = 1;
    } else {
        var_v1 = 7;
    }
    var_a0 = D_80127670.unk0;
    new_var = &var_a0;
    switch (var_a0) {
    case 2:
        return var_v1 + arg0;
    case 3:
        if (var_v1 == 1) {
            var_a0 = var_v1;
            if (arg0 != 0) {
                return arg0 + 4;
            }
            return *new_var;
        }
        var_a0 = var_v1;
        if (arg0 != 0) {
            var_a0 = arg0 << 1;
            return (*new_var) + 2;
        }
        return *new_var;
    case 4:
        return arg0 + 3;
    }
    return 0;
}

void map_getViewportBounds(s32 arg0, s32* arg1, s32* arg2, s32* arg3, s32* arg4) {
    *arg1 = D_8011A420[arg0][0] * D_80127670.unkC;
    if (D_8011A420[arg0][0] == 1) {
        *arg1 = *arg1 + 1;
    }
    *arg2 = D_8011A420[arg0][1] * D_80127670.unk10;
    if (D_8011A420[arg0][1] != 0) {
        *arg2 = *arg2 + 1;
    }
    *arg3 = D_8011A420[arg0][2] * D_80127670.unkC;
    if (D_8011A420[arg0][2] == 1) {
        *arg3 = *arg3 - 1;
    }
    *arg4 = D_8011A420[arg0][3] * D_80127670.unk10;
    if (D_8011A420[arg0][3] == 1) {
        *arg4 = *arg4 - 1;
    }
}

void map_initViewport(s32 arg0, s32 arg1) {
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;

    if (D_80127688[arg0].unk0 != 0) {
        viewport_free(D_80127688[arg0].unk0);
    }
    map_getViewportBounds(arg1, &sp34, &sp30, &sp2C, &sp28);
    D_80127688[arg0].unk0 = viewport_new(sp34, sp30, sp2C, sp28);
    D_80127688[arg0].unk8 = 40.0f;
    if (D_80127688[arg0].unk4 != 0) {
        viewport_applyAspectRatio(D_80127688[arg0].unk0, D_80127688[arg0].unk4);
    }
    camera_setZoomDefaults(arg0, 40.0f, 1.0f);
}

void map_updateViewports(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (D_80127688[i].unk0 != 0) {
            map_initViewport(i, map_getViewportLayout(i));
        }
    }
    map_initViewport(4, 0);
}

void map_initViewports(void) {
    D_80127678 = 0;
    D_80127688[4].unk4 = camera_newView();
    coords_setCamera(D_80127688[4].unk4);
    map_initViewport(4, 0);
    camera_resetZoom();
    map_setActiveViewport(4);
}

void map_updateViewCameras(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if ((D_80127688[i].unk0 != 0) && (D_80127688[i].unk4 != 0)) {
            camera_updateViewport(i);
        }
    }
}

void map_defragView(void)
{
    if (D_801276BC != 0)
    {
        D_801276BC = camera_defragView(D_801276BC);
    }
}

void map_freeViewports(void) {
    s32 i;

    camera_freeView(D_80127688[4].unk4);
    D_80127688[4].unk4 = NULL;
    for (i = 0; i < 5; i++) {
        if (D_80127688[i].unk0) {
            viewport_free(D_80127688[i].unk0);
            D_80127688[i].unk0 = 0;
        }
    }
}

s32 map_addViewport(s32 arg0) {
    if (D_80127688[arg0].unk0 != 0) {
        return 1;
    }
    if (arg0 >= D_80127670.unk0) {
        D_80127670.unk0 = arg0 + 1;
        map_updateViewports();
    }
    map_initViewport(arg0, map_getViewportLayout(arg0));
    return 1;
}

s32 map_removeViewport(s32 arg0) {
    s32 i;

    if (D_80127688[arg0].unk0 == 0) {
        return 0;
    }
    viewport_free(D_80127688[arg0].unk0);
    D_80127688[arg0].unk0 = 0;
    D_80127688[arg0].unk4 = 0;
    if ((arg0 + 1) == D_80127670.unk0) {
        D_80127670.unk0 = 0;
        for (i = 0; i < 4; i++) {
            if (D_80127688[arg0].unk0 != 0) {
                D_80127670.unk0++;
            }
        }
        map_updateViewports();
    }
    if (D_80127670.unk0 == 0) {
        coords_setCamera(D_801276BC);
    }
    return 1;
}

unkStruct800CA334* map_setViewportAspectRatio(s32 arg0, unkStruct800CA334* arg1) {
    unkStruct800CA334* sp1C;

    if (D_80127688[arg0].unk0 == 0) {
        return 0;
    }
    sp1C = D_80127688[arg0].unk4;
    D_80127688[arg0].unk4 = arg1;
    viewport_applyAspectRatio(D_80127688[arg0].unk0, arg1);
    if (arg0 == D_80127674) {
        coords_setCamera(D_80127688[arg0].unk4);
    }
    return sp1C;
}

unkStruct800CA334* map_clearViewportView(s32 arg0)
{
    unkStruct800CA334* temp_v0;

    if (D_80127688[arg0].unk0 == 0)
    {
        return 0;
    }
    temp_v0 = D_80127688[arg0].unk4;
    D_80127688[arg0].unk4 = 0;
    return temp_v0;
}

unkStruct800CA334* map_getViewportView(s32 arg0) 
{
    return D_80127688[arg0].unk4;
}

s32 map_getViewport(s32 arg0) 
{
    return D_80127688[arg0].unk0;
}

void map_setActiveViewport(s32 arg0)
{
    D_80127674 = arg0;
    coords_setCamera(D_80127688[arg0].unk4);
}

s32 map_getActiveViewport()
{
    return D_80127674;
}

void map_getViewportRect(s32 arg0, s32 *arg1, s32 *arg2, s32 *arg3, s32 *arg4)
{
    viewport_getRect(D_80127688[arg0].unk0, arg1, arg2, arg3, arg4);
}


void map_getPlayerViewportBounds(s32 arg0, s32* arg1, s32* arg2, s32* arg3, s32* arg4) {
    map_getViewportBounds(map_getViewportLayout(arg0), arg1, arg2, arg3, arg4);
}

void map_setViewZoom(s32 arg0, f32 arg1) {
    D_80127688[arg0].unk8 = arg1;
    if (D_80127688[arg0].unk4 != 0) {
        camera_setFieldOfView(D_80127688[arg0].unk4, arg1);
    }
}

f32 map_getViewZoom(s32 arg0) 
{
    return D_80127688[arg0].unk8;
}

void map_getViewportAspectRatio(s32 arg0)
{
    viewport_getAspectRatio(D_80127688[arg0].unk0);
}

void map_setupViewport(GraphicsBuffers* arg0, s32 arg1) {
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;

    sp24 = D_80127688[D_80127674].unk0;
    viewport_getRect(sp24, &sp34, &sp30, &sp2C, &sp28);
    gfx_setFrameScissorBounds(sp34, sp30, sp2C, sp28);
    gfx_syncFrameScissor(&arg0->gfx);
    viewport_gfxSetVp(sp24, arg0);
}

void map_beginViewportDraw(GraphicsBuffers* arg0, s32 arg1)
{
    D_80127674 = -1;
    gfx_setupBuffers(&arg0->gfx);
}

s32 map_drawNextViewport(GraphicsBuffers* arg0, s32 arg1, s32 arg2) {
    if (arg1 >= 0) {
        D_80127670.unk4 = arg1 - 1;
    }
    if ((D_80127670.unk4 >= 0) && (D_80127688[D_80127670.unk4].unk4 != 0)) {
        camera_drawLetterbox(D_80127670.unk4, arg0);
    }
    D_80127670.unk4++;
    for (; D_80127670.unk4 < 4; D_80127670.unk4++) {
        if (D_80127688[D_80127670.unk4].unk0 != 0) {
            break;
        }
    }
    if (D_80127670.unk4 >= 4) {
        return 0;
    }
    map_setActiveViewport(D_80127670.unk4);
    map_setupViewport(arg0, arg2);
    return 1;
}

void map_endViewportDraw(GraphicsBuffers* arg0, s32 arg1)
{
    map_setActiveViewport(4);
    map_setupViewport(arg0, arg1);
}

void map_setScreenSize(s32 arg0, s32 arg1) {
    if ((arg0 != D_80127670.unkC * 2) || (arg1 != D_80127670.unk10 * 2)) {
        D_80127670.unkC = arg0 / 2;
        D_80127670.unk10 = arg1 / 2;
        map_updateViewports();
    }
}
