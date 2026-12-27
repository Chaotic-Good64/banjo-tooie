#include "ch/molehill.h"

extern s32 D_80800AC0_chmolehill;
extern s32 D_80800ACC_chmolehill;
extern s32 D_80800ADC_chmolehill;
extern s32 D_80800B5C_chmolehill[];
extern s32 _chmolehill_spawnMole;

s32 chmolehill_isPlayerAligned(Actor* arg0)
{

    if (player_isCachedWithinRange(arg0->position, 0x87U) != 0)
    {
        return 0;
    }

    if (mlAbsF(ml_balancedNormalizeAngle_diff_f(func_8010CD28(arg0), arg0->rotation[1] + 15.0f)) > 5.0f)
    {
        return 0;
    }
    return 1;
}

void chmolehill_setDroneTarget(Actor* arg0)
{
    f32 sp34[3];
    f32 sp28[3];
    f32 temp_f0;
    f32 var_f2;

    if (arg0->unk64_20)
    {
        player_getCachedCoords(sp28);
        temp_f0 = ml_getYawBetween(arg0->position, sp28);
        var_f2 = ml_balancedNormalizeAngle_f(ml_balancedNormalizeAngle_diff_f(temp_f0, arg0->rotation[1] + 15.0f));
        if (var_f2 < -15.0f)
        {
            var_f2 = -15.0f;
        }
        if (var_f2 > 15.0f)
        {
            var_f2 = 15.0f;
        }
        temp_f0 -= var_f2;
        ml_vec3f_copy(sp34, arg0->position);
        ml_translateAngleDist(sp34, temp_f0, 150.0f);
        activePlayer_setDroneTargetPosition(sp34);
    }
}

void chmolehill_update(Actor* arg0)
{
    s32 sp3C;
    s32 pad;

    sp3C = 0;
    arg0->unk64_19 = 0;
    switch (arg0->unk79_4)
    {
    case 0:
    case 2:
    case 5:
    case 6:
        break;
    case 7:
        chmolehill_setState(arg0, 0);
        chmolehill_setLinkedMoleState(arg0, 0xD);
        break;
    case 1:
        chmolehill_setDroneTarget(arg0);
        if ((arg0->unk3C != NULL) && (chmolehill_isPlayerAligned(arg0) != 0))
        {
            activePlayer_resetDrone();
            chmolehill_setState(arg0, 0);
            chmolehill_setLinkedMoleState(arg0, 2);
        }
        break;
    case 3:
        chmolehill_setDroneTarget(arg0);
        if ((arg0->unk3C != NULL) && (chmolehill_isPlayerAligned(arg0) != 0))
        {
            activePlayer_resetDrone();
            chmolehill_setState(arg0, 0);
            chmolehill_setLinkedMoleState(arg0, 7);
        }
        break;
    case 4:
        chmolehill_setState(arg0, 0);
        chmolehill_setLinkedMoleState(arg0, 8);
        break;
    }
    switch (arg0->unk70_10)
    {
        case 0xA:
        {
            arg0->unk64_19 = 1;
            break;
        }
        case 9:
        {
            arg0->unk64_19 = 1;
            break;
        }
        default:
        case 2:
        case 7:
            break;
    }
    if ((arg0->unk8C != 0) && (anctrl_getPlaybackType(actor_getAnimCtrl(arg0)) != 3))
    {
        switch (actor_getAnimIndex(arg0))
        {
        case 0x229:
            if (actor_isAnimAt(arg0, 0.288f) != 0)
            {
                _subaddieaudioquick_playSound(arg0, arg0->position, &D_80800AC0_chmolehill);
            }
            else if ((actor_isAnimAt(arg0, 0.69f) != 0) || (actor_isAnimAt(arg0, 0.76f) != 0))
            {
                sp3C = 1;
            }
            break;
        case 0x22A:
            if (actor_isAnimAt(arg0, 0.16f) != 0)
            {
                _subaddieaudioquick_playSound(arg0, arg0->position, &D_80800AC0_chmolehill);
            }
            else if ((actor_isAnimAt(arg0, 0.86f) != 0) || (actor_isAnimAt(arg0, 0.98f) != 0))
            {
                sp3C = 1;
            }
            break;
        case 0x22B:
            if (actor_isAnimAt(arg0, 0.2f) != 0)
            {
                _subaddieaudioquick_playSound(arg0, arg0->position, &D_80800ACC_chmolehill);
            }
            break;
        case 0x22C:
            if (actor_isAnimAt(arg0, 0.48f) != 0)
            {
                _subaddieaudioquick_playSound(arg0, arg0->position, &D_80800AC0_chmolehill);
            }
            else if ((actor_isAnimAt(arg0, 0.7136f) != 0) || (actor_isAnimAt(arg0, 0.9336f) != 0))
            {
                sp3C = 1;
            }
            break;
        case 0x22E:
        {
            s32 sp24[5] = (D_80800B5C_chmolehill);
            if (actor_isAnimAt(arg0, 0.04f) != 0)
            {
                _subaddieaudioquick_playSound(arg0, arg0->position, &D_80800AC0_chmolehill);
            }
            else if (actor_findReachedAnimTime(arg0, &sp24) != 0)
            {
                sp3C = 1;
            }
            break;
        }
        }
    }
    if (sp3C != 0)
    {
        _subaddieaudioquick_playSound(arg0, arg0->position, &D_80800ADC_chmolehill);
    }
}

