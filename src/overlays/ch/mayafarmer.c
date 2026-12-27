#include "ch/maya/farmer.h"

extern s32 D_80801210_chmayafarmer;
extern s32 D_80801220_chmayafarmer;
extern s32 D_80801230_chmayafarmer;
extern s32 D_8080123C_chmayafarmer;
extern f32 D_8080124C_chmayafarmer;
extern f32 D_8080125C_chmayafarmer;
extern f32 D_8080126C_chmayafarmer;
extern u32 D_808012E8_chmayafarmer;

void chmayafarmer_updateFlyMovement(Actor*, Actor*);
void chmayafarmer_updateFalling(Actor*);
void chmayafarmer_updateAudio(Actor*);


s32 _subaddieaudioloop_update(Actor*, f32*, u32, u32*);


void chmayafarmer_updateCamera(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 temp_t6;

    switch (arg0->unk6C_0)
    {
    case 0:
        _capod_entrypoint_2(arg0->marker, 8U, 0);
    case 1:
        _capod_entrypoint_8(1);
        arg0->unk6C_0 = 2;
        _gcdialogcamera_setScaledView(&D_8080124C_chmayafarmer, arg0->scale);
        _gcdialogcamera_setFocusPosition(arg0->position);
        _gcdialogcamera_setFocusRotation(arg0->rotation);
        _gcdialogcamera_updatePlayerCamera();
    case 2:
        _capod_entrypoint_7(arg1, arg2);
        return;
    }
}

void chmayafarmer_switchCamera(Actor* arg0, s32 arg1, s32 arg2, ActorMarker* arg3)
{

    switch (arg0->unk6C_0)
    {
        case 0:
            _capod_entrypoint_2(arg0->marker, 8U, arg2);
        case 2:
            arg0->unk6C_0 = 1;
        case 1:
            _capod_entrypoint_6(arg3, arg1, arg2);
            return;
    }
}

void chmayafarmer_stopCamera(Actor* arg0) 
{
    if (arg0->unk6C_0)
    {
        _capod_entrypoint_3(0U);
        arg0->unk6C_0 = 0;
    }
}

void chmayafarmer_startDialogue(Actor* arg0, s32 arg1, s32 arg2)
{
    arg2 = arg2 | 4;
    _subaddiedialog_show(arg0->marker, arg1, arg2, arg0->position, 0x2AU);
    arg0->unk74_30 = 1;
}

void chmayafarmer_setState(Actor* arg0, s32 arg1)
{
    func_80102424(arg0, arg1);
    if ((arg0->unk70_10) == 4)
    {
        soundEffect_play(0x10);
        chmayafarmer_startDialogue(arg0, 0xF07U, 0xB);
        arg0->unk58 = 0.0f;
    }
}

//Bovina Event Handler
s32 chmayafarmer_updateEvent(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 temp_a0;
    s32 var_s0;
    switch (arg1)
    {
    case EVENT_95_ACTOR_SPAWNED:
        _suexpression_initActorData(arg0, 1U, 0x2A);
        _suexpression_setGazeAngleLimits(actor_getAdditionalMem(arg0, 1U), 80.0f, 30.0f);
        func_80108B04(arg0, 0U);
        break;
    case 0x11:
        if ((arg0->unk70_10) == 1)
        {
            chmayafarmer_setState(arg0, 3);
        }
        break;
    case EVENT_2E_ACTOR_DIALOG_ENDED:
        arg0->unk74_30 = 0;
        if (((s16*)&arg2)[0] != 0xF06)
        {
            if (((s16*)&arg2)[0] == 0xF07)
            {
                func_800C01A8(0x64, 0);
                chmayafarmer_switchCamera(arg0, 4, 0x2010, arg0->marker);
                collectable_spawnItem(4U, TYPE_1_JIGGY, NULL, 1U, NULL);
            }
        }
        else
        {
            chmayafarmer_stopCamera(arg0);
        }
        break;

    case 0x2F:
        if ((((s16*)&arg2)[0] == 0xF06) && (func_800C07F4() == 0))
        {
            flag_setValueTrue(FLAG0_005_UNK);
        }
        break;
    case 0xB:
        switch (arg2)
        {
        case 0xF:
            chmayafarmer_updateCamera(arg0, 2, 1);
            return 4;
        case 0x4:
            chmayafarmer_stopCamera(arg0);
            return 4;
        }
        return 3;
    case 0x52:
        _gcdialogcamera_setScaledView(&D_8080125C_chmayafarmer, arg0->scale);
        break;
    case 0x40:
        arg0->unk74_7--;
        if ((s32)arg0->unk74_7 <= 0)
        {
            chmayafarmer_setState(arg0, 4);
        }
        break;
    case 0x3D:
        temp_a0 = func_800CBC3C(&D_8080126C_chmayafarmer);
        if ((s32)arg0->unk74_7 >= 9)
        {
            arg0->unk74_7 = 8;
        }

        for (var_s0 = 0; var_s0 < (s32)arg0->unk74_7; var_s0 += 1)
        {
            gcbound_getRandomPoint(temp_a0, &D_8080126C_chmayafarmer);
            func_80108528(PROP_2F8_FLY, &D_8080126C_chmayafarmer, (s32)rand_fBounded(0.0f, 360.0f), &arg0)->unk3C = arg0->marker;

        }
        break;
    default:
        return 0;

    }
    return 1;
}

