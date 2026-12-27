#include "su/mole.h"
#include "gameflags.h"

#define MOLE_DATA(arg0) ((MoleActorData*)(arg0->actorData))

extern s32 _sumole_spawnMoleHill;
s32 sumole_updateDialog(Actor* arg0, s16 arg1, s32 arg2, s32 arg3);
ActorMarker* sumole_findNearestActorMarker(Actor* arg0);

void sumole_setPlayerControlState(Actor* arg0, s32 arg1);
void sumole_setHillState(Actor* arg0);
void sumole_setHillStateThree(Actor* arg0);
void sumole_setHillStateTwo(Actor* arg0);

f32 D_80802510_sumole[4] = { 200.0f, 200.0f, 200.0f, 0.0f };
f32 D_80802520_sumole[4] = { 120.0f, 90.0f, 100.0f, 80.0f };
f32 D_80802530_sumole[4] = { 80.0f, 90.0f, 100.0f, 0.0f };
s32 D_80802540_sumole[3] = { 66, 30, 37 };
s32 D_8080254C_sumole[4] = { 13, 33, 7, 15 };
s32 D_8080255C_sumole[4] = { 457, 458, 459, 460 };

s32 D_8080256C_sumole[18] = {
    0xD8D, 4, 66, 0xD8E, 4, 66, 0xD9C, 5,
    30, 0xD9D, 5, 30, 0xD68, 6, 37, 0xD67,
    6, 37,
};

s32 D_808025B4_sumole[9] = {
    0xDAB, 0, 0xDB1, 1, 0xDAD, 2, 0xDAF, 3,
    0,
};

s32 D_808025D8_sumole[1] = { 0 };

s32 sumole_getMovePrice(Actor* arg0, MoveData* arg1)
{
    return arg1[(s32)arg0->unk54].price;
}

void sumole_init(Actor* arg0, s32 arg1)
{
    Prop* temp_v0;

    temp_v0 = _nodeprop_findByActorIdAndPosition_f32(0x387U, arg0->position);
    if (temp_v0 == NULL)
    {
        ml_vec3f_copy(MOLE_DATA(arg0)->unk0, arg0->position);
        ml_translateAngleDist(MOLE_DATA(arg0)->unk0, arg0->rotation[1] - 90.0f, 200.0f);
    }
    else
    {
        _nodeprop_getPosition(temp_v0, MOLE_DATA(arg0)->unk0);
    }
    if ((arg0->unk3C == NULL) && !(arg0->unk64_20))
    {
        _chbaddiesetup_addCallbackWithTwoArgs(&_sumole_spawnMoleHill, arg0->marker, arg1);
        arg0->unk64_20 = 1;
    }
    _subaddieDll_entrypoint_4(arg0, 1U);
}

s32 sumole_isPlayerNear(Actor* arg0, s32 arg1, u32 arg2, s32 arg3)
{
    //Control who can talk to jamjars at all
    if (activePlayer_includedInTransformMask(ALLOW_BK | ALLOW_BANJO | ALLOW_KAZOOIE | ALLOW_MUMBO | ALLOW_FIRSTPERSON) == 0)
    {
        return 0;
    }
    if ((arg2 != 0) && (player_isCachedWithinRange(arg0->position, 0x177U) != 0) && ((arg3 == -1) || (ability_getValue(arg3) == 0)))
    {
        hud_setItemValue(0xD0U, collectable_getCollected(TYPE_6_NOTE), 0U);
        hud_setItemValue(0xEAU, arg2, 0U);
    }
    if (_subaddiedialog_isPlayerPressingButton(arg0->position, 0xFA, 0) != 0)
    {
        if (arg1 != -1)
        {
            arg0->unk70_10 = arg1;
        }
        arg0->unk6C_0 = 0;
        return 1;
    }
    return 0;
}

