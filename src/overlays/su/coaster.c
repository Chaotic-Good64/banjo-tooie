#include "common.h"

// sounds[]: sound id, volume, pitch (8.8) and the animation time (8.8) that triggers it
typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} CoasterSound;

typedef struct {
    s16 unk0;
    s16 unk2;
    CoasterSound sounds[7];
    s32 unk3C;
    s32 unk40;
    s32 unk44;
    u32 unk48_16 : 16;
    u32 unk48_0 : 16;
    f32 unk4C;
    s16 unk50;
    s16 unk52;
    s16 unk54;
    s16 unk56;
    s16 unk58;
} CoasterData;

typedef struct {
    u8 pad0[0x6];
    u16 unk6;
    u8 pad8[0x4];
} CoasterRoute;

typedef struct {
    CoasterRoute route;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    u8 unk12;
    u8 unk13;
    u8 unk14;
    u8 unk15;
    u8 unk16;
    s8 unk17;
    u32 unk18_28 : 4;
    u32 unk18_27 : 1;
    u32 unk18_26 : 1;
    u32 unk18_25 : 1;
    u32 unk18_24 : 1;
    u32 unk18_23 : 1;
    u32 unk18_22 : 1;
    u32 unk18_21 : 1;
    u32 unk18_20 : 1;
    u32 unk18_19 : 1;
    u32 pad18_0 : 19;
    u8 unk1C[1];
} CoasterMem;

typedef struct {
    s16 unk0;
    u8 unk2;
} CoasterStateEvent;

void _sucoasterplayer_handleEvent(Actor *);
void _suexpression_getGazeAngles(void *, f32 *, f32 *);
void *_sucoasterdata_entrypoint_5(u32, s32, s32 *);
s32 actor_enableCollision(Actor *);
void event_setVector(f32 *);
void _subaddierouteDll_cacheRouteNodes(Actor *);
void event_setPointerArg(void *);
void _subaddieDll_entrypoint_4(Actor *, u32);
void sucoaster_startExpression(Actor *, CoasterMem *);
void sucoaster_stopExpression(Actor *, CoasterMem *);
void _subaddiefade_startFadeOut(Actor *);
void _subaddiefade_startFadeOutAndHold(Actor *);
void _subaddierouteDll_initSearchResult(Actor *, void *, f32 *);
s32 _subaddierouteDll_isUpdateFrame(Actor *);
void _subaddierouteDll_updateIdealYaw(Actor *, void *, s32, f32, f32, f32);
void _subaddierouteDll_updateRandomYaw(Actor *, void *, s32, u32, f32, s32, s32);
s32 _subaddierouteDll_findOpenRouteDirection(Actor *, void *, f32, f32, f32, s32);
s32 _subaddiesect_updateActorSection(Actor *, s32, u32);
s32 _subaddiesect_findSection(Actor *);
s32 _suchase_isNearestActor(Actor *);
s32 _sucoasterdata_getActorIndex(Actor *);
CoasterData *_sucoasterdata_getActorData(s32);
s32 _sucoasterdata_getMinimumSpeed(u32);
s32 _sucoasterdata_getAnimationDuration(u32);
s32 _sucoasterdata_getMaximumSpeed(u32);
s32 _sucoasterhit_updateRecovery(Actor *);
void _sucoasterhit_playImpact(Actor *);
void _sucoasterplayer_update(Actor *);
s32 _suexpression_getBoneOverrideCapacity(u8);
void *_suexpression_initActorData(Actor *, u32, s16);
void _suexpression_free(Actor *, u32);
void _suexpression_update(void *, ActorMarker *, u32);
void _suexpression_setGazeAngleLimits(void *, f32, f32);
void _suexpression_setGazeRange(void *, s32);
void _suexpression_setPlayerGazeSuppression(void *, s32);
s32 actor_disableCollision(Actor *);
void *actor_getAdditionalMem(Actor *, u32);
s32 actor_isAnimAt(Actor *, f32);
s32 actor_isAnimStopped(Actor *);
void actor_setAnimDuration(Actor *, f32);
u32 character_getActiveIndex(void);
void character_getCoords(s32, f32[3]);
s32 character_includedInTransformMask(s32, s32);
s32 event_sendToActor(Actor *, s32, s32);
s32 main_getFrameCountBits(s32);
void sfxsource_playAtPosition(s32, f32, s32, f32 *, f32, f32);
s32 gcbound_findPointInRegion(f32 *, s32, s32);
s32 timer_secondsToTicks(f32);
int func_800DB9B0(void);
f32 ml_moveTowards_f(f32, f32, f32);
s32 ml_getYawFromVector(f32[3], f32 *);
s32 ml_isAngleWithin(f32, f32, f32);
s32 character_getActionForTarget(s32, ActorMarker *);
f32 character_getFirstHitSpherePosition(s32, f32[3]);
s32 character_getMoveCategory(s32);
s32 character_canReadInput(s32);
void *actor_resizeAdditionalMem(Actor *, u32, u32);
void func_80101870(Actor *, GraphicsBuffers *);
f32 actor_getStateDuration(Actor *, s32);
void func_80102424(Actor *, s32);
void actor_setIdealYaw(Actor *, f32);
void func_80102BF8(Actor *, f32, f32, f32);
s32 actor_isNearIdealYaw(Actor *, f32);
f32 func_80102D78(Actor *, f32 *);
f32 actor_getModelRadius(Actor *);
s32 actor_playFootstep(Actor *, s32);
s32 actor_setStorageState(Actor *, s32);
void actor_saveStorageState(Actor *);
s32 actor_hasStorageState(Actor *);
s32 actor_isStorageStateFour(Actor *);
f32 actor_getStorageSpeed(void);
void actor_getVectorA(f32[3]);
s32 actor_updateMovementUnlessHit(Actor *, s32, s32);
f32 player_getCharacterYawFromActor(Actor *, u32);
s32 player_findCharacterNotInMask(s32);
void camera_getTargetPosition(f32 *);
void player_pushAllOutOfSphere(Actor *, f32 *, f32, f32);
f32 ml_balancedNormalizeAngle_diff_f(f32, f32);
f32 ml_get_dist_sq_horiz_vec3f(f32[3], f32[3]);
f32 ml_max_f(f32, f32);
f32 ml_normalizeAngle_f(f32);
f32 ml_vec3f_distance_sq(f32[3], f32[3]);
int position_isWithinRangeOf(f32 *, f32, f32[3]);
f32 rand_fBounded(f32, f32);
int rand_percentChance(f32);
f32 time_getDelta(void);
s32 timer_reachedZero(f32 *);

