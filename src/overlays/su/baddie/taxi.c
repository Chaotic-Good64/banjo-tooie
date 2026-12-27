#include "common.h"

typedef struct {
    f32 unk0[3];
    f32 unkC[3];
    f32 unk18;
    f32 unk1C;
    s16 unk20;
} Struct_subaddietaxi_1;

typedef struct {
    u8 pad0[4];
    f32 unk4[3];
    u8 pad10[4];
    s32 unk14;
    u8 pad18[0x30];
    s32 unk48;
    u8 pad4C[0x2A];
    u16 unk76_15 : 9;
    u16 unk76_6 : 7;
} Struct_subaddietaxi_13;

f32 taxi_getPosition(s32, f32 *, s32 *, s32 *);
s32 activePlayer_getActionForTarget(ActorMarker *);
s32 activePlayer_interruptWithMarkerAndValue(ActorMarker *, s32);
s32 taxi_getFlags(s32);
void taxi_restoreDestination(s32);
s32 collision_findFloorHeight(f32 *, f32, f32, s32, f32 *);
s32 ml_getPitchFromVector(f32 *, f32 *);
void _subaddiefade_startFadeIn(Actor *);
s32 _subaddiefade_getAlpha(Actor *);
s32 actor_spawnStorageParticles(Actor *, s16 *);
s32 _subaddieDll_entrypoint_4(Actor *, s32);
s32 event_sendToActor(Actor *, s32, s32);
s32 map_getCurrent(void);
void ml_vec3f_copy(f32 *, f32 *);
void actor_mark_delete(Actor *);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void boneTransformList_setTranslation(s32, s32, f32 *);
s32 actor_updateMovement(Actor *, s32);
void actor_getVectorA(f32[3]);
f32 ml_absBalancedNormalizeAngle_diff_f(f32, f32);
Actor *actor_spawnWithYaw_f32(u32, f32 *, s32);
s32 subaddietaxi_getData();
void taxi_setState(s32, s32);
void _fxsparkle_spawnAtPosition(f32*, u32);
s32 timer_reachedZero(f32*);
f32 ml_map_f(f32 value, f32 in_min, f32 in_max, f32 out_min, f32 out_max);
f32 ml_mapNormal_f(f32 value, f32 min, f32 max);
void ml_vec3f_interpolate(f32*, f32*, f32*, f32);
f32 func_8001395C(f32);
void actor_clearShadow(Actor*);
void ml_vec3f_clear(f32 vec[3]);
s32 func_800E1610(s32, f32, f32, f32*);
f32 mlAbsF(f32);
f32 activePlayer_getYaw(void);
f32 ml_balancedNormalizeAngle_diff_f(f32, f32);
f32 ml_getYawBetween(f32[3], f32[3]);
s32 taxi_getState(s32);
f32 taxi_getDestination(s32, f32 *, s32 *);
void taxi_updateRoute(s32, f32 *, f32);
void *actor_getAnimCtrl(Actor *);
void anctrl_setPlaybackSpeed(void *, f32);
void anctrl_setCallback(void *, void *);
void _subaddietaxi_setUniformBoneTranslation(void);
void _subaddiefade_setAlpha(Actor *, s32);
void taxi_setDestination(s32, f32 *, f32, s32);
void ml_vec3f_getVecFromYaw(f32 *, f32, f32);
s32 particleEmitter_spawnFromCommands(f32 *, f32 *, f32, s32, s32 *);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);

s32 subaddietaxi_isFacingPlayer(Actor *arg0, f32 arg1);
void subaddietaxi_spawnLandingEffect(Actor *actor);
s16 subaddietaxi_getActorId(s32 arg0);

s32 D_80800D50_subaddietaxi[3] = { 0x00130417, 0x00164650, 0x00000000 };
s32 D_80800D5C_subaddietaxi[3] = { 0x001304ED, 0x000103E8, 0x13880000 };
s32 D_80800D68_subaddietaxi[3] = { 0x001304EE, 0x000103E8, 0x13880000 };

s32 D_80800D74_subaddietaxi[16] = {
    0x001D09DD, 0x002B00CC, 0x01000022, 0x00800099, 0x00CC0100, 0x00150000, 0x00260019, 0x00000007,
    0x002D0096, 0x00C8001E, 0x001E001E, 0x00208080, 0x80C0000B, 0x00140032, 0x00050000, 0x00000000,
};