void sumole_setConversationCamera(Actor* arg0, s32 arg1)
{
    f32 sp2C[3];

    ml_vec3f_copy(sp2C, arg0->position);
    ml_translateAngleDist(sp2C, arg0->rotation[1] + 15.0f, 150.0f);
    switch (arg1)
    {
    case 1:
        _gcdialogcamera_setScaledView(D_80802510_sumole, arg0->scale);
        break;
    case 2:
    case 3:
        _gcdialogcamera_setScaledView(D_80802520_sumole, arg0->scale);
        break;
    case 0:
        _gcdialogcamera_setScaledView(D_80802530_sumole, arg0->scale);
        break;
    }
    _capod_entrypoint_10(0U, arg0->position);
    _capod_entrypoint_11(0U, arg0->rotation);
    _capod_entrypoint_12(1);
    _gcdialogcamera_updatePlayerCamera();
    _capod_entrypoint_10(1U, sp2C);
}

void sumole_startConversationCamera(Actor* arg0, s32 arg1, s32 arg2, s32 arg3)
{
    switch (arg0->unk7A_9)
    {
    case 0:
        _capod_entrypoint_2(arg0->marker, 4U, 0x800);
    case 1:
        _capod_entrypoint_8(1);
        arg0->unk7A_9 = 2;
    case 2:
        sumole_setConversationCamera(arg0, arg3);
        _capod_entrypoint_7(arg1, arg2);
        return;
    }
}

void sumole_setConversationCameraMode(Actor* arg0, s32 arg1, s32 arg2, s32 arg3)
{
    u32 temp_t8;

    switch (arg0->unk7A_9)
    {
    case 0:
        _capod_entrypoint_2(arg0->marker, 4, 0x800);
    case 2:
        arg0->unk7A_9 = 1;
    case 1:
        _capod_entrypoint_6(arg3, arg1, arg2);
        return;
    }
}

void sumole_stopConversationCamera(Actor* arg0)
{
    if (arg0->unk7A_9 != 0)
    {
        _capod_entrypoint_3(0U);
        arg0->unk7A_9 = 0;
    }
}

void sumole_setState(Actor *actor, s32 state) {
    s32 health;

    switch (actor->unk70_10) {
        case 1:
            if (state != 0xC) {
                comusic_updateModeFade(1);
            }
            break;
        case 7:
        case 0x16:
            flag_setValueTrue(FLAG3_9F1_UNK);
            sumole_startConversationCamera(actor, 2, 1, 2);
            break;
        case 3:
            sumole_startConversationCamera(actor, 2, 0, 2);
            break;
        case 8:
            sumole_setPlayerControlState(actor, 3);
            break;
    }
    actor->unk70_10 = state;
    switch (actor->unk70_10) {
        case 0xD:
            _chmolehill_setState(actorList_getFromMarker(actor->unk3C), 7);
            break;
        case 3:
            sumole_startConversationCamera(actor, 2, 1, 3);
            sumole_setHillState(actor);
            sumole_setPlayerControlState(actor, 3);
            break;
        case 0xE:
            sumole_startConversationCamera(actor, 2, 1, 0);
            sumole_setHillStateThree(actor);
            sumole_setPlayerControlState(actor, 3);
            break;
        case 7:
            if (!(s32)actor->unk58) {
                break;
            }
            break;
        case 0xB:
            sumole_startConversationCamera(actor, 2, 1, 1);
            sumole_setHillStateTwo(actor);
            break;
        case 0x11:
            if (activePlayer_getMaxHealth() > activePlayer_getCurrentHealth()) {
                if (flag_getAndSetValue(FLAG_422_FTT_JAMJARS_HEALTH_REFILL, TRUE)) {
                    sumole_setState(actor, 0x14);
                }
            } else if (_chmolehill_isInteractableState(actorList_getFromMarker(actor->unk3C))) {
                sumole_setState(actor, 9);
            } else {
                func_800C0850();
                sumole_setState(actor, 0x12);
            }
            break;
        case 0x14:
            health = activePlayer_getCurrentHealth();
            if (health >= activePlayer_getMaxHealth()) {
                if (_chmolehill_isInteractableState(actorList_getFromMarker(actor->unk3C))) {
                    sumole_setState(actor, 9);
                } else {
                    func_800C0850();
                    sumole_setState(actor, 0x12);
                }
            } else {
                actor->actorDataf[6] = 0.2f;
            }
            break;
        case 1:
            comusic_updateModeFade(0);
            flag_setValueFalse(FLAG3_9F1_UNK);
            sumole_stopConversationCamera(actor);
            sumole_setPlayerControlState(actor, 0);
            actor->unk54 = (s32)actor->unk74_7;
            break;
    }
}