void sucoaster_initRouteRadius(Actor *actor, CoasterMem *mem, s16 arg2);
void sucoaster_stopExpression(Actor *arg0, CoasterMem *arg1);
void sucoaster_pushPlayersAway(Actor *actor);
s32 sucoaster_playSound(Actor *actor, s32 index);
s32 sucoaster_getTargetPlayer(CoasterMem *mem);
void sucoaster_updateState(Actor *actor, CoasterMem *mem);
s32 sucoaster_sendStateEvent(Actor *actor, s32 state, s32 arg2);
void sucoaster_updateExpression(Actor *arg0);
s32 sucoaster_updateTarget(Actor *arg0);
void sucoaster_moveUnlessHit(Actor *arg0);
s32 sucoaster_updateMovement(Actor *actor, s32 flags, f32 arg2);
s32 sucoaster_updateTargetTimer(Actor *arg0);
f32 sucoaster_getTargetYaw(Actor *arg0, CoasterMem *arg1);
void sucoaster_turnTowardTarget(Actor *actor, CoasterMem *mem, f32 arg2);
s32 sucoaster_playTimedSound(Actor *actor, s32 index);
void sucoaster_setAnimationDuration(Actor *actor, f32 arg1);
void sucoaster_chooseNextState(Actor *arg0);
s32 sucoaster_isNearTargetPlayer(Actor *arg0, CoasterMem *arg1);
s32 sucoaster_shouldRetarget(Actor *arg0, CoasterMem *arg1);
f32 sucoaster_getApproachYaw(Actor *actor, CoasterMem *mem);
s32 sucoaster_setState(Actor *actor, s32 state);
f32 sucoaster_getRouteRadius(Actor *actor, CoasterMem *mem, s32 flags);
s32 sucoaster_isYawPathClear(Actor *actor, CoasterMem *mem, f32 yaw);
void sucoaster_playFootstep(Actor *arg0);
void sucoaster_resetCollision(Actor *actor, CoasterMem *mem);
s32 sucoaster_isTargetNearby(Actor *actor, CoasterMem *mem);
s32 sucoaster_isPlayerTargetable(Actor *actor, CoasterMem *mem);

s32 sucoaster_init(Actor *actor, s32 size) {
    CoasterMem *mem = (CoasterMem *) actor_resizeAdditionalMem(actor, 0, size + 0x1C);

    mem->unk18_28 = _sucoasterdata_getActorIndex(actor);
    mem->unk17 = _subaddiesect_findSection(actor);
    _subaddierouteDll_initSearchResult(actor, mem, actor->position);
    sucoaster_initRouteRadius(actor, mem, 0x190);
    mem->unk18_23 = 1;
    mem->unk18_22 = 1;
    mem->unkC = actor->scale * 256.0f;
    actor_saveStorageState(actor);
    return 1;
}

void sucoaster_free(Actor *arg0) {
    sucoaster_stopExpression(arg0, actor_getAdditionalMem(arg0, 0));
}

void sucoaster_update(Actor *actor) {
    CoasterMem *mem = (CoasterMem *)actor_getAdditionalMem(actor, 0);
    s32 index;

    if (mem->unk17 == -1 || _subaddiesect_updateActorSection(actor, mem->unk17, 1)) {
        sucoaster_pushPlayersAway(actor);
        if (!actor->unk7A_2) {
            timer_reachedZero(&actor->unk58);
            if (mem->unk12 > 0) {
                mem->unk12--;
            }
            if (actor->unk74_24) {
                switch (actor->unk70_10) {
                    case 0xB:
                    case 0xC:
                    case 0xD:
                        break;
                    default:
                        if (mem->unk13 > 0 && --mem->unk13 == 0) {
                            sucoaster_playSound(actor, 2);
                            mem->unk13 = timer_secondsToTicks(1.8f);
                        }
                        break;
                }
            }
            index = sucoaster_getTargetPlayer(mem);
            if (index != -1) {
                character_getCoords(index, actor->actorDataf);
            }
            if (actor->unk64_29) {
                _sucoasterplayer_update(actor);
            } else {
                sucoaster_updateState(actor, mem);
            }
            if (actor_getAdditionalMem(actor, 1)) {
                _suexpression_update((void *)actor_getAdditionalMem(actor, 1), actor->marker, 0);
            }
        }
    }
}