s16 D_80800DB4_subaddietaxi[17] = {
    0xFFFF, 0x0142, 0x0291, 0x028C, 0x028C, 0x028C, 0x028C, 0x03D6,
    0x03D6, 0x03D6, 0x03D6, 0x0346, 0x0291, 0x0486, 0x0486, 0x0486,
    0x0000,
};

void subaddietaxi_startTransition(Actor *this, s32 arg1, f32 *arg2, s32 arg3) {
    u8 *s = (u8 *)subaddietaxi_getData();

    if (arg3 >= 0) {
        func_80102424(this, arg3);
    }
    ml_vec3f_copy((f32 *)s, this->position);
    ml_vec3f_copy((f32 *)(s + 0xC), arg2);
    *(f32 *)(s + 0x18) = *(f32 *)((u8 *)this + 0x38);
    *(f32 *)((u8 *)this + 0x38) = 0.05f;
    *(f32 *)(s + 0x1C) = 0.5f;
}

s32 subaddietaxi_updateTransition(Actor *actor, s32 arg1) {
    Struct_subaddietaxi_1 *mem;
    s32 flags;
    f32 progress;

    mem = (Struct_subaddietaxi_1 *) subaddietaxi_getData();
    flags = taxi_getFlags(arg1);
    taxi_setState(arg1, 6);
    if (mem->unk1C == 0.0f) {
        return 1;
    }
    if (flags & 1) {
        _fxsparkle_spawnAtPosition(actor->position, 0xB);
    }
    timer_reachedZero(&mem->unk1C);
    progress = ml_map_f(mem->unk1C, 0.0f, 0.5f, 0, 1.0f);
    actor->scale = ml_mapNormal_f(progress, mem->unk18, 0.05f);
    ml_vec3f_interpolate(actor->position, mem->unkC, mem->unk0, progress);
    actor->position[1] += func_8001395C(progress * 3.1415927f) * 200.0f;
    actor_clearShadow(actor);
    if (mem->unk1C == 0.0f) {
        mem->unk18 = mem->unk1C;
        ml_vec3f_clear(mem->unk0);
        ml_vec3f_clear(mem->unkC);
        if (flags & 4) {
            func_800E1610(0, 20.0f, 0.9f, actor->position);
        }
        if (flags & 2) {
            subaddietaxi_spawnLandingEffect(actor);
        }
        return 1;
    }
    return 0;
}

s32 subaddietaxi_isFacingPlayer(Actor *arg0, f32 arg1) {
    f32 position[3];
    f32 pad;
    f32 diff;
    player_getCachedCoords(position);
    diff = ml_getYawBetween(position, arg0->position);
    diff = ml_balancedNormalizeAngle_diff_f(activePlayer_getYaw(), diff);
    return mlAbsF(diff) < arg1;
}

int subaddietaxi_isInteractionAllowed(Actor *arg0, s32 arg1) {
    switch (taxi_getState(arg1)) {
        case 1:
        case 5:
            break;
        default:
            return 0;
    }
    if (!subaddietaxi_isFacingPlayer(arg0, 90.0f)) {
        return 0;
    }
    if (_subaddiefade_getAlpha(arg0) < 0x78) {
        return 0;
    }
    return activePlayer_getActionForTarget(arg0->marker) == 0x13 && activePlayer_interruptWithMarkerAndValue(arg0->marker, arg1);
}

void subaddietaxi_entrypoint_3(void) {
}

void subaddietaxi_updateSavedLocations(void) {
    f32 sp44[3];
    s32 map;
    s32 i;
    f32 temp_f0;
    s32 sp34;

    do {
        map = map_getCurrent();
    } while (0);
    for (i = 1; i < 0x10; i++) {
        switch (taxi_getState(i)) {
            case 0:
            case 2:
            case 3:
            case 4:
                break;
            case 1:
                temp_f0 = taxi_getDestination(i, sp44, &sp34);
                if (sp34 == map) {
                    taxi_updateRoute(i, sp44, temp_f0);
                }
                break;
            case 5:
                taxi_restoreDestination(i);
                taxi_setState(i, 1);
                temp_f0 = taxi_getDestination(i, sp44, &sp34);
                if (sp34 == map) {
                    taxi_updateRoute(i, sp44, temp_f0);
                }
                break;
            case 6:
                temp_f0 = taxi_getDestination(i, sp44, &sp34);
                if (sp34 == map) {
                    taxi_updateRoute(i, sp44, temp_f0);
                }
                break;
        }
    }
}