typedef union {
    s32 i;
    struct { s16 s_0; s16 s_1; };
} Arg2;

s32 sumole_eventHandler(Actor* arg0, s32 arg1, Arg2 arg2, MoveData* arg3)
{
    s32 a1;
    Actor* temp_v0;
    Actor* sp24;
    s32 i;

    switch (arg1)
    {
    case EVENT_95_ACTOR_SPAWNED:
        if (_glcutDll_isSpecialCutsceneActive() != 0)
        {
            sumole_setState(arg0, 0xC);
        }
        break;
    case 0x21:
        event_setPointerArg(arg3);
        break;
    case 0x3D:
        switch (arg2.i)
        {
        case 4:
        case 5:
        case 6:
            temp_v0 = func_80108528(0xB7, MOLE_DATA(arg0)->unk0, (s32)arg0->rotation[1], &arg0);
            temp_v0->unk6C_0 = arg2.i - 4;
            sumole_setConversationCameraMode(arg0, D_80802540_sumole[arg2.i - 4], 0x6000, 0);
            break;
        case 0:
        case 1:
        case 2:
        case 3:
            sumole_setConversationCameraMode(arg0, D_8080254C_sumole[arg2.i], 0x6000, 0);
            _chappearfx_spawnForActor(_chbounce_spawnItemBundle(0x1D, MOLE_DATA(arg0)->unk0, D_8080255C_sumole[arg2.i]), 0x2A, 0, 1.0f);
            break;
        }
        break;
    case EVENT_2E_ACTOR_DIALOG_ENDED:
        a1 = arg2.s_0;
        if (a1 == 0xD6C)
        {
            sumole_updateLesson(arg0, 0xD6C);
            if (arg2.s_1 == 1)
            {
                sumole_setState(arg0, 7);
            }
            else
            {
                sumole_setState(arg0, 6);
            }
        }
        else
        {
            sumole_updateLesson(arg0, a1);
        }
        break;
    case 0x2F:
        sp24 = actorList_getFromMarker(arg0->unk3C);
        switch (arg2.s_1)
        {
        case 1:
            sp24 = sp24;
            if (_chmolehill_isInteractableState(sp24) != 0)
            {
                _chmolehill_setState(sp24, 5);
            }
            break;
        case 2:
            sp24 = sp24;
            if (_chmolehill_isInteractableState(sp24) != 0)
            {
                _chmolehill_setState(sp24, 6);
            }
            break;
        case 4:
            if (arg3[(s32)arg0->unk54].titleToShow > 0)
            {
                _chintrotext_queueText(0x18BB, arg3[(s32)arg0->unk54].titleToShow - 1, 0, 1);
            }
            break;
        case 5:
            for (i = 0; i < 27; i += 3) {
                if (D_8080256C_sumole[i + 0] == arg3[(s32)arg0->unk54].MoveTutorialDialog)
                {
                    func_80108B04(arg0, D_8080256C_sumole[i + 1]);
                }
            }
            break;
        }
        break;
    case 0xAC:
        if (arg3[(s32)arg0->unk54].unkF != 0)
        {
            return _ncpoddialog_setCameraNode(event_getPointerArg(), arg3[(s32)arg0->unk54].unkF);
        }
        return 3;
    case 0xB:
        switch (arg2.i)
        {
        case 30:
        case 37:
        case 0x42:
            sumole_startConversationCamera(arg0, 2, 1, 2);
            return 4;
        case 7:
        case 13:
        case 15:
        case 33:
            sumole_startConversationCamera(arg0, 2, 1, 2);
            if (ability_getValue(0x18) != 0)
            {
                sumole_setState(arg0, 0x11);
                return 4;
            }
            arg0->unk54 = 4.0f;
            sumole_setState(arg0, 7);
        default:
            return 4;
        }
        break;
    case 0x30:
        return sumole_getMovePrice(arg0, arg3);
    default:
        return 0;
    }
    return 1;
}

