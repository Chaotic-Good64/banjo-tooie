#include "ch/podiumbankaz.h"

void chpodiumbankaz_updateFadeAlpha(Actor*, s32);

void chpodiumbankaz_updateFade(Actor* arg0) {
    if (ability_getValue(ABILITY_1C_SPLIT_UP) != 0) {
        _subaddiefade_setAlpha(arg0, 0xFF);
        return;
    }
    _subaddiefade_setAlpha(arg0, 0x87);
}

void chpodiumbankaz_startDialogue(Actor* arg0)
{
    if (flag_getValue(FLAG_4F4_FTT_SPLIT_UP_PAD) == 0)
    {
        if ((_subaddiedialog_canStartForPlayer(arg0->position, 0xFA, 0)) && (_subaddiedialog_show(arg0->marker, 0xD82U, 0xEU, arg0->position, 0U)))
        {
            flag_setValueTrue(FLAG_4F4_FTT_SPLIT_UP_PAD);
        }
    }
}

void chpodiumbankaz_updateBanjoState(Actor* arg0)
{

    switch (arg0->unk70_10)
    {
        case 1:
            chpodiumbankaz_startDialogue(arg0);
            return;
        case 2:
            func_80101FDC(arg0, 3U);
            return;
        case 3:
            if ((character_existsAtIndex(arg0->unk79_4) == 0) || (character_checkInterrupt(arg0->unk79_4, 4U) == 2))
            {
                func_80101FDC(arg0, 1U);
            }
            return;
    }
}

void chpodiumbankaz_updateKazooieState(Actor* arg0) {

    switch (arg0->unk70_10)
    {
        case 1:
            chpodiumbankaz_startDialogue(arg0);
            return;
        case 2:
            func_80101FDC(arg0, 3U);
            return;
        case 3:
            if ((character_existsAtIndex(arg0->unk79_4) == 0) || (character_checkInterrupt(arg0->unk79_4, 5U) == 2)) {
                func_80101FDC(arg0, 1U);
            }
            return;
    }
}

void chpodiumbankaz_checkBanjoUse(ActorMarker* marker, s32 charIndex)
{
    Actor* actor;
    TransformationId charTransform;
    f32 position[3];

    if (!ability_getValue(ABILITY_1C_SPLIT_UP))
    {
        return;
    }
    charTransform = character_getTransform(charIndex);
    actor = actorList_getFromMarker(marker);
    if ((charTransform == TRANSFORM_1_BK || charTransform == TRANSFORM_A_BANJO) && (actor->unk70_10 == 3 || character_checkInterruptWithPositionAndFloat(charIndex, 0x3A, actor->position, actor->rotation[1]) == 2))
    {
        if (charTransform == TRANSFORM_A_BANJO)
        {
            character_getCoords(charIndex, position);
            _sudeflect_updateCylinderCollisions(position, 125.0f, 0.0f, 40.0f, 0x1C);
        }
        actor->unk79_4 = charIndex;
        func_80101FDC(actor, 2U);
    }
}

void chpodiumbankaz_checkKazooieUse(ActorMarker* arg0, s32 charIndex)
{
    Actor* sp1C;
    TransformationId transform;

    if (ability_getValue(ABILITY_1C_SPLIT_UP) != 0)
    {
        transform = character_getTransform(charIndex);
        sp1C = actorList_getFromMarker(arg0);
        if ((transform == TRANSFORM_B_KAZOOIE) && ((sp1C->unk70_10 == 3) || character_checkInterruptWithPosition(charIndex, 0x3B, sp1C->position) == 2)) {
            sp1C->unk79_4 = charIndex;
            func_80101FDC(sp1C, 2U);
        }
    }
}

void chpodiumbankaz_updateFadeAlpha(Actor* arg0, s32 arg1) {
    if (arg1 == 0x1C) {
        _subaddiefade_setAlpha(arg0, 0xFF);
    }
}

s32 chpodiumbankaz_updateBanjoEvent(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case 0x1A:
        chpodiumbankaz_updateFadeAlpha(arg0, arg2);
        return 1;
    case 0x91:
        if (flag_getValue(FLAG3_A84_UNK) != 0) {
            chpodiumbankaz_checkBanjoUse(arg0->marker, arg2);
        }
        return 1;
    default:
        return 0;
    }
}

s32 chpodiumbankaz_updateKazooieEvent(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
        case 0x1A:
            chpodiumbankaz_updateFadeAlpha(arg0, arg2);
            return 1;
        case 0x91:
            if (flag_getValue(FLAG3_AC2_UNK) != 0) {
                chpodiumbankaz_checkKazooieUse(arg0->marker, arg2);
            }
            return 1;
        default:
            return 0;
    }
}

extern ActorData D_80800500_chpodiumbankaz;
ActorData* chpodiumbankaz_actor157_getActorData()
{
    return &D_80800500_chpodiumbankaz;
}
extern ActorData D_80800548_chpodiumbankaz;
ActorData* chpodiumbankaz_actor156_getActorData()
{
    return &D_80800548_chpodiumbankaz;
}