void sucoaster_updateState(Actor *actor, CoasterMem *mem) {
    CoasterData *data = _sucoasterdata_getActorData(mem->unk18_28);
    s32 pad[4];
    f32 turn;
    f32 sign;

    switch (actor->unk70_10) {
        case 1:
            if (!sucoaster_sendStateEvent(actor, rand_percentChance(0.5f) ? 2 : 3, 0)) {
                sucoaster_sendStateEvent(actor, 3, 0);
            }
            break;
        case 2:
            sucoaster_updateExpression(actor);
            if (actor->unk58 <= 0.0f && rand_percentChance(0.03f)) {
                if (mem->unk18_25) {
                    sucoaster_sendStateEvent(actor, 3, 2);
                    mem->unk18_25 = 0;
                } else if (sucoaster_sendStateEvent(actor, 3, 0)) {
                    _subaddierouteDll_updateRandomYaw(actor, mem, mem->unk16, 0, 1.0f, 10, 45);
                }
            }
            sucoaster_updateTarget(actor);
            sucoaster_moveUnlessHit(actor);
            break;
        case 3:
            _subaddierouteDll_updateRandomYaw(actor, mem, mem->unk16, 7, 0.6f, 4, 8);
            if (!(mem->unk16 & 7) && actor->unk58 <= 0.0f && rand_percentChance(0.01f)) {
                sucoaster_sendStateEvent(actor, rand_percentChance(0.3f) ? 4 : 2, 0);
            }
            if (!sucoaster_updateMovement(actor, 0x802, 30.0f)) {
                sucoaster_updateTarget(actor);
            }
            break;
        case 4:
            _subaddierouteDll_updateRandomYaw(actor, mem, mem->unk16, 7, 0.6f, 4, 8);
            if (actor->unk58 <= 0.0f && rand_percentChance(0.02f)) {
                sucoaster_sendStateEvent(actor, 3, 0);
            }
            if (!sucoaster_updateMovement(actor, 0x802, 30.0f)) {
                sucoaster_updateTarget(actor);
            }
            break;
        case 5:
            if (sucoaster_updateTargetTimer(actor)) {
                if (sucoaster_sendStateEvent(actor, 2, 0)) {
                    actor->unk6C_0 = timer_secondsToTicks(2.0f);
                }
            } else if (!_subaddierouteDll_findOpenRouteDirection(actor, mem, actor->unk54, sucoaster_getTargetYaw(actor, mem), mem->unk10, 0x5802)) {
                if (sucoaster_sendStateEvent(actor, 2, 0)) {
                    actor->unk6C_0 = timer_secondsToTicks(2.0f);
                }
            } else {
                sucoaster_turnTowardTarget(actor, mem, 1.0f);
                if (actor_isNearIdealYaw(actor, 15.0f)) {
                    s32 state;

                    if (mem->unk12) {
                        state = 8;
                    } else {
                        state = 7;
                    }
                    sucoaster_sendStateEvent(actor, state, 0);
                }
            }
            sucoaster_moveUnlessHit(actor);
            break;
        case 6:
            func_80102BF8(actor, data->unk4C, data->unk50, data->unk52);
            if (actor_isNearIdealYaw(actor, 20.0f)) {
                if (actor->unk74_24) {
                    sucoaster_sendStateEvent(actor, 0x12, 0);
                    mem->unk18_25 = 0;
                } else {
                    sucoaster_sendStateEvent(actor, 3, 2);
                    mem->unk18_25 = 0;
                }
            }
            sucoaster_moveUnlessHit(actor);
            break;
        case 7:
            sucoaster_playTimedSound(actor, 0);
            actor->unk54 = sucoaster_getTargetYaw(actor, mem);
            sucoaster_turnTowardTarget(actor, mem, 1.0f);
            if (actor_isAnimStopped(actor)) {
                if (sucoaster_updateTargetTimer(actor)) {
                    if (sucoaster_sendStateEvent(actor, 3, 0)) {
                        _subaddierouteDll_updateRandomYaw(actor, mem, mem->unk16, 0, 1.0f, 40, 70);
                        actor->unk6C_0 = timer_secondsToTicks(2.0f);
                    }
                } else {
                    sucoaster_sendStateEvent(actor, 8, 0);
                }
            }
            sucoaster_moveUnlessHit(actor);
            break;
        case 8:
            sucoaster_setAnimationDuration(actor, _sucoasterdata_getAnimationDuration(mem->unk18_28));
            if (sucoaster_updateTargetTimer(actor)) {
                sucoaster_chooseNextState(actor);
            } else {
                if (mem->unk18_23 || _subaddierouteDll_isUpdateFrame(actor)) {
                    actor->unk54 = sucoaster_getTargetYaw(actor, mem);
                }
                if (data->unk48_0 && actor_isNearIdealYaw(actor, 80.0f) && sucoaster_isNearTargetPlayer(actor, mem)) {
                    sucoaster_sendStateEvent(actor, 9, 0);
                }
            }
            sucoaster_updateMovement(actor, 0x5802, 30.0f);
            break;
        case 9:
            if (mem->unk18_23 || _subaddierouteDll_isUpdateFrame(actor)) {
                actor->unk54 = sucoaster_getTargetYaw(actor, mem);
            }
            sucoaster_updateMovement(actor, 0x5802, 30.0f);
            sucoaster_playTimedSound(actor, 1);
            sucoaster_playTimedSound(actor, 6);
            if (!mem->unk18_21 && sucoaster_playTimedSound(actor, 5)) {
                _sucoasterhit_playImpact(actor);
            }
            if (actor_isAnimStopped(actor) && !sucoaster_updateTarget(actor)) {
                sucoaster_sendStateEvent(actor, 3, 0);
            }
            break;
        case 10:
            sucoaster_setAnimationDuration(actor, _sucoasterdata_getAnimationDuration(mem->unk18_28));
            if (sucoaster_shouldRetarget(actor, mem)) {
                sucoaster_chooseNextState(actor);
            } else if (mem->unk18_23 || _subaddierouteDll_isUpdateFrame(actor)) {
                actor->unk54 = sucoaster_getApproachYaw(actor, mem);
            }
            sucoaster_updateMovement(actor, 0x4802, 30.0f);
            break;
        case 11:
            sucoaster_playTimedSound(actor, 2);
            if (actor_isAnimStopped(actor) && !actor->unk7A_3) {
                if (actor->unk74_24) {
                    sucoaster_sendStateEvent(actor, 0x12, 0);
                } else {
                    sucoaster_sendStateEvent(actor, 3, 0);
                }
            }
            sucoaster_moveUnlessHit(actor);
            break;
        case 12:
            sucoaster_updateExpression(actor);
            if (actor_isAnimStopped(actor) && !actor->unk7A_3 && !actor_setStorageState(actor, 2)) {
                sucoaster_setState(actor, 13);
                _subaddiefade_startFadeOut(actor);
            }
            sucoaster_playTimedSound(actor, 3);
            break;
        case 13:
            sucoaster_updateExpression(actor);
            break;
        case 14:
            sucoaster_updateExpression(actor);
            break;
        case 15:
            _sucoasterhit_updateRecovery(actor);
            break;
        case 17:
            sucoaster_updateExpression(actor);
            break;
        case 18:
            sucoaster_setAnimationDuration(actor, _sucoasterdata_getAnimationDuration(mem->unk18_28));
            // (!unk16) & 0x1B: probably meant !(unk16 & 0x1B)
            if (!mem->unk16 & 0x1B && !main_getFrameCountBits(7)) {
                sign = mem->unk18_24 ? 1.0f : -1.0f;
                turn = rand_fBounded(30.0f, 40.0f) * sign;
                actor_setIdealYaw(actor, actor->unk54 + turn);
            }
            if (!actor->unk74_24) {
                sucoaster_sendStateEvent(actor, 3, 0);
            } else {
                sucoaster_updateMovement(actor, 0x4000, 30.0f);
            }
            break;
    }
}

