#include "ch/clockworkmouse.h"

#define CLOCKWORK_DATA(arg0) ((ClockworkActorData*)(arg0->actorData))

// size of 4 might be incorrect
extern Unk80803CD8 *D_80803CD8_chclockworkmouse[4];
extern s32 D_80803CE8_chclockworkmouse[4];
extern Unk80803E08 *D_80803E08_chclockworkmouse[4];
extern s32 D_80803E18_chclockworkmouse[4];
extern s32 D_80803E28_chclockworkmouse[4];
extern ActorData D_80803E48_chclockworkmouse;
extern ActorData D_80803EF0_chclockworkmouse;

extern f32 D_80803E3C_chclockworkmouse[3]; // all 0s

extern void *D_80803950_chclockworkmouse; // unknown data
extern void *D_80803964_chclockworkmouse; // unknown data
extern void *D_80803978_chclockworkmouse; // unknown data
extern void *D_80803E90_chclockworkmouse; // unknown data
extern void *D_80803E9C_chclockworkmouse; // unknown data
extern void *D_80803EB0_chclockworkmouse; // unknown data
extern void *D_80803EBC_chclockworkmouse; // unknown data
extern f32 D_80803ED0_chclockworkmouse[]; // unknown data
extern f32 D_80803EE0_chclockworkmouse[]; // unknown data

s32 chclockworkmouse_getRaceState(void) {
    return flag_getMultipleValue(FLAG3_A37_CANARY_MARY_RACE_STATE_1, 3);
}

void chclockworkmouse_setRaceResult(s32 arg0) {
    flag_setMultipleValue(FLAG3_9DA_UNK, arg0, 2);
    func_800FDC28(0);
    switch (arg0) { 
    case 1:
        soundEffect_play(0x17);
        return;
    case 2:
        soundEffect_play(0x16);
        return;
    }
}

s32 chclockworkmouse_getRaceResult(void) {
    return flag_getMultipleValue(FLAG3_9DA_UNK, 2);
}

void chclockworkmouse_startRaceResult(Actor *actor) {

    switch (((Unk80100094 *)actor_getAdditionalMem(actor, 0))->unkC.bytes[3]) {
    case 1:
        _gcgoto_warpToMap(0x161, 1);
        return;
    case 0:
    case 2:
        _gcgoto_warpToMap(0x136, 0x1F);
        return;
    }
}

u8 chclockworkmouse_getRaceStage(Actor *actor) {
    Unk80100094 *sp1C;

    sp1C = ((Unk80100094 *)actor_getAdditionalMem(actor, 0));
    sp1C->unkC.bytes[3] = flag_getMultipleValue(FLAG3_A37_CANARY_MARY_RACE_STATE_1, 3);
    return sp1C->unkC.bytes[3];
}

void chclockworkmouse_setRaceStage(Actor *actor, s32 arg1) {
    Unk80100094 *sp1C;

    sp1C = ((Unk80100094 *)actor_getAdditionalMem(actor, 0));
    flag_setMultipleValue(FLAG3_A37_CANARY_MARY_RACE_STATE_1, arg1, 3);
    sp1C->unkC.bytes[3] = arg1;
}

void chclockworkmouse_advanceRaceStage(Actor *actor) {
    switch (((Unk80100094 *)actor_getAdditionalMem(actor, 0))->unkC.bytes[3]) {
    case 0:
        chclockworkmouse_setRaceStage(actor, 1);
        chclockworkmouse_startRaceResult(actor);
        return;
    case 1:
        chclockworkmouse_setRaceStage(actor, 2);
        _gcintrotext_setPending();
        chclockworkmouse_startRaceResult(actor);
        return;
    case 2:
        chclockworkmouse_setRaceStage(actor, 0);
        chclockworkmouse_setRaceResult(0);
        return;
    }
}

void chclockworkmouse_initSpline(Actor *actor, s32 arg1) {
    Vec3f *sp6C[1];
    f32 *sp68[1];
    s16* var_s3;
    s16* var_s4;
    SplineMemory * splineMemory;
    s32 var_s0;
    s32 temp_s0;
    s32 pad;
    Unk80100094* sp4C;

    temp_s0 = arg1 - 1;
    sp4C = ((Unk80100094 *)actor_getAdditionalMem(actor, 0));
    splineMemory = (SplineMemory *)actor_resizeAdditionalMem(actor, 1, _susplinet_getSize(D_80803CE8_chclockworkmouse[temp_s0], 1, 1));
    _susplinet_init(splineMemory, D_80803CE8_chclockworkmouse[temp_s0], 1, 1);
    for (var_s0 = 0; var_s0 < 1; var_s0++) {
        sp6C[var_s0] = _susplinet_getPointData(splineMemory, var_s0);
    }
    for (var_s0 = 0; var_s0 < 1; var_s0++) {
        sp68[var_s0] = _susplinet_getValueData(splineMemory, var_s0);
    }
    var_s3 = _susplinet_getTimeData(splineMemory);
    var_s4 = _susplinet_getSpeedData(splineMemory);
    for (var_s0 = 0; var_s0 < D_80803CE8_chclockworkmouse[temp_s0];) {
        ml_vec3f_copy(sp6C[0]->f, D_80803CD8_chclockworkmouse[temp_s0][var_s0].unk0);
        var_s3[0] = D_80803CD8_chclockworkmouse[temp_s0][var_s0].unk10;
        var_s4[0] = -1;
        sp68[0][0] = D_80803CD8_chclockworkmouse[temp_s0][var_s0].unkC;
        _susplinet_setPointFlags(splineMemory, var_s0, 2, D_80803CD8_chclockworkmouse[temp_s0][var_s0].unk12 & 1 ? 1 : 0);
        _susplinet_setPointFlags(splineMemory, var_s0, 4, D_80803CD8_chclockworkmouse[temp_s0][var_s0].unk12 & 2 ? 1 : 0);
        var_s0++;
        var_s3++;
        var_s4++;
        sp68[0]++;
        sp6C[0]++;
    }
    for (var_s0 = 0; var_s0 < 1; var_s0++) {
        sp6C[var_s0] = _susplinet_getPointData(splineMemory, var_s0);
    }
    for (var_s0 = 0; var_s0 < 1; var_s0++) {
        sp68[var_s0] = _susplinet_getValueData(splineMemory, var_s0);
    }
    ml_unwrapAngleSequence_vec3f(D_80803CE8_chclockworkmouse[temp_s0], sp6C[0]->f);
    sp4C->unkFB = arg1;
    sp4C->unkFC = 0;
}