void sumole_update(Actor* arg0, MoveData* arg1)
{
    Actor* temp_v0;
    f32 temp_a1;
    s32 pad;
    s32 pad2;
    s32 var_v1;

    if (arg0->unk3C != NULL)
    {
        if (!(arg0->unk7A_8))
        {
            _subaddieDll_entrypoint_4(arg0, 0U);
            arg0->unk7A_8 = 1;
        }
        if (arg1[(s32)arg0->unk54].AbilityToLearn != -1)
        {
            var_v1 = arg1[(s32)arg0->unk54].AbilityToLearn == 0x18;
            if (var_v1 == 0)
            {
                var_v1 = ability_getValue(arg1[(s32)arg0->unk54].AbilityToLearn) != 0;
            }
            if (var_v1 != arg0->unk74_29)
            {
                temp_v0 = actorList_getFromMarker(arg0->unk3C);
                temp_v0->unk74_29 = var_v1;
                arg0->unk74_29 = var_v1;
            }
        }
        switch (arg0->unk70_10)
        {
            case 1:
                if (sumole_isPlayerNear(arg0, -1, sumole_getMovePrice(arg0, arg1), (s32)arg1[(s32)arg0->unk54].AbilityToLearn) != 0)
                {
                    if (sumole_updateTransformationState(arg0, arg1[(s32)arg0->unk54].charactersAllowed, -1, -1) != 0)
                    {
                        if (flag_getValue(FLAG_40C_FTT_JAMJARS) == 0)
                        {
                            sumole_setState(arg0, 3);
                            return;
                        }
                        if ((arg1[(s32)arg0->unk54].AbilityToLearn != -1) && (ability_getValue((s32)arg1[(s32)arg0->unk54].AbilityToLearn) == 0))
                        {
                            var_v1 = sumole_getMovePrice(arg0, arg1);
                            if (var_v1 > collectable_getCollected(TYPE_6_NOTE))
                            {
                                sumole_setState(arg0, 0xE);
                                arg0->unk6C_0 = 0xF;
                                return;
                            }
                            sumole_setHillState(arg0);
                            sumole_setState(arg0, 3);
                            return;
                        }
                        sumole_setState(arg0, 0xE);
                        arg0->unk6C_0 = 0xA;
                        return;
                    }
                    sumole_setState(arg0, 0xE);
                    if (activePlayer_includedInTransformMask(ALLOW_BK | ALLOW_KAZOOIE | ALLOW_BANJO) != 0)
                    {
                        if ((arg1[(s32)arg0->unk54].AbilityToLearn != -1) && (ability_getValue(arg1[(s32)arg0->unk54].AbilityToLearn) == 0))
                        {
                            arg0->unk6C_0 = 2;
                            return;
                        }
                        arg0->unk6C_0 = 0xA;
                        return;
                    }
                    arg0->unk6C_0 = 2;
                    return;
                }
                break;
            case 2:
                sumole_startLessonDialog(arg0, (s32)arg1[(s32)arg0->unk54].charactersAllowed, -1);
                return;
            case 4:
                sumole_updateDialog(arg0, (s16)arg1[(s32)arg0->unk54].CannotAffordDialog, -1, 0);
                return;
            case 7:
                sumole_updateDialog(arg0, (s16)arg1[(s32)arg0->unk54].MoveTutorialDialog, -1, 1);
                return;
            case 8:
                if (arg0->unk79_4 != 4)
                {
                    sumole_setPlayerControlState(arg0, 4);
                }
                sumole_pushPlayerIntoRange(arg0, 250.0f);
                if (sumole_updateAbilityState(arg0, (s32)(s8)arg1[(s32)arg0->unk54].unk11, -1) != 0)
                {
                    sumole_setState(arg0, 0x11);
                    return;
                }
                break;
            case 10:
                sumole_updateDialog(arg0, (s16)arg1[(s32)arg0->unk54].AlreadyLearnedDialog, -1, 0);
                return;
            case 11:
                if (sumole_isHillInStateOne(arg0) != 0)
                {
                    sumole_setState(arg0, 1);
                    return;
                }
                break;
            case 3:
                if (sumole_isLinkedActorReady(arg0, -1) != 0)
                {
                    if (flag_getAndSetValue(FLAG_40C_FTT_JAMJARS, 1) == 0)
                    {
                        sumole_setState(arg0, 0x10);
                        return;
                    }
                    if (flag_getAndSetValue(FLAG_424_FTT_JAMJARS_FIRST_LESSON_INTRO, 1) == 0)
                    {
                        sumole_setState(arg0, 0x13);
                        return;
                    }
                    sumole_setState(arg0, 7);
                    return;
                }
                break;
            case 16:
                sumole_updateDialog(arg0, 0xDB6, -1, 0);
                return;
            case 19:
                sumole_updateDialog(arg0, 0xDBE, -1, 0);
                return;
            case 5:
                sumole_updateDialog(arg0, 0xD6C, -1, 0);
                return;
            case 6:
                sumole_updateDialog(arg0, 0xD6D, -1, 0);
                return;
            case 14:
                if (sumole_entrypoint_10(arg0, -1) != 0) {
                    sumole_setState(arg0, arg0->unk6C_0);
                    return;
                }
                break;
            case 15:
                sumole_updateDialog(arg0, arg1[(s32)arg0->unk54].CannotAffordDialog, -1, 0);
                return;
            case 9:
                sumole_updateDialog(arg0, 0xD6E, -1, 0);
                return;
            case 18:
                sumole_setHillStateFour(arg0);
                sumole_setState(arg0, 0x15);
                return;
            case 21:
                if (sumole_isHillInState(arg0) != 0) {
                    sumole_setState(arg0, 1);
                    return;
                }
                break;
            case 17:
                activePlayer_setHealthHudVisible(1U);
                sumole_updateDialog(arg0, 0xDB7, -1, 0);
                return;
            case 20:
                var_v1 = activePlayer_getCurrentHealth();
                if (var_v1 >= activePlayer_getMaxHealth())
                {
                    if (_chmolehill_isInteractableState(actorList_getFromMarker(arg0->unk3C)) != 0)
                    {
                        sumole_setState(arg0, 9);
                        return;
                    }
                    sumole_setState(arg0, 0x12);
                    return;
                }
                MOLE_DATA(arg0)->unk18 -= time_getDelta();
                if (MOLE_DATA(arg0)->unk18 <= 0.0f)
                {
                    temp_a1 = ml_map_f((f32)(activePlayer_getCurrentHealth() + 1), 1.0f, 10.0f, 0.8f, 1.5f);
                    MOLE_DATA(arg0)->unk18 = 0.2f;
                    gcsfx_playWithPitch(0x66C, temp_a1, 0x3E80);
                    activePlayer_incrementCurrentHealth();
                    return;
                }
                break;
            case 12:
                sumole_setState(arg0, 0xD);
                break;
            case 22:
                break;
        }
    }
}

