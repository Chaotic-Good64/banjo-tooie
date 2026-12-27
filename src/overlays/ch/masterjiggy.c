#include "ch/masterjiggy.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chmasterjiggy_7F0_arg2;

// second view of Actor.actorData (the light actor)
typedef struct {
    /* 0x00 */ f32 brightness;
    /* 0x04 */ f32 fade;
    /* 0x08 */ f32 progress;
    /* 0x0C */ u8 sound;
} Struct_chmasterjiggy_Data;

extern s32 B_808017F0_chmasterjiggy;
extern s32 _chmasterjiggy_updateVertexColors;

void _sufade_addColor(s32, s32 *);
s32 _sujiggy_isChallengeFlagSet(void);
s32 _sujiggy_finishChallengeDemo(void);
void _sujiggy_startWorldCutscene(s32, s32);
s32 _sujiggy_isRequirementMet(void);
void rumble_playCurve(s32, Vec2f *, s16, f32, f32);
s32 chmasterjiggy_startDialogue(Actor *, s32);
void chmasterjiggy_setState(Actor *, s32);
void chmasterjiggy_updateSound(Actor *);
void chmasterjiggy_setEffectState(Actor *, s32);
void chmasterjiggy_spawnParticles(Actor *);
void chmasterjiggy_updateMapVertexColors(Actor *);
void chmasterjiggy_updateCameraShake(Actor *);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chmasterjiggy_Anim;

void chmasterjiggy_actor1E1_update(Actor* actor);
void chmasterjiggy_actor1E1_free(s32 arg0);
void chmasterjiggy_actor1E1_init(Actor *actor);
s32 chmasterjiggy_actor1E1_eventHandler(Actor *actor, s32 arg1, Struct_chmasterjiggy_7F0_arg2 arg2);
void chmasterjiggy_actor4B1_update(Actor *actor);
void chmasterjiggy_actor4B1_draw(Actor *actor, GraphicsBuffers *arg1);
void chmasterjiggy_actor4B1_free(Actor *actor);
void chmasterjiggy_actor4B1_init(Actor* actor);
s32 chmasterjiggy_actor4B1_eventHandler(Actor *actor, s32 arg1, s32 arg2);

Struct_chmasterjiggy_Anim D_808015C0_chmasterjiggy[12] = {
    { 0.0f, 0, 0 },
    { 19.2f, 0x4C1, 0 },
    { 19.2f, 0x4C1, 0 },
    { 19.2f, 0x4C1, 0 },
    { 19.2f, 0x4C1, 0 },
    { 19.2f, 0x4C1, 0 },
    { 2.625f, 0x4CA, 74 },
    { 1.0f, 0x4CB, 9 },
    { 19.2f, 0x4C1, 0 },
    { 19.2f, 0x4C1, 10 },
    { 2.625f, 0x4CA, 10 },
    { 1.0f, 0x4CB, 9 },
};

s16 D_80801620_chmasterjiggy[11][2] = {
    { 0x14F6, 76 },
    { 0x14F7, 11 },
    { 0x1538, 11 },
    { 0x14F8, 0 },
    { 0x14FC, 0 },
    { 0x1511, 0 },
    { 0x1510, 76 },
    { 0x155B, 11 },
    { 0x155C, 11 },
    { 0x155D, 11 },
    { 0x155E, 11 },
};

ActorData D_8080164C_chmasterjiggy = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x1E1,
    /*0x4*/ 0x935,
    /*0x6*/ 1,
    /*0x8*/ D_808015C0_chmasterjiggy,
    /*0xC*/ chmasterjiggy_actor1E1_update,
    /*0x10*/ func_80102EC0,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x108,
    /*0x28*/ chmasterjiggy_actor1E1_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chmasterjiggy_actor1E1_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2402,
    /*0x40*/ chmasterjiggy_actor1E1_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

f32 D_80801694_chmasterjiggy[7] = { 0.0f, 0.0f, 5.0f, 0.5f, 0.5f, 1.5f, 0.0f };

Vec2f D_808016B0_chmasterjiggy[7] = {
    { 0.0f, 0.0f },
    { 0.1666f, 0.25f },
    { 0.3333f, 0.0f },
    { 0.5f, 0.5f },
    { 0.6667f, 0.0f },
    { 0.8333f, 0.75f },
    { 1.0f, 0.0f },
};

