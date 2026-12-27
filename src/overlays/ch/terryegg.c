#include "ch/terryegg.h"

void chterryegg_updateEvent(Actor*, s32, s32);
void chterryegg_setSpline(Actor*);
s32 chterryegg_setScale(Actor*, f32);
void chterryegg_updateState(Actor*, s32);
void chterryegg_updateSound(Actor*);
void chterryegg_playSound(Actor*);
void chterryegg_updateLoopSound(Actor*);
void chterryegg_playPackedSound(Actor*);
s32 chterryegg_getEggsRemaining();
s32 chterryegg_isSelectedEgg(Actor*);
f32 chterryegg_getEggScale(Actor*, s32);

extern Prop* B_80801460_chterryegg[];

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chterryegg_Anim;

s32 chterryegg_checkNestDestination(s32 arg0, s32 arg1, f32* arg2);
void chterryegg_spawnTaxi(s32 arg0, s32* arg1, u32 arg2, ActorMarker* arg3);
void chterryegg_actor3AA_update(Actor* arg0);
void chterryegg_actor3AA_init(Actor* arg0);
s32 chterryegg_actor3AA_eventHandler(Actor* arg0, s32 arg1, s32 arg2);
void chterryegg_actor3D6_update(Actor* arg0);
void chterryegg_updatePath(Actor* arg0);
void chterryegg_actor3D6_init(Actor* arg0);
s32 chterryegg_actor3D6_eventHandler(Actor* arg0, s32 arg1, s32 arg2);
void chterryegg_actor3D7_update(Actor* arg0);
s32 chterryegg_actor3D7_eventHandler(Actor* arg0, s32 arg1, s32 arg2);

void *D_80801260_chterryegg[2] = {
    chterryegg_checkNestDestination,
    chterryegg_spawnTaxi,
};

u8 D_80801268_chterryegg[4] = { 20, 16, 13, 78 };
u32 D_8080126C_chterryegg[5] = { 0x00130562, 0x000D00F3, 0x010C0001, 0x019005DC, 0x00000000 };

Struct_chterryegg_Anim D_80801280_chterryegg[8] = {
    { 0.0f, 0, 0 },
    { 0.0f, 0, 0 },
    { 0.0f, 0, 0 },
    { 0.0f, 0, 0 },
    { 5.5f, 0x1D4, 1 },
    { 5.5f, 0x1D4, 1 },
    { 0.96f, 0x1D5, 2 },
    { 0.0f, 0, 0 },
};

Struct_chterryegg_Anim D_808012C0_chterryegg[13] = {
    { 0.0f, 0, 0 },
    { 0.0f, 0, 0 },
    { 1.5f, 0x1F9, 2 },
    { 3.93f, 0x1FB, 1 },
    { 8.6f, 0x1FA, 1 },
    { 0.4f, 0x168, 1 },
    { 8.6f, 0x1FA, 1 },
    { 8.6f, 0x1FA, 1 },
    { 8.6f, 0x1FA, 1 },
    { 3.93f, 0x1FB, 1 },
    { 8.6f, 0x1FA, 1 },
    { 3.93f, 0x1FB, 1 },
    { 8.6f, 0x1FA, 1 },
};

