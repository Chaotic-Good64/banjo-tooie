#define MERGE_OWN__chbounce_entrypoint_5
#include "core2/1EE27C0.h"

extern s32 D_8012460C[];
void _chbounce_setSpawnAngle(f32);
void _chbounce_setSpawnYaw(f32);
void _chbounce_spawnFromActor(s32, Actor *);
void _chflamer_updateEvent(Actor *, ActorMarker *);
void _chfreezy_startFreeze(Actor *, s16 *);
s32 _gccubesearch_findPropsInRange(s32 *, s32 *, s16 **, s32, s32);
s32 _glhittableDll_getHitType(s32);
s32 _glhittableDll_getKnockback(s32);
s32 _glhittableDll_isSpecialHit(s32);
s32 _glhittableDll_getDamage(s32);
s32 _glhittableDll_getSpawnId(s32);
void _spawnQueue_bundleWithYaw_f32();
void _subaddiejoy_playRumble(Actor *, f32, f32);
ActorData *actor_getActorData(Actor *);
void actorMarker_setCollisionRadiusCallback(s32 (*)(), Actor *);
void actor_clearHitCallback(void);
void actorMarker_getRotation(ActorMarker *, s16 *);
void actorMarker_getPosition(ActorMarker *, f32 *);
f32 actorMarker_getCollisionRadius(ActorMarker *);
f32 ml_getConeCosLimit(f32 *, f32 *, f32, f32);
s32 ml_isVectorInCone(f32 *, f32 *, f32, f32);
f32 ml_getYawBetween(f32 *, f32 *);
s32 character_hasStateInterruptHandler(s32);
s32 func_800F70EC(s32);
s32 actorData_hasFlags(ActorData *, s32);
f32 func_8010CD28(Actor *);
s32 sfxsource_playPooled(s32, s32, f32 *, s32 *);
s32 actor_shouldDropReward(Actor *);
void actor_spawnHitEffectAtCenter(Actor *, s32);
extern u8 D_8012464C[];
typedef struct { s16 unk0; u8 pad2[0xE]; } Struct_801245A0;
extern Struct_801245A0 D_801245A0[];
typedef struct { u8 pad0[8]; u16 unk8; } Struct_80108EF4;
void actor_spawnImpactEffect(s32, s32, s32, s32);

extern s32 D_801245D0;
extern s32 D_801245E4;
extern s32 D_801245F8;

void* func_80108ED0(void)
{
    return &D_801245D0;
}

void* func_80108EDC(void)
{
    return &D_801245E4;
}

void* func_80108EE8(void) 
{
    return &D_801245F8;
}

s32 func_80108EF4(Struct_80108EF4 *arg0, s32 arg1) {
    return arg0->unk8 == 0x23A;
}

#define SPAWN(id, position, yaw) \
    _chbaddiesetup_addCallbackWithFiveArgs(_spawnQueue_bundleWithYaw_f32, id, ((s32 *) position)[0], ((s32 *) position)[1], ((s32 *) position)[2], *(s32 *) &yaw)