Vec2f D_808016E8_chmasterjiggy[2] = {
    { 0.0f, 1.0f },
    { 1.0f, 0.0f },
};

ActorData D_808016F8_chmasterjiggy = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x4B1,
    /*0x4*/ 0x81B,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chmasterjiggy_actor4B1_update,
    /*0x10*/ func_80102EC0,
    /*0x14*/ chmasterjiggy_actor4B1_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2,
    /*0x26*/ 0x400,
    /*0x28*/ chmasterjiggy_actor4B1_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chmasterjiggy_actor4B1_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x402,
    /*0x40*/ chmasterjiggy_actor4B1_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

u32 D_80801740_chmasterjiggy[4] = { 0x00130673, 0x00200002, 0x000A00D9, 0x00000000 };
s32 D_80801750_chmasterjiggy[4] = { 0x001304A9, 0x00165DC0, 0x000A0100, 0x00000000 };

Vec2f D_80801760_chmasterjiggy[2] = {
    { 0.0f, 0.0f },
    { 1.0f, 1.0f },
};

Vec2f D_80801770_chmasterjiggy[4] = {
    { 0.0f, 0.0f },
    { 0.2f, 0.0f },
    { 0.8f, 1.0f },
    { 1.0f, 1.0f },
};

s32 D_80801790_chmasterjiggy[3] = { 255, 255, 255 };

s32 D_8080179C_chmasterjiggy[17] = {
    0x001D09E5, 0x001BFF38, 0xFED4002D, 0x02BC04B0, 0x000B0082, 0x00BE0032, 0x00000016, 0x02020024,
    0x00330059, 0x00150000, 0x004C001E, 0x00640064, 0x002A0000, 0x00190080, 0x00C00004, 0x004C0007,
    0x00020000,
};

f32 D_808017E0_chmasterjiggy[2] = { 0.0f, -330.0f };

ActorData* chmasterjiggy_actor1E1_getActorData()
{
    return &D_8080164C_chmasterjiggy;
}
void chmasterjiggy_actor1E1_init(Actor *actor) {
    Prop *prop;

    prop = _nodeprop_findByActorIdAndActorPosition(3, actor);
    if (prop != NULL) {
        _nodeprop_getPosition(prop, actor->actorDataf);
    } else {
        ml_vec3f_assign_value(actor->actorDataf, 1650.0f, 200.0f, 0);
    }
    prop = _nodeprop_findByActorIdAndActorPosition(4, actor);
    if (prop != NULL) {
        _nodeprop_getPosition(prop, &actor->actorDataf[4]);
    } else {
        ml_vec3f_assign_value(&actor->actorDataf[4], 0.0f, 150.0f, 0.0f);
    }
    if (_glcutDll_isSpecialCutsceneActive() || game_isDemoActive()) {
        chmasterjiggy_setState(actor, 9);
    } else if (_sujiggy_isChallengeFlagSet()) {
        switch (_sujiggy_finishChallengeDemo()) {
            case 0:
                chmasterjiggy_startDialogue(actor, 3);
                break;
            case 1:
                chmasterjiggy_setState(actor, 5);
                break;
            case 2:
                chmasterjiggy_startDialogue(actor, 9);
                break;
            case 3:
                chmasterjiggy_setState(actor, 1);
                break;
        }
    } else if (!flag_getValue(FLAG_35B_FTT_CS_JIGGYWIGGY)) {
        chmasterjiggy_setState(actor, 2);
    } else if (!_sujiggy_isRequirementMet()) {
        chmasterjiggy_setState(actor, 8);
    }
    comusic_setUpdateMode(0);
}

void chmasterjiggy_actor1E1_free(s32 arg0) 
{
}
void chmasterjiggy_startChallengeDemo(Actor* arg0)
{
    _sujiggy_startChallengeDemo();
}

s32 chmasterjiggy_startDialogue(Actor* arg0, s32 arg1)
{
   return _subaddiedialog_show(arg0->marker, D_80801620_chmasterjiggy[arg1][0], D_80801620_chmasterjiggy[arg1][1], arg0->position, 0x97U);
}

