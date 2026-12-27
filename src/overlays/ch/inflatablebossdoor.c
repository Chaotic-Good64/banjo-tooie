#include "ch/inflatablebossdoor.h"

extern ActorData D_80800140_chinflatablebossdoor;

ActorData* chinflatablebossdoor_getActorData(void)
{
    return &D_80800140_chinflatablebossdoor;
}

void chinflatablebossdoor_init(Actor* arg0)
{
    s32 sp34;
    s32 sp30;
    s32 sp2C;

    sp34 = flag_getValue(FLAG_17F_RETRY_BOSS_MR_PATCH);
    sp30 = character_includedInTransformMask(character_getActiveIndex(), ALLOW_BK);
    sp2C = game_isReplayMinigame();
    if (_glcutDll_isSpecialCutsceneActive() != 0)
    {
        func_80101FDC(arg0, 1U);
    }
    else if ((sp34 == 0) && (sp2C != 0))
    {
        func_80101FDC(arg0, 4U);
    }
    else if ((sp34 != 0) && (sp30 != 0))
    {
        func_80101FDC(arg0, 1U);
    }
    actor_setScale(arg0, arg0->scale * 1.4f);
    actor_setDrawListBit(arg0, 0);
    if (_chdoormake_openToOffset(arg0, 0.0f, 90.0f, 600.0f, 0x822, 0x9C) != 0)
    {
        _chdoormake_setMotionSpeed(arg0, 4.0f);
        _chdoormake_entrypoint_6(arg0, 0.8f);
    }
}