s32 sumole_updateTransformationState(Actor* arg0, AllowedTransformation arg1, s32 arg2, s32 arg3)
{
    if (arg2 != -1)
    {
        if (arg1 == -1U)
        {
            arg0->unk70_10 = arg2;
        }
        else if (activePlayer_includedInTransformMask(arg1) != 0)
        {
            arg0->unk70_10 = arg2;
        }
        else
        {
            arg0->unk70_10 = arg3;
        }
        return 0;
    }
    else
    {
        if (arg1 == -1U)
        {
            return 1;
        }
        if (activePlayer_includedInTransformMask(arg1) != 0)
        {
            return 1;
        }
    }
    return 0;
}

s32 sumole_isPlayerNearDialog(Actor* arg0, s32 arg1, f32 arg2)
{
    f32 sp1C[3];
    player_getCachedCoords(sp1C);
    if (_subaddiedialog_updatePlayerEligibility(arg0, (s32)arg2, 0) != 0)
    {
        if (arg1 != -1)
        {
            arg0->unk70_10 = arg1;
        }
        return 1;
    }
    return 0;
}

void sumole_setHillState(Actor* arg0)
{
    _chmolehill_setState(actorList_getFromMarker(arg0->unk3C), 1);
}

s32 sumole_isLinkedActorReady(Actor* arg0, s32 arg1)
{
    Actor* sp1C;

    sp1C = actorList_getFromMarker(arg0->unk3C);
    if ((func_800C064C() == -1) && ((sp1C->unk64_19) == 1) && (sp1C->unk3C != NULL))
    {
        if (arg1 != -1)
        {
            arg0->unk70_10 = arg1;
        }
        return 1;
    }
    return 0;
}

