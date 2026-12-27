#include "common.h"
#include "gameflags.h"
#include "maps.h"

typedef struct {
    f32 v[3];
} Struct_chcrusherboulder_100;

s16 _chmumbopad_getMagicEffectAsset(s32);
void _subaddieaudioloop_freeActorSource(Actor *);
u8 _subaddieaudioloop_freeSource(u8);
s32 _subaddieaudioloop_update(Actor *, f32 *, u32, u32 *);
u8 _subaddieaudioloop_setActive(u8, f32 *, s32, s32 *, s32);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
void _sumumbofx_init(Actor *, s32, s32, s16);
void _sumumbofx_free(Actor *, s32);
void _sumumbofx_initParticles(void *);
void _sumumbofx_resetParticles(void *, f32);
void _sumumbofx_completeParticleProgress(void *);
s32 _sumumbofx_updateParticleProgress(void *, f32);
void _sumumbofx_setLightPosition(void *, f32 *);
void _sumumbofx_createLight(void *, f32 *, f32 *, s32 *);
void _sumumbofx_updateFade(void *);
void _sumumbofx_startFadeIn(void *, f32);
void _sumumbofx_startFadeOut(void *, f32);
f32 _sumumbofx_getOpacity(void *);
void _sumumbofx_setParticleScale(void *, f32);
void _sumumbofx_setLightParameters(void *, s32, s32 *);
void *actor_getAdditionalMem(Actor *, u32);
s32 event_sendToActorsOfType(s32, s32, s32);
void flag_setValueFalse(s32);
void flag_setValueTrue(s32);
void particleEmitter_setAsset(s32, s32);
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
s32 particleEmitter_spawnFromCommands(f32 *, f32 *, f32, s32, s32 *);
s32 func_800DB9B0(void);
s32 func_800E1610(s32, f32, f32, f32 *);
void func_80101FDC(Actor *, u32);
void actor_setDrawListBit(Actor *, s32);
void ml_vec3f_add(f32 *, f32 *);
void ml_vec3f_copy(f32 *, f32 *);
void particleEmitter_emitN(s32, s32);
void rumble_play(s32, f32, f32, f32);
s32 _sumumbofx_getParticleAlpha(void *);
void modelRender_setEnvColorAndAlpha(s32, s32, s32, s32);
void ml_rotateOffsetByRotation(f32[3], f32[3], f32, f32, f32);
void _sumumbofx_drawParticles(void *, Gfx **);
void _sumumbofx_drawScreenTint(void *, Gfx **);
void func_80101870(Actor *, Gfx **);
void _sumumbofx_updatePitchYawParticles(void *, f32, s32, s32, f32[3], f32[3], f32[3]);
void actor_setPathSpeed(Actor *, f32);
void func_80105834(Actor *);
f32 rand_fBounded(f32, f32);
void _chglowbo_queueSpawn();
s32 flag_getAndSetValue(s32, s32);
s32 func_8001211C(void);
f32 rand_f(void);
f32 time_getDelta(void);
void _sudeflect_updateSphereCollisions(f32 *, f32, f32, s32);
s32 map_getCurrent(void);
s32 flag_getValue(s32 index);
void actor_mark_delete(Actor*);
void _capod_entrypoint_13(ActorMarker*, ActorMarker*, u32, u32); 
void _capod_entrypoint_14(void);
s32 _capod_entrypoint_15(void);
void _glcutDll_startCutscene(MapId, u32);
void _glcutDll_finishMapTransition();
s32 _glcutDll_isMapTransitioning();

void chcrusherboulder_updateEffect(void *arg0, f32 *arg1);
void chcrusherboulder_updateParticleProgress(Actor *arg0);
void chcrusherboulder_updateRotation(Actor *this);
void chcrusherboulder_updateState(Actor *arg0);
void chcrusherboulder_updateAnimation(Actor *actor);
void chcrusherboulder_setState(Actor *arg0, s32 state);
void chcrusherboulder_updateSound(Actor *arg0);
void chcrusherboulder_spawnDust(f32 *arg0, f32 arg1);
void chcrusherboulder_spawnParticles(void);
void chcrusherboulder_spawnRockParticles(f32 *arg0, f32 arg1);

