#include "common.h"

typedef struct {
    s16 splineId; // suspline, camera types 5 and 6
    s16 splinetId; // susplinet, camera type 8
    f32 position[3];
    f32 rotation[3]; // pitch, yaw, roll
    ActorMarker *marker;
    s32 markerId;
    f32 anchorPosition[3];
    f32 anchorRotation[3];
    f32 target[3];
    s16 flags;
    s32 unk4C;
    f32 fov;
    f32 unk54;
    s16 nodeId;
    s32 state;
    u8 type;
    u8 unk61;
    u8 unk62;
    u8 unk63;
    u8 unk64;
    u8 unk65;
} Struct_ncpoducam;

void _cadbfunc_getPosition(f32 *);
void _cadbfunc_getRotation(f32 *);
s32 _cadbfunc_getSpeed(f32 *);
s32 _cadbfunc_getFov(f32 *);
s32 _cadbfunc_getZoom(f32 *);
s32 _cadbfunc_getNextNode(s16 *);
s32 _cadbfunc_getMinDistance(f32 *);
void _cadbfunc_entrypoint_24(s32 *);
void _cadbfunc_getFlag(s32, s32 *);
f32 _glintrosyncDll_getTimeDelta(void);
s32 _ncpod_entrypoint_5(s32, void *, s32, s32, void *);
void _ncpod_entrypoint_8(void *, f32 *, f32 *);
void _ncpod_entrypoint_9(void *, f32);
void _ncpod_entrypoint_11(void *, f32);
void _ncpod_entrypoint_12(void *, s32);
Actor *_subaddiefind_findActorBySplineId(s32);
void _suspline_setPointEnabled(void *, s32, s32);
s32 _suspline_isComplete(void *);
s32 _suspline_isTimeInRange(void *, f32);
void _suspline_getPoint(void *, s32, f32 *);
f32 _suspline_getValue(void *, s32);
void _suspline_setPosition(void *, f32 *);
f32 _suspline_getTime(void *);
s32 _suspline_hasReachedEnabledPoint(void *);
void _suspline_setPreviousTime(void *, f32);
f32 *_suspline_getPointData(void *, s32);
f32 *_suspline_getValueData(void *, s32);
void _suspline_updateSpeed(void *);
void _suspline_updateTime(void *);
void _suspline_updateSegmentSpeed(void *);
void _suspline_updateValues(void *);
s32 _suspline_getSize(s32, s32, s32);
void _suspline_init(void *, s32, s32, s32, s32, s32);
void _susplinet_setPointFlags(void *, s32, s32, s32);
void _susplinet_setEventPoint(void *, s32, s32);
s32 _susplinet_isComplete(void *);
s32 _susplinet_isWithinCurrentTimeRange(void *, f32);
s32 _susplinet_isTimeInRange(void *, f32);
void _susplinet_getPoint(void *, s32, f32 *);
f32 _susplinet_getValue(void *, s32);
f32 _susplinet_getTime(void *);
void _susplinet_setTimeCursor(void *, f32);
s16 *_susplinet_getTimeData(void *);
s16 *_susplinet_getSpeedData(void *);
f32 *_susplinet_getPointData(void *, s32);
f32 *_susplinet_getValueData(void *, s32);
void _susplinet_updateTime(void *, f32, f32);
void _susplinet_update(void *);
s32 _susplinet_getSize(s32, s32, s32);
void _susplinet_init(void *, s32, s32, s32);
Actor *actorList_getFromMarker(ActorMarker *);
u32 character_getActiveIndex(void);
void character_getCoords(s32, f32[3]);
s16 heap_allocHandle(s32, s32);
void heap_freeHandle(s16);
void *heap_getHandlePointer(s16);
void cadbmgr_setCurrentNode(s32);
s32 cadbmgr_getNodeType(s32);
s32 asset_isInflateEnabled(void);
void ml_rotateOffsetPitchYaw(f32[3], f32, f32, f32, f32, f32);
void ml_rotateOffsetByRotation(f32[3], f32[3], f32, f32, f32);
void ml_rotateOffsetRollPitchYaw(f32[3], f32[3], f32, f32, f32);
void ml_unwrapAngleSequence_vec3f(s32, f32 *);
f32 ml_getPitchBetween(f32 *, f32 *);
void ml_getAnglesBetween(f32 *, f32 *, f32 *);
f32 ml_getYawBetween(f32[3], f32[3]);
f32 character_getPlayerBoundingSphere(s32, f32 *);
void actor_getCenterPosition(Actor *, f32 *);
void *camera_getPod(s32);
f32 ml_balancedNormalizeAngle_diff_f(f32, f32);
void ml_getdiff_vec3f(f32[3], f32[3], f32[3]);
f32 ml_normalizeAngle_f(f32);
void ml_vec3f_add(f32[3], f32[3]);
void ml_vec3f_apply_scale(f32 vec[3], f32 scale);
void ml_vec3f_clear(f32[3]);
void ml_vec3f_copy(f32[3], f32[3]);
f32 time_getDelta(void);

