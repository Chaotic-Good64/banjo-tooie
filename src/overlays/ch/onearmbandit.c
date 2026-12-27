#include "common.h"

typedef struct {
    ActorMarker *marker;
} Struct_chonearmbandit_eventArg;

typedef struct {
    s32 unk0;
    f32 unk4;
    s16 unk8;
    s16 unkA;
} Struct_chonearmbandit_1280;

void *actor_getAdditionalMem(Actor *, u32);
void actor_mark_delete(Actor *);
s32 actor_disableCollision(Actor *);
f32 actor_getAnimTimer(Actor *);
s32 actor_isAnimAt(Actor *, f32);
s32 actor_isAnimStopped(Actor *);
Actor *actorList_getFromMarker(ActorMarker *);
u32 character_getActiveIndex(void);
s32 collectable_isSpawned(s32, s32);
void collectable_spawnItem(u32, s32, f32 *, u32, ActorMarker *);
f32 ml_normalizeAngle_f(f32);
f32 ml_balancedNormalizeAngle_diff_f(f32, f32);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void ml_vec3f_copy(f32[3], f32[3]);
void modelRender_setAppendageVisibility(s32, s32);
void modelRender_setPreDrawCallback(s32 (*)(Actor *), Actor *);
f32 rand_fBounded(f32, f32);
int rand_percentChance(f32);
f32 time_getDelta(void);
s32 timer_reachedZero_dupe(f32 *);
s32 main_getFrameCountBits(s32);
s32 particleEmitter_spawnFromCommands(f32 *, f32 *, f32, s32, s32 *);
void func_800C4AF0(f32 *, void *);
void *modelRender_drawModel(f32[3], f32[3], f32, f32[3], s32);
f32 ml_getPitchBetween(f32 *, f32 *);
f32 ml_getYawBetween(f32 *, f32 *);
f32 ml_easeAngle(f32, f32, f32, f32, f32);
s32 ml_isAngleWithin(f32, f32, f32);
f32 func_800F3780(f32, f32 *, s16);
void event_setPointerArg(void *);
void *event_getPointerArg(void);
s32 actor_preDraw(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void func_80102424(Actor *, s32);
void func_80102BF8(Actor *, f32, f32, f32);
s32 actor_isNearIdealYaw(Actor *, f32);
f32 func_80102D78(Actor *, f32 *);
void actor_setScale(Actor *, f32);
s32 actor_setSecondaryModel(ActorMarker *);
void actor_getCenterPosition(Actor *, f32 *);
s32 actor_setStorageState(Actor *, s32);
s32 actor_hasStorageState(Actor *);
Actor *func_80108528(s32, f32 *, s32, Actor **);
void actor_copySpawnSettings(Actor *, Actor *);
void func_80108B04(Actor *, u32);
void actor_spawnHitBurstAtCenter(Actor *, s32);
s32 actor_shouldDropReward(Actor *);
s32 actor_updateMovement(Actor *, s32);
s32 func_8010C9B0(f32 *, s32);
void player_predictPosition(s32, f32 *, f32);
s32 player_getCachedTransformation();
void _chbaddiesetup_addCallbackWithFiveArgs(s32, s32, s32, s32, s32, s32);
void _chexploder_queueAtMarkerPosition(Actor *, f32 *, s32);
void _chexploder_setVelocityRange(Actor *, f32, f32);
void _chexploder_setAppendageVisibility(Actor *, s32, s32);
void _spawnQueue_bundleWithYaw_f32();
s32 _subaddieDll_updateSurfaceRegion(Actor *);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
s32 _subaddieaudioquick_playAtAnimTime(Actor *, f32 *, u32 *, f32);
void _subaddiefade_startFadeOut(Actor *);
void _subaddiefade_getColor(Actor *, s32 *);
void _subaddiefade_setColor(Actor *, s32 *);
s32 _subaddiejoy_getButtonFrames(Actor *, s32);
f32 _subaddiejoy_updateStickMovement(Actor *, f32 *, s32);
void _subaddiejoy_playRumble(Actor *, f32, f32);
void _subaddierouteDll_cacheRouteNodes(Actor *);
void _subaddierouteDll_initSearchResult(Actor *, void *, f32 *);
s32 _subaddierouteDll_isUpdateFrame(Actor *);
s32 _subaddierouteDll_findOpenRouteDirection(Actor *, void *, f32, f32, f32, s32);
s32 _subaddieskeleton_tryGetReferencePosition(ActorMarker *, s32, f32 *);

void chonearmbandit_initRoute(Actor *actor);
void chonearmbandit_setState(Actor *actor, s32 state);
void chonearmbandit_setHitState(Actor *actor, s32 arg1);
void chonearmbandit_turnTowardPlayer(Actor *actor, f32 arg1);
s32 chonearmbandit_updateMovement(Actor *actor, f32 arg1);
void chonearmbandit_playFootstep(Actor *actor, f32 arg1);
void chonearmbandit_spawnProjectile(Actor *actor);
void chonearmbandit_dropReward(Actor *actor);
s32 chonearmbandit_getAvailableItem(Actor *actor);
void chonearmbandit_remove(Actor *actor, s32 arg1);
s32 chonearmbandit_spawnParticles(Actor *actor);
s32 chonearmbandit_checkHit(Actor *actor);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chonearmbandit_Anim;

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
} Struct_chonearmbandit_ActorData;

