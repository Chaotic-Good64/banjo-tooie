#include "ch/secreteggs.h"

typedef struct unkEggData
{
    u16 unk0;
    u16 unk4;
    u16 unk8;
    u16 unkC;
} unkEggData;

extern unkEggData D_80800494_chsecreteggs[0x3];
extern s32 D_808004A8_chsecreteggs;
extern f32 D_808004EC_chsecreteggs[5];
extern f32 D_80800500_chsecreteggs[3];
extern ActorData D_8080050C_chsecreteggs;

void chsecreteggs_spawnSparkles(Actor* arg0)
{
    s32 temp_v0;

    temp_v0 = func_800B53A4(0x14);
    func_800BABB8(temp_v0, arg0->position, arg0->position, 1.0f, &D_808004A8_chsecreteggs);
    switch (arg0->marker->unk14)
    {
    case 0x974:
        particleEmitter_setAsset(temp_v0, ASSET_9DF_PURPLE_SPARKLE);
        break;
    case 0x975:
        particleEmitter_setAsset(temp_v0, ASSET_9E0_BLUE_SPARKLE);
        break;
    case 0x976:
        particleEmitter_setAsset(temp_v0, ASSET_9E2_GOLD_SPARKLE);
        break;
    }
    particleEmitter_emitN(temp_v0, 0x14);
}

void chsecreteggs_init(Actor* arg0)
{
    if (arg0->unk7A_5)
    {
        if (flag_getValue(FLAG_3E7_SNS_EGG_HATCHED_YELLOW) != 0)
        {
            actorMarker_mark_delete(arg0->marker);
            return;
        }
        actor_disableCollision(arg0);
    }
}

void chsecreteggs_update(Actor* arg0) 
{
    switch (arg0->unk70_10)
    {
    case 1:
    {
        f32 sp3C[5] = D_808004EC_chsecreteggs;
        f32 sp30[3] = D_80800500_chsecreteggs;
        if (actor_findReachedAnimTime(arg0, sp3C) != 0)
        {
            sfxsource_playPackedAtPosition(0xF2EFA53F, arg0->position, 0x04B000FA);
        }
        else if (actor_findReachedAnimTime(arg0, sp30) != 0)
        {
            sfxsource_playPackedAtPosition(0xBFCFA53D, arg0->position, 0x04B000FA);
        }
        if (arg0->unk7A_5)
        {
            s32 temp_v0 = _marker_getCharacterOnTop(arg0->marker);
            if (temp_v0 != -1)
            {
                character_checkInterruptWithMarker(temp_v0, 0x53, arg0->marker);
                return;
            }
        }
    }
    return;
    case 2:
        if (actor_isAnimAt(arg0, 0.32f) != 0)
        {
            sfxsource_playPackedAtPosition(0x7FFF4561, arg0->position, 0x04B000FA);
        }
        if (actor_isAnimAt(arg0, 0.4f) != 0)
        {
            chsecreteggs_spawnSparkles(arg0);
            if (arg0->unk7A_5)
            {
                character_interruptWithPosition(character_getActiveIndex(), 9, arg0->position);
                return;
            }
        }
        else if (actor_isAnimStopped(arg0) != 0)
        {
            if ((arg0->unk7A_5) && (flag_getValue(FLAG_3E7_SNS_EGG_HATCHED_YELLOW) == 0))
            {
                flag_setValueTrue(FLAG_3E7_SNS_EGG_HATCHED_YELLOW);

                event_sendToActorsOfType(0x514, 0x18, arg0->unk7A_5 ? 1 : 0);
            }
            _subaddiefade_startFadeOut(arg0);
        }
        break;
    }
}

s32 chsecreteggs_eventHandler(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 var_a1;

    switch (arg1)
    {
        case 0x18:
            if (arg0->unk70_10 != 2)
            {
                func_80102424(arg0, 2);
            }
            return 1;
        case EVENT_1F_ACTOR_ONSCREEN:
            actor_preDraw(arg0);
            switch (D_80800494_chsecreteggs[arg0->unk70_10].unk0)
            {
            case 0x1D4:
                modelRender_setAppendageVisibility(1, 1);
                break;
            case 0x1D5:
                modelRender_setAppendageVisibility(1, 2);
                break;
            }
            return 1;
        case EVENT_3E_ACTOR_TOUCHED:
            var_a1 = 0;
            if (arg0->marker->unk14 != 0x974)
            {
                if (arg0->marker->unk14 == 0x975)
                {
                    flag_setValueTrue(FLAG_3E3_SNS_EGG_ACQUIRED_BLUE);
                    var_a1 = 0x1551;
                }
            }
            else
            {
                flag_setValueTrue(FLAG_3E5_SNS_EGG_ACQUIRED_PINK);
                var_a1 = 0x1552;
            }
            if (var_a1 != 0)
            {
                _subaddiedialog_show(arg0->marker, var_a1, 4, arg0->position, 0x6F);
            }
            inventory_incrementValue(0x52);
            chsecreteggs_spawnSparkles(arg0);
            soundEffect_play(0xE);
            actorMarker_mark_delete(arg0->marker);
            return 1;
        default:
            return 0;
    }
}

ActorData* chsecreteggs_getActorData(void)
{
    return &D_8080050C_chsecreteggs;
}