void chmayafarmer_freeExpression(Actor* arg0) 
{
    _suexpression_free(arg0, 1);
}
//Bovina Update
void chmayafarmer_update(Actor* arg0)
{
    f32 sp34[3];
    f32* sp28;

    player_getCachedCoords(&sp34);
    if (!(arg0->unk64_19) && (sp34[1] < 2000.0f))
    {
        arg0->unk64_16 = 0;
        return;
    }
    arg0->unk64_16 = 1;
    _suexpression_update(actor_getAdditionalMem(arg0, 1U), arg0->marker, 0U);
    sp28 = arg0->position;
    _sudeflect_updateCylinderCollisions(arg0->position, 140.0f, 0.0f, 110.0f, 0xE);
    if (!(arg0->unk74_30) && (activePlayer_includedInTransformMask(ALLOW_BK) != 0) && (collectable_isSpawned(4, TYPE_1_JIGGY) == 0))
    {
        if ((_subaddiedialog_canStartAtYaw(sp28, (s32)arg0->rotation[1], 0x15EU, 0x46U, 6) != 0) && (flag_getAndSetValue(FLAG_04D_FTT_MT_Bovina, 1) == 0))
        {
            chmayafarmer_updateCamera(arg0, 2, 0);
            chmayafarmer_startDialogue(arg0, 0xF06, 0xB);
        }
        else if (_subaddiedialog_isPlayerPressingChoiceButton(sp28, (s32)arg0->rotation[1], 0x15EU, 0x46U, 6) != 0)
        {
            chmayafarmer_startDialogue(arg0, 0xF08, 0xB);
        }
    }
    switch (arg0->unk70_10)
    {
    case 1:
        if ((s32)arg0->unk74_7 <= 0)
        {
            chmayafarmer_setState(arg0, 4);
            return;
        }
        return;
    case 3:
        arg0->unk54 *= 0.9f;
        if ((actor_isAnimAt(arg0, 0.06f) != 0) || (actor_isAnimAt(arg0, 0.8f) != 0))
        {
            _subaddieaudioquick_playSound(arg0, sp28, &D_80801210_chmayafarmer);
        }
        if (actor_isAnimAt(arg0, 0.999f) != 0)
        {
            _suexpression_setGazeAngleLimits(actor_getAdditionalMem(arg0, 1U), 80.0f, 30.0f);
            if ((s32)arg0->unk74_7 <= 0)
            {
                chmayafarmer_setState(arg0, 4);
                return;
            }
            chmayafarmer_setState(arg0, 1);
            return;
        }
        break;
    case 4:
        arg0->unk58 += 1.0f;
        if (arg0->unk58 > 120.0f)
        {
            chmayafarmer_setState(arg0, 5);
        }
        if (actor_isAnimAt(arg0, 0.75f) != 0)
        {
            _subaddieaudioquick_playSound(arg0, sp28, &D_80801220_chmayafarmer);
            return;
        }
        break;
    case 5:
        if (actor_isAnimAt(arg0, 0.75f) != 0)
        {
            _subaddieaudioquick_playSound(arg0, sp28, &D_80801220_chmayafarmer);
        }
        break;
    }
}

