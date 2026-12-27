#include "ch/heggy.h"

extern s32 D_80801E08_chheggy;
extern s32 D_80801E38_chheggy;
extern s32 D_80801E60_chheggy;
extern f32 D_80801E8C_chheggy;
extern ActorData D_80801E9C_chheggy;
extern s32 D_80801EE4_chheggy[14];
extern s32 D_80801F1C_chheggy[15];
extern ActorData D_80801F58_chheggy;

typedef struct Unk80100094 {
    Vec3f unk0[1]; // unknown size, could be up to 5
    u8 padC[0x3C - 0xC];
    Vec3f unk3C;
    s32 unk48[7]; // unknown size
    f32 unk64[3];
    f32 unk70[3];
} Unk80100094;

void chheggy_updateAction(Actor*, s32);

void chheggy_startDrone(Actor* arg0, Unk80100094* arg1, s32 arg2)
{
    activePlayer_resetDrone();
    func_8008F8D8(1);
    activePlayer_setDroneCallback(&func_8010D5DC, arg0->marker);
    func_8008F938(1);
    activePlayer_droneToPositionAtSpeed(arg1->unk0[arg2].f, 500.0f);
}

s32 chheggy_getAcquiredEggCount(void) 
{
    return
        (flag_getValue(FLAG_3E3_SNS_EGG_ACQUIRED_BLUE) != 0 ? 1 : 0) +
        (flag_getValue(FLAG_3E5_SNS_EGG_ACQUIRED_PINK) != 0 ? 1 : 0);
}

s32 chheggy_updatePath(Actor* arg0)
{
    f32 sp24;

    sp24 = arg0->rotation[1];
    actor_setPathSpeed(arg0, func_800F3780(actor_getAnimTimer(arg0), &D_80801E08_chheggy, 6) * 500.0f);
    func_80105834(arg0);
    arg0->unk54 = arg0->rotation[1];
    arg0->rotation[1] = sp24;
    actor_turnToIdealYawWithEase(arg0, 0.1f, 0.1f, 6.0f);
    return actor_isAtPathEnd(arg0);
}

