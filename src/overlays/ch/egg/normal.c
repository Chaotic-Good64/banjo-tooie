#include "ch/egg/normal.h"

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

void cheggNormal_update(Actor* arg0);
ActorData D_808004D0_cheggnormal =
{
    /*0x0*/ 0x26C,
    /*0x2*/ 0x15A,
    /*0x4*/ 0x9D7,
    /*0x6*/ 0x1,
    /*0x8*/ 0,
    /*0xC*/ cheggNormal_update,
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
    /*0x34*/ _suegg_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8800,
    /*0x3E*/ 0,
    /*0x40*/ _suegg_eventHandler,
    /*0x44*/ 0x0000,
    /*0x46*/ 0x0000
};

void cheggnormal_spawnParticles(Actor* arg0)
{
    s32 temp[2];
    f32 sp74[3];
    f32 sp68[3];
    f32 temp_f24;
    EggNormalData* temp_s3;

    temp_s3 = (EggNormalData*)actor_getAdditionalMem(arg0, 0U);
    temp_s3->unk28 = (f32)(temp_s3->unk28 - time_getDelta());
    temp_f24 = ml_map_f(temp_s3->unk30, 0, 2.0f, 0.0333f, 0.1f);
    while (temp_s3->unk28 <= 0.0f)
    {
        temp_s3->unk28 += temp_f24;
        ml_vec3f_copy(sp74, arg0->position);
        if (temp_s3->unk39_4)
        {
            ml_getScaledVec3f(sp68, &arg0->actorData[4], 0.125f);
            if (rand_f() < 0.5f)
            {
                _fxegg_spawnDirectionalBlueSparkle(sp74, sp68, arg0->scale);
            }
            else
            {
                _fxegg_spawnLightBlueSparkle(sp74, sp68, arg0->scale);
            }
        }
        else if (rand_f() < 0.5f)
        {
            _fxegg_spawnWeatherBlueSparkle(sp74, arg0->scale);
        }
        else
        {
            _fxegg_spawnBlueSparkle(sp74, arg0->scale);
        }
    }

}

void cheggNormal_update(Actor* arg0)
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
                cheggnormal_spawnParticles(arg0);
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
                cheggnormal_spawnParticles(arg0);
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

ActorData* cheggnormal_getActorData(void) 
{
    return &D_808004D0_cheggnormal;
}

Actor* cheggnormal_spawnRearEgg(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    Actor* temp_v0;
    EggNormalData* temp_v0_2;
    _sueggmove_findCollision(arg0);
    temp_v0 = _suegg_spawn(0x15A, arg1, arg3);
    temp_v0_2 = (EggNormalData*)actor_getAdditionalMem(temp_v0, 0U);
    temp_v0_2->unk38 = 1;
    temp_v0->scale = 0.134f;
    _suegg_setAnimationSpeed(temp_v0, 30.0f);
    _sueggmove_setBounceEnabled(temp_v0, 1);
    _sueggmove_setGravityLimits(temp_v0, -2200.0f, -22000.0f);
    _sueggmove_setPosition(temp_v0, arg2);
    temp_v0->unk70_10 = 2;
    temp_v0_2->unk39_4 = 0;
    return temp_v0;
}

Actor* cheggnormal_spawnEgg(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    Actor* temp_v0;
    EggNormalData* temp_s1;

    _sueggmove_findCollision(arg0);
    temp_v0 = _suegg_spawn(0x15A, arg1, arg3);
    temp_s1 = (EggNormalData*)actor_getAdditionalMem(temp_v0, 0U);
    temp_v0->scale = 0.25f;
    _sueggmove_setBounceEnabled(temp_v0, 0);
    _sueggmove_setGravityLimits(temp_v0, 0, -100000.0f);
    _suegg_setAnimationSpeed(temp_v0, 30.0f);
    _sueggmove_setPosition(temp_v0, arg2);
    temp_v0->unk70_10 = 1;
    if (character_isInFirstPersonState(arg3) != 0)
    {
        temp_s1->unk39_4 = 1;
    }
    else
    {
        temp_s1->unk39_4 = 0;
    }
    return temp_v0;
}
