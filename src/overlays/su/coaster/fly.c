#include "su/coasterfly.h"
#include "core1/1E2B200.h"
#include "core2/1E691A0.h"
#include "core2/1E97EF0.h"
#include "core2/1E9A960.h"
#include "core2/1EA5180.h"
#include "core2/1EB2840.h"
#include "core2/1EB5980.h"
#include "core2/1EC4CC0.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC070.h"
#include "core2/1EDFED0.h"
#include "core2/1EE06E0.h"
#include "core2/1EE27C0.h"
#include "core2/1EE4270.h"
#include "core2/1EE5DF0.h"
#include "core2/1EE7080.h"
#include "ch/baddiesetup.h"
#include "gl/hittabledll.h"
#include "su/baddieDll.h"
#include "su/baddieaudioquick.h"
#include "su/baddiefade.h"
#include "su/baddiejoy.h"
#include "su/baddierouteDll.h"
#include "su/chase.h"
#include "su/expression.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} CoasterFlySound;

typedef struct {
    s16 unk0;
    s16 unk2;
    CoasterFlySound sounds[4];
    s16 unk24;
    s16 unk26;
} CoasterFlyData;

typedef struct {
    u8 pad0[0x6];
    u16 unk6;
    u8 pad8[0x4];
    f32 unkC;
    u32 unk10_24 : 8;
    u32 unk10_20 : 4;
    u32 unk10_19 : 1;
    u32 pad10_16 : 3;
    s16 unk12[3];
    s16 unk18;
} CoasterFlyMem;

typedef struct {
    u8 pad0[0x1A];
    u16 unk1A_5 : 11;
    u16 pad1A_0 : 5;
} Struct_sucoasterfly_FA8_marker;

void _chflamer_updateEvent(Actor *, ActorMarker *);
void _chfreezy_startFreeze(Actor *, s16 *);
s32 _glhittableDll_getHitType(s32);
s32 _glhittableDll_getDamage(s32);
s32 _glhittableDll_getSpawnId(s32);
void _subaddiejoy_playRumble(Actor *, f32, f32);
f32 _subaddiejoy_updateStickYaw(Actor *);
s32 _sucoasterflydata_findActorType(Actor *);
CoasterFlyData *_sucoasterflydata_getConfig(s32);
void *_sucoasterflydata_getSoundEvents(s32, s32 *);
s32 _sucoasterflydata_getMinSpeed(s32);
s32 _sucoasterflydata_getMaxSpeed(s32);
s32 _sucoasterflydata_getCruiseSpeed(s32);
void _suegg_getVelocity(Actor *, f32 *);
s32 _sueggmisc_isEggActor(ActorMarker *);
void _suexpression_getGazeAngles(SUEXPRESSION_STRUCT_2 *, f32 *, f32 *);
void actorMarker_setCollisionRadiusCallback(s32, s32);
void actor_clearHitCallback(void);
s32 ml_isSphereTouchingSphere(f32 *, f32, f32 *, f32);
s32 func_800F70EC(s32);
void actor_loopAnim(Actor *);
int actor_hasStateAnim(Actor *, s32);
s32 actor_setRandomIdealYawAtInterval(Actor *, s32, s32, f32, f32, f32);
int actor_hasShadow(Actor *);
f32 actor_getShadowHeight(Actor *, s32);
s32 actor_hasStorageState(Actor *);
s32 actor_isStorageStateFour(Actor *);
f32 actor_getStorageSpeed(void);
s32 func_80108EF4();
void actor_spawnHitEffectAtCenter(Actor *, ActorMarker *);
s32 actor_shouldDropReward(Actor *);
void camera_getTargetPosition(f32 *);

s32 sucoasterfly_findFloor(Actor *actor, f32 *arg1, f32 arg2, f32 arg3);
void sucoasterfly_freeExpression(Actor* arg0);
void sucoasterfly_playSoundAtFrame(Actor *actor, s32 index);
void sucoasterfly_setState(Actor *actor, s32 nextState);
s32 sucoasterfly_startTurn(Actor *actor);
s32 sucoasterfly_startRide(Actor *actor);
void sucoasterfly_updateHeight(Actor *actor);
s32 sucoasterfly_leaveRide(Actor *actor);
void sucoasterfly_getPlayerBounds(Actor *actor);
void sucoasterfly_updateSpeed(Actor *actor);
void sucoasterfly_setExpressionState(Actor *arg0);
void sucoasterfly_initExpression(Actor *actor);
void sucoasterfly_playSound(Actor *actor, s32 index);
f32 sucoasterfly_getFlightHeight(Actor *actor);