void chclockworkmouse_updateSpline(Actor* actor) {
    SplineMemory* splineMemory;
    Unk80100094* temp_s0;
    f32 sp6C;
    Actor* sp68;
    f32 sp5C[3];
    f32 sp50[3];
    f32 sp44[3];
    f32 sp38[3];
    f32 temp_f2;

    splineMemory = (SplineMemory *)actor_getAdditionalMem(actor, 1);
    temp_s0 = ((Unk80100094 *)actor_getAdditionalMem(actor, 0));
    sp6C = time_getDelta();
    sp68 = NULL;
    if (temp_s0->unkFA == 3) {
        switch (temp_s0->unkFB) {
        case 1:
        case 3:
            sp68 = actor;
            break;
        case 2:
        case 4:
            sp68 = actorList_getFromMarker(actor->unk3C);
            break;
        }
        _susplinet_setTimeCursor(splineMemory, _susplinet_getTime(splineMemory));
        _susplinet_setTime(splineMemory, actor_getPathProgress(sp68) * 1000.0f);
        _susplinet_update(splineMemory);
        _susplinet_getPoint(splineMemory, 0, sp5C);
        ml_rotateOffsetByRotation(sp50, sp5C, 0.0f, 0.0f, -_susplinet_getValue(splineMemory, 0));
        if (_susplinet_isSplineFlagSet(splineMemory) != 0) {
            temp_s0->unkFC = 0;
        }
        if (temp_s0->unkFC != 0) {
            temp_f2 = 3.0f * sp6C;
            temp_s0->unk10C += ml_balancedNormalizeAngle_diff_f(sp68->rotation[0], temp_s0->unk10C) * temp_f2;
            temp_s0->unk110 += ml_balancedNormalizeAngle_diff_f(sp68->rotation[1], temp_s0->unk110) * temp_f2;
        } else {
            temp_s0->unk10C = sp68->rotation[0];
            temp_s0->unk110 = sp68->rotation[1];
            temp_s0->unkFC = 1;
        }
        ml_rotateOffsetPitchYaw(sp50, temp_s0->unk10C, temp_s0->unk110, sp50[0], sp50[1], sp50[2]);
        ml_rotateOffsetPitchYaw(sp38, temp_s0->unk10C, temp_s0->unk110, 0, 75.0f, 150.0f);
        ml_vec3f_add(sp50, sp68->position);
        ml_vec3f_add(sp38, sp68->position);
        camera_getLookRotation(sp44, sp38, sp50);
        _capod_entrypoint_1(sp50, sp44);
    }
}

void chclockworkmouse_startCameraTrack(ActorMarker **arg0, s32 arg1) {
    _capod_entrypoint_2(*arg0, 0x1C, arg1 | 0x800);
}

void chclockworkmouse_freeSpline(Actor *actor) {
    if (((Unk80100094 *)actor_getAdditionalMem(actor, 0))->unkFA == 3) {
        actor_resizeAdditionalMem(actor, 1, 0);
    }
}

void chclockworkmouse_pushPlayerOut(Actor *actor) {
    activePlayer_pushOutOfSphere(actor->position, 0.0f, 70.0f);
}

void chclockworkmouse_updateCamera(Actor *actor, Actor *arg1, s32 arg2, s32 arg3) {
    Unk80100094 *sp1C;
    u8 temp_t8;

    sp1C = ((Unk80100094 *)actor_getAdditionalMem(actor, 0));
    chclockworkmouse_freeSpline(actor);
    if (arg1 == NULL) {
        arg1 = actor;
    }
    switch (sp1C->unkFA) {
    case 0:
        chclockworkmouse_startCameraTrack(&actor->marker, 0);
        /* fallthrough */
    case 1:
    case 3:
    case 4:
        _capod_entrypoint_8(1);
        sp1C->unkFA = 2;
        _gcdialogcamera_updateActorFocus(arg1->marker);
        _gcdialogcamera_updatePlayerCamera();
        /* fallthrough */
    case 2:
        _capod_entrypoint_7(arg2, arg3);
        break;
    }
}

void chclockworkmouse_switchCamera(Actor* actor, s32 arg1, s32 arg2, ActorMarker *arg3) {
    Unk80100094* sp1C;

    sp1C = ((Unk80100094 *)actor_getAdditionalMem(actor, 0));
    chclockworkmouse_freeSpline(actor);
    switch (sp1C->unkFA) {
    case 0:
        chclockworkmouse_startCameraTrack(&actor->marker, arg2);
        /* fallthrough */
    case 2:
    case 3:
    case 4:
        sp1C->unkFA = 1;
        /* fallthrough */
    case 1:
        _capod_entrypoint_6(arg3, arg1, arg2);
        break;
    }
}

void chclockworkmouse_startFixedCamera(Actor* actor, s32 arg1, s32 arg2, ActorMarker *arg3) {
    Unk80100094* sp1C;

    sp1C = ((Unk80100094 *)actor_getAdditionalMem(actor, 0));
    chclockworkmouse_freeSpline(actor);
    switch (sp1C->unkFA) {
    case 0:
        chclockworkmouse_startCameraTrack(&actor->marker, arg2);
        /* fallthrough */
    case 1:
    case 2:
    case 3:
        sp1C->unkFA = 4;
        /* fallthrough */
    case 4:
        _capod_entrypoint_20(arg3, arg1, arg2);
        break;
    }
}

void chclockworkmouse_setSplineCamera(Actor* actor, s32 arg1, s32 arg2) {
    Unk80100094* sp1C;

    sp1C = ((Unk80100094 *)actor_getAdditionalMem(actor, 0));
    chclockworkmouse_freeSpline(actor);
    switch (sp1C->unkFA) {
    case 0:
        chclockworkmouse_startCameraTrack(&actor->marker, arg2);
        /* fallthrough */
    case 1:
    case 2:
    case 4:
        sp1C->unkFA = 3;
        /* fallthrough */
    case 3:
        _capod_entrypoint_8(0);
        chclockworkmouse_initSpline(actor, arg1);
        break;
    }
}

void chclockworkmouse_stopCamera(Actor *actor) {
    Unk80100094 *sp1C;

    sp1C = ((Unk80100094 *)actor_getAdditionalMem(actor, 0));
    chclockworkmouse_freeSpline(actor);
    if (sp1C->unkFA != 0) {
        _capod_entrypoint_3(0);
        sp1C->unkFA = 0;
    }
}

void chclockworkmouse_updatePathEvents(Actor *actor) {
    Unk80100094* temp_v0;
    s32 temp_v1;
    s32 var_s0;
    s32 var_s4;

    temp_v0 = ((Unk80100094 *)actor_getAdditionalMem(actor, 0));
    temp_v1 = temp_v0->unkFB - 1;
    if (D_80803E08_chclockworkmouse[temp_v1] == NULL) {
        return;
    }

    if (!actor->unk7C_0) {
        return;
    }

    for (var_s4 = 0, var_s0 = 0; var_s4 < D_80803E18_chclockworkmouse[temp_v1];  var_s4++, var_s0++) {
        if (actor_hasPassedPathProgress(actor, D_80803E08_chclockworkmouse[temp_v1][var_s0].unk0) != 0) {
            switch (D_80803E08_chclockworkmouse[temp_v1][var_s0].unkC) {
            case 1:
                if (temp_v0->unkFE != 0) {
                    chclockworkmouse_setSplineCamera(actor, temp_v0->unkFB, 4);
                }
                break;
            case 2:
                if (temp_v0->unkFE != 0) {
                    chclockworkmouse_startFixedCamera(actor, D_80803E08_chclockworkmouse[temp_v1][var_s0].unkE, 5, actor->marker);
                }
                break;
            case 3:
                if (temp_v0->unkFE != 0) {
                    temp_v0->unk104 = D_80803E08_chclockworkmouse[temp_v1][var_s0].unk4;
                    temp_v0->unk108 = D_80803E08_chclockworkmouse[temp_v1][var_s0].unk8;
                    chclockworkmouse_switchCamera(actor, D_80803E08_chclockworkmouse[temp_v1][var_s0].unkE, 4, actor->marker);
                }
                break;
            }
            temp_v0->unkFF = D_80803E08_chclockworkmouse[temp_v1][var_s0].unkC;
        }
    }
}