s32 subaddietaxi_loadLocation(Actor *arg0, s32 arg1) {
    s32 map;
    s32 propParam;
    f32 position[3];
    f32 yaw;
    s32 found;

    found = FALSE;
    yaw = taxi_getPosition(arg1, position, &map, &propParam);
    if (map_getCurrent() == map) {
        arg0->rotation[1] = yaw;
        ml_vec3f_copy(arg0->position, position);
        arg0->unk74_7 = propParam;
        found = TRUE;
        _subaddiefade_startFadeIn(arg0);
        _subaddieaudioquick_playSound(arg0, arg0->position, D_80800D5C_subaddietaxi);
    } else {
        actor_mark_delete(arg0);
    }
    taxi_setState(arg1, 1);
    taxi_restoreDestination(arg1);
    return found;
}

void subaddietaxi_setUniformBoneTranslation(s32 arg0, s32 arg1) {
    f32 scale[3];
    f32 value = *(f32 *) &arg1;

    ml_vec3f_assign_value(scale, value, value, value);
    boneTransformList_setTranslation(arg0, 0x12, scale);
}

void subaddietaxi_startRide(ActorMarker *arg0) {
    Actor *actor = actorList_getFromMarker(arg0);
    f32 *player = (f32 *)subaddietaxi_getData();
    void *anim = actor_getAnimCtrl(actor);
    volatile f32 speed;
    ml_vec3f_copy(player, actor->position);
    player[6] = *(f32 *)((u8 *)actor + 0x38);
    anctrl_setCallback(anim, _subaddietaxi_setUniformBoneTranslation);
    speed = 1.0f;
    anctrl_setPlaybackSpeed(anim, speed);
    _subaddiefade_setAlpha(actor, 0xFF);
}

void subaddietaxi_updateRide(ActorMarker *marker, f32 *arg1, f32 arg2, f32 t, s32 arg4) {
    Actor *this = actorList_getFromMarker(marker);
    u8 *s = (u8 *)subaddietaxi_getData();
    f32 speed[2];

    if (taxi_getFlags(arg4) & 1) {
        _fxsparkle_spawnAtPosition(this->position, 0xB);
    }
    ml_vec3f_interpolate(this->position, arg1, (f32 *)s, arg2);
    this->scale = ml_map_f(t, 0.0f, 1.0f, 0.01f, *(f32 *)(s + 0x18));
    if (0.45f < t) {
        speed[0] = 1 / t;
    } else {
        speed[0] = ml_map_f(t, 0.0f, 0.45f, 0.01f, 1.0f / t);
    }
    anctrl_setPlaybackSpeed(actor_getAnimCtrl(this), speed[0]);
}

void subaddietaxi_saveLocation(Actor *this, s32 arg1) {
    if (!this->unk64_17) {
        taxi_setDestination(arg1, this->position, this->rotation[1], map_getCurrent());
    }
}

void subaddietaxi_startFall(Actor *this, s32 arg1, s32 arg2) {
    u8 *s = (u8 *)subaddietaxi_getData();

    if (arg2 >= 0) {
        func_80102424(this, arg2);
    }
    *(f32 *)((u8 *)this + 0x34) = -6800.0f;
    ml_vec3f_getVecFromYaw((f32 *)((u8 *)this + 0x28), *(f32 *)((u8 *)this + 0x48), 300.0f);
    *(f32 *)((u8 *)this + 0x2C) = 1800.0f;
    *(f32 *)((u8 *)this + 0x18) = 8.0f;
    *(f32 *)((u8 *)this + 0x1C) = *(f32 *)((u8 *)this + 0x38);
    *(f32 *)((u8 *)this + 0x38) = 0.05f;
    _subaddieDll_entrypoint_4((s32)this, 1);
    *(s16 *)(s + 0x20) = 0;
}