extern u8 D_80802280_sucoasterfly[];
extern s32 D_80802294_sucoasterfly[];
extern s32 D_808022AC_sucoasterfly[];
extern s32 D_808022BC_sucoasterfly[];

void *sucoasterfly_getConfigTable(void) {
    return D_80802280_sucoasterfly;
}

s32 sucoasterfly_init(Actor *actor, s32 size) {
    CoasterFlyMem *mem;
    f32 floor;

    mem = (CoasterFlyMem *) actor_resizeAdditionalMem(actor, 0, size + 0x1C);
    mem->unk10_20 = _sucoasterflydata_findActorType(actor);
    _subaddierouteDll_initSearchResult(actor, mem, actor->position);
    mem->unkC = 0.0f;
    floor = actor->position[1] - 400.0f;
    sucoasterfly_findFloor(actor, &floor, 50.0f, -1500.0f);
    mem->unk18 = actor->position[1] - floor;
    return 1;
}

void sucoasterfly_free(Actor* arg0)
{
    sucoasterfly_freeExpression(arg0);
}

void sucoasterfly_update(Actor *actor) {
    CoasterFlyMem *mem = (CoasterFlyMem *) actor_getAdditionalMem(actor, 0);
    f32 yaw;
    f32 delta = time_getDelta();

    if (actor->unk7A_2) {
        return;
    }
    timer_reachedZero(&actor->unk58);
    yaw = actor->rotation[1];
    if (actor_getAdditionalMem(actor, 1)) {
        _suexpression_update(actor_getAdditionalMem(actor, 1), actor->marker, 0);
    }
    switch (actor->unk70_10) {
        case 1:
            sucoasterfly_playSoundAtFrame(actor, 0);
            if (actor->unk64_29) {
                if (_subaddiejoy_updateStickMovement(actor, &actor->unk54, 3) > 0.2f) {
                    sucoasterfly_setState(actor, 3);
                }
                sucoasterfly_startTurn(actor);
            } else {
                if (!sucoasterfly_startRide(actor) && actor->unk58 <= 0.0f && rand_percentChance(0.02f)) {
                    sucoasterfly_setState(actor, 3);
                }
                actor_setRandomIdealYawAtInterval(actor, 0x3F, 0, 0.3f, 20.0f, 40.0f);
            }
            func_80102BF8(actor, 0.1f, 4.0f, 150.0f);
            sucoasterfly_updateHeight(actor);
            break;
        case 2:
            sucoasterfly_playSoundAtFrame(actor, 0);
            func_80102BF8(actor, 0.1f, 4.0f, 150.0f);
            if (actor_isNearIdealYaw(actor, 6.0f)) {
                sucoasterfly_setState(actor, 3);
            }
            break;
        case 3: {
            f32 pad[3];
            f32 joy;

            sucoasterfly_playSoundAtFrame(actor, 0);
            if (actor->unk64_29) {
                joy = _subaddiejoy_updateStickMovement(actor, &actor->unk54, 3);
                func_80102BF8(actor, 0.1f, 4.0f, 150.0f);
                if (joy == 0.0f) {
                    sucoasterfly_setState(actor, 1);
                }
                sucoasterfly_startTurn(actor);
            } else {
                if (_subaddierouteDll_isUpdateFrame(actor)) {
                    _subaddierouteDll_findOpenRouteDirection(actor, mem, actor->rotation[1], actor->unk54, actor_getStorageSpeed() * 300.0f, 0x4802);
                    mem->unk10_24 = mem->unk6;
                }
                if (!sucoasterfly_startRide(actor) && actor->unk58 <= 0.0f && rand_percentChance(0.02f)) {
                    sucoasterfly_setState(actor, 1);
                }
                _subaddierouteDll_updateIdealYaw(actor, mem, mem->unk10_24, 0.1f, 4.0f, 150.0f);
            }
            sucoasterfly_updateHeight(actor);
            break;
        }
        case 4:
            sucoasterfly_playSoundAtFrame(actor, 0);
            if (_subaddierouteDll_isUpdateFrame(actor)) {
                actor->unk54 = func_8010CD28(actor);
                _subaddierouteDll_findOpenRouteDirection(actor, mem, actor->rotation[1], actor->unk54, actor_getStorageSpeed() * 300.0f, 0x4802);
                mem->unk10_24 = mem->unk6;
            }
            _subaddierouteDll_updateIdealYaw(actor, mem, mem->unk10_24, 0.1f, 4.0f, 180.0f);
            sucoasterfly_updateHeight(actor);
            if (actor->unk64_29) {
                sucoasterfly_setState(actor, 1);
            } else if (!sucoasterfly_leaveRide(actor) && actor_isNearIdealYaw(actor, 20.0f)) {
                if (actor_hasStateAnim(actor, 5)) {
                    sucoasterfly_setState(actor, 5);
                } else {
                    sucoasterfly_setState(actor, 6);
                }
            }
            break;
        case 5:
            sucoasterfly_playSoundAtFrame(actor, 1);
            if (_subaddierouteDll_isUpdateFrame(actor)) {
                actor->unk54 = func_8010CD28(actor);
                _subaddierouteDll_findOpenRouteDirection(actor, mem, actor->rotation[1], actor->unk54, actor_getStorageSpeed() * 300.0f, 0x4802);
                mem->unk10_24 = mem->unk6;
            }
            _subaddierouteDll_updateIdealYaw(actor, mem, mem->unk10_24, 0.1f, 4.0f, 180.0f);
            sucoasterfly_updateHeight(actor);
            if (!sucoasterfly_leaveRide(actor) && actor_isAnimStopped(actor)) {
                sucoasterfly_setState(actor, 6);
            }
            break;
        case 6: {
            s32 pad[2];
            f32 target[3];
            f32 radius;
            f32 angle;
            f32 direction[3];
            s32 pad2;
            s32 flags;
            s32 pad3;

            radius = character_getBoundingSphere(character_getActiveIndex(), target);
            sucoasterfly_playSoundAtFrame(actor, 0);
            if (!ml_isSphereTouchingSphere(actor->position, 300.0f, target, radius)) {
                sucoasterfly_getPlayerBounds(actor);
            }
            if (actor->unk64_29) {
                if (_subaddiejoy_updateStickYaw(actor) > 0.0f) {
                    angle = ml_balancedNormalizeAngle_diff_f(actor->unk54, actor->rotation[1]);
                    if (angle < -30.0f) {
                        actor->unk54 = actor->rotation[1] - 30.0f;
                    } else if (angle > 30.0f) {
                        actor->unk54 = actor->rotation[1] + 30.0f;
                    }
                }
            } else {
                actor->unk54 = func_80102D78(actor, actor->actorDataf);
            }
            func_80102BF8(actor, 0.1f, 4.0f, 180.0f);
            if (sucoasterfly_leaveRide(actor)) {
                break;
            }
            flags = actor->unk64_29 ? 0x604027 : 0x600307;
            sucoasterfly_updateSpeed(actor);
            ml_getdiff_vec3f(direction, actor->actorDataf, actor->position);
            ml_vec3f_set_length(direction, actor->actorDataf[3]);
            ml_getHorizontalOffsetByYaw(&actor->actorDataf[4], actor->rotation[1], ml_vec2f_magnitude(direction));
            actor->actorDataf[5] = direction[1];
            if (actor_updateMovement(actor, flags) & 0x24) {
                sucoasterfly_setState(actor, 8);
            } else if (!ml_isAngleWithin(actor->rotation[1], func_80102D78(actor, actor->actorDataf), 100.0f)) {
                sucoasterfly_setState(actor, 7);
            }
            break;
        }
        case 7: {
            s32 flags = actor->unk64_29 ? 0x604027 : 0x600307;

            sucoasterfly_playSoundAtFrame(actor, 0);
            func_80102BF8(actor, 0.1f, 4.0f, 150.0f);
            sucoasterfly_updateSpeed(actor);
            if (actor->actorDataf[3] > 30.0f) {
                ml_vec3f_set_length(&actor->actorDataf[4], actor->actorDataf[3]);
                if ((actor_updateMovement(actor, flags) & 0x24) || actor->actorDataf[3] == 0.0f) {
                    sucoasterfly_setState(actor, 8);
                }
            } else if (actor->unk64_24) {
                sucoasterfly_setState(actor, 3);
            } else {
                sucoasterfly_setState(actor, 8);
            }
            break;
        }
        case 8: {
            f32 home[3];
            f32 step = time_getDelta() * (10.0f * mem->unkC);
            s32 pad;
            f32 target[3];

            sucoasterfly_playSoundAtFrame(actor, 0);
            if (_subaddierouteDll_isUpdateFrame(actor)) {
                ml_vec3s_to_vec3f(target, mem->unk12);
                actor->unk54 = func_80102D78(actor, target);
                _subaddierouteDll_findOpenRouteDirection(actor, mem, actor->rotation[1], actor->unk54, actor_getStorageSpeed() * 300.0f, 0x4802);
                mem->unk10_24 = mem->unk6;
            }
            _subaddierouteDll_updateIdealYaw(actor, mem, mem->unk10_24, 0.1f, 4.0f, 150.0f);
            sucoasterfly_updateHeight(actor);
            ml_vec3s_to_vec3f(home, mem->unk12);
            if (actor_isNearIdealYaw(actor, 6.0f) || ml_vec3f_distance_sq(actor->position, home) < step * step) {
                sucoasterfly_setState(actor, 9);
            }
            break;
        }
        case 9: {
            f32 home[3];
            f32 step = time_getDelta() * (10.0f * mem->unkC);

            sucoasterfly_playSoundAtFrame(actor, 0);
            func_80102BF8(actor, 0.1f, 4.0f, 150.0f);
            ml_vec3s_to_vec3f(home, mem->unk12);
            if (ml_vec3f_distance_sq(actor->position, home) < step * step) {
                actor->unk64_24 = TRUE;
                sucoasterfly_setState(actor, 3);
            } else {
                sucoasterfly_updateSpeed(actor);
                ml_getdiff_vec3f(&actor->actorDataf[4], home, actor->position);
                ml_vec3f_set_length(&actor->actorDataf[4], actor->actorDataf[3]);
                actor_updateMovement(actor, 0x4027);
            }
            break;
        }
        case 0xA:
            sucoasterfly_setExpressionState(actor);
            sucoasterfly_playSoundAtFrame(actor, 2);
            if (actor_isAnimStopped(actor)) {
                if (mem->unk10_19) {
                    sucoasterfly_setState(actor, 8);
                } else {
                    sucoasterfly_setState(actor, 3);
                }
                actor_loopAnim(actor);
            }
            break;
        case 0xB: {
            f32 time = time_getDelta();

            sucoasterfly_setExpressionState(actor);
            actor->actorDataf[7] += time * -9800.0f;
            actor->actorDataf[5] += time * actor->actorDataf[7];
            if (actor->actorDataf[5] < -1500.0f) {
                actor->actorDataf[5] = -1500.0f;
            }
            if (actor_updateMovement(actor, 0x204007) & 0x28) {
                sucoasterfly_setState(actor, 0xC);
            }
            break;
        }
        case 0xC:
            sucoasterfly_setExpressionState(actor);
            sucoasterfly_playSoundAtFrame(actor, 3);
            if (actor_isAnimStopped(actor)) {
                _subaddieDll_entrypoint_4(actor, 0);
                if (!actor_setStorageState(actor, 2)) {
                    sucoasterfly_setState(actor, 0xD);
                    _subaddiefade_startFadeOut(actor);
                }
            }
            break;
        case 0xD:
        case 0xE:
        case 0xF:
        case 0x10:
            sucoasterfly_setExpressionState(actor);
            break;
    }
    actor->rotation[2] = ml_easeAngle(actor->rotation[2], ml_map_f(ml_balancedNormalizeAngle_diff_f(yaw, actor->rotation[1]) * (1.0f / delta), -60.0f, 60.0f, -12.0f, 12.0f), 0.1f, 4.0f * delta, 120.0f * delta);
    if (!actor_hasStorageState(actor) || actor_isStorageStateFour(actor)) {
        player_pushAllOutOfActorSphere(actor);
    }
}