void chmolehill_spawnMole(ActorMarker* arg0)
{
    Actor* sp24;
    Actor* temp_v0;
    s32 pad;

    sp24 = actorList_getFromMarker(arg0);
    if (arg0) {}
    temp_v0 = actor_spawnChild(0x18F, &sp24);
    sp24->unk3C = temp_v0->marker;
    temp_v0->unk3C = sp24->marker;
    actor_copySpawnSettings(temp_v0, sp24);
    _chmoley_setState(temp_v0, sp24->unk70_10);
}

void chmolehill_startCamera(Actor* arg0)
{
    f32 sp3C[3];
    f32 sp30[3];
    f32 temp_f0;
    f32 var_f2;

    if (chmolehill_isPlayerAligned(arg0) == 0)
    {
        player_getCachedCoords(sp30);
        temp_f0 = ml_getYawBetween(arg0->position, sp30);
        var_f2 = ml_balancedNormalizeAngle_f(ml_balancedNormalizeAngle_diff_f(temp_f0, arg0->rotation[1] + 15.0f));
        var_f2 = var_f2;
        if (var_f2 < -15.0f)
        {
            var_f2 = -15.0f;
        }
        if (var_f2 > 15.0f)
        {
            var_f2 = 15.0f;
        }
        temp_f0 -= var_f2;
        ml_vec3f_copy(sp3C, arg0->position);
        ml_translateAngleDist(sp3C, temp_f0, 150.0f);
        activePlayer_resetDrone();
        func_8008F8D8(1);
        func_8008F938(1);
        activePlayer_setDroneCallback(func_8010D5DC, arg0->marker);
        activePlayer_droneToPositionAtSpeed(sp3C, 300.0f);
        arg0->unk64_20 = 1;
    }
}

void chmolehill_setState(Actor* arg0, s32 arg1)
{
    ActorMarker* temp_a0;

    arg0->unk79_4 = arg1;
    switch (arg0->unk79_4)
    {
    case 1:
    case 3:
        _chbaddiesetup_addCallbackWithArg(&_chmolehill_spawnMole, arg0->marker);
        chmolehill_startCamera(arg0);
        break;
    case 7:
        arg0->unk70_10 = 13;
        _chbaddiesetup_addCallbackWithArg(&_chmolehill_spawnMole, arg0->marker);
        break;
    }
    if (arg0->unk3C != NULL)
    {
        _chmoley_setHoleType(actorList_getFromMarker(arg0->unk3C), arg1);
    }
}

void chmolehill_setLinkedMoleState(Actor* arg0, s32 arg1)
{
    if (arg1 != arg0->unk70_10)
    {
        func_80102424(arg0, arg1);
        if (arg0->unk70_10 == 1)
        {
            if (arg0->unk3C != NULL)
            {
                actorMarker_mark_delete(arg0->unk3C);
                arg0->unk3C = NULL;
            }
        }
        if (arg0->unk3C != NULL)
        {
            _chmoley_setState(actorList_getFromMarker(arg0->unk3C), arg1);
        }
    }
}

s32 chmolehill_isInteractableState(Actor* arg0)
{
    switch (arg0->unk70_10)
    {
    case 0:
    case 1:
    case 3:
    case 11:
        return 0;
    case 7:
    case 8:
    case 9:
        return 0;
    case 2:
    case 4:
    case 5:
    case 6:
    case 10:
        return 1;
    default:
        return 0;
    }
}
typedef struct {
    s32 unk0;
}MoleHillMem;
void chmolehill_setMoleMarker(Actor* arg0, s32 arg1)
{
    ((MoleHillMem*)actor_getAdditionalMem(arg0, 0U))->unk0 = arg1;
}

s32 chmolehill_getMoleMarker(Actor* arg0)
{
    return ((MoleHillMem*)actor_getAdditionalMem(arg0, 0U))->unk0;
}

void chmolehill_updateGlow(Actor* arg0)
{
    u8 sp27;

    sp27 = asset_getModelVariant(arg0->marker->unk14);
    if (arg0->unk74_30)
    {
        arg0->actorDataf[4] += 15.0f * time_getDelta();
        if (arg0->actorDataf[4] >= 8.49f)
        {
            arg0->actorDataf[4] = 8.49f;
            arg0->unk74_30 = 0;
        }
    }
    else
    {
        arg0->actorDataf[4] -= (15.0f * time_getDelta());
        if (arg0->actorDataf[4] <= 0.0f)
        {
            arg0->actorDataf[4] = 0.0f;
            arg0->unk74_30 = 1;
        }
    }
    if (sp27 != 0)
    {
        modelRender_setTextureOffset(sp27, 0, arg0->actorDataf[4]);
        modelRender_setTextureOffset(sp27, 1, arg0->actorDataf[4]);
    }
}
s32 chmolehill_eventHandler(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 var_a1;

    switch (arg1)
    {
    case 0x32:
        chmolehill_startCamera(arg0);
        break;
    case EVENT_1F_ACTOR_ONSCREEN:
        actor_preDraw(arg0);
        chmolehill_updateGlow(arg0);
        if ((arg0->unk74_29) || (_glcutDll_isSpecialCutsceneActive() != 0))
        {
            var_a1 = 2;
        }
        else
        {
            var_a1 = 1;
        }
        modelRender_setAppendageVisibility(3, var_a1);
        break;
    default:
        return 0;
    }
    return 1;

}

extern ActorData D_80800B70_chmolehill;
ActorData* chmolehill_getActorData()
{
    return &D_80800B70_chmolehill;
}