void chonearmbandit_updateState(Actor *actor);
void func_80105834(Actor *);
void chonearmbandit_drawModel(Actor *actor, GraphicsBuffers *arg1);
void *func_80108ED0();
void chonearmbandit_initMovement(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chonearmbandit_handleEvent(Actor *actor, s32 event, Struct_chonearmbandit_eventArg arg2);
void chonearmbandit_update(Actor *actor);
void chonearmbandit_draw(Actor *actor, GraphicsBuffers *arg1);
void chonearmbandit_init(Actor *actor);
s32 chonearmbandit_eventHandler(Actor *actor, s32 event, s32 arg2);

u32 D_808011F0_chonearmbandit[3] = { 0x00130417, 0x00163A98, 0x00000000 };
f32 D_808011FC_chonearmbandit[6] = { 0.0f, 0.0f, 0.5f, 1.0f, 1.0f, 0.0f };

s16 D_80801214_chonearmbandit[10] = {
    1, 0, 8, 0, 8, 0, 9, 0,
    10, 0,
};

Struct_chonearmbandit_Anim D_80801228_chonearmbandit[11] = {
    { 0.0f, 0, 0 },
    { 0.8f, 0x180, 68 },
    { 0.8f, 0x180, 1 },
    { 0.6f, 0x182, 1 },
    { 0.8f, 0x180, 1 },
    { 0.9f, 0x181, 2 },
    { 0.8f, 0x180, 1 },
    { 1.25f, 0x17F, 2 },
    { 0.8f, 0x180, 68 },
    { 1.25f, 0, 2 },
    { 0.8f, 0x180, 68 },
};

Struct_chonearmbandit_1280 D_80801280_chonearmbandit[5] = {
    { 3, 4.0f, 253, 0 },
    { 42, 3.0f, 253, 0 },
    { 18, 2.0f, 255, 0 },
    { 67, 1.5f, 578, 0 },
    { 66, 1.75f, 579, 0 },
};

Struct_chonearmbandit_ActorData D_808012BC_chonearmbandit = {
    /*0x0*/ 0x196,
    /*0x2*/ 0x144,
    /*0x4*/ 0x6C9,
    /*0x6*/ 1,
    /*0x8*/ D_80801228_chonearmbandit,
    /*0xC*/ chonearmbandit_updateState,
    /*0x10*/ func_80105834,
    /*0x14*/ chonearmbandit_drawModel,
    /*0x18*/ 0x9C4,
    /*0x1A*/ 0,
    /*0x1C*/ 2.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4305,
    /*0x26*/ 0x261,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0xC,
    /*0x34*/ chonearmbandit_initMovement,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8032,
    /*0x3E*/ 0x501D,
    /*0x40*/ chonearmbandit_handleEvent,
    /*0x44*/ D_80801214_chonearmbandit,
};

ActorData D_80801304_chonearmbandit = {
    /*0x0*/ 0x2EE,
    /*0x2*/ 0x35B,
    /*0x4*/ 0x6CA,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chonearmbandit_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chonearmbandit_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 1.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chonearmbandit_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x410,
    /*0x40*/ chonearmbandit_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

u32 D_8080134C_chonearmbandit[2] = { 0x0013052D, 0x00180000 };
s32 D_80801354_chonearmbandit[4] = { 0x0013052F, 0x000D010C, 0x01260018, 0x00000000 };

s32 D_80801364_chonearmbandit[14] = {
    0x001D09DD, 0x0020C0C0, 0xC0800016, 0x00080022, 0x009900CC, 0x01000133, 0x00150033, 0x0099002B,
    0x00B300E6, 0x000B000A, 0x00140005, 0x0002002D, 0x012C0190, 0x00000000,
};

s32 D_8080139C_chonearmbandit[2] = { 0x00130413, 0x00000000 };

s32 D_808013A4_chonearmbandit[14] = {
    0x001D075C, 0x00150033, 0x00990027, 0x006400C8, 0x006400C8, 0x002B00CC, 0x01000016, 0x1400001B,
    0xFE70FED4, 0x002D012C, 0x0190001E, 0x00050005, 0x000D000A, 0x00000000,
};

s32 D_808013DC_chonearmbandit[3] = { 0x0013052C, 0x000D00F3, 0x010C0000 };

s32 D_808013E8_chonearmbandit[11] = {
    0x001D09E6, 0x00150033, 0x00990027, 0x006400C8, 0x006400C8, 0x002B004C, 0x00660016, 0x10000024,
    0x004C0066, 0x000C000A, 0x00000000,
};

ActorData* chonearmbandit_entrypoint_0()
{
    return &D_808012BC_chonearmbandit;
}
ActorData* chonearmbandit_getActorData()
{
    return &D_80801304_chonearmbandit;
}

void chonearmbandit_initMovement(Actor *actor) {
    actor->actorDataf[3] = 400.0f;
    chonearmbandit_initRoute(actor);
}

void chonearmbandit_initRoute(Actor *actor) {
    void *mem = actor_getAdditionalMem(actor, 1);
    _subaddierouteDll_initSearchResult(actor, mem, actor->position);
    _subaddierouteDll_cacheRouteNodes(actor);
}

void chonearmbandit_updateState(Actor *actor) {
    s32 pad;

    if (actor->unk7A_2) {
        return;
    }
    switch (actor->unk70_10) {
        case 1:
            if (actor->unk64_29) {
                chonearmbandit_setState(actor, 2);
            } else if (func_8010C9B0(actor->position, 1500)) {
                chonearmbandit_setState(actor, 4);
            }
            break;
        case 2:
            if (_subaddieaudioquick_playAtAnimTime(actor, actor->position, D_808011F0_chonearmbandit, 0.75f)) {
                _subaddiejoy_playRumble(actor, 0.8f, 0.2f);
            }
            chonearmbandit_updateMovement(actor, 0.0f);
            if (_subaddiejoy_getButtonFrames(actor, 1)) {
                chonearmbandit_setState(actor, 3);
            } else if (_subaddiejoy_getButtonFrames(actor, 0)) {
                chonearmbandit_setState(actor, 5);
            }
            if (!actor->unk64_29) {
                chonearmbandit_setState(actor, 3);
            }
            break;
        case 3:
            if (_subaddieaudioquick_playAtAnimTime(actor, actor->position, D_808011F0_chonearmbandit, 0.75f)) {
                _subaddiejoy_playRumble(actor, 0.8f, 0.2f);
            }
            chonearmbandit_playFootstep(actor, 0.7f);
            chonearmbandit_updateMovement(actor, 0.0f);
            if (actor_isAnimAt(actor, 0.999f)) {
                if (actor->unk64_29) {
                    if (!_subaddiejoy_getButtonFrames(actor, 1)) {
                        chonearmbandit_setState(actor, 2);
                    }
                } else if (!func_8010C9B0(actor->position, 800)) {
                    chonearmbandit_setState(actor, 4);
                }
            }
            break;
        case 4:
            _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_808011F0_chonearmbandit, 0.75f);
            if (actor_isAnimAt(actor, 0.999f)) {
                if (actor->unk64_29) {
                    chonearmbandit_setState(actor, 2);
                } else if (!func_8010C9B0(actor->position, 1500)) {
                    chonearmbandit_setState(actor, 1);
                } else if (func_8010C9B0(actor->position, 800)) {
                    chonearmbandit_setState(actor, (player_getCachedTransformation() == 0x10) ? 6 : 2);
                }
            } else {
                chonearmbandit_turnTowardPlayer(actor, 0.0f);
                if (func_8010C9B0(actor->position, 1500)) {
                    if (actor_isNearIdealYaw(actor, 8.0f)) {
                        chonearmbandit_setState(actor, 5);
                    }
                } else {
                    chonearmbandit_setState(actor, 1);
                }
            }
            break;
        case 5:
            _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_8080134C_chonearmbandit, 0.1f);
            if (actor_isAnimAt(actor, 0.25f)) {
                func_80108B04(actor, 0);
            }
            if (actor_isAnimStopped(actor)) {
                actor->unk58 -= time_getDelta();
                if (actor->unk58 < 0.0f) {
                    if (actor->unk64_29) {
                        chonearmbandit_setState(actor, 2);
                    } else {
                        chonearmbandit_setState(actor, func_8010C9B0(actor->position, 800) ? ((player_getCachedTransformation() == 0x10) ? 6 : 2) : 4);
                    }
                }
            }
            break;
        case 7:
            if (actor_isAnimStopped(actor)) {
                chonearmbandit_setState(actor, 1);
            }
            break;
        case 6:
            _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_808011F0_chonearmbandit, 0.75f);
            if (actor_isAnimAt(actor, 0.999f)) {
                if (actor->unk64_29) {
                    chonearmbandit_setState(actor, 2);
                } else if (!func_8010C9B0(actor->position, 800)) {
                    chonearmbandit_setState(actor, 4);
                }
            }
            chonearmbandit_updateMovement(actor, 180.0f);
            break;
    }
}

