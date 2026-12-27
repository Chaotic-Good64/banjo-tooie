#include "ch/stonepillar.h"

extern ActorData D_808013F0_chstonepillar;
extern ActorData D_80801438_chstonepillar;
extern s16 D_80801480_chstonepillar[];
extern s32 D_8080148C_chstonepillar;
extern s32 D_80801498_chstonepillar;
extern s32 D_808014B8_chstonepillar;
extern u32 D_808014F0_chstonepillar;

typedef struct StonePillarStruct {
    f32 unk0[3];
    f32 unkC[3];
    f32 unk18[3];
    f32 unk24;
    s32 unk28;
    s16 unk2C;
    u8 unk2E;
    u8 unk2F;
    f32 unk30[3];
} StonePillarStruct;

s32 chstonepillar_setLaunchVelocity(Actor*);
void chstonepillar_findPillarPosition(Actor*, s32, f32*);
void chstonepillar_startCamera(Actor*);
void chstonepillar_initPillar(Actor*);
void chstonepillar_findAdjacentPillar(Actor*);
s32 chstonepillar_updateJiggyPhysics(Actor*);
void chstonepillar_resetSequence(Actor*, s32);
s32 chstonepillar_spawnJiggyEffects(Actor*);
void chstonepillar_spawnJiggyTrail(f32*);
void chstonepillar_spawnDust(f32*);
void chstonepillar_setPillarPosition(Actor*);
void chstonepillar_startChallenge(Actor*, s32);
void chstonepillar_setChallengeFlag(Actor*);
int chstonepillar_isActivePillar(Actor*);
void chstonepillar_finishChallenge(Actor*);
void chstonepillar_initPillarData(Actor*);
void chstonepillar_updateChallenge(Actor*);
void chstonepillar_startCompletionCutscene(Actor*);
s32 chstonepillar_isSelectedPillar(Actor*);
void chstonepillar_resetChallenge(Actor*);
void chstonepillar_setState(Actor*, u32, f32, f32);
s32 chstonepillar_updateJiggle(Actor*);
void chstonepillar_updateLoopSound(Actor*, s32);
//Aboveground
ActorData* chstonepillar_actor12E_getActorData(void)
{
    return &D_808013F0_chstonepillar;
}
//Below Ground
ActorData* chstonepillar_actor12F_getActorData(void)
{
    return &D_80801438_chstonepillar;
}

void chstonepillar_updateState(Actor* arg0)
{
    StonePillarStruct* sp2C;
    u32 actorState;
    u32 var_a3;

    sp2C = actor_getAdditionalMem(arg0, 0U);
    actorState = arg0->unk70_10;
    chstonepillar_updateChallenge(arg0);
    if ((sp2C->unk2C == 4) || (collectable_isCollected(8U, 1U) != 0))
    {
        if ((_glcutDll_isCutsceneActive(0xBU) != 0) && (actorState == 3))
        {
            chstonepillar_resetSequence(arg0, 0);
        }
    }
    else if ((flag_getValue(FLAG3_9D7_UNK) != 0) || (chstonepillar_isSelectedPillar(arg0) != 0))
    {
        chstonepillar_updateLoopSound(arg0, 2);
        switch (arg0->unk70_10)
        {
        case 1:
            if ((flag_getValue(FLAG3_9D7_UNK) != 0) && (sp2C->unk2C == 0))
            {
                chstonepillar_resetChallenge(arg0);
                chstonepillar_spawnJiggyEffects(arg0);
                sp2C->unk24 = 0.5f;
                flag_setValueFalse(FLAG3_9D7_UNK);
                if (flag_getValue(FLAG3_9D9_UNK) == 0)
                {
                    var_a3 = 0x810;
                    if (_glcutDll_isCutsceneActive(0xBU) != 0)
                    {
                        var_a3 = 0x910;
                    }
                    _capod_entrypoint_13(arg0->marker, NULL, 0xCU, var_a3);
                    flag_setValueTrue(FLAG3_9D9_UNK);
                    return;
                }
            }
            else if (chstonepillar_setLaunchVelocity(arg0) != 0)
            {
                chstonepillar_setState(arg0, 2U, 1.0f, 1.0f);
                return;
            }
            break;
        case 2:
            if (chstonepillar_updateJiggle(arg0) == 0)
            {
                func_80101FDC(arg0, 3U);
                return;
            }
            break;
        case 3:
            if (chstonepillar_updateJiggyPhysics(arg0) == 0)
            {
                chstonepillar_resetSequence(arg0, 1);
            }
            break;
        }
    }
}

