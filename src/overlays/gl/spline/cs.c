#include "gl/spline.h"
#include "gameflags.h"

s32 collectable_getCollected(s32);
Actor *_subaddiefind_findActorBySplineId(s32);
s32 _glsplinefuncs_findNode(s32, s32 *, f32 *, f32[3], s32, f32 *, f32 *);
void _chbaddiesetup_addCallbackWithThreeArgs(void *, s32, s32, s32);
void _chintrotext_queueText(s32, s32, s32, s32);
void *_gccubesearch_findPropAndCubeByActorId(s32, s32);
void _glsplinecs_entrypoint_0(s32, s32, s32);
void _glsplinefuncs_spawnAtNode(s32, s32, s32);
void _gspropctrl_getShortPosition(void *, s16[3]);
s32 _seqdat_getAnimationIndex(s32, s32);
s32 _seqdefine_getFlagId(s32);
void _subaddiefade_setAlpha(Actor *, s32);
Actor *actorList_getFromMarker(ActorMarker *);
void actorMarker_mark_delete(ActorMarker *);
void *actor_getAnimCtrl(Actor *);
void anctrl_reset(void *);
void anctrl_setDuration(void *, f32);
void anctrl_setIndex(void *, s32);
void anctrl_setPlaybackType(void *, s32);
void anctrl_start(void *);
void *asset_load(s32);
void flag_setValue(s32, s32);
void flag_setValueTrue(s32);
void anctrl_setAnimTimer(void *, f32);
void anctrl_setDirection(void *, s32);
void anctrl_setTransitionDuration(void *, f32);
s32 activePlayer_getCameraIndex(void);
void func_80090708(s32);
void activePlayer_setStateFlag(s32);
void camera_setActivePlayerMode(s32);
void func_800C04C8(s32, s32, s32, s32, void (*)(s32, s32, s32));
f32 spline_getSpeed(void *, f32, f32);
void spline_setCatmullRomEnabled(void *, s32);
f32 spline_getSpeedForDuration(s32, f32, s32);
void spline_setPathFacingMode(Actor *, s32);
void *actor_newOwnAnimCtrl(Actor *);
void func_80105BE0(Actor *, s32);
void func_8010FD38(s32, f32);

void glsplinecs_entrypoint_0(s32 arg0, s32 arg1, s32 arg2) {
    collectable_getCollected(1);
}

void glsplinecs_setFacing(SplineContext *context, Actor *actor, s32 angles) {
    SplinePath *path = actor_getPathState(actor);

    path->startYaw = actor->rotation[1];
    path->endYaw = (angles >> 16) & 0xFFFF;
    path->startPitch = actor->rotation[0];
    path->endPitch = angles & 0xFFFF;
    actor->unk54 = path->startYaw;
    actor->unk50 = path->startPitch;
}

void glsplinecs_setTiming(SplineContext *context, Actor *actor, s32 length, s32 change, s32 *script) {
    SplinePath *path;

    path = actor_getPathState(actor);
    path->unk44_29 = change;
    if (*script == 0x10006) {
        path->startTime = path->unkC;
        path->endTime = length / 4000000.0f;
        path->unk44_31 = FALSE;
    } else if (*script == 0x10005) {
        path->startTime = context->time;
        path->endTime = script[path->scriptIndex] + context->time;
        path->unk44_31 = TRUE;
    }
}

void glsplinecs_setSpeed(SplineContext *context, Actor *actor, s32 time, s32 duration) {
    SplinePath *path;

    path = actor_getPathState(actor);
    path->startSpeed = path->speed;
    path->endSpeed = spline_getSpeed(spline_get(path->spline), time / 4000000.0f, 1.0f) / (duration * 0.25f);
}

void *glsplinecs_getAnimCtrl(Actor *actor) {
    void *anim = actor_getAnimCtrl(actor);
    if (anim == NULL) {
        anim = actor_newOwnAnimCtrl(actor);
        anctrl_reset(anim);
    }
    return anim;
}

// Argument of the current script command
#define SCRIPT_ARG (script[path->scriptIndex + 1] & 0xFFFF)

