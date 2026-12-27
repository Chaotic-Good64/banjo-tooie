#include "ch/bigterrysbits.h"

void chbigterrysbits_spawnBreakEffects(Actor* actor);
extern s32 D_80800458_chbigterrysbits;

extern ActorData D_80800380_chbigterrysbits;

s32 game_isReplayMinigame();
u32 character_getActiveIndex(void);
s32 _glcutDll_isSpecialCutsceneActive();
void func_80101FDC(Actor*, u32);
void actor_setDrawListBit(Actor*, s32);
s32 _chdoormake_openToOffset(Actor*, f32, f32, f32, s32, s32);
void _chdoormake_setMotionSpeed(Actor*, f32);
void _chdoormake_setPreset(Actor*, u32);

s32 _subaddieDll_offsetBoundsIfNotTargeted(Actor*, s32);

ActorData* chbigterrysbits_actor461_getActorData()
{
    return &D_80800380_chbigterrysbits;
}
extern ActorData D_808003C8_chbigterrysbits;
ActorData* chbigterrysbits_actor365_getActorData()
{
    return &D_808003C8_chbigterrysbits;
}
extern ActorData D_80800410_chbigterrysbits;
ActorData* chbigterrysbits_actor469_getActorData()
{
    return &D_80800410_chbigterrysbits;
}
void chbigterrysbits_actor461_init(Actor* actor)
{
    s32 isReplay;
    s32 isRetry;

    isReplay = game_isReplayMinigame();
    isRetry = flag_getValue(FLAG_172_RETRY_BOSS_TERRY);
    if ((character_includedInTransformMask(character_getActiveIndex(), ALLOW_MUMBO) != 0) || (_glcutDll_isSpecialCutsceneActive() != 0))
    {
        func_80101FDC(actor, 1U);
    }
    actor->rotation[0] = -50.0f;
    actor_setDrawListBit(actor, 0);
    if (_chdoormake_openToOffset(actor, 0.0f, actor->rotation[0] + 90.0f, -400.0f, 0x802, -1) != 0)
    {
        _chdoormake_setMotionSpeed(actor, 3.0f);
        _chdoormake_entrypoint_6(actor, 0.8f);
        _chdoormake_setPreset(actor, 0xEU);
    }
    if ((_glcutDll_isSpecialCutsceneActive() == 0) && (isReplay) && (!isRetry))
    {
        event_sendToActor(actor, 8, 0);
    }
}

void chbigterrysbits_init(Actor* actor)
{
    if (_glcutDll_isSpecialCutsceneActive() != 0)
    {
        actor_mark_delete(actor);
    }
}

void chbigterrysbits_update(Actor* actor)
{
    if (((actor->unk70_10) == 2) && (_subaddieDll_offsetBoundsIfNotTargeted(actor, 0xB)))
    {
        chbigterrysbits_spawnBreakEffects(actor);
    }
}

s32 chbigterrysbits_eventHandler(Actor* actor, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
        case 0x3F:
            if (_subaddieDll_isPlayerTargetingActor(actor, arg2))
            {
                func_80103110(actor, 1U);
                func_80101FDC(actor, 2U);
            }
            break;
        case 0x40:
            chbigterrysbits_spawnBreakEffects(actor);
            break;
        default:
            return 0;
    }
    if (arg2) {}
    return 1;
}

void chbigterrysbits_spawnBreakEffects(Actor* actor)
{
    f32 sp1C[3];

    ml_vec3f_copy(&sp1C, actor->position);
    sp1C[1] -= 80.0f;
    _chexploder_queueAtPosition(actor, &sp1C, 0xCU);
    _subaddieaudioquick_playSound(actor, actor->position, &D_80800458_chbigterrysbits);
    flag_setValueTrue(FLAG_173_UNK);
}

void chbigterrysbits_initDoor(Actor* actor)
{
    s32 terryDefeated;
    s32 isReplay;

    terryDefeated = flag_getValue(FLAG_0E5_PROGRESS_TDL_TERRY_DEFEATED);
    isReplay = game_isReplayMinigame();
    if (_glcutDll_isSpecialCutsceneActive() != 0)
    {
        actor_mark_delete(actor);
        return;
    }
    if ((terryDefeated) && (!isReplay))
    {
        func_80101FDC(actor, 4U);
    }
    actor->rotation[0] = -90.0f;
    actor_setDrawListBit(actor, 0);
    if (_chdoormake_openToOffset(actor, actor->rotation[1], actor->rotation[0] + 90.0f, -400.0f, 3, -1))
    {
        _chdoormake_setMotionSpeed(actor, 3.0f);
        _chdoormake_entrypoint_6(actor, 0.8f);
    }
}