s32 chonearmbandit_handleEvent(Actor *actor, s32 event, Struct_chonearmbandit_eventArg arg2) {
    switch (event) {
        case 0x3F:
            chonearmbandit_setHitState(actor, (s32)arg2.marker);
            return 1;
        case 0x40:
            _chexploder_queueAtMarkerPosition(actor, (*(Actor **)arg2.marker)->position, 4);
            return 1;
        case 0x3D:
            if (!actor_hasStorageState(actor)) {
                chonearmbandit_spawnProjectile(actor);
                return 1;
            }
            break;
        case 0x90:
            chonearmbandit_dropReward(actor);
            return 1;
        case 2:
            if ((s32)actor->unk70_10 > 0 && !_subaddieDll_updateSurfaceRegion(actor)) {
                actor_setStorageState(actor, 1);
                return 1;
            }
            break;
        case 0x95:
            _subaddierouteDll_cacheRouteNodes(actor);
            return 1;
        case 0x38:
            event_setPointerArg(D_80801280_chonearmbandit);
            return 5;
        default:
            return 0;
    }
    return 1;
}

void chonearmbandit_drawModel(Actor *actor, GraphicsBuffers *arg1) {
    modelRender_setAppendageVisibility(3, 1);
    modelRender_setAppendageVisibility(4, 0);
    func_80101870(actor, arg1);
}