void chmasterjiggy_setState(Actor* arg0, s32 arg1)
{
    f32 sp24[3];

    func_80102424(arg0, arg1);
    switch (arg1)
    {
    case 2:
        activePlayer_resetDrone();
        func_8008F8D8(1);
        activePlayer_setDroneCallback(func_8010D5DC, arg0->marker);
        func_8008F938(1);
        activePlayer_droneToPositionAtSpeed(&arg0->actorDataf[4], 500.0f);
        _capod_entrypoint_13(arg0->marker, NULL, 0x11U, 0x60U);
        return;
    case 3:
        func_800C0658();
        activePlayer_resetDrone();
        activePlayer_setDroneCallback(func_8010D5DC, arg0->marker);
        activePlayer_droneToPositionAtAverageSpeed(arg0->actorDataf, 300.0f);
        func_8008F938(0);
        activePlayer_setControlsLocked(1);
        return;
    case 4:
        refPoints_getPosition(mapModel_getRefPoints(), 4, sp24);
        activePlayer_setControlStateAtPosition(4, sp24);
        arg0->unk58 = 1.0f;
        return;
    case 5:
        actor_scheduleSpawn(0x4B1, &B_808017F0_chmasterjiggy, 0.0f, 0x32);
        (arg0->actorDataf)[7] = 1.0f;
        return;
    case 9:
        actor_setAnimTimer(arg0, 0.8f);
    default:
        return;
    }
}

int chmasterjiggy_isPlayerAtStart(Actor* arg0)
{
    f32 sp1C[3];

    activePlayer_getCoords(sp1C);
    return sp1C[0] >= 1576.0f && activePlayer_getTransformation() == TRANSFORM_1_BK;
}

int chmasterjiggy_isButtonPressed(Actor* arg0)
{
    return activePlayer_isBButtonPressed() && controller_getButtonFrames(0U, 1U) == 1;
}

void chmasterjiggy_startDroneControl(Actor* arg0)
{
    if (chmasterjiggy_isPlayerAtStart(arg0) != 0)
    {
        if ((flag_getValue(FLAG_533_UNK) == 0) && (chmasterjiggy_startDialogue(arg0, 3) != 0))
        {
            flag_setValueTrue(FLAG_533_UNK);
        }
        if (chmasterjiggy_isButtonPressed(arg0) != 0)
        {
            chmasterjiggy_setState(arg0, 3);
        }
    }
}

void chmasterjiggy_updateHud(Actor* arg0)
{
    if ((func_800C0638() == 0) && (flag_getValue(FLAG5_D4E_UNK) == 0) && (_glcutDll_isSpecialCutsceneActive() == 0))
    {
        hud_setItemValue(0x10EU, collectable_getCollected(TYPE_1_JIGGY), 0U);
        hud_setItemValue(0x106U, _world_getJiggyRequirement(_sujiggy_getChallengeCount()), 0U);
    }
}

void chmasterjiggy_actor1E1_update(Actor* actor)
{

    activePlayer_pushOutOfCylinder(actor->position, 200.0f, 0.0f, 100.0f);
    switch (actor->unk70_10)
    {
    case 1:
        if (_subaddiedialog_isPlayerPressingChoiceButton(actor->position, (s32)actor->rotation[1], 0x190U, 0x3CU, 6) != 0)
        {
            if (_sujiggy_isMasterChallengeReady() != 0)
            {
                chmasterjiggy_startDialogue(actor, 8);
            }
            else
            {
                chmasterjiggy_startDialogue(actor, 1);
            }
        }
        else
        {
            chmasterjiggy_startDroneControl(actor);
        }
        chmasterjiggy_updateHud(actor);
        return;
    case 2:
    case 3:
        chmasterjiggy_updateHud(actor);
        return;
    case 4:
        if ((func_800C0638() == 0) && (timer_reachedZero(&actor->unk58) != 0))
        {
            chmasterjiggy_startChallengeDemo(actor);
        }
        chmasterjiggy_updateHud(actor);
        return;
    case 5:
        if (timer_reachedZero_dupe(&actor->actorDataf[7]) != 0)
        {
            chmasterjiggy_setState(actor, 6);
            return;
        }
    default:
        return;
    case 6:
        if (actor_isAnimStopped(actor) != 0)
        {
            chmasterjiggy_setState(actor, 7);
            return;
        }
        break;
    case 8:
        if ((chmasterjiggy_isPlayerAtStart(actor) != 0) && (chmasterjiggy_isButtonPressed(actor) != 0))
        {
            chmasterjiggy_startDialogue(actor, 5);
        }
        else if (_subaddiedialog_isPlayerPressingChoiceButton(actor->position, actor->rotation[1], 0x190U, 0x3CU, 6) != 0)
        {
            chmasterjiggy_startDialogue(actor, 2);
        }
        chmasterjiggy_updateHud(actor);
        return;
    case 9:
    case 10:
        if (actor_isAnimStopped(actor) != 0)
        {
            chmasterjiggy_setState(actor, actor->unk70_10 + 1);
        }
        break;
    }
}