void actor_applyHit(ActorMarker *arg0, ActorMarker *arg1, s32 arg2) {
    Actor *actor;
    s32 spawnId;
    s32 joy;
    s32 damage;
    s32 hitType;
    ActorData *actorData;
    s32 isPlayer;
    s32 id;
    s32 left;
    f32 distance;
    f32 position[3];
    s16 rotation[3];
    f32 yaw;
    f32 spawnPosition[3];
    s32 sp50;
    s16 *found;
    s32 cube[3];
    f32 y;
    s32 lost;

    actor = actorList_getFromMarker(arg0);
    spawnId = _glhittableDll_getSpawnId(arg2);
    joy = _glhittableDll_getKnockback(arg2);
    damage = _glhittableDll_getDamage(arg2);
    hitType = _glhittableDll_getHitType(arg2);
    actorData = actor_getActorData(actor);
    isPlayer = arg1->unk24_22 == 0;
    if (isPlayer) {
        id = arg1->unk18_5;
        if (!func_800F70EC(id) || !character_hasStateInterruptHandler(id)) {
            if (_glhittableDll_isSpecialHit(arg2)) {
                return;
            }
        }
    }
    if (hitType == 0) {
        if (damage == 0 && arg1->unk24_22 != 0) {
            return;
        }
        if (damage <= 0) {
            damage = 1;
        }
    }
    if (damage != 0) {
        lost = actorData_hasFlags(actorData, 0x80000020) ? damage : 100 / damage;
        left = actor->unk5C[hitType] - lost;
        lost = (left < 0) ? 0 : left;
        if ((actor->unk5C[hitType] = lost) != 0 && damage >= 2) {
            joy /= 2;
        }
    }
    if (joy != 0) {
        actorMarker_getPosition(arg1, position);
        distance = ml_getYawBetween(position, actor->position);
        _chbounce_setSpawnYaw(distance);
        _chbounce_setSpawnAngle(distance);
        if (actor->unk64_25) {
            _chbounce_spawnFromActor(joy + 10, actor);
        } else {
            _chbounce_spawnFromActor(joy + 5, actor);
        }
    }
    if (damage != 0) {
        switch (hitType) {
            case 2:
                if (actorData_hasFlags(actorData, 0x2000000)) {
                    actor_spawnHitEffectAtCenter(actor, (s32) arg1);
                }
                break;
            case 1:
                if (actorData_hasFlags(actorData, 0x1000000)) {
                    actor_spawnHitEffectAtCenter(actor, (s32) arg1);
                }
                break;
        }
        if (actorData_hasFlags(actorData, 0x80020000) && arg1->unk24_22 == 0x26D) {
            _chflamer_updateEvent(actor, arg1);
        }
        if (actorData_hasFlags(actorData, 0x200) && arg1->unk24_22 == 0x26E) {
            actorMarker_getRotation(arg1, rotation);
            _chfreezy_startFreeze(actor, rotation);
        }
        if (actor->unk5C[hitType] == 0 || (hitType != 0 && actorData_hasFlags(actorData, 0x10000))) {
            if (actor->unk5C[hitType] != 0) {
                hitType--;
            }
            if (hitType != 2) {
                actor->unk5C[hitType] = 0x63;
            }
            if (hitType == 2 && spawnId != 0) {
                if (actor_shouldDropReward(actor)) {
                    yaw = func_8010CD28(actor) + 180.0f;
                    ml_vec3f_to_vec3i(cube, actor->position);
                    if (arg0->unk4 != NULL) {
                        refPoints_getPosition(arg0->unk4, 0xE, spawnPosition);
                    }
                    actorMarker_setCollisionRadiusCallback(func_80108EF4, actor);
                    if (arg0->unk4 != NULL && !(0.0f == spawnPosition[0] && 0.0f == spawnPosition[1] && 0.0f == spawnPosition[2])) {
                        SPAWN(spawnId + 2, spawnPosition, yaw);
                    } else if (actorData_hasFlags(actorData, 0x81000000) && _gccubesearch_findPropsInRange(cube, &sp50, &found, 3, (s32) (actorMarker_getCollisionRadius(arg0) * 4.0f))) {
                        ml_vec3s_to_vec3f(spawnPosition, found);
                        SPAWN(spawnId + 2, spawnPosition, yaw);
                    } else {
                        y = actor->position[1] + actorMarker_getCollisionRadius(arg0);
                        _chbaddiesetup_addCallbackWithFiveArgs(_spawnQueue_bundleWithYaw_f32, spawnId + 2, *(s32 *) &actor->position[0], *(s32 *) &y, *(s32 *) &actor->position[2], *(s32 *) &yaw);
                    }
                    actor_clearHitCallback();
                }
            }
            marker_callCollisionCallback(arg0, arg1, hitType);
        }
        if (hitType != 0 && joy != 0) {
            sfxsource_setSoundId((actor->unk6C_9 == 0x31E) ? 0x41F : 0x415);
            sfxsource_playPooled(1, actor->unk70_0, actor->position, D_8012460C);
            if (actorData_hasFlags(actorData, 0x2000000) || actorData_hasFlags(actorData, 0x1000000)) {
                _subaddiejoy_playRumble(actor, 1.0f, 0.25f);
            }
        }
    }
}

extern s32 D_8012461C;
s32 particleEmitter_spawnFromCommands(f32[3], f32[3], f32, s32, s32*);
void actor_spawnHitParticles(f32 *arg0, f32 arg1) {
    particleEmitter_spawnFromCommands(arg0, arg0, arg1, 3, &D_8012461C);
}

void *actor_getHitParticleCommands(void) {
    return D_8012464C;
}

s16 actor_getHitEffectType(s32 i) {
    return D_801245A0[i].unk0;
}