void chclockworkmouse_launchPlayer(Actor *actor) {
    f32 sp1C[3];

    activePlayer_checkInterrupt(0x28);
    ml_vec3f_getVecFromYaw(sp1C, actor->rotation[1], 120.0f);
    ml_vec3f_add(sp1C, actor->position);
    activePlayer_launchToPosition(sp1C);
}

void chclockworkmouse_updateLaunch(Actor *actor) {
    Unk80100094 *sp1C;

    sp1C = ((Unk80100094 *)actor_getAdditionalMem(actor, 0));
    if ((bs_getStoredRidePropId() == 0x171) && (sp1C->unk100 != 0)) {
        sp1C->unk100 = 0;
        chclockworkmouse_launchPlayer(actor);
        CLOCKWORK_DATA(actor)->unkC = 0.0f;
    }
}

void chclockworkmouse_setCollision(Actor *actor) {
    if (actor->unk70_10 == 0 || actor->unk70_10 == 1 || actor->unk70_10 == 2) {
        _subaddieDll_entrypoint_4(actor, 0);
        return;
    }
    _subaddieDll_entrypoint_4(actor, 1);
}

void chclockworkmouse_setState(Actor* actor, s32 arg1) {
    Unk80100094* sp24;
    s32 var_a0;

    sp24 = ((Unk80100094 *)actor_getAdditionalMem(actor, 0));
    switch (actor->unk70_10) {
    case 11:
        break;
    case 4: 
        character_popControlFlags(character_getActiveIndex());
        break;
    case 23:
        func_80103140(actor, 0x8A0, ((u16*)actor->marker)[0xB]);
        break;
    }
    func_80102424(actor, arg1);
    switch (actor->unk70_10) {
    case 3:
        activePlayer_launchToPosition(actor->position);
        break;
    case 4:
        activePlayer_checkInterruptWithMarker(0x27, actor->marker);
        sp24->unk100 = 1;
        character_pushControlFlags(character_getActiveIndex(), 0x3B);
        break;
    case 5:
        activePlayer_checkInterruptWithMarker(0x27, actor->marker);
        sp24->unk100 = 1;
        break;
    case 6:
        sp24->unkDC = 0.15f;
        for (var_a0 = 0; var_a0 < 10; var_a0++) {
            sp24->unkF0[var_a0] = 1;
        }
        break;
    case 7:
        chclockworkmouse_updateLaunch(actor);
        break;

        // ?????????
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        break;
    }
    chclockworkmouse_setCollision(actor);
}

void chclockworkmouse_setPartnerState(Actor *actor, s32 arg1) {
    Actor *sp1C;

    sp1C = actorList_getFromMarker(actor->unk3C);
    chclockworkmouse_setState(actor, arg1);
    chclockworkmouse_updatePartnerState(sp1C, arg1);
}

void chclockworkmouse_updatePlayerTransform(Actor *actor) {
    if (bs_getStoredRidePropId() == 0x171) {
        activePlayer_setPendingCoords(actor->position);
        activePlayer_setRotation(actor->rotation);
    }
}

f32 chclockworkmouse_updateAcceleration(f32* arg0, f32 arg1) {
    f32 sp34;
    s32 temp_v0;

    sp34 = time_getDelta();
    temp_v0 = controller_getButtonFrames(0, 0);
    if (*arg0 < 0.0f) {
        if (temp_v0 != 0) {
            arg1 += ml_map_f(*arg0, -1.0f, -0.01f, 0.0f, 3.0f);
            *arg0 = 0.01f;
            return arg1;
        }
        *arg0 -= sp34;
        arg1 *= 0.98f;
    } else {
        if (temp_v0 == 0) {
            arg1 += ml_map_f(*arg0, 1.0f, 0.01f, 0.0f, 3.0f);
            *arg0 = -0.01f;
            return arg1;
        }
        *arg0 += sp34;
        arg1 *= 0.98f;
    }

    if (arg1 > 200.0f) {
        arg1 = 200.0f;
    }

    return arg1;
}

void chclockworkmouse_updateEngineSound(Actor* actor) {
    f32 temp_f12;

    if (CLOCKWORK_DATA(actor)->unkC > 10.0f) {
        temp_f12 = ml_map_f(1.0f - (CLOCKWORK_DATA(actor)->unkC / 200.0f), 0.0f, 1, 0.5f, 3.0f);
        if (actor->unk5F == 0) {
            actor->unk5F = sfxsource_playSoundList(actor->unk5F, actor->position, (s32 *)D_80803E28_chclockworkmouse);
            return;
        }
        sfxsource_setPitch(actor->unk5F, ml_map_f(temp_f12, 0.5f, 3.0f, 1.2f, 0.8f));
        sfxsource_playSoundList(actor->unk5F, actor->position, NULL);
    }
}

void chclockworkmouse_followPath(Actor* actor) {
    Unk80100094* temp_s1;
    f32 sp28;
 
    sp28 = 0.1f;
    temp_s1 = ((Unk80100094 *)actor_getAdditionalMem(actor, 0));
    actor_setPathSpeed(actor, CLOCKWORK_DATA(actor)->unkC * 10.0f);
    func_80105834(actor);
    temp_s1->unkD8 = (((ml_balancedNormalizeAngle_diff_f(actor->rotation[1], temp_s1->unkD4) * 10.0f) - temp_s1->unkD8) * 0.02f);
    actor->rotation[2] = ml_map_f(CLOCKWORK_DATA(actor)->unkC, 0.0f, 500.0f, 0.0f, temp_s1->unkD8);
    temp_s1->unkD4 = actor->rotation[1];
    if (temp_s1->unkFD == 0) {
        sp28 = 1.0f;
        temp_s1->unkFD = 1;
    }
    actor->rotation[0] += ml_balancedNormalizeAngle_diff_f(actor->unk50, actor->rotation[0]) * sp28;
    actor->rotation[1] += ml_balancedNormalizeAngle_diff_f(actor->unk54, actor->rotation[1]) * sp28;
    chclockworkmouse_updateEngineSound(actor);
}

void chclockworkmouse_updateTrail(Actor* actor) {
    Unk80100094* temp_v0;
    f32 temp_f0;
    f32 temp_f20;
    f32 temp_f28;
    Unk800C7A68 *temp_s5;
    s32 var_s3;

    temp_f20 = actor_getPathProgress(actor);
    temp_v0 = (Unk80100094 *)actor_getAdditionalMem(actor, 0);
    temp_s5 = (Unk800C7A68 *)spline_get(temp_v0->unk0.shorts.unk0);
    temp_f28 = time_getDelta(); 
    for (var_s3 = 0; var_s3 < 10; var_s3++) {
        if (temp_v0->unkF0[var_s3] == 1) {
            temp_f0 = spline_getDistance(temp_s5, temp_v0->unkEC, 250.0f, 1.0f);
            temp_v0->unkEC = temp_f0;
            temp_v0->unk84[var_s3] = temp_f0;
            spline_getPointAtProgress(temp_s5, temp_v0->unkEC, temp_v0->unkC.vecs[var_s3].f);
            temp_v0->unkF0[var_s3] = 2U;
            temp_v0->unkAC[var_s3] = temp_v0->unkDC;
            temp_v0->unkDC += 0.0075000003f;
            if (temp_v0->unkDC > 0.3f) {
                temp_v0->unkDC = 0.15f;
            }
            temp_v0->unkE0[var_s3] = 0;
        }
    }
    for (var_s3 = 0; var_s3 < 10; var_s3++) {
        if (temp_v0->unkF0[var_s3] == 2) {
            temp_f0 = 1.5f * temp_f28;
            if (temp_v0->unkE0[var_s3] != 0) {
                temp_v0->unkAC[var_s3] -= temp_f0;
                if (temp_v0->unkAC[var_s3] <= 0.15f) {
                    temp_v0->unkE0[var_s3] = 0U;
                }
            } else {
                temp_v0->unkAC[var_s3] += temp_f0;
                if (temp_v0->unkAC[var_s3] >= 0.3f) {
                    temp_v0->unkE0[var_s3] = 1U;
                }
            }
            if (temp_v0->unk84[var_s3] <= temp_f20) {
                if (temp_f20 >= 1.0f) {
                    temp_v0->unkF0[var_s3] = 0U;
                } else {
                    temp_v0->unkF0[var_s3] = 1U;
                }
            }
        }
    }
}