void chstonepillar_resetActor(Actor* arg0)
{
    _subaddiefade_setColorFromIndex(arg0);
    chstonepillar_initPillarData(arg0);
}

void chstonepillar_updateActor(Actor* arg0)
{
    StonePillarStruct* sp24;

    sp24 = actor_getAdditionalMem(arg0, 0U);
    chstonepillar_updateChallenge(arg0);
    chstonepillar_updateLoopSound(arg0, 2);
    if (((arg0->unk70_10) == 2) && (chstonepillar_spawnDust(arg0->position), (chstonepillar_updateJiggle(arg0) == 0)) && (func_80101FDC(arg0, 1U), (collectable_isCollected(8U, 1U) == 0)))
    {
        if ((flag_getValue(FLAG3_9D8_UNK) == 0) && (sp24->unk2C == 0))
        {
            flag_setValueTrue(FLAG3_9D8_UNK);
        }
        if (flag_getValue(FLAG3_9D8_UNK) != 0)
        {
            if ((chstonepillar_isSelectedPillar(arg0) != 0) && (sp24->unk2C != 4))
            {
                chstonepillar_finishChallenge(arg0);
            }
        }
        else
        {
            chstonepillar_setChallengeFlag(arg0);
        }
    }
}
s32 chstonepillar_handleSpawnEvent(Actor* arg0, s32 arg1, s32 arg2)
{
    StonePillarStruct* sp1C;

    switch (arg1)
    {
    case EVENT_95_ACTOR_SPAWNED:

        sp1C = (StonePillarStruct*)actor_getAdditionalMem(arg0, 0U);
        chstonepillar_initPillar(arg0);
        if ((_glcutDll_isCutsceneActive(0xBU) != 0) && (sp1C->unk2C == 0))
        {
            chstonepillar_startCamera(arg0);
        }
        break;
    default:
        return 0;
    }
    return 1;
}

s32 chstonepillar_handleActorEvent(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case 0x3F:
        chstonepillar_startChallenge(arg0, *(s32*)&arg2);
        break;
    case EVENT_95_ACTOR_SPAWNED:
        chstonepillar_setPillarPosition(arg0);
        break;
    default:
        return 0;
    }
    return 1;
}

void chstonepillar_drawPillar(Actor* arg0, s32 arg1)
{
    StonePillarStruct* sp28;
    s32 s0;

    for (s0 = 0; s0 < 5; s0++)
    {
        modelRender_setAppendageVisibility(s0 + 1, 0);
    }
    sp28 = (StonePillarStruct*)actor_getAdditionalMem(arg0, 0U);
    modelRender_setAppendageVisibility(sp28->unk2E + 1, 1);
    actor_drawModelWithCallback(arg0, actor_preDraw);
}

s32 chstonepillar_setLaunchVelocity(Actor* arg0)
{
    StonePillarStruct* temp_s0;
    f32 sp28;

    temp_s0 = actor_getAdditionalMem(arg0, 0U);
    if ((chstonepillar_isSelectedPillar(arg0) == 0) || (flag_getValue(FLAG3_9D5_UNK) == 0))
    {
        return 0;
    }
    sp28 = ml_get_dist_horiz_vec3f(arg0->position, temp_s0->unkC);
    temp_s0->unk30[0] = func_80102D78(arg0, temp_s0->unkC);
    temp_s0->unk30[1] = (f32)((0.3f * sp28) / 0.5f);
    temp_s0->unk30[2] = 822.00006f;
    return 1;
}