void actor_spawnImpactEffect(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    f32 position[3];
    s32 kind;
    s32 emitter;

    if (!_subaddiecustomhits_getHitPosition((Actor *) arg0, position, 0)) {
        ml_vec3f_copy(position, (f32 *) arg1);
    }
    if (arg2 != 0) {
        kind = (((ActorMarker *) arg2)->unk24_22 == 0) ? 0 : 1;
    } else {
        kind = 0;
    }
    if (arg3) {
        emitter = func_800B53A4(0xA);
        kind = actor_getHitEffectType(kind);
        particleEmitter_setAsset(emitter, kind);
        func_800BABB8(emitter, position, position, 1.0f, actor_getHitParticleCommands());
    }
    actor_spawnHitParticles(position, 1.0f);
}

void actor_getCenterPosition(Actor*, f32*);
void actor_spawnHitEffectAtCenter(Actor *arg0, s32 arg1) {
    f32 sp1C[3];

    actor_getCenterPosition(arg0, sp1C);
    actor_spawnImpactEffect((s32)arg0, (s32)sp1C, arg1, 1);
}

void func_8010963C(s32 arg0, s32 arg1, s32 arg2) {
    actor_spawnImpactEffect(arg0, arg1, arg2, 1);
}

void actor_spawnHitParticlesAtPosition(s32 arg0) {
    f32 sp2C[3];
    s32 sp28;

    if (_subaddiecustomhits_getHitPosition(arg0, sp2C, 0) != 0) {
        sp28 = func_800B53A4(0xA);
        particleEmitter_setAsset(sp28, actor_getHitEffectType(2));
        func_800BABB8(sp28, sp2C, sp2C, 1.0f, actor_getHitParticleCommands());
    }
}

void actor_spawnHitBurstAtCenter(Actor *arg0, s32 arg1) {
    f32 sp1C[3];

    actor_getCenterPosition(arg0, sp1C);
    actor_spawnImpactEffect((s32)arg0, (s32)sp1C, arg1, 0);
}