void *sucoaster_getRouteData(Actor *arg0) {
    return ((CoasterMem *) actor_getAdditionalMem(arg0, 0))->unk1C;
}

void sucoaster_clearFlag(Actor *arg0) {
    CoasterMem *mem = (CoasterMem *)actor_getAdditionalMem(arg0, 0);
    if (mem != NULL) {
        mem->unk18_22 = 0;
    }
}

void sucoaster_setFlag(Actor *arg0) {
    CoasterMem *mem = (CoasterMem *)actor_getAdditionalMem(arg0, 0);
    if (mem != NULL) {
        mem->unk18_19 = 1;
    }
}

void sucoaster_updateSpeed(Actor *actor, CoasterMem *mem, f32 arg2) {
    if (0.6f * mem->unkE < actor->actorDataf[3] && !ml_isAngleWithin(actor->rotation[1], actor->unk54, 60.0f)) {
        actor->actorDataf[3] *= 0.95f;
    } else {
        actor->actorDataf[3] = ml_moveTowards_f(actor->actorDataf[3], mem->unkE, actor_getStorageSpeed() * arg2);
    }
}

void sucoaster_setTargetSpeed(Actor *actor, f32 arg1) {
    CoasterMem *mem = (CoasterMem *) actor_getAdditionalMem(actor, 0);

    mem->unkE = actor_getStorageSpeed() * (mem->unkC * (1.0f / 256)) * arg1;
}