void chmayafarmer_actor19B_init(Actor* arg0)
{
    arg0->scale = 0.375f;
    if (collectable_isSpawned(4, TYPE_1_JIGGY) != 0)
    {
        arg0->unk74_7 = 0;
        chmayafarmer_setState(arg0, 5);
    }
    if (_glcutDll_isSpecialCutsceneActive() != 0)
    {
        arg0->unk74_7 = 0;
        chmayafarmer_setState(arg0, 5);
        arg0->unk64_19 = 1;
    }
}

//Bovina
extern ActorData D_80801278_chmayafarmer;
ActorData* chmayafarmer_actor19B_getActorData()
{
    return &D_80801278_chmayafarmer;
}

//Fly Event Handler
s32 chmayafarmer_actor2F8_eventHandler(Actor* arg0, enum actor_event_e arg1, s32 arg2)
{
    f32 sp2C[3];
    switch (arg1)
    {
        case 0x40:
            actorMarker_getPosition(arg2, sp2C);
            ml_getHorizontalOffsetByYaw(&arg0->actorData[4], ml_getYawBetween(sp2C, arg0->position), 25.0f);
            _subaddieaudioquick_playSound(arg0, arg0->position, &D_80801230_chmayafarmer);
            func_80102424(arg0, 3);
            actor_disableCollision(arg0);
            event_sendToActorByMarker(arg0->unk3C, arg1, arg2);
            break;
        default:
            return 0;
    }
    return 1;
}

//Fly Update
void chmayafarmer_updateFly(Actor* arg0)
{
    Actor* sp44;
    f32 sp38[3];
    f32 sp2C[3];

    player_getCachedCoords(&sp38);
    if (sp38[1] < 2000.0f)
    {
        switch (arg0->unk70_10)
        {
        case 0x1:
        case 0x2:
            chmayafarmer_updateAudio(arg0);
            break;
        }
        arg0->unk64_16 = 0;
        return;
    }
    arg0->unk64_16 = 1;
    sp44 = actorList_getFromMarker(arg0->unk3C);
    if (position_isWithinRangeOf(arg0->position, 500.0f, sp44->position) != 0)
    {
        event_sendToActorByMarker(arg0->unk3C, 0x11, 0);
    }
    switch (arg0->unk70_10)
    {
    case 1:
    case 2:
        if (flag_getAndSetValue(FLAG0_005_UNK, 0) != 0)
        {
            chmayafarmer_switchCamera(sp44, 0xF, 0x418, arg0->marker);
        }
        chmayafarmer_updateFlyMovement(arg0, sp44);
        ml_vec3f_add(arg0->position, &arg0->actorDataf[4]);
        chmayafarmer_updateAudio(arg0);
        break;
    case 3:
        if (arg0->unk58 < arg0->position[1])
        {
            chmayafarmer_updateFalling(arg0);
            chmayafarmer_updateAudio(arg0);
        }
        else
        {
            (f32)arg0->actorData[5] = 0;
            ml_vec3f_add(arg0->position, &arg0->actorDataf[4]);
            _subaddieaudioquick_playSound(arg0, arg0->position, &D_8080123C_chmayafarmer);
            func_80102424(arg0, 4);
        }
        break;
    case 4:
        if (actor_isAnimAt(arg0, 0.75f) != 0)
        {
            _subaddiefade_startFadeOut(arg0);
        }
        break;
    }
    ml_vec3f_copy(sp2C, arg0->position);
    sp2C[1] = 2608.0f;
    _chbadshad_updateShadow(arg0, sp2C, arg0->scale * 1.4f);
}

void chmayafarmer_actor2F8_init(Actor* arg0)
{
    UNKfunc_800CC63C* sp24;

    sp24 = func_800CC63C(arg0->unk70_25 - 1, arg0->unk70_4 - 1);
    ml_vec3f_copy(arg0->position, sp24->unk0);
    ml_translateAngleDist(arg0->position, rand_fBounded(0.0f, 360.0f), rand_fBounded(sp24->unkC * 0.3f, sp24->unkC));
    arg0->unk58 = 2605.0f;
    arg0->scale = 0.5f;
}