void chclockworkmouse_slowDown(Actor* actor) {
    CLOCKWORK_DATA(actor)->unkC *= 0.95f;
    actor->rotation[0] += ml_balancedNormalizeAngle_diff_f(0.0f, actor->rotation[0]) * 0.05f;
    actor->rotation[2] += ml_balancedNormalizeAngle_diff_f(0.0f, actor->rotation[2]) * 0.05f;
}

void chclockworkmouse_updateActor(Actor* actor) {
    Actor* sp3C;
    f32 sp38;
    Unk80100094* sp34;

    if (actor->unk3C == 0) {
        chclockworkmouse_pushPlayerOut(actor);
        return;
    }
    sp38 = time_getDelta();
    sp3C = actorList_getFromMarker(actor->unk3C);
    sp34 = ((Unk80100094 *)actor_getAdditionalMem(actor, 0));
    sp34->unk8 += 5.0f * CLOCKWORK_DATA(actor)->unkC * sp38;
    switch (actor->unk70_10) {
    case 2:
    case 17:
        chclockworkmouse_pushPlayerOut(actor);
        if ((activePlayer_includedInTransformMask(ALLOW_BK) != 0) && (func_8010C9B0(actor->position, 0x96) != 0)) {
            chclockworkmouse_setPartnerState(actor, 3);
        }
        break;
    case 3:
        if (player_isCachedInCylinder(actor->position, 0x32, 0x32, 0) != 0) {
            flag_setValueTrue(FLAG_42B_UNK);
            chclockworkmouse_setPartnerState(actor, 4);
        }
        break;
    case 4:
        {
            f32 sp28[3] = D_80803E3C_chclockworkmouse;
            f32 temp_f0;
            activePlayer_setPendingCoords(actor->position);
            sp28[1] = activePlayer_getYaw();
            temp_f0 = ml_balancedNormalizeAngle_diff_f(actor->rotation[1], sp28[1]);
            if ((temp_f0 < -35.0f) || (temp_f0 > 35.0f)) {
                sp28[1] += temp_f0 * sp38 * 5.0f;
                activePlayer_setRotation(sp28);
            } else {
                chclockworkmouse_advanceRaceStage(sp3C);
            }
        }
        break;
    case 5:
        chclockworkmouse_updatePlayerTransform(actor);
        break;
    case 6:
        CLOCKWORK_DATA(actor)->unkC = chclockworkmouse_updateAcceleration(&sp34->unk4, CLOCKWORK_DATA(actor)->unkC);
        chclockworkmouse_followPath(actor);
        chclockworkmouse_updatePlayerTransform(actor);
        chclockworkmouse_updateTrail(actor);
        if (actor_isAtPathEnd(actor) != 0) {
            chclockworkmouse_setPartnerState(actor, 7);
        }
        break;
    case 9:
    case 10:
    case 11:
        CLOCKWORK_DATA(actor)->unkC = chclockworkmouse_updateAcceleration(&sp34->unk4, CLOCKWORK_DATA(actor)->unkC);
        chclockworkmouse_followPath(actor);
        chclockworkmouse_updatePlayerTransform(actor);
        chclockworkmouse_updateTrail(actor);
        break;
    case 7:
    case 8:
    case 12:
    case 13:
        chclockworkmouse_slowDown(actor);
        break;
    case 14:
    case 15:
        chclockworkmouse_pushPlayerOut(actor);
        chclockworkmouse_slowDown(actor);
        break;
    }
    if ((sp34->unkFB == 1) || (sp34->unkFB == 3)) {
        chclockworkmouse_updatePathEvents(actor);
        chclockworkmouse_updateSpline(actor);
    }
}

void chclockworkmouse_actor171_free(s32 actor) {
}

void chclockworkmouse_spawnPartner(Actor *actor) {
    Actor *temp_v0;
    s32 pad;
    f32 sp1C[3];

    _nodeprop_getPosition(_nodeprop_findByActorIdAndPosition_f32(0x226, actor->position), sp1C);
    temp_v0 = func_80108528(0x383, sp1C, 0, &actor);
    actor->unk3C = temp_v0->marker;
    temp_v0->unk3C = actor->marker;
    actor_callInitOnce(temp_v0);
}

void chclockworkmouse_initRaceActor(Actor* actor) {
    Unk80100094* sp24;
    Prop *prop;

    sp24 = ((Unk80100094 *)actor_getAdditionalMem(actor, 0));
    actor->unk64_19 = collectable_isSpawned(0x4A, 1);
    sp24->unkFA = 0;
    sp24->unk4 = 0.0f;
    if ((collectable_isSpawned(4, 4) == 0) || (collectable_isSpawned(0x16, 4) != 0)) {
        func_80103140(actor, 0x8A1, ((u16**)actor)[0][0xB]);
        return;
    }
    switch (chclockworkmouse_getRaceState()) {
    case 0:
        if (flag_getValue(FLAG_504_PROGRESS_CANARY_MARY_IN_CCL) == 0) {
            func_80103140(actor, 0x8A1, ((u16**)actor)[0][0xB]);
        }
        break;
    case 1:
        if (actor->unk64_19) {
            sp24->unk0.shorts.unk0 = _glsplinefind_getIndexFromActorId(0x314, actor->position);
        } else {
            sp24->unk0.shorts.unk0 = _glsplinefind_getIndexFromActorId(0x313, actor->position);
        }
        actor_startPath(actor, (s16)sp24->unk0.shorts.unk0, CLOCKWORK_DATA(actor)->unkC, 0);
        chclockworkmouse_followPath(actor);
        break;
    case 2:
        if (actor->unk64_19) {
            prop = _nodeprop_findByActorIdAndActorPosition(PROP_201_CHEATOPAGE_SPAWN, actor);
        } else {
            prop = _nodeprop_findByActorIdAndActorPosition(PROP_1F6_JIGGY_SPAWN, actor);
        }
        ml_vec3s_to_vec3f(&sp24->unk114, prop->position);
        if ((actor->unk64_19) && (chclockworkmouse_getRaceResult() == 2)) {
            func_80103140(actor, 0x8A1, ((u16**)actor)[0][0xB]);
        }
        break;
    }
    func_80108B04(actor, 0);
}