s32 sucoaster_updateMovement(Actor *actor, s32 flags, f32 arg2) {
    CoasterMem *mem = (CoasterMem *) actor_getAdditionalMem(actor, 0);
    CoasterRoute *route = &mem->route;
    CoasterData *data = _sucoasterdata_getActorData(mem->unk18_28);
    s32 result;
    s32 index;
    s32 pad;
    f32 position[3];
    f32 yaw;

    if (!mem->unk18_19) {
        index = sucoaster_getTargetPlayer(mem);
        if (index != -1 && character_includedInTransformMask(index, data->unk3C)) {
            flags |= 1;
        }
    }
    if (mem->unk18_23 || _subaddierouteDll_isUpdateFrame(actor)) {
        if (!_subaddierouteDll_findOpenRouteDirection(actor, route, actor->rotation[1], actor->unk54, sucoaster_getRouteRadius(actor, mem, flags), flags)) {
            if (!mem->unk18_25 && sucoaster_sendStateEvent(actor, 6, 1)) {
                sucoaster_isYawPathClear(actor, mem, actor->rotation[1] + 180.0f);
            }
        }
        mem->unk16 = route->unk6;
        mem->unk18_23 = 0;
    }
    _subaddierouteDll_updateIdealYaw(actor, route, mem->unk16, data->unk4C, data->unk50, data->unk52);
    sucoaster_updateSpeed(actor, mem, arg2);
    sucoaster_playFootstep(actor);
    result = actor_updateMovementUnlessHit(actor, 0x305425, 0x20);
    if (result & 0x20) {
        actor_getVectorA(position);
        if (ml_getYawFromVector(position, &yaw) && sucoaster_sendStateEvent(actor, 6, 1)) {
            sucoaster_isYawPathClear(actor, mem, yaw);
        }
    } else if (result & 4) {
        if (sucoaster_sendStateEvent(actor, 6, 1)) {
            actor->unk54 = ml_normalizeAngle_f(actor->rotation[1] + rand_fBounded(140.0f, 220.0f));
        }
    }
    return result & 0x24;
}

void sucoaster_moveUnlessHit(Actor *arg0) {
    actor_updateMovementUnlessHit(arg0, 0x505410, 0x20);
}

s32 sucoaster_sendStateEvent(Actor *actor, s32 state, s32 arg2) {
    s32 pad;
    CoasterStateEvent event;

    event.unk2 = arg2;
    event.unk0 = state;
    if (event_sendToActor(actor, 0x42, *(s32 *) &event) > 0) {
        sucoaster_setState(actor, state);
        return 1;
    }
    return 0;
}

s32 sucoaster_setState(Actor *actor, s32 state) {
    CoasterMem *mem = (CoasterMem *) actor_getAdditionalMem(actor, 0);

    func_80102424(actor, state);
    mem->unk18_23 = 1;
    switch (state) {
        case 2:
            actor->unk58 = 2.0f;
            if (mem->unk18_25) {
                actor->unk58 *= 0.7f;
            }
            sucoaster_setTargetSpeed(actor, 0);
            break;
        case 3:
            sucoaster_setTargetSpeed(actor, rand_fBounded(_sucoasterdata_getMinimumSpeed(mem->unk18_28), _sucoasterdata_getAnimationDuration(mem->unk18_28)));
            actor->unk58 = 4.0f;
            sucoaster_setAnimationDuration(actor, _sucoasterdata_getMinimumSpeed(mem->unk18_28));
            break;
        case 4:
            sucoaster_setTargetSpeed(actor, rand_fBounded(_sucoasterdata_getAnimationDuration(mem->unk18_28), _sucoasterdata_getMaximumSpeed(mem->unk18_28)));
            actor->unk58 = 4.0f;
            sucoaster_setAnimationDuration(actor, _sucoasterdata_getAnimationDuration(mem->unk18_28));
            break;
        case 5:
            sucoaster_setTargetSpeed(actor, 0.0f);
            actor->unk54 = sucoaster_getTargetYaw(actor, mem);
            break;
        case 6:
            actor->unk6C_0 = timer_secondsToTicks(2.0f);
            actor->actorDataf[3] = 0.0f;
            mem->unk18_25 = 1;
            sucoaster_setTargetSpeed(actor, 0.0f);
            mem->unk16 = 0;
            break;
        case 7:
            sucoaster_setTargetSpeed(actor, 0.0f);
            break;
        case 8:
            sucoaster_setTargetSpeed(actor, _sucoasterdata_getMaximumSpeed(mem->unk18_28));
            sucoaster_setAnimationDuration(actor, _sucoasterdata_getAnimationDuration(mem->unk18_28));
            if (!actor->unk64_29) {
                actor->unk54 = sucoaster_getTargetYaw(actor, mem);
            }
            break;
        case 9:
            mem->unk18_21 = 0;
            sucoaster_setTargetSpeed(actor, 0.0f);
            break;
        case 10:
            sucoaster_setTargetSpeed(actor, _sucoasterdata_getMaximumSpeed(mem->unk18_28));
            sucoaster_setAnimationDuration(actor, _sucoasterdata_getAnimationDuration(mem->unk18_28));
            actor->unk54 = sucoaster_getApproachYaw(actor, mem);
            break;
        case 11:
            actor->actorDataf[3] = 0.0f;
            break;
        case 12:
            sucoaster_resetCollision(actor, mem);
            break;
        case 14:
            actor_disableCollision(actor);
            sucoaster_setTargetSpeed(actor, 0);
            mem->unk18_26 = 1;
            actor->unk64_24 = 0;
            actor->actorDataf[3] = 0.0f;
            actor->unk58 = 3.0f;
            _subaddiefade_startFadeOutAndHold(actor);
            break;
        case 15:
            actor->actorDataf[3] = 0;
            actor->unk58 = 0.7f;
            mem->unk14 = 0;
            break;
        case 18:
            mem->unk18_24 = rand_percentChance(0.5f);
            actor->actorDataf[3] = 0;
            sucoaster_setTargetSpeed(actor, _sucoasterdata_getMaximumSpeed(mem->unk18_28) * 1.2f);
            sucoaster_setAnimationDuration(actor, _sucoasterdata_getAnimationDuration(mem->unk18_28));
            break;
    }
    return 1;
}

void sucoaster_setAnimationDuration(Actor *actor, f32 arg1) {
    CoasterMem *mem = (CoasterMem *) actor_getAdditionalMem(actor, 0);
    f32 duration = actor_getStateDuration(actor, actor->unk70_10);
    f32 ratio;

    arg1 *= mem->unkC * (1.0f / 256);
    if (mem->unkE != 0.0f) {
        ratio = arg1 / mem->unkE;
        if (ratio < 0.4f) {
            ratio = 0.4f;
        }
        actor_setAnimDuration(actor, duration * ratio);
    }
}

s32 sucoaster_findOpenRouteDirection(Actor *actor) {
    CoasterMem *mem = (CoasterMem *) actor_getAdditionalMem(actor, 0);

    if (!mem->unk18_23 && !_subaddierouteDll_isUpdateFrame(actor)) {
        return 0;
    }
    return _subaddierouteDll_findOpenRouteDirection(actor, mem, actor->rotation[1], actor->rotation[1], mem->unk10, 0x102);
}

s32 sucoaster_findTargetNode(Actor *actor, CoasterMem *mem) {
    f32 position[3];
    s32 index = sucoaster_getTargetPlayer(mem);
    s32 value = mem->unk15 ? mem->unk15 : actor->unk70_4;

    character_getCoords(index, position);
    mem->unk15 = gcbound_findPointInRegion(position, actor->unk70_25 - 1, value - 1) + 1;
    return mem->unk15 != 0;
}

s32 sucoaster_updateTarget(Actor *arg0) {
    CoasterMem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (arg0->unk6C_0) {
        arg0->unk6C_0--;
    }
    if (func_800DB9B0()) {
        return 0;
    }
    if (actor_hasStorageState(arg0)) {
        return 0;
    }
    if (sucoaster_getTargetPlayer(mem) == -1) {
        return 0;
    }
    if (sucoaster_isTargetNearby(arg0, mem)) {
        if (sucoaster_isPlayerTargetable(arg0, mem)) {
            sucoaster_sendStateEvent(arg0, 0xA, 0);
            return 2;
        }
        if (arg0->unk6C_0) {
            return 0;
        }
        if (sucoaster_findTargetNode(arg0, mem) && _suchase_isNearestActor(arg0)) {
            if (arg0->unk70_10 != 9 || !sucoaster_sendStateEvent(arg0, 8, 0)) {
                sucoaster_sendStateEvent(arg0, 5, 0);
            }
            return 1;
        }
    }
    return 0;
}

s32 sucoaster_updateTargetTimer(Actor *arg0) {
    CoasterMem *local = (CoasterMem *)actor_getAdditionalMem(arg0, 0);

    if (sucoaster_isPlayerTargetable(arg0, local)) {
        local->unk12 = timer_secondsToTicks(rand_fBounded(5.0f, 8.0f));
        return 1;
    }
    if (sucoaster_isTargetNearby(arg0, local) && sucoaster_findTargetNode(arg0, local) && _suchase_isNearestActor(arg0)) {
        return 0;
    }
    local->unk12 = timer_secondsToTicks(rand_fBounded(5.0f, 8.0f));
    return 1;
}

void sucoaster_chooseNextState(Actor *arg0) {
    CoasterMem *local = (CoasterMem *)actor_getAdditionalMem(arg0, 0);

    if (sucoaster_isPlayerTargetable(arg0, local)) {
        sucoaster_sendStateEvent(arg0, 0xA, 0);
    } else if (arg0->unk70_10 == 8) {
        sucoaster_sendStateEvent(arg0, 4, 0);
        arg0->unk58 = rand_fBounded(2.0f, 4.0f);
    } else {
        sucoaster_sendStateEvent(arg0, 3, 0);
    }
    local->unk12 = timer_secondsToTicks(rand_fBounded(5.0f, 8.0f));
    arg0->unk6C_0 = timer_secondsToTicks(2.0f);
    _subaddierouteDll_updateRandomYaw(arg0, local, local->unk16, 0, 1.0f, 0x28, 0x3C);
}

s32 sucoaster_playTimedSound(Actor *actor, s32 index) {
    CoasterMem *mem = (CoasterMem *) actor_getAdditionalMem(actor, 0);
    CoasterData *data = _sucoasterdata_getActorData(mem->unk18_28);
    f32 time;

    if (!data->sounds[index].unk0) {
        return 0;
    }
    time = data->sounds[index].unk6 / 256.0f;
    if (actor_isAnimAt(actor, time)) {
        sucoaster_playSound(actor, index);
        return 1;
    }
    return 0;
}

