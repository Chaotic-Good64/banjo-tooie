#include "gs/attract.h"

typedef struct {
    u8 unk0[4];
    f32 unk4;
}D_80135470_struct;
extern D_80135470_struct D_80135470;

typedef struct {
    s16 unk0;
    s8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
}D_80800490_gsattract_2;

typedef struct
{
    s16 unk0;
    u8 unk2;
    u8 unk3;
    D_80800490_gsattract_2* unk4;
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u8 unkB;
}D_80800490_gsattractStruct;

extern D_80800490_gsattractStruct D_80800490_gsattract[];
void gsattract_startDemo(s32);


extern u8 D_8013546C[];


void gsattract_resetTimer(void) {
    D_80135470.unk4 = 0.0f;
}

void gsattract_update(void)
{
    f32 sp1C;

    sp1C = D_80135470.unk4;
    if (func_800C95D4() != 0)
    {
        D_80135470.unk4 += time_getUnclampedDelta();
    }
    if ((D_80800490_gsattract[D_80135470.unk0[0]].unk8 & 1) && (D_80135470.unk4 >= 6.0f) && (sp1C < 6.0f))
    {
        _chattract_queueSpawnActor(controller_getError() ? 3 : 1);
    }
    if ((D_80800490_gsattract[D_80135470.unk0[0]].unk8 & 2) && (D_80135470.unk4 >= 0.5f) && (sp1C < 0.5f))
    {
        _chattract_queueSpawnActor(2);
    }
    if ((D_80800490_gsattract[D_80135470.unk0[0]].unk4[D_80135470.unk0[1]].unk3 & 1) && (D_80135470.unk4 >= 1.0f) && (sp1C < 1.0f))
    {
        _chattract_queueSpawnActor(0);
    }
    if ((func_800C95D4() != 0) && (controller_getStartFramesIfReady(0U) != 0))
    {
        game_returnToTargetMap();
    }
}

void gsattract_entrypoint_2(s32 arg0) 
{
}

void gsattract_advanceDemo(void) {
    s32 var_a0;

    if (map_isInputLocked() == 0) {
        var_a0 = D_80135470.unk0[1] + 1;
        if (var_a0 >= D_80800490_gsattract[D_80135470.unk0[0]].unk3)
        {
            var_a0 = 0;
        }
        gsattract_startDemo(var_a0);
    }
}

void gsattract_setCategory(void) {
    D_80135470.unk0[0] = 2;
}

void gsattract_setDemoCategory(u32 arg0) {
    D_80135470.unk0[0] = arg0;
    D_80135470.unk0[1] = D_80800490_gsattract[arg0 & 0xFF].unk3;
}

void gsattract_startDemo(s32 arg0)
{
    D_80800490_gsattract_2* temp_v0;
    D_80135470.unk0[1] = arg0;
    temp_v0 = &D_80800490_gsattract[D_80135470.unk0[0]].unk4[arg0];
    if (temp_v0->unk2 < 0)
    {
        map_travelToTarget(temp_v0->unk0, 1, 1);
        return;
    }
    game_setStartingProgress(temp_v0->unk4);
    demo_playDemo(DEMO_2_ATTRACT, temp_v0->unk0, temp_v0->unk2);
}

void gsattract_start(u32 arg0)
{
    D_80800490_gsattractStruct* temp_v0;

    if (map_isInputLocked() == 0) {
        if (widescreen_enabled != 0) {
            arg0 = 1;
        }
        if (arg0 != D_80135470.unk0[0]) {
            gsattract_setDemoCategory(arg0);
        }
        comusic_stopTracks();
        func_800A9B84();
        temp_v0 = &D_80800490_gsattract[D_80135470.unk0[0]];
        demo_setReturnMap(D_80800490_gsattract[D_80135470.unk0[0]].unk0, temp_v0->unk2);
        gsattract_advanceDemo();
    }
}