void chheggy_updateAnimationEffects(Actor* arg0)
{
    f32 sp6C[3];
    s32 sp68;
    s32 sp64;
    s32 sp60;
    s32 sp5C;
    s32 sp58;
    s32 sp54;
    f32 sp48[3];
    f32 sp3C[3];

    sp68 = 0;
    sp64 = 0;
    sp60 = 0;
    sp5C = 0;
    switch (actor_getAnimIndex(arg0))
    {                              /* irregular */
    case 0x4A5:
        sp5C = actor_isAnimAt(arg0, 0.0f) != 0 || actor_isAnimAt(arg0, 0.8f) != 0;
        sp60 = actor_isAnimAt(arg0, 0.35f);
        sp64 = actor_isAnimAt(arg0, 0.45f) != 0 || actor_isAnimAt(arg0, 0.5f) != 0 || actor_isAnimAt(arg0, 0.56f) != 0;
        break;
    case 0x4A7:
        sp64 = actor_isAnimAt(arg0, 0.4f) != 0 || actor_isAnimAt(arg0, 0.9f) != 0;
        if (actor_isAnimAt(arg0, 0.0f) != 0)
        {
            _subaddieskeleton_getBonePosition(arg0, 0x2F, sp6C);
            sp68 = 1;
        }
        else if (actor_isAnimAt(arg0, 0.5f) != 0)
        {
            _subaddieskeleton_getBonePosition(arg0, 0x2C, sp6C);
            sp68 = 1;
        }
        break;
    case 0x4A6:
        sp5C = actor_isAnimAt(arg0, 0.07f);
        sp60 = actor_isAnimAt(arg0, 0.88f);
        sp64 = actor_isAnimAt(arg0, 0.46f) != 0 || actor_isAnimAt(arg0, 0.54f) != 0 || actor_isAnimAt(arg0, 0.6f) != 0;
        if (actor_isAnimAt(arg0, 0.035f) != 0)
        {
            ml_vec3f_copy(sp6C, arg0->position);
            sp68 = 1;
        }
        else if (actor_isAnimAt(arg0, 0.92f) != 0)
        {
            ml_vec3f_copy(sp6C, arg0->position);
            sp68 = 1;
        }
        break;
    }
    if (sp68 != 0)
    {
        sp58 = func_800B53A4(2);
        sp54 = func_800B53A4(3);
        ml_getOffsetFromPitchYaw(sp48, 10.0f, arg0->rotation[1] - 180.0f, 50.0f);
        ml_getOffsetFromPitchYaw(sp3C, 25.0f, arg0->rotation[1] - 180.0f, 150.0f);
        particleEmitter_setVelocityRange(sp58, (s16)sp48[0], (s16)sp48[1], (s16)sp48[2], sp3C[0], sp3C[1], sp3C[2]);
        particleEmitter_setVelocityRange(sp54, (s16)sp48[0], (s16)sp48[1], (s16)sp48[2], sp3C[0], sp3C[1], sp3C[2]);
        ml_vec3f_apply_scale(sp48, -0.5f);
        ml_vec3f_apply_scale(sp3C, -0.5f);
        particleEmitter_setAccelerationRange(sp58, (s16)sp48[0], -0xC8, (s16)sp48[2], sp3C[0], -0x190, sp3C[2]);
        particleEmitter_setAccelerationRange(sp54, (s16)sp48[0], -0xC8, (s16)sp48[2], sp3C[0], -0x190, sp3C[2]);
        func_800BABB8(sp58, sp6C, NULL, 1.0f, &D_80801E38_chheggy);
        particleEmitter_emitN(sp58, 2);
        func_800BABB8(sp54, sp6C, NULL, 1.0f, &D_80801E60_chheggy);
        particleEmitter_emitN(sp54, 3);
        sfxsource_playPackedAtPosition(0xA62FA404, arg0->position, 0x0FA00064);
    }
    if (func_800C0638() == 0)
    {
        if (sp64 != 0)
        {
            sfxsource_playPackedAtPosition(((rand_f() < 0.5f) ? 0x674 : 0x675) + 0x7FEBB800, arg0->position, 0x0FA00064);
        }
        if (sp60 != 0)
        {
            sfxsource_playPackedAtPosition(0x7FEBBE76, arg0->position, 0x0FA00064);
        }
        if (sp5C != 0)
        {
            sfxsource_playPackedAtPosition(0x7FEBBE77, arg0->position, 0x0FA00064);
        }
    }
}

void chheggy_startCamera(Actor* arg0, ActorMarker* arg1, s32 arg2, s32 arg3)
{

    switch (arg0->actorData[4])
    {
    case 0:
        _capod_entrypoint_2(arg0->marker, 0x28U, 0);
    case 1:
        arg0->actorData[4] = 2;
    case 3:
        arg0->actorData[4] = 2;
    case 2:
        _capod_entrypoint_6(arg1, arg2, arg3);
        return;
    }
}

void chheggy_startFixedCamera(Actor* arg0, ActorMarker* arg1, s32 arg2, s32 arg3)
{
    switch (arg0->actorData[4])
    {
        case 0:
            _capod_entrypoint_2(arg0->marker, 0x28U, 0);
        case 1:
        case 2:
            arg0->actorData[4] = 3;
        case 3:
            _capod_entrypoint_20(arg1, arg2, arg3);
            return;
    }
}

void chheggy_startDialogueCamera(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg0->actorData[4])
    {
    case 0:
        _capod_entrypoint_2(arg0->marker, 0x28U, 0);
    case 2:
    case 3:
        arg0->actorData[4] = 1;
        _capod_entrypoint_8(1);
        arg1 = 2;
        arg2 = 1;
        _gcdialogcamera_updateActorFocus(arg0->marker);
        _gcdialogcamera_updatePlayerCamera();
    case 1:
        _capod_entrypoint_7(arg1, arg2);
        return;
    }
}

void chheggy_stopCamera(Actor* arg0)
{
    if ((arg0->actorData[4] != 0) && (flag_getValue(FLAG2_64B_UNK) != 0))
    {
        _capod_entrypoint_3(0);
        arg0->actorData[4] = 0;
    }
}

