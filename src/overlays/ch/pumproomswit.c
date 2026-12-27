#include "ch/pumproomswitch.h"
GameFlag chpumproomswitch_getFlag(Actor*);

extern ActorData D_80800380_chpumproomswitch;
extern s16 D_80800410_chpumproomswitch;
extern s16 D_80800424_chpumproomswitch;

//Switch Inside
ActorData* chpumproomswitch_actor34B_getActorData()
{
    return &D_80800380_chpumproomswitch;
}
//Switch Outside effects
extern ActorData D_808003C8_chpumproomswitch;
ActorData* chpumproomswitch_actor3D2_getActorData()
{
    return &D_808003C8_chpumproomswitch;
}
void chpumproomswitch_initAnimation(Actor* arg0)
{
    s32 var_a1;

    if (flag_getValue(FLAG_0B2_UNK) != 0)
    {
        flag_setValueTrue(chpumproomswitch_getFlag(arg0));
    }
    _chswitch_initWithAnimation(arg0, chpumproomswitch_getFlag(arg0));

    _chswitch_setFlags(arg0, arg0->unk74_7 == 0x32 ? 0x400 : 0x200);
    if (flag_getValue(FLAG_0B2_UNK) != 0)
    {
        _chswitch_entrypoint_9(arg0);
        func_80103110(arg0, 0U);
    }
}


void chpumproomswitch_inside_eventHandler(Actor* arg0, s32 eventType, s32 arg2)
{
    switch (eventType)
    {
        case EVENT_95_ACTOR_SPAWNED:
            actor_setModelKeepAnimCtrl(arg0, (arg0->unk74_7 == 0x32) ? 0x7B9 : 0x7B8, arg0->marker->unk16);
            if (flag_getValue(FLAG_0B2_UNK) != 0)
            {
                func_80103110(arg0, 0U);
            }
            break;
        case 0x7:
            event_sendToActorsOfType(0x3D2, 0xA, 0);
    }
    _chswitch_actor33F_eventHandler(arg0, eventType, arg2);
}

GameFlag chpumproomswitch_getFlag(Actor* arg0)
{
    return (arg0->unk74_7) == 0x32 ? 0x9E6 : FLAG3_9E7_UNK;
}

void chpumproomswitch_init(Actor* arg0) {
    arg0->unk58 = 0.0f;
    if ((flag_getValue(FLAG_0B2_UNK) != 0) || (_glcutDll_isCutsceneActive(0x20U) != 0)) {
        func_80101FDC(arg0, 2U);
    }
}

void chpumproomswitch_update(Actor* arg0)
{
    s16* var_a2;

    if ((arg0->unk70_10) == 2)
    {
        if (arg0->unk5F == 0)
        {
            if (map_getCurrent() == MAP_E3_WW_CASTLE_PUMP_ROOM)
            {
                var_a2 = &D_80800410_chpumproomswitch;
            }
            else
            {
                var_a2 = &D_80800424_chpumproomswitch;
            }
            arg0->unk5F = sfxsource_playSoundList(0U, arg0->position, var_a2);
        }
        timer_reachedZero(&arg0->unk58);
        sfxsource_setPitch(arg0->unk5F, ml_mapEaseInOut_f(arg0->unk58, 0.0f, 3.5f, 1.0f, 0.3f));
        sfxsource_playSoundList(arg0->unk5F, NULL, NULL);
    }
}

s32 chpumproomswitch_outside_eventHandler(Actor* arg0, s32 eventType, s32 arg2)
{
    switch (eventType)
    {
        case 10:
            if (arg0->unk70_10 == 1 && flag_getValue(FLAG3_9E6_UNK) && flag_getValue(FLAG3_9E7_UNK))
            {
                arg0->unk58 = 3.5f;
                func_80101FDC(arg0, 2U);
                _capod_entrypoint_13(arg0->marker, NULL, 0U, 0x10U);
            }
            break;
        case 11:
            _capod_entrypoint_14();
            _glcutDll_startCutscene(MAP_E1_WW_CRAZY_CASTLE_STOCKADE, 0x20U);
            return 4;
        default:
            return 0;
    }
    return 1;
}