void chstonepillar_updatePillarPositions(Actor* arg0)
{
    StonePillarStruct* temp_v0;
    chstonepillar_initPillarData(arg0);
    temp_v0 = (StonePillarStruct*)actor_getAdditionalMem(arg0, 0U);
    chstonepillar_findPillarPosition(arg0, temp_v0->unk28, temp_v0->unk0);
    chstonepillar_findPillarPosition(arg0, temp_v0->unk28 + 1, temp_v0->unkC);
    arg0->position[1] -= (temp_v0->unk28 * 200.0f);
    (arg0->actorDataf)[1] = arg0->position[1];
}

void chstonepillar_findPillarPosition(Actor* arg0, s32 arg1, f32* arg2)
{
    Actor* stonePillar;
    StonePillarStruct* stonePillar_2;
    s32 sp2C;
    f32 sp28;
    sp28 = actor_getModelHeight(arg0);
    //Get Stone Pillar Above Ground
    stonePillar = _subaddiefind_findActorByPropId(0x12E, (s32)&sp2C);
    while (stonePillar != NULL)
    {
        stonePillar_2 = actor_getAdditionalMem(stonePillar, 0U);
        if (arg1 == stonePillar_2->unk2C)
        {
            ml_vec3f_copy(arg2, stonePillar_2->unk18);
            arg2[1] = (f32)(arg2[1] + (sp28 - ((f32)arg1 * 200.0f)));
            return;
        }
        stonePillar = _subaddiefind_findNextActorByPropId(0x12E, &sp2C);
    }
    stonePillar_2 = (StonePillarStruct*)actor_getAdditionalMem(arg0, 0U);
    ml_vec3f_copy(arg2, stonePillar_2->unk18);
    arg2[1] = (f32)(arg2[1] + (sp28 - ((f32)arg1 * 200.0f)));
}

void chstonepillar_startCamera(Actor* arg0)
{
    if (flag_getValue(FLAG3_9D5_UNK) != 0)
    {
        _capod_entrypoint_13(arg0->marker, NULL, D_80801480_chstonepillar[flag_getMultipleValue(FLAG3_9CD_UNK, 3)], 0x810U);
    }
}

void chstonepillar_initPillar(Actor* arg0)
{
    StonePillarStruct* temp_v0;
    f32 sp28[3];

    temp_v0 = actor_getAdditionalMem(arg0, 0U);
    temp_v0->unk2F = 0;
    chstonepillar_findAdjacentPillar(arg0);
    func_80101FDC(arg0, 1U);
    if (collectable_isCollected(8U, 1U) != 0)
    {
        temp_v0->unk2C = -1;
        return;
    }
    if (temp_v0->unk2C == 0)
    {
        chstonepillar_findPillarPosition(arg0, flag_getMultipleValue(FLAG3_9CD_UNK, 3), sp28);
        collectable_setJiggyActorPosition(8, 1, sp28);
        if (flag_getValue(FLAG3_9D7_UNK) != 0)
        {
            chstonepillar_resetChallenge(arg0);
            flag_setValueTrue(FLAG3_9D7_UNK);
        }
    }
}

void chstonepillar_findAdjacentPillar(Actor* arg0)
{
    Actor* var_v0;
    StonePillarStruct* temp_v0;
    StonePillarStruct* temp_s1;
    s32 sp28;

    temp_s1 = actor_getAdditionalMem(arg0, 0U);
    var_v0 = _subaddiefind_findActorByPropId(arg0->unk6C_9, &sp28);
    while (var_v0 != NULL)
    {
        if (var_v0 != arg0)
        {
            temp_v0 = actor_getAdditionalMem(var_v0, 0U);
            if ((temp_s1->unk2C + 1) == temp_v0->unk2C)
            {
                ml_vec3f_copy(temp_s1->unkC, temp_v0);
            }
        }
        var_v0 = _subaddiefind_findNextActorByPropId(arg0->unk6C_9, &sp28);
    }
}