Struct_ncpoducam *ncpoducam_getById(s16 arg0);
void ncpoducam_setState(Struct_ncpoducam *arg0, s32 arg1, s32 state);

void ncpoducam_resetView(Struct_ncpoducam *arg0) {
    ml_vec3f_clear(arg0->position);
    ml_vec3f_clear(arg0->rotation);
    ml_vec3f_clear(arg0->anchorPosition);
    ml_vec3f_clear(arg0->anchorRotation);
    arg0->unk63 = 0;
    arg0->fov = 40.0f;
    arg0->unk54 = 1.0f;
}

s16 ncpoducam_new(void) {
    s16 id = heap_allocHandle(0, sizeof(Struct_ncpoducam));
    Struct_ncpoducam *camera = ncpoducam_getById(id);

    camera->state = 0;
    camera->marker = NULL;
    camera->splineId = 0;
    camera->splinetId = 0;
    ml_vec3f_clear(camera->target);
    ml_vec3f_clear(camera->position);
    ml_vec3f_clear(camera->rotation);
    camera->flags = 0;
    camera->unk4C = 0;
    camera->nodeId = -1;
    camera->type = 0xFF;
    camera->unk62 = 0;
    camera->unk65 = asset_isInflateEnabled();
    return id;
}

Struct_ncpoducam *ncpoducam_getById(s16 arg0) {
    return heap_getHandlePointer(arg0);
}

void ncpoducam_startAtNode(Struct_ncpoducam *arg0, s32 arg1, s32 nodeId) {
    arg0->nodeId = nodeId;
    ncpoducam_setState(arg0, arg1, 1);
}

void ncpoducam_setMarker(Struct_ncpoducam *arg0, ActorMarker *marker) {
    arg0->marker = marker;
    arg0->markerId = marker->unk12_1;
}

void ncpoducam_setFlags(Struct_ncpoducam *arg0, s32 flags) {
    arg0->flags = flags;
}

s16 ncpoducam_getFlags(Struct_ncpoducam *arg0) {
    return arg0->flags;
}

void ncpoducam_freeSplines(Struct_ncpoducam *arg0) {
    if (arg0->splineId != 0) {
        heap_freeHandle(arg0->splineId);
        arg0->splineId = 0;
    }
    if (arg0->splinetId != 0) {
        heap_freeHandle(arg0->splinetId);
        arg0->splinetId = 0;
    }
}

void ncpoducam_free(s16 arg0) {
    ncpoducam_freeSplines(ncpoducam_getById(arg0));
    heap_freeHandle(arg0);
}

s32 ncpoducam_isMarkerIdValid(ActorMarker *marker, s32 markerId) {
    return (markerId == -1) ? FALSE : (markerId == marker->unk12_1);
}