void chcrusherboulder_update(Actor *actor);
void chcrusherboulder_draw(Actor *this, Gfx **gfx);
void chcrusherboulder_free(Actor *arg0);
void chcrusherboulder_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chcrusherboulder_eventHandler(Actor *actor, s32 event, s32 arg2);

s32 D_80801360_chcrusherboulder[5] = { 0x001304CC, 0x000A0100, 0x00167D00, 0x00010000, 0x13880000 };
s32 D_80801374_chcrusherboulder[5] = { 0x001304D1, 0x000A00E6, 0x00167D00, 0x00012710, 0x3A980000 };
Struct_chcrusherboulder_100 D_80801388_chcrusherboulder = { { 0.0f, 0.0f, 0.0f } };
Struct_chcrusherboulder_100 D_80801394_chcrusherboulder = { { 0.0f, 150.0f, 0.0f } };
s32 D_808013A0_chcrusherboulder[5] = { 0x001304AD, 0x000A00E6, 0x00165DC0, 0x000101F4, 0x13880000 };
s32 D_808013B4_chcrusherboulder[3] = { 0, 0, 0 };
f32 D_808013C0_chcrusherboulder[2] = { 500.0f, 1000.0f };
s32 D_808013C8_chcrusherboulder[3] = { 0, 255, 0 };
f32 D_808013D4_chcrusherboulder[3] = { -5000.0f, 950.0f, -6000.0f };
Struct_chcrusherboulder_100 D_808013E0_chcrusherboulder = { { -2350.0f, 325.0f, -325.0f } };
u32 D_808013EC_chcrusherboulder[4] = { 0x001304D2, 0x00167D00, 0x000101F4, 0x13880000 };

s32 D_808013FC_chcrusherboulder[16] = {
    0x0310001D, 0x0688000A, 0x0000FF9C, 0xFFCE0000, 0x00640032, 0x001BFC18, 0xF8300027, 0xFE98FE98,
    0x01680168, 0x00220280, 0x06000500, 0x03800015, 0x00000180, 0x00160004, 0x00070001, 0x00000000,
};

s32 D_8080143C_chcrusherboulder[5] = { 0x002EFFE7, 0x005A0190, 0x00190078, 0x0320031A, 0x00000000 };
s32 D_80801450_chcrusherboulder[5] = { 0x002EFFE7, 0x003C0190, 0x0019005A, 0x0320031A, 0x00000000 };
f32 D_80801464_chcrusherboulder[3] = { -5000.0f, 950.0f, -6000.0f };

s32 D_80801470_chcrusherboulder[19] = {
    0x001D0688, 0x000AFFCE, 0xFFCEFFCE, 0x00320032, 0x0032002E, 0xFFE7FFDD, 0x05DC0019, 0x002307D0,
    0x001BF830, 0xF0600027, 0xFE98FE98, 0x01680168, 0x00220280, 0x06000500, 0x03800015, 0x00000180,
    0x00160004, 0x00070001, 0x00000000,
};

s32 D_808014BC_chcrusherboulder[12] = {
    0x01100019, 0x00010006, 0x000A0096, 0xFED4FF9C, 0x00FA0064, 0x0064001B, 0x00320064, 0x00220180,
    0x02800080, 0x01800015, 0x00000180, 0xDC020000,
};

ActorData D_808014EC_chcrusherboulder = {
    /*0x0*/ 0x262,
    /*0x2*/ 0x17E,
    /*0x4*/ 0x687,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chcrusherboulder_update,
    /*0x10*/ chcrusherboulder_update,
    /*0x14*/ chcrusherboulder_draw,
    /*0x18*/ 0xFA0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2008,
    /*0x26*/ 0x4,
    /*0x28*/ chcrusherboulder_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chcrusherboulder_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x2,
    /*0x40*/ chcrusherboulder_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chcrusherboulder_draw(Actor *this, Gfx **gfx) {
    f32 sp4C[3];
    f32 sp40[3];
    void *mem = actor_getAdditionalMem(this, 1);
    s32 a;

    sp40[0] = -*(f32 *)((u8 *)this + 0x44);
    sp40[1] = *(f32 *)((u8 *)this + 0x48);
    sp40[2] = *(f32 *)((u8 *)this + 0x4C);
    if (mem != NULL) {
        a = _sumumbofx_getParticleAlpha(mem);
        modelRender_setEnvColorAndAlpha(a, 0xFF, a, 0xFF);
    }
    ml_vec3f_copy(sp4C, this->position);
    ml_rotateOffsetByRotation(this->position, sp40, 0.0f, 150.0f, 0.0f);
    ml_vec3f_add(this->position, sp4C);
    this->position[1] -= 150.0f;
    if (mem != NULL) {
        _sumumbofx_drawScreenTint(mem, gfx);
    }
    func_80101870(this, gfx);
    ml_vec3f_copy(this->position, sp4C);
    if (mem != NULL) {
        _sumumbofx_drawParticles(mem, gfx);
    }
}

void chcrusherboulder_updateEffect(void *arg0, f32 *arg1) {
    Struct_chcrusherboulder_100 sp3C;
    Struct_chcrusherboulder_100 sp30;

    sp3C = D_80801388_chcrusherboulder;
    sp30 = D_80801394_chcrusherboulder;
    _sumumbofx_updatePitchYawParticles(arg0, 225.0f, 0, 0x19, arg1, sp30.v, sp3C.v);
    _sumumbofx_updateFade(arg0);
    arg1[1] += 300.0f;
    _sumumbofx_setLightPosition(arg0, arg1);
    arg1[1] -= 300.0f;
}

void chcrusherboulder_updateParticleProgress(Actor *arg0) {
    void *mem;

    mem = actor_getAdditionalMem(arg0, 1);
    _sumumbofx_updateParticleProgress(mem, 3.0f);
    chcrusherboulder_updateEffect(mem, arg0->position);
}

void chcrusherboulder_updateRotation(Actor *this) {
    f32 rotation[3];
    s32 i;

    if (this->unk58 < 20.0f) {
        ml_vec3f_copy(rotation, this->rotation);
        actor_setPathSpeed(this, 80.0f);
        func_80105834(this);
        ml_vec3f_copy(this->rotation, rotation);
    }
    for (i = 0; i < 3; i++) {
        this->rotation[i] += rand_fBounded(-0.25f, 0.25f);
        this->rotation[i] = (this->rotation[i] < -10.0f) ? -10.0f : ((10.0f < this->rotation[i]) ? 10.0f : this->rotation[i]);
    }
}

void chcrusherboulder_updateState(Actor *arg0) {
    void *mem;
    u8 sound;

    mem = actor_getAdditionalMem(arg0, 1);
    switch (arg0->unk70_10) {
        case 2:
            chcrusherboulder_updateEffect(mem, arg0->position);
            if (arg0->position[1] > 5.0f) {
                arg0->position[1] -= 210.0f * time_getDelta();
            } else {
                arg0->unk64_20 = FALSE;
                arg0->unk58 = 0.0f;
                chcrusherboulder_setState(arg0, 3);
            }
            break;
        case 3:
            chcrusherboulder_updateEffect(mem, arg0->position);
            arg0->position[1] = 15.0f;
            arg0->actorDataf[7] = 0.0f;
            if (flag_getValue(FLAG_4FB_UNK)) {
                chcrusherboulder_setState(arg0, 5);
            } else {
                chcrusherboulder_setState(arg0, 4);
            }
            flag_setValueTrue(FLAG_4FD_UNK);
            flag_setValueTrue(FLAG3_9DF_UNK);
            break;
        case 4:
            chcrusherboulder_updateEffect(mem, arg0->position);
            if (_sumumbofx_getOpacity(mem) <= 0.02f) {
                _sumumbofx_free(arg0, 1);
                actor_setDrawListBit(arg0, 0);
                chcrusherboulder_setState(arg0, 6);
            }
            break;
        case 6:
            if (flag_getValue(FLAG_4FB_UNK)) {
                _capod_entrypoint_13(arg0->marker, NULL, 4, 0x4030);
                chcrusherboulder_setState(arg0, 7);
            }
            break;
        case 5:
            chcrusherboulder_updateEffect(mem, arg0->position);
            if (_sumumbofx_getOpacity(mem) <= 0.02f) {
                _sumumbofx_free(arg0, 1);
                actor_setDrawListBit(arg0, 0);
                chcrusherboulder_setState(arg0, 7);
            }
        case 7:
            if (arg0->position[0] < -2850.0f) {
                chcrusherboulder_setState(arg0, 0xC);
            }
            if (arg0->position[0] < -1900.0f) {
                if (arg0->position[0] > -2350.0f) {
                    if (arg0->actorDataf[7] < 500.0f) {
                        arg0->actorDataf[7] += 2.0f;
                    }
                } else if (arg0->actorDataf[7] > 0.0f) {
                    arg0->actorDataf[7] -= 2.0f;
                }
                if (arg0->position[2] > -325.0f && rand_f() < 0.4f) {
                    arg0->position[2] -= rand_fBounded(4.0f, 8.0f);
                    arg0->rotation[2] = -rand_fBounded(2.0f, 8.0f);
                }
                if (arg0->position[2] < -375.0f && rand_f() < 0.4f) {
                    arg0->position[2] += rand_fBounded(4.0f, 8.0f);
                    arg0->rotation[2] = rand_fBounded(2.0f, 8.0f);
                }
                if (arg0->unk74_30) {
                    arg0->position[0] -= 144.0f * time_getDelta() * rand_fBounded(0.2f, 0.3f);
                    sound = _subaddieaudioloop_setActive(*(u8 *)&arg0->actorData[3], arg0->position, 1, D_808013A0_chcrusherboulder, arg0->unk70_0);
                    arg0->actorDataf[3] = *(f32 *)&sound;
                    if (rand_f() < 0.2f) {
                        arg0->unk74_30 = FALSE;
                    }
                } else {
                    arg0->position[0] -= 144.0f * time_getDelta() * rand_fBounded(0.9f, 1.0f);
                    if (rand_f() < 0.2f) {
                        arg0->unk74_30 = TRUE;
                    }
                }
                chcrusherboulder_updateSound(arg0);
                if (!arg0->unk64_20) {
                    rumble_play(0, 1.0f, 1.0f, 6.5f);
                    arg0->unk64_20 = TRUE;
                }
            } else {
                arg0->position[0] -= 144.0f * time_getDelta();
            }
            break;
        case 1:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
            break;
    }
}

void chcrusherboulder_updateAnimation(Actor *actor) {
    switch (actor->unk70_10) {
        case 1:
            if (flag_getAndSetValue(FLAG3_9DE_UNK, 0)) {
                chcrusherboulder_setState(actor, 8);
            }
            break;
        case 8:
            chcrusherboulder_updateRotation(actor);
            chcrusherboulder_updateParticleProgress(actor);
            if (actor->unk58 > 0.0f) {
                actor->unk58 -= time_getDelta();
            } else if (!actor->unk64_19) {
                _chglowbo_queueSpawn();
                actor->unk64_19 = 1;
            }
            break;
        case 11:
            actor->unk58 -= time_getDelta();
            if ((actor->unk58 > 0.0f) && !(func_8001211C() & 2) && (rand_f() < 0.3f)) {
                chcrusherboulder_spawnParticles();
            }
            break;
    }
}

void chcrusherboulder_update(Actor *actor) {
    _sudeflect_updateSphereCollisions(actor->position, 150.0f, 240.0f, 10);
    if (actor->unk74_29) {
        chcrusherboulder_updateState(actor);
    } else {
        chcrusherboulder_updateAnimation(actor);
    }
}

void chcrusherboulder_setState(Actor *arg0, s32 state) {
    void *mem;
    f32 sp40[3];
    u8 sound;

    mem = actor_getAdditionalMem(arg0, 1);
    func_80101FDC(arg0, state);
    switch (state) {
        case 2:
            arg0->position[1] = 750.0f;
            _sumumbofx_init(arg0, 1, 0x19, _chmumbopad_getMagicEffectAsset(1));
            mem = actor_getAdditionalMem(arg0, 1);
            _sumumbofx_initParticles(mem);
            _sumumbofx_completeParticleProgress(mem);
            _sumumbofx_startFadeIn(mem, 0.1f);
            _sumumbofx_setLightParameters(mem, 0x80, D_808013B4_chcrusherboulder);
            actor_setDrawListBit(arg0, 2);
            _sumumbofx_resetParticles(mem, 250.0f);
            sp40[0] = arg0->position[0];
            sp40[1] = arg0->position[1] + 300.0f;
            sp40[2] = arg0->position[2];
            _sumumbofx_createLight(mem, sp40, D_808013C0_chcrusherboulder, D_808013C8_chcrusherboulder);
            break;
        case 4:
        case 5:
            _sumumbofx_startFadeOut(mem, 0.5f);
            break;
        case 3:
            _subaddieaudioquick_playSound(arg0, arg0->position, D_80801360_chcrusherboulder);
            func_800E1610(0, 10.0f, 0.8f, arg0->position);
            break;
        case 6:
            arg0->position[1] = 15.0f;
            break;
        case 7:
            flag_setValueTrue(FLAG_4FF_UNK);
            flag_setValueTrue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG);
            arg0->unk74_30 = FALSE;
            break;
        case 12:
            _subaddieaudioloop_freeActorSource(arg0);
            sound = _subaddieaudioloop_freeSource(*(u8 *)&arg0->actorData[3]);
            arg0->actorDataf[3] = *(f32 *)&sound;
            break;
        case 8: {
            void *fx;
            f32 sp2C[3];

            _sumumbofx_init(arg0, 1, 0x2D, _chmumbopad_getMagicEffectAsset(1));
            fx = actor_getAdditionalMem(arg0, 1);
            _sumumbofx_initParticles(fx);
            _sumumbofx_setParticleScale(fx, 0.65f);
            _sumumbofx_startFadeIn(fx, 3.0f);
            _sumumbofx_setLightParameters(fx, 0x80, D_808013B4_chcrusherboulder);
            actor_setDrawListBit(arg0, 2);
            sp2C[0] = arg0->position[0];
            sp2C[1] = arg0->position[1] + 300.0f;
            sp2C[2] = arg0->position[2];
            _sumumbofx_createLight(fx, sp2C, D_808013C0_chcrusherboulder, D_808013C8_chcrusherboulder);
            chcrusherboulder_updateRotation(arg0);
            _capod_entrypoint_13(arg0->marker, NULL, 6, 0x4810);
            arg0->unk58 = 22.5f;
            break;
        }
        case 11:
            _capod_entrypoint_13(arg0->marker, NULL, 8, 0x2830);
            arg0->unk64_16 = FALSE;
            arg0->unk58 = 3.0f;
            chcrusherboulder_spawnParticles();
            event_sendToActorsOfType(0x180, 0xA, 0);
            _subaddieaudioquick_playSound(arg0, D_808013D4_chcrusherboulder, D_80801374_chcrusherboulder);
            break;
        case 9:
        case 10:
            break;
    }
}

void chcrusherboulder_init(Actor *actor) {
    actor->scale = 0.7f;
    if (map_getCurrent() == 0xCB) {
        actor->unk74_29 = TRUE;
    } else {
        actor->unk74_29 = FALSE;
    }
    if (actor->unk74_29) {
        if (flag_getValue(FLAG_4FF_UNK) || !flag_getValue(FLAG_4FC_UNK)) {
            actor_mark_delete(actor);
        } else if (flag_getValue(FLAG_4FC_UNK)) {
            if (flag_getValue(FLAG_4FD_UNK)) {
                chcrusherboulder_setState(actor, 6);
            } else {
                if (flag_getValue(FLAG_4FB_UNK)) {
                    _capod_entrypoint_13(actor->marker, NULL, 2, 0x2820);
                } else {
                    _capod_entrypoint_13(actor->marker, NULL, 0, 0x2820);
                }
                chcrusherboulder_setState(actor, 2);
            }
        }
    } else if (flag_getValue(FLAG_4FF_UNK)) {
        if (!flag_getAndSetValue(FLAG_500_UNK, 1)) {
            chcrusherboulder_setState(actor, 0xB);
        } else {
            actor_mark_delete(actor);
        }
    } else if (flag_getValue(FLAG_4FC_UNK)) {
        actor_mark_delete(actor);
    } else if (flag_getValue(FLAG_4FD_UNK)) {
        actor_mark_delete(actor);
    }
}

void chcrusherboulder_free(Actor *arg0) {
    u8 sound;

    if (actor_getAdditionalMem(arg0, 1)) {
        _sumumbofx_free(arg0, 1);
    }
    _subaddieaudioloop_freeActorSource(arg0);
    sound = _subaddieaudioloop_freeSource(*(u8 *)&arg0->actorData[3]);
    arg0->actorDataf[3] = *(f32 *)&sound;
    flag_setValueFalse(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG);
}

void chcrusherboulder_updateSound(Actor *arg0) {
    Struct_chcrusherboulder_100 position = D_808013E0_chcrusherboulder;

    if (!(func_8001211C() & 3)) {
        position.v[2] = arg0->actorDataf[7] + -325.0f;
        if (rand_f() < 0.6f) {
            chcrusherboulder_spawnDust(position.v, arg0->scale);
        }
        position.v[2] += 25.0f;
        rand_f();
        chcrusherboulder_spawnRockParticles(position.v, arg0->scale);
        position.v[2] = -325.0f - arg0->actorDataf[7];
        if (rand_f() < 0.6f) {
            chcrusherboulder_spawnDust(position.v, arg0->scale);
        }
        position.v[2] -= 25.0f;
        rand_f();
        chcrusherboulder_spawnRockParticles(position.v, arg0->scale);
    }
    _subaddieaudioloop_update(arg0, arg0->position, 1, D_808013EC_chcrusherboulder);
}

