#include "common.h"
#include "gameflags.h"

typedef struct {
    s32 unk0[3];
} Struct_chsunlightspell_color;

s32 sky_getReferencePoint(s32, s32, f32 *);
void camera_getCoords(f32 *);
void _sumumbofx_updatePitchYawParticles(void *, f32, s32, s32, f32 *, f32 *, f32 *);
void _sumumbofx_updateFade(void *);
s32 flag_getValue(s32);
void *actor_getAdditionalMem(Actor *, u32);
s32 _sumumbofx_isSizeZero(void *);
s32 _sumumbofx_updateParticleProgress(void *, f32);
f32 _sumumbofx_getFadeProgress(void *);
f32 ml_mapEaseInOut_f(f32, f32, f32, f32, f32);
s32 _subaddieaudioloop_update(Actor *, f32 *, u32, u32 *);
void _subaddieaudioloop_setVolume(Actor *, s32);
void func_80103110(Actor *, u32);
s16 _chmumbopad_getMagicEffectAsset(s32);
void _sumumbofx_init(Actor *, s32, s32, s16);
void _sumumbofx_initParticles(void *);
void _sumumbofx_startFadeIn(void *, f32);
void _sumumbofx_setParticleScale(void *, f32);
void _sumumbofx_setLightParameters(void *, s32, s32 *);
void _capod_entrypoint_13(ActorMarker *, ActorMarker *, u32, u32);
void _sumumbofx_startParticlePulse(void *, f32);
void _sumumbofx_startParticleAnimation(void *, f32);
void _sumumbofx_startFadeOut(void *, f32);
void _sumumbofx_free(Actor *, s32);
void flag_setValueFalse(s32);
void flag_setValueTrue(s32);
s32 _subaddiedialog_show(ActorMarker *, u32, u32, f32 *, u32);
void _subaddieaudioloop_freeActorSource(Actor *);
void actor_mark_delete(Actor *);
void func_80102424(Actor *, s32);
void ml_getAnglesBetween(f32 *, f32 *, f32 *);
void ml_getOffsetFromRotation(f32 *, f32 *, f32);
void ml_vec3f_sum(f32 dst[3], f32 a[3], f32 b[3]);

void chsunlightspell_updateState(Actor *actor, s32 state);
void chsunlightspell_setPosition(Actor *actor);
void chsunlightspell_updateParticles(Actor *actor, f32 arg1);

void chsunlightspell_update(Actor *actor);
void func_80105834(Actor *);
void chsunlightspell_draw(Actor *actor, GraphicsBuffers *buffers);
void chsunlightspell_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chsunlightspell_eventHandler(Actor *actor, s32 event, s32 arg2);

s32 D_80800890_chsunlightspell[5] = { 0x00130673, 0x00200002, 0x000A0119, 0x00164E20, 0x00000000 };
Struct_chsunlightspell_color D_808008A4_chsunlightspell = { { 255, 255, 255 } };
f32 D_808008B0_chsunlightspell[3] = { -9000.0f, 8000.0f, -3100.0f };

