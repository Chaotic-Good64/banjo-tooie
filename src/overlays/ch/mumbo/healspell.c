#include "common.h"
#include "gameflags.h"

typedef struct {
    f32 unk0[3];
} Struct_chmumbohealspell_vec3;

void *actor_getAdditionalMem(Actor *, s32);
Actor *_subaddiefind_findActorByPropId(s32, s32);
f32 _sumumbofx_getSize(void *);
void _sumumbofx_init(Actor *, s32, s32, s16);
s16 _chmumbopad_getMagicEffectAsset(s32);
void _sumumbofx_setLightParameters(void *, s32, s32 *);
void _sumumbofx_setParticleScale(void *, f32);
void _sumumbofx_updateYawParticles(void *, f32, f32, s32, s32, f32 *, f32 *, f32 *);
void _sumumbofx_updatePitchYawParticles(void *, f32, s32, s32, f32 *, f32 *, f32 *);
s32 flag_getValue(s32);
void _sumumbofx_updateFade(void *);
s32 _sumumbofx_updateParticleProgress(void *, f32);
void actorMarker_mark_delete(ActorMarker *);
f32 actor_getModelRadius(Actor *);
void func_80103110(Actor *, u32);
void _sumumbofx_initParticles(void *);
void _sumumbofx_startFadeIn(void *, f32);
void _capod_entrypoint_13(ActorMarker *, ActorMarker *, u32, u32);
void actor_setDrawListBit(Actor*, s32);
void _sumumbofx_startParticlePulse(void *, f32);
void _chglowbo_queueSpawn();
void _sumumbofx_startParticleAnimation(void *, f32);
void _sumumbofx_startFadeOut(void *, f32);
void _glcutDll_startCutscene(s32, u32);
void _sumumbofx_free(Actor *, s32);
void _sumumbofx_resetParticles(void *, f32);
void _sumumbofx_completeParticleProgress(void *);
s32 event_sendToActorsOfType(s32, s32, s32);
void flag_setValueFalse(s32);
void flag_setValueTrue(s32);
void func_80102424(Actor *, s32);

void chmumbohealspell_setState(Actor *actor, s32 state);
void chmumbohealspell_updateEffect(Actor *actor);

void chmumbohealspell_update(Actor *actor);
void func_80105834(Actor *);
void chmumbohealspell_draw(s32 arg0, s32 arg1);
void *func_80108ED0();
void chmumbohealspell_init(s32 *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chmumbohealspell_eventHandler(Actor *this, s32 arg1, s32 arg2);

s32 D_808008D0_chmumbohealspell[3] = { 0, 0, 0 };
Struct_chmumbohealspell_vec3 D_808008DC_chmumbohealspell = { { 90.0f, 270.0f, 0.0f } };
Struct_chmumbohealspell_vec3 D_808008E8_chmumbohealspell = { { 0.0f, 0.0f, 0.0f } };
Struct_chmumbohealspell_vec3 D_808008F4_chmumbohealspell = { { 1000.0f, 500.0f, -1080.0f } };

ActorData D_80800900_chmumbohealspell = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x4D8,
    /*0x4*/ 0xFFFF,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chmumbohealspell_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chmumbohealspell_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 2.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x400,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chmumbohealspell_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x400,
    /*0x40*/ chmumbohealspell_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chmumbohealspell_init(s32 *arg0) {
    if ((flag_getValue(FLAG_15E_UNK) != 0) && (map_getCurrent() == 0x155)) {
        actorMarker_mark_delete(*arg0);
    } else if (flag_getValue(FLAG_189_UNK) == 0) {
        actorMarker_mark_delete(*arg0);
    }
    func_80103110(arg0, 0);
}

void chmumbohealspell_update(Actor *actor) {
    Actor *target;
    Actor *other;

    switch (actor->unk70_10) {
        case 1:
            break;
        case 2:
            if (flag_getValue(FLAG3_9DE_UNK)) {
                chmumbohealspell_setState(actor, 3);
            }
            break;
        case 3:
            chmumbohealspell_updateEffect(actor);
            _sumumbofx_updateFade(actor_getAdditionalMem(actor, 0));
            if (_sumumbofx_getSize(actor_getAdditionalMem(actor, 0)) <= 0.0f) {
                chmumbohealspell_setState(actor, 4);
            }
            break;
        case 4:
            chmumbohealspell_updateEffect(actor);
            _sumumbofx_updateFade(actor_getAdditionalMem(actor, 0));
            _sumumbofx_updateParticleProgress(actor_getAdditionalMem(actor, 0), 4.0f);
            if (_sumumbofx_getSize(actor_getAdditionalMem(actor, 0)) <= 0.0f) {
                chmumbohealspell_setState(actor, 5);
            }
            break;
        case 5:
            chmumbohealspell_updateEffect(actor);
            _sumumbofx_updateFade(actor_getAdditionalMem(actor, 0));
            if (_sumumbofx_getSize(actor_getAdditionalMem(actor, 0)) <= 0.0f) {
                chmumbohealspell_setState(actor, 6);
            }
            break;
        case 6:
            chmumbohealspell_updateEffect(actor);
            _sumumbofx_updateFade(actor_getAdditionalMem(actor, 0));
            if (_sumumbofx_getSize(actor_getAdditionalMem(actor, 0)) <= 0.0f) {
                chmumbohealspell_setState(actor, 8);
            }
            break;
        case 7:
            actorMarker_mark_delete(actor->marker);
            break;
        case 8:
            break;
        case 9:
            target = _subaddiefind_findActorByPropId(0x52D, 0);
            if (target != NULL) {
                _sumumbofx_updatePitchYawParticles(actor_getAdditionalMem(actor, 0), actor_getModelRadius(target), 0, 0x3C, target->position, NULL, NULL);
            }
            _sumumbofx_updateFade(actor_getAdditionalMem(actor, 0));
            if (_sumumbofx_getSize(actor_getAdditionalMem(actor, 0)) <= 0.0f) {
                chmumbohealspell_setState(actor, 0xA);
            }
            break;
        case 0xA:
            other = _subaddiefind_findActorByPropId(0x52D, 0);
            _sumumbofx_updatePitchYawParticles(actor_getAdditionalMem(actor, 0), actor_getModelRadius(other), 0, 0x3C, other->position, NULL, NULL);
            _sumumbofx_updateFade(actor_getAdditionalMem(actor, 0));
            if (_sumumbofx_getSize(actor_getAdditionalMem(actor, 0)) <= 0.0f) {
                chmumbohealspell_setState(actor, 0xB);
            }
            break;
        case 0xB:
            break;
    }
}

s32 chmumbohealspell_eventHandler(Actor *this, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x4B:
            chmumbohealspell_setState(this, 2);
            func_80103110(this, 1);
            return 1;
        case 0xB:
            if (arg2 == 0x10) {
                _capod_entrypoint_14(this);
                chmumbohealspell_setState(this, 7);
                return 4;
            }
            return 3;
        case 0x49:
            if (arg2 == 0x71) {
                chmumbohealspell_setState(this, 9);
                return 1;
            }
            return 0;
    }
    return 0;
}

void chmumbohealspell_setState(Actor *actor, s32 state) {
    s32 color[3];

    switch (state) {
        case 2:
            func_80103110(actor, 1);
            break;
        case 3:
            color[0] = 0;
            color[1] = 0;
            color[2] = 0;
            _sumumbofx_init(actor, 0, 0x3C, _chmumbopad_getMagicEffectAsset(0x10));
            _sumumbofx_initParticles(actor_getAdditionalMem(actor, 0));
            _sumumbofx_setLightParameters(actor_getAdditionalMem(actor, 0), 0x7D, color);
            _sumumbofx_setParticleScale(actor_getAdditionalMem(actor, 0), 0.65f);
            _sumumbofx_startFadeIn(actor_getAdditionalMem(actor, 0), 3.0f);
            _capod_entrypoint_13(actor->marker, actor->marker, 0x10, 0x800);
            actor_setDrawListBit(actor, 2);
            break;
        case 4:
            _sumumbofx_startParticlePulse(actor_getAdditionalMem(actor, 0), 4.0f);
            _chglowbo_queueSpawn();
            break;
        case 5:
            _sumumbofx_startParticleAnimation(actor_getAdditionalMem(actor, 0), 3.0f);
            break;
        case 6:
            _sumumbofx_startFadeOut(actor_getAdditionalMem(actor, 0), 3.0f);
            break;
        case 7:
            _glcutDll_startCutscene(0x121, 0x71);
            break;
        case 8:
            _sumumbofx_free(actor, 0);
            break;
        case 9:
            func_80103110(actor, 1);
            _sumumbofx_init(actor, 0, 0x3C, _chmumbopad_getMagicEffectAsset(0x10));
            _sumumbofx_initParticles(actor_getAdditionalMem(actor, 0));
            _sumumbofx_setLightParameters(actor_getAdditionalMem(actor, 0), 0x7D, D_808008D0_chmumbohealspell);
            _sumumbofx_setParticleScale(actor_getAdditionalMem(actor, 0), 0.65f);
            _sumumbofx_startParticleAnimation(actor_getAdditionalMem(actor, 0), 3.0f);
            _sumumbofx_resetParticles(actor_getAdditionalMem(actor, 0), 375.0f);
            _sumumbofx_completeParticleProgress(actor_getAdditionalMem(actor, 0));
            _capod_entrypoint_13(actor->marker, actor->marker, 0, 0x2900);
            break;
        case 0xA:
            _sumumbofx_startFadeOut(actor_getAdditionalMem(actor, 0), 3.0f);
            event_sendToActorsOfType(0x52D, 0x33, 0);
            break;
        case 0xB:
            _sumumbofx_free(actor, 0);
            flag_setValueFalse(FLAG3_9DE_UNK);
            flag_setValueTrue(FLAG3_9DF_UNK);
            flag_setValueTrue(FLAG_15E_UNK);
            break;
        case 1:
            break;
    }
    func_80102424(actor, state);
}

void chmumbohealspell_updateEffect(Actor *actor) {
    Struct_chmumbohealspell_vec3 sp44 = D_808008DC_chmumbohealspell;
    Struct_chmumbohealspell_vec3 sp38 = D_808008E8_chmumbohealspell;
    Struct_chmumbohealspell_vec3 sp2C = D_808008F4_chmumbohealspell;

    _sumumbofx_updateYawParticles(actor_getAdditionalMem(actor, 0), 1400.0f, 500.0f, 0, 0x3C, sp38.unk0, sp2C.unk0, sp44.unk0);
}

void chmumbohealspell_draw(s32 arg0, s32 arg1) {
    if (actor_getAdditionalMem(arg0, 0) != 0) {
        _sumumbofx_drawScreenTint(actor_getAdditionalMem(arg0, 0), arg1);
        _sumumbofx_drawParticles(actor_getAdditionalMem(arg0, 0), arg1);
    }
}

ActorData* chmumbohealspell_getActorData()
{
    return &D_80800900_chmumbohealspell;
}