s32 ncpoducam_updateTarget(Struct_ncpoducam *arg0) {
    f32 sp54[3];

    if (arg0->flags & 1) {
        if (ncpoducam_isMarkerIdValid(arg0->marker, arg0->markerId)) {
            actor_getCenterPosition(actorList_getFromMarker(arg0->marker), sp54);
            if ((arg0->flags & 0x400) && arg0->unk63) {
                s32 pad50;
                f32 sp44[3];

                ml_getdiff_vec3f(sp44, sp54, arg0->target);
                ml_vec3f_apply_scale(sp44, 0.3f);
                ml_vec3f_add(arg0->target, sp44);
            } else {
                ml_vec3f_copy(arg0->target, sp54);
                arg0->unk63 = 1;
            }
        }
        return TRUE;
    }
    if (arg0->flags & 0x40) {
        f32 sp38[3];

        character_getPlayerBoundingSphere(character_getActiveIndex(), sp38);
        character_getCoords(character_getActiveIndex(), sp54);
        ml_vec3f_add(sp54, sp38);
        if ((arg0->flags & 0x400) && arg0->unk63) {
            f32 sp2C[3];

            ml_getdiff_vec3f(sp2C, sp54, arg0->target);
            ml_vec3f_apply_scale(sp2C, 0.3f);
            ml_vec3f_add(arg0->target, sp2C);
        } else {
            arg0->unk63 = 1;
            ml_vec3f_copy(arg0->target, sp54);
        }
        return TRUE;
    }
    if (arg0->flags & 0x80) {
        return TRUE;
    }
    return FALSE;
}

// Camera type 6: the spline is relative to an actor.
void ncpoducam_updateActorSpline(Struct_ncpoducam *arg0, s32 arg1) {
    f32 sp84[3];
    f32 sp78[3];
    f32 sp6C[3];
    f32 sp60[3];
    f32 sp54[3];
    f32 sp48[3];
    Actor *actor;
    void *spline = heap_getHandlePointer(arg0->splineId);
    s32 sp3C;

    _suspline_getPoint(spline, 0, sp60);
    _suspline_getPoint(spline, 2, sp54);
    _suspline_getPoint(spline, 1, sp48);
    if (arg0->flags & 8) {
        if (ncpoducam_isMarkerIdValid(arg0->marker, arg0->markerId)) {
            actor = actorList_getFromMarker(arg0->marker);
        } else {
            actor = NULL;
        }
    } else {
        cadbmgr_setCurrentNode(arg0->nodeId);
        _cadbfunc_entrypoint_24(&sp3C);
        actor = _subaddiefind_findActorBySplineId(sp3C);
    }
    if (actor != NULL) {
        if (!(arg0->flags & 0x400) || !arg0->unk63) {
            ml_vec3f_copy(arg0->anchorRotation, actor->rotation);
            ml_vec3f_copy(arg0->anchorPosition, actor->position);
            arg0->unk63 = 1;
        } else {
            arg0->anchorRotation[0] += ml_balancedNormalizeAngle_diff_f(actor->rotation[0], arg0->anchorRotation[0]) * 0.1f;
            arg0->anchorRotation[1] += ml_balancedNormalizeAngle_diff_f(actor->rotation[1], arg0->anchorRotation[1]) * 0.1f;
            arg0->anchorRotation[2] += ml_balancedNormalizeAngle_diff_f(actor->rotation[2], arg0->anchorRotation[2]) * 0.1f;
            arg0->anchorPosition[0] += (actor->position[0] - arg0->anchorPosition[0]) * 0.1f;
            arg0->anchorPosition[1] += (actor->position[1] - arg0->anchorPosition[1]) * 0.1f;
            arg0->anchorPosition[2] += (actor->position[2] - arg0->anchorPosition[2]) * 0.1f;
        }
    }
    ml_vec3f_copy(arg0->position, sp54);
    ml_rotateOffsetRollPitchYaw(arg0->position, arg0->anchorRotation, arg0->position[0], arg0->position[1], arg0->position[2]);
    ml_vec3f_add(arg0->position, arg0->anchorPosition);
    if (!(arg0->flags & 1)) {
        ml_vec3f_copy(sp84, sp60);
        ml_rotateOffsetRollPitchYaw(sp84, arg0->anchorRotation, sp84[0], sp84[1], sp84[2]);
        ml_vec3f_add(sp84, arg0->anchorPosition);
        ml_vec3f_copy(sp78, sp60);
        ml_rotateOffsetByRotation(sp6C, sp48, 100.0f, 0.0f, 0.0f);
        ml_vec3f_add(sp78, sp6C);
        ml_rotateOffsetRollPitchYaw(sp78, arg0->anchorRotation, sp78[0], sp78[1], sp78[2]);
        ml_vec3f_add(sp78, arg0->anchorPosition);
        arg0->rotation[2] = ml_normalizeAngle_f(-ml_getPitchBetween(sp84, sp78));
        arg0->rotation[0] = -ml_normalizeAngle_f(ml_getPitchBetween(sp84, arg0->position));
        arg0->rotation[1] = ml_normalizeAngle_f(ml_getYawBetween(sp84, arg0->position));
    }
    if (ncpoducam_updateTarget(arg0)) {
        ml_getAnglesBetween(arg0->target, arg0->position, arg0->rotation);
        arg0->rotation[0] = -arg0->rotation[0];
        arg0->rotation[2] = 0.0f;
    }
    arg0->fov = _suspline_getValue(spline, 0);
    if (arg1 == 0) {
        _suspline_setPosition(spline, sp54);
    }
}