s32 sucoaster_playSound(Actor *actor, s32 index) {
    CoasterMem *mem = (CoasterMem *) actor_getAdditionalMem(actor, 0);
    CoasterData *data = _sucoasterdata_getActorData(mem->unk18_28);
    f32 pitch;
    f32 position[3];

    if (data->sounds[index].unk0) {
        camera_getTargetPosition(position);
        if (ml_vec3f_distance_sq(position, actor->position) >= 6250000.0f) {
            return 0;
        }
        pitch = data->sounds[index].unk4 / 256.0f + rand_fBounded(-0.05f, 0.05f);
        sfxsource_playAtPosition(data->sounds[index].unk0, pitch, data->sounds[index].unk2, actor->position, 1250.0f, 2500.0f);
        return 1;
    }
    return 0;
}

void sucoaster_playFootstep(Actor *arg0) {
    actor_playFootstep(arg0, 0);
}

void sucoaster_updateExpression(Actor *arg0) {
    if (actor_getAdditionalMem(arg0, 1) != 0) {
        _suexpression_setPlayerGazeSuppression(actor_getAdditionalMem(arg0, 1), 1);
    }
}

void sucoaster_draw(Actor* actor, GraphicsBuffers* buf) {
    func_80101870(actor, buf);
}

s32 sucoaster_eventHandler(Actor *actor, s32 event, s32 arg2) {
    switch (event) {
        case 1:
        case 2:
            if (!actor->unk7A_2) {
                _sucoasterplayer_handleEvent(actor);
            }
            break;
        case 3:
            actor->unk64_30 = FALSE;
            actor->unk64_24 = FALSE;
            break;
        case 4:
            actor->unk64_30 = TRUE;
            actor->unk64_24 = TRUE;
            break;
        case 0x2B: {
            CoasterMem *mem = actor_getAdditionalMem(actor, 0);

            actor->unk64_30 = arg2 == 0;
            actor->unk64_24 = arg2 == 0;
            if (arg2 != 0) {
                mem->unk13 = timer_secondsToTicks(1.8f);
            }
            break;
        }
        case 0x50:
            if (actor->unk70_10 == 9) {
                CoasterMem *mem = actor_getAdditionalMem(actor, 0);
                CoasterData *data;
                s32 value;

                if (mem->unk18_21) {
                    data = _sucoasterdata_getActorData(mem->unk18_28);
                    value = arg2 >> 16;
                    return data->unk58 + (value & 0xFFFF) + 1;
                }
            }
            return 0;
        case 0x4D:
            if (!actor_setStorageState(actor, 3)) {
                return 0;
            }
            break;
        case 0x8F:
            switch (arg2) {
                case 0:
                    actor_enableCollision(actor);
                    sucoaster_sendStateEvent(actor, 2, 8);
                case 4:
                    actor->unk74_0 = 1;
                    break;
            }
            break;
        case 0x29: {
            CoasterMem *mem = actor_getAdditionalMem(actor, 0);

            sucoaster_startExpression(actor, mem);
            break;
        }
        case 0x2A: {
            CoasterMem *mem = actor_getAdditionalMem(actor, 0);

            sucoaster_stopExpression(actor, mem);
            break;
        }
        case 0x94: {
            void *expression = actor_getAdditionalMem(actor, 1);
            f32 position[3];

            if (expression == NULL) {
                return 0;
            }
            position[2] = 0.0f;
            _suexpression_getGazeAngles(actor_getAdditionalMem(actor, 1), &position[1], &position[0]);
            event_setVector(position);
            return 1;
        }
        case 0x95:
            _subaddierouteDll_cacheRouteNodes(actor);
            return 1;
        case 0x38: {
            CoasterMem *mem = actor_getAdditionalMem(actor, 0);
            s32 result;

            event_setPointerArg(_sucoasterdata_entrypoint_5(mem->unk18_28, actor->unk6C_9, &result));
            return result;
        }
        case 0x9A:
            if (actor->unk70_10 != 0xC) {
                sucoaster_setState(actor, 0xC);
                _subaddieDll_entrypoint_4(actor, 1);
            }
            break;
        case 0x42:
            break;
        default:
            return 0;
    }
    return 1;
}

void sucoaster_pushPlayersAway(Actor *actor) {
    CoasterMem *mem = (CoasterMem *) actor_getAdditionalMem(actor, 0);
    CoasterData *data;
    f32 scale;
    f32 x;
    f32 z;

    if (!actor_hasStorageState(actor) || actor_isStorageStateFour(actor)) {
        data = _sucoasterdata_getActorData(mem->unk18_28);
        scale = mem->unkC * (1.0f / 256);
        x = data->unk54 * scale;
        z = data->unk56 * scale;
        player_pushAllOutOfSphere(actor, actor->position, z, x);
    }
}

s32 sucoaster_isTargetNearby(Actor *actor, CoasterMem *mem) {
    s32 index = sucoaster_getTargetPlayer(mem);
    f32 position[3];

    if (index == -1) {
        return 0;
    }
    if (!character_canReadInput(index)) {
        return 0;
    }
    if (!mem->unk18_22) {
        return 1;
    }
    character_getCoords(index, position);
    return position_isWithinRangeOf(actor->position, 1800.0f, position);
}

void sucoaster_turnTowardTarget(Actor *actor, CoasterMem *mem, f32 arg2) {
    CoasterData *data = _sucoasterdata_getActorData(mem->unk18_28);

    func_80102BF8(actor, data->unk4C * arg2, data->unk50 * arg2, data->unk52 * arg2);
}