void chheggy_initPositions(Actor* arg0)
{
    Prop* banjoPathProps[10];
    s32 pad[2];
    s32 var_s0;
    s32 temp_s1_2;
    Unk80100094* temp_s5;
    s32 numFound;
    f32 sp3C;

    temp_s5 = actor_getAdditionalMem(arg0, 0);
    numFound = _gccubesearch_findPropsByActorId(0x299, banjoPathProps, 6);
    for (var_s0 = 0; var_s0 < numFound; var_s0++)
    {
        _nodeprop_getPosition(
            banjoPathProps[var_s0],
            &temp_s5->unk0[_gspropctrl_getPosition(banjoPathProps[var_s0])-50]
        );
    }
    numFound = _gccubesearch_findPropsByActorId(0x511, banjoPathProps, 5);
    for (var_s0 = 0; var_s0 < numFound; var_s0++)
    {
        temp_s1_2 = _gspropctrl_getPosition(banjoPathProps[var_s0]) - 0x32;
        _nodeprop_getPosition(banjoPathProps[var_s0], &sp3C);
        temp_s5->unk48[temp_s1_2] = _glsplinefind_getIndexAtPosition(&sp3C);
    }
    ml_vec3f_copy(&temp_s5->unk3C, arg0->position);
}

void chheggy_update(Actor* arg0)
{
    void* sp54;
    Unk80100094* sp50;
    Actor* sp4C;
    Unk80100094* sp48;
    f32 sp44;
    Unk80100094* sp40;
    f32 sp3C;
    u32 var_a1;

    switch (arg0->unk70_10)
    {
    case 7:
        if (timer_reachedZero_dupe(&arg0->unk58) != 0)
        {
            chheggy_updateAction(arg0, 8);
        }
        break;

    case 8:
        sp54 = actor_getAdditionalMem(arg0, 1U);
        sp50 = actor_getAdditionalMem(arg0, 0U);
        sp4C = _subaddiefind_findActorByPropId(arg0->actorData[7], 0);
        if (sp4C != NULL)
        {
            if (arg0->unk3C != NULL)
            {
                actorList_getFromMarker(arg0->unk3C)->rotation[1] = sp4C->rotation[1];
            }
        }
        if (_subaddieitem_updateInteraction(arg0, sp50->unk0[arg0->actorData[7] == 0x515 ? 3 : 4].f, sp54) != 0)
        {
            if (arg0->actorData[7] == 0x515)
            {
                flag_setValueFalse(FLAG_3E3_SNS_EGG_ACQUIRED_BLUE);
                arg0->unk64_20 = 1;
                if (flag_getValue(FLAG_3E5_SNS_EGG_ACQUIRED_PINK) != 0)
                {
                    chheggy_updateAction(arg0, 6);
                }
                else
                {
                    chheggy_updateAction(arg0, 9);
                }
            }
            else
            {
                flag_setValueFalse(FLAG_3E5_SNS_EGG_ACQUIRED_PINK);
                arg0->unk64_19 = 1;
                chheggy_updateAction(arg0, 9);
            }
        }
        break;
    case 10:
        if (timer_reachedZero_dupe(&arg0->unk58) != 0)
        {
            chheggy_updateAction(arg0, 0xB);
        }
        break;
    case 12:

        if (chheggy_updatePath(arg0) != 0)
        {
            chheggy_updateAction(arg0, 0xD);
        }
        break;
    case 13:
        sp48 = actor_getAdditionalMem(arg0, 0U);
        sp44 = actor_getAnimTimer(arg0);
        if (sp44 < 0.035f)
        {
            sp44 = 0.0f;
        }
        else if (sp44 <= 0.16f)
        {
            sp44 = ml_map_f(actor_getAnimTimer(arg0), 0.035f, 0.16f, 0.0f, 1.0f);
        }
        else
        {
            sp44 = 1.0f;
            chheggy_updateAction(arg0, 0xE);
        }
        ml_vec3f_interpolate(arg0->position, (u8*)sp48 + 0x64, (u8*)sp48 + 0x70, sp44);
        break;
    case 14:
        if (actor_isAnimAt(arg0, 0.84f) != 0)
        {
            chheggy_updateAction(arg0, 0xF);
        }
        break;
    case 15:
        sp40 = actor_getAdditionalMem(arg0, 0U);
        if (actor_getAnimTimer(arg0) <= 0.92f)
        {
            sp3C = ml_map_f(actor_getAnimTimer(arg0), 0.84f, 0.92f, 0.0f, 1.0f);
        }
        else
        {
            sp3C = 1.0f;
            chheggy_updateAction(arg0, 0x10);
        }
        ml_vec3f_interpolate(arg0->position, (u8*)sp40 + 0x64, (u8*)sp40 + 0x70, sp3C);
        inventory_decrementValue(0x52);
        break;
    case 16:
        if (timer_reachedZero_dupe(&arg0->unk58) != 0)
        {
            chheggy_updateAction(arg0, 0x11);
        }
        actor_turnToIdealYawWithEase(arg0, 0.2f, 0.1f, 8.0f);
        break;
    case 18:
        if (chheggy_updatePath(arg0) != 0)
        {
            chheggy_updateAction(arg0, 0x13);
        }
        break;
    case 19:
        _sudeflect_updateCylinderCollisions(arg0->position, actor_getModelHeight(arg0), 0.0f, actor_getModelRadius(arg0) * 0.8f, 0xE);
        if (_subaddiedialog_isPlayerPressingChoiceButton(arg0->position, (s32)arg0->rotation[1], 0x258U, 0x3CU, 0) != 0)
        {
            if ((flag_getValue(FLAG_3E4_SNS_EGG_HATCHED_BLUE) == 0) && (flag_getValue(FLAG_3E6_SNS_EGG_HATCHED_PINK) == 0))
            {
                var_a1 = 0x1546;
            }
            else if ((flag_getValue(FLAG_3E4_SNS_EGG_HATCHED_BLUE) != 0) && (flag_getValue(FLAG_3E6_SNS_EGG_HATCHED_PINK) != 0))
            {

                if (flag_getValue(FLAG_3E7_SNS_EGG_HATCHED_YELLOW) != 0)
                {
                    var_a1 = 0x1549;
                }
                else
                {
                    var_a1 = 0x1548;
                }
            }
            else
            {
                var_a1 = 0x1547;
            }
            _subaddiedialog_show(arg0->marker, var_a1, 0xEU, arg0->position, 0xCBU);
        }
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 9:
    case 11:
    case 17:
    case 20:
        break;
    }
    chheggy_updateAnimationEffects(arg0);
    if (((flag_getValue(FLAG_3E4_SNS_EGG_HATCHED_BLUE) == 0) || (flag_getValue(FLAG_3E6_SNS_EGG_HATCHED_PINK) == 0)) && (_glcutDll_isSpecialCutsceneActive() == 0))
    {
        inventory_showValue(0x52);
    }
}


