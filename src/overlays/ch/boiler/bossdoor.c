#include "ch/boiler/bossdoor.h"

extern ActorData D_808000F0_chboilerbossdoor;
ActorData* chboilerbossdoor_getActorData()
{
    return &D_808000F0_chboilerbossdoor;
}

void chboilerbossdoor_init(Actor* arg0)
{
    s32 pad;
    s32 var_v1;

    var_v1 = flag_getValue(FLAG_179_RETRY_BOSS_OLD_KING_COAL) != 0;
    if (var_v1 == 0)
    {
        var_v1 = _glcutDll_isSpecialCutsceneActive() != 0;
    }
    if (var_v1 != 0)
    {
        func_80101FDC(arg0, 1U);
    }
    actor_setScale(arg0, arg0->scale * 1.1f);
    if (_chdoormake_openToOffset(arg0, 0.0f, 90.0f, 400.0f, 0x802, -1) != 0)
    {
        _chdoormake_setMotionSpeed(arg0, 4.0f);
        _chdoormake_setPreset(arg0, 0xCU);
    }
    if (var_v1 == 0)
    {
        event_sendToActor(arg0, 8, 0);
    }
}