s32 chstonepillar_updateJiggyPhysics(Actor* arg0)
{
    f32 temp_f2;
    f32 gameSpeed;
    f32 sp2C[3];
    f32 temp_f0;


    StonePillarStruct* temp_s0;

    gameSpeed = time_getDelta();
    temp_s0 = actor_getAdditionalMem(arg0, 0U);
    collectable_getJiggyActorPosition(8, TYPE_1_JIGGY, sp2C);
    _fxsparkle_spawnAtPosition(sp2C, 0x12U);
    if (temp_s0->unk2F == 0)
    {
        temp_f0 = temp_s0->unkC[1];
        if (sp2C[1] < temp_f0)
        {
            sp2C[1] = temp_f0;
            temp_s0->unk30[2] *= -0.54f;
            temp_s0->unk30[1] *= 0.08f;
            collectable_setJiggyActorPosition(8, 1, sp2C);
            temp_s0->unk2F = 1U;
            sfxsource_playPooled(3, 0, sp2C, &D_8080148C_chstonepillar);
            return 1;
        }
        else
        {
            temp_f2 = temp_s0->unk30[2];
            temp_s0->unk30[2] -= (1200.0f * gameSpeed);
            sp2C[1] += temp_s0->unk30[2] * gameSpeed;
            if ((temp_f2 >= 0.0f) && (temp_s0->unk30[2] < 0.0f))
            {
                temp_s0->unk30[0] = ml_getYawBetween(sp2C, temp_s0->unkC);
            }
            ml_translateAngleDist(sp2C, temp_s0->unk30[0], temp_s0->unk30[1] * gameSpeed);
        }

    }
    else
    {
        temp_f2 = 1200.0f * gameSpeed;
        temp_s0->unk30[2] -= temp_f2;
        sp2C[1] += temp_s0->unk30[2] * gameSpeed;
        ml_translateAngleDist(sp2C, temp_s0->unk30[0], temp_s0->unk30[1] * gameSpeed);
        if (temp_s0->unk30[2] < 0.0f)
        {
            temp_f0 = temp_s0->unkC[1];
            if (sp2C[1] < temp_f0)
            {
                sp2C[1] = temp_f0;
                temp_s0->unk30[2] = (f32)(temp_s0->unk30[2] * -0.6f);
                sfxsource_playPooled(3, 0, sp2C, &D_8080148C_chstonepillar);
                if (temp_s0->unk30[2] < (2.0f * temp_f2))
                {
                    collectable_setJiggyActorPosition(8, 1, sp2C);
                    return 0;
                }
            }
        }
    }
    collectable_setJiggyActorPosition(8, 1, sp2C);
    return 1;
}

void chstonepillar_resetSequence(Actor* arg0, s32 arg1)
{
    StonePillarStruct* sp1C;

    sp1C = actor_getAdditionalMem(arg0, 0U);
    flag_setValueFalse(FLAG3_9D5_UNK);
    if (arg1 != 0)
    {
        flag_setMultipleValue(FLAG3_9CD_UNK, sp1C->unk2C + 1, 3);
    }
    func_80101FDC(arg0, 1U);
    if (_glcutDll_isCutsceneActive(0xBU) != 0)
    {
        _glcutDll_finishMapTransition();
    }
}

s32 chstonepillar_spawnJiggyEffects(Actor* arg0)
{
    f32 sp2C[3];
    StonePillarStruct* sp28;

    sp28 = actor_getAdditionalMem(arg0, 0U);
    collectable_getJiggyActorPosition(8, 1, sp2C);
    particleEmitter_spawnFromCommands(sp2C, sp2C, 1.0f, 0xE, _fxgenlist_getPillarCommands());
    sp2C[1] += 40.0f;
    chstonepillar_spawnJiggyTrail(sp2C);
    collectable_setJiggyActorPosition(8, 1, sp28);
    return 0;
}

void chstonepillar_spawnJiggyTrail(f32* arg0)
{
    particleEmitter_spawnFromCommands(arg0, NULL, 1.0f, 1, &D_80801498_chstonepillar);
}

void chstonepillar_spawnDust(f32* arg0)
{
    particleEmitter_spawnFromCommands(arg0, arg0, 1.0f, 3, &D_808014B8_chstonepillar);
}