s32 sucoasterfly_eventHandler(Actor *actor, s32 event, s32 arg2) {
    f32 offset[3];
    s32 result;

    switch (event) {
        case 1:
            sucoasterfly_setState(actor, 1);
            break;
        case 2:
            if (actor->unk70_10 != 0xB && !_subaddieDll_updateSurfaceRegion(actor) && !actor_setStorageState(actor, 1)) {
                _subaddiefade_startFadeOut(actor);
                sucoasterfly_setState(actor, 0xF);
                actor->unk64_24 = FALSE;
            }
            break;
        case 0x8F:
            if (!arg2) {
                actor->unk64_25 = TRUE;
                actor->unk74_0 = 1;
                sucoasterfly_setState(actor, 3);
            }
            break;
        case 0x29:
            sucoasterfly_initExpression(actor);
            break;
        case 0x2A:
            sucoasterfly_freeExpression(actor);
            break;
        case 0x4D:
            _subaddieDll_entrypoint_4(actor, 0);
            if (!actor_setStorageState(actor, 3)) {
                return 0;
            }
            break;
        case 0x94:
            if (!actor_getAdditionalMem(actor, 1)) {
                return 0;
            }
            offset[2] = 0.0f;
            _suexpression_getGazeAngles(actor_getAdditionalMem(actor, 1), &offset[1], &offset[0]);
            event_setVector(offset);
            break;
        case 0x95:
            _subaddierouteDll_cacheRouteNodes(actor);
            break;
        case 0x38:
            event_setPointerArg(_sucoasterflydata_getSoundEvents(((CoasterFlyMem *) actor_getAdditionalMem(actor, 0))->unk10_20, &result));
            return result;
        default:
            return 0;
    }
    return 1;
}

