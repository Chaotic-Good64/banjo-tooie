#include "ch/grunty/fireball.h"


extern ActorData D_80800480_chgruntyfireball;
extern u32 D_808004C8_chgruntyfireball;
extern s32 D_808004E0_chgruntyfireball[][3];
extern s32 D_808004F8_chgruntyfireball;
extern f32 D_8080050C_chgruntyfireball;
extern s32 D_80800514_chgruntyfireball;
extern s32 D_80800524_chgruntyfireball;
extern s32 D_80800554_chgruntyfireball;
extern s32 D_80800588_chgruntyfireball;

void chgruntyfireball_spawnImpact(Actor*);
void chgruntyfireball_spawnTrail(Actor*);

ActorData* chgruntyfireball_getActorData()
{
    return &D_80800480_chgruntyfireball;
}

void chgruntyfireball_init(Actor* actor)
{
    actor->actorData[3] = 0;
    actor_setFlags(actor, 0x40);
}

void chgruntyfireball_update(Actor* actor)
{
    _subaddieaudioloop_update(actor, actor->position, 1U, &D_808004C8_chgruntyfireball);
    switch (actor->unk70_10)
    {
    case 1:
        chgruntyfireball_spawnTrail(actor);
        break;
    case 2:
        if (actor_updateMovement(actor, 0x400007) & 0x20)
        {
            rumble_playEven(0, 1.0f, 0.18f);
            camShake_play(0, 22.0f, 0.8f);
            chgruntyfireball_spawnImpact(actor);
        }
        else
        {
            chgruntyfireball_spawnTrail(actor);
        }
        break;
    }
    if (((s32*)actor->actorData)[3] != 0)
    {
        light_setPosition(((s32*)actor->actorData)[3], actor->position);
        light_setColors(((s32*)actor->actorData)[3], D_808004E0_chgruntyfireball[main_getFrameCountBits(1)]);
    }
}

s32 chgruntyfireball_eventHandler(Actor* actor, s32 arg1, s32 arg2)
{
    f32 sp34[3];
    s32 temp_v0;
    u32* temp_a0;

    switch (arg1)
    {
    case 0xA:
        actor_enableCollision(actor);
        func_80101FDC(actor, 2U);
        player_predictPosition((arg2 >> 0x10) & 0xFFFF, sp34, 0);
        temp_a0 = &actor->actorData[4];
        sp34[1] += 50.0f;
        ml_getdiff_vec3f((f32*)temp_a0, sp34, actor->position);
        ml_vec3f_set_length((f32*)temp_a0, (f32)(arg2 & 0xFFFF));
        _subaddieaudioquick_playSound(actor, actor->position, &D_808004F8_chgruntyfireball);
        break;
    case 0x40:
        chgruntyfireball_spawnImpact(actor);
        break;
    case EVENT_95_ACTOR_SPAWNED:
        temp_v0 = light_createNew();
        actor->actorData[3] = temp_v0;
        light_setPosition(temp_v0, actor->position);
        light_setRange(actor->actorData[3], &D_8080050C_chgruntyfireball);
        break;
    default:
        return 0;
    }
    return 1;
}

void chgruntyfireball_spawnImpact(Actor* actor)
{
    f32 sp7C[3];
    f32 sp70[3];
    s32 temp_s5;
    s32 var_s1;

    actor_disableCollision(actor);
    _subaddieaudioquick_playSound(actor, actor->position, &D_80800514_chgruntyfireball);
    ml_vec3f_copy(sp7C, actor->position);
    sp7C[1] += -10.0f;
    temp_s5 = func_800B53A4(0xA);
    for (var_s1 = 0; var_s1 < 0xA; var_s1++)
    {
        ml_vec3f_getVecFromYaw(sp70, (f32)var_s1 * 36.0f, rand_fBounded(60.0f, 80.0f));
        ml_vec3f_add(sp70, actor->position);
        func_800BABB8(temp_s5, sp70, sp7C, 1.0f, &D_80800524_chgruntyfireball);
    }
    if (((s32*)actor->actorData)[3] != 0)
    {
        ((s32*)actor->actorData)[3] = _chlightfader_updateLight(((s32*)actor->actorData)[3], 1.5f, 2);
    }
    actor_mark_delete(actor);
}

void chgruntyfireball_spawnTrail(Actor* actor)
{
    f32 sp2C[3];
    particleEmitter_spawnFromCommands(actor->position, actor->position, 1.0f, 1, &D_80800588_chgruntyfireball);
    ml_vec3f_copy(sp2C, &actor->actorData[4]);
    ml_vec3f_set_length(sp2C, 100.0f);
    ml_vec3f_apply_scale(sp2C, -1.0f);
    ml_vec3f_add(sp2C, actor->position);
    particleEmitter_spawnFromCommands(sp2C, actor->position, 0.8f, 1, &D_80800554_chgruntyfireball);
}