void chstonepillar_setPillarPosition(Actor* arg0)
{
    StonePillarStruct* temp_v0;

    temp_v0 = actor_getAdditionalMem(arg0, 0U);
    arg0->rotation[1] = ml_normalizeAngle_f((f32)(3 - temp_v0->unk2C) * 72.0f);
    if (collectable_isCollected(8U, 1U) != 0)
    {
        temp_v0->unk2C = -1;
    }
    ml_vec3f_copy(arg0->position, arg0->actorDataf);
}

void chstonepillar_startChallenge(Actor* arg0, s32 arg1)
{
    StonePillarStruct* temp_v0;

    temp_v0 = actor_getAdditionalMem(arg0, 0U);
    if ((arg0->unk70_10) != 2)
    {
        if ((temp_v0->unk2C == 0) && (flag_getValue(FLAG3_9D6_UNK) == 0) && (collectable_isCollected(8U, 1U) == 0))
        {
            func_800CE8D8(0, 45.0f, 0x2D);
            func_800CE88C(0, 1);
            flag_setValueTrue(FLAG3_9D6_UNK);
        }
        if (chstonepillar_isActivePillar(arg0) != 0)
        {
            character_setControlsLocked(character_getActiveIndex(), 1);
        }
        gcsfx_playPacked(0x7FF57C16U);
        chstonepillar_setState(arg0, 2U, 1.0f, 1.0f);
    }
}

void chstonepillar_setChallengeFlag(Actor* arg0)
{
    if (flag_getValue(FLAG3_9D8_UNK) == 0)
    {
        flag_setValueTrue(FLAG3_9D8_UNK);
    }
}

int chstonepillar_isActivePillar(Actor* arg0)
{
    StonePillarStruct* sp1C;

    sp1C = (StonePillarStruct*)actor_getAdditionalMem(arg0, 0U);
    return (flag_getMultipleValue(FLAG3_9CD_UNK, 3) == sp1C->unk2C && !flag_getValue(sp1C->unk2C + 0x65C));

}
void chstonepillar_finishChallenge(Actor* arg0)
{
    StonePillarStruct* sp1C;

    sp1C = actor_getAdditionalMem(arg0, 0U);
    if (chstonepillar_isActivePillar(arg0) == 0)
    {
        flag_setValueFalse(FLAG3_9D5_UNK);
        flag_setMultipleValue(FLAG3_9CD_UNK, sp1C->unk2C + 1, 3);
        return;
    }
    character_setControlsLocked(character_getActiveIndex(), 0);
    if (character_isUninterruptible(character_getActiveIndex()) == 0)
    {
        flag_setValueTrue(FLAG3_9D5_UNK);
        flag_setValueTrue(sp1C->unk2C + 0x65C);
        _glcutDll_startCutscene(MAP_B9_MT_PRISON_COMPOUND, 0xBU);
    }
}

void chstonepillar_initPillarData(Actor* arg0)
{
    StonePillarStruct* temp_v0;

    temp_v0 = actor_getAdditionalMem(arg0, 0U);
    temp_v0->unk2C = ((s32)arg0->rotation[1]) - 1;
    temp_v0->unk2F = 0;
    temp_v0->unk24 = 0.0f;
    temp_v0->unk28 = temp_v0->unk2C;
    temp_v0->unk2E = (s8)((s32)arg0->rotation[1] - 1);
    if ((arg0->marker->unk24_22) == 0x19F)
    {
        arg0->rotation[1] = ml_normalizeAngle_f(arg0->rotation[1] - ((f32)temp_v0->unk2C * 18.0f));
    }
    else
    {
        arg0->rotation[1] = 0.0f;
    }
    ml_vec3f_copy(arg0->actorDataf, arg0->position);
    ml_vec3f_copy(temp_v0->unk18, arg0->position);
    if (collectable_isCollected(8U, 1U) != 0) 
    {
        temp_v0->unk2C = -1;
    }
}

