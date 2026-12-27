#include "common.h"

f32 time_getDelta(void);
void ml_getScaledVec3f(f32 *, f32 *, f32);
void ml_vec3f_sum(f32 *, f32 *, f32 *);

void sueggmove_updatePosition(u8 *this, f32 *arg1, f32 *arg2) {
    f32 max;
    f32 tmp[3];
    f32 dt = time_getDelta();

    *(f32 *)(this + 0x2C) += *(f32 *)(this + 0x34) * dt;
    max = *(f32 *)(this + 0x54) * dt;
    if (*(f32 *)(this + 0x2C) < max) {
        *(f32 *)(this + 0x2C) = max;
    }
    ml_getScaledVec3f(tmp, (f32 *)(this + 0x28), dt);
    ml_vec3f_sum(arg2, arg1, tmp);
}

Actor *actorList_getFromMarker(ActorMarker *);

void sueggmove_setOwner(ActorMarker *arg0, ActorMarker *arg1) {
    if (&arg1) {}
    actorList_getFromMarker(arg1)->unk3C = arg0;
}

ActorMarker *sueggmove_getOwner(ActorMarker *marker) {
    return actorList_getFromMarker(marker)->unk3C;
}

s32 sueggmove_entrypoint_2(ActorMarker *marker) {
    return *(s32 *)((u8 *) actor_getAdditionalMem(actorList_getFromMarker(marker), 0) + 0x34);
}

typedef struct {
    u8 pad0[0xC];
    s8 unkC;
    u8 unkD;
} Struct_su_eggmove_arg0;

void sueggmove_setCollisionActive(Struct_su_eggmove_arg0 *arg0) {
    if (arg0->unkD == 0) {
        arg0->unkC = 1;
        arg0->unkD = 8U;
    }
}

s32 collision_moveAlongSegment(f32 *, f32 *, f32 *, s32, f32);
void _sueggmove_setOwner();
typedef struct {
    u8 pad0[0xC];
    u8 unkC;
    u8 padD;
    u8 unkE;
    u8 padF;
    f32 unk10;
    u8 pad14[0x20];
    s32 unk34;
} Struct_sueggmove_12C;
void map_setPropHitCallback(void (*)(), ActorMarker *);
void map_clearPropHitCallback(void);
void ml_vec3f_clear(f32 vec[3]);
void ml_getSlopeTiltAndYaw(f32 *, f32 *, f32 *);
void ml_reflectVectorAcrossPlane(f32 *, f32 *, f32 *);
f32 ml_max_f(f32, f32);
f32 ml_normalizeAngle_f(f32);

void sueggmove_updateCollision(Actor *actor) {
    Struct_sueggmove_12C *local;
    f32 normal[3];
    f32 next[3];
    s32 *hit;
    local = (Struct_sueggmove_12C *)actor_getAdditionalMem(actor, 0);
    local->unkC = 0;
    sueggmove_updatePosition((u8 *)actor, actor->position, next);
    map_setPropHitCallback(_sueggmove_setOwner, actor->marker);
    hit = (s32 *)collision_moveAlongSegment(actor->position, next, normal, 0x24200A0, 15.0f);
    map_clearPropHitCallback();
    if (hit != NULL) {
        if (local->unkE == 0) {
            ml_vec3f_clear(&actor->actorDataf[4]);
            ml_getSlopeTiltAndYaw(normal, &actor->rotation[0], &actor->rotation[1]);
            actor->rotation[0] = ml_normalizeAngle_f(actor->rotation[0] - 90.0f);
        } else {
            ml_reflectVectorAcrossPlane(&actor->actorDataf[4], &actor->actorDataf[4], normal);
            actor->actorDataf[5] = ml_max_f(actor->actorDataf[5], 250.0f);
            sueggmove_setCollisionActive((Struct_su_eggmove_arg0 *)local);
        }
        local->unk34 = hit[2];
    }
    ml_vec3f_copy(actor->position, next);
    local->unk10 = -9000.0f;
}


u8 sueggmove_isCollisionActive(Actor *arg0) {
    return (*(u8 *)((s8 *)(actor_getAdditionalMem(arg0, 0)) + 0xC));
}

void sueggmove_setMovementEnabled(Actor *, s32);

void sueggmove_reset(Actor *actor) {
    u8 *data = actor_getAdditionalMem(actor, 0);

    actor->unk54 = 0.0f;
    actor->actorDataf[7] = 0.0f;
    ml_vec3f_clear(actor->actorDataf);
    data[0xC] = 0;
    data[0xE] = 0;
    data[0xF] = 0;
    data[0xD] = 0;
    sueggmove_setMovementEnabled(actor, 1);
}


void sueggmove_setBounceEnabled(Actor *arg0, s32 arg1) {
    (*(s8 *)((s8 *)(actor_getAdditionalMem(arg0, 0)) + 0xE)) = (s8) arg1;
}

void sueggmove_setGravityLimits(u8 *arg0, f32 arg1, f32 arg2) {
    *(f32 *)(arg0 + 0x34) = arg1;
    *(f32 *)(arg0 + 0x54) = arg2;
}


void sueggmove_setPosition(s32 arg0) {
    ml_vec3f_copy(arg0 + 0x28);
}


void sueggmove_setMovementEnabled(Actor *arg0, s32 arg1) {
    (*(s8 *)((s8 *)(actor_getAdditionalMem(arg0, 0)) + 0xF)) = (s8) arg1;
}

void sueggmove_update(Actor *actor) {
    u8 *data = actor_getAdditionalMem(actor, 0);
    f32 previous[3];

    if (data[0xD]) {
        data[0xD]--;
    }
    ml_vec3f_copy(previous, actor->position);
    if (data[0xF] == 1) {
        sueggmove_updateCollision(actor);
    }
    ml_getdiff_vec3f(actor->actorDataf, actor->position, previous);
}

s32 sueggmove_findCollision(f32 *start, f32 *end) {
    f32 normal[3];

    return collision_moveAlongSegment(start, end, normal, 0x24200A0, 15.0f);
}
