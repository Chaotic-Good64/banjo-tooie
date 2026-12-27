#include "ch/egg/fire.h"

s32 D_808003B0_cheggfire[3] = {0xE0,0xC0,0x64};
void cheggfire_update(Actor* arg0);
void cheggfire_init(Actor* arg0);
ActorData D_808003BC_cheggfire =
{
    /*0x0*/ 0x26D,
    /*0x2*/ 0x15B,
    /*0x4*/ 0x9C1,
    /*0x6*/ 0x1,
    /*0x8*/ 0,
    /*0xC*/ cheggfire_update,
    /*0x10*/ func_80105834,
    /*0x14*/ _subaddiedraw25d_draw,
    /*0x18*/ 0x0000,
    /*0x1A*/ 0x0000,
    /*0x1C*/ 1.0f,
    /*0x20*/ 0x0000,
    /*0x22*/ 0x0000,
    /*0x24*/ 0x0000,
    /*0x26*/ 0x4,
    /*0x28*/ _suegg_free,
    /*0x2C*/ _suegg_getActorData,
    /*0x30*/ 0x4C,
    /*0x32*/ 0,
    /*0x34*/ cheggfire_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8800,
    /*0x3E*/ 0,
    /*0x40*/ _suegg_eventHandler,
    /*0x44*/ 0x0000,
    /*0x46*/ 0x0000
};

typedef struct {
    s32 unk0[10];
    f32 unk28;
    f32 unk2C;
    f32 unk30;
    f32 unk34;
    s8 unk38;
    u8 unk39_7 : 1;
    u8 unk39_6 : 1;
    u8 unk39_5 : 1;
    u8 unk39_4 : 1;
    u8 unk39_3 : 1;
    u8 unk39_2 : 1;
    u8 unk39_1 : 1;
    u8 unk39_0 : 1;
} EggNormalData;

void cheggfire_spawnParticles(Actor* arg0)
{
    EggNormalData* sp24;
    f32 temp_f0;

    sp24 = (EggNormalData*)actor_getAdditionalMem(arg0, 0U);
    sp24->unk28 = (f32)(sp24->unk28 - time_getDelta());
    temp_f0 = ml_map_f(sp24->unk30, 0.0f, 2.0f, 0.0333f, 0.1f);

    while (sp24->unk28 <= 0)
    {
        sp24->unk28 = (f32)(sp24->unk28 + temp_f0);
    }

    if (main_getFrameCountBits(1) == 0)
    {
        _fxegg_spawnFire(arg0->position, arg0->scale);
    }
}

void cheggfire_update(Actor* arg0)
{
    EggNormalData* sp2C;

    sp2C = (EggNormalData*)actor_getAdditionalMem(arg0, 0U);
    switch (arg0->unk70_10)
    {
    case 1:
        if (_suegg_updateCollisionWithHits(arg0) == 0)
        {
            if (ml_vec3f_is_zero(&arg0->actorData[4]) != 0)
            {
                sp2C->unk39_7 = 1;
            }
            else
            {
                cheggfire_spawnParticles(arg0);
                _suegg_update(arg0);
                if (_suegg_isEggTimedOut(arg0) != 0)
                {
                    sp2C->unk39_7 = 1;
                }
            }
        }
        break;
    case 2:
        if (_suegg_updateCollisionWithHits(arg0) == 0)
        {
            arg0->scale = ml_map_f(sp2C->unk30, 0.0f, 0.134f, 0.1f, 0.25f);
            if (_sueggmove_isCollisionActive(arg0) != 0)
            {
                _suegg_playSound(arg0);
            }
            if (_suegg_isFuseExpired(arg0) != 0)
            {
                sp2C->unk39_7 = 1;
            }
            else if (_suegg_isNearPlayerAbove(arg0) != 0)
            {
                _sueggmisc_collectEgg(arg0);
            }
            else
            {
                cheggfire_spawnParticles(arg0);
                _suegg_update(arg0);
            }
        }
        break;
    }
    if (sp2C->unk39_7)
    {
        _suegg_destroy(arg0);
    }
}

void cheggfire_init(Actor* arg0)
{
    _suegg_init();
    _suegg_createLight(arg0, D_808003B0_cheggfire);
}

ActorData* cheggfire_getActorData(void) {
    return &D_808003BC_cheggfire;
}

Actor* cheggfire_spawnRearEgg(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    Actor* temp_v0;
    EggNormalData* temp_v0_2;
    _sueggmove_findCollision(arg0);
    temp_v0 = _suegg_spawn(0x15B, arg1, arg3);
    temp_v0->scale = 0.134f;
    _suegg_setAnimationSpeed(temp_v0, 30.0f);
    _sueggmove_setBounceEnabled(temp_v0, 1);
    _sueggmove_setGravityLimits(temp_v0, -2200.0f, -22000.0f);
    _sueggmove_setPosition(temp_v0, arg2);
    temp_v0->unk70_10 = 2;
    return temp_v0;
}

Actor* cheggfire_spawnEgg(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    Actor* temp_v0;

    _sueggmove_findCollision(arg0);
    temp_v0 = _suegg_spawn(0x15B, arg1, arg3);
    temp_v0->scale = 0.25f;
    _sueggmove_setBounceEnabled(temp_v0, 0);
    _sueggmove_setGravityLimits(temp_v0, 0.0f, -100000.0f);
    _suegg_setAnimationSpeed(temp_v0, 30.0f);
    _sueggmove_setPosition(temp_v0, arg2);
    temp_v0->unk70_10 = 1;
    return temp_v0;
}
