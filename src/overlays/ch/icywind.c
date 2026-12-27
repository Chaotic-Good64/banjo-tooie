#include "ch/icywind.h"

void chicywind_pushPlayer(Actor*);


extern ActorData D_80800300_chicywind;
extern u32 D_80800348_chicywind;
extern s32 D_80800358_chicywind;

ActorData* chicywind_getActorData()
{
    return &D_80800300_chicywind;
}

void chicywind_init(Actor* arg0)
{
    if (collectable_isCollected(0x21U, 0U) != 0)
    {
        actor_mark_delete(arg0);
    }
}

void chicywind_update(Actor* arg0)
{
    int temp = arg0->unk70_10 == 2;
    f32 sp30[3];
    if ((temp != 0) || ((temp == 0) && (arg0->unk5F != 0)))
    {
        _subaddieaudioloop_update(arg0, arg0->position, temp, &D_80800348_chicywind);
    }
    if (collectable_isCollected(0x21U, 0U) != 0)
    {
        actor_mark_delete(arg0);
        return;
    }
    switch (arg0->unk70_10)
    {
    case 1:
        if (func_8010C9B0(arg0->position, 0x3E8U) != 0)
        {
            func_80101FDC(arg0, 2U);
            arg0->unk58 = rand_fBounded(0.15f, 0.2f);
            return;
        }
        return;
    case 2:
        if (timer_reachedZero(&arg0->unk58) != 0)
        {
            ml_vec3f_copy(sp30, arg0->position);
            ml_translateAngleDist(sp30, arg0->rotation[1], -200.0f);
            particleEmitter_spawnFromCommands(arg0->position, sp30, 1.0f, 1, &D_80800358_chicywind);
            arg0->unk58 = rand_fBounded(0.15f, 0.2f);
        }
        chicywind_pushPlayer(arg0);
        if (func_8010C9B0(arg0->position, 0x708U) == 0)
        {
            func_80101FDC(arg0, 1U);
        }
        break;
    }
}

void chicywind_pushPlayer(Actor* arg0)
{
    f32 sp4C[3];
    f32 sp40[3];
    f32 var_f2;
    f32 sp38;
    f32 sp34;
    u32 characterIndex;

    characterIndex = character_getActiveIndex();
    switch (character_getTransform(characterIndex))
    {
    default:
        sp34 = 0.85f;
        break;
    case TRANSFORM_B_KAZOOIE:
    case TRANSFORM_11_CLOCKWORK:
        sp34 = 0.65f;
        break;
    case TRANSFORM_2_SNOWBALL:
        sp34 = ml_map_f(character_getCurrentHealth(characterIndex), 1.0f, character_getMaxHealth(characterIndex), 0.6f, 1.0f);
        break;
    }
    character_getCoords(characterIndex, sp40);
    sp38 = ml_map_f(ml_vec3f_distance(sp40, arg0->position), 1000.0f, 1800.0f, 1200.0f, 300.0f) * (1.0f / sp34);
    ml_vec3f_getVecFromYaw(sp4C, ml_getYawBetween(arg0->position, sp40), sp38);
    character_addVelocityToPosition(characterIndex, &sp4C);
}