void actor_spawnDustCloud(s32, s32, s32, s32, f32, s32, s32, s32);
void actor_spawnDustPuffs(s32 arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    actor_spawnDustCloud(arg0 + 4, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
}

extern s32 D_80124688;
f32 rand_fBounded(f32, f32);
s32 rand_iBounded(s32, s32);
void dustEmitter_spawnPuff(f32 *, f32 *, s32 *, s32, f32, f32, s32, s32, s32);

void actor_spawnDustCloud(s32 arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    f32 spA4[3];
    f32 sp98[3];
    s32 i;

    sp98[0] = ((f32 *) arg0)[0];
    sp98[2] = ((f32 *) arg0)[2];
    for (i = 0; i < arg1; i++) {
        sp98[1] = ((f32 *) arg0)[1] + rand_fBounded((f32) arg2, (f32) arg3);
        spA4[1] = rand_fBounded(4.0f, 10.0f);
        spA4[0] = rand_fBounded(-8.0f, 8.0f);
        spA4[2] = rand_fBounded(-8.0f, 8.0f);
        dustEmitter_spawnPuff(sp98, spA4, &D_80124688, 1, arg4, 50.0f, arg5, rand_iBounded(arg6, arg7), 0);
    }
}

typedef struct {
    u8 pad0[0xC];
    s32 (*unkC)(ActorMarker *, f32 *, f32, f32 *, s32);
} Struct_801098D0;

s32 marker_isTouchingSphere(f32 *arg0, f32 arg1, ActorMarker *arg2) {
    f32 sp4C[3];
    f32 sp48;
    f32 sp38[4];
    Struct_801098D0 *temp_v0;
    s32 temp_v0_3;

    if (arg2->unkC != 0) {
        temp_v0 = ((Struct_801098D0 *(*)(void))arg2->unkC)();
        if (temp_v0->unkC != NULL) {
            temp_v0_3 = temp_v0->unkC(arg2, arg0, arg1, sp38, arg2->unk18_1);
            if (temp_v0_3 != 0) {
                arg2->unk18_17 = temp_v0_3;
                return 1;
            }
            return 0;
        }
    }
    sp48 = actorMarker_getClosestPoint((s32)arg2, sp4C) + arg1;
    ml_vec3f_subtract(sp4C, arg0);
    return (ml_vec3f_magnitude_sq(sp4C) < sp48 * sp48) ? 1 : 0;
}

typedef struct {
    ActorMarker *marker;
    s32 unk4;
    u32 pad8_5 : 27;
    u32 unk8_4 : 1;
    u32 pad8_1 : 3;
    u32 unk8_0 : 1;
} Struct_801099D0_prop;

typedef struct {
    u8 pad0[0x10];
    s32 (*unk10)(ActorMarker *, ActorMarker *);
} Struct_801099D0_callbacks;

s32 *cube_getNearbyCubesWithBoundary(f32 *);
Struct_801099D0_prop *cube_getProps(s32);
Struct_801099D0_prop *cube_getPropsEnd(s32);
s16 collision_getSourceKind(s32 *);
s32 _glhittableDll_dispatchHit(ActorMarker *, ActorMarker *);

s32 actor_hitActorsInSphere(f32 *arg0, f32 arg1, s32 arg2, s32 (*arg3)(Actor *, s32), s32 arg4, ActorMarker *arg5) {
    s32 result;
    s32 *cube;
    s32 mask;
    Struct_801099D0_prop *prop;
    Struct_801099D0_prop *end;
    ActorMarker *marker;
    Actor *actor;
    Struct_801099D0_callbacks *callbacks;

    result = FALSE;
    cube = cube_getNearbyCubesWithBoundary(arg0);
    mask = (collision_getSourceKind(NULL) != 0) ? 1 << (collision_getSourceKind(NULL) - 1) : 0;
    for (; *cube != 0; cube++) {
        prop = cube_getProps(*cube);
        end = cube_getPropsEnd(*cube);
        for (; prop < end; prop++) {
            if (!prop->unk8_4 || !prop->unk8_0) {
                continue;
            }
            marker = prop->marker;
            if (marker == arg5 || !marker->unk28_9 || !marker->unk18_16 || marker->unk14 == 0 || marker->unk14 == 0xFFFF) {
                continue;
            }
            actor = actorList_getFromMarker(marker);
            if (actor->unk64_17 || (actor->unk64_0 & mask)) {
                continue;
            }
            if ((arg3 == NULL || arg3(actor, arg4)) && marker_isTouchingSphere(arg0, arg1, marker)) {
                callbacks = (Struct_801099D0_callbacks *)actorMarker_getCallbacks(marker);
                if (callbacks->unk10 == NULL || callbacks->unk10(marker, arg5)) {
                    result = TRUE;
                    if (!_glhittableDll_dispatchHit(arg5, marker)) {
                        marker_callCollisionCallback(marker, arg5, arg2);
                    }
                }
            }
        }
    }
    return result;
}

s32 actor_hitActorsInSphere(f32 *, f32, s32, s32 (*)(Actor *, s32), s32, ActorMarker *);

s32 func_80109BEC(f32 *arg0, f32 arg1, s32 arg2, s32 (*arg3)(Actor *, s32), s32 arg4, ActorMarker *arg5) {
    return actor_hitActorsInSphere(arg0, arg1, arg2, arg3, arg4, arg5);
}

s32 actor_hitActorsInSphereWithCallback(f32 *arg0, f32 arg1, s32 arg2, s32 (*arg3)(Actor *, s32)) {
    return actor_hitActorsInSphere(arg0, arg1, arg2, arg3, 0, NULL);
}

void actor_hitActorsInSphereAsMarker(f32 *arg0, f32 arg1, s32 arg2, s32 (*arg3)(Actor *, s32), s32 arg4, ActorMarker *arg5, s32 arg6) {
    u32 sp28;
    u32 temp_t7;
    temp_t7 = arg5->unk24_22;
    sp28 = temp_t7;
    arg5->unk24_22 = arg6;
    actor_hitActorsInSphere(arg0, arg1, arg2, arg3, arg4, arg5);
    arg5->unk24_22 = sp28;
}

s32 actor_dispatchSphereHits(f32 *arg0, f32 arg1, ActorMarker *arg2) {
    s32 result;
    s32 *cube;
    s32 mask;
    Struct_801099D0_prop *prop;
    Struct_801099D0_prop *end;
    ActorMarker *marker;
    Actor *actor;
    Struct_801099D0_callbacks *callbacks;

    result = FALSE;
    cube = cube_getNearbyCubesWithBoundary(arg0);
    mask = (collision_getSourceKind(NULL) != 0) ? 1 << (collision_getSourceKind(NULL) - 1) : 0;
    for (; *cube != 0; cube++) {
        prop = cube_getProps(*cube);
        end = cube_getPropsEnd(*cube);
        for (; prop < end; prop++) {
            if (!prop->unk8_4 || !prop->unk8_0) {
                continue;
            }
            marker = prop->marker;
            if (marker == arg2 || !marker->unk28_9 || !marker->unk18_16 || marker->unk14 == 0 || marker->unk14 == 0xFFFF) {
                continue;
            }
            if (marker->unk24_22 == arg2->unk24_22) {
                continue;
            }
            actor = actorList_getFromMarker(marker);
            if (actor->unk64_17 || (actor->unk64_0 & mask)) {
                continue;
            }
            if (marker_isTouchingSphere(arg0, arg1, marker)) {
                callbacks = (Struct_801099D0_callbacks *)actorMarker_getCallbacks(marker);
                if (callbacks->unk10 == NULL || callbacks->unk10(marker, arg2)) {
                    result = TRUE;
                    actor->unk70_1 = TRUE;
                    if (!_glhittableDll_dispatchHit(arg2, marker)) {
                        marker_callCollisionCallback(marker, arg2, 1);
                    }
                }
            }
        }
    }
    return result;
}

s32 actor_hasFlags(Actor* arg0, s32 arg1)
{
    return arg0->unk64_0 & arg1;
}

void actor_setFlags(Actor* arg0, s32 arg1)
{
    arg0->unk64_0 = arg1;
}

void actor_clearFlags(Actor* arg0, s32 arg1)
{
    arg0->unk64_0 &= ~arg1;
}

void actor_addFlags(Actor* arg0, s32 arg1)
{
    arg0->unk64_0 |= arg1;
}

void actor_sendTouchedEvent(ActorMarker* arg0, s32 arg1)
{
    event_sendToActorByMarker(arg0, EVENT_3E_ACTOR_TOUCHED, arg1);
    if (arg1) {}
}

void func_80109F40(ActorMarker* arg0, s32 arg1)
{
    event_sendToActorByMarker(arg0, 0x3F, arg1);
    if (arg1) {}
}

void func_80109F68(ActorMarker* arg0, s32 arg1)
{
    event_sendToActorByMarker(arg0, 0x40, arg1);
    if (arg1) {}
}

void func_80109F90(ActorMarker* arg0, s32 arg1)
{
    event_sendToActorByMarker(arg0, 0x41, arg1);
    if (arg1) {}
}

void func_80109FB8(ActorMarker* arg0, ActorMarker* arg1)
{
    actorList_getFromMarker(arg1)->unk3C = arg0;
    if (arg1) {}
}

typedef struct { u8 pad0[0x1B]; u8 unk1B_7 : 7; u8 unk1B_0 : 1; } Struct_80109FE8;
void actor_setMarkerCollisionFlag(Actor *arg0, s32 arg1) {
    if (arg1 != 0) {
        ((Struct_80109FE8 *)arg0->marker)->unk1B_0 = 0;
        return;
    }
    ((Struct_80109FE8 *)arg0->marker)->unk1B_0 = 1;
}

ActorMarker *actor_findHomingTarget(f32 *arg0, f32 *arg1, f32 arg2, f32 arg3, s32 arg4) {
    s32 *cube;
    s32 mask;
    f32 limit;
    f32 best;
    f32 target[3];
    ActorMarker *result;
    ActorMarker *marker;
    Struct_801099D0_prop *prop;
    Struct_801099D0_prop *end;
    Actor *actor;
    f32 distance;
    f32 *points;
    s32 count;
    f32 center[3];
    f32 point[3];
    f32 offset[3];
    s32 pad[2];

    cube = cube_getNearbyCubesWithBoundary(arg0);
    mask = (collision_getSourceKind(NULL) != 0) ? 1 << (collision_getSourceKind(NULL) - 1) : 0;
    ml_vec3f_copy(target, arg1);
    limit = ml_getConeCosLimit(arg0, target, arg2, arg3);
    best = 1e8f;
    result = NULL;
    for (; *cube != 0; cube++) {
        prop = cube_getProps(*cube);
        end = cube_getPropsEnd(*cube);
        for (; prop < end; prop++) {
            if (!prop->unk8_4 || !prop->unk8_0) {
                continue;
            }
            marker = prop->marker;
            if (arg4 + 1 && arg4 != marker->unk24_22) {
                continue;
            }
            if (!marker->unk28_9 || marker->unk14 == 0 || marker->unk14 == 0xFFFF || !marker->unk18_16) {
                continue;
            }
            actor = actorList_getFromMarker(marker);
            if (!actor->unk94_17) {
                continue;
            }
            if (actor->unk64_17 || (actor->unk64_0 & mask)) {
                continue;
            }
            count = event_sendToActor(actor, 0xA2, 0);
            if (count > 0) {
                points = event_getPointerArg();
            } else {
                actor_getCenterPosition(actor, center);
                points = center;
                count = 1;
            }
            while (count--) {
                ml_vec3f_copy(point, points);
                ml_getdiff_vec3f(offset, point, arg0);
                distance = ml_vec3f_magnitude_sq(offset);
                if (distance < best && ml_isVectorInCone(offset, target, arg2, limit)) {
                    best = distance;
                    result = marker;
                }
                points += 3;
            }
        }
    }
    return result;
}

void actor_getClosestTargetPoint(Actor *actor, f32 *arg1, f32 *arg2) {
    f32 *point;
    f32 dist;
    f32 min_dist;
    f32 sp48[3];
    s32 count;

    count = event_sendToActor(actor, 0xA2, 0);
    if (count > 0) {
        point = event_getPointerArg();
        min_dist = 1e8f;
        while (count--) {
            ml_vec3f_copy(sp48, point);
            dist = ml_vec3f_distance_sq(sp48, arg2);
            if (dist < min_dist) {
                ml_vec3f_copy(arg1, sp48);
                min_dist = dist;
            }
            point += 3;
        }
    } else {
        actorMarker_getClosestPoint((s32)actor->marker, arg1);
    }
}

void actor_setCollisionScale(Actor* arg0, f32 arg1)
{
    arg0->unk92 = (s16)(256.0f * arg1);
}

f32 actor_getCollisionScale(Actor* arg0)
{
    return (f32)arg0->unk92 * 0.00390625f;
}

extern u8 D_8012762C;

s32 actor_shouldDropReward(Actor *actor) {
    if (actor_hasDataFlags(actor, 0x8000)) {
        return 1;
    }
    switch (D_8012762C) {
        case 19:
            return rand_percentChance(1.0f);
        case 16:
            return rand_percentChance(0.8999939f);
        case 15:
            return rand_percentChance(0.7999878f);
        case 18:
            return rand_percentChance(0.69999695f);
        case 20:
            return rand_percentChance(0.59999084f);
        case 21:
            return rand_percentChance(0.5f);
        case 22:
            return rand_percentChance(0.3999939f);
        case 23:
            return rand_percentChance(0.2999878f);
        case 24:
            return rand_percentChance(0.19999695f);
        case 25:
            return rand_percentChance(0.099990845f);
        case 26:
            return rand_percentChance(0.8999939f);
    }
    return 1;
}

s32 actor_disableCollision(Actor* arg0)
{
    return actor_setCollision(arg0,0);
}

s32 actor_enableCollision(Actor* arg0)
{
    return actor_setCollision(arg0,1);
}

s32 actor_setCollision(Actor* arg0, s32 arg1)
{
    s32 currentState;

    currentState = actor_getCollision(arg0);
    if (arg1 != 0)
    {
        arg0->marker->unk28_9 = 1;
    }
    else
    {
        arg0->marker->unk28_9 = 0;
    }
    return currentState;
}

u32 actor_getCollision(Actor* arg0)
{
    return arg0->marker->unk28_9;
}

void actor_disableMarkerCollision(Actor* arg0)
{
    arg0->marker->unk0->unkA_3 = 0;
}

void actor_enableMarkerCollision(Actor* arg0)
{
    arg0->marker->unk0->unkA_3 = 1;
}

u32 actor_setMarkerCollision(Actor* arg0, s32 arg1)
{
    s32 returnVal;
    returnVal = arg0->marker->unk0->unkA_3;
    arg0->marker->unk0->unkA_3 = (arg1) ? 1 : 0;
    return returnVal;
}

u32 actor_hasMarkerCollision(Actor* arg0)
{
    return arg0->marker->unk0->unkA_3;
}

s32 actor_hasLineOfSightToPlayer(Actor* arg0, s32 arg1)
{
    f32 sp34[3];
    f32 sp28[3];
    f32 sp1C[3];

    if (func_800F4B4C(arg1) == 0)
    {
        return 0;
    }
    character_getFirstHitSpherePosition(arg1, &sp28);
    actor_getCenterPosition(arg0, &sp34);
    if (collision_findLineHit(sp28, sp34, sp1C, 0x4A0021) != 0)
    {
        return 0;
    }
    return 1;
}
