#include "ch/lagoon/ufoext.h"
#include "gameflags.h"

extern s32 D_80800500_chlagoonufoext;
extern u32 D_80800510_chlagoonufoext;
extern u32 D_80800524_chlagoonufoext;

extern ActorData D_80800558_chlagoonufoext;

extern u32 D_808005A0_chlagoonufoext;

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    s32 unkC;
    s32 unk10;
    f32 unk14;
    f32 unk18;
    u8 unk1C;
    u8 unk1D;
    u8 unk1E;
    u8 unk1F;
}UFOActorData;
#define UFO_DATA(arg0) ((UFOActorData*)(arg0->actorData))
void chlagoonufoext_grantCollectable(Actor*);
s32 chlagoonufoext_eventHandler(Actor* arg0, s32 arg1, s32 arg2)
{
    u32 temp_v0;

    switch (arg1)
    {
    case 0xB:
        if (arg2 == 0x32)
        {
            flag_setValueTrue(FLAG_0B6_PROGRESS_JRL_UFO_LEFT_JRL);
            _susubgame_stopCameras(arg0, actor_getAdditionalMem(arg0, 0U));
            if (_gclevel_isLevelComplete(0x17) != 0)
            {
                _glcutDll_startCutscene(MAP_128_HP_ICY_SIDE, 0x4A);
            }
            return 4;
        }
        return 3;
    case 0x32:
        chlagoonufoext_grantCollectable(arg0);
        return 1;
    case EVENT_95_ACTOR_SPAWNED:
        if ((flag_getValue(FLAG3_9F0_UNK) != 0) && (activePlayer_includedInTransformMask(ALLOW_BK) != 0) && (map_getReturnMap() == 9))
        {
            temp_v0 = character_getActiveIndex();
            character_applySwapControlState(temp_v0, 1);
            character_resetDrone(temp_v0);
            character_setDroneCallback(temp_v0, func_8010D5DC, arg0->marker);
            character_droneToPositionAtAverageSpeed(temp_v0, &arg0->actorData[4], 300.0f);
            _susubgame_switchPlayerToUcam(arg0, actor_getAdditionalMem(arg0, 0U), 0x42, 0x60, 0);
            func_80102424(arg0, 2);
            return 1;
        }
        break;
    default:
        return 0;
    }
    return 1;
}

void chlagoonufoext_updateSubgame(Actor* arg0) {
    UFO_DATA(arg0)->unk1C = _subaddieaudioloop_freeSource(UFO_DATA(arg0)->unk1C);
    if (_susubgame_getState(arg0, actor_getAdditionalMem(arg0, 0U)) != 0)
    {
        _susubgame_stopCameras(arg0, actor_getAdditionalMem(arg0, 0U));
    }
}

ActorData* chlagoonufoext_getActorData(void)
{
    return &D_80800558_chlagoonufoext;
}

void chlagoonufoext_init(Actor* arg0)
{
    s32 temp3;
    s32 temp2;
    s32 temp_a0;
    f32 sp28[3];

    arg0->actorData[3] = gcbound_findContainingBound(arg0->position, 0x64, 6);
    if (flag_getValue(FLAG_0B6_PROGRESS_JRL_UFO_LEFT_JRL) != 0)
    {
        temp_a0 = arg0->actorData[3];
        if (temp_a0 != -1)
        {
            func_800CBB80(temp_a0, 0);
        }
        actor_mark_delete(arg0);
    }
    else
    {
        arg0->unk6C_0 = _subaddiesect_findSection(arg0);
    }
    if (_subaddiemarker_getPoints(arg0, 0x1C0, sp28, 1) != 0)
    {
        ml_vec3f_copy(&arg0->actorDataf[4], sp28);
    }
    _susubgame_init(arg0, actor_getAdditionalMem(arg0, 0), 0);
}

void chlagoonufoext_grantCollectable(Actor* arg0)
{
    func_80101FDC(arg0, 3U);
    actor_playAnimOnce(arg0);
    collectable_spawnItem(JRL_UFO, 1U, NULL, 3U, NULL);
    _susubgame_switchPlayerToUcam(arg0, actor_getAdditionalMem(arg0, 0U), 0x32, 0x30, 0);
    _subaddiedialog_show(arg0->marker, 0x1047U, 0x40U, arg0->position, 0U);
}

void chlagoonufoext_update(Actor* arg0)
{
    s32 sp34;

    switch (arg0->unk70_10)
    {
    case 1:
        if (_subaddiesect_updateActorSection(arg0, arg0->unk6C_0, 4) == 0)
        {
        }
        return;
    case 3:
        sp34 = 0;
        if (actor_isAnimAt(arg0, 0.49f) != 0)
        {
            arg0->unk70_0 = 0;
        }
        if (actor_isAnimTimerInRange(arg0, 0.53f, 0.7f) != 0)
        {
            sp34 = 1;
        }
        else
        {
            _subaddieaudioloop_update(arg0, &UFO_DATA(arg0)->unk0, 1, &D_80800510_chlagoonufoext);
        }
        UFO_DATA(arg0)->unk1C = _subaddieaudioloop_setActive(UFO_DATA(arg0)->unk1C, arg0->actorData, sp34, &D_80800500_chlagoonufoext, arg0->unk70_0);
        _subaddieaudioquick_playAtAnimTimes(arg0, &UFO_DATA(arg0)->unk0, &D_80800524_chlagoonufoext, &D_808005A0_chlagoonufoext);
        if (flag_getValue(FLAG_0B6_PROGRESS_JRL_UFO_LEFT_JRL) != 0)
        {
            if (UFO_DATA(arg0)->unkC != -1U)
            {
                func_800CBB80(UFO_DATA(arg0)->unkC, 0);
            }
            actor_mark_delete(arg0);
        }
        break;
    }
}

void chlagoonufoext_draw(Actor* arg0, s32 arg1) {
    if ((arg0->unk70_10) != 3)
    {
        modelRender_swapMaxDrawDistance(9000.0f);
    }
    else
    {
        modelRender_setVisibilityCheck(0);
    }
    actor_drawModelWithCallback(arg0, &actor_preDraw);
    _subaddieskeleton_getReferenceOrActorPosition(arg0->marker, 4, &arg0->actorData[0]);
}
