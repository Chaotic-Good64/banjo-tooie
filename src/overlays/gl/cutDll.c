#include "gl/cutDll.h"
#include "common.h"

typedef struct
{
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 unk6;
    u8 unk7;
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u8 unkB;
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
    u8 unk10;
} CutsceneInformation;

extern CutsceneInformation D_801275E8;
extern u8 D_8012762C;
void glcutDll_startUpdate(void);
void glcutDll_entrypoint_11(u32 arg0);
void glcutDll_setReturnMap(u32 arg0);
void glcutDll_setTargetMap(MapId);

void glcutDll_setCutsceneState(u32 arg0)
{
    D_801275E8.unk6 = arg0;
}

void glcutDll_setTransitionFlag(u32 arg0)
{
    D_801275E8.unk9 = arg0;
}

void glcutDll_update(u32 arg0)
{
    switch (arg0)
    {
    case 1:
        glcutDll_setTransitionFlag(0U);
        glcutDll_setCutsceneState(0U);
        D_801275E8.unkC = 0;
        comusic_setUpdateMode(0);
        break;
    case 2:
        if ((D_801275E8.unk0 != D_801275E8.unk2) || (flag_getValue(FLAG3_A52_UNK) != 0))
        {
            if (D_801275E8.unkA != 0)
            {
                func_800FE844(2);
                comusic_setUpdateMode(1);
            }
            if (_gcsectionDll_getMapLevel(D_801275E8.unk0) != D_8012762C)
            {
                map_setTransitionLock();
            }
            map_startTransitionToMap(D_801275E8.unk0, 0, D_801275E8.unk10);
        }
        flag_setValueTrue(FLAG2_641_CUTSCENE_STORAGE_ACTIVE);
        if ((D_801275E8.unkB == 0) && (D_801275E8.unkF == 0))
        {
            comusic_updateModeFade(1);
            D_801275E8.unkF = 1U;
        }
        D_801275E8.unkC = 1;
        break;
    case 3:
        if ((D_801275E8.unk8 == 2) && ((D_801275E8.unk0 != D_801275E8.unk2) || (flag_getValue(FLAG3_A52_UNK) != 0)) && (D_801275E8.unk7 != 0))
        {
            glcutDll_setCutsceneState(1U);
            glcutDll_setTransitionFlag(0U);
            multiChar_createExisting();
            multiChar_updateCharacters(1);
        }
        break;
    case 4:
        if (D_801275E8.unk6 != 0)
        {
            multiChar_removeStored();
        }
        flag_setValueFalse(FLAG2_641_CUTSCENE_STORAGE_ACTIVE);
        if ((D_801275E8.unkB == 0) && (D_801275E8.unkF != 0))
        {
            comusic_updateModeFade(0);
            D_801275E8.unkF = 0U;
        }
        if (D_801275E8.unkE != 0)
        {
            func_80090708(0);
        }
        glcutDll_setTransitionFlag(0U);
        D_801275E8.unk4 = 0;
        flag_setValueFalse(FLAG3_A52_UNK);
        break;
    case 5:
        if (D_801275E8.unkA != 0)
        {
            func_800FE844(2);
            comusic_setUpdateMode(1);
        }
        if (_gcsectionDll_getMapLevel(D_801275E8.unk2) != D_8012762C)
        {
            map_setTransitionLock();
        }
        map_startTransitionToMap(D_801275E8.unk2, 0, D_801275E8.unk10);
        flag_setValueFalse(FLAG2_641_CUTSCENE_STORAGE_ACTIVE);
        if ((D_801275E8.unkB == 0) && (D_801275E8.unkF != 0))
        {
            comusic_updateModeFade(0);
            D_801275E8.unkF = 0U;
        }
        if (D_801275E8.unk6 != 0)
        {
            glcutDll_setTransitionFlag(1U);
        }
        D_801275E8.unk4 = 0;
        D_801275E8.unkD = 1;
        flag_setValueFalse(FLAG3_A52_UNK);
        break;
    case 6:
        if (D_801275E8.unk9 != 0)
        {
            multiChar_removeStored();
            glcutDll_setCutsceneState(0U);
            glcutDll_setTransitionFlag(0U);
            comusic_setUpdateMode(0);
        }
        if (D_801275E8.unkC != 0)
        {
            D_801275E8.unkC = 0U;
        }
        if (D_801275E8.unkD != 0)
        {
            D_801275E8.unkD = 0U;
        }
        break;
    }
    D_801275E8.unk8 = (s8)arg0;
}

void glcutDll_init(void)
{
    glcutDll_update(1U);
    glcutDll_setReturnMap(map_getCurrent());
    glcutDll_entrypoint_11(1U);
    glcutDll_setCutsceneState(0U);
    D_801275E8.unkA = 1;
    D_801275E8.unkB = 0;
    D_801275E8.unkF = 0;
    D_801275E8.unk10 = 0;
    D_801275E8.unk4 = 0;
    D_801275E8.unkE = 0;
}

u8 glcutDll_isTransitionActive(void) 
{
    return D_801275E8.unk9;
}

void glcutDll_entrypoint_2(void) {
}