void chonearmbandit_setState(Actor *actor, s32 state) {
    func_80102424(actor, state);
    if (state == 5) {
        _subaddieaudioquick_playSound(actor, actor->position, D_80801354_chonearmbandit);
        if (actor->unk64_29) {
            actor->unk58 = 0.36f;
        } else {
            actor->unk58 = 1.2f;
        }
    }
}

void chonearmbandit_setHitState(Actor *actor, s32 arg1) {
    if (&arg1) {}
    if (!actor->unk7A_2 && actor->unk70_10 != 7) {
        chonearmbandit_setState(actor, 7);
    }
}

void chonearmbandit_turnTowardPlayer(Actor *actor, f32 arg1) {
    f32 sp44[3];
    s32 pad;
    f32 diff;
    f32 dt;

    if (actor->unk64_29) {
        _subaddiejoy_updateStickMovement(actor, &actor->unk54, 3);
        func_80102BF8(actor, 0.2f, 6.0f, 220.0f);
    } else {
        dt = time_getDelta();
        player_predictPosition(character_getActiveIndex(), sp44, 0.8f);
        if (actor->unk70_10 == 2 || actor->unk70_10 == 3 || actor->unk70_10 == 6) {
            if (_subaddierouteDll_isUpdateFrame(actor)) {
                actor->unk54 = ml_normalizeAngle_f(arg1 + func_80102D78(actor, sp44));
                _subaddierouteDll_findOpenRouteDirection(actor, actor_getAdditionalMem(actor, 1), actor->rotation[1], actor->unk54, 200.0f, 0x4000);
            }
        } else {
            actor->unk54 = ml_normalizeAngle_f(arg1 + func_80102D78(actor, sp44));
        }
        diff = ml_balancedNormalizeAngle_diff_f(ml_easeAngle(actor->rotation[1], actor->unk54, 0.15f, dt * 4.0f, dt * 120.0f), actor->rotation[1]);
        diff *= func_800F3780(actor_getAnimTimer(actor), D_808011FC_chonearmbandit, 3);
        actor->rotation[1] = ml_normalizeAngle_f(actor->rotation[1] + diff);
    }
}

