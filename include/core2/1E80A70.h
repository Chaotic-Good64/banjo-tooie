#ifndef __CORE2_1E80A70_H__
#define __CORE2_1E80A70_H__
#include "common.h"
#include "core1/1E2C940.h"
#include "core1/1E31B40.h"
#include "core1/1E32FE0.h"
#include "core1/1E2E730.h"

#include "core2/1E831D0.h"
#include "core2/1E99980.h"
#include "core2/1E9A960.h"
#include "core2/1EA0AA0.h"
#include "core2/1EA1DA0.h"
#include "core2/1EA3AA0.h"
#include "core2/1EAAD80.h"
#include "core2/1EB2840.h"
#include "core2/1EBCFC0.h"
#include "core2/1EC1380.h"
#include "core2/1EC3810.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED4E30.h"
#include "core2/1ED8C80.h"
#include "core2/1ED68A0.h"
#include "core2/1E8F430.h"
#include "core2/1E64F00.h"
#include "core2/1EB5E70.h"
#include "core2/1E9E480.h"
#include "core2/1EAED30.h"
#include "core2/1EBE020.h"
#include "core2/1E83B90.h"
#include "core2/1E995C0.h"
#include "core2/1EA5180.h"
#include "core2/1EB2130.h"
#include "core2/1EC1AD0.h"
#include "core2/1EC7E20.h"
#include "core2/1EE7920.h"
#include "core2/1EB52C0.h"
#include "core2/1E8DC70.h"
#include "core2/1EDAEA0.h"
#include "core2/1E82660.h"
#include "core2/1EC2FD0.h"
#include "core2/1EE9AB0.h"
#include "core2/1E7F4D0.h"
#include "core2/1EAF950.h"

#include "core1/defrag.h"
#include "core1/tidy.h"
#include "co/sectionstor.h"
#include "gc/game.h"
#include "gc/level.h"
#include "gl/introsyncDll.h"
#include "gc/sectionDll.h"
#include "gl/cutDll.h"
#include "gfx.h"
#include "overlays.h"


typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    f32 unk8;
    f32 unkC;
    s16 mapValue;
    u8 unk12;
    s8 entranceIndex;
    u8 unk14;
    u8 unk15;
    u8 unk16;
    u8 unk17;
    u8 unk18;
    s8 unk19;
    u8 unk1A;
    u8 unk1B;
    u8 unk1C;
} D_80127630_unk;

typedef struct {
    s32 unk0;
    unkStruct800CA334* unk4;
    f32 unk8;
} unk_D_80127688;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} unk_D_80127670;

GraphicsBuffers* graphics_getGraphicsBuffer(void);
void map_initCamera();
void map_defragResources(void);
void map_load(s32, s32, s32, s32);
void map_freeSystems(s32);

void map_drawFrame(s32, s32);
void map_setPendingMode(s32, s32);
void map_setGameMode(s32, s32);
void map_loadWithMode(s32);
void map_updateAndDraw(s32);
void map_travelToTarget(MapId, s32, s32);
void map_startTransitionToTarget(s32, s32, s32);
void map_startTransitionToMap(s32, s32, s32);
void map_setTarget(MapId, s32);
void func_800A7A18(s32, s32);
void map_setKeepPosition(void);
void func_800A7A6C(s32, s32);
void map_setTransition(s32);
void game_setMapTransitionWithStyle(s32, s32);
void map_activateTransition(u32);
// map_shutdown
void map_init(s32);
void map_updateFrameCount();
s32 map_updateState(void);
void func_800A7FB4(s32,s32);
void map_defragAll(void);
void map_requestProgressBackup(void);
s16 func_800A8178(void);
s16 func_800A8184();
u8 func_800A8190(void);
int func_800A819C();
int map_isTargetLevelDifferent();
void map_setTransitionLock(void);
void map_clearTransitionLock();
s16 map_isTransitionLocked(void);
f32 map_getElapsedTime(void);
int map_isInputLocked();
void map_checkSkipSequence();
s32 map_getViewportLayout(s32);
void map_getViewportBounds(s32, s32*, s32*, s32*, s32*);
void map_initViewport(s32, s32);
void map_updateViewports(void);
void map_initViewports(void);
void map_updateViewCameras(void);
void map_defragView(void);
void map_freeViewports(void);
s32 map_addViewport(s32);
s32 map_removeViewport(s32);
unkStruct800CA334* map_setViewportAspectRatio();
unkStruct800CA334* map_clearViewportView(s32);
unkStruct800CA334* map_getViewportView(s32);
s32 map_getViewport(s32);
void map_setActiveViewport(s32);
s32 map_getActiveViewport();
void map_getViewportRect(s32 arg0, s32 *arg1, s32 *arg2, s32 *arg3, s32 *arg4);
void map_getPlayerViewportBounds(s32, s32*, s32*, s32*, s32*);
void map_setViewZoom(s32, f32);
f32 map_getViewZoom(s32);
#ifndef MERGE_OWN_func_800A8AF0
void map_getViewportAspectRatio(s32);
#endif
void map_setupViewport(GraphicsBuffers*, s32);
void map_beginViewportDraw(GraphicsBuffers*, s32);
s32 map_drawNextViewport(GraphicsBuffers*, s32, s32);
void map_endViewportDraw(GraphicsBuffers*, s32);
void map_setScreenSize(s32, s32);

#endif // __CORE2_1E80A70_H__