void sumole_setHillStateThree(Actor* arg0)
{
    _chmolehill_setState(actorList_getFromMarker(arg0->unk3C), 3);
}

s32 sumole_entrypoint_10(Actor* arg0, s32 arg1)
{
    Actor* sp1C;

    sp1C = actorList_getFromMarker(arg0->unk3C);
    if ((func_800C064C() == -1) && ((sp1C->unk64_19) == 1) && (sp1C->unk3C != NULL))
    {
        if (arg1 != -1)
        {
            arg0->unk70_10 = arg1;
        }
        return 1;
    }
    return 0;
}

void sumole_setHillStateFour(Actor* arg0)
{
    _chmolehill_setState(actorList_getFromMarker(arg0->unk3C), 4);
}

s32 sumole_isHillInState(Actor* arg0)
{
    if ((actorList_getFromMarker(arg0->unk3C)->unk70_10) == 1)
    {
        return 1;
    }
    return 0;
}

void sumole_setHillStateTwo(Actor* arg0)
{
    _chmolehill_setState(actorList_getFromMarker(arg0->unk3C), 2);
}

s32 sumole_isHillInStateOne(Actor* arg0)
{
    if ((actorList_getFromMarker(arg0->unk3C)->unk70_10) == 1)
    {
        return 1;
    }
    return 0;
}

s32 sumole_startLessonDialog(Actor* arg0, s32 arg1, s32 arg2)
{
    s16 var_a1;
    s16 sp1E;

    var_a1 = rand_iBounded(0xD7B, 0xD7D);
    switch (arg1)
    {
        case ALLOW_BANJO: //Banjo Moves
            sp1E = var_a1;
            if (player_getCachedTransformation() == TRANSFORM_B_KAZOOIE)
            {
                //Randomize kazooie Refusal message to use for Banjo Move
                var_a1 = rand_iBounded(0xD71, 0xD73);
            }
            else
            {
                sp1E = var_a1;
                if (player_getCachedTransformation() == TRANSFORM_1_BK)
                {
                    //Randomize message saying to get rid of kazooie
                    var_a1 = rand_iBounded(0xD6F, 0xD71);
                }
            }
            break;
        case ALLOW_KAZOOIE: //Kazooie Moves
            sp1E = var_a1;
            if (player_getCachedTransformation() == TRANSFORM_A_BANJO)
            {
                //Randomize Banjo Refusal message to use for Kazooie Move
                var_a1 = rand_iBounded(0xD73, 0xD75);
            }
            else
            {
                sp1E = var_a1;
                if (player_getCachedTransformation() == TRANSFORM_1_BK)
                {
                    //Randomize message saying to get rid of Banjo
                    var_a1 = rand_iBounded(0xD75, 0xD77);
                }
            }
            break;
        case ALLOW_BK: //BK Moves
            sp1E = var_a1;
            if (player_getCachedTransformation() == TRANSFORM_B_KAZOOIE)
            {
                //Randomize Kazooie Refusal message to use for BK Move
                var_a1 = rand_iBounded(0xD79, 0xD7B);
            }
            else
            {
                sp1E = var_a1;
                if (player_getCachedTransformation() == TRANSFORM_A_BANJO)
                {
                    //Randomize Banjo Refusal message to use for BK Move
                    var_a1 = rand_iBounded(0xD77, 0xD79);
                }
            }
            break;
    }
    return sumole_updateDialog(arg0, var_a1, arg2, 0);
}

