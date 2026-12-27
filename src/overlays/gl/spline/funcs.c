#include "gl/spline.h"

Actor *actor_spawnWithYaw_f32(u32, f32[3], s32);
void spline_setTargetMarker(Actor *, s32);

s32 glsplinefuncs_findNode(s32 id, s32 *splineOut, f32 *timeOut, f32 position[3], s32 spline, f32 *yaw, f32 *pitch) {
    SplineContext *context = spline_getContext();
    s16 *lists = heap_getHandlePointer(context->unk186);
    s32 pad;
    SplineNodeList *list;
    SplineNode *node;
    SplineNode *end;
    s32 i;

    *yaw = -9999.0f;
    *pitch = -9999.0f;
    if (spline != -1) {
        list = heap_getHandlePointer(lists[spline]);
        node = list->nodes;
        end = list->count + list->nodes;
        for (; id != node->move.id && node < end; node++) {
        }
        if (node < end) {
            if (node->move.unk4_0 == 1 && !node->move.unkC_0 && node->move.unk4_4 == 7) {
                *yaw = node->move.yaw;
                *pitch = node->move.pitch;
            }
            *splineOut = spline;
            *timeOut = node->move.time;
            spline_getPointAtProgress(spline_get(spline), node->move.time, position);
            return 1;
        }
    }
    for (i = 0; i < context->count; i++) {
        if (i != spline) {
            list = heap_getHandlePointer(lists[i]);
            node = list->nodes;
            end = list->count + list->nodes;
            for (; id != node->move.id && node < end; node++) {
            }
            if (node < end) {
                if (node->move.unk4_0 == 1 && !node->move.unkC_0 && node->move.unk4_4 == 7) {
                    *yaw = node->move.yaw;
                    *pitch = node->move.pitch;
                }
                *splineOut = i;
                *timeOut = node->move.time;
                spline_getPointAtProgress(spline_get(i), node->move.time, position);
                return 1;
            }
        }
    }
    return 0;
}

void glsplinefuncs_spawnAtNode(s32 arg0, s32 arg1, s32 arg2) {
    s32 actorId = *(s32 *)&arg0;
    s32 *unused = &arg1;
    s32 preferred = *(s32 *)&arg2;
    s32 spline;
    s32 markerId;
    f32 time;
    f32 position[3];
    f32 yaw;
    f32 pitch;
    Actor *actor;
    SplinePath *path;

    markerId = (arg1 >> 12) & 0x3F;
    if (preferred) {
    }
    if (markerId) {
    }
    glsplinefuncs_findNode(arg1 & 0xFFF, &spline, &time, position, preferred, &yaw, &pitch);
    actor = actor_spawnWithYaw_f32(actorId, position, yaw);
    path = actor_getPathState(actor);
    path->spline = spline;
    path->unkC = time;
    actor->unk50 = pitch;
    actor->rotation[0] = pitch;
    actor->unk74_4 = TRUE;
    if (markerId != 0) {
        spline_setTargetMarker(actor, markerId);
    }
}