void sucoaster_initRouteRadius(Actor *actor, CoasterMem *mem, s16 arg2) {
    if (actor->unk7A_5 && actor->unk74_7 != 0x32) {
        mem->unk10 = actor->unk74_7;
        mem->unk18_20 = 1;
    } else {
        mem->unk10 = actor->scale * arg2;
        mem->unk18_20 = 0;
    }
}

f32 sucoaster_getRouteRadius(Actor *actor, CoasterMem *mem, s32 flags) {
    f32 range;

    if ((flags & 0x1000) || mem->unk18_20) {
        return mem->unk10;
    }
    range = (mem->unkE / (f32) _sucoasterdata_getMaximumSpeed(mem->unk18_28)) * (mem->unkC * (1.0f / 256)) * mem->unk10;
    return ml_max_f(actor_getModelRadius(actor) + 50.0f, range);
}

void sucoaster_resetCollision(Actor *actor, CoasterMem *mem) {
    actor_disableCollision(actor);
    actor->unk64_24 = 0;
    actor->unk70_25 = actor->unk70_4 = 0;
    actor->unk64_31 = actor->unk64_30 = 0;
    actor->unk14 &= ~0x80000;
    actor->unk74_0 = 2;
}

f32 sucoaster_getApproachYaw(Actor *actor, CoasterMem *mem) {
    s32 pad;
    f32 yaw = func_80102D78(actor, actor->actorDataf);

    return ml_normalizeAngle_f(yaw + (ml_balancedNormalizeAngle_diff_f(actor->rotation[1], yaw) > 0.0f ? 110.0f : -110.0f));
}

s32 sucoaster_isYawPathClear(Actor *actor, CoasterMem *mem, f32 yaw) {
    f32 angle = ml_normalizeAngle_f(rand_fBounded(-20.0f, 20.0f) + yaw);

    if (!_subaddierouteDll_findOpenRouteDirection(actor, mem, angle, angle, mem->unk10, 2)) {
        return 0;
    }
    return 1;
}

s32 sucoaster_isNearTargetPlayer(Actor *arg0, CoasterMem *arg1) {
    CoasterData *data;
    f32 speed;
    f32 pos[3];
    f32 radius;
    f32 dist;
    f32 dt;

    data = _sucoasterdata_getActorData(arg1->unk18_28);
    radius = character_getFirstHitSpherePosition(sucoaster_getTargetPlayer(arg1), pos);
    dist = arg1->unkC * (1.0f / 256) * data->unk48_0;
    speed = arg0->actorDataf[3];
    dt = time_getDelta();
    while (speed > 0.0f) {
        dist += dt * speed;
        speed = ml_moveTowards_f(speed, 0.0f, actor_getStorageSpeed() * 30.0f);
    }
    dist += radius;
    return ml_get_dist_sq_horiz_vec3f(arg0->position, pos) < dist * dist;
}

s32 sucoaster_shouldRetarget(Actor *arg0, CoasterMem *arg1) {
    if (sucoaster_isTargetNearby(arg0, arg1) != 0) {
        return sucoaster_isPlayerTargetable(arg0, arg1) == 0;
    }
    return 1;
}

s32 sucoaster_isPlayerTargetable(Actor *actor, CoasterMem *mem) {
    CoasterData *data = _sucoasterdata_getActorData(mem->unk18_28);
    s32 index = sucoaster_getTargetPlayer(mem);

    if (index == -1) {
        return 0;
    }
    if (character_includedInTransformMask(index, data->unk40)) {
        return 1;
    }
    if (character_getMoveCategory(index) == 3) {
        return 1;
    }
    switch (character_getActionForTarget(index, actor->marker)) {
        case 0xF:
        case 0x19:
            return 1;
    }
    return 0;
}

f32 sucoaster_getTargetYaw(Actor *arg0, CoasterMem *arg1) {
    s32 temp_v0;

    temp_v0 = sucoaster_getTargetPlayer(arg1);
    if (temp_v0 == -1) {
        return arg0->rotation[1];
    }
    return player_getCharacterYawFromActor(arg0, temp_v0);
}

void sucoaster_startExpression(Actor *actor, CoasterMem *mem) {
    CoasterData *data = _sucoasterdata_getActorData(mem->unk18_28);

    if (!actor_getAdditionalMem(actor, 1) && _suexpression_getBoneOverrideCapacity(data->unk2)) {
        _suexpression_initActorData(actor, 1, data->unk2);
        _suexpression_setGazeAngleLimits(actor_getAdditionalMem(actor, 1), 60.0f, 40.0f);
        _suexpression_setGazeRange(actor_getAdditionalMem(actor, 1), 0x960);
    }
}

void sucoaster_stopExpression(Actor *arg0, CoasterMem *arg1) {
    if (actor_getAdditionalMem(arg0, 1) != NULL) {
        _suexpression_free(arg0, 1);
    }
}

s32 sucoaster_getTargetPlayer(CoasterMem *mem) {
    if (mem->unk18_19) {
        return character_getActiveIndex();
    }
    return player_findCharacterNotInMask(_sucoasterdata_getActorData(mem->unk18_28)->unk3C);
}