void chmasterjiggy_startCamera(Actor* arg0, s32 arg1, s32 arg2)
{
    _capod_entrypoint_14();
    _capod_entrypoint_13(arg0->marker, 0, arg2, 0x2030);
}

void chmasterjiggy_updateEvent(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
        case 0x14F6:
            _capod_entrypoint_14();
            flag_setValueTrue(FLAG_35B_FTT_CS_JIGGYWIGGY);
            chmasterjiggy_setState(arg0, 1);
            return;
        case 0x14FC:
        case 0x155B:
        case 0x155C:
        case 0x155D:
        case 0x155E:
            chmasterjiggy_setState(arg0, 1);
            return;
        case 0x1511:
            chmasterjiggy_setState(arg0, 8);
            return;
    }
}

s32 chmasterjiggy_actor1E1_eventHandler(Actor *actor, s32 arg1, Struct_chmasterjiggy_7F0_arg2 arg2) {
    switch (arg1) {
        case 0x2E:
            chmasterjiggy_updateEvent(actor, arg2.unk0, arg2.unk2);
            break;
        case 0x2F:
            chmasterjiggy_startCamera(actor, arg2.unk0, arg2.unk2);
            break;
        case 0xB:
            return 3;
        case 0x32:
            if (actor->unk70_10 == 3) {
                chmasterjiggy_setState(actor, 4);
            } else {
                chmasterjiggy_startDialogue(actor, (arg2.unk0 != 0x14F7) * 0);
            }
            break;
        case 0x31:
            chmasterjiggy_setState(actor, 8);
            if (_sujiggy_isMasterChallengeReady()) {
                chmasterjiggy_startDialogue(actor, 7);
            } else {
                chmasterjiggy_startDialogue(actor, _sujiggy_isRequirementMet() ? 4 : 5);
            }
            break;
        case 0x30:
            if (arg2.unk0 != 0x14F7 && arg2.unk0 != 0x14F8) {
                if (!actor && !actor && !actor) {
                }
            }
            return _sujiggy_getChallengeCount() + 1;
        case 0x95:
            break;
        default:
            return 0;
    }
    return 1;
}

ActorData* chmasterjiggy_actor4B1_getActorData()
{
    return &D_808016F8_chmasterjiggy;
}

void chmasterjiggy_actor4B1_init(Actor* actor)
{
    actor->scale = 1.0f;
}

s32 _subaddieaudioloop_update(Actor *, f32 *, u32, u32 *);
void _subaddieaudioloop_setVolume(Actor *, s32);
u8 _subaddieaudioloop_setActive(u8, f32 *, s32, s32 *, s32);
f32 ml_mapNormal_f(f32, f32, f32);

void chmasterjiggy_updateSound(Actor *actor) {
    _subaddieaudioloop_update(actor, actor->position, actor->unk64_20 && actor->actorDataf[0] > 0.0f, D_80801740_chmasterjiggy);
    _subaddieaudioloop_setVolume(actor, ml_mapNormal_f(actor->actorDataf[0], 5000.0f, 13000.0f));
    ((Struct_chmasterjiggy_Data *)actor->actorData)->sound = _subaddieaudioloop_setActive(((Struct_chmasterjiggy_Data *)actor->actorData)->sound, actor->position, actor->actorDataf[0] > 0.0f, D_80801750_chmasterjiggy, 0);
}