void chheggy_updateAction(Actor* arg0, s32 arg1)
{
    Unk80100094* sp34;
    ActorMarker** temp_v0;

    s32 sp2C;
    s32 var_a2;
    s32 var_a2_2;
    s32 var_a2_3;
    s32 var_a2_4;

    sp34 = actor_getAdditionalMem(arg0, 0U);
    if (arg0->unk70_10 == 8)
    {
        temp_v0 = _subaddiefind_findActorByPropId(arg0->actorData[7], 0);
        if (temp_v0 != NULL)
        {
            actorMarker_mark_delete(*temp_v0);
        }
        actorList_getFromMarker(arg0->unk3C)->unk64_16 = 1;
    }
    switch (arg1)
    {
    case 1:
        chheggy_startDrone(arg0, actor_getAdditionalMem(arg0, 0U), 0);
        flag_setValueTrue(FLAG_3E8_FTT_IoH_HEGGY);
        chheggy_startFixedCamera(arg0, arg0->marker, 8, 0x40);
        break;
    case 3:
        _subaddiedialog_show(arg0->marker, 0x153CU, 0xEU, arg0->position, 0xCBU);
        break;
    case 4:
        if ((flag_getValue(FLAG_3E4_SNS_EGG_HATCHED_BLUE) != 0) || (flag_getValue(FLAG_3E6_SNS_EGG_HATCHED_PINK) != 0))
        {
            _subaddiedialog_show(arg0->marker, 0x153EU, 0xEU, arg0->position, 0xCBU);
        }
        else
        {
            _subaddiedialog_show(arg0->marker, 0x153DU, 0xEU, arg0->position, 0xCBU);
        }
        break;
    case 5:
        _subaddiedialog_show(arg0->marker, 0x153FU, 0xEU, arg0->position, 0xCBU);
        break;
    case 6:
        if (flag_getValue(FLAG_3E3_SNS_EGG_ACQUIRED_BLUE) != 0)
        {
            arg0->actorData[7] = 0x515;
        }
        else
        {
            arg0->actorData[7] = 0x516;
        }
        chheggy_startDrone(arg0, sp34, arg0->actorData[7] == 0x515 ? 1 : 2);
        chheggy_startFixedCamera(arg0, arg0->marker, flag_getValue(FLAG_3E3_SNS_EGG_ACQUIRED_BLUE) != 0 ? 3 : 1, 0x40);
        break;
    case 7:
        activePlayer_setControlStateAtPosition(2, sp34->unk0[arg0->actorData[7] == 0x515 ? 3 : 4].f);
        arg0->unk58 = 0.5f;
        break;
    case 8:
        sp2C = actor_getOrAllocAdditionalMem(arg0, 1, 0x14);
        func_80090708(0);
        _subaddieitem_init(sp2C, arg0->actorData[7], 0x3E8, 2);
        _subaddieitem_lockControls(sp2C);
        func_80108B04(arg0, 0U);
        break;
    case 9:
        chheggy_startDrone(arg0, actor_getAdditionalMem(arg0, 0U), 0);
        break;
    case 10:
        activePlayer_setControlStateAtPosition(2, sp34->unk0[arg0->actorData[7] == 0x515 ? 1 : 2].f);
        arg0->unk58 = 0.5f;
        break;
    case 11:
        func_80090708(0);
        _subaddiedialog_show(arg0->marker, 0x1540U, 0xEU, arg0->position, 0xCBU);
        break;
    case 12:
        character_setControlState(character_getActiveIndex(), 2);
        if (arg0->unk64_20)
        {
            if (flag_getValue(FLAG_3E4_SNS_EGG_HATCHED_BLUE) != 0)
            {
                arg0->unk3C = sp34->unk48[6];
                actor_startPath(arg0, sp34->unk48[4], 500.0f, 1U);
                arg0->unk64_20 = 0;
                chheggy_startFixedCamera(arg0, arg0->marker, 2, 0x11);
            }
            else
            {
                arg0->unk3C = sp34->unk48[5];
                actor_startPath(arg0, sp34->unk48[0], 500.0f, 1U);
                chheggy_startFixedCamera(arg0, arg0->marker, 3, 0x11);
            }
        }
        else if (arg0->unk64_19)
        {
            arg0->unk3C = sp34->unk48[6];
            actor_startPath(arg0, sp34->unk48[2], 500.0f, 1U);
            chheggy_startFixedCamera(arg0, arg0->marker, 2, 0x11);
        }
        func_80105BAC(arg0);
        break;
    case 13:
        actor_removePathState(arg0);
        arg0->unk58 = 1.0f;
        ml_vec3f_copy(sp34->unk64, arg0->position);
        ml_vec3f_copy(sp34->unk70, actorList_getFromMarker(arg0->unk3C)->position);
        if (arg0->unk64_20)
        {
            chheggy_startCamera(arg0, arg0->marker, 4, 0x30);
        }
        else
        {
            chheggy_startCamera(arg0, arg0->marker, 6, 0x30);
        }
        break;
    case 15:
        event_sendToActorByMarker(arg0->unk3C, 0x18, 0);
        arg0->unk58 = 1.0f;
        ml_vec3f_copy(sp34->unk64, arg0->position);
        if (arg0->unk64_20)
        {
            spline_getPointAtProgress(spline_get(sp34->unk48[1]), 0.0f, sp34->unk70);
        }
        else if (arg0->unk64_19)
        {
            spline_getPointAtProgress(spline_get(sp34->unk48[3]), 0.0f, sp34->unk70);
        }
        break;
    case 16:
        arg0->unk58 = 2.0f;
        arg0->unk54 = player_getCharacterYawFromActor(arg0, character_getActiveIndex());
        break;
    case 17:
        character_setControlState(character_getActiveIndex(), 0);
        if (arg0->unk64_20)
        {
            flag_setValueTrue(FLAG_3E4_SNS_EGG_HATCHED_BLUE);
            cheat_setTypeable(0xC);
            _subaddiedialog_show(arg0->marker, 0x1541U, 0xEU, arg0->position, 0xCBU);
        }
        else
        {
            flag_setValueTrue(FLAG_3E6_SNS_EGG_HATCHED_PINK);
            ability_setValueAndNotify(0x32, 1);
            _subaddiedialog_show(arg0->marker, 0x1542U, 0xEU, arg0->position, 0xCBU);
        }
        break;
    case 18:
        if (arg0->unk64_20)
        {
            arg0->unk64_20 = 0;
            actor_startPath(arg0, sp34->unk48[1], 500.0f, 1U);
            chheggy_startFixedCamera(arg0, arg0->marker, 3, 0x11);
        }
        else if (arg0->unk64_19)
        {
            arg0->unk64_19 = 0;
            actor_startPath(arg0, sp34->unk48[3], 500.0f, 1U);
            chheggy_startFixedCamera(arg0, arg0->marker, 1, 0x11);
        }
        func_80105BAC(arg0);
        break;
    case 19:
        chheggy_stopCamera(arg0);
        break;
    }
    func_80102424(arg0, arg1);
}

