#include "ch/lavaentrydoor.h"

extern s32 D_80800150_chlavaentrydoor;
extern s32 D_80800190_chlavaentrydoor;
extern ActorData D_808001A4_chlavaentrydoor;

s32 chlavaentrydoor_eventHandler(Actor* arg0, s32 arg1, s32 arg2)
{
    Actor* temp_v0;

    switch (arg1)
    {
    case 0x7:
        _chexploder_queueAtPosition(arg0, arg0->position, 8U);
        break;
    case 0x90:
        temp_v0 = actorList_getFromMarker(event_getPointerArg());
        _chexploder_setImpactSoundPreset(temp_v0, 6U);
        _chexploder_setParticleEffect(temp_v0, 2U, 1.0f);
        func_800BABB8(0, arg0->position, arg0->position, arg0->scale, &D_80800150_chlavaentrydoor);
        func_800C4AF0(arg0->position, &D_80800190_chlavaentrydoor);
        flag_setValueTrue(FLAG_398_PROGRESS_OPENED_WORLD_HFP);
        return 1;
    default:
        return 0;
    }
    return 1;
}

void chlavaentrydoor_removeIfOpen(Actor* arg0)
{
    if (_sujiggy_isWorldDoorAvailable(6U) != 0)
    {
        flag_setValueTrue(FLAG_398_PROGRESS_OPENED_WORLD_HFP);
        actor_mark_delete(arg0);
        return;
    }
    if ((cheat_isActive(0xBU) != 0) && (_glcutDll_isCutsceneActive(0x80U) == 0))
    {
        actor_mark_delete(arg0);
    }
}

ActorData* chlavaentrydoor_getActorData(void) {
    return &D_808001A4_chlavaentrydoor;
}