// Camera type 5: position and rotation come straight from the spline.
void ncpoducam_updateSpline(Struct_ncpoducam *arg0, s32 arg1) {
    void *spline = heap_getHandlePointer(arg0->splineId);

    _suspline_getPoint(spline, 0, arg0->position);
    if (!ncpoducam_updateTarget(arg0)) {
        _suspline_getPoint(spline, 1, arg0->rotation);
    } else {
        ml_getAnglesBetween(arg0->target, arg0->position, arg0->rotation);
        arg0->rotation[0] = -arg0->rotation[0];
        arg0->rotation[2] = 0.0f;
    }
    arg0->fov = _suspline_getValue(spline, 0);
    arg0->unk54 = _suspline_getValue(spline, 1);
    if (arg1 == 0) {
        _suspline_setPosition(spline, arg0->position);
    }
}

void ncpoducam_updateSplineValues(Struct_ncpoducam *arg0) {
    void *spline;

    switch (arg0->type) {
        case 5:
        case 6:
            spline = heap_getHandlePointer(arg0->splineId);
            _suspline_updateSpeed(spline);
            _suspline_setPreviousTime(spline, _suspline_getTime(spline));
            _suspline_updateTime(spline);
            _suspline_updateValues(spline);
            break;
        case 8:
            break;
    }
}

s32 func_80800854_ncpoducam(Struct_ncpoducam *arg0, s32 arg1) {
    s32 sp2C = 0;
    s32 r;

    r = _ncpod_entrypoint_5(arg1, camera_getPod(arg1), 0xE, arg0->nodeId, NULL);
    if (r == 4) {
        return r;
    }
    arg0->unk4C = r;
    switch (arg0->type) {
        case 5:
        case 6:
            sp2C = _suspline_hasReachedEnabledPoint(heap_getHandlePointer(arg0->splineId));
            break;
        case 8:
            break;
    }
    if (sp2C) {
        r = _ncpod_entrypoint_5(arg1, camera_getPod(arg1), 0xC, arg0->nodeId, NULL);
        if (r == 4) {
            return r;
        }
        arg0->unk4C = r;
    }
    return r;
}

void ncpoducam_updateSplineTiming(Struct_ncpoducam *arg0) {
    f32 dt;
    void *s;
    f32 t;

    if (arg0->unk65) {
        dt = _glintrosyncDll_getTimeDelta();
    } else {
        dt = time_getDelta();
    }
    switch (arg0->type) {
        case 8:
            s = heap_getHandlePointer(arg0->splinetId);
            t = _susplinet_getTime(s);
            _susplinet_setTimeCursor(s, t);
            _susplinet_updateTime(s, t, 100.0f * dt + t);
            break;
        case 5:
        case 6:
            _suspline_updateSegmentSpeed(heap_getHandlePointer(arg0->splineId));
            break;
    }
}