void sucoasterfly_setHitState(ActorMarker *arg0, ActorMarker *arg1) {
    Actor *actor = actorList_getFromMarker(arg0);

    if (arg1->unk24_22 == 0 && actor->unk70_10 == 6) {
        sucoasterfly_setState(actor, 7);
    }
}

void sucoasterfly_startState(ActorMarker *arg0, ActorMarker *arg1) {
    Actor *actor = actorList_getFromMarker(arg0);

    if (actor->unk70_10 != 0xA && !actor->unk7A_2) {
        if (actor_hasStateAnim(actor, 0xA)) {
            sucoasterfly_setState(actor, 0xA);
        }
    }
}

void sucoasterfly_applyKnockback(ActorMarker *arg0, ActorMarker *arg1) {
    Actor *actor;
    f32 velocity[3];
    s32 pad;
    f32 position[3];

    actor = actorList_getFromMarker(arg0);
    if (_sueggmisc_isEggActor(arg1)) {
        _suegg_getVelocity(actorList_getFromMarker(arg1), velocity);
        ml_vec3f_apply_scale(velocity, 1.0f / time_getDelta());
        if (ml_vec3f_magnitude(velocity) > 400.0f) {
            ml_vec3f_set_length(velocity, 400.0f);
        }
    } else if (arg1->unk24_22 == 0) {
        character_get_velocity_vec3f(((Struct_sucoasterfly_FA8_marker *)arg1)->unk1A_5, velocity);
        if (ml_vec3f_magnitude_sq(velocity) < 100.0f) {
            character_getCoords(((Struct_sucoasterfly_FA8_marker *)arg1)->unk1A_5, position);
            ml_getdiff_vec3f(velocity, actor->position, position);
            ml_vec3f_set_length(velocity, 200.0f);
            velocity[1] += 150.0f;
        }
    } else {
        ml_vec3f_clear(velocity);
    }
    sucoasterfly_setState(actor, 0xB);
    ml_vec3f_add(&actor->actorDataf[4], velocity);
}

