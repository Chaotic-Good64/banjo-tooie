#include "ch/factory/poster.h"

extern ActorData D_80800110_chfactoryposter;
extern s32 D_80800158_chfactoryposter;

ActorData* chfactoryposter_getActorData()
{
    return &D_80800110_chfactoryposter;
}

void chfactoryposter_updateVisibility(Actor* arg0)
{
    if (flag_getValue(FLAG_03D_UNK) != 0)
    {
        mapModel_setAppendageVisibility(2, 2);
        actor_mark_delete(arg0);
        return;
    }
    mapModel_setAppendageVisibility(2, 1);
}

void chfactoryposter_update(Actor* arg0)
{
    f32 sp24[3];

    if (arg0->unk70_10 == 1 && func_800F6438(character_getActiveIndex()) != 0)
    {
        character_getCoords(character_getActiveIndex(), sp24);
        if (sp24[0] < arg0->position[0]) {
            _subaddieaudioquick_playSound(arg0, arg0->position, &D_80800158_chfactoryposter);
            mapModel_setAppendageVisibility(2, 2);
            flag_setValueTrue(FLAG_03D_UNK);
            actor_mark_delete(arg0);
        }
    }
}