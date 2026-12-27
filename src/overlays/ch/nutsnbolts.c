#include "common.h"

typedef struct {
    u8 pad0[0x18];
    f32 unk18;
    f32 unk1C;
} Struct_chnutsnbolts_92C;

typedef struct {
    u8 pad0[0x16];
    u8 unk16;
} Struct_chnutsnbolts_A88;

typedef struct {
    s16 unk0[4];
    u8 route[6];
    u16 unkE;
    u8 pad10[4];
    s16 unk14;
    u8 unk16;
    f32 unk18;
    f32 unk1C;
} Struct_chnutsnbolts;

void *actor_getAdditionalMem(Actor *, u32);
void _subaddierouteDll_initSearchResult(Actor *, void *, f32 *);
void player_getCachedCoords(f32 *);
s32 actor_hasStorageState(Actor *);
s32 actor_isStorageStateFour(Actor *);
void player_pushAllOutOfActorSphere(Actor *);
s32 timer_reachedZero_dupe(f32 *);
f32 time_getDelta(void);
s32 actor_updateMovement(Actor *, s32);
s32 mapModel_isInsideBounds(f32 *);
void actor_mark_delete(Actor *);
void actor_getVectorA(f32[3]);
void ml_vec3f_reflect(f32[3], f32[3], f32[3]);
f32 ml_vec2f_magnitude(f32 *);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
s32 actor_isAnimStopped(Actor *);
f32 _subaddiejoy_updateStickMovement(Actor *, f32 *, s32);
void func_80102BF8(Actor *, f32, f32, f32);
f32 actor_getAnimTimer(Actor *);
f32 func_800F3780(f32, void *, s16);
void actor_moveWithScale(Actor *, u32, f32);
s32 _subaddierouteDll_isUpdateFrame(Actor *);
f32 func_80102D78(Actor *, f32 *);
s32 _subaddierouteDll_findOpenRouteDirection(Actor *, void *, f32, f32, f32, s32);
void _subaddierouteDll_updateIdealYaw(Actor *, void *, s32, f32, f32, f32);
f32 ml_moveTowards_f(f32, f32, f32);
s32 func_8010C9B0(f32 *, s32);
s32 actor_isWithinActiveRegion(Actor *);
u32 character_getActiveIndex(void);
s32 character_canReadInput(s32);
void _subaddiefx_updateParticles(Actor *, s32, void *);
void _subaddiefx_stopSound(Actor *, void *);
s32 timer_reachedZero(f32 *);
void actor_getCenterPosition(Actor *, f32 *);
s32 actor_shouldDropReward(Actor *);
void _chbaddiesetup_addCallbackWithFiveArgs(s32, s32, s32, s32, s32, s32);
extern void _spawnQueue_bundleWithYaw_f32();
Actor *_subaddiefind_findActorByPropId(s32, s32 *);
Actor *_subaddiefind_findNextActorByPropId(s32, s32 *);
s32 _subaddieDll_updateSurfaceRegion(Actor *);
void event_getVector(f32 *);
void ml_getdiff_vec3f(f32[3], f32[3], f32[3]);
void ml_vec3f_set_length(f32 *, f32);
void _subaddieDll_entrypoint_4(Actor *, u32);
void _subaddierouteDll_cacheRouteNodes(Actor *);
void event_setPointerArg(void *);
s32 _subaddieaudioquick_playAtAnimTimes();
void func_80102424(Actor*, s32);
s32 actor_setStorageState(Actor*, s32);
s32 actor_disableCollision(Actor*);
void _subaddiefade_startFadeOut(Actor*);
f32 rand_fBounded(f32, f32);
s32 rand_percentChance(f32);
void _subaddieaudioquick_playAtAnimTime(Actor *, f32 *, u32 *, f32);

void chnutsnbolts_setState(Actor *arg0, s32 arg1);
s32 chnutsnbolts_isReadyToAct(Actor *this, s32 arg1, s32 arg2);
void chnutsnbolts_updateStateSounds(Actor *this);
void chnutsnbolts_playSound(Actor *arg0);
void chnutsnbolts_playAnimationSounds(Actor *this);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chnutsnbolts_Anim;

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
} Struct_chnutsnbolts_ActorData;

void chnutsnbolts_update(Actor *actor);
void func_80105834();
void func_80101870(Actor *, GraphicsBuffers *);
void chnutsnbolts_stopSound(Actor *arg0);
void func_80108ED0();
void chnutsnbolts_startRouteState(Actor *actor);
void func_80107C2C();
s32 chnutsnbolts_handleEvent(Actor *actor, s32 arg1, s32 arg2);

u32 D_80800CC0_chnutsnbolts[4] = { 0x0013045A, 0x000D0140, 0x01590016, 0x36B00000 };

Struct_chnutsnbolts_Anim D_80800CD0_chnutsnbolts[12] = {
    { 0.0f, 0, 0 },
    { 1.6f, 0x2E3, 76 },
    { 1.6f, 0x2E3, 76 },
    { 1.6f, 0x2E3, 2 },
    { 0.66f, 0x2E4, 1 },
    { 0.66f, 0x2E4, 1 },
    { 2.0f, 0x2E3, 146 },
    { 1.12f, 0x2E5, 1 },
    { 1.12f, 0x2E5, 1 },
    { 0.0f, 0, 0 },
    { 0.66f, 0x2E4, 0x401 },
    { 1.6f, 0x2E3, 76 },
};

Struct_chnutsnbolts_Anim D_80800D30_chnutsnbolts[12] = {
    { 0.0f, 0, 0 },
    { 1.6f, 0x2E9, 76 },
    { 1.6f, 0x2E9, 76 },
    { 1.6f, 0x2E9, 2 },
    { 0.66f, 0x2EA, 1 },
    { 0.66f, 0x2EA, 1 },
    { 2.0f, 0x2E9, 146 },
    { 1.12f, 0x2EB, 1 },
    { 1.37f, 0x2EB, 1 },
    { 0.0f, 0, 0 },
    { 0.66f, 0x2EA, 0x401 },
    { 1.6f, 0x2E9, 76 },
};

Struct_chnutsnbolts_Anim D_80800D90_chnutsnbolts[12] = {
    { 0.0f, 0, 0 },
    { 1.6f, 0x2E6, 76 },
    { 1.6f, 0x2E6, 76 },
    { 1.6f, 0x2E6, 2 },
    { 0.66f, 0x2E7, 1 },
    { 0.66f, 0x2E7, 1 },
    { 2.0f, 0x2E6, 146 },
    { 1.12f, 0x2E8, 1 },
    { 1.12f, 0x2E8, 1 },
    { 0.0f, 0, 0 },
    { 0.66f, 0x2E7, 0x401 },
    { 1.6f, 0x2E6, 76 },
};

s32 D_80800DF0_chnutsnbolts[5] = { 0x00020000, 0x000A0000, 0x00080000, 0x00090000, 0x000B0000 };
s32 D_80800E04_chnutsnbolts[3] = { 0x00000001, 0x3FE66666, 0x00120000 };
s32 D_80800E10_chnutsnbolts[6] = { 0x00000003, 0x3FC00000, 0x00120000, 0x00000001, 0x40000000, 0x00120000 };

Struct_chnutsnbolts_ActorData D_80800E28_chnutsnbolts = {
    /*0x0*/ 0x19D,
    /*0x2*/ 0x43E,
    /*0x4*/ 0x7EA,
    /*0x6*/ 2,
    /*0x8*/ D_80800CD0_chnutsnbolts,
    /*0xC*/ chnutsnbolts_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x9C4,
    /*0x1A*/ 0,
    /*0x1C*/ 1.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x385,
    /*0x26*/ 0x261,
    /*0x28*/ chnutsnbolts_stopSound,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0x20,
    /*0x32*/ 0,
    /*0x34*/ chnutsnbolts_startRouteState,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8022,
    /*0x3E*/ 0x541D,
    /*0x40*/ chnutsnbolts_handleEvent,
    /*0x44*/ D_80800DF0_chnutsnbolts,
};

Struct_chnutsnbolts_ActorData D_80800E70_chnutsnbolts = {
    /*0x0*/ 0x19D,
    /*0x2*/ 0x43F,
    /*0x4*/ 0x7EB,
    /*0x6*/ 2,
    /*0x8*/ D_80800D30_chnutsnbolts,
    /*0xC*/ chnutsnbolts_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x9C4,
    /*0x1A*/ 0,
    /*0x1C*/ 0.8f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x385,
    /*0x26*/ 0x261,
    /*0x28*/ chnutsnbolts_stopSound,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0x20,
    /*0x32*/ 0,
    /*0x34*/ chnutsnbolts_startRouteState,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8022,
    /*0x3E*/ 0x541D,
    /*0x40*/ chnutsnbolts_handleEvent,
    /*0x44*/ D_80800DF0_chnutsnbolts,
};

Struct_chnutsnbolts_ActorData D_80800EB8_chnutsnbolts = {
    /*0x0*/ 0x19D,
    /*0x2*/ 0x440,
    /*0x4*/ 0x7EC,
    /*0x6*/ 2,
    /*0x8*/ D_80800D90_chnutsnbolts,
    /*0xC*/ chnutsnbolts_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x9C4,
    /*0x1A*/ 0,
    /*0x1C*/ 1.2f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x385,
    /*0x26*/ 0x261,
    /*0x28*/ chnutsnbolts_stopSound,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0x20,
    /*0x32*/ 0,
    /*0x34*/ chnutsnbolts_startRouteState,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8022,
    /*0x3E*/ 0x541D,
    /*0x40*/ chnutsnbolts_handleEvent,
    /*0x44*/ D_80800DF0_chnutsnbolts,
};

s32 D_80800F00_chnutsnbolts[5] = { 0x001305C1, 0x000D00B3, 0x00CC0001, 0x05DC1388, 0x00000000 };

f32 D_80800F14_chnutsnbolts[3][2] = {
    { 0.0f, 0.1f },
    { 0.5f, 1.0f },
    { 1.0f, 0.1f },
};

u32 D_80800F2C_chnutsnbolts[4] = { 0x001304B2, 0x000D00D9, 0x00F30016, 0x36B00000 };
u32 D_80800F3C_chnutsnbolts[3] = { 0x3F19999A, 0x3F666666, 0xBF800000 };
u32 D_80800F48_chnutsnbolts[4] = { 0x001304B2, 0x000D00C0, 0x00D90016, 0x36B00000 };
u32 D_80800F58_chnutsnbolts[4] = { 0x3E4CCCCD, 0x3F000000, 0xBF800000, 0x00000000 };

ActorData* chnutsnbolts_entrypoint_0()
{
    return &D_80800E28_chnutsnbolts;
}

ActorData* chnutsnbolts_entrypoint_1()
{
    return &D_80800E70_chnutsnbolts;
}

ActorData* chnutsnbolts_entrypoint_2()
{
    return &D_80800EB8_chnutsnbolts;
}

void chnutsnbolts_startRouteState(Actor *actor) {
    f32 *data = actor_getAdditionalMem(actor, 0);

    _subaddierouteDll_initSearchResult(actor, data + 2, actor->position);
    chnutsnbolts_setState(actor, 2);
    data[7] = 0.0f;
    actor->actorDataf[3] = 0.0f;
}

void chnutsnbolts_update(Actor *actor) {
    Struct_chnutsnbolts *mem = actor_getAdditionalMem(actor, 0);
    s32 timerDone;

    if (actor->unk7A_2) {
        return;
    }
    player_getCachedCoords(actor->actorDataf);
    if (!actor_hasStorageState(actor) || actor_isStorageStateFour(actor)) {
        player_pushAllOutOfActorSphere(actor);
    }
    timerDone = timer_reachedZero_dupe(&actor->unk58);
    switch (actor->unk70_10) {
        case 1: {
            s32 sp4C;
            f32 sp40[3];

            actor->actorDataf[5] -= time_getDelta() * 1000.0f;
            sp4C = actor_updateMovement(actor, 0x400027);
            if (!mapModel_isInsideBounds(actor->position)) {
                actor_mark_delete(actor);
                break;
            }
            if (sp4C & 0x20) {
                actor_getVectorA(sp40);
                ml_vec3f_reflect(&actor->actorDataf[4], &actor->actorDataf[4], sp40);
                actor->actorDataf[4] *= 0.8f;
                actor->actorDataf[5] *= 0.4f;
                actor->actorDataf[6] *= 0.8f;
                if (ml_vec2f_magnitude(&actor->actorDataf[4]) < 50.0f) {
                    actor_updateMovement(actor, 0x1000);
                    chnutsnbolts_setState(actor, 3);
                } else if (timerDone) {
                    _subaddieaudioquick_playSound(actor, actor->position, D_80800F00_chnutsnbolts);
                    actor->unk58 = 0.6f;
                }
            }
            break;
        }
        case 2:
            chnutsnbolts_isReadyToAct(actor, 0, 3);
            break;
        case 3:
            chnutsnbolts_updateStateSounds(actor);
            if (actor_isAnimStopped(actor)) {
                chnutsnbolts_setState(actor, 4);
            }
            break;
        case 4:
            if (actor->unk64_29) {
                f32 sp3C;

                sp3C = _subaddiejoy_updateStickMovement(actor, &actor->unk54, 3);
                actor->actorDataf[3] = mem->unk1C;
                func_80102BF8(actor, 0.2f, 8.0f, 500.0f);
                actor_moveWithScale(actor, 0x205025, func_800F3780(actor_getAnimTimer(actor), D_80800F14_chnutsnbolts, 3) * sp3C);
            } else {
                if (!mem->unk16) {
                    if (_subaddierouteDll_isUpdateFrame(actor)) {
                        actor->unk54 = func_80102D78(actor, actor->actorDataf);
                        _subaddierouteDll_findOpenRouteDirection(actor, mem->route, actor->rotation[1], actor->unk54, 200.0f, 0x5800);
                        mem->unk14 = mem->unkE;
                    }
                    _subaddierouteDll_updateIdealYaw(actor, mem->route, mem->unk14, 0.15f, 8.0f, 200.0f);
                } else {
                    actor->unk54 = func_80102D78(actor, actor->actorDataf);
                    func_80102BF8(actor, 0.15f, 8.0f, 200.0f);
                }
                actor->actorDataf[3] = ml_moveTowards_f(actor->actorDataf[3], mem->unk1C, time_getDelta() * 400.0f);
                actor_moveWithScale(actor, 0x305425, func_800F3780(actor_getAnimTimer(actor), D_80800F14_chnutsnbolts, 3));
                if (!mem->unk16) {
                    if (_subaddierouteDll_isUpdateFrame(actor) && rand_percentChance(0.2f) && (!func_8010C9B0(actor->position, 0x5DC) || !actor_isWithinActiveRegion(actor))) {
                        chnutsnbolts_setState(actor, 6);
                    }
                } else if (!character_canReadInput(character_getActiveIndex())) {
                    chnutsnbolts_setState(actor, 5);
                }
            }
            chnutsnbolts_playSound(actor);
            break;
        case 5:
            chnutsnbolts_playSound(actor);
            if (character_canReadInput(character_getActiveIndex()) && !chnutsnbolts_isReadyToAct(actor, 1, 4)) {
                chnutsnbolts_setState(actor, 6);
            }
            break;
        case 6:
            chnutsnbolts_playAnimationSounds(actor);
            if (actor_isAnimStopped(actor)) {
                chnutsnbolts_setState(actor, 2);
                actor->unk58 = rand_fBounded(1.5f, 2.0f);
            }
            break;
        case 7:
            if (!mem->unk16) {
                _subaddiefx_updateParticles(actor, 4, mem);
            }
            if (timer_reachedZero(&mem->unk18)) {
                _subaddiefx_stopSound(actor, mem);
                if (!chnutsnbolts_isReadyToAct(actor, 1, 4)) {
                    chnutsnbolts_setState(actor, 6);
                }
            }
            break;
        case 8:
            if (!mem->unk16) {
                _subaddiefx_updateParticles(actor, 4, mem);
            }
            break;
    }
}

s32 chnutsnbolts_handleEvent(Actor *actor, s32 arg1, s32 arg2) {
    Struct_chnutsnbolts *mem = actor_getAdditionalMem(actor, 0);

    switch (arg1) {
        case 0x3E:
            if (!actor->unk64_29 && actor->unk70_10 == 4) {
                chnutsnbolts_setState(actor, 5);
            }
            break;
        case 0x3F:
            if (actor->unk7A_2) {
                return 0;
            }
            if (actor->unk70_10 != 7) {
                chnutsnbolts_setState(actor, 7);
            }
            break;
        case 0x40: {
            f32 position[3];
            s32 iterator;
            s32 actorId;
            s32 isLast;
            Actor *other;

            actor_getCenterPosition(actor, position);
            if (!mem->unk16) {
                if (actor_shouldDropReward(actor)) {
                    _chbaddiesetup_addCallbackWithFiveArgs((s32)_spawnQueue_bundleWithYaw_f32, 3, *(s32 *)&position[0], *(s32 *)&position[1], *(s32 *)&position[2], *(s32 *)&actor->rotation[1]);
                }
            } else {
                isLast = TRUE;
                for (actorId = 0x43E; actorId < 0x441; actorId++) {
                    other = _subaddiefind_findActorByPropId(actorId, &iterator);
                    while (other != NULL) {
                        if (other != actor && (s32)other->unk70_10 < 8) {
                            isLast = FALSE;
                            goto found;
                        }
                        other = _subaddiefind_findNextActorByPropId(actorId, &iterator);
                    }
                }
            found:
                if (isLast) {
                    _chbaddiesetup_addCallbackWithFiveArgs((s32)_spawnQueue_bundleWithYaw_f32, 3, *(s32 *)&position[0], *(s32 *)&position[1], *(s32 *)&position[2], *(s32 *)&actor->rotation[1]);
                }
            }
            chnutsnbolts_setState(actor, 8);
            break;
        }
        case 2:
            if (!_subaddieDll_updateSurfaceRegion(actor) && !actor_setStorageState(actor, 1)) {
                chnutsnbolts_setState(actor, 10);
                _subaddiefade_startFadeOut(actor);
                actor->unk64_24 = actor->unk64_31 = (s32)(actor->unk70_16 = 0);
            }
            break;
        case 0x8E: {
            f32 position[3];
            f32 *velocity;

            event_getVector(position);
            velocity = &actor->actorDataf[4];
            ml_getdiff_vec3f(velocity, position, actor->position);
            ml_vec3f_set_length(velocity, rand_fBounded(1800.0f, 2000.0f));
            chnutsnbolts_setState(actor, 1);
            _subaddieDll_entrypoint_4(actor, 1);
            mem->unk16 = TRUE;
            actor->unk58 = 0.0f;
            break;
        }
        case 0x95:
            _subaddierouteDll_cacheRouteNodes(actor);
            break;
        case 0x38:
            if (actor->unk6C_9 == 0x440) {
                event_setPointerArg(D_80800E10_chnutsnbolts);
                return 2;
            }
            event_setPointerArg(D_80800E04_chnutsnbolts);
            return 1;
        default:
            return 0;
    }
    return 1;
}

void chnutsnbolts_stopSound(Actor *arg0) {
    _subaddiefx_stopSound(arg0, actor_getAdditionalMem(arg0, 0));
}

void chnutsnbolts_setState(Actor *arg0, s32 arg1) {
    Struct_chnutsnbolts_92C *mem = actor_getAdditionalMem(arg0, 0);

    func_80102424(arg0, arg1);
    switch (arg1) {
        case 1:
            arg0->unk64_24 = 0;
            break;
        case 2:
            arg0->unk64_24 = 1;
            break;
        case 4:
            mem->unk1C = rand_fBounded(700.0f, 800.0f);
            arg0->actorDataf[3] = 0.0f;
            break;
        case 7:
            mem->unk18 = rand_fBounded(3.0f, 4.0f);
            break;
        case 8:
            arg0->unk70_25 = arg0->unk70_4 = 0;
            arg0->unk64_24 = arg0->unk64_31 = (s32) (arg0->unk70_16 = 0);
            if (!actor_setStorageState(arg0, 2)) {
                actor_disableCollision(arg0);
                _subaddiefade_startFadeOut(arg0);
            }
            break;
    }
}

s32 chnutsnbolts_isReadyToAct(Actor *this, s32 arg1, s32 arg2) {
    Struct_chnutsnbolts_A88 *mem = actor_getAdditionalMem(this, 0);

    if (this->unk64_29) {
        chnutsnbolts_setState(this, arg2);
        return 1;
    }
    if (0.0f < this->unk58) {
        return 0;
    }
    if (mem->unk16) {
        chnutsnbolts_setState(this, arg2);
        return 1;
    }
    if ((arg1 != 0) || (_subaddierouteDll_isUpdateFrame(this) && rand_percentChance(0.2f))) {
        if (func_8010C9B0(this->position, 0x5DC) && actor_isWithinActiveRegion(this)) {
            chnutsnbolts_setState(this, arg2);
            return 1;
        }
    }
    return 0;
}

void chnutsnbolts_updateStateSounds(Actor *this) {
    _subaddieaudioquick_playAtAnimTimes(this, this->position, D_80800CC0_chnutsnbolts, D_80800F3C_chnutsnbolts);
    _subaddieaudioquick_playAtAnimTime(this, this->position, D_80800F2C_chnutsnbolts, 0.2f);
}

void chnutsnbolts_playSound(Actor *arg0) {
    _subaddieaudioquick_playAtAnimTime(arg0, arg0->position, D_80800CC0_chnutsnbolts, 0.65f);
}

void chnutsnbolts_playAnimationSounds(Actor *this) {
    _subaddieaudioquick_playAtAnimTime(this, this->position, D_80800F48_chnutsnbolts, 0.7f);
    _subaddieaudioquick_playAtAnimTimes(this, this->position, D_80800CC0_chnutsnbolts, D_80800F58_chnutsnbolts);
}