s32 chonearmbandit_updateMovement(Actor *actor, f32 arg1) {
    f32 saved;
    s32 pad;
    f32 joy;
    s32 moving;

    saved = actor->actorDataf[3];
    if (actor->unk64_29) {
        joy = _subaddiejoy_updateStickMovement(actor, NULL, 0);
        actor->actorDataf[3] = func_800F3780(actor_getAnimTimer(actor), D_808011FC_chonearmbandit, 3) * (actor->scale * (joy * 400.0f));
    } else {
        actor->actorDataf[3] = func_800F3780(actor_getAnimTimer(actor), D_808011FC_chonearmbandit, 3) * (actor->scale * 400.0f);
    }
    chonearmbandit_turnTowardPlayer(actor, arg1);
    if (actor->unk64_29) {
        actor_updateMovement(actor, 0x205025);
    } else {
        actor_updateMovement(actor, 0x5425);
    }
    moving = FALSE;
    if (0.0f < actor->actorDataf[3]) {
        moving = TRUE;
    }
    actor->actorDataf[3] = saved;
    return moving;
}

void chonearmbandit_playFootstep(Actor *actor, f32 arg1) {
    f32 pos[3];

    if (_subaddieaudioquick_playAtAnimTime(actor, actor->position, D_808011F0_chonearmbandit, arg1)) {
        if (_subaddieskeleton_tryGetReferencePosition(actor->marker, 5, pos)) {
            if (actor->position[1] < pos[1]) {
                pos[1] = actor->position[1];
            }
            particleEmitter_spawnFromCommands(pos, pos, 0.7f, 6, D_80801364_chonearmbandit);
        }
        _subaddiejoy_playRumble(actor, 1.4f, 0.3f);
    }
}

void chonearmbandit_spawnProjectile(Actor *actor) {
    f32 target[3];
    f32 pos[3];
    Actor *spawned;
    f32 yaw;

    if (!_subaddieskeleton_tryGetReferencePosition(actor->marker, 4, pos)) {
        ml_vec3f_copy(pos, actor->position);
        pos[1] += actor->scale * 60.0f;
    }
    spawned = func_80108528(0x35B, pos, actor->rotation[1], &actor);
    actor_setScale(spawned, actor->scale);
    player_predictPosition(character_getActiveIndex(), target, 0.8f);
    target[1] += 60.0f;
    if (actor->unk64_29) {
        yaw = ml_normalizeAngle_f(ml_getYawBetween(spawned->position, target));
        if (ml_isAngleWithin(yaw, actor->rotation[1], 8.0f)) {
            spawned->rotation[1] = yaw;
        } else {
            spawned->rotation[1] = actor->rotation[1];
        }
    } else {
        yaw = spawned->rotation[1] = ml_normalizeAngle_f(ml_getYawBetween(spawned->position, target));
        yaw = ml_balancedNormalizeAngle_diff_f(yaw, actor->rotation[1]);
        if (yaw < -60.0f) {
            spawned->rotation[1] = actor->rotation[1] - 60.0f;
        } else if (yaw > 60.0f) {
            spawned->rotation[1] = actor->rotation[1] + 60.0f;
        }
    }
    spawned->rotation[0] = ml_normalizeAngle_f(ml_getPitchBetween(spawned->position, target));
    if (spawned->rotation[0] > 180.0f) {
        if (spawned->rotation[0] < 350.0f) {
            spawned->rotation[0] = 350.0f;
        }
    } else if (spawned->rotation[0] > 10.0f) {
        spawned->rotation[0] = 10.0f;
    }
    actor_copySpawnSettings(spawned, actor);
}