// Camera type 8
void ncpoducam_updateSplinet(Struct_ncpoducam *arg0) {
    void *spline = heap_getHandlePointer(arg0->splinetId);

    _susplinet_update(spline);
    _susplinet_getPoint(spline, 0, arg0->position);
    _susplinet_getPoint(spline, 1, arg0->rotation);
    arg0->fov = _susplinet_getValue(spline, 0);
    arg0->unk54 = _susplinet_getValue(spline, 1);
}

void ncpoducam_updateView(Struct_ncpoducam *arg0, s32 arg1) {
    void *pod;

    switch (arg0->type) {
        case 8:
            ncpoducam_updateSplinet(arg0);
            break;
        case 5:
            ncpoducam_updateSpline(arg0, 0);
            break;
        case 6:
            ncpoducam_updateActorSpline(arg0, 0);
            break;
    }
    pod = camera_getPod(arg1);
    _ncpod_entrypoint_8(pod, arg0->position, arg0->rotation);
    _ncpod_entrypoint_9(pod, arg0->fov);
    if (arg0->fov == 40.0f) {
        if (arg0->type == 5 || arg0->type == 8) {
            _ncpod_entrypoint_11(pod, arg0->unk54);
        }
    }
}

s32 ncpoducam_updatePathEnd(Struct_ncpoducam *arg0, s32 arg1) {
    s32 sp2C = 0;
    s32 r = 3;

    switch (arg0->type) {
        case 8:
            sp2C = _susplinet_isComplete(heap_getHandlePointer(arg0->splinetId));
            break;
        case 5:
        case 6:
            sp2C = _suspline_isComplete(heap_getHandlePointer(arg0->splineId));
            break;
    }
    if (sp2C) {
        if (arg0->flags & 0x20) {
            ncpoducam_setState(arg0, arg1, 2);
            r = _ncpod_entrypoint_5(arg1, camera_getPod(arg1), 0xB, arg0->nodeId, NULL);
            if (r == 4) {
                return r;
            }
            arg0->unk4C = r;
        } else {
            r = _ncpod_entrypoint_5(arg1, camera_getPod(arg1), 0xB, arg0->nodeId, NULL);
            if (r == 4) {
                return r;
            }
            arg0->unk4C = r;
            ncpoducam_setState(arg0, arg1, 3);
        }
    }
    return r;
}

// Number of nodes in the chain that starts at nodeId.
s32 ncpoducam_countNodes(s16 nodeId, s32 type) {
    s32 count = 0;

    while (nodeId != -1) {
        cadbmgr_setCurrentNode(nodeId);
        _cadbfunc_getNextNode(&nodeId);
        count++;
    }
    return count;
}

void ncpoducam_initSplinet(Struct_ncpoducam *arg0) {
    f32 *vectors[2];
    f32 *values[2];
    s32 count;
    s16 *unkC;
    s16 *unkD;
    s16 nodeId;
    void *spline;
    s32 sp48;
    s32 j;
    s16 i;
    s32 sp3C;

    count = ncpoducam_countNodes(arg0->nodeId, arg0->type);
    j = _susplinet_getSize(count, 2, 2);
    arg0->splinetId = heap_allocHandle(0, j);
    spline = heap_getHandlePointer(arg0->splinetId);
    _susplinet_init(spline, count, 2, 2);
    _susplinet_setEventPoint(spline, 1, 1);
    for (j = 0; j < 2; j++) {
        vectors[j] = _susplinet_getPointData(spline, j);
    }
    for (j = 0; j < 2; j++) {
        values[j] = _susplinet_getValueData(spline, j);
    }
    unkC = _susplinet_getTimeData(spline);
    unkD = _susplinet_getSpeedData(spline);
    nodeId = arg0->nodeId;
    i = 0;
    while (nodeId != -1) {
        cadbmgr_setCurrentNode(nodeId);
        _cadbfunc_getPosition(vectors[0]);
        _cadbfunc_getRotation(vectors[1]);
        *unkD = -1;
        _cadbfunc_getFov(values[0]);
        _cadbfunc_entrypoint_24(&sp48);
        *unkC = sp48;
        _cadbfunc_getZoom(values[1]);
        _cadbfunc_getFlag(0x100, &sp3C);
        _susplinet_setPointFlags(spline, i, 2, sp3C);
        _cadbfunc_getFlag(0x200, &sp3C);
        _susplinet_setPointFlags(spline, i, 4, sp3C);
        _cadbfunc_getFlag(0x400, &sp3C);
        _susplinet_setPointFlags(spline, i, 1, sp3C);
        unkC++;
        unkD++;
        vectors[0] += 3;
        vectors[1] += 3;
        values[0]++;
        values[1]++;
        i++;
        _cadbfunc_getNextNode(&nodeId);
    }
}