void chclockworkmouse_draw(Actor* actor) {
    Unk80100094* sp3C;
    s32 sp38;
    f32 sp2C[3];
    f32 sp1C[4];

    sp3C = ((Unk80100094 *)actor_getAdditionalMem(actor, 0));
    sp38 = subaddietaxi_newBoneTransform();
    actor_preDraw(actor);
    func_800DF41C(sp38);
    ml_vec3f_assign_value(sp2C, -70.0f, 0.0f, 0.0f);
    ml_quat_fromEulerYXZ(sp1C, sp2C);
    boneTransformList_setRotation(sp38, 0x5C, sp1C);
    ml_vec3f_assign_value(sp2C, 0.0f, sp3C->unk8, 0.0f);
    ml_quat_fromEulerYXZ(sp1C, sp2C);
    boneTransformList_setRotation(sp38, 0x5D, sp1C);
}

void chclockworkmouse_startDialogue(Actor *actor, s32 arg1, s32 arg2) {
    arg2 |= 4;
    _subaddiedialog_show(actor->marker, arg1, arg2, actor->position, 0x36);
    actor->unk74_30 = 1;
}

void chclockworkmouse_setCameraTarget(Actor *actor, s32 arg1) {
    f32 sp1C[3];

    ml_vec3f_copy(sp1C, actor->position);
    sp1C[1] += 75.0f;
    if ((arg1 == 0x47) || (arg1 == 0x4B)) {
        _capod_entrypoint_19(sp1C);
    }
} 

s32 chclockworkmouse_updateEvent(Actor* actor, s32 arg1, s32 arg2) {
    Actor* sp1C;
    s32 sp18;

    switch (arg1) {
    case EVENT_1F_ACTOR_ONSCREEN:
        chclockworkmouse_draw(actor);
        break;
    case 0xE:
        chclockworkmouse_setCameraTarget(actorList_getFromMarker(actor->unk3C), arg2);
        return 3;
    case 0xB:
        sp1C = actorList_getFromMarker(actor->unk3C);
        sp18 = 0;
        switch (arg2) {
        case 23:
            sp18 = 0x142B;
            break;
        case 25:
            sp18 = 0x142F;
            break;
        }
        if (sp18 != 0) {
            chclockworkmouse_updateCamera(actor, sp1C, 2, 1);
            chclockworkmouse_startDialogue(sp1C, sp18, 0xB);
        }
        return 4;
    case 0x3D:
        chclockworkmouse_spawnPartner(actor);
        break;
    default:
        return 0;
    }
    return 1;
}

void chclockworkmouse_drawTrail(Actor* actor, GraphicsBuffers* buf) {
    Unk80100094* temp_s4;
    f32 sp50[3];
    ImageStruct *imageStruct;
    s32 var_s0;

    actor_drawWithOnscreenEvent(actor,buf);
    if (actor->unk7C_12) {
        imageStruct = asset_load(ASSET_9E2_GOLD_SPARKLE);
        temp_s4 = ((Unk80100094 *)actor_getAdditionalMem(actor, 0));
        draw_setRenderMode(2);
        draw_setImageRenderState(buf, imageStruct);
        for (var_s0 = 0; var_s0 < 10; var_s0++) {
            if (temp_s4->unkF0[var_s0] == 2) {
                ml_vec3f_assign_value(sp50, temp_s4->unkAC[var_s0], temp_s4->unkAC[var_s0], temp_s4->unkAC[var_s0]);
                draw_drawImageAtPosition(buf, 0, 0, &temp_s4->unkC.vecs[var_s0], sp50, 0xFF);
            }
        }
        draw_finishImage(buf);
    }
}

ActorData *chclockworkmouse_getActorData(void) {
    return &D_80803E48_chclockworkmouse;
}

void chclockworkmouse_updateSound(Actor* actor) {
    Unk80100094* sp2C;
    s32 pad;

    sp2C = ((Unk80100094 *)actor_getAdditionalMem(actor, 0));
    sp2C->unk0.f = (f32) (sp2C->unk0.f - time_getDelta());
    switch (actor_getAnimIndex(actor)) {
    case 0x7D:
        _subaddieaudioquick_playAtAnimTime(actor, actor->position, (u32 *)&D_80803964_chclockworkmouse, 0.1f);
        if ((sp2C->unk0.f <= 0.0f) && (rand_percentChance(0.03f) != 0) && (func_800C0638() == 0)) {
            _subaddieaudioquick_playSound(actor, actor->position, &D_80803950_chclockworkmouse);
            sp2C->unk0.f = 1.5f;
            return;
        }
    default:
        return;
    case 0x89:
        _subaddieaudioquick_playAtAnimTimes(actor, actor->position, (u32 *)&D_80803964_chclockworkmouse, (u32 *)&D_80803E90_chclockworkmouse);
        return;
    case 0x8A:
        _subaddieaudioquick_playAtAnimTimes(actor, actor->position, (u32 *)&D_80803964_chclockworkmouse, (u32 *)&D_80803E9C_chclockworkmouse);
        return;
    case 0x85:
        _subaddieaudioquick_playAtAnimTimes(actor, actor->position, (u32 *)&D_80803978_chclockworkmouse, (u32 *)&D_80803EB0_chclockworkmouse);
        return;
    case 0x80:
        _subaddieaudioquick_playAtAnimTimes(actor, actor->position, (u32 *)&D_80803964_chclockworkmouse, (u32 *)&D_80803EBC_chclockworkmouse);
        _subaddieaudioquick_playAtAnimTime(actor, actor->position, (u32 *)&D_80803978_chclockworkmouse, 0.9f);
        break;
    }
}

void chclockworkmouse_initRace(Actor* actor) {
    s32 pad[2];
    f32 sp2C;
    Unk80100094* sp28;

    sp28 = ((Unk80100094 *)actor_getAdditionalMem(actor, 0));
    actor->unk64_19 = collectable_isSpawned(0x4A, 1);
    switch (chclockworkmouse_getRaceStage(actor)) {
    case 0:
        break;
    case 1:
        if (actor->unk64_19) {
            sp28->unkC.shorts[0] = _glsplinefind_getIndexFromActorId(0x385, &sp2C);
        } else {
            sp28->unkC.shorts[0] = _glsplinefind_getIndexFromActorId(0x384, &sp2C);
        }
        chclockworkmouse_setRaceResult(0);
        chclockworkmouse_updatePairedState(actor, 5);
        break;
    case 2:
        chclockworkmouse_updatePairedState(actor, 0xF);
        if (actor->unk64_19) {
            sp28->unkC.shorts[0] = _glsplinefind_getIndexFromActorId(0x389, &sp2C);
        }
        chclockworkmouse_advanceRaceStage(actor);
        break;
    }
    if ((collectable_isSpawned(4, 4) != 0) && (flag_getValue(FLAG_504_PROGRESS_CANARY_MARY_IN_CCL) == 0)) {
        sp28->unkC.shorts[0] = _glsplinefind_getIndexFromActorId(0x388, actor->position);
        actor_startPath(actor, (s16)sp28->unkC.shorts[0], CLOCKWORK_DATA(actor)->unkC, 0);
        if (_glcutDll_isCutsceneActive(0x55) != 0) {
            chclockworkmouse_updatePairedState(actor, 0x14);
        } else {
            chclockworkmouse_updatePairedState(actor, 0x13);
        }
    }
    _suexpression_initActorData(actor, 1, 0x36);
    _suexpression_setGazeAngleLimits(actor_getAdditionalMem(actor, 1), 45.0f, 15.0f);
}