void sucoasterfly_applyHit(ActorMarker *arg0, ActorMarker *arg1, s32 arg2) {
    Actor *actor = actorList_getFromMarker(arg0);
    s32 count = _glhittableDll_getSpawnId(arg2);
    s32 hits = _glhittableDll_getDamage(arg2);
    s32 type = _glhittableDll_getHitType(arg2);
    int killed;
    s32 isPlayer;
    s32 pad;
    s32 index;
    s16 position[3];
    f32 yaw;
    f32 y;

    isPlayer = arg1->unk24_22 == 0;
    if (isPlayer) {
        index = arg1->unk18_5;
        if ((!func_800F70EC(index) || !character_hasStateInterruptHandler(index)) && _glhittableDll_isSpecialHit(arg2)) {
            return;
        }
    }
    if (type == 0) {
        if (hits == 0 && arg1->unk24_22 != 0) {
            return;
        }
        if (hits <= 0) {
            hits = 1;
        }
    }
    actor->unk5C[type] = ml_max_i(0, actor->unk5C[type] - 100 / hits);
    killed = type == 2 && actor->unk5C[type] == 0;
    if (hits) {
        switch (type) {
            case 2:
                actor_spawnHitEffectAtCenter(actor, arg1);
                switch (arg1->unk24_22) {
                    case 0x26D:
                        _chflamer_updateEvent(actor, arg1);
                        break;
                }
                break;
            case 1:
                actor_spawnHitEffectAtCenter(actor, arg1);
                switch (arg1->unk24_22) {
                    case 0x26E:
                        actorMarker_getRotation(arg1, position);
                        _chfreezy_startFreeze(actor, position);
                        break;
                }
                break;
        }
    }
    if (actor->unk5C[type] == 0 || type != 0) {
        if (actor->unk5C[type] != 0) {
            type--;
        }
        if (type != 2) {
            actor->unk5C[type] = 99;
        }
        if (type == 2 && count && actor_shouldDropReward(actor)) {
            yaw = character_getYaw(character_getActiveIndex());
            actorMarker_setCollisionRadiusCallback((s32) func_80108EF4, (s32) actor);
            y = actor->position[1] + actorMarker_getCollisionRadius(arg0);
            _chbaddiesetup_addCallbackWithFiveArgs((s32) _spawnQueue_bundleWithYaw_f32, count + 2, *(s32 *) &actor->position[0], *(s32 *) &y, *(s32 *) &actor->position[2], *(s32 *) &yaw);
            actor_clearHitCallback();
        }
        switch (type) {
            case 0:
                sucoasterfly_setHitState(actor->marker, arg1);
                break;
            case 1:
                sucoasterfly_startState(actor->marker, arg1);
                break;
            case 2:
                sucoasterfly_applyKnockback(actor->marker, arg1);
                break;
        }
    }
    if (killed) {
        sfxsource_playPooled(1, actor->unk70_0, actor->position, D_80802294_sucoasterfly);
        _subaddiejoy_playRumble(actor, 1.0f, 0.25f);
    }
}