void chcrusherboulder_spawnDust(f32 *arg0, f32 arg1) {
    func_800BABB8(func_800BABB8(0, arg0, NULL, 1.0f, D_808013FC_chcrusherboulder), arg0, NULL, 1.0f, (arg0[2] < -325.0f) ? D_8080143C_chcrusherboulder : D_80801450_chcrusherboulder);
}

void chcrusherboulder_spawnParticles(void) {
    particleEmitter_spawnFromCommands(D_80801464_chcrusherboulder, NULL, 1.0f, 3, D_80801470_chcrusherboulder);
}

void chcrusherboulder_spawnRockParticles(f32 *arg0, f32 arg1) {
    s32 emitter;

    emitter = func_800BABB8(0, arg0, NULL, 1.0f, D_808014BC_chcrusherboulder);
    particleEmitter_setAsset(emitter, 0x9DD);
    particleEmitter_emitN(emitter, 1);
}

s32 chcrusherboulder_eventHandler(Actor *actor, s32 event, s32 arg2) {
    if (event == 0xB) {
        switch (arg2) {
            case 6:
                flag_setValueTrue(FLAG_4FC_UNK);
                _glcutDll_startCutscene(MAP_CB_MT_KICKBALL_3, 0x19);
                break;
            case 0:
                _glcutDll_finishMapTransition();
                return 3;
            case 4:
                _capod_entrypoint_15();
                _glcutDll_startCutscene(MAP_C7_GGM_GLITTER_GULCH_MINE, 0x19);
                return 4;
            case 2:
                _glcutDll_finishMapTransition();
                return 3;
            case 8:
                if (_glcutDll_isMapTransitioning()) {
                    _glcutDll_finishMapTransition();
                    return 3;
                }
                if (func_800DB9B0()) {
                    _glcutDll_finishMapTransition();
                }
                _capod_entrypoint_14();
                actor_mark_delete(actor);
                return 4;
        }
        return 3;
    }
    return 0;
}

ActorData* chcrusherboulder_getActorData()
{
    return &D_808014EC_chcrusherboulder;
}
