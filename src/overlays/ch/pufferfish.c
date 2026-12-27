#include "common.h"

typedef struct {
    u8 pad0[0x34];
    f32 unk34;
    f32 unk38;
} Struct_ch_pufferfish_arg0;

typedef struct {
    u8 pad0[0x18];
    f32 unk18;
    u8 pad1C[4];
    f32 unk20;
    f32 unk24;
    f32 unk28;
} Struct_chpufferfish_E20;

typedef struct {
    f32 position[3];
    u8 padC[2];
    s16 radius;
} Struct_chpufferfish_800CC63C;

s32 _subaddieDll_updateActorSurface();
void actor_mark_delete();
s32 actor_disableCollision();
void player_pushAllOutOfActorSphere(Actor *);
s32 actor_updateMovementUnlessHit(Actor *, s32, s32);
s32 actor_isWithinActiveRegion(Actor *);
s32 activePlayer_getActionForTarget(ActorMarker *);
f32 actor_getAnimTimer(Actor *);
f32 rand_f(void);
s32 timer_reachedZero_dupe(f32 *);
s32 _subaddiejoy_getButtonFrames(Actor *, s32);
s32 func_8010C9B0(f32 *, s32);
s32 actor_isAnimAt(Actor *, f32);
f32 ml_mapNormal_f(f32, f32, f32);
s32 actor_isAnimStopped(Actor *);
void _subaddieaudioloop_freeActorSource(Actor *);
s32 _subaddieaudioloop_update(Actor *, f32 *, u32, s32 *);
void _subaddieaudioloop_setPitch(Actor *, f32);
void actor_setIdealPitch(Actor *, f32);
void player_getAnglesFromActor(Actor *, f32 *);
s32 _subaddieDll_isPositionWithinBounds(Actor *, s32, s32);
void _subaddieaudioquick_playSound(Actor *, f32[3], s32 *);
s32 particleEmitter_spawnFromCommands(f32[3], f32[3], f32, s32, s32 *);
void actor_setAnimDuration(Actor *, f32);
s32 actor_setStorageState(Actor *, s32);
void *func_800CC63C(s32, s32);
f32 func_80102D78(Actor *, f32 *);
void actor_setIdealYaw(Actor *, f32);
void actor_setAnimTimer(Actor *, f32);
void func_80102424(Actor *, s32);
s32 _subaddieskeleton_tryGetReferencePosition(ActorMarker*, s32, f32[3]);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
s32 _fxairbub_spawnBubbles(f32[3], f32, f32, f32);
void particleEmitter_setSphericalVelocityRange(s32, s16, s16, s16, s16, s16, s16);
void particleEmitter_emitN(s32, s32);
f32 rand_fBounded(f32, f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
f32 ml_moveTowards_f(f32, f32, f32);
f32 ml_normalizeAngle_f(f32);
f32 ml_balancedNormalizeAngle_diff_f(f32, f32);
f32 _subaddiejoy_updateStickYaw(void);
void player_getCachedCoords(f32 *);
f32 ml_getPitchBetween(f32 *, f32 *);
f32 ml_easeAngle(f32, f32, f32, f32, f32);
void actor_turnToIdealYawWithEase(Actor *, f32, f32, f32);
void actor_turnToIdealPitchWithEase(Actor *, f32, f32, f32);

void chpufferfish_setState(Actor *actor, s32 arg1);
void chpufferfish_updateAnimationState(Actor *actor);
void chpufferfish_setAnimationState(Actor *this, s32 arg1);
void chpufferfish_spawnBubbles(Actor *arg0, s32 arg1);
void chpufferfish_updateMovement(Actor *actor, s32 arg1, f32 arg2, f32 arg3);
void chpufferfish_updatePuff(Struct_chpufferfish_E20 *arg0);
void chpufferfish_chasePlayer(Actor *actor);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chpufferfish_Anim;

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
} Struct_chpufferfish_ActorData;

void chpufferfish_update(Actor *actor);
void func_80105834();
void func_80101870(Actor *, GraphicsBuffers *);
void func_80108ED0();
void chpufferfish_init(Struct_ch_pufferfish_arg0 *arg0);
void func_80107C2C();
s32 chpufferfish_eventHandler(Actor *actor, s32 arg1, s32 arg2);

s32 D_80801160_chpufferfish[5] = { 0x00010000, 0x00010000, 0x00010000, 0x00010000, 0x00010000 };

Struct_chpufferfish_Anim D_80801174_chpufferfish[5] = {
    { 0.0f, 0, 0 },
    { 1.0f, 0x1C8, 73 },
    { 1.4f, 0x1C9, 10 },
    { 0.75f, 0x1CA, 73 },
    { 1.4f, 0x1C9, 18 },
};

s32 D_8080119C_chpufferfish[13] = {
    0x001D09DD, 0x002B0200, 0x04000022, 0x01800200, 0x04800600, 0x00150000, 0x00260019, 0x00000007,
    0x002D0032, 0x00640020, 0xDEDEDEDE, 0x000E0096, 0x00960000,
};

s32 D_808011D0_chpufferfish[13] = {
    0x001D06E7, 0x00140016, 0x1404002D, 0x01C20226, 0x001B0000, 0x00000022, 0x01000100, 0x00800099,
    0x001E0014, 0x0014000E, 0x00960096, 0x00150000, 0x00FD0000,
};

s32 D_80801204_chpufferfish[13] = {
    0x001D06F0, 0x00140016, 0x1404002D, 0x01C20226, 0x001B0000, 0x00000022, 0x00CC0099, 0x0066004C,
    0x001E0014, 0x0014000E, 0x00960096, 0x00150000, 0x00FD0000,
};

s32 D_80801238_chpufferfish[20] = {
    0x001D09D9, 0x00161004, 0x001B0096, 0x00960015, 0x000000CC, 0x002B0200, 0x0300002C, 0x00000000,
    0x00000000, 0x00640000, 0x0020FFFF, 0xFEFF0022, 0x000C0017, 0x000C0017, 0x000E0064, 0x00C8002F,
    0x00400040, 0x00000000, 0x0A000000, 0x00330000,
};

s32 D_80801288_chpufferfish[4] = { 0x001304FB, 0x000A00CC, 0x00167530, 0x001B0000 };
s32 D_80801298_chpufferfish[4] = { 0x001305B1, 0x001B0001, 0x03E80BB8, 0x00000000 };

Struct_chpufferfish_ActorData D_808012A8_chpufferfish = {
    /*0x0*/ 0x130,
    /*0x2*/ 0x29A,
    /*0x4*/ 0x6E6,
    /*0x6*/ 1,
    /*0x8*/ D_80801174_chpufferfish,
    /*0xC*/ chpufferfish_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x1770,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x20,
    /*0x26*/ 0x161,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chpufferfish_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8040,
    /*0x3E*/ 0x540D,
    /*0x40*/ chpufferfish_eventHandler,
    /*0x44*/ D_80801160_chpufferfish,
};

void chpufferfish_init(Struct_ch_pufferfish_arg0 *arg0) {
    if (_subaddieDll_updateActorSurface() == 0) {
        actor_mark_delete(arg0);
        return;
    }
    arg0->unk34 = (f32) arg0->unk38;
}

void chpufferfish_update(Actor *actor) {
    chpufferfish_updateAnimationState(actor);
    player_pushAllOutOfActorSphere(actor);
    switch (actor->unk79_4) {
        case 0:
            if (actor->unk64_29) {
                chpufferfish_chasePlayer(actor);
                break;
            }
            chpufferfish_updateMovement(actor, 1, 300.0f, 300.0f);
            chpufferfish_updatePuff(actor);
            if (actor_updateMovementUnlessHit(actor, 0x26, 0x10)) {
                actor->unk54 += 10.0f;
            }
            if (actor_isWithinActiveRegion(actor) && actor->unk58 == 0.0f) {
                if (activePlayer_getActionForTarget(actor->marker) == 0x14) {
                    chpufferfish_setState(actor, 2);
                } else {
                    chpufferfish_setState(actor, 1);
                }
            }
            break;
        case 1:
            chpufferfish_updateMovement(actor, 2, 600.0f, 600.0f);
            chpufferfish_updatePuff(actor);
            if (actor_updateMovementUnlessHit(actor, 0x26, 0x10)) {
                actor->unk54 += 10.0f;
            }
            if (!actor_isWithinActiveRegion(actor)) {
                chpufferfish_setState(actor, 0);
            }
            break;
        case 2:
            chpufferfish_updateMovement(actor, 4, 450.0f, 550.0f);
            chpufferfish_updatePuff(actor);
            if (actor_updateMovementUnlessHit(actor, 0x26, 0x10)) {
                actor->unk54 += 10.0f;
            }
            if ((!actor_isWithinActiveRegion(actor) || activePlayer_getActionForTarget(actor->marker) != 0x14) && actor->unk58 == 0.0f) {
                chpufferfish_setState(actor, 0);
            }
            break;
        case 3:
        case 4:
            break;
    }
}

void chpufferfish_setState(Actor *actor, s32 arg1) {
    switch (arg1) {
        case 0:
            actor->unk58 = 5.0f;
            break;
        case 1:
            break;
        case 3:
            chpufferfish_setAnimationState(actor, 2);
            actor_setAnimDuration(actor, 0.5f);
            actor_disableCollision(actor);
            break;
        case 4:
            _subaddieaudioquick_playSound(actor, actor->position, D_80801288_chpufferfish);
            particleEmitter_spawnFromCommands(actor->position, actor->position, actor->scale, 10, D_80801238_chpufferfish);
            particleEmitter_spawnFromCommands(actor->position, actor->position, actor->scale, 2, D_8080119C_chpufferfish);
            particleEmitter_spawnFromCommands(actor->position, actor->position, actor->scale, 16, D_808011D0_chpufferfish);
            particleEmitter_spawnFromCommands(actor->position, actor->position, actor->scale, 6, D_80801204_chpufferfish);
            if (!actor_setStorageState(actor, 3)) {
                actor_mark_delete(actor);
            }
            break;
    }
    actor->unk79_4 = arg1;
}

s32 chpufferfish_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x3E:
            actor_setIdealYaw(actor, func_80102D78(actor, func_800CC63C(actor->unk70_25 - 1, actor->unk70_4 - 1)));
            chpufferfish_setState(actor, 2);
            return 1;
        case 0x40:
            chpufferfish_setState(actor, 3);
            return 1;
        case 0x8F:
            switch (arg2) {
                case 1:
                case 4:
                    chpufferfish_setState(actor, 0);
                    chpufferfish_setAnimationState(actor, 1);
                    break;
                case 2:
                case 3:
                    break;
            }
            return 1;
        case 1:
            chpufferfish_setState(actor, 0);
            if ((s32) actor->unk70_10 != 1) {
                chpufferfish_setAnimationState(actor, 4);
            }
            actor->actorDataf[5] = 2.0f;
            return 1;
        case 2:
            chpufferfish_setState(actor, 0);
            actor_setStorageState(actor, 1);
            return 1;
    }
    return 0;
}

void chpufferfish_updateAnimationState(Actor *actor) {
    switch (actor->unk70_10) {
        case 1:
            if (actor_getAnimTimer(actor) > 0.1f && actor_getAnimTimer(actor) < 0.7f && rand_f() < 0.5f) {
                chpufferfish_spawnBubbles(actor, 1);
            }
            if (actor->unk64_29) {
                if (timer_reachedZero_dupe(&actor->actorDataf[5]) && _subaddiejoy_getButtonFrames(actor, 1)) {
                    chpufferfish_setAnimationState(actor, 2);
                }
            } else if (timer_reachedZero_dupe(&actor->unk58) && func_8010C9B0(actor->position, 500)) {
                chpufferfish_setAnimationState(actor, 2);
            }
            break;
        case 3:
            if (actor_getAnimTimer(actor) > 0.1f && actor_getAnimTimer(actor) < 0.7f && rand_f() < 0.5f) {
                chpufferfish_spawnBubbles(actor, 1);
            }
            if (actor->unk64_29) {
                if (_subaddiejoy_getButtonFrames(actor, 0)) {
                    chpufferfish_setAnimationState(actor, 4);
                }
            } else if (actor_isAnimAt(actor, 0.999f)) {
                chpufferfish_setAnimationState(actor, 4);
            }
            break;
        case 2: {
            f32 animTimer;

            animTimer = actor_getAnimTimer(actor);
            actor->scale = ml_mapNormal_f(animTimer, actor->actorDataf[7], actor->actorDataf[7] * 2.0f);
            if (actor_isAnimStopped(actor)) {
                _subaddieaudioloop_freeActorSource(actor);
                if (actor->unk79_4 == 3) {
                    chpufferfish_setState(actor, 4);
                } else {
                    chpufferfish_setAnimationState(actor, 3);
                }
            } else {
                _subaddieaudioloop_update(actor, actor->position, 1, D_80801298_chpufferfish);
                _subaddieaudioloop_setPitch(actor, ml_mapNormal_f(animTimer, 0.8f, 1.4f));
            }
            break;
        }
        case 4: {
            f32 animTimer;

            animTimer = actor_getAnimTimer(actor);
            actor->scale = ml_mapNormal_f(animTimer, actor->actorDataf[7], actor->actorDataf[7] * 2.0f);
            if (actor_isAnimAt(actor, 0.1f)) {
                _subaddieaudioloop_freeActorSource(actor);
                chpufferfish_setAnimationState(actor, 1);
            } else {
                _subaddieaudioloop_update(actor, actor->position, 1, D_80801298_chpufferfish);
                _subaddieaudioloop_setPitch(actor, ml_mapNormal_f(animTimer, 0.8f, 1.4f));
            }
            chpufferfish_spawnBubbles(actor, 1);
            break;
        }
    }
}

void chpufferfish_setAnimationState(Actor *this, s32 arg1) {
    s32 state;

    state = this->unk70_10;
    func_80102424(this, arg1);
    switch (arg1) {
        case 1:
            this->scale = this->actorDataf[7];
            break;
        case 2:
            if (state == 1) {
                actor_setAnimTimer(this, 0.0f);
            }
            break;
        case 3:
            this->scale = 2.0f * this->actorDataf[7];
            break;
        case 4:
            if (state == 3) {
                actor_setAnimTimer(this, 0.999f);
            }
            this->unk58 = 5.0f;
            this->actorDataf[5] = 2.0f;
            break;
    }
}

void chpufferfish_spawnBubbles(Actor *arg0, s32 arg1) {
    f32 sp44[3];
    s32 sp40;

    if (_subaddieskeleton_tryGetReferencePosition(arg0->marker, 4, sp44)) {
        ml_vec3f_assign_value(sp44, sp44[0] + rand_fBounded(-20.0f, 20.0f), sp44[1] + rand_fBounded(-20.0f, 20.0f), sp44[2] + rand_fBounded(-20.0f, 20.0f));
        sp40 = _fxairbub_spawnBubbles(sp44, 1.0f, sp44[1] + 1000.0f, arg0->scale);
        particleEmitter_setSphericalVelocityRange(sp40, arg0->rotation[0], arg0->rotation[1] - 35.0f, arg0->actorDataf[3] * 1.5f, arg0->rotation[0], arg0->rotation[1] + 35.0f, arg0->actorDataf[3] * 2.0f);
        particleEmitter_emitN(sp40, arg1);
    }
}

void chpufferfish_updateMovement(Actor *actor, s32 arg1, f32 arg2, f32 arg3) {
    f32 sp44[3];
    s32 sp40;
    Struct_chpufferfish_800CC63C *sp3C;

    sp3C = func_800CC63C(actor->unk70_25 - 1, actor->unk70_4 - 1);
    if (actor->position[1] >= sp3C->position[1] + sp3C->radius) {
        sp40 = TRUE;
        actor_setIdealPitch(actor, 355.0f);
    } else if (actor->position[1] <= sp3C->position[1] - sp3C->radius) {
        sp40 = TRUE;
        actor_setIdealPitch(actor, 5.0f);
    } else {
        sp40 = FALSE;
    }
    if (arg1 & 6) {
        player_getAnglesFromActor(actor, sp44);
        if (arg1 & 2) {
            actor_setIdealYaw(actor, sp44[1]);
        } else {
            actor_setIdealYaw(actor, ml_normalizeAngle_f(sp44[1] - 180.0f));
        }
        sp44[0] = ml_normalizeAngle_f(-sp44[0]);
        if (sp44[0] > 25.0f && sp44[0] < 180.0f) {
            sp44[0] = 25.0f;
        } else if (sp44[0] < 335.0f && sp44[0] > 180.0f) {
            sp44[0] = 335.0f;
        }
        actor_setIdealPitch(actor, sp44[0]);
    }
    if (timer_reachedZero_dupe(&actor->actorDataf[2])) {
        actor->actorDataf[2] = actor->actorDataf[4] = rand_fBounded(2.0f, 4.0f);
        actor->actorDataf[0] = rand_fBounded(arg2, arg3);
        if (!sp40) {
            actor_setIdealPitch(actor, rand_fBounded(-8.333333f, 8.333333f));
        }
        if (arg1 & 5) {
            actor_setIdealYaw(actor, rand_fBounded(-35.0f, 35.0f) + actor->rotation[1]);
        }
    }
    if (!_subaddieDll_isPositionWithinBounds(actor, actor->unk54, actor->scale * 3.0f * ((Struct_chpufferfish_E20 *)actor)->unk24)) {
        actor_setIdealYaw(actor, func_80102D78(actor, sp3C->position));
        actor->actorDataf[2] = actor->actorDataf[4] = rand_fBounded(2.0f, 4.0f);
    }
    actor->actorDataf[1] = ml_normalizeAngle_f(ml_map_f(ml_balancedNormalizeAngle_diff_f(actor->rotation[1], actor->unk54), -180.0f, 180.0f, -15.0f, 15.0f));
    actor_turnToIdealYawWithEase(actor, 0.05f, 0.05f, 4.0f);
    actor_turnToIdealPitchWithEase(actor, 0.05f, 0.01f, 0.5f);
    actor->rotation[2] = ml_easeAngle(actor->rotation[2], actor->actorDataf[1], 0.01f, 0.005f, 0.1f);
}

void chpufferfish_updatePuff(Struct_chpufferfish_E20 *arg0) {
    f32 t = ml_map_f(arg0->unk20, arg0->unk28, 0.0f, 0.0f, 1.0f);
    f32 target;

    if (t < 0.2f) {
        target = ml_map_f(t, 0.0f, 0.2f, 0.0f, arg0->unk18);
    } else if (t < 0.5f) {
        target = ml_map_f(t, 0.2f, 0.5f, arg0->unk18, arg0->unk18 * 0.75f);
    } else {
        target = ml_map_f(t, 0.5f, 1.0f, arg0->unk18 * 0.75f, 0.0f);
    }
    arg0->unk24 = ml_moveTowards_f(arg0->unk24, target, 4.0f);
}

void chpufferfish_chasePlayer(Actor *actor) {
    f32 sp3C[3];
    f32 speed;

    speed = _subaddiejoy_updateStickYaw() * 300.0f;
    player_getCachedCoords(sp3C);
    actor->unk50 = ml_getPitchBetween(actor->position, sp3C);
    if (actor->unk50 > 30.0f && actor->unk50 <= 180.0f) {
        actor->unk50 = 30.0f;
    } else if (actor->unk50 > 180.0f && actor->unk50 <= 330.0f) {
        actor->unk50 = 330.0f;
    }
    if (actor->actorDataf[3] <= speed) {
        actor->actorDataf[3] = speed;
    } else {
        actor->actorDataf[3] -= actor->actorDataf[3] * 0.02f;
        if (actor->actorDataf[3] < 30.0f) {
            actor->actorDataf[3] = 0.0f;
        }
    }
    actor->actorDataf[0] = actor->actorDataf[3];
    actor->actorDataf[1] = ml_normalizeAngle_f(ml_map_f(ml_balancedNormalizeAngle_diff_f(actor->rotation[1], actor->unk54), -180.0f, 180.0f, -15.0f, 15.0f));
    actor_turnToIdealYawWithEase(actor, 0.50f, 0.5f, 5.0f);
    actor_turnToIdealPitchWithEase(actor, 0.50f, 0.5f, 5.0f);
    actor->rotation[2] = ml_easeAngle(actor->rotation[2], actor->actorDataf[1], 0.01f, 0.005f, 0.1f);
    actor_updateMovementUnlessHit(actor, 0x200006, 0x20);
}

ActorData* chpufferfish_getActorData()
{
    return &D_808012A8_chpufferfish;
}
