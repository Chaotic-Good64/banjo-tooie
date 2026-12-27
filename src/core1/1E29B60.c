#include "core1/1E29B60.h"
#include "core1/1E36310.h"

extern s32 core1_BSS_END;
extern s32 core1_BSS_START;
extern s32 D_8007E994;
extern f32 D_800416A0;
extern u8 thread6_stackTop[]; // top of thread 6's stack (ends where D_80045788 begins)

s32 D_80043380;
s32 D_80043384;
MainStack D_80043388; // stack of thread 6
OSThread D_80045788;
__OSThreadOddFpStorage D_80045938;
s32 D_800459C8;
s32 D_800459CC;
s32 D_800459D0;
u64 D_800459D8; // copy of the stack guard value

void main_requestModeChange(s32);
void func_800124EC(s32);

void main_clearCoreState(s32 arg0) {
    bzero(&core1_BSS_START, (s32)&core1_BSS_END - (s32)&core1_BSS_START);
    osWritebackDCacheAll();
    osInitialize();
    idle_init();
}

void func_8001207C(void) 
{
    func_800D5E74();
}

void main_changeMapState(s32 arg0)
{
    gfxBuffers_sync();
    framebuffer_clearAll();
    if (D_80043380 == 1)
    {
        map_shutdown();
    }
    func_8001207C();
    D_80043380 = arg0;
    if (D_80043380 == 1)
    {
        map_init(D_800459CC);
    }
}

s32 main_getFrameCountBits(s32 arg0) {
    return D_800459C8 & arg0;
}

s32 func_8001211C(void) 
{
    return D_800459C8;
}

void main_resetFrameCount(void) {
    D_800459C8 = 0;
}

void main_startGameMode(void)
{
    main_setGameSection(_cosection_getInitialGameSection());
    main_requestModeChange(1);
}

void main_startSavedGame(void) {
    main_setGameSection(_cosection_getGameStartArg());
    main_requestModeChange(1);
}

s32 main_getCore2FreeSpace(void)
{
    return D_8007E994 - (s32)&core2_VRAM_END;
}

s32 func_800121AC(void) {
    return (core2_VRAM_END - (s32)&main_clearCoreState) + 0xFFF21DD0;
}

void func_800121D0(void)
{
    s32 sp1C;
    s32 var_v1;
    sp1C = main_getCore2FreeSpace();
    if (0) {}
    var_v1 = heap_getMemorySize() + sp1C;
    while (var_v1 & 0xF)
    {
        var_v1 -= 1;
    }

}

// Starts up the game: threads, video, heap, core2, sound and controllers.
void main_initSystems(void) {
    D_800459D0 = osGetMemSize();
    func_8001DDF0(); // start_cic_thread
    init_crc_check();
    video_init(); // start_vi_thread
    heap_initMemoryBounds();
    overlay_initTables();
    overlay_load(0, core2_VRAM, core2_VRAM_END, core2_ROM_START, core2_ROM_END, core2_TEXT_START, core2_TEXT_END, core2_DATA_START, core2_RODATA_END, core2_BSS_START, core2_BSS_END);
    heap_setup(TRUE);
    framebuffer_allocAll();
    D_80043388.unk400 = 0x01020304;
    D_80043388.unk404 = 0x05060708;
    D_800459D8 = 0x0102030405060708ULL;
    inflate_init();
    ovl_init();
    zbuffer_alloc();
    gfxTask_init();
    func_800121D0();
    controller_initThread();
    rumble_init();
    audioMgr_init();
    gfxBuffers_alloc();
    asset_initCache();
    asset_init();
    asset_initInflate();
    _gcstatusDll_init();
    func_800C929C();
    D_80043380 = 0;
    D_800459C8 = 0;
    actor_initManager();
    func_800D740C();
    main_setGameSection(_cosection_getInitialGameSection());
    main_changeMapState(1);
}

s32 main_getMemorySize()
{
    return D_800459D0;
}

void main_updateWorld(void) 
{
    if (map_updateState() != 0)
    {
        map_updateAndDraw(0);
    }
    actor_updateWorld();
}

//Main Loop Contents
void main_runFrame()
{
    func_8001207C();
    if ((D_80043380 != 1) || (func_800A8184() != 4))
    {
        D_800459C8 += 1;
    }
    if (main_getMode() == 1)
    {
        map_updateFrameCount();
    }
    controller_update();
    rumble_updateTimers();
    
    if (D_80043380 == 1)
    {
        //
        main_updateWorld();
    }
    ovl_update(1);
    func_8001E010();
    if (time_getUnclampedDelta() <= D_800416A0)
    {
        do_crc_check();
    }
    if (D_80043384 != 0)
    {
        main_changeMapState(D_80043384 - 1);
        D_80043384 = 0;
    }
}

void func_800124EC(s32 param_0)
{
    main_initSystems();
    while (1)
    {
        //Main Loop
        main_runFrame();
    }

}

void main_requestModeChange(s32 arg0) {
    D_80043384 = arg0 + 1;
}

s32 main_getMode()
{
    return D_80043380;
}

void main_setGameSection(s32 arg0) {
    D_800459CC = arg0;
}

void main_createThread(void) {
    thread_createWithFloatStorage(&D_80045788, &D_80045938, 6, (void (*)(void *))func_800124EC, NULL, thread6_stackTop, 0x14);
}

s32* main_getThread(void) { //matched by Zenpock
    return (s32 *)&D_80045788;
}