void sumole_updateLesson(Actor* arg0, s32 arg1)
{
    MoveData* temp_v0;
    s32 sp28;

    event_sendToActorByMarker(arg0->marker, 0x21, 0);
    temp_v0 = (MoveData*)event_getPointerArg();
    arg0->unk58 = 0.0f;
    switch (arg0->unk70_10)
    {
    case 16:
        if (temp_v0[(s32)arg0->unk54].AbilityToLearn != -1)
        {
            if (ability_getValue(temp_v0[(s32)arg0->unk54].AbilityToLearn) == 0)
            {
                if (sumole_getMovePrice(arg0, temp_v0) > collectable_getCollected(TYPE_6_NOTE))
                {
                    sumole_setState(arg0, 0xF);
                    return;
                }
                if (flag_getAndSetValue(FLAG_424_FTT_JAMJARS_FIRST_LESSON_INTRO, 1) == 0)
                {
                    sumole_setState(arg0, 0x13);
                    return;
                }
                sumole_setState(arg0, 7);
                return;
            }
        }
        sumole_setState(arg0, 0xA);
        return;
    case 2:
        if (activePlayer_includedInTransformMask(ALLOW_BK | ALLOW_KAZOOIE | ALLOW_BANJO) != 0)
        {
            sumole_setState(arg0, 0x11);
            return;
        }
        sumole_setHillStateFour(arg0);
        sumole_setState(arg0, 0x15);
        return;
    case 15:
        sumole_setState(arg0, 0x11);
        return;
    case 4:
        sumole_setState(arg0, 5);
        return;
    case 6:
        sumole_setState(arg0, 0x11);
        return;
    case 19:
        if (sumole_getMovePrice(arg0, temp_v0) > collectable_getCollected(TYPE_6_NOTE))
        {
            sumole_setState(arg0, 0xF);
            return;
        }
        sumole_setState(arg0, 7);
        return;
    case 10:
        if (_chmolehill_isInteractableState(actorList_getFromMarker(arg0->unk3C)) == 0)
        {
            func_800C0850();
        }
        sumole_setState(arg0, 0x11);
        return;
    case 17:
        if (_chmolehill_isInteractableState(actorList_getFromMarker(arg0->unk3C)) == 0)
        {
            func_800C0850();
        }
        sumole_setState(arg0, 0x14);
        return;
    case 9:
        sumole_setState(arg0, 0xB);
        return;
    case 7:
        func_800FC6B0(0x10U);
        if (temp_v0[(s32)arg0->unk54].AbilityToLearn != -1)
        {
            ability_setValueAndNotify((s32)temp_v0[(s32)arg0->unk54].AbilityToLearn, flag_getValue(FLAG2_660_UNK));
        }
        for (sp28 = 0; sp28 < 8; sp28++) {
            if (D_808025B4_sumole[sp28 * 2 + 0] == (s16)temp_v0[(s32)arg0->unk54].MoveTutorialDialog)
            {
                func_80108B04(arg0, D_808025B4_sumole[sp28 * 2 + 1]);
                sumole_setState(arg0, 0x16);
                break;
            }
        }
        if (sp28 >= 8U)
        {
            sumole_setState(arg0, 0x11);
        }
        return;
    default:
        return;
    }
}

s32 sumole_updateDialog(Actor* arg0, s16 message, s32 arg2, s32 arg3)
{
    ActorMarker* temp_a3;
    ActorMarker* temp_v0;
    s32 var_v1;

    temp_v0 = sumole_findNearestActorMarker(arg0);
    temp_a3 = temp_v0;
    switch ((s32)arg0->unk58)
    {
    case 0:
        if (temp_v0 != NULL)
        {
            func_800C05B8(message, 7, arg0->position, temp_a3, 0, 0, 0);
        }
        else
        {
            func_800C05B8(message, 7, arg0->position, NULL, 0, 0, flag_getValue(FLAG_578_PROGRESS_BOTTLES_ENERGY_RESTORED) != 0 ? 0xF : 0x84);
        }
        arg0->unk58 = 1.0f;
    default:
        break;
    case 1:
        if (func_800C064C() == message)
        {
            arg0->unk58 = 2.0f;
        }
        break;
    case 2:
        if (func_800C064C() == -1)
        {
            arg0->unk58 = 0.0f;
            if (arg2 != -1)
            {
                arg0->unk70_10 = arg2;
            }
            return 1;
        }
        break;
    }
    return 0;
}

void sumole_pushPlayerIntoRange(Actor* arg0, f32 arg1)
{
    f32 sp2C[3];
    f32 temp_f0;

    if ((arg0->unk6C_0 == 2) || (arg0->unk6C_0 == 4))
    {
        player_getCachedCoords(sp2C);
        ml_vec3f_subtract(sp2C, arg0->position);
        temp_f0 = ml_vec3f_magnitude(sp2C);
        if (temp_f0 != 0.0f)
        {
            temp_f0 = arg1 / temp_f0;
            if (temp_f0 < 1.0f)
            {
                ml_vec3f_apply_scale(sp2C, temp_f0);
                ml_vec3f_add(sp2C, arg0->position);
                activePlayer_setPendingCoords(sp2C);
            }
        }
    }
}