void ncpoducam_initActorSpline(Struct_ncpoducam *arg0) {
    f32 *vectors[3]; // look-at points, rotations, offsets
    f32 *values[4];
    s32 count;
    s16 nodeId;
    void *spline;
    s16 i;
    s32 sp50;
    f32 roll;

    count = ncpoducam_countNodes(arg0->nodeId, arg0->type);
    arg0->splineId = heap_allocHandle(0, _suspline_getSize(count, 3, 4));
    spline = heap_getHandlePointer(arg0->splineId);
    _suspline_init(spline, count, 3, 4, 2, 2);
    for (i = 0; i < 3; i++) {
        vectors[i] = _suspline_getPointData(spline, i);
    }
    for (i = 0; i < 4; i++) {
        values[i] = _suspline_getValueData(spline, i);
    }
    nodeId = arg0->nodeId;
    i = 0;
    while (nodeId != -1) {
        cadbmgr_setCurrentNode(nodeId);
        _cadbfunc_getPosition(vectors[0]);
        _cadbfunc_getRotation(vectors[1]);
        _cadbfunc_getSpeed(values[2]);
        _cadbfunc_getFov(values[0]);
        *values[1] = 1.0f;
        _cadbfunc_getMinDistance(values[3]);
        _cadbfunc_getFlag(8, &sp50);
        _suspline_setPointEnabled(spline, i, sp50);
        vectors[0] += 3;
        vectors[1] += 3;
        values[2]++;
        values[0]++;
        values[1]++;
        values[3]++;
        i++;
        _cadbfunc_getNextNode(&nodeId);
    }
    for (i = 0; i < 3; i++) {
        vectors[i] = _suspline_getPointData(spline, i);
    }
    for (i = 0; i < 4; i++) {
        values[i] = _suspline_getValueData(spline, i);
    }
    ml_unwrapAngleSequence_vec3f(count, vectors[1]);
    for (i = 0; i < count; i++) {
        roll = *values[3];
        *values[3] = vectors[1][2];
        ml_vec3f_copy(vectors[2], vectors[1]);
        ml_rotateOffsetPitchYaw(vectors[2], vectors[2][0], vectors[2][1], 0.0f, 0.0f, -roll);
        ml_vec3f_add(vectors[2], vectors[0]);
        vectors[0] += 3;
        vectors[1] += 3;
        vectors[2] += 3;
        values[3]++;
    }
}