void chclockworkmouse_freeExpression(Actor *actor) {
    if (actor->unk70_10 == 0x10) {
        activePlayer_checkInterrupt(0x28);
    }
    if (actor_getAdditionalMem(actor, 1) != NULL) {
        _suexpression_free(actor, 1);
    }
}

void chclockworkmouse_updatePathSpeed(Actor* actor) {
    Unk80100094* temp_s1;
    f32 sp20;
    f32 f2;

    sp20 = 0.1f;
    temp_s1 = ((Unk80100094 *)actor_getAdditionalMem(actor, 0));
    actor_setPathSpeed(actor, CLOCKWORK_DATA(actor)->unkC * 10.0f);
    func_80105834(actor);
    f2 = (CLOCKWORK_DATA(actor)->unkC * ml_balancedNormalizeAngle_diff_f(actor->rotation[1], temp_s1->unk4) * 0.5f);
    temp_s1->unk8 = (f2 - temp_s1->unk8) * 0.02f;
    actor->rotation[2] = temp_s1->unk8;
    temp_s1->unk4 = actor->rotation[1];
    if (temp_s1->unkC.bytes[2] == 0) {
        sp20 = 1.0f;
        temp_s1->unkC.bytes[2] = 1;
    }
    actor->rotation[0] += ml_balancedNormalizeAngle_diff_f(actor->unk50 * 0.1f, actor->rotation[0]) * sp20;
    actor->rotation[1] += ml_balancedNormalizeAngle_diff_f(actor->unk54, actor->rotation[1]) * sp20;
}

void chclockworkmouse_updatePartnerState(Actor* actor, s32 arg1) {
    Actor* sp2C;
    Unk80100094* sp28;
    s32 sp24;
    s32 sp20;
    s32 temp_v0;
    u16 temp_a1;
    u32 temp_t1;
    u32 temp_t6;
    u8 var_a1;
    u8 var_a1_2;

    sp2C = actorList_getFromMarker(actor->unk3C);
    sp28 = ((Unk80100094 *)actor_getAdditionalMem(actor, 0));
    switch (actor->unk70_10) {
    case 19:
        actor->unk64_16 = 1;
        break;
    case 23:
        chclockworkmouse_stopCamera(sp2C);
        break;
    case 15:
        func_80090708(0);
        break;
    }
    func_80102424(actor, arg1);
    switch (actor->unk70_10) {
    case 19:
        actor->unk64_16 = 0;
        break;
    case 20:
        flag_setValueTrue(FLAG_504_PROGRESS_CANARY_MARY_IN_CCL);
        CLOCKWORK_DATA(actor)->unkC = 40.0f;
        chclockworkmouse_switchCamera(sp2C, 0x47, 0x20B0, actor->marker);
        break;
    case 23:
        actor->unk58 = 1.0f;
        break;
    case 5:
        chclockworkmouse_startFixedCamera(sp2C, 4, 5, sp2C->marker);
        chclockworkmouse_startDialogue(actor, 0xCEC, 3);
        actor_startPath(actor, sp28->unkC.shorts[0], CLOCKWORK_DATA(actor)->unkC, 0);
        break;
    case 6:
        func_800FDC28(0x13);
        if (actor->unk64_19) {
            CLOCKWORK_DATA(actor)->unkC = 55.0f;
        } else {
            CLOCKWORK_DATA(actor)->unkC = 35.0f;
        }
        break;
    case 7:
        chclockworkmouse_setRaceResult(2);
        activePlayer_setControlsLocked(1);
        break;
    case 8:
        if (actor_getPathProgress(actor) < 0.93f) {
            chclockworkmouse_setSplineCamera(sp2C, actor->unk64_19 ? 4 : 2, 4);
        } else {
            chclockworkmouse_startFixedCamera(sp2C, 5, 5, actor->marker);
        }
        break;
    case 9:
        chclockworkmouse_setRaceResult(1);
        break;
    case 10:
        if (actor_getPathProgress(sp2C) < 0.93f) {
            chclockworkmouse_setSplineCamera(sp2C, actor->unk64_19 ? 3 : 1, 4);
        } else {
            chclockworkmouse_startFixedCamera(sp2C, 5, 5, sp2C->marker);
        }
        break;
    case 14:
        actor->unk58 = 0.5f;
        break;
    case 16:
        if (collectable_isSpawned(0x4A, 1) != 0) {
            sp24 = 0x142D;
        } else {
            sp24 = 0x1429;
        }
        chclockworkmouse_updateCamera(sp2C, actor, 3, 1);
        chclockworkmouse_startDialogue(actor, sp24, 3);
        func_800FDC28(0);
        soundEffect_play(0x17);
        break;
    case 15:
        sp20 = 0;
        activePlayer_setControlsLocked(0);
        activePlayer_setControlStateAtPosition(1, actor->position);
        chclockworkmouse_updateCamera(sp2C, actor, 2, 1);
        temp_v0 = chclockworkmouse_getRaceResult();
        switch (temp_v0) {                          /* switch 2; irregular */
        case 1:                                     /* switch 2 */
            if (collectable_isSpawned(0x4A, 1) != 0) {
                sp20 = 0x142C;
            } else {
                sp20 = 0x1428;
            }
            break;
        case 2:                                     /* switch 2 */
            if (collectable_isSpawned(0x4A, 1) != 0) {
                sp20 = 0x142E;
            } else {
                sp20 = 0x142A;
            }
            break;
        }
        chclockworkmouse_startDialogue(actor, sp20, 0xB);
        break;
    case 18:
        CLOCKWORK_DATA(actor)->unkC = 40.0f;
        actor_startPath(actor, (s16)sp28->unkC.shorts[0], 40.0f, 0);
        chclockworkmouse_updatePathSpeed(actor);
        chclockworkmouse_switchCamera(sp2C, 0x4B, 0x20B0, actor->marker);
        break;
    }
    chclockworkmouse_setCollision(actor);
}

void chclockworkmouse_updatePairedState(Actor *actor, s32 arg1) {
    Actor *sp1C;

    sp1C = actorList_getFromMarker(actor->unk3C);
    chclockworkmouse_updatePartnerState(actor, arg1);
    chclockworkmouse_setState(sp1C, arg1);
}