void sumole_setPlayerControlState(Actor* arg0, s32 arg1)
{
    if (arg1 != arg0->unk79_4)
    {
        switch (arg0->unk79_4)
        {
        case 0:
            switch (arg1)
            {
            case 1:
                func_80090708(0);
                arg0->unk79_4 = arg1;
                return;
            case 2:
                player_getCachedCoords(arg0->position);
                arg0->unk79_4 = arg1;
                return;
            case 3:
                activePlayer_setControlStateAtPosition(1, arg0->position);
                arg0->unk79_4 = arg1;
                return;
            case 4:
                arg0->unk79_4 = arg1;
                return;
            }
            break;
        case 1:
            switch (arg1)
            {
            case 0:
                func_80090708(0);
                arg0->unk79_4 = arg1;
                break;
            case 2:
                player_getCachedCoords(arg0->position);
                func_80090708(0);
                arg0->unk79_4 = arg1;
                return;
            case 3:
                func_80090708(0);
                activePlayer_setControlStateAtPosition(1, arg0->position);
                arg0->unk79_4 = arg1;
                return;
            case 4:
                func_80090708(0);
                arg0->unk79_4 = arg1;
                return;
            }
            break;
        case 2:
            switch (arg1)
            {
            case 0:
                arg0->unk79_4 = arg1;
                return;
            case 1:
                func_80090708(1);
                arg0->unk79_4 = arg1;
                break;
            case 3:
                activePlayer_setControlStateAtPosition(1, arg0->position);
                arg0->unk79_4 = arg1;
                return;
            case 4:
                arg0->unk79_4 = arg1;
                return;
            }
            break;
        case 3:
            switch (arg1)
            {
            case 0:
                func_80090708(0);
                arg0->unk79_4 = arg1;
                return;
            case 1:
                func_80090708(0);
                func_80090708(1);
                return;
            case 2:
                player_getCachedCoords(arg0->position);
                func_80090708(0);
                arg0->unk79_4 = arg1;
                return;
            case 4:
                func_80090708(0);
                arg0->unk79_4 = arg1;
                return;
            }
            break;
        case 4:
            switch (arg1)
            {
            case 0:
                arg0->unk79_4 = arg1;
                return;
            case 1:
                func_80090708(1);
                arg0->unk79_4 = arg1;
                return;
            case 2:
                arg0->unk79_4 = arg1;
                return;
            case 3:
                activePlayer_setControlStateAtPosition(1, arg0->position);
                arg0->unk79_4 = arg1;
                break;
            }
            break;
        }
    }
}

s32 sumole_updateAbilityState(Actor* arg0, s32 arg1, s32 arg2)
{
    if (ability_hasBeenUsed(arg1) != 0)
    {
        if (arg2 != -1)
        {
            arg0->unk70_10 = arg2;
        }
        return 1;
    }
    return 0;
}

ActorMarker* sumole_findNearestActorMarker(Actor* arg0)
{
    Actor* temp_v0;

    temp_v0 = _subaddiefind_findNearestActor(arg0->position, 0x18F, -1, 0);
    if (temp_v0 != NULL)
    {
        return temp_v0->marker;
    }
    return 0;
}

void sumole_spawnMoleHill(ActorMarker* arg0, s32 arg1)
{
    Actor* sp24;
    Actor* sp20;
    Actor* temp_v0;
    if (&arg0) {}

    sp24 = actorList_getFromMarker(arg0);
    temp_v0 = actor_spawnChild(0x247, &sp24);
    sp20 = temp_v0;
    sp24->unk3C = temp_v0->marker;
    _chmolehill_setMoleMarker(temp_v0, sp24->marker);
    actor_copySpawnSettings(sp20, sp24);
    if (arg1 != 0)
    {
        func_80103140(sp20, 0x629U, sp24->marker->unk16);
    }
}