// Runs the commands of the actor's script that are due. script[0] is the clock: 0x10005 time, 0x10006 position on the spline.
void glsplinecs_updateScript(SplineContext *context, Actor *actor) {
    SplinePath *path;
    s32 *script;
    Actor *other;
    SplinePath *otherPath;
    s32 pad[4];
    f32 volume;
    s32 spline;
    f32 time;
    f32 position[3];
    f32 yaw;
    f32 pitch;

    path = actor_getPathState(actor);
    script = (s32 *) ((s32) asset_load(context->scriptAsset) + context->scriptOffsets[path->scriptId - 1]);
    if (path->scriptIndex == 0) {
        path->scriptIndex = 1;
    }
    if (path->unk20 == 0.0f && path->unk24_9 == 0 && path->unk28_7 == 0 && path->unk28_18 == 0 && !(path->unk2C > 0.0f)) {
        if (path->unk8 != 0.0f) {
            if (script[0] == 0x10005) {
                path->scriptStart = context->time - path->unk8;
            }
            path->unk8 = 0;
        }
        while (script[path->scriptIndex + 1] != 2
            && ((script[0] == 0x10005 && script[path->scriptIndex] <= context->time - path->scriptStart)
                || (script[0] == 0x10006 && script[path->scriptIndex] / 4000000.0f <= path->unkC))
            && path->unk20 == 0.0f && path->unk24_9 == 0 && path->unk28_7 == 0 && path->unk28_18 == 0 && !(path->unk2C > 0.0f)) {
            switch (script[path->scriptIndex + 1] >> 16) {
                case 0x9:
                    spline_setPathFacingMode(actor, SCRIPT_ARG);
                    break;
                case 0x7:
                    if (!path->unk24_13 && path->unk28_0 == 0 && path->target == 0 && path->unk24_15) {
                        actor->unk54 = SCRIPT_ARG;
                    }
                    break;
                case 0x8:
                    if (!path->unk24_13 && path->unk28_0 == 0 && path->target == 0 && path->unk24_14) {
                        actor->unk50 = SCRIPT_ARG;
                    }
                    break;
                case 0xE:
                    {
                        void *anim = glsplinecs_getAnimCtrl(actor);
                        path->animDuration = script[path->scriptIndex + 2] / 4000000.0f;
                        path->animIndex = _seqdat_getAnimationIndex(SCRIPT_ARG, 0);
                        anctrl_setIndex(anim, path->animIndex);
                        anctrl_setDuration(anim, path->animDuration);
                        anctrl_setDirection(anim, 1);
                        anctrl_start(anim);
                        anctrl_setAnimTimer(anim, 0.00001f);
                        path->scriptIndex++;
                    }
                    break;
                case 0xF:
                    {
                        void *anim = glsplinecs_getAnimCtrl(actor);
                        f32 position = script[path->scriptIndex + 2] / 4000000.0f;

                        anctrl_setTransitionDuration(anim, position);
                        path->scriptIndex++;
                    }
                    break;
                case 0x10:
                    anctrl_setPlaybackType(glsplinecs_getAnimCtrl(actor), 1);
                    break;
                case 0x11:
                    anctrl_setPlaybackType(glsplinecs_getAnimCtrl(actor), 2);
                    break;
                case 0x30:
                    actor->unk64_19 = SCRIPT_ARG;
                    break;
                case 0x38:
                    func_80105BE0(actor, SCRIPT_ARG);
                    break;
                case 0x36:
                    actor->unk7A_9 = SCRIPT_ARG;
                    break;
                case 0x37:
                    actor->unk74_0 = SCRIPT_ARG;
                    break;
                case 0x35:
                    volume = 0;
                    if (SCRIPT_ARG != 0) {
                        volume = 5.0f;
                    }
                    func_8010FD38(activePlayer_getCameraIndex(), volume);
                    break;
                case 0x34:
                    flag_setValueTrue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG);
                    break;
                case 0x12:
                    path->speed = spline_getSpeedForDuration(path->spline, path->unkC, SCRIPT_ARG);
                    break;
                case 0x15:
                    _glsplinefuncs_findNode(SCRIPT_ARG, &spline, &time, position, path->spline, &yaw, &pitch);
                    path->spline = spline;
                    path->unkC = time;
                    actor->position[0] = position[0];
                    actor->position[1] = position[1];
                    actor->position[2] = position[2];
                    break;
                case 0x28:
                    {
                        s32 raw = SCRIPT_ARG;
                        s32 speed = (raw & 0x8000) ? raw | 0xFFFF0000 : raw;
                        raw = (speed >= 0) ? speed : -speed;
                        if (raw) {
                        }
                        if (raw) {
                        }
                        if (speed < 0) {
                            actor->unk79_0 = 2;
                        } else {
                            s32 turn;
                            s32 k = turn = (speed > 0) ? 1 : 0;
                            if (speed) {
                            }
                            if (k) {
                            }
                            actor->unk79_0 = turn;
                        }

                        if (raw != 0) {
                            actor->actorDataf[0] = raw * 0.25f;
                        } else {
                            actor->actorDataf[0] = 0;
                        }
                        actor->actorDataf[1] = 0;
                    }
                    break;
                case 0x31:
                    _subaddiefade_setAlpha(actor, SCRIPT_ARG);
                    break;
                case 0x29:
                    func_800C04C8(SCRIPT_ARG, (script[path->scriptIndex + 2] >> 24) & 0x3F, script[path->scriptIndex + 2] & 0xFFFF, (script[path->scriptIndex + 2] >> 16) & 0xF, _glsplinecs_entrypoint_0);
                    path->scriptIndex++;
                    break;
                case 0x1B:
                    flag_setValue(_seqdefine_getFlagId(SCRIPT_ARG & 0x3FFF), (SCRIPT_ARG & 0x4000) ? 1 : 0);
                    break;
                case 0x22:
                    {
                        actorMarker_mark_delete((SCRIPT_ARG == 0) ? actor->marker : context->markers[SCRIPT_ARG]);
                    }
                    break;
                case 0x23:
                    {
                        s32 marker = SCRIPT_ARG;

                        actorMarker_mark_delete((marker == 0) ? actor->marker : context->markers[marker]);
                        camera_setActivePlayerMode(2);
                    }
                    break;
                case 0x24:
                    _chbaddiesetup_addCallbackWithThreeArgs(_glsplinefuncs_spawnAtNode, SCRIPT_ARG, script[path->scriptIndex + 2], path->spline);
                    path->scriptIndex++;
                    break;
                case 0x13:
                    path->unk20 = SCRIPT_ARG * 0.25f;
                    if (script[0] == 0x10005) {
                        path->unk8 = context->time - path->scriptStart;
                    }
                    break;
                case 0x14:
                    path->unk24_9 = SCRIPT_ARG - 0x69;
                    if (script[0] == 0x10005) {
                        path->unk8 = context->time - path->scriptStart;
                    }
                    break;
                case 0x1F:
                    path->unk2C = SCRIPT_ARG;
                    break;
                case 0x1C:
                    path->unk28_7 = SCRIPT_ARG + 1;
                    path->unk28_6 = FALSE;
                    if (script[0] == 0x10005) {
                        path->unk8 = context->time - path->scriptStart;
                    }
                    break;
                case 0x1D:
                    path->unk28_7 = SCRIPT_ARG + 1;
                    path->unk28_6 = TRUE;
                    if (script[0] == 0x10005) {
                        path->unk8 = context->time - path->scriptStart;
                    }
                    break;
                case 0x1E:
                    flag_setValueTrue(FLAG2_644_UNK);
                    break;
                case 0x2A:
                    {
                        s32 marker = (SCRIPT_ARG >> 12) & 0x3F;
                        s32 scriptId = SCRIPT_ARG & 0xFFF;

                        other = (marker == 0) ? actor : actorList_getFromMarker(context->markers[marker]);
                        otherPath = actor_getPathState(other);

                        otherPath->scriptId = scriptId;
                        otherPath->scriptStart = context->time;
                        otherPath->scriptIndex = 0;
                        otherPath->unk8 = 0;
                    }
                    break;
                case 0x25:
                    context->markers[SCRIPT_ARG] = actor->marker;
                    break;
                case 0x2B:
                    {
                        s32 marker = SCRIPT_ARG;

                        other = (marker == 0) ? actor : actorList_getFromMarker(context->markers[marker]);
                        otherPath = actor_getPathState(other);

                        otherPath->unk20 = 1700000.0f;
                        if (script[0] == 0x10005) {
                            otherPath->unk8 = context->time - path->scriptStart;
                        }
                    }
                    break;
                case 0x2C:
                    {
                        s32 marker = SCRIPT_ARG;

                        other = (marker == 0) ? actor : actorList_getFromMarker(context->markers[marker]);
                        otherPath = actor_getPathState(other);

                        otherPath->unk20 = 0;
                    }
                    break;
                case 0xA:
                    {
                        s32 lookAt = (SCRIPT_ARG >> 6) & 0x3F;
                        s32 marker = SCRIPT_ARG & 0x3F;

                        other = (marker == 0) ? actor : actorList_getFromMarker(context->markers[marker]);
                        otherPath = actor_getPathState(other);

                        otherPath->unk28_0 = lookAt;
                        otherPath->target = 0;
                        otherPath->unk24_13 = FALSE;
                        otherPath->unk24_15 = FALSE;
                        otherPath->unk24_14 = FALSE;
                    }
                    break;
                case 0x2F:
                    func_80090708((SCRIPT_ARG != 0) ? 0 : 2);
                    break;
                case 0xB:
                    {
                        s32 id = SCRIPT_ARG;

                        if (id != 0) {
                            s32 i;
                            void *prop = NULL;
                            Actor *found = _subaddiefind_findActorBySplineId(id);

                            if (found == NULL) {
                                prop = _gccubesearch_findPropAndCubeByActorId(id, 0);
                            }
                            path->unk28_0 = 0;
                            path->unk24_13 = FALSE;
                            path->unk24_15 = FALSE;
                            path->unk24_14 = FALSE;
                            for (i = 0; i < 7; i++) {
                                s32 pad;
                                if (!(context->targets + i)->unk0_31) {
                                    SplineTarget *target = context->targets + i;

                                    path->target = i + 1;
                                    if (found != NULL) {
                                        target->unk0_31 = TRUE;
                                        target->unk0_30 = FALSE;
                                        target->marker = found->marker;
                                    } else if (prop != NULL) {
                                        target->unk0_31 = TRUE;
                                        target->unk0_30 = TRUE;
                                        _gspropctrl_getShortPosition(prop, target->position);
                                    }
                                    i = 7;
                                }
                            }
                        } else {
                            context->targets[path->target - 1].unk0_31 = FALSE;
                            path->target = 0;
                        }
                    }
                    break;
                case 0xD:
                    if (SCRIPT_ARG != 0) {
                        actor->unk64_18 = TRUE;
                    } else {
                        actor->unk64_18 = FALSE;
                    }
                    break;
                case 0x20:
                    if (context->unk0[SCRIPT_ARG] != 0) {
                        context->unk0[SCRIPT_ARG]--;
                    }
                    path->unk28_18 = SCRIPT_ARG + 1;
                    if (script[0] == 0x10005) {
                        path->unk8 = context->time - path->scriptStart;
                    }
                    break;
                case 0x21:
                    context->unk0[SCRIPT_ARG] = context->unk80[SCRIPT_ARG];
                    break;
                case 0xC:
                    path->unk28_29 = SCRIPT_ARG;
                    break;
                case 0x2D:
                    spline_setCatmullRomEnabled(spline_get(path->spline), (SCRIPT_ARG != 0) ? 1 : 0);
                    break;
                case 0x2E:
                    activePlayer_setStateFlag(SCRIPT_ARG);
                    break;
                case 0x26:
                    glsplinecs_setTiming(context, actor, script[path->scriptIndex + 3], 1, script);
                    glsplinecs_setFacing(context, actor, script[path->scriptIndex + 2]);
                    path->scriptIndex += 2;
                    break;
                case 0x27:
                    glsplinecs_setTiming(context, actor, script[path->scriptIndex + 3], 2, script);
                    glsplinecs_setSpeed(context, actor, script[path->scriptIndex + 3], script[path->scriptIndex + 2]);
                    path->scriptIndex += 2;
                    break;
                case 0x33:
                    _chintrotext_queueText(0x18BC, SCRIPT_ARG, 2, 2);
                    break;
        }
            path->scriptIndex += 2;
        }
        if (script[path->scriptIndex + 1] == 2) {
            path->scriptId = 0;
            path->scriptIndex = 0;
            path->scriptStart = 0;
            path->unk8 = 0;
        }
    }
}