void chstonepillar_updateChallenge(Actor* arg0)
{
    if ((flag_getValue(FLAG3_9D6_UNK) != 0) && (flag_getValue(FLAG3_9D7_UNK) == 0) && (chstonepillar_isSelectedPillar(arg0) != 0) && ((meter_isEmpty(0) != 0) || (collectable_isCollected(8U, 1U) != 0)))
    {
        if (meter_isActive(0) != 0)
        {
            func_800CE88C(0, 0);
        }
        flag_setValueTrue(FLAG3_9D7_UNK);
        if (flag_getValue(FLAG3_9D9_UNK) != 0)
        {
            chstonepillar_resetChallenge(arg0);
            if (((u32)arg0->marker->unk24_22) != 0x19F)
            {
                flag_setValueFalse(FLAG3_9D7_UNK);
            }
        }
        if (collectable_isCollected(8U, 1U) == 0)
        {
            chstonepillar_startCompletionCutscene(arg0);
            soundEffect_play(0x17U);
        }
    }
}

void chstonepillar_startCompletionCutscene(Actor* arg0)
{
    if ((flag_getValue(FLAG3_9D9_UNK) == 0) && (map_getCurrent() != MAP_B9_MT_PRISON_COMPOUND) && (character_isUninterruptible(character_getActiveIndex()) == 0))
    {
        _glcutDll_startCutscene(MAP_B9_MT_PRISON_COMPOUND, 0xBU);
    }
}

s32 chstonepillar_isSelectedPillar(Actor* arg0)
{
    StonePillarStruct* sp1C;

    sp1C = (StonePillarStruct*)actor_getAdditionalMem(arg0, 0U);
    if (flag_getMultipleValue(FLAG3_9CD_UNK, 3) == sp1C->unk2C)
    {
        return 1;
    }
    return 0;
}

void chstonepillar_resetChallenge(Actor* arg0)
{
    flag_setMultipleValue(FLAG3_9CD_UNK, 0, 3);
    flag_setMultipleValue(FLAG3_9CD_UNK, 0, 3);
    flag_setValueFalse(FLAG3_9D6_UNK);
    flag_setValueFalse(FLAG3_9D5_UNK);
    func_80101FDC(arg0, 1U);
}

void chstonepillar_setState(Actor* arg0, u32 arg1, f32 arg2, f32 arg3)
{
    StonePillarStruct* temp;
    if (arg1 != (arg0->unk70_10))
    {
        func_80101FDC(arg0, arg1);
        temp = actor_getAdditionalMem(arg0, 0U);
        temp->unk24 = arg2;
        arg0->unk58 = 0.3f;
        rumble_playEven(0, 3.0f, arg3);
    }
}

s32 chstonepillar_updateJiggle(Actor* arg0)
{
    f32 sp2C[3];
    StonePillarStruct* sp28;

    sp28 = actor_getAdditionalMem(arg0, 0U);
    if ((timer_reachedZero(&arg0->unk58) != 0) && (((u32)arg0->marker->unk24_22) != 0x19F) && (collectable_isCollected(8U, 1U) == 0) && (sp28->unk2C != 4) && (chstonepillar_isSelectedPillar(arg0) != 0))
    {
        soundEffect_play(0xEU);
    }
    if (sp28->unk24 > 0.0f)
    {
        sp28->unk24 = (f32)(sp28->unk24 - time_getDelta());
        ml_vec3f_copy(&sp2C, arg0->actorDataf);
        sp2C[0] += rand_fBounded(-7.5f, 7.5f);
        sp2C[2] += rand_fBounded(-7.5f, 7.5f);
        ml_vec3f_copy(arg0->position, &sp2C);
        return 1;
    }
    ml_vec3f_copy(arg0->position, arg0->actorDataf);
    return 0;
}

void chstonepillar_updateLoopSound(Actor* arg0, s32 arg1)
{
    u32 temp_a2;

    temp_a2 = arg1 == (arg0->unk70_10);
    if ((temp_a2 != 0) || ((temp_a2 == 0) && (arg0->unk5F != 0)))
    {
        _subaddieaudioloop_update(arg0, NULL, temp_a2, &D_808014F0_chstonepillar);
    }
}