s32 chmayafarmer_findNextPathPoint(Actor* arg0)
{
    f32 sp24[3];
    s32 temp_v0_2;

    ml_getOffsetFromPitchYaw(sp24, arg0->rotation[0], arg0->rotation[1], 200.0f);
    ml_vec3f_add(sp24, arg0->position);
    if (sp24[1] < (arg0->unk58 + 250.0f))
    {
        return 0;
    }
    temp_v0_2 = gcbound_findPointInRegion(sp24, arg0->unk70_25 - 1, arg0->unk70_4 - 1);
    if (temp_v0_2 != -1)
    {
        arg0->unk70_4 = temp_v0_2 + 1;
        return 1;
    }
    return 0;
}

void chmayafarmer_setPathTarget(Actor* arg0) {
    ml_vec3f_copy(arg0->actorData, func_800CC63C(arg0->unk70_25 - 1, arg0->unk70_4 - 1)->unk0);
}

void chmayafarmer_updateFlyMovement(Actor* arg0, Actor* arg1)
{
    switch (arg0->unk70_10)
    {
    case 1:
        if ((arg0->actorDataf)[3] < 8.0f)
        {
            (arg0->actorDataf)[3] += 1.0f;
        }
        if (chmayafarmer_findNextPathPoint(arg0) == 0) {
            chmayafarmer_setPathTarget(arg0);
            func_80102424(arg0, 2);
        }
        if (rand_f() < 0.05f) {
            arg0->unk50 = rand_fBounded(-25.0f, 25.0f);
        }
        if (rand_f() < 0.05f) {
            arg0->unk54 += rand_fBounded(-90.0f, 90.0f);
        }
        break;
    case 2:
        if (chmayafarmer_findNextPathPoint(arg0) != 0) {
            func_80102424(arg0, 1);
        }
        if ((arg0->actorDataf)[3] > 6.0f) {
            (arg0->actorDataf)[3] -= 2.0f;
        }
        arg0->unk54 = ml_getYawBetween(arg0->position, arg0->actorDataf);
        arg0->unk50 = -ml_getPitchBetween(arg0->position, arg0->actorDataf);
        break;
    }
    if (actor_isNearIdealYaw(arg0, 16.0f) == 0) {
        if (arg0->rotation[1] < arg0->unk54) {
            if (arg0->rotation[2] < 15.0f)
            {
                arg0->rotation[2] += 1.0f;
            }
        }
        else
        {
            if (arg0->rotation[2] > -15.0f) {
                arg0->rotation[2] -= 1.0f;
            }
        }
    }
    else
    {
        arg0->rotation[2] = arg0->rotation[2] * 0.75f;
    }
    if ((arg1->unk6C_0) == 1)
    {
        (arg0->actorDataf)[3] = 2.0f;
        arg0->rotation[1] += arg0->rotation[2] * 0.02f;
        arg0->rotation[0] = 0.0f;
    }
    else
    {
        if (actor_isNearIdealPitch(arg0, 2.0f) == 0)
        {
            actor_turnToIdealPitch(arg0, 2.0f);
        }
        arg0->rotation[1] += arg0->rotation[2] * 0.2f;
    }
    ml_rotateOffsetPitchYaw(&arg0->actorDataf[4], arg0->rotation[0], arg0->rotation[1], 0.0f, 0.0f, (arg0->actorDataf)[3]);
}

void chmayafarmer_updateFalling(Actor* arg0)
{
    if (actor_isWithinRegion(arg0, arg0->position) == 0)
    {
        (arg0->actorDataf)[4] = 0;
        (arg0->actorDataf)[6] = 0;
    }
    ml_vec3f_add(arg0->position, &arg0->actorData[4]);
    (arg0->actorDataf)[5] -= 5.0f;
    if (arg0->position[1] < arg0->unk58)
    {
        arg0->position[1] = arg0->unk58;
    }
    if (actor_isNearIdealYaw(arg0, 6.0f) == 0) {
        actor_turnToIdealYaw(arg0, 4.0f);
    }
}

void chmayafarmer_updateAudio(Actor* arg0) {
    _subaddieaudioloop_update(arg0, arg0->position, 1U, &D_808012E8_chmayafarmer);
}

//Fly
extern ActorData D_808012FC_chmayafarmer;
ActorData* chmayafarmer_actor2F8_getActorData()
{
    return &D_808012FC_chmayafarmer;
}