void glcutDll_reset(void)
{
    func_800D92EC();
    glcutDll_setTransitionFlag(0U);
    glcutDll_setCutsceneState(0U);
    D_801275E8.unkA = 1;
    D_801275E8.unkB = 0;
    D_801275E8.unkF = 0;
    D_801275E8.unk10 = 0;
    D_801275E8.unkC = 0;
    D_801275E8.unkD = 0;
    D_801275E8.unk4 = 0;
    D_801275E8.unkE = 0;
    D_801275E8.unk8 = 0;
    glcutDll_update(1U);
}

void glcutDll_stop(void)
{
    if (D_801275E8.unk8 != 1)
    {
        glcutDll_update(6);
    }
}

void glcutDll_stopIfActive(void)
{
    if (D_801275E8.unk8 != 1)
    {
        glcutDll_update(3);
    }
}

void glcutDll_startCutscene(MapId arg0, u32 arg1)
{
    glcutDll_init();
    glcutDll_setTargetMap(arg0);
    glcutDll_setCutsceneId(arg1);
    glcutDll_startUpdate();
}

//Set the Cutscene Map
void glcutDll_setTargetMap(MapId arg0)
{
    D_801275E8.unk0 = arg0;
}

//Return the cutscene map
s16 glcutDll_getTargetMap(void) {
    return D_801275E8.unk0;
}

//Get the map to return to after the cutscene ends
s16 glcutDll_getReturnMap(void) {
    return  D_801275E8.unk2;
}

//Set the cutscene return map
void glcutDll_setReturnMap(u32 arg0)
{
    D_801275E8.unk2 = arg0;
}

void glcutDll_entrypoint_11(u32 arg0) 
{
    D_801275E8.unk7 = arg0;
}

void glcutDll_entrypoint_12(s32 arg0)
{
    if (arg0 != 0)
    {
        D_801275E8.unkA = 0;
        return;
    }
    D_801275E8.unkA = 1;
}

void glcutDll_entrypoint_13(s32 arg0)
{
    if (arg0 != 0)
    {
        D_801275E8.unkB = 0;
        return;
    }
    D_801275E8.unkB = 1;
}

void glcutDll_entrypoint_14(u32 arg0)
{
    D_801275E8.unk10 = arg0;
}

void glcutDll_entrypoint_15(u32 arg0)
{
    D_801275E8.unkE = arg0;
}

void glcutDll_startUpdate(void)
{
    glcutDll_update(2);
}

void glcutDll_finishMapTransition(void)
{
    if (map_getCurrent() == D_801275E8.unk2)
    {
        glcutDll_update(4U);
        glcutDll_update(1U);
        return;
    }
    glcutDll_update(5U);
}

s16 glcutDll_getCutsceneId(void) 
{
    return D_801275E8.unk4;
}

u32 glcutDll_isCutsceneActive(s32 arg0)
{
    u32 var_v0;

    var_v0 = arg0 == D_801275E8.unk4;
    if (var_v0)
    {
        return func_800DB9B0() != 0;
    }
}

s32 glcutDll_isSpecialCutsceneActive(void)
{
    s16 temp_v0;

    if (func_800DB9B0() == 0)
    {
        return 0;
    }
    temp_v0 = D_801275E8.unk4;
    if (temp_v0 == 0x8C) {
        return 1;
    }
    if (temp_v0 == 0x8A) {
        return 1;
    }
    return 0;
}

void glcutDll_markCutsceneComplete(void)
{
    flag_setValueTrue(FLAG3_A52_UNK);
}

void glcutDll_setCutsceneId(u32 arg0)
{
    D_801275E8.unk4 = arg0;
}

s32 glcutDll_isMapTransitioning(void)
{
    if ((D_801275E8.unk0 != D_801275E8.unk2) && (map_getCurrent() == D_801275E8.unk0))
    {
        return 1;
    }
    return 0;
}

void glcutDll_setCutscene(u32 arg0, u32 arg1, u32 arg2)
{
    u32 sp2C;
    u32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;

    sp2C = (u32)D_801275E8.unk2;
    sp28 = (u32)D_801275E8.unk4;
    sp24 = (s32)D_801275E8.unkA;
    sp20 = (s32)D_801275E8.unkB;
    sp1C = (s32)D_801275E8.unk10;
    sp18 = (s32)D_801275E8.unkF;
    glcutDll_init();
    glcutDll_entrypoint_11(0U);
    D_801275E8.unkA = (u8)sp24;
    D_801275E8.unkB = (u8)sp20;
    D_801275E8.unk10 = (u8)sp1C;
    D_801275E8.unkF = (u8)sp18;
    if (arg2 == -1U) {
        glcutDll_setCutsceneId(sp28);
    }
    else {
        glcutDll_setCutsceneId(arg2);
    }
    glcutDll_setTargetMap(arg0);
    if (arg1 == -1U) {
        glcutDll_setReturnMap(sp2C);
    }
    else {
        glcutDll_setReturnMap(arg1);
    }
    glcutDll_startUpdate();
    glcutDll_setCutsceneState(1U);
}