ActorData D_808008BC_chsunlightspell = {
    /*0x0*/ 0x131,
    /*0x2*/ 0x297,
    /*0x4*/ 0x928,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chsunlightspell_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chsunlightspell_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2,
    /*0x26*/ 0x1000,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chsunlightspell_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x402,
    /*0x40*/ chsunlightspell_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chsunlightspell_init(Actor *actor) {
    if (flag_getValue(FLAG_0E9_MAGIC_SUNLIGHT_OXYGENATED_WATER)) {
        actorMarker_mark_delete(actor->marker);
    } else {
        chsunlightspell_updateState(actor, 1);
    }
}

void chsunlightspell_update(Actor *actor) {
    f32 temp;
    f32 progress;
    f32 fade;

    switch (actor->unk70_10) {
        case 1:
            break;
        case 2:
            if (flag_getValue(FLAG3_9DE_UNK)) {
                chsunlightspell_updateState(actor, 3);
            }
            break;
        case 3:
            chsunlightspell_setPosition(actor);
            chsunlightspell_updateParticles(actor, 100.0f);
            if (_sumumbofx_isSizeZero(actor_getAdditionalMem(actor, 1))) {
                chsunlightspell_updateState(actor, 4);
            }
            break;
        case 4:
            chsunlightspell_setPosition(actor);
            chsunlightspell_updateParticles(actor, 100.0f);
            _sumumbofx_updateParticleProgress(actor_getAdditionalMem(actor, 1), 4.5f);
            if (_sumumbofx_isSizeZero(actor_getAdditionalMem(actor, 1))) {
                chsunlightspell_updateState(actor, 5);
            }
            break;
        case 5:
            temp = _sumumbofx_getFadeProgress(actor_getAdditionalMem(actor, 1));
            chsunlightspell_setPosition(actor);
            chsunlightspell_updateParticles(actor, ml_mapEaseInOut_f(temp, 0.0f, 1.0f, 100.0f, 10.0f));
            if (_sumumbofx_isSizeZero(actor_getAdditionalMem(actor, 1))) {
                chsunlightspell_updateState(actor, 6);
            }
            break;
        case 6:
            progress = _sumumbofx_getFadeProgress(actor_getAdditionalMem(actor, 1));
            chsunlightspell_setPosition(actor);
            chsunlightspell_updateParticles(actor, ml_mapEaseInOut_f(progress, 0.0f, 1.0f, 10.0f, 100.0f));
            actor->scale = ml_mapEaseInOut_f(progress, 0.0f, 1.0f, 0.01f, 1.0f);
            _subaddieaudioloop_update(actor, actor->position, 1, D_80800890_chsunlightspell);
            if (_sumumbofx_isSizeZero(actor_getAdditionalMem(actor, 1))) {
                chsunlightspell_updateState(actor, 7);
            }
            break;
        case 7:
            chsunlightspell_setPosition(actor);
            chsunlightspell_updateParticles(actor, 100.0f);
            _subaddieaudioloop_update(actor, actor->position, 1, D_80800890_chsunlightspell);
            if (_sumumbofx_isSizeZero(actor_getAdditionalMem(actor, 1))) {
                chsunlightspell_updateState(actor, 8);
            }
            break;
        case 8:
            chsunlightspell_setPosition(actor);
            chsunlightspell_updateParticles(actor, 100.0f);
            fade = 1.0f - _sumumbofx_getFadeProgress(actor_getAdditionalMem(actor, 1));
            actor->alpha = fade * 255.0f;
            _subaddieaudioloop_update(actor, actor->position, 1, D_80800890_chsunlightspell);
            _subaddieaudioloop_setVolume(actor, fade * 20000.0f);
            if (_sumumbofx_isSizeZero(actor_getAdditionalMem(actor, 1))) {
                chsunlightspell_updateState(actor, 9);
            }
            break;
        case 9:
            break;
    }
}

void chsunlightspell_updateState(Actor *actor, s32 state) {
    Struct_chsunlightspell_color color;

    switch (state) {
        case 1:
            actor->unk64_19 = FALSE;
            break;
        case 2:
            func_80103110(actor, 1);
            actor->unk7A_14 = 2;
            break;
        case 3:
            color = D_808008A4_chsunlightspell;
            _sumumbofx_init(actor, 1, 0x2E, _chmumbopad_getMagicEffectAsset(6));
            _sumumbofx_initParticles(actor_getAdditionalMem(actor, 1));
            _sumumbofx_startFadeIn(actor_getAdditionalMem(actor, 1), 3.0f);
            _sumumbofx_setParticleScale(actor_getAdditionalMem(actor, 1), 0.5f);
            _sumumbofx_setLightParameters(actor_getAdditionalMem(actor, 1), 0, color.unk0);
            _capod_entrypoint_13(actor->marker, NULL, 0x12, 0x10);
            break;
        case 4:
            _sumumbofx_startParticlePulse(actor_getAdditionalMem(actor, 1), 6.0f);
            break;
        case 5:
            _sumumbofx_startParticleAnimation(actor_getAdditionalMem(actor, 1), 2.0f);
            break;
        case 6:
            _sumumbofx_startParticleAnimation(actor_getAdditionalMem(actor, 1), 6.0f);
            actor->unk64_19 = TRUE;
            actor->scale = 0.01f;
            break;
        case 7:
            _sumumbofx_startParticleAnimation(actor_getAdditionalMem(actor, 1), 1.5f);
            actor->scale = 1.0f;
            break;
        case 8:
            _sumumbofx_startFadeOut(actor_getAdditionalMem(actor, 1), 3.0f);
            break;
        case 9:
            _sumumbofx_free(actor, 1);
            flag_setValueFalse(FLAG3_9DE_UNK);
            flag_setValueTrue(FLAG3_9DF_UNK);
            flag_setValueTrue(FLAG_0E9_MAGIC_SUNLIGHT_OXYGENATED_WATER);
            _subaddiedialog_show(actor->marker, 0x1035, 7, actor->position, 0x10);
            actor->unk64_16 = FALSE;
            _subaddieaudioloop_freeActorSource(actor);
            actor_mark_delete(actor);
            break;
    }
    func_80102424(actor, state);
}

void chsunlightspell_setPosition(Actor *actor) {
    f32 target[3];
    f32 cameraPos[3];
    f32 angles[2];

    if (sky_getReferencePoint(0, 4, target)) {
        camera_getCoords(cameraPos);
        ml_getAnglesBetween(cameraPos, target, angles);
        ml_getOffsetFromRotation(target, angles, 1000.0f);
        ml_vec3f_sum(actor->position, cameraPos, target);
        ml_getAnglesBetween(actor->position, D_808008B0_chsunlightspell, angles);
        actor->rotation[1] = angles[1];
        actor->rotation[0] = angles[0];
    }
}

void chsunlightspell_updateParticles(Actor *actor, f32 arg1) {
    _sumumbofx_updatePitchYawParticles(actor_getAdditionalMem(actor, 1), arg1, 0, 0x2E, actor->position, NULL, NULL);
    _sumumbofx_updateFade(actor_getAdditionalMem(actor, 1));
}

void chsunlightspell_draw(Actor *actor, GraphicsBuffers *buffers) {
    if (actor_getAdditionalMem(actor, 1)) {
        _sumumbofx_drawParticles(actor_getAdditionalMem(actor, 1), buffers);
    }
    if (actor->unk64_19) {
        func_80101870(actor, buffers);
    }
}

s32 chsunlightspell_eventHandler(Actor *actor, s32 event, s32 arg2) {
    switch (event) {
        case 0x4B:
            _subaddieDll_updateMarkerTransform(actor);
            chsunlightspell_updateState(actor, 2);
            return 1;
        case 0x2E:
            actorMarker_mark_delete(actor->marker);
            return 1;
    }
    return 0;
}

ActorData* chsunlightspell_getActorData()
{
    return &D_808008BC_chsunlightspell;
}
