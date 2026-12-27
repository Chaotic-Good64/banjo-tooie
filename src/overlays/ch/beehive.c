#include "ch/beehive.h"

extern s32 D_808002F0_chbeehive;
extern s32 D_80800300_chbeehive;
extern s32 D_80800320_chbeehive;
extern f32 D_80800364_chbeehive;

void chbeehive_playAnimationSound(Actor*);


s32 _subaddiesect_updateActorSection(Actor*, s32, u32);
typedef struct { u8 pad[0x78]; u32 hi : 29; u32 b : 1; u32 lo : 2; } BF_w78_2;


void chbeehive_init(Actor* arg0)
{
    s32 temp;
    ml_vec3f_copy(&arg0->actorDataf[4], arg0->position);
    arg0->unk50 = arg0->rotation[1];
    arg0->actorData[0] = _subaddiesect_findSection(arg0);
    arg0->unk74_7 = arg0->unk74_7 - 0x32;
    if (arg0->actorData[0] != -1)
    {
        _subaddiesect_snapToSection(arg0, (s32)arg0->actorData[0], 0);
    }
}

void chbeehive_update(Actor* arg0)
{
    s32 temp_a1;

    if (!(arg0->unk7A_2) && ((temp_a1 = arg0->actorData[0], (temp_a1 == -1)) || (_subaddiesect_updateActorSection(arg0, temp_a1, 0xBU) != 0)))
    {
        chbeehive_playAnimationSound(arg0);
    }
}
void chbeehive_spawnBreakEffects(Actor* arg0, s32* arg1)
{
    f32 sp2C[3];

    _subaddieaudioquick_playSound(arg0, arg0->position, &D_808002F0_chbeehive);
    _subaddieaudioquick_playSound(arg0, arg0->position, &D_80800300_chbeehive);
    particleEmitter_spawnFromCommands(arg0->position, NULL, arg0->scale, 1, &D_80800320_chbeehive);
    if (arg0->unk3C != NULL)
    {
        event_sendToActorByMarker(arg0->unk3C, 0x53, 0);
    }
    ml_vec3s_to_vec3f(&sp2C, *arg1 + 4);
    sp2C[1] = arg0->position[1];
    _chexploder_queueAtPosition(arg0, &sp2C, 0x2CU);
}

void chbeehive_playAnimationSound(Actor* arg0)
{

    if (actor_findReachedAnimTime(arg0, &D_80800364_chbeehive) != 0)
    {
        if (!arg0->unk5F)
        {
            arg0->unk5F = sfxsource_new();
            sfxsource_setSfxId(arg0->unk5F, 0x447);
            sfxsource_setVolume(arg0->unk5F, 0x2EE0);
            sfxsource_setPosition(arg0->unk5F, arg0->position);
            sfxsource_set_fade_distances(arg0->unk5F, 300.0f, 1500.0f);
        }
        if (arg0->unk5F != 0)
        {
            sfxsource_stop(arg0->unk5F);
            sfxsource_setPitch(arg0->unk5F, actor_getAnimTimer(arg0) + 0.5f);
            sfxSource_setunk43_7ByIndex(arg0->unk5F, 3);
            _subaddieaudioquick_setListenerFilter(arg0->unk5F, arg0->unk70_0);
            sfxsource_play(arg0->unk5F);
        }
    }
}

s32 chbeehive_eventHandler(Actor* arg0, s32 arg1, s32* arg2)
{
    switch (arg1)
    {
        case 0x40:
            chbeehive_spawnBreakEffects(arg0, arg2);
        case 0x90:
            break;
        case EVENT_1F_ACTOR_ONSCREEN:
            actor_preDraw(arg0);
            modelRender_setAppendageVisibility(3, 1);
            break;
        default:
            return 0;
    }
    return 1;
}

extern ActorData D_80800374_chbeehive;
ActorData* chbeehive_getActorData()
{
    return &D_80800374_chbeehive;
}