ActorData D_80801328_chterryegg = {
    /*0x0*/ 0x312,
    /*0x2*/ 0x3AA,
    /*0x4*/ 0x702,
    /*0x6*/ 1,
    /*0x8*/ D_80801280_chterryegg,
    /*0xC*/ chterryegg_actor3AA_update,
    /*0x10*/ func_80105834,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0x3E8,
    /*0x1A*/ 0,
    /*0x1C*/ 0.8f,
    /*0x20*/ 0,
    /*0x22*/ 0x7BD,
    /*0x24*/ 0x4000,
    /*0x26*/ 0x808,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0x810,
    /*0x34*/ chterryegg_actor3AA_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8201,
    /*0x3E*/ 0x2402,
    /*0x40*/ chterryegg_actor3AA_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80801370_chterryegg = {
    /*0x0*/ 0x9E,
    /*0x2*/ 0x3D6,
    /*0x4*/ 0x703,
    /*0x6*/ 1,
    /*0x8*/ D_808012C0_chterryegg,
    /*0xC*/ chterryegg_actor3D6_update,
    /*0x10*/ chterryegg_updatePath,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x7D0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.4f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4004,
    /*0x26*/ 0x104,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0x4,
    /*0x32*/ 0,
    /*0x34*/ chterryegg_actor3D6_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x10,
    /*0x40*/ chterryegg_actor3D6_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_808013B8_chterryegg = {
    /*0x0*/ 0x9E,
    /*0x2*/ 0x3D7,
    /*0x4*/ 0x703,
    /*0x6*/ 11,
    /*0x8*/ D_808012C0_chterryegg,
    /*0xC*/ chterryegg_actor3D7_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x7D0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.4f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x5080,
    /*0x26*/ 0x2100,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8200,
    /*0x3E*/ 0x2412,
    /*0x40*/ chterryegg_actor3D7_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

u32 D_80801400_chterryegg[4] = { 0x001303FF, 0x000D0126, 0x01400016, 0x2EE00000 };
s32 D_80801410_chterryegg[5] = { 0x00130563, 0x000D00F3, 0x010C0001, 0x019005DC, 0x5A050000 };
u32 D_80801424_chterryegg[5] = { 0x00130563, 0x000D00F3, 0x010C0001, 0x019005DC, 0x00000000 };
u32 D_80801438_chterryegg[6] = { 0x3DCCCCCD, 0x3E19999A, 0x3E570A3D, 0x3F19999A, 0x3F75C28F, 0xBF800000 };
u32 D_80801450_chterryegg[3] = { 0x00130561, 0x00020018, 0x00000000 };

s32* chterryegg_getPathTable(void) {
    return D_80801260_chterryegg;
}
ActorData* chterryegg_actor3AA_getActorData()
{
    return &D_80801328_chterryegg;
}
ActorData* chterryegg_actor3D6_getActorData()
{
    return &D_80801370_chterryegg;
}
ActorData* chterryegg_actor3D7_getActorData()
{
    return &D_808013B8_chterryegg;
}
void chterryegg_actor3AA_init(Actor* arg0)
{
    if ((flag_getValue((arg0->unk74_7) + 0x143) != 0) || (chterryegg_isSelectedEgg(arg0) != 0))
    {
        actor_mark_delete(arg0);
        return;
    }
    _glsplinefind_getIndexFromActorId(0x357U, arg0->position);
    actor_updateMarkerTransform(arg0);
    chterryegg_setScale(arg0, 4.0f);
}

void chterryegg_actor3AA_update(Actor* arg0)
{
    s32 temp_v0;
    s32 temp_v0_2;

    switch (arg0->unk70_10)
    {
    case 1:
        temp_v0 = _marker_getCharacterOnTop(arg0->marker);
        if (temp_v0 != -1)
        {
            character_checkInterruptWithMarker(temp_v0, 0x53, arg0->marker);
        }
        break;
    case 3:
        if ((arg0->unk7C_12) && (timer_reachedZero(&arg0->unk58) != 0))
        {
            _subaddiepalette_startBlend(arg0, actor_getAdditionalMem(arg0, 1U), 0x7BE, 0x40200000);
            func_80102424(arg0, 4);
            arg0->unk58 = 2.5f;
        }
        break;
    case 4:
        if (timer_reachedZero(&arg0->unk58) != 0)
        {
            func_80102424(arg0, 5);
            _subaddieDll_entrypoint_4(arg0, 0U);
        }
        arg0->actorDataf[4] = ml_map_f(arg0->unk58, 0, 2.5f, 0.0f, 255.0f);
        break;
    case 5:
        temp_v0_2 = _marker_getCharacterOnTop(arg0->marker);
        if (temp_v0_2 != -1)
        {
            character_checkInterruptWithMarker(temp_v0_2, 0x53, arg0->marker);
        }
        break;
    case 6:
        chterryegg_playPackedSound(arg0);
        if (actor_isAnimAt(arg0, 0.3f) != 0)
        {
            _chexploder_queueAtPosition(arg0, arg0->position, 8U);
            func_80102424(arg0, 7);
        }
        break;
    }
    _subaddiepalette_updateBlend(arg0, actor_getAdditionalMem(arg0, 1U));
}

s32 chterryegg_actor3AA_eventHandler(Actor* arg0, s32 arg1, s32 arg2)
{
    Actor* temp_v0;
    f32 sp40[3];
    s32 temp_v1;
    Actor* temp_v0_2;

    switch (arg1)
    {
    case 0x18:
        ml_vec3f_copy(sp40, arg0->position);
        ml_translateAngleDist(sp40, arg0->rotation[1] - 40.0f, 150.0f);
        character_launchToPosition(character_getActiveIndex(), sp40);
        character_setControlStateWithPosition(character_getActiveIndex(), 2, arg0->position);
        func_80102424(arg0, 6);
        temp_v0 = actorList_getFromMarker(arg0->unk3C);
        func_80102424(temp_v0, 2);
        actor_setScale(temp_v0, chterryegg_getEggScale(temp_v0, 1));
        break;
    case 0xA0:
        temp_v1 = flag_getValue(FLAG_0E5_PROGRESS_TDL_TERRY_DEFEATED) == 0;
        if ((arg2 != 0) && (temp_v1 != 0))
        {
            if (flag_getAndSetValue(FLAG_039_UNK, 1) == 0)
            {
                _subaddiedialog_show(arg0->marker, 0x180BU, 0xEU, NULL, 0x57U);
            }
            else
            {
                _subaddiedialog_show(arg0->marker, 0x180CU, 0xFU, NULL, 0x57U);
            }
            func_80102424(arg0, 2);
        }
        return temp_v1;
    case 0x2E:
        func_80102424(arg0, 1);
        break;
    case 0x90:
        temp_v0 = actorList_getFromMarker(event_getPointerArg());
        _chexploder_setVelocityRange(temp_v0, 600.0f, 800.0f);
        _chexploder_setScaledCollisionRadius(temp_v0, 0xA);
        _chexploder_setAppendageVisibility(temp_v0, 1, 2);
        break;
    case 0x1F:
        actor_preDraw(arg0);
        modelRender_setAlpha(arg0->actorDataf[4], 0xFF);
        _subaddiepalette_apply(arg0, actor_getAdditionalMem(arg0, 1U), arg2);
        break;
    case 0x29:
        _subaddiepalette_setTimer(arg0, actor_getAdditionalMem(arg0, 1U));
        break;
    case 0x95:
        if (_glcutDll_isCutsceneActive(0x33U) != 0)
        {
            _subaddiepalette_setModelPalette(arg0, actor_getAdditionalMem(arg0, 1U), 0x7BD);
            func_80102424(arg0, 3);
            _subaddieDll_entrypoint_4(arg0, 1U);
            arg0->unk58 = 3.0f;
            arg0->actorDataf[4] = 255.0f;
        }
        else if (flag_getValue(FLAG_0E5_PROGRESS_TDL_TERRY_DEFEATED) != 0)
        {
            func_80102424(arg0, 5);
            _subaddiepalette_setModelPalette(arg0, actor_getAdditionalMem(arg0, 1U), 0x7BE);
            arg0->actorDataf[4] = 0.0f;
        }
        else
        {
            _subaddiepalette_setModelPalette(arg0, actor_getAdditionalMem(arg0, 1U), 0x7BD);
            arg0->actorDataf[4] = 255.0f;
        }
        _subaddiefind_linkNearestActor(arg0, 0x3D6, 0x64);
        break;
    default:
        return 0;
    }
    return 1;
}

void chterryegg_actor3D6_init(Actor* arg0)
{
    actor_setScale(arg0, chterryegg_getEggScale(arg0, NULL));
    func_801088A8(arg0, 0x10002000, 0, 0);
}

void chterryegg_actor3D6_update(Actor* arg0)
{
    s32 sp44;
    s32* sp40;
    f32 sp34[3];
    s32 playerIndex;

    sp44 = 1;
    switch (arg0->unk70_10)
    {
    case 1:
        sp44 = 0;
        arg0->unk64_16 = 0; arg0->unk74_20 = 0;

        if (flag_getValue(FLAG_0E5_PROGRESS_TDL_TERRY_DEFEATED) != 0)
        {
            chterryegg_updateSound(arg0);
        }
        break;
    case 2:
        arg0->unk74_20 = arg0->unk64_16 = 1;
        sp44 = 0;
        if (actor_isAnimStopped(arg0) != 0)
        {
            character_setControlState(character_getActiveIndex(), 0);
            if (chterryegg_getEggsRemaining() == 1)
            {
                _subaddiedialog_show(arg0->marker, 0x17FEU, 0xFU, arg0->position, 0U);
                flag_setMultipleValue(FLAG_361_UNK, (arg0->unk74_7) - 0x31, 3);
                func_80102424(arg0, 4);
                actor_enableCollision(arg0);
            }
            else
            {
                sp40 = actor_getAdditionalMem(arg0, 0U);
                flag_setValueTrue((arg0->unk74_7) + 0x143);
                taxi_setState((arg0->unk74_7) - 0x2B, 6);
                func_80102424(arg0, 5);
                _subaddiedialog_show(arg0->marker, 0x17E1U, 0x44U, arg0->position, 0U);
                _subaddieDll_entrypoint_4(arg0, 1U);
                if (*sp40 != -1)
                {
                    _capod_entrypoint_13(arg0->marker, NULL, D_80801268_chterryegg[arg0->unk74_7 - 0x32], 0x31U);
                    actor_startPath(arg0, *sp40, 200.0f, 1U);
                }
            }
        }
        break;
    case 3:
        chterryegg_updateLoopSound(arg0);
        break;
    case 4:
        chterryegg_playSound(arg0);
        break;
    case 5:
        actor_mark_delete(arg0);
        break;
    case 6:
        chterryegg_playSound(arg0);
        break;
    case 7:
        chterryegg_playSound(arg0);
        break;
    case 8:
        sp44 = 0;
        break;
    case 9:
        sp44 = 0;
        chterryegg_updateLoopSound(arg0);
        if (_subaddietaxi_updateTransition(arg0, (arg0->unk74_7) - 0x2B) != 0)
        {
            func_80102424(arg0, 0xB);
            flag_setValueTrue((arg0->unk74_7) + 0x143);
            event_sendToActorsOfType(0x36F, 0x31, (arg0->unk74_7) - 0x32);
        }
        break;
    case 10:
        chterryegg_playSound(arg0);
        if ((_subaddietaxi_updateFall(arg0, (arg0->unk74_7) - 0x2B) != 0) && (_subaddietaxi_loadLocation(arg0, (arg0->unk74_7) - 0x2B) != 0))
        {
            _subaddietaxi_entrypoint_14(arg0, (arg0->unk74_7) - 0x2B);
            func_80102424(arg0, 0xC);
        }
        sp44 = _subaddietaxi_entrypoint_12(arg0, (arg0->unk74_7) - 0x2B);
        break;
    case 11:
        ml_vec3f_clear(sp34);
        arg0->unk54 = func_80102D78(arg0, sp34);
        func_80102BF8(arg0, 0.1f, 4.0f, 80.0f);
        chterryegg_updateLoopSound(arg0);
        break;
    case 12:
        if (_subaddietaxi_updateFadeOut(arg0, (arg0->unk74_7) - 0x2B) != 0)
        {
            func_80102424(arg0, 6);
            actor_enableCollision(arg0);
        }
        break;
    }
    _subaddietaxi_saveLocation(arg0, (arg0->unk74_7) - 0x2B);
    if (sp44 != 0)
    {
        playerIndex = character_getActiveIndex();
        character_pushOutOfSphere(playerIndex, arg0->position, arg0->scale * 20.0f, arg0->scale * 20.0f);
    }
}

void chterryegg_updatePath(Actor* arg0)
{
    if ((arg0->unk70_10) == 5)
    {
        func_80105834(arg0);
        _subaddieaudioquick_playAtAnimTime(arg0, arg0->position, D_80801400_chterryegg, 0.25f);
        if (actor_isAtPathEnd(arg0) != 0)
        {
            _capod_entrypoint_14();
            actor_mark_delete(arg0);
        }
    }
}

s32 chterryegg_actor3D6_eventHandler(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case 0x3E:
        if (_subaddietaxi_isInteractionAllowed(arg0, (arg0->unk74_7) - 0x2B) != 0)
        {
            func_80102424(arg0, 8);
        }
        break;
    case 0x2E:
        chterryegg_updateEvent(arg0, ((s16*)(&arg2))[0], ((s16*)(&arg2))[1]);
        break;
    case 0x44:
        chterryegg_updateState(arg0, arg2);
        break;
    case 0x95:
        if (_glcutDll_isCutsceneActive(0x33U) != 0)
        {
            _subaddieDll_entrypoint_4(arg0, 1U);
        }
        if (_subaddietaxi_claimRouteAndSaveDestination(arg0, arg0->unk74_7 - 0x2B, &_chterryegg_getPathTable, 3) != 0)
        {
            chterryegg_setSpline(arg0);
            if (chterryegg_isSelectedEgg(arg0) != 0)
            {
                arg0->unk64_16 = 1;
                arg0->unk74_20 = arg0->unk64_16;
                func_80102424(arg0, 6);
            }
            else
            {
                actor_disableCollision(arg0);
                arg0->unk64_16 = 0;
                arg0->unk74_20 = arg0->unk64_16;
            }
        }
        else if (arg0->unk7A_5)
        {
            actor_mark_delete(arg0);
        }
        break;
    default:
        return 0;
    }
    return 1;
}

void chterryegg_updateEvent(Actor* arg0, s32 arg1, s32 arg2)
{
    if ((arg1 != 0x17E1) && (arg1 == 0x17FE))
    {
        func_80102424(arg0, 6);
    }
}

void chterryegg_setSpline(Actor* arg0)
{
    s32* sp1C;

    sp1C = actor_getAdditionalMem(arg0, 0U);
    *sp1C = _glsplinefind_getIndexFromActorId(0x357U, arg0->position);
}

void chterryegg_actor3D7_update(Actor* arg0)
{
    player_pushOutOfActorSphere();
    chterryegg_updateLoopSound(arg0);
}
s32 chterryegg_actor3D7_eventHandler(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0x95)
    {
        chterryegg_setScale(arg0, chterryegg_getEggScale(arg0, NULL));
        actor_setAnimTimer(arg0, rand_f());
        if (flag_getValue((arg0->unk74_7) + 0x143) == 0)
        {
            actor_mark_delete(arg0);
        }
        return 1;
    }
    return 0;
}

s32 chterryegg_setScale(Actor* arg0, f32 arg1)
{
    actor_setScale(arg0, arg1);
    return 1;
}

void chterryegg_spawnTaxi(s32 arg0, s32* arg1, u32 arg2, ActorMarker* arg3)
{
    if (flag_getValue(arg0 + 0x16E) == 0)
    {
        _chbaddiesetup_addCallbackWithSixArgs(&_subaddietaxi_spawn, arg0, arg1[0], arg1[1], arg1[2], arg2, arg3);
    }
}

void chterryegg_getNestPosition(s32 arg0, f32* arg1)
{
    Prop* temp_a1;
    s32 index;
    s32 temp_v0;

    temp_v0 = _gccubesearch_findPropsByActorId(0x3D7, &B_80801460_chterryegg, 4);
    for (index = 0; index < temp_v0; index++)
    {
        if ((arg0 + 0x2B) == (B_80801460_chterryegg[index]->unk6_7))
        {
            ml_vec3s_to_vec3f(arg1, B_80801460_chterryegg[index]->position);
            return;
        }
    }
}

s32 chterryegg_checkNestDestination(s32 arg0, s32 arg1, f32* arg2)
{
    if ((map_getCurrent() == MAP_113_TDL_TERRYS_NEST) && (gcbound_findAvailable(arg1) != -1))
    {
        chterryegg_getNestPosition(arg0, arg2);
        return 2;
    }
    func_800C05B8(0x17E0, 1, NULL, NULL, 0, 0, 0);
    return 1;
}

void chterryegg_updateState(Actor* arg0, s32 arg1)
{
    f32 sp2C[3];

    actor_callInitOnce(arg0);
    chterryegg_setScale(arg0, chterryegg_getEggScale(arg0, 0));
    switch (taxi_getState(arg1))
    {
    case 1:
        if ((flag_getValue((arg0->unk74_7) + 0x143) != 0) || (chterryegg_isSelectedEgg(arg0) != 0))
        {
            func_80102424(arg0, 6);
            actor_enableCollision(arg0);
            return;
        }
        chterryegg_setSpline(arg0);
        func_80102424(arg0, 1);
        actor_disableCollision(arg0);
        arg0->unk64_16 = 0;
        arg0->unk74_20 = arg0->unk64_16;
        return;
    case 3:
        _subaddietaxi_startFall(arg0, arg1, 0xA);
        return;
    case 4:
        chterryegg_getNestPosition(arg1, sp2C);
        actor_disableCollision(arg0);
        _subaddietaxi_startTransition(arg0, arg1, sp2C, 9);
        return;
    case 6:
        func_80102424(arg0, 0xB);
        actor_disableCollision(arg0);
        return;
    }
}

void chterryegg_updateSound(Actor* arg0)
{
    timer_reachedZero(&arg0->unk58);
    if (arg0->unk58 <= 0.0f)
    {
        _subaddieaudioquick_playSound(arg0, arg0->position, D_80801410_chterryegg);
        arg0->unk58 = rand_fBounded(1.5f, 2.5f);
    }
}

void chterryegg_playSound(Actor* arg0)
{
    _subaddieaudioquick_playAtAnimTime(arg0, arg0->position, D_80801424_chterryegg, 0.81f);
}

void chterryegg_updateLoopSound(Actor* arg0)
{
    _subaddieaudioquick_playAtAnimTimes(arg0, arg0->position, D_8080126C_chterryegg, D_80801438_chterryegg);
}

void chterryegg_playPackedSound(Actor* arg0)
{
    _subaddieaudioquick_playAtAnimTime(arg0, arg0->position, D_80801450_chterryegg, 0.0f);
}

s32 chterryegg_getEggsRemaining()
{
    s32 temp_v0;
    s32 var_v1;

    temp_v0 = flag_getMultipleValue(FLAG_175_UNK, 4);
    var_v1 = 0;
    if (temp_v0 & 1)
    {
        var_v1 = 1;
    }
    if (temp_v0 & 2)
    {
        var_v1 += 1;
    }
    if (temp_v0 & 4)
    {
        var_v1 += 1;
    }
    if (temp_v0 & 8)
    {
        var_v1 += 1;
    }
    return 4 - var_v1;
}

s32 chterryegg_isSelectedEgg(Actor* arg0)
{
    s32 temp_v0;

    temp_v0 = flag_getMultipleValue(FLAG_361_UNK, 3);
    if (temp_v0 == 0)
    {
        return 0;
    }
    return (arg0->unk74_7) == (temp_v0 + 0x31);
}

f32 chterryegg_getEggScale(Actor* arg0, s32 arg1)
{
    if (arg1 != NULL)
    {
        return chterryegg_getEggsRemaining() == 1 ? 4.0f : 2.0f;
    }

    return chterryegg_isSelectedEgg(arg0) != 0 ? 4.0f : 2.0f;
}