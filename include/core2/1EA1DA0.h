#ifndef __CORE2_1EA1DA0_H__
#define __CORE2_1EA1DA0_H__

#include "common.h"
#include "memory.h"
#include "gc/lightsDll.h"
#include "gc/transitionDll.h"
#include "core2/1EC8070.h"
#include "core2/1E7EDB0.h"
#include "core2/1ECBCC0.h"
#include "core2/1E9A960.h"
#include "core2/anctrl.h"
#include "core2/1E7EAB0.h"
#include "core2/1E691A0.h"

#include "ba/playerstate.h"
#include "su/baddiedialog.h"
#include "vector.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
} unkStruct800C84B0;

typedef struct {
    s16 pos[3];
    s16 unk6;
    s16 unk8;
    u8 red;
    u8 green;
    u8 blue;
    u8 padD[3];
    f32 unk10;
    u8 unk14;
    u8 unk15;
    u8 unk16;
    u8 unk17;
    u8 unk18;
    u8 unk19;
    u8 pad1A[2];
} lightStruct;

typedef struct {
    s32 unk0;
    u8 pad4[6];
    u8 unkA;
    u8 pad0B[0x11];
    u8 unk1C;
    u8 pad1D[0xF];
    AnimCtrl* unk2C;
    u8 pad30[4];
} unkStruct800C9150;

typedef struct {
    f32 unk0;
    u8 unk4;
    u8 pad5[3];
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    u8 unk20[0x50];
} unkStruct800C9750;

typedef struct {
    s32 unk0;
    f32 unk4;
    u32 unk8;
    f32 unkC[3];
    f32 unk18;
    f32 unk1C;
} unkStruct800C99F0;

typedef struct {
    ActorMarker* unk0;
    u32 unk4;
    u32 unk8;
    f32 unkC[3];
    s16 unk18;
} unkStruct800C9A38;

typedef struct {
    u8 pad0[0x12];
    u16 unk12;
} unkStruct800C9B30;

typedef struct {
    u32 unk0;
    f32 unk4;
    u32 unk8;
    f32 unkC[3];
    f32 unk18;
    f32 unk1C;
} unkStruct800C9C70;

typedef struct {
    Vector* unk0;
    f32 unk4;
} unkStruct8012AB60;

typedef struct {
    unkStruct800C9150* unk0[5];
    u8 unk14;
} unkStruct8012AB40;

s32 floor_getSurfaceType(s32);
void light_getColor(s32, s32*);
s32 light_createNew(void);
void light_free(s32);
void light_setPosition(s32, f32[3]);
void light_setRange(s32, f32*);
void light_setNearFar(s32, f32, f32);
void light_setColors(s32, u32[3]);
void light_setFlags(s32, s32);
void spawnQueue_bundle_s32_2(s32, u32, u32, u32);
void light_setEnabled(s32, s32);
s32 light_isEnabled(s32);
void light_defragList(void);
unkStruct800C9150* transition_findById(s32);
void func_800C929C();
void gctransitionDll_updateAll();
void gctransitionDll_drawAll(GraphicsBuffers*, s32);
void gctransitionDll_drawMapTransition(GraphicsBuffers*, s32);
void transition_defragAll(void);
s32 func_800C9510();
s32 gctransitionDll_isMapTransitionActive();
void gctransitionDll_startDefaultMapStyle(void);
s32 func_800C95D4();
void light_applyMapMusicStyle();
s32 gctransitionDll_startMapTransitionStyle(s32);
void gctransitionDll_startTransitionStyle(s32, s32);
unkStruct800C9750* timedFunc_new(f32, s32, u32*, s32, s32, s32, s32, s32);
void timedFunc_call(unkStruct800C9750*);
void func_800C9974(u32, u32);
void func_800C9994(u32, u32, u32);
void sfxsource_playOneShotWithMilliseconds(s32, s32, s32);
void func_800C99F0(unkStruct800C99F0*);
void func_800C9A38(unkStruct800C9A38*);
void func_800C9AB0();
void func_800C9B30(ActorMarker*, s32, s32);
void timed_playSfx(f32, s32, f32, s32);
void timedFunc_playSfxAtPosition(f32, u32, f32, u32, f32*, f32, f32);
void timedFunc_showDialog(f32, ActorMarker*, u32, u32, f32*, s16);
void timedFunc_set_0(f32, u32*);
void timedFunc_set_1(f32, u32*, s32);
//Set a timer to execute the callback
void timedFunc_set_2(f32 timerLength, u32* callback, u32 callbackArg0, u32 callbackArg1);
void timedFunc_set_3(f32, u32*, s32, s32, s32);
void timedFunc_set_6(f32, u32*, void*);
void timedFunc_free(void);
void timedFunc_update();
void timedFunc_defrag(void);
extern u8 D_8012AB54;

#endif // __CORE2_1EA1DA0_H__