void chmasterjiggy_actor4B1_update(Actor *actor) {
    f32 delta = time_getDelta();
    s32 finished = FALSE;

    if (actor->actorDataf[2] < 1.0f) {
        actor->actorDataf[2] += delta * actor->actorDataf[4];
        if (actor->actorDataf[2] >= 1.0f) {
            actor->actorDataf[2] = 1.0f;
            finished = TRUE;
        }
    }
    chmasterjiggy_spawnParticles(actor);
    chmasterjiggy_updateMapVertexColors(actor);
    chmasterjiggy_updateCameraShake(actor);
    chmasterjiggy_updateSound(actor);
    switch (actor->unk70_10) {
        case 2:
            if (timer_reachedZero_dupe(&actor->actorDataf[7])) {
                chmasterjiggy_setEffectState(actor, 3);
            }
            break;
        case 3:
            actor->actorDataf[0] = func_800F3780(actor->actorDataf[2], D_808016B0_chmasterjiggy, 7);
            if (finished) {
                chmasterjiggy_setEffectState(actor, 4);
            }
            break;
        case 4:
            actor->actorDataf[0] = func_800F3780(actor->actorDataf[2], D_80801760_chmasterjiggy, 2);
            rumble_playEven(0, 0.75f, 0.5f);
            if (finished) {
                chmasterjiggy_startDialogue(actor, 6);
            }
            break;
        case 5:
            actor->actorDataf[1] = func_800F3780(actor->actorDataf[2], D_80801770_chmasterjiggy, 4);
            if (finished) {
                _capod_entrypoint_14();
                _sujiggy_startWorldCutscene(_sujiggy_getChallengeCount() - 1, 1);
            }
            break;
        case 6:
            actor->actorDataf[0] = actor->actorDataf[1] = func_800F3780(actor->actorDataf[2], D_808016E8_chmasterjiggy, 2);
            break;
    }
}

void chmasterjiggy_actor4B1_draw(Actor *actor, GraphicsBuffers *arg1) {
    f32 rotation[3];
    f32 yaw;
    f32 cameraPosition[3];
    f32 angle;

    coords_setTargetRotation((Vec3f *)rotation);
    actor->rotation[1] = rotation[1];
    actor->alpha = actor->actorDataf[0] * 255.0f;
    if (actor->unk64_20) {
        func_80101870(actor, arg1);
    }
    if (actor->actorDataf[1] > 0.0f) {
        _sufade_addColor(actor->actorDataf[1] * 255.0f, D_80801790_chmasterjiggy);
    }
    if (actor->actorDataf[0] > 0.0f && actor->unk64_20) {
        camera_getCoords(cameraPosition);
        if (ml_getYawBetweenIfDistinct(actor->position, cameraPosition, &yaw)) {
            angle = mlAbsF(ml_balancedNormalizeAngle_diff_f(yaw, rotation[1])) / 25.0f;
            if (angle < 1.0f) {
                _sufade_addColor(actor->actorDataf[0] * ((1.0f - angle) * 100.0f), D_80801790_chmasterjiggy);
            }
        }
    }
}

void chmasterjiggy_actor4B1_free(Actor *actor) {
    s32 loop;
    u32 emitter;
    u8 sound;

    emitter = actor->actorData[5];
    if (emitter != 0) {
        partEmitMgr_freeEmitter(emitter);
        actor->actorData[5] = 0;
    }
    loop = actor->actorData[6];
    if (loop != 0) {
        camShake_stop(loop - 1);
        actor->actorData[6] = 0;
    }
    sound = ((Struct_chmasterjiggy_Data *)actor->actorData)->sound;
    if (sound != 0) {
        ((Struct_chmasterjiggy_Data *)actor->actorData)->sound = _subaddieaudioloop_freeSource(sound);
    }
    actor->unk54 = 0.0f;
}