void chclockworkmouse_updateRacePacing(Actor* actor, Actor* arg1) {
    f32 sp1C;
    f32 sp18;
    f32 temp_f0;
    f32 var_f2;
    u32 temp_v0;

    if (arg1->unk7C_0) {
        sp1C = actor_getPathProgress(arg1);
    } else {
        sp1C = 1.0f;
    }
    sp1C = sp1C;
    sp18 = actor_getPathProgress(actor);
    temp_f0 = time_getDelta();
    temp_v0 = actor->unk64_19;
    if (sp1C <= (sp18 - 0.099990845f)) {
        chclockworkmouse_updatePairedState(actor, 0x10);
        return;
    }
    if (temp_v0 != 0) {
        var_f2 = 0.004989624f;
    } else {
        var_f2 = 0.009994507f;
    }
    if (sp1C <= (sp18 - var_f2)) {
        if (temp_v0 != 0) {
            sp18 = 185.0f;
        } else {
            sp18 = 165.0f;
        }
        if (temp_v0 != 0) {
            var_f2 = 15.0f;
        } else {
            var_f2 = 25.0f;
        }
        if ((sp18 - var_f2) < CLOCKWORK_DATA(actor)->unkC) {
            if (temp_v0 != 0) {
                var_f2 = 65.0f;
            } else {
                var_f2 = 45.0f;
            }
            CLOCKWORK_DATA(actor)->unkC -= (var_f2 * temp_f0);
        }
        return;
    }

    if (temp_v0 != 0) {
        var_f2 = 0.004989624f;
    } else {
        var_f2 = 0.019989014f;
    }
    if ((var_f2 + sp18) <= sp1C) {
        if (temp_v0 != 0) {
            sp18 = 185.0f;
        } else {
            sp18 = 165.0f;
        }
        if (CLOCKWORK_DATA(actor)->unkC < (15.0f + sp18)) {
            if (temp_v0 != 0) {
                var_f2 = 65.0f;
            } else {
                var_f2 = 45.0f;
            }
            CLOCKWORK_DATA(actor)->unkC += (var_f2 * temp_f0);
        }
    } else {
        if (temp_v0 != 0) {
            var_f2 = 185.0f;
        } else {
            var_f2 = 165.0f;
        }
        if (CLOCKWORK_DATA(actor)->unkC < var_f2) {
            if (temp_v0 != 0) {
                var_f2 = 65.0f;
            } else {
                var_f2 = 45.0f;
            }
            CLOCKWORK_DATA(actor)->unkC += (var_f2 * temp_f0);
        }
    }
}

s32 chclockworkmouse_isGrounded(Actor* actor) {
    s32 pad;
    f32 sp38[3];
    f32 sp2C[3];
    f32 sp20[3];
    f32 sp1C;

    sp1C = time_getDelta();
    ml_vec3f_copy(sp38, actor->position);
    sp38[1] += 50.0f;
    ml_vec3f_copy(sp2C, actor->position);
    sp2C[1] -= 50.0f;
    if (mapModel_checkFloorCollision(sp38, sp2C, sp20, 0x20020) == 0 || sp2C[1] < actor->position[1]) {
        actor->position[1] -= 250.0f * sp1C;
        return 0;
    }
    return 1;
}

void chclockworkmouse_updateYaw(Actor* actor) {
    f32 sp24;
    f32 sp20;

    actor->unk54 = func_8010CD28(actor);
    sp24 = ml_balancedNormalizeAngle_diff_f(actor->rotation[1], actor->unk54);
    if ((sp24 < -10.0f) || (sp24 > 10.0f)) {
        sp20 = actor_getAnimTimer(actor);
        switch (actor_getAnimIndex(actor)) {
        case 0x80:
            if ((sp20 > 0.75f) && (sp20 < 0.88f)) {
                actor_turnToIdealYaw(actor, 6.0f);
                return;
            }
            break;
        case 0x85:
            if (((sp20 > 0.76f) && (sp20 < 0.99f)) || ((sp20 > 0.25f) && (sp20 < 0.51f))) {
                actor->rotation[1] += sp24 > 0.0f ? -6.0f : 6.0f;
            }
            break;
        }
    }
}

void chclockworkmouse_deflectPlayer(Actor *actor) {
    _sudeflect_updateCylinderCollisions(actor->position, 180.0f, 0.0f, 65.0f, 0x1E);
}

void chclockworkmouse_updatePathEnd(Actor *actor, Actor *actor2) {
    Unk80100094 *sp1C;

    sp1C = (Unk80100094 *)actor_getAdditionalMem(actor2, 0);
    if (actor_hasPassedPathProgress(actor2, 0.94f) != 0) {
        sp1C->unkFE = 0;
        chclockworkmouse_startFixedCamera(actor2, 5, 5, actor2->marker);
    }
}

void chclockworkmouse_updateLinkedPathEnd(Actor *actor, Actor *actor2) {
    Unk80100094 *sp1C;

    sp1C = (Unk80100094 *)actor_getAdditionalMem(actor2, 0);
    if (actor_hasPassedPathProgress(actor, 0.94f) != 0) {
        sp1C->unkFE = 0;
        chclockworkmouse_startFixedCamera(actor2, 5, 5, actor->marker);
    }
}