void sucoasterfly_setState(Actor *actor, s32 nextState) {
    CoasterFlyMem *mem = (CoasterFlyMem *) actor_getAdditionalMem(actor, 0);
    CoasterFlyData *data = _sucoasterflydata_getConfig(mem->unk10_20);
    s32 state = actor->unk70_10;
    f32 home[3];

    func_80102424(actor, nextState);
    switch (nextState) {
        case 1:
            actor->unk58 = data->unk24;
            mem->unkC = 0.0f;
            break;
        case 2:
            mem->unkC = 0.0f;
            actor->actorDataf[3] = 0.0f;
            break;
        case 3:
            actor->unk58 = data->unk26;
            mem->unkC = actor_getStorageSpeed() * rand_iBounded(_sucoasterflydata_getMinSpeed(mem->unk10_20), _sucoasterflydata_getMaxSpeed(mem->unk10_20));
            break;
        case 4:
            actor->unk54 = func_8010CD28(actor);
            mem->unkC = actor_getStorageSpeed() * _sucoasterflydata_getMinSpeed(mem->unk10_20);
            actor->actorDataf[3] = 0.0f;
            break;
        case 5:
            ml_vec3f_to_vec3s(mem->unk12, actor->position);
            break;
        case 6:
            if (state != 5) {
                ml_vec3f_to_vec3s(mem->unk12, actor->position);
            }
            sucoasterfly_getPlayerBounds(actor);
            actor->unk54 = func_80102D78(actor, actor->actorDataf);
            mem->unk10_19 = TRUE;
            actor->actorDataf[3] = mem->unkC = actor_getStorageSpeed() * _sucoasterflydata_getCruiseSpeed(mem->unk10_20);
            break;
        case 7:
            mem->unkC = 0.0f;
            break;
        case 8:
            ml_vec3s_to_vec3f(home, mem->unk12);
            actor->unk54 = func_80102D78(actor, home);
            mem->unk10_19 = FALSE;
            mem->unkC = actor_getStorageSpeed() * _sucoasterflydata_getMinSpeed(mem->unk10_20);
            actor->actorDataf[3] = 0.0f;
            break;
        case 9:
            mem->unkC = actor_getStorageSpeed() * 1.2f * _sucoasterflydata_getMaxSpeed(mem->unk10_20);
            break;
        case 0xB:
            actor->actorDataf[7] = 0.0f;
            _subaddieDll_entrypoint_4(actor, 1);
            actor->unk64_25 = FALSE;
            actor->unk64_24 = FALSE;
            actor->unk70_25 = actor->unk70_4 = 0;
            actor->unk64_31 = actor->unk64_30 = FALSE;
            actor->unk14 &= ~0x80000;
            actor->unk74_0 = 2;
            actor_disableCollision(actor);
            sucoasterfly_playSound(actor, 2);
            break;
        case 0xC:
            _subaddieaudioquick_playSound(actor, actor->position, D_808022AC_sucoasterfly);
            break;
        case 0xA:
            break;
    }
}