s32 chheggy_updateEvent(Actor* arg0, s32 arg1, s32 arg2)
{
    Unk80100094* temp_v1;
    Actor* temp_v0_2;
    s32 temp_a0;
    u32 temp_a1;

    switch (arg1)
    {
    case EVENT_95_ACTOR_SPAWNED:
        if (_glcutDll_isSpecialCutsceneActive() != 0)
        {
            chheggy_updateAction(arg0, 0x14);
            return 1;
        }
        if (flag_getValue(FLAG_3E8_FTT_IoH_HEGGY) != 0)
        {
            if ((flag_getValue(FLAG_3E3_SNS_EGG_ACQUIRED_BLUE) != 0) || (flag_getValue(FLAG_3E5_SNS_EGG_ACQUIRED_PINK) != 0))
            {
                chheggy_updateAction(arg0, 1);
                return 1;
            }
            chheggy_updateAction(arg0, 0x13);
            return 1;
        }
        chheggy_updateAction(arg0, 1);
        return 1;
    case 0x32:
        switch (arg0->unk70_10)
        {
        case 1:
            chheggy_startDialogueCamera(arg0, 2, 0);
            _subaddiedialog_show(arg0->marker, flag_getValue(FLAG_3E8_FTT_IoH_HEGGY) != 0 ? 0x153B : 0x153A, 0xEU, arg0->position, 0xCBU);
            return 1;
        case 6:
            chheggy_updateAction(arg0, 7);
            return 1;
        case 9:
            chheggy_updateAction(arg0, 0xA);
        default:
            return 1;
        }
        break;
    case EVENT_2E_ACTOR_DIALOG_ENDED:
        switch (((s16*)&arg2)[0])
        {
        case 0x153A:
        case 0x153B:
            switch (chheggy_getAcquiredEggCount())
            {
            case 0:
                chheggy_updateAction(arg0, 3);
                return 1;
            case 1:
                chheggy_updateAction(arg0, 4);
                return 1;
            case 2:
                chheggy_updateAction(arg0, 5);
            default:
                return 1;
            }
            break;
        case 0x153D:
        case 0x153E:
        case 0x153F:
            chheggy_updateAction(arg0, 6);
            return 1;
        case 0x1540:
            chheggy_updateAction(arg0, 0xC);
            return 1;
        case 0x1541:
            chheggy_updateAction(arg0, arg0->unk64_19 ? 0xC : 0x12);
            cheat_setTypeable(0xC);
            return 1;
        case 0x1542:
            chheggy_updateAction(arg0, 0x12);
            ability_setValueAndNotify(0x32, 1);
            return 1;
        case 0x1543:
            flag_setValueTrue(GFLAG_C0B_JINJO_IN_MULTIPLAYER);
            return 1;
        case 0x153C:
            chheggy_updateAction(arg0, 0x13);
        default:
            return 1;
        }
        break;
    case 0x3D:
        temp_v1 = actor_getAdditionalMem(arg0, 0U);
        temp_v0_2 = func_80108528(0x517, &temp_v1->unk0[arg0->actorData[7] == 0x515 ? 3 : 4], 0, &arg0);
        arg0->unk3C = temp_v0_2->marker;
        temp_v0_2->unk64_16 = 0;
        if (arg0->actorData[7] == 0x515)
        {
            temp_v1->unk48[5] = (ActorMarker*)temp_v0_2->marker;
            func_80103140(temp_v0_2, 0x975, arg0->marker->unk16);
            func_80102424(temp_v0_2, 1);
            return 1;
        }
        temp_v1->unk48[6] = (ActorMarker*)temp_v0_2->marker;
        func_80103140(temp_v0_2, 0x974, arg0->marker->unk16);
        func_80102424(temp_v0_2, 1);
        return 1;
    case 0x18:
        if (arg2 != 0)
        {
            _subaddiedialog_show(arg0->marker, 0x1543U, 0xEU, arg0->position, 0xCBU);
        }
        return 1;
    case 0x52:
        _gcdialogcamera_setFocusPosition(arg0->position);
        _gcdialogcamera_setScaledView(&D_80801E8C_chheggy, arg0->scale);
        return 3;
    case 0x57:
        temp_a0 = arg2 & 0xFFFF;
        temp_a1 = (arg2 & 0xFFFF0000) >> 0x10;
        if (_gcdialogcamera_isDialogStateDifferent(temp_a0, temp_a1) != 0)
        {
            chheggy_startDialogueCamera(arg0, temp_a0, (s32)temp_a1);
            return 2;
        }
        return 1;
    default:
        return 0;
    }
}

