#include "common.h"

typedef struct {
    u8 pad0[6];
    u16 unk6;
    u8 pad8[4];
} Struct_chseaweedbaddy_Route;

typedef struct {
    f32 home[3];
    f32 yaw;
    s32 unk10;
    Struct_chseaweedbaddy_Route route;
} Struct_chseaweedbaddy_Memory;

void _chexploder_queueAtPosition(void *, void *, u32);
void _chexploder_setVelocityRange(Actor *, f32, f32);
void _chexploder_setAppendageVisibility(Actor *, s32, s32);
void _chexploder_setActivePieces(Actor *, s16 *);
void _chexploder_setMaxBounces(Actor *, s32);
s32 _subaddieDll_updateActorSurface(Actor *);
s32 _subaddieDll_updateSurfaceRegion(Actor *);
void _subaddieDll_entrypoint_4(Actor *, s32);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
s32 _subaddieaudioquick_playAtAnimTime(Actor *, f32 *, u32 *, f32);
void _subaddiefade_startFadeOut(Actor *);
s32 _subaddiefind_findActorsNearPosition(s32, Actor **, s32, f32 *, f32, f32 (*)(f32 *, f32 *));
f32 _subaddiejoy_updateStickMovement(Actor *, f32 *, s32);
void _subaddierouteDll_cacheRouteNodes(Actor *);
void _subaddierouteDll_initSearchResult(Actor *, void *, f32 *);
s32 _subaddierouteDll_isUpdateFrame(Actor *);
s32 _subaddierouteDll_findOpenRouteDirection(Actor *, void *, f32, f32, f32, s32);
ActorMarker *_suchase_getNearestActor(void);
void _sudeflect_updateCylinderCollisions(f32 *, f32, f32, f32, s32);
Actor *actorList_getFromMarker(ActorMarker *);
s32 actor_isAnimStopped(Actor *);
s32 particleEmitter_spawnFromCommands(f32 *, f32 *, f32, s32, s32 *);
void sfxsource_setSoundListPitch(f32);
f32 ml_moveTowards_f(f32, f32, f32);
f32 ml_easeAngle(f32, f32, f32, f32, f32);
void *event_getPointerArg(void);
void actor_setAnimTimer(Actor *, f32);
void func_80102424(Actor *, s32);
f32 func_80102D78(Actor *, f32 *);
void actor_setScale(Actor *, f32);
void actor_updateMarkerTransform(Actor *);
void actor_getCenterPosition(Actor *, f32 *);
s32 actor_setStorageState(Actor *, s32);
void actor_saveStorageState(Actor *);
s32 actor_hasStorageState(Actor *);
s32 actor_updateMovement(Actor *, s32);
s32 actor_isPositionWithinRegionHeightRange(Actor *, f32 *, f32, f32);
s32 player_isPointInTargetCylinder(f32 *, s32, s32, s32);
f32 func_8010CD28(Actor *);
void player_getCachedCoords(f32 *);
f32 mlAbsF(f32);
f32 ml_balancedNormalizeAngle_f(f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
f32 ml_normalizeAngle_f(f32);
f32 ml_vec3f_distance_sq(f32 *, f32 *);
void ml_vec3f_getVecFromYaw(f32 *, f32, f32);
f32 rand_f(void);
s32 rand_iBounded(s32, s32);
int rand_percentChance(f32);
f32 time_getDelta(void);
s32 timer_reachedZero(f32 *);

void chseaweedbaddy_setState(Actor *arg0, s32 arg1);
void chseaweedbaddy_setHitState(Actor *actor, s32 arg1);
s32 chseaweedbaddy_canStartChase(Actor *actor);
s32 chseaweedbaddy_shouldEndChase(Actor *actor);
void chseaweedbaddy_swapPosition(Actor *actor);
void chseaweedbaddy_breakExploder(Actor *actor);
void chseaweedbaddy_playTurnSound(Actor *actor, f32 oldYaw);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chseaweedbaddy_Anim;

typedef struct {
    s16 unk0;
    s16 unk2;
    u16 Model;
    s16 unk6;
    void *unk8;
    void (*update_func)(Actor* actor);
    void (*unk10_func)(Actor* actor);
    void (*unk14_func)(Actor* arg0, GraphicsBuffers* arg1);
    u16 unk18;
    u16 unk1A;
    f32 unk1C;
    s16 unk20;
    u16 unk22;
 union {
  struct {
   s16 unk24;
   s16 unk26;
  };
  s32 unk24w;
 };
    void (*destroy_func)(Actor* actor);
    void* (*unk2C_func)();
    u16 unk30;
    u16 unk32;
    void (*init_func)(Actor* actor);
 Actor* (*unk38_func)(void* arg0, s32 arg1, void* arg2, s32 arg3, Prop* arg4);
 union {
  struct {
   s16 unk3C;
   s16 unk3E;
  };
  s32 unk3Cw;
 };
    s32 (*eventHandler)(Actor* actor, ActorEventId arg1, s32 arg2);
    void *unk44;
} Struct_chseaweedbaddy_ActorData;

void chseaweedbaddy_updateState(Actor *actor);
void func_80105834(Actor *);
void chseaweedbaddy_draw(Actor *actor, GraphicsBuffers *arg1);
void *func_80108ED0();
void chseaweedbaddy_initRoute(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chseaweedbaddy_handleEvent(Actor *arg0, s32 arg1, s32 arg2);
void chseaweedbaddy_update(Actor *actor);
void chseaweedbaddy_init(Actor *actor);

s32 D_80800E40_chseaweedbaddy[5] = { 0x00010000, 0x00090000, 0x00090000, 0x00080000, 0x000A0000 };

Struct_chseaweedbaddy_Anim D_80800E54_chseaweedbaddy[12] = {
    { 0.0f, 0, 0 },
    { 0.75f, 0x1D3, 1 },
    { 0.85f, 0x177, 10 },
    { 0.5f, 0x174, 1 },
    { 0.85f, 0x176, 2 },
    { 1.68f, 0x175, 2 },
    { 0.5f, 0x174, 1 },
    { 0.85f, 0x177, 18 },
    { 0.0f, 0, 0 },
    { 0.75f, 0x1D3, 0x401 },
    { 0.75f, 0x1D3, 9 },
    { 0.75f, 0x1D3, 1 },
};

Struct_chseaweedbaddy_ActorData D_80800EB4_chseaweedbaddy = {
    /*0x0*/ 0x2EF,
    /*0x2*/ 0x35C,
    /*0x4*/ 0x6CE,
    /*0x6*/ 1,
    /*0x8*/ D_80800E54_chseaweedbaddy,
    /*0xC*/ chseaweedbaddy_updateState,
    /*0x10*/ func_80105834,
    /*0x14*/ chseaweedbaddy_draw,
    /*0x18*/ 0xBB8,
    /*0x1A*/ 0,
    /*0x1C*/ 1.5f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x305,
    /*0x26*/ 0x228,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0x20,
    /*0x34*/ chseaweedbaddy_initRoute,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8020,
    /*0x3E*/ 0x441D,
    /*0x40*/ chseaweedbaddy_handleEvent,
    /*0x44*/ D_80800E40_chseaweedbaddy,
};

ActorData D_80800EFC_chseaweedbaddy = {
    /*0x0*/ 0x2F0,
    /*0x2*/ 0x35D,
    /*0x4*/ 0x6CF,
    /*0x6*/ 11,
    /*0x8*/ D_80800E54_chseaweedbaddy,
    /*0xC*/ chseaweedbaddy_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chseaweedbaddy_draw,
    /*0x18*/ 0x320,
    /*0x1A*/ 0,
    /*0x1C*/ 1.5f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x8,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chseaweedbaddy_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2402,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

u32 D_80800F44_chseaweedbaddy[3] = { 0x001304FF, 0x000D01F3, 0x02000000 };
u32 D_80800F50_chseaweedbaddy[3] = { 0x0013049D, 0x000D0166, 0x01800000 };

s32 D_80800F5C_chseaweedbaddy[13] = {
    0x001D09DD, 0x002201CC, 0x02000133, 0x01660015, 0x00000099, 0x00190000, 0x0007002D, 0x0032003C,
    0x002B0199, 0x01CC000E, 0x003C0050, 0x002080FF, 0x80BE0000,
};

s32 D_80800F90_chseaweedbaddy[3] = { 0x001304FE, 0x000D01F3, 0x02000000 };
s16 D_80800F9C_chseaweedbaddy[8] = { 81, 83, 84, 85, 86, 87, 88, -1 };
f32 D_80800FAC_chseaweedbaddy[2] = { -90.0f, 90.0f };
s32 D_80800FB4_chseaweedbaddy[3] = { 0x001303FF, 0x001D0000, 0x00000000 };

ActorData* chseaweedbaddy_getActorData2()
{
    return &D_80800EB4_chseaweedbaddy;
}

ActorData* chseaweedbaddy_getActorData()
{
    return &D_80800EFC_chseaweedbaddy;
}

void chseaweedbaddy_updateState(Actor *actor) {
    f32 dt;
    f32 speed = 0.0f;
    Struct_chseaweedbaddy_Memory *mem = actor_getAdditionalMem(actor, 1);

    if (!actor->unk7A_2) {
        dt = time_getDelta();
        timer_reachedZero(&actor->unk58);
        switch (actor->unk70_10) {
            case 1:
                if (chseaweedbaddy_canStartChase(actor)) {
                    chseaweedbaddy_setState(actor, 2);
                }
                break;
            case 2:
                speed = 700.0f;
                _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80800F44_chseaweedbaddy, 0.2f);
                if (actor_isAnimStopped(actor)) {
                    chseaweedbaddy_setState(actor, 3);
                }
                break;
            case 3:
                speed = 700.0f;
                player_getCachedCoords(actor->actorDataf);
                if (actor->unk64_29) {
                    f32 dist = _subaddiejoy_updateStickMovement(actor, &actor->unk54, 3) * 350.0f;

                    mem->yaw = actor->unk54;
                    ml_vec3f_getVecFromYaw(&actor->actorDataf[4], mem->yaw, dist);
                    actor_updateMovement(actor, 0x205027);
                } else {
                    if (_subaddierouteDll_isUpdateFrame(actor)) {
                        Struct_chseaweedbaddy_Route *route;

                        actor->unk54 = func_80102D78(actor, actor->actorDataf);
                        route = &mem->route;
                        _subaddierouteDll_findOpenRouteDirection(actor, route, mem->yaw, actor->unk54, 100.0f, 0x5000);
                        mem->unk10 = route->unk6;
                    }
                    mem->yaw = ml_easeAngle(mem->yaw, actor->unk54, 0.2f, 2.0f, time_getDelta() * 450.0f);
                    ml_vec3f_getVecFromYaw(&actor->actorDataf[4], mem->yaw, 350.0f);
                    actor_updateMovement(actor, 0x5307);
                }
                if (chseaweedbaddy_shouldEndChase(actor)) {
                    chseaweedbaddy_setState(actor, 6);
                }
                break;
            case 4:
                if (actor_isAnimStopped(actor)) {
                    chseaweedbaddy_setState(actor, 5);
                }
                break;
            case 5:
                _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80800F50_chseaweedbaddy, 0.2f);
                if (actor_isAnimStopped(actor)) {
                    chseaweedbaddy_setState(actor, 6);
                }
                break;
            case 6:
                speed = 300.0f;
                if (_subaddierouteDll_isUpdateFrame(actor)) {
                    Struct_chseaweedbaddy_Route *route;

                    actor->unk54 = func_80102D78(actor, actor->actorDataf);
                    route = &mem->route;
                    _subaddierouteDll_findOpenRouteDirection(actor, route, mem->yaw, actor->unk54, 100.0f, 0x5000);
                    mem->unk10 = route->unk6;
                }
                mem->yaw = ml_easeAngle(mem->yaw, actor->unk54, 0.2f, 2.0f, time_getDelta() * 450.0f);
                ml_vec3f_getVecFromYaw(&actor->actorDataf[4], mem->yaw, 350.0f);
                actor_updateMovement(actor, 0x5307);
                if (ml_vec3f_distance_sq(actor->position, actor->actorDataf) < 6400.0f) {
                    chseaweedbaddy_setState(actor, 7);
                } else if (chseaweedbaddy_canStartChase(actor)) {
                    chseaweedbaddy_setState(actor, 3);
                }
                break;
            case 7:
                if (actor_isAnimStopped(actor)) {
                    chseaweedbaddy_setState(actor, 1);
                }
                break;
        }
        {
            f32 oldYaw = actor->rotation[1];

            actor->unk50 = ml_moveTowards_f(actor->unk50, speed, dt * 800.0f);
            actor->rotation[1] = ml_normalizeAngle_f(actor->rotation[1] + actor->unk50 * dt);
            chseaweedbaddy_playTurnSound(actor, oldYaw);
        }
    }
}

void chseaweedbaddy_update(Actor *actor) {
    _sudeflect_updateCylinderCollisions(actor->position, actor->scale * 120.0f, actor->scale * 100.0f, 0, 0xA);
}

void chseaweedbaddy_initRoute(Actor *actor) {
    Struct_chseaweedbaddy_Memory *mem;

    if (rand_percentChance(0.4f)) {
        chseaweedbaddy_swapPosition(actor);
    }
    _subaddieDll_updateActorSurface(actor);
    actor_saveStorageState(actor);
    mem = actor_getAdditionalMem(actor, 1);
    _subaddierouteDll_initSearchResult(actor, &mem->route, actor->position);
    mem->unk10 = 0;
    ml_vec3f_copy(mem->home, actor->position);
    actor_setScale(actor, actor->scale * 0.7f);
    actor->unk50 = 0.0f;
    actor_setAnimTimer(actor, rand_f());
}

s32 chseaweedbaddy_handleEvent(Actor *arg0, s32 arg1, s32 arg2) {
    void *unused = &arg2;

    switch (arg1) {
        case 0x3F:
            chseaweedbaddy_setHitState(arg0, arg2);
            return 1;
        case 0x40:
            _chexploder_queueAtPosition(arg0, arg0->position, 4);
            return 1;
        case 0x90:
            chseaweedbaddy_breakExploder(arg0);
            return 1;
        case 0x95:
            _subaddierouteDll_cacheRouteNodes(arg0);
            return 1;
        case 0x8F:
            if (!arg2) {
                chseaweedbaddy_setState(arg0, 1);
            }
            break;
        case 2:
            if (!_subaddieDll_updateSurfaceRegion(arg0)) {
                if (!actor_setStorageState(arg0, 1)) {
                    _subaddiefade_startFadeOut(arg0);
                    return 1;
                }
            } else {
                chseaweedbaddy_setState(arg0, 6);
                return 1;
            }
            break;
        default:
            return 0;
    }
    return 1;
}

void chseaweedbaddy_init(Actor *actor) {
    actor_setScale(actor, actor->scale * 0.7f);
    actor_setAnimTimer(actor, rand_f());
}

void chseaweedbaddy_draw(Actor *actor, GraphicsBuffers *arg1) {
    modelRender_setAppendageVisibility(1, 0);
    modelRender_setAppendageVisibility(2, 0);
    modelRender_setAppendageVisibility(3, 1);
    modelRender_setAppendageVisibility(4, 0);
    modelRender_setAppendageVisibility(5, 1);
    func_80101870(actor, arg1);
}

void chseaweedbaddy_setState(Actor *arg0, s32 arg1) {
    Struct_chseaweedbaddy_Memory *mem;

    mem = actor_getAdditionalMem(arg0, 1);
    switch (arg1) {
    case 1:
        _subaddieDll_entrypoint_4(arg0, 0);
        break;
    case 2:
        _subaddieDll_entrypoint_4(arg0, 1);
        break;
    case 3:
        player_getCachedCoords(arg0->actorDataf);
        mem->yaw = func_8010CD28(arg0);
        break;
    case 6:
        ml_vec3f_copy(arg0->actorDataf, mem->home);
        arg0->unk58 = 1.4f;
        break;
    case 7:
        arg0->unk58 = 1.4f;
        break;
    }
    func_80102424(arg0, arg1);
}

void chseaweedbaddy_setHitState(Actor *actor, s32 arg1) {
    if (!actor->unk7A_2 && actor->unk70_10 != 4) {
        chseaweedbaddy_setState(actor, 4);
    }
}

s32 chseaweedbaddy_canStartChase(Actor *actor) {
    if (actor->unk58 > 0.0f) {
        return FALSE;
    }
    if (actor->unk64_29) {
        return TRUE;
    }
    if (actor_hasStorageState(actor)) {
        return FALSE;
    }
    if (!_subaddierouteDll_isUpdateFrame(actor)) {
        return FALSE;
    }
    if (!player_isPointInTargetCylinder(actor->position, 1000, 500, -50)) {
        return FALSE;
    }
    if (!actor_isPositionWithinRegionHeightRange(actor, actor->position, 1000.0f, -200.0f)) {
        return FALSE;
    }
    return _suchase_getNearestActor() == actor->marker;
}

s32 chseaweedbaddy_shouldEndChase(Actor *actor) {
    if (actor->unk64_29) {
        return FALSE;
    }
    if (!_subaddierouteDll_isUpdateFrame(actor)) {
        return FALSE;
    }
    if (!player_isPointInTargetCylinder(actor->position, 1000, 500, -50)) {
        return TRUE;
    }
    if (!actor_isPositionWithinRegionHeightRange(actor, actor->position, 1000.0f, -200.0f)) {
        return TRUE;
    }
    return _suchase_getNearestActor() != actor->marker;
}

void chseaweedbaddy_swapPosition(Actor *actor) {
    Actor *found[8];
    Actor *other;
    s32 count;
    f32 position[3];
    s32 pad;
    s32 i;
    f32 temp;

    count = _subaddiefind_findActorsNearPosition(0x35D, found, 8, actor->position, 3500.0f, ml_vec3f_distance_sq);
    for (i = 0; i < count;) {
        if (mlAbsF(found[i]->position[1] - actor->position[1]) > 800.0f) {
            found[i] = found[--count];
        } else {
            i++;
        }
    }
    if (count) {
        other = found[rand_iBounded(0, count)];
        ml_vec3f_copy(position, actor->position);
        ml_vec3f_copy(actor->position, other->position);
        ml_vec3f_copy(other->position, position);
        temp = actor->rotation[1];
        actor->rotation[1] = other->rotation[1];
        other->rotation[1] = temp;
        do {
            temp = actor->unk74_7;
            actor->unk74_7 = other->unk74_7;
            other->unk74_7 = temp;
        } while (0);
        actor_updateMarkerTransform(other);
    }
}

void chseaweedbaddy_breakExploder(Actor *actor) {
    Actor *exploder;
    f32 position[3];

    exploder = actorList_getFromMarker(event_getPointerArg());
    _chexploder_setAppendageVisibility(exploder, 1, 0);
    _chexploder_setAppendageVisibility(exploder, 2, 0);
    _chexploder_setAppendageVisibility(exploder, 3, 0);
    _chexploder_setAppendageVisibility(exploder, 4, 1);
    _chexploder_setAppendageVisibility(exploder, 5, 0);
    _chexploder_setActivePieces(exploder, D_80800F9C_chseaweedbaddy);
    _chexploder_setVelocityRange(exploder, 500.0f, 600.0f);
    _chexploder_setMaxBounces(exploder, 3);
    actor_getCenterPosition(actor, position);
    particleEmitter_spawnFromCommands(position, position, actor->scale, 4, D_80800F5C_chseaweedbaddy);
    _subaddieaudioquick_playSound(actor, actor->position, D_80800F90_chseaweedbaddy);
    if (!actor_setStorageState(actor, 3)) {
        actor_mark_delete(actor);
    }
}

void chseaweedbaddy_playTurnSound(Actor *actor, f32 oldYaw) {
    s32 i;
    s32 crossed = FALSE;

    for (i = 0; i < 2; i++) {
        if (ml_balancedNormalizeAngle_f(oldYaw) <= D_80800FAC_chseaweedbaddy[i] && D_80800FAC_chseaweedbaddy[i] < ml_balancedNormalizeAngle_f(actor->rotation[1])) {
            crossed = TRUE;
            break;
        }
    }
    if (crossed && actor->unk50 > 100.0f) {
        sfxsource_setSoundListPitch(ml_map_f(actor->unk50, 100.0f, 700.0f, 1.0f, 1.15f));
        _subaddieaudioquick_playSound(actor, actor->position, D_80800FB4_chseaweedbaddy);
    }
}