void sucoasterfly_updateSpeed(Actor *actor) {
    CoasterFlyMem *mem = (CoasterFlyMem *) actor_getAdditionalMem(actor, 0);
    f32 step = (mem->unkC < actor->actorDataf[3] ? ml_max_f(actor->actorDataf[3], 10.0f) : mem->unkC) * 0.1f;

    actor->actorDataf[3] = ml_moveTowards_f(actor->actorDataf[3], mem->unkC, actor_getStorageSpeed() * step);
}

void sucoasterfly_updateTargetHeight(Actor *actor) {
    CoasterFlyMem *mem = (CoasterFlyMem *) actor_getAdditionalMem(actor, 0);
    f32 step;
    f32 scale;

    if (actor->unk64_29) {
        scale = _subaddiejoy_updateStickMovement(actor, NULL, 0);
    } else {
        scale = 1.0f;
    }
    step = (mem->unkC < actor->actorDataf[3] ? ml_max_f(actor->actorDataf[3], 10.0f) : mem->unkC) * 0.1f;
    actor->actorDataf[3] = ml_moveTowards_f(actor->actorDataf[3], mem->unkC * scale, actor_getStorageSpeed() * step);
}

void sucoasterfly_updateHeight(Actor *actor) {
    f32 height = sucoasterfly_getFlightHeight(actor);
    s32 flags = actor->unk64_29 ? 0x404027 : 0x504327;

    sucoasterfly_updateTargetHeight(actor);
    ml_vec3f_getVecFromYaw(&actor->actorDataf[4], actor->rotation[1], actor->actorDataf[3]);
    actor->actorDataf[5] = ml_clamp_f(height - actor->position[1], -300.0f, 300.0f);
    if ((actor_updateMovement(actor, flags) & 0x24) && !actor->unk64_29) {
        actor_setIdealYaw(actor, actor->rotation[1] + 180.0f);
        sucoasterfly_setState(actor, 2);
    }
}

void sucoasterfly_getPlayerBounds(Actor *actor) {
    character_getBoundingSphere(character_getActiveIndex(), actor->actorDataf);
}

s32 sucoasterfly_startRide(Actor *actor) {
    if (!actor->unk64_30) {
        return 0;
    }
    if (actor->unk64_29) {
        return 1;
    }
    if (actor_hasStorageState(actor) || actor->unk7A_3) {
        return 0;
    }
    if (!_subaddierouteDll_isUpdateFrame(actor)) {
        return 0;
    }
    if (!func_8010C9B0(actor->position, 0x578)) {
        return 0;
    }
    if (!actor_isWithinActiveRegion(actor)) {
        return 0;
    }
    if (!_suchase_isNearestActor(actor)) {
        return 0;
    }
    sucoasterfly_setState(actor, 4);
    return 1;
}

s32 sucoasterfly_leaveRide(Actor *actor) {
    s32 result = 0;

    if (actor->unk64_29) {
        return 0;
    }
    if (!actor_isWithinActiveRegion(actor)) {
        result = 1;
    }
    if (!result && !_suchase_isNearestActor(actor)) {
        result++;
    }
    if (result) {
        sucoasterfly_setState(actor, ((CoasterFlyMem *) actor_getAdditionalMem(actor, 0))->unk10_19 ? 7 : 1);
    }
    return result;
}

void sucoasterfly_playSoundAtFrame(Actor *actor, s32 index) {
    CoasterFlyData *data = _sucoasterflydata_getConfig(((CoasterFlyMem *) actor_getAdditionalMem(actor, 0))->unk10_20);

    if (data->sounds[index].unk0 && actor_isAnimAt(actor, data->sounds[index].unk6 / 256.0f)) {
        sucoasterfly_playSound(actor, index);
    }
}