ActorData* chheggy_actor514_getActorData(void)
{
    return &D_80801E9C_chheggy;
}

void chheggy_actor52A_update(Actor* arg0)
{
    if (_subaddieDll_offsetBoundsIfNotTargeted(arg0, 0xB) != 0)
    {
        func_80108B04(arg0, 1);
    }
}

s32 chheggy_handleEvent(Actor* arg0, s32 arg1, s32 arg2)
{
    Actor* sp34;

    switch (arg1)
    {                                 /* irregular */
    default:
        if (arg1 == 0x40)
        {
            func_80103110(arg0, 1U);
            _subaddieDll_isPlayerTargetingActor(arg0, arg2);
            func_80101FDC(arg0, 2U);
            return 1;
        }
        break;
    case 0x3D:
        flag_setValueTrue(FLAG_581_PHYSICAL_IoH_HeggySplitUpCoverBroken);
        _chskeletonexplode_spawnAtActorPosition(arg0, arg0->position);
        actor_disableCollision(arg0);
        actor_disableMarkerCollision(arg0);
        return 1;
    case 0xF:
        sp34 = actorList_getFromMarker(event_getPointerArg());
        sfxsource_playPackedAtPosition(0x59919413, arg0->position, 0x04B000FA);
        particleEmitter_spawnFromCommands(arg0->position, arg0->position, 1.0f, 6, &D_80801EE4_chheggy);
        particleEmitter_spawnFromCommands(arg0->position, arg0->position, 1.0f, 3, &D_80801F1C_chheggy);
        _chskeletonexplode_setAppendageCount(sp34, 1, 0);
        _chskeletonexplode_setAppendageCount(sp34, 2, 1);
        actorMarker_mark_delete(arg0->marker);
        return 1;
    case EVENT_1F_ACTOR_ONSCREEN:
        actor_preDraw(arg0);
        modelRender_setAppendageVisibility(1, 1);
        modelRender_setAppendageVisibility(2, 0);
        return 1;
    }
    return 0;
}

ActorData* chheggy_actor52A_getActorData(void) 
{
    return &D_80801F58_chheggy;
}