void chonearmbandit_dropReward(Actor *actor) {
    s32 sp4C[3];
    Actor *other;
    s32 item;
    f32 pos[3];
    f32 yaw;
    s32 id;

    other = actorList_getFromMarker(event_getPointerArg());
    _chexploder_setAppendageVisibility(other, 3, 0);
    _chexploder_setAppendageVisibility(other, 4, 1);
    _chexploder_setVelocityRange(other, 1000.0f, 1200.0f);
    _subaddiefade_getColor(actor, sp4C);
    _subaddiefade_setColor(other, sp4C);
    _subaddieaudioquick_playSound(actor, actor->position, D_8080139C_chonearmbandit);
    _subaddiejoy_playRumble(actor, 1.4f, 0.3f);
    actor->unk64_24 = FALSE;
    item = chonearmbandit_getAvailableItem(actor);
    if (item) {
        collectable_spawnItem(item, 8, actor->position, 1, NULL);
    } else if (actor_shouldDropReward(actor)) {
        yaw = rand_fBounded(0.0f, 359.0f);
        if (rand_percentChance(0.5f)) {
            id = 0x18;
        } else {
            id = 0x19;
        }
        actor_getCenterPosition(actor, pos);
        _chbaddiesetup_addCallbackWithFiveArgs((s32) _spawnQueue_bundleWithYaw_f32, id, *(s32 *) &pos[0], *(s32 *) &pos[1], *(s32 *) &pos[2], *(s32 *) &yaw);
    }
    if (!actor_setStorageState(actor, 3)) {
        actor_mark_delete(actor);
    }
}

s32 chonearmbandit_getAvailableItem(Actor *actor) {
    s32 item;
    s32 pad;

    item = actor->unk74_7 - 0x31;
    if (collectable_isSpawned(item, 8)) {
        return 0;
    }
    return item;
}

void chonearmbandit_update(Actor *actor) {
    f32 dt;

    dt = time_getDelta();
    if (timer_reachedZero_dupe(&actor->unk58) && !actor->unk7C_12 && !actor->unk64_20) {
        actor_disableCollision(actor);
        _subaddiefade_startFadeOut(actor);
        actor->unk64_20 = TRUE;
    }
    actor->unk54 += dt * actor->actorDataf[4];
    if (main_getFrameCountBits(1)) {
        chonearmbandit_spawnParticles(actor);
    }
    if (actor->unk70_10 == 1) {
        chonearmbandit_checkHit(actor);
    }
}

void chonearmbandit_init(Actor *actor) {
    f32 sign;

    if (rand_percentChance(0.5f)) {
        sign = -1.0f;
    } else {
        sign = 1.0f;
    }
    actor->actorDataf[4] = rand_fBounded(600.0f, 800.0f) * sign;
    actor->unk58 = 4.0f;
    actor->actorDataf[3] = 1000.0f;
}

s32 chonearmbandit_eventHandler(Actor *actor, s32 event, s32 arg2) {
    s32 *unused = &arg2;

    if (event == 0x40) {
        chonearmbandit_remove(actor, arg2);
        return 1;
    }
    return 0;
}

void chonearmbandit_draw(Actor *actor, GraphicsBuffers *arg1) {
    f32 rotation[3];

    if (&arg1) {}
    ml_vec3f_assign_value(rotation, actor->unk50, actor->unk54, 0.0f);
    modelRender_setPreDrawCallback(actor_preDraw, actor);
    modelRender_drawModel(actor->position, rotation, actor->scale, NULL, actor_setSecondaryModel(actor->marker));
}

void chonearmbandit_remove(Actor *actor, s32 arg1) {
    if (&arg1) {}
    particleEmitter_spawnFromCommands(actor->position, actor->position, actor->scale, 6, D_808013A4_chonearmbandit);
    func_800C4AF0(actor->position, D_808013DC_chonearmbandit);
    actor_disableCollision(actor);
    actor_mark_delete(actor);
}

s32 chonearmbandit_spawnParticles(Actor *actor) {
    return particleEmitter_spawnFromCommands(actor->position, NULL, actor->scale, 1, D_808013E8_chonearmbandit);
}

s32 chonearmbandit_checkHit(Actor *actor) {
    s32 flags = 6;

    if (!actor->unk64_20) {
        flags = 0x100006;
    }
    if (actor_updateMovement(actor, flags) & 0x30) {
        actor_spawnHitBurstAtCenter(actor, 0);
        chonearmbandit_remove(actor, 0);
        return 1;
    }
    return 0;
}
