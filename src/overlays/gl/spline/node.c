#include "gl/spline.h"

s32 collectable_getCollected(s32);
s32 _glsplinefuncs_findNode(s32, s32 *, f32 *, f32[3], s32, f32 *, f32 *);
void _glsplinenode_entrypoint_0(s32, s32, s32);
s32 _seqdat_getAnimationIndex(s32, s32);
void *actor_getAnimCtrl(Actor *);
void anctrl_reset(void *);
void anctrl_setDuration(void *, f32);
void anctrl_setIndex(void *, s32);
void anctrl_start(void *);
void flag_setValue(s32, s32);
void anctrl_setDirection(void *, s32);
void func_800C04C8(s32, s32, s32, s32, void (*)(s32, s32, s32));
f32 spline_getSpeed(void *, f32, f32);
f32 spline_getSpeedForDuration(s32, f32, s32);
void spline_setPathFacingMode(Actor *, s32);
void actor_playAnimOnce(Actor *);
void actor_loopAnim(Actor *);
void *actor_newOwnAnimCtrl(Actor *);
void ml_vec3f_copy(f32[3], f32[3]);

s16 D_808009B0_glsplinenode[5] = { 0, 5, 6, 7, 0 };

void glsplinenode_entrypoint_0(s32 arg0, s32 arg1, s32 arg2) {
    collectable_getCollected(1);
}

s32 glsplinenode_trigger(SplineContext *context, Actor *actor, SplineNode *node, SplineNodeList *list) {
    SplinePath *path = actor_getPathState(actor);
    s32 result = 0;
    s32 spline;
    s32 found;
    s32 pad;
    f32 time;
    f32 position[3];
    f32 yaw;
    f32 pitch;
    void *anim;
    SplineNode *next;
    SplineNode *end;

    if (node->command.unkC_0) {
        switch (node->command.type) {
            case 0:
                if (node->command.scriptId != 0) {
                    path->scriptId = node->command.scriptId;
                    path->scriptStart = context->time;
                    path->scriptIndex = 0;
                    path->unk8 = 0.0f;
                }
                break;
            case 7:
                if (node->command.unk10_3 == 1) {
                    if (node->command.unk4_31 == 0) {
                        actor->unk79_0 = 2;
                    } else {
                        s32 turn = ((s32) node->command.unk4_31 == 1) ? 1 : 0;
                        actor->unk79_0 = turn;
                    }
                    if (node->command.unk4_16 != 0) {
                        actor->actorDataf[0] = node->command.unk4_16 * 0.25f;
                    } else {
                        actor->actorDataf[0] = 0.0f;
                    }
                    actor->actorDataf[1] = 0.0f;
                }
                if (node->command.unkC_21 == 1) {
                    func_800C04C8(node->command.unkC_13, node->command.unk10_4, node->command.unk4_8, node->command.unk4_4, _glsplinenode_entrypoint_0);
                }
                break;
            case 6:
                flag_setValue(node->setFlag.flag, TRUE);
                break;
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
                break;
    }
        if (node->command.unkC_1 != 0) {
            found = _glsplinefuncs_findNode(node->command.unkC_1, &spline, &time, position, path->spline, &yaw, &pitch);

            result = 2;
            if (found) {
            }
            if (found) {
            }
            path->spline = spline;
            path->unkC = time;
            ml_vec3f_copy(actor->position, position);
            if (found) {
                if (yaw != -9999.0f) {
                    actor->rotation[1] = yaw;
                    actor->unk54 = actor->rotation[1];
                }
                if (pitch != -9999.0f) {
                    actor->rotation[0] = pitch;
                    actor->unk50 = actor->rotation[0];
                }
            }
        }
    } else {
        if (node->move.unk8_8) {
            if (node->move.unk10_7) {
                path->unk24_9 = node->move.unkC_1 - 0x69;
            } else {
                path->unk20 = (f32) node->move.unkC_1 / 4;
            }
        }
        if (node->move.unk8_10) {
            anim = actor_getAnimCtrl(actor);
            path->animDuration = (f32) node->move.unk8_11 / 4;
            path->animIndex = _seqdat_getAnimationIndex(node->move.unk8_22, 0);
            if (anim == NULL) {
                anim = actor_newOwnAnimCtrl(actor);
                anctrl_reset(anim);
            }
            anctrl_setIndex(anim, path->animIndex);
            anctrl_setDuration(anim, path->animDuration);
            anctrl_setDirection(anim, 1);
            if (anim != NULL) {
                anctrl_start(anim);
            }
        }
        spline_setPathFacingMode(actor, node->move.unk4_4);
        switch (node->move.unk4_1) {
            case 2:
                path->unk28_26 = 0;
                path->speed = (path->speed < 0.0f) ? -path->speed : path->speed;
                actor_playAnimOnce(actor);
                break;
            case 3:
                path->unk28_26 = 0;
                path->speed = (path->speed < 0.0f) ? path->speed : -path->speed;
                actor_playAnimOnce(actor);
                break;
            case 4:
                path->unk28_26 = 1;
                path->speed = (path->speed < 0.0f) ? -path->speed : path->speed;
                actor_loopAnim(actor);
                break;
            case 5:
                path->unk28_26 = 1;
                path->speed = (path->speed < 0.0f) ? path->speed : -path->speed;
                actor_loopAnim(actor);
                break;
            case 6:
                path->unk28_26 = 2;
                break;
    }
        if (node->move.unk4_18 != 0) {
            path->unk28_29 = D_808009B0_glsplinenode[node->move.unk4_18];
        }
        if (path->unk28_28 != node->move.unk10_8) {
            path->unk28_28 = node->move.unk10_8 & 1;
        }
        if (node->move.unk8_9) {
            path->speed = spline_getSpeedForDuration(path->spline, path->unkC, node->move.unkC_12);
        }
        if (node->move.unk4_21 != 0) {
            next = list->nodes;
            end = list->count + list->nodes;
            for (; next->move.id != (s32) node->move.unk4_21 && next < end; next++) {
            }
            path->unk44_29 = node->move.unk4_16;
            path->unk44_31 = FALSE;
            path->startTime = node->move.time;
            path->endTime = next->move.time;
            if (node->move.unk4_16 & 1) {
                path->startYaw = node->move.yaw;
                path->endYaw = next->move.yaw;
                path->startPitch = node->move.pitch;
                path->endPitch = next->move.pitch;
                actor->rotation[1] = actor->unk54 = path->startYaw;
                actor->rotation[0] = actor->unk50 = path->startPitch;
            }
            if (node->move.unk4_16 & 2) {
                path->startSpeed = path->speed;
                path->endSpeed = spline_getSpeed(spline_get(path->spline), next->move.time, 1.0f) / ((f32) next->move.unkC_12 / 4);
            }
        }
        if (!path->unk24_13 && path->unk28_0 == 0 && path->target == 0) {
            if (path->unk24_15) {
                actor->unk54 = node->move.yaw;
            }
            if (path->unk24_14) {
                actor->unk50 = node->move.pitch;
            }
        }
    }
    return result;
}