void chmasterjiggy_setEffectState(Actor *actor, s32 arg1) {
    f32 duration;

    func_80101FDC(actor, arg1);
    actor->actorDataf[2] = 0.0f;
    if (arg1 > 0) {
        duration = D_80801694_chmasterjiggy[arg1 - 1];
        if (duration > 0.0f) {
            actor->actorDataf[4] = 1.0f / duration;
        } else {
            actor->actorDataf[4] = 0.0f;
        }
    }
    switch (arg1) {
        case 2:
            _capod_entrypoint_13(actor->marker, NULL, 9, 0x6030);
            actor->unk64_20 = FALSE;
            actor->actorDataf[7] = 7.5f;
            break;
        case 3:
            actor->unk64_20 = FALSE;
            rumble_playCurve(0, D_808016B0_chmasterjiggy, 7, duration, 2.0f);
            actor->unk54 = 0.0f;
            break;
        case 4:
            actor->unk64_20 = TRUE;
            soundEffect_play(0x1C);
            break;
        case 5:
            actor->unk64_20 = TRUE;
            break;
        case 6:
            _capod_entrypoint_13(actor->marker, NULL, 0x17, 0x2030);
            actor->unk64_20 = TRUE;
            rumble_playCurve(0, D_808016E8_chmasterjiggy, 2, duration, 2.0f);
            comusic_fadeTrack(0x1C, 0, 0x1BC);
            break;
        case 7:
            actor->unk64_20 = FALSE;
            event_sendToActorsOfType(0x1E1, 0x31, 0);
            actor_mark_delete(actor);
            _subaddieaudioloop_freeActorSource(actor);
            comusic_stopTrack(0x1C);
            break;
    }
}

s32 chmasterjiggy_actor4B1_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x95:
            if (actor->unk70_10 == 1) {
                chmasterjiggy_setEffectState(actor, 2);
            } else {
                chmasterjiggy_setEffectState(actor, 6);
            }
            break;
        case 0x2E:
            chmasterjiggy_setEffectState(actor, 5);
            break;
        case 0xB:
            if (arg2 == 0x17) {
                _capod_entrypoint_14();
                chmasterjiggy_setEffectState(actor, 7);
                return 4;
            }
            return 3;
        default:
            return 0;
    }
    return 1;
}

void chmasterjiggy_spawnParticles(Actor *actor) {
    f32 position[3];

    if (actor->actorDataf[0] > 0.0f && actor->unk64_20) {
        if ((s32)actor->actorData[5] == 0) {
            ml_vec3f_sum(position, actor->position, D_808017E0_chmasterjiggy);
            actor->actorData[5] = func_800B53A4(0x32);
            particleEmitter_disableAutoFree(actor->actorData[5]);
            actor->actorData[5] = func_800BABB8(actor->actorData[5], actor->position, position, 1.0f, D_8080179C_chmasterjiggy);
        }
        particleEmitter_emitN(actor->actorData[5], 4);
    }
}

void chmasterjiggy_updateVertexColors(s32 arg0, Vtx *src, Vtx *dst, s32 count, ActorMarker *marker) {
    Actor *actor = actorList_getFromMarker(marker);
    Vtx *end = src + count;

    for (; src < end; src++, dst++) {
        dst->v.cn[0] = src->v.cn[0] + actor->actorDataf[0] * (255 - src->v.cn[0]);
        dst->v.cn[1] = src->v.cn[0] + actor->actorDataf[0] * (255 - src->v.cn[1]);
        dst->v.cn[2] = src->v.cn[0] + actor->actorDataf[0] * (255 - src->v.cn[2]);
    }
}

void chmasterjiggy_updateMapVertexColors(Actor* arg0)
{
    _glid_applyRangeCallbacks(mapModel_getSectionId(0), 1, &_chmasterjiggy_updateVertexColors, arg0->marker);
}

void chmasterjiggy_updateCameraShake(Actor *actor) {
    if (actor->actorDataf[0] > 0.0f) {
        if (actor->actorData[6] == 0) {
            actor->actorData[6] = camShake_play(0, 0.0f, 1.0f) + 1;
        }
        camShake_setStrength(actor->actorData[6] - 1, actor->actorDataf[0] * 10.0f);
    } else if (actor->actorData[6] != 0) {
        camShake_stop(actor->actorData[6] - 1);
        actor->actorData[6] = 0;
    }
}