void chclockworkmouse_updateState(Actor* arg0) {
    Actor* sp34;
    Unk80100094* sp30;
    f32 sp2C;

    sp34 = actorList_getFromMarker(arg0->unk3C);
    sp30 = (Unk80100094 *)actor_getAdditionalMem(sp34, 0);
    sp2C = time_getDelta();
    _suexpression_update(actor_getAdditionalMem(arg0, 1), arg0->marker, 0);
    switch (arg0->unk70_10) {
    case 20:
        chclockworkmouse_updatePathSpeed(arg0);
        if (actor_isAtPathEnd(arg0) != 0) {
            actor_removePathState(arg0);
            chclockworkmouse_updatePairedState(arg0, 0x15);
        }
        break;
    case 21:
        if ((chclockworkmouse_isGrounded(arg0) != 0) && (actor_isAnimAt(arg0, 0.999f) != 0)) {
            chclockworkmouse_updatePairedState(arg0, 0x16);
        }
        break;
    case 22:
        if (actor_isAnimStopped(arg0) != 0) {
            chclockworkmouse_updatePairedState(arg0, 0x17);
        }
        break;
    case 23:
        if (arg0->unk58 > 0.0f) {
            arg0->unk58 -= sp2C;
        } else if (_glcutDll_isCutsceneActive(0x55) != 0) {
            _glcutDll_finishMapTransition();
        } else {
            chclockworkmouse_updatePairedState(arg0, 0x11);
        }
        break;
    case 17:
        chclockworkmouse_deflectPlayer(arg0);
        chclockworkmouse_updateYaw(arg0);
        if (flag_getValue(FLAG_42B_UNK) != 0) 
        {
            chclockworkmouse_updatePairedState(arg0, 2);
        } else if (!(arg0->unk74_30) && (activePlayer_includedInTransformMask(ALLOW_BK) != 0) && (_subaddiedialog_canStartAtYaw(arg0->position, arg0->rotation[1], 0xC8, 0x46, 6) != 0)) {
            flag_setValueTrue(FLAG_42B_UNK);
            chclockworkmouse_updateCamera(sp34, arg0, 2, 0);
            chclockworkmouse_startDialogue(arg0, 0x1426, 0xB);
        }
        break;
    case 2:
        chclockworkmouse_deflectPlayer(arg0);
        chclockworkmouse_updateYaw(arg0);
        if (!arg0->unk74_30 && (activePlayer_includedInTransformMask(ALLOW_BK) != 0) && (_subaddiedialog_isPlayerPressingChoiceButton(arg0->position, arg0->rotation[1], 0xC8, 0x46, 6) != 0)) {
            chclockworkmouse_startDialogue(arg0, arg0->unk64_19 ? 0x1436 : 0x1427 , 0xB);
        }
        break;
    case 5:
        chclockworkmouse_updateYaw(arg0);
        chclockworkmouse_deflectPlayer(arg0);
        chclockworkmouse_updatePathSpeed(arg0);
        break;
    case 6:
        chclockworkmouse_updateRacePacing(arg0, sp34);
        chclockworkmouse_updatePathSpeed(arg0);
        if (actor_hasPassedPathProgress(sp34, 0.05f) != 0) {
            sp30->unkFE = 1;
            chclockworkmouse_setSplineCamera(sp34, sp34->unk64_19 ? 3 : 1, 4);
        }
        chclockworkmouse_updatePathEnd(arg0, sp34);
        if (actor_isAtPathEnd(arg0) != 0) {
            chclockworkmouse_updatePairedState(arg0, 9);
        }
        break;
    case 7:
        chclockworkmouse_updateRacePacing(arg0, sp34);
        chclockworkmouse_updatePathSpeed(arg0);
        chclockworkmouse_updateLinkedPathEnd(arg0, sp34);
        if (activePlayer_isStable() != 0) {
            chclockworkmouse_updatePairedState(arg0, 8);
        }
        if (actor_isAtPathEnd(arg0) != 0) {
            chclockworkmouse_updatePairedState(arg0, 0xC);
        }
        break;
    case 8:
        chclockworkmouse_updateRacePacing(arg0, sp34);
        chclockworkmouse_updatePathSpeed(arg0);
        chclockworkmouse_updateLinkedPathEnd(arg0, sp34);
        if (actor_isAtPathEnd(arg0) != 0) {
            chclockworkmouse_updatePairedState(arg0, 0xC);
        }
        break;
    case 9:
        chclockworkmouse_updatePathEnd(arg0, sp34);
        if (actor_isAtPathEnd(sp34) != 0) {
            chclockworkmouse_updateLaunch(sp34);
        }
        if ((chclockworkmouse_isGrounded(arg0) != 0) && (actor_isAnimAt(arg0, 0.999f) != 0)) {
            chclockworkmouse_updatePairedState(arg0, 0xA);
        }
        break;
    case 10:
        chclockworkmouse_updatePathEnd(arg0, sp34);
        chclockworkmouse_deflectPlayer(arg0);
        if (actor_isAtPathEnd(sp34) != 0) {
            chclockworkmouse_updateLaunch(sp34);
        }
        if (actor_isAnimStopped(arg0) != 0) {
            chclockworkmouse_updatePairedState(arg0, 0xB);
        }
        break;
    case 11:
        chclockworkmouse_updatePathEnd(arg0, sp34);
        chclockworkmouse_deflectPlayer(arg0);
        chclockworkmouse_updateYaw(arg0);
        if (actor_isAtPathEnd(sp34) != 0) {
            chclockworkmouse_updateLaunch(sp34);
            chclockworkmouse_updatePairedState(arg0, 0xE);
        }
        break;
    case 12:
        if ((chclockworkmouse_isGrounded(arg0) != 0) && (actor_isAnimAt(arg0, 0.999f) != 0)) {
            chclockworkmouse_updatePairedState(arg0, 0xD);
        }
        break;
    case 13:
        chclockworkmouse_deflectPlayer(arg0);
        if (actor_isAnimStopped(arg0) != 0) {
            chclockworkmouse_updatePairedState(arg0, 0xE);
        }
        break;
    case 14:
        if (arg0->unk58 > 0.0f) {
            arg0->unk58 -= sp2C;
        } else {
            chclockworkmouse_advanceRaceStage(arg0);
        }
        break;
    case 15:
        chclockworkmouse_updateYaw(arg0);
        chclockworkmouse_deflectPlayer(arg0);
        break;
    case 18:
        if (CLOCKWORK_DATA(arg0)->unkC < 150.0f) {
            CLOCKWORK_DATA(arg0)->unkC += 50.0f * sp2C;
        }
        chclockworkmouse_updatePathSpeed(arg0);
        if (actor_isAtPathEnd(arg0) != 0) {
            actor_removePathState(arg0);
            chclockworkmouse_stopCamera(sp34);
            sp34->unk3C = 0;
            actor_mark_delete(arg0);
        }
        break;
    }
    chclockworkmouse_updateSound(arg0);
    switch (sp30->unkFB) {
        case 2:
        case 4:
            chclockworkmouse_updatePathEvents(sp34);
            chclockworkmouse_updateSpline(sp34);
            break;
    }
}

s32 chclockworkmouse_updateCollectibleEvent(Actor* actor, s32 arg1, s32 arg2) {
    s16 *new_var;
    s32 pad;
    Actor* sp28;
    Actor* temp_a2;
    Unk80100094* temp_t0;

    new_var = (s16 *) &arg2;
    switch (arg1) {
    case 14:
        chclockworkmouse_setCameraTarget(actor, arg2);
        return 3;
    case 47:
        temp_t0 = (Unk80100094 *)actor_getAdditionalMem(actorList_getFromMarker(actor->unk3C), 0);
        switch (*new_var) {
        case 0x142A:
            collectable_spawnItem(0x4A, 1, &temp_t0->unk114, 1, actor->marker);
            break;
        case 0x142E:
            collectable_spawnItem(0x16, 4, &temp_t0->unk114, 1, actor->marker);
            break;
        }
        break;
    case 13:
        sp28 = actorList_getFromMarker(actor->unk3C);
        switch (*((s32 *)new_var) & 0xFFFF) {
        case 1:
            chclockworkmouse_switchCamera(sp28, 0x17, 0x2000, event_getPointerArg());
            break;
        case 4:
            chclockworkmouse_switchCamera(sp28, 0x19, 0x2000, event_getPointerArg());
            break;
        }
        break;
    case 46:
        temp_a2 = actorList_getFromMarker(actor->unk3C);
        switch (*new_var) {
        case 0x1426:
            chclockworkmouse_stopCamera(temp_a2);
            chclockworkmouse_updatePairedState(actor, 2);
            break;
        case 0xCEC:
            chclockworkmouse_updatePairedState(actor, 6);
            break;
        case 0x1429:
        case 0x142D:
            chclockworkmouse_setRaceStage(actor, 0);
            chclockworkmouse_startRaceResult(actor);
            activePlayer_checkInterrupt(0x28);
            break;
        case 0x1428:
            chclockworkmouse_stopCamera(temp_a2);
            chclockworkmouse_updatePairedState(actor, 2);
            break;
        case 0x142C:
            chclockworkmouse_stopCamera(temp_a2);
            chclockworkmouse_updatePairedState(actor, 2);
            break;
        case 0x142B:
            chclockworkmouse_stopCamera(temp_a2);
            chclockworkmouse_updatePairedState(actor, 2);
            actor->unk64_19 = 1;
            temp_a2->unk64_19 = 1;
            break;
        case 0x142F:
            chclockworkmouse_stopCamera(temp_a2);
            chclockworkmouse_updatePairedState(actor, 0x12);
            break;
        }
        actor->unk74_30 = 0;
        break;
        case 0x52:
        
        if (actor_getAnimIndex(actor) == 0x7D) {
            _gcdialogcamera_setScaledView(D_80803ED0_chclockworkmouse, actor->scale);
        } else {
            _gcdialogcamera_setScaledView(D_80803EE0_chclockworkmouse, actor->scale);
        }
        return 1;
    case 11:
        if ((arg2 == 0x1F) && (actor->unk70_10 == 0x13)) {
            _capod_entrypoint_14();
            chclockworkmouse_updatePairedState(actor, 0x14);
            return 4;
        }
        return 3;
    case 31:
        actor_preDraw(actor);
        modelRender_setAppendageVisibility(3, 0);
        break;
    default:
        return 0;
    }
    return 1;
}

void chclockworkmouse_drawActor(Actor* actor, GraphicsBuffers* buf) {
    actor_drawWithOnscreenEvent(actor,buf);
}

ActorData *chclockworkmouse_getPartnerActorData(void) {
    return &D_80803EF0_chclockworkmouse;
}