void sucoasterfly_playSound(Actor *actor, s32 index) {
    CoasterFlyMem *mem = (CoasterFlyMem *) actor_getAdditionalMem(actor, 0);
    CoasterFlyData *data = _sucoasterflydata_getConfig(mem->unk10_20);
    f32 pitch;
    f32 position[3];

    if (data->sounds[index].unk0) {
        camera_getTargetPosition(position);
        if (!(ml_vec3f_distance_sq(position, actor->position) >= 9000000.0f)) {
            pitch = data->sounds[index].unk4 / 256.0f + rand_fBounded(-0.05f, 0.05f);
            sfxsource_setSoundListPitch(pitch);
            sfxsource_setSoundId(data->sounds[index].unk0);
            sfxsource_setSoundListVolume(data->sounds[index].unk2);
            _subaddieaudioquick_playSound(actor, actor->position, D_808022BC_sucoasterfly);
        }
    }
}

s32 sucoasterfly_startTurn(Actor *actor) {
    if (ml_isAngleWithin(actor->rotation[1], func_8010CD28(actor), 20.0f) && _subaddiejoy_getButtonFrames(actor, 1) == 1) {
        if (actor_hasStateAnim(actor, 5)) {
            sucoasterfly_setState(actor, 5);
            return 1;
        }
        sucoasterfly_setState(actor, 6);
        return 1;
    }
    return 0;
}

f32 sucoasterfly_getFlightHeight(Actor *actor) {
    CoasterFlyMem *mem = (CoasterFlyMem *) actor_getAdditionalMem(actor, 0);
    f32 position[3];
    f32 height;
    f32 floor;

    if (actor->unk64_29) {
        activePlayer_getBodyPointPosition(5, position);
        return position[1] + 100.0f;
    }
    if (actor_hasShadow(actor)) {
        height = actor_getShadowHeight(actor, 0) + mem->unk18;
        ml_vec3f_copy(position, actor->position);
        position[1] = height;
        if (gcbound_findPointInRegion(position, actor->unk70_25 - 1, actor->unk70_4 - 1) != -1) {
            return height;
        }
    } else if (sucoasterfly_findFloor(actor, &floor, 50.0f, -(mem->unk18 + 400.0f))) {
        ml_vec3f_copy(position, actor->position);
        position[1] = mem->unk18 + floor;
        if (gcbound_findPointInRegion(position, actor->unk70_25 - 1, actor->unk70_4 - 1) != -1) {
            return mem->unk18 + floor;
        }
    }
    return actor->position[1];
}

s32 sucoasterfly_findFloor(Actor *actor, f32 *arg1, f32 arg2, f32 arg3) {
    f32 a[3];
    f32 b[3];
    f32 hit[3];

    ml_vec3f_copy(a, actor->position);
    ml_vec3f_copy(b, actor->position);
    a[1] += arg2;
    b[1] += arg3;
    if (mapModel_checkFloorCollision(a, b, hit, actor->unk14)) {
        *arg1 = b[1];
        return 1;
    }
    return 0;
}

void sucoasterfly_initExpression(Actor *actor) {
    s32 pad;
    CoasterFlyData *data;

    data = _sucoasterflydata_getConfig(((CoasterFlyMem *) actor_getAdditionalMem(actor, 0))->unk10_20);
    if (actor_getAdditionalMem(actor, 1) == NULL && _suexpression_getBoneOverrideCapacity(data->unk2)) {
        _suexpression_initActorData(actor, 1, data->unk2);
        _suexpression_setGazeAngleLimits(actor_getAdditionalMem(actor, 1), 50.0f, 40.0f);
        _suexpression_setGazeRange(actor_getAdditionalMem(actor, 1), 0x7D0);
    }
}

void sucoasterfly_freeExpression(Actor* arg0) 
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_free(arg0, 1);
    }
}

void sucoasterfly_setExpressionState(Actor *arg0) {
    if (actor_getAdditionalMem(arg0, 1) != 0) {
        _suexpression_setPlayerGazeSuppression(actor_getAdditionalMem(arg0, 1), 1);
    }
}

void *sucoasterfly_getTimer(Actor *arg0) {
    return (u8 *) actor_getAdditionalMem(arg0, 0) + 0x1C;
}

void sucoasterfly_draw(Actor* actor, GraphicsBuffers* buf)
{
	func_80101870(actor, buf);
}