s32 subaddietaxi_updateFall(Actor *arg0, s32 arg1) {
    Struct_subaddietaxi_1 *mem;
    s32 alpha;
    s32 flags;
    s32 collision;
    s32 landed;
    f32 normal[3];
    f32 angle;
    f32 pad;
    f32 floor;

    mem = (Struct_subaddietaxi_1 *) subaddietaxi_getData();
    taxi_setState(arg1, 5);
    timer_reachedZero(&arg0->actorDataf[0]);
    if (arg0->actorDataf[7] != 0.0f) {
        flags = taxi_getFlags(arg1);
        if (flags & 1) {
            _fxsparkle_spawnAtPosition(arg0->position, 0xB);
        }
        collision = actor_updateMovement(arg0, 0x204024);
        if (collision & 0x28) {
            landed = collision & 8;
            if (collision & 0x20) {
                actor_getVectorA(normal);
                if (ml_getPitchFromVector(normal, &angle)) {
                    if (ml_absBalancedNormalizeAngle_diff_f(angle, 90.0f) < 45.0f) {
                        landed++;
                    }
                } else if (normal[1] > 0.0f) {
                    landed++;
                }
            }
            if (landed) {
                ml_vec3f_clear(&arg0->actorDataf[4]);
                arg0->actorDataf[7] = 0.0f;
                if (collision_findFloorHeight(arg0->position, 50.0f, -50.0f, arg0->unk14, &floor) && arg0->position[1] < floor) {
                    arg0->position[1] = floor;
                }
                if (flags & 4) {
                    func_800E1610(0, 20.0f, 0.9f, arg0->position);
                }
                if (flags & 2) {
                    subaddietaxi_spawnLandingEffect(arg0);
                }
            }
        }
    }
    alpha = _subaddiefade_getAlpha(arg0);
    _subaddiefade_setAlpha(arg0, ml_map_f(arg0->actorDataf[0], 0.0f, 1.0f, 0, 255.0f));
    arg0->scale = ml_map_f(arg0->actorDataf[0], 7.7f, 8.0f, arg0->actorDataf[1], 0.05f);
    if (alpha == 0xFF && _subaddiefade_getAlpha(arg0) != 0xFF) {
        _subaddieaudioquick_playSound(arg0, arg0->position, D_80800D68_subaddietaxi);
    }
    if (_subaddiefade_getAlpha(arg0) != 0xFF) {
        actor_spawnStorageParticles(arg0, &mem->unk20);
    }
    if (arg0->actorDataf[0] == 0.0f || arg0->position[1] < -30000.0f) {
        _subaddieDll_entrypoint_4(arg0, 0);
        return 1;
    }
    return 0;
}

s32 subaddietaxi_entrypoint_12(u8 *arg0, s32 arg1)
{
  s32 var_v0;
  var_v0 = 0;
  var_v0 = (*((f32 *) (((s8 *) arg0) - -0x34))) == 0.0f;
  if ((*((f32 *) (((s8 *) arg0) - -0x34))) == 0.0f)
  {
  }
  return var_v0;
  var_v0 = 1;
}

s32 subaddietaxi_claimRouteAndSaveDestination(Struct_subaddietaxi_13 *this, s32 arg1, s32 arg2, s32 arg3) {
    s32 ret;
    void *unused = &arg2;

    ret = taxi_claimRoute(arg1, arg2, arg3);

    if (ret) {
        taxi_saveDestination(arg1, this->unk4, this->unk48, map_getCurrent(), this->unk76_15);
        taxi_restoreDestination(arg1);
    }
    this->unk14 = 0x420021;
    return ret;
}

void subaddietaxi_entrypoint_14(s32 arg0, s32 arg1) {
    (*(s16 *)((s8 *)(subaddietaxi_getData()) + 0x20)) = 0;
    _subaddieDll_entrypoint_4(arg0, 1);
}

s32 subaddietaxi_updateFadeOut(s32 arg0, s32 arg1) {
    actor_spawnStorageParticles(arg0, subaddietaxi_getData() + 0x20);
    if (_subaddiefade_getAlpha(arg0) == 0xFF) {
        _subaddieDll_entrypoint_4(arg0, 0);
        return 1;
    }
    return 0;
}

void subaddietaxi_spawnLandingEffect(Actor *actor) {
    particleEmitter_spawnFromCommands(actor->position, actor->position, 1.0f, 6, D_80800D74_subaddietaxi);
    _subaddieaudioquick_playSound(actor, actor->position, D_80800D50_subaddietaxi);
}

void subaddietaxi_spawn(s32 arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4, s32 arg5) {
    Actor *actor;
    struct {
        s32 propParam;
        s32 taxi;
        f32 yaw;
        f32 position[3];
    } spawn;

    spawn.taxi = arg0;
    spawn.position[0] = *(f32 *) &arg1;
    spawn.position[1] = *(f32 *) &arg2;
    spawn.position[2] = *(f32 *) &arg3;
    spawn.yaw = arg4;
    spawn.propParam = arg5;
    actor = actor_spawnWithYaw_f32(subaddietaxi_getActorId(spawn.taxi), spawn.position, spawn.yaw);
    actor->unk74_7 = spawn.propParam;
    event_sendToActor(actor, 0x44, spawn.taxi);
}

s16 subaddietaxi_getActorId(s32 arg0) {
    return D_80800DB4_subaddietaxi[arg0];
}