void ncpoducam_initSpline(Struct_ncpoducam *arg0) {
    f32 *vectors[2]; // positions, rotations
    f32 *values[3];
    s32 count;
    s16 nodeId;
    void *spline;
    s16 i;
    s32 sp40;

    count = ncpoducam_countNodes(arg0->nodeId, arg0->type);
    arg0->splineId = heap_allocHandle(0, _suspline_getSize(count, 2, 3));
    spline = heap_getHandlePointer(arg0->splineId);
    _suspline_init(spline, count, 2, 3, 0, 2);
    for (i = 0; i < 2; i++) {
        vectors[i] = _suspline_getPointData(spline, i);
    }
    for (i = 0; i < 3; i++) {
        values[i] = _suspline_getValueData(spline, i);
    }
    nodeId = arg0->nodeId;
    i = 0;
    while (nodeId != -1) {
        cadbmgr_setCurrentNode(nodeId);
        _cadbfunc_getPosition(vectors[0]);
        _cadbfunc_getRotation(vectors[1]);
        _cadbfunc_getSpeed(values[2]);
        _cadbfunc_getFov(values[0]);
        _cadbfunc_getZoom(values[1]);
        _cadbfunc_getFlag(8, &sp40);
        _suspline_setPointEnabled(spline, i, sp40);
        vectors[0] += 3;
        vectors[1] += 3;
        values[2]++;
        values[0]++;
        values[1]++;
        i++;
        _cadbfunc_getNextNode(&nodeId);
    }
    ml_unwrapAngleSequence_vec3f(count, _suspline_getPointData(spline, 1));
}

void ncpoducam_setState(Struct_ncpoducam *arg0, s32 arg1, s32 state) {
    arg0->state = state;
    switch (state) {
        case 1:
            ncpoducam_freeSplines(arg0);
            ncpoducam_resetView(arg0);
            switch (arg0->type = cadbmgr_getNodeType(arg0->nodeId)) {
                case 8:
                    ncpoducam_initSplinet(arg0);
                    break;
                case 5:
                    ncpoducam_initSpline(arg0);
                    break;
                case 6:
                    ncpoducam_initActorSpline(arg0);
                    break;
            }
            break;
        case 3:
            _ncpod_entrypoint_12(camera_getPod(arg1), 0);
            break;
    }
}

s32 ncpoducam_update(s16 arg0, s32 arg1) {
    Struct_ncpoducam *camera = ncpoducam_getById(arg0);
    s32 r = 3;

    switch (camera->state) {
        case 0:
            break;
        case 1:
            ncpoducam_updateSplineValues(camera);
            r = func_80800854_ncpoducam(camera, arg1);
            if (r == 4) {
                return r;
            }
            if (camera->flags & 2) {
                if (camera->unk64) {
                    ncpoducam_updateSplineTiming(camera);
                } else {
                    camera->unk64 = 1;
                }
            }
            ncpoducam_updateView(camera, arg1);
            if (!(camera->flags & 2)) {
                ncpoducam_updateSplineTiming(camera);
            }
            r = ncpoducam_updatePathEnd(camera, arg1);
            break;
        case 2:
            r = func_80800854_ncpoducam(camera, arg1);
            if (r == 4) {
                return r;
            }
            ncpoducam_updateView(camera, arg1);
            break;
        case 3:
            break;
    }
    return r;
}

s32 ncpoducam_isWithinTimeRange(Struct_ncpoducam *arg0, f32 arg1) {
    switch (arg0->type) {
        case 8:
            return _susplinet_isWithinCurrentTimeRange(heap_getHandlePointer(arg0->splinetId), arg1);
        case 5:
        case 6:
            break;
    }
    return 0;
}

s32 ncpoducam_hasPassedTime(Struct_ncpoducam *arg0, f32 arg1) {
    switch (arg0->type) {
        case 8:
            return _susplinet_isTimeInRange(heap_getHandlePointer(arg0->splinetId), arg1);
        case 5:
        case 6:
            return _suspline_isTimeInRange(heap_getHandlePointer(arg0->splineId), arg1);
    }
    return 0;
}

f32 ncpoducam_getTime(Struct_ncpoducam *arg0) {
    switch (arg0->type) {
        case 8:
            return _susplinet_getTime(heap_getHandlePointer(arg0->splinetId));
        case 5:
        case 6:
            return _suspline_getTime(heap_getHandlePointer(arg0->splineId));
    }
    return 0.0f;
}

void ncpoducam_setTarget(Struct_ncpoducam *arg0, f32 *position) {
    ml_vec3f_copy(arg0->target, position);
}
