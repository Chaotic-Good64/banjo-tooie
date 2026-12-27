#include "common.h"
#include "gameflags.h"
#include "props.h"

typedef struct {
    u8 pad0[0x72];
    u16 unk72;
} Struct_ch_swampplatform_arg0;

s32 flag_getValue(s32);
s32 gccubesearch_countPropsBeforeIndex(PropId arg0, u32 arg1);
void ml_vec3f_copy(f32 *, f32 *);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
s16 _chmumbopad_getMagicEffectAsset(s32);
void _sumumbofx_init(Actor *, s32, s32, s16);
void *actor_getAdditionalMem(Actor *, u32);
void _sumumbofx_initParticles(void *);
void _sumumbofx_setLightParameters(void *, s32, s32 *);
void _sumumbofx_setParticleScale(void *, f32);
void _sumumbofx_startFadeIn(void *, f32);
void _capod_entrypoint_13(ActorMarker *, ActorMarker *, u32, u32);
void actor_setDrawListBit(Actor*, s32);
void _sumumbofx_updateFade(void *);
s32 _sumumbofx_isSizeZero(void *);
void _sumumbofx_startParticlePulse(void *, f32);
s32 _sumumbofx_updateParticleProgress(void *, f32);
void _sumumbofx_startParticleAnimation(void *, f32);
f32 _sumumbofx_getSize(void *);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
f32 func_800138D0(f32);
f32 mlAbsF(f32);
void _chglowbo_queueSpawn();
void _sumumbofx_startFadeOut(void *, f32);
void _sumumbofx_free(Actor *, s32);
void flag_setValueFalse(s32);
void flag_setValueTrue(s32);
f32 actor_getModelRadius(Actor *);
s32 _subaddiefind_findActorsByPropId(s32, Actor **, s32);
void actor_getCenterPosition(Actor *, f32 *);
void _sumumbofx_updatePitchYawParticles(void *, f32, s32, s32, f32 *, f32 *, f32 *);
f32 actor_getModelHeight(Actor *);
void modelRender_setAxisScale(f32, f32, f32);
void func_80101870(Actor *, s32);
void func_80101FDC(Actor*, u32);
void func_80103110(Actor*, u32);

void chswampplatform_updateObjectOffsets(Actor *actor);

void chswampplatform_update(Actor *actor);
void func_80105834(Actor *);
void chswampplatform_draw(Actor *actor, s32 arg1);
void chswampplatform_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chswampplatform_eventHandler(Struct_ch_swampplatform_arg0 *arg0, s32 arg1, s32 arg2);

s32 D_808009D0_chswampplatform[5] = { 0x0013041D, 0x000A0080, 0x00166D60, 0x00010BB8, 0x17700000 };
s32 D_808009E4_chswampplatform[5] = { 0x0013041E, 0x000A0100, 0x00166D60, 0x00010BB8, 0x17700000 };

ActorData D_808009F8_chswampplatform = {
    /*0x0*/ 0x158,
    /*0x2*/ PROP_28E_SWAMP_PLATFORM,
    /*0x4*/ 0x6E8,
    /*0x6*/ 7,
    /*0x8*/ NULL,
    /*0xC*/ chswampplatform_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chswampplatform_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0xC00,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chswampplatform_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2402,
    /*0x40*/ chswampplatform_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chswampplatform_init(Actor *actor) {
    if (!flag_getValue(FLAG_160_UNK)) {
        if (_gccubesearch_countPropsBeforeIndex(0x28E, actor->unk6C_21) == 0) {
            func_80101FDC(actor, 0);
        }
        actor->scale = 2.0f;
    } else {
        actor->scale = 7.0f;
    }
    ml_vec3f_copy(actor->actorDataf, actor->position);
    ml_vec3f_assign_value(&actor->actorDataf[4], 1.0f, 1.0f, 1.0f);
    actor->unk64_20 = FALSE;
    actor->unk64_19 = FALSE;
    actor->actorDataf[7] = 0.0f;
}

void chswampplatform_update(Actor *actor) {
    s32 color[3];

    switch (actor->unk70_10) {
        case 0:
            func_80103110(actor, 0);
            break;
        case 1:
            if (flag_getValue(FLAG3_9DE_UNK)) {
                color[0] = 0;
                color[1] = 0;
                color[2] = 0;
                _sumumbofx_init(actor, 1, 0x32, _chmumbopad_getMagicEffectAsset(8));
                _sumumbofx_initParticles(actor_getAdditionalMem(actor, 1));
                _sumumbofx_setLightParameters(actor_getAdditionalMem(actor, 1), 0x7D, color);
                _sumumbofx_setParticleScale(actor_getAdditionalMem(actor, 1), 0.65f);
                _sumumbofx_startFadeIn(actor_getAdditionalMem(actor, 1), 3.0f);
                _capod_entrypoint_13(actor->marker, NULL, 0xA, 0x210);
                func_80101FDC(actor, 2);
                actor_setDrawListBit(actor, 2);
            }
            break;
        case 2:
            chswampplatform_updateObjectOffsets(actor);
            _sumumbofx_updateFade(actor_getAdditionalMem(actor, 1));
            if (_sumumbofx_isSizeZero(actor_getAdditionalMem(actor, 1))) {
                _sumumbofx_startParticlePulse(actor_getAdditionalMem(actor, 1), 4.0f);
                func_80101FDC(actor, 3);
            }
            break;
        case 3:
            chswampplatform_updateObjectOffsets(actor);
            _sumumbofx_updateFade(actor_getAdditionalMem(actor, 1));
            _sumumbofx_updateParticleProgress(actor_getAdditionalMem(actor, 1), 2.0f);
            if (_sumumbofx_isSizeZero(actor_getAdditionalMem(actor, 1))) {
                _sumumbofx_startParticleAnimation(actor_getAdditionalMem(actor, 1), 4.0f);
                func_80101FDC(actor, 4);
            }
            break;
        case 4:
            if (_sumumbofx_getSize(actor_getAdditionalMem(actor, 1)) > 2.0f) {
                if (!actor->unk64_20) {
                    _subaddieaudioquick_playSound(actor, actor->position, D_808009D0_chswampplatform);
                    actor->unk64_20 = TRUE;
                }
                actor->unk58 = func_800138D0((_sumumbofx_getSize(actor_getAdditionalMem(actor, 1)) - 2.0f) * 0.5f * 90.0f);
                actor->scale = actor->unk58 * 5.0f * 0.5f + 2.0f;
                actor->actorDataf[6] = actor->actorDataf[5] = actor->actorDataf[4] = actor->unk58 * 2.0f + 1.0f;
            } else {
                if (!actor->unk64_19) {
                    _subaddieaudioquick_playSound(actor, actor->position, D_808009E4_chswampplatform);
                    actor->unk64_19 = TRUE;
                }
                actor->unk58 = 1.0f - func_800138D0(_sumumbofx_getSize(actor_getAdditionalMem(actor, 1)) * 0.5f * 90.0f);
                actor->scale = (1.0f - actor->unk58) * 5.0f * 0.5f + 2.0f + 2.5f;
                actor->actorDataf[4] = mlAbsF(func_800138D0(actor->unk58 * 1.5f * 360.0f)) * (actor->unk58 * 2.0f) + 1.0f;
                actor->actorDataf[5] = mlAbsF(func_800138D0(actor->unk58 * 2.5f * 360.0f)) * (actor->unk58 * 2.0f) + 1.0f;
                actor->actorDataf[6] = mlAbsF(func_800138D0(actor->unk58 * 2.0f * 360.0f)) * (actor->unk58 * 2.0f) + 1.0f;
            }
            chswampplatform_updateObjectOffsets(actor);
            _sumumbofx_updateFade(actor_getAdditionalMem(actor, 1));
            if (_sumumbofx_isSizeZero(actor_getAdditionalMem(actor, 1))) {
                _chglowbo_queueSpawn();
                func_80101FDC(actor, 5);
                _sumumbofx_startFadeOut(actor_getAdditionalMem(actor, 1), 3.0f);
            }
            break;
        case 5:
            chswampplatform_updateObjectOffsets(actor);
            _sumumbofx_updateFade(actor_getAdditionalMem(actor, 1));
            if (_sumumbofx_isSizeZero(actor_getAdditionalMem(actor, 1))) {
                func_80101FDC(actor, 6);
            }
            break;
        case 6:
            _sumumbofx_free(actor, 1);
            flag_setValueFalse(FLAG3_9DE_UNK);
            flag_setValueTrue(FLAG3_9DF_UNK);
            actor_setDrawListBit(actor, 0);
            flag_setValueTrue(FLAG_160_UNK);
            func_80101FDC(actor, 7);
            break;
        case 7:
            func_80103110(actor, 0);
            break;
    }
}

void chswampplatform_draw(Actor *actor, s32 arg1) {
    Actor *found[5];
    s32 count;
    s32 i;

    if (flag_getValue(FLAG3_9DE_UNK)) {
        if (actor_getAdditionalMem(actor, 1) != NULL) {
            count = _subaddiefind_findActorsByPropId(0x28E, found, 5);
            _sumumbofx_drawScreenTint(actor_getAdditionalMem(actor, 1), arg1);
            for (i = 0; i < count; i++) {
                found[i]->position[1] = found[i]->actorDataf[1] - actor_getModelHeight(found[i]) * 0.5f;
                if (actor->actorDataf[4] != 0.0f && actor->actorDataf[5] != 0.0f && actor->actorDataf[6] != 0.0f) {
                    modelRender_setAxisScale(actor->actorDataf[4], actor->actorDataf[5], actor->actorDataf[6]);
                }
                found[i]->scale = actor->scale;
                func_80101870(found[i], arg1);
            }
            _sumumbofx_drawParticles(actor_getAdditionalMem(actor, 1), arg1);
        }
    } else {
        actor->position[1] = actor->actorDataf[1] - actor_getModelHeight(actor) * 0.5f;
        func_80101870(actor, arg1);
    }
}

s32 chswampplatform_eventHandler(Struct_ch_swampplatform_arg0 *arg0, s32 arg1, s32 arg2) {
    if (arg1 == 0x4B) {
        if ((arg2 == 8) && (((u32) arg0->unk72 >> 0xA) == 0)) {
            func_80101FDC(arg0, 1);
            func_80103110(arg0, 1);
        }
        return 1;
    }
    return 0;
}

void chswampplatform_updateObjectOffsets(Actor *actor) {
    Actor *found[5];
    s32 count;
    s32 step;
    s32 i;
    f32 radius;
    f32 position[3];

    radius = actor_getModelRadius(actor) * MAX(MAX(actor->actorDataf[4], actor->actorDataf[5]), actor->actorDataf[6]);
    count = _subaddiefind_findActorsByPropId(0x28E, found, 5);
    step = 50 / count;
    if (actor->actorDataf[7] < radius) {
        actor->actorDataf[7] = radius;
    } else {
        radius = actor->actorDataf[7];
    }
    for (i = 0; i < count; i++) {
        actor_getCenterPosition(found[i], position);
        _sumumbofx_updatePitchYawParticles(actor_getAdditionalMem(actor, 1), radius, i * step, (i + 1) * step, position, NULL, NULL);
    }
}

ActorData* chswampplatform_getActorData()
{
    return &D_808009F8_chswampplatform;
}
