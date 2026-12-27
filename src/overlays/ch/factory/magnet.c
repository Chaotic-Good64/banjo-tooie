#include "common.h"
#include "gameflags.h"
#include "actorevents.h"
#include "ca/pod.h"
#include "ch/glowbo.h"
#include "ch/mrtannoy.h"
#include "ch/mumbo/pad.h"
#include "core1/1E29B60.h"
#include "core1/1E2B200.h"
#include "core1/1E2F380.h"
#include "core2/1E691A0.h"
#include "core2/1E8DFA0.h"
#include "core2/1E93440.h"
#include "core2/1E99980.h"
#include "core2/1E9A960.h"
#include "core2/1EA1DA0.h"
#include "core2/1EA78C0.h"
#include "core2/1EAF950.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1EB5980.h"
#include "core2/1EB5E70.h"
#include "core2/1EBB4F0.h"
#include "core2/1EC3810.h"
#include "core2/1EC8070.h"
#include "core2/1EC9740.h"
#include "core2/1ECA640.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDCA30.h"
#include "core2/1EDFED0.h"
#include "core2/1EE1510.h"
#include "core2/1EE27C0.h"
#include "core2/1EE4020.h"
#include "gc/cubesearch.h"
#include "gs/propctrl.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/baddiefind.h"
#include "su/mumbofx.h"

typedef struct {
    f32 unk0[3];
    f32 unkC;
    f32 unk10;
    f32 unk14;
    u8 unk18;
    u8 unk19;
} Struct_chfactorymagnet_entry;

typedef struct {
    Struct_chfactorymagnet_entry unk0[30];
    s32 unk348;
    s32 unk34C;
} Struct_chfactorymagnet_mem;

typedef struct {
    f32 v[3];
} Struct_chfactorymagnet_vec;

typedef struct {
    u8 pad0[0x24];
    u8 unk24;
    u8 pad25[0x2F];
    u8 unk54;
} Struct_chfactorymagnet_FE8;

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
} Struct_chfactorymagnet_2390;

typedef struct {
    u8 pad0[0x28];
    u8 unk28;
    u8 pad29[3];
    u8 unk2C;
} Struct_chfactorymagnet_1FB8;

void _chfactorymagnet_entrypoint_0(s32, s32);
void _sumumbofx_resetParticles(void *, f32);
void _sumumbofx_completeParticleProgress(void *);
void _sumumbofx_drawScreenTint(void *, GraphicsBuffers *);
void _sumumbofx_startParticlePulse(void *, f32);
s32 _sumumbofx_isSizeZero(void *);
void _sumumbofx_setSoundFalloff(void *, f32 *, f32, f32);
void particleEmitter_setConstantSize(s32, f32);
void character_pushOutOfBoxAroundPoint(s32, f32 *, f32, f32, f32);
void character_pushOutOfCylinder(u32, f32 *, f32, f32, f32);
void chfactorymagnet_initParticles(Actor *arg0, s32 arg1);
s32 chfactorymagnet_isPlayerNearby(Actor *actor, f32 arg1);
void chfactorymagnet_setState(Actor *actor, s32 state);
void chfactorymagnet_pushPlayerClear(Actor *actor);
void chfactorymagnet_drawEffect(Actor *actor, void *mem);
void chfactorymagnet_updateFlickerTimer(Actor *actor);
void chfactorymagnet_updateEffects(Actor *actor);
void chfactorymagnet_updateLights(Actor *arg0);
void chfactorymagnet_spawnParticles(Actor *arg0);
void *chfactorymagnet_initEffect(Actor *actor);
void chfactorymagnet_getEffectEndpoints(Actor *actor, f32 *arg1, f32 *arg2);
void chfactorymagnet_initLights(Actor *arg0);
void chfactorymagnet_drawParticles(Actor *actor, GraphicsBuffers *gfx);
void chfactorymagnet_getLightPositions(Actor *actor, f32 *arg1, f32 *arg2);

extern f32 D_80802910_chfactorymagnet[3];
extern Struct_chfactorymagnet_vec D_8080291C_chfactorymagnet;
extern s32 D_80802934_chfactorymagnet[];
extern s32 D_80802940_chfactorymagnet[];
extern s32 D_8080294C_chfactorymagnet[];
extern s32 D_80802954_chfactorymagnet[];
extern f32 D_8080298C_chfactorymagnet[3];
extern f32 D_80802998_chfactorymagnet[3];
extern Struct_chfactorymagnet_vec D_808029A4_chfactorymagnet;
extern Struct_chfactorymagnet_vec D_808029B0_chfactorymagnet;
extern s32 D_808029BC_chfactorymagnet[];
extern ActorData D_80802A04_chfactorymagnet;
extern ActorData D_80802A4C_chfactorymagnet;
extern s32 D_80802A94_chfactorymagnet[];
extern s32 D_80802AA4_chfactorymagnet[];
extern ActorData D_80802AB4_chfactorymagnet;
extern s32 D_80802AFC_chfactorymagnet[];
extern f32 D_80802B50_chfactorymagnet[];
extern u32 D_80802B58_chfactorymagnet[];
extern ActorData D_80802B68_chfactorymagnet;

void chfactorymagnet_initPropDistances(Actor *actor) {
    Prop *sp84[3];
    s32 i;
    Prop *sp7C;
    f32 sp70[3];
    f32 sp64[3];
    f32 sp58[3];
    f32 sp4C[3];
    f32 sp40[3];
    s32 j;
    f32 temp;

    if (_gccubesearch_findPropsByActorId(0x299, sp84, 3) != 3) {
        actorMarker_mark_delete(actor->marker);
        return;
    }
    if (_gccubesearch_findPropsByActorId(0x3FC, &sp7C, 1) == 0) {
        actorMarker_mark_delete(actor->marker);
        return;
    }
    _nodeprop_getPosition(sp84[0], sp64);
    _nodeprop_getPosition(sp84[1], sp58);
    _nodeprop_getPosition(sp84[2], sp4C);
    _nodeprop_getPosition(sp7C, sp70);
    sp40[0] = ml_get_dist_sq_horiz_vec3f(sp70, sp64);
    sp40[1] = ml_get_dist_sq_horiz_vec3f(sp70, sp58);
    sp40[2] = ml_get_dist_sq_horiz_vec3f(sp70, sp4C);
    for (i = 0; i < 2; i++) {
        for (j = i; j < 3; j++) {
            if (sp40[j] < sp40[i]) {
                temp = sp40[j];
                sp40[j] = sp40[i];
                sp40[i] = temp;
            }
        }
    }
    actor->actorDataf[4] = sp40[0];
    actor->actorDataf[5] = sp40[1];
    actor->actorDataf[6] = sp40[2];
    for (i = 0; i < 30; i++) {
        chfactorymagnet_initParticles(actor, i);
    }
}

void chfactorymagnet_update(Actor *actor) {
    switch (actor->unk70_10) {
        case 1:
            if (chfactorymagnet_isPlayerNearby(actor, actor->actorDataf[5])) {
                chfactorymagnet_setState(actor, 2);
            }
            break;
        case 2:
            if (timer_reachedValueInc(&actor->unk58, 1.0f)) {
                chfactorymagnet_setState(actor, flag_getValue(FLAG_19E_UNK) ? 3 : 4);
            }
            break;
        case 3:
            chfactorymagnet_pushPlayerClear(actor);
            if (chfactorymagnet_isPlayerNearby(actor, actor->actorDataf[4])) {
                chfactorymagnet_setState(actor, 4);
            } else if (!chfactorymagnet_isPlayerNearby(actor, actor->actorDataf[5])) {
                chfactorymagnet_setState(actor, 5);
            }
            break;
        case 4: {
            f32 sp54[3];
            f32 sp48[3];

            if (chfactorymagnet_isPlayerNearby(actor, actor->actorDataf[6])) {
                character_getCoords(character_getActiveIndex(), sp54);
                ml_getdiff_vec3f(sp48, sp54, actor->position);
                timer_reachedZero_dupe(&actor->actorDataf[0]);
                ml_vec3f_apply_scale(sp48, ml_map_f(actor->actorDataf[0], 20.0f, 0.0f, 1.0f, 0.5f));
                ml_vec3f_add(sp48, actor->position);
                character_setPendingCoords(character_getActiveIndex(), sp48);
            } else {
                chfactorymagnet_setState(actor, 5);
            }
            chfactorymagnet_pushPlayerClear(actor);
            break;
        }
        case 5:
            if (chfactorymagnet_isPlayerNearby(actor, actor->actorDataf[5])) {
                chfactorymagnet_setState(actor, 2);
            } else if (--actor->unk6C_0 == 0) {
                chfactorymagnet_setState(actor, 6);
            }
            break;
        case 6:
            if (chfactorymagnet_isPlayerNearby(actor, actor->actorDataf[5])) {
                chfactorymagnet_setState(actor, 2);
            } else if (timer_reachedZero_dupe(&actor->unk58)) {
                chfactorymagnet_setState(actor, 1);
            }
            break;
        case 7:
            if (flag_getValue(FLAG3_9DE_UNK)) {
                chfactorymagnet_setState(actor, 8);
            }
            break;
        case 8: {
            void *mem = actor_getAdditionalMem(actor, 0);

            chfactorymagnet_drawEffect(actor, mem);
            _sumumbofx_updateFade(mem);
            if (_sumumbofx_isSizeZero(mem)) {
                chfactorymagnet_setState(actor, 9);
            }
            break;
        }
        case 9: {
            void *mem = actor_getAdditionalMem(actor, 0);

            chfactorymagnet_drawEffect(actor, mem);
            _sumumbofx_updateFade(mem);
            _sumumbofx_updateParticleProgress(mem, 0x40400000 /* 3.0f */);
            if (_sumumbofx_isSizeZero(mem)) {
                chfactorymagnet_setState(actor, 0xB);
            }
            break;
        }
        case 11: {
            void *mem = actor_getAdditionalMem(actor, 0);

            chfactorymagnet_drawEffect(actor, mem);
            _sumumbofx_updateFade(mem);
            timer_reachedValueInc(&actor->unk58, 1.0f);
            if (_sumumbofx_isSizeZero(mem)) {
                flag_setValueTrue(FLAG3_9DF_UNK);
                _chmrtannoy_playAlarmSound();
                _subaddiedialog_show(actor->marker, 0x1337, 4, actor->position, 0xA3);
                chfactorymagnet_setState(actor, 0xC);
            }
            break;
        }
        case 12: {
            void *mem = actor_getAdditionalMem(actor, 0);

            chfactorymagnet_drawEffect(actor, mem);
            _sumumbofx_updateFade(mem);
            chfactorymagnet_updateFlickerTimer(actor);
            if (flag_getValue(FLAG_1B8_UNK) || !flag_getValue(FLAG3_A06_UNK) || (meter_isActive(0) && meter_getCount(0) < 5.0f)) {
                chfactorymagnet_setState(actor, 0xD);
            }
            break;
        }
        case 13: {
            void *mem = actor_getAdditionalMem(actor, 0);

            chfactorymagnet_drawEffect(actor, mem);
            _sumumbofx_updateFade(mem);
            chfactorymagnet_updateFlickerTimer(actor);
            if (_sumumbofx_isSizeZero(mem)) {
                chfactorymagnet_setState(actor, 0xE);
            }
            break;
        }
        case 14:
            if (chfactorymagnet_isPlayerNearby(actor, actor->actorDataf[5]) && !flag_getValue(FLAG_1B8_UNK)) {
                flag_setValueFalse(FLAG3_A06_UNK);
                flag_setValueFalse(FLAG3_9DE_UNK);
                chfactorymagnet_setState(actor, 2);
            } else {
                actor->unk58 -= time_getDelta() * 0.5f;
                if (actor->unk58 <= 0.0f) {
                    chfactorymagnet_setState(actor, 0xF);
                }
            }
            break;
        case 15:
            if (timer_reachedZero_dupe(&actor->actorDataf[1])) {
                chfactorymagnet_setState(actor, 0x10);
            }
            break;
        case 16:
            if (meter_isActive(0)) {
                func_800CE88C(0, 0);
            }
            if (flag_getValue(FLAG_1B8_UNK)) {
                if (timer_reachedValueInc(&actor->unk58, 1.0f)) {
                    chfactorymagnet_setState(actor, 0x11);
                }
            } else if (timer_reachedValueInc(&actor->unk58, 0.4f)) {
                chfactorymagnet_setState(actor, 6);
            }
            flag_setValueFalse(FLAG3_A06_UNK);
            flag_setValueFalse(FLAG3_9DE_UNK);
            break;
        case 17:
            func_80103110(actor, 0);
            if (timer_reachedZero_dupe(&actor->actorDataf[0])) {
                actor->actorDataf[0] = rand_fBounded(2.0f, 20.0f);
                func_80108B04(actor, 1);
            }
            break;
    }
    if (actor->actorDataf[7] != (&actor->unk58)[0] && actor->unk3C != NULL) {
        chfactorymagnet_updateEffects(actor);
    }
    chfactorymagnet_updateLights(actor);
    actor->actorDataf[7] = actor->unk58;
}

void chfactorymagnet_pushPlayerClear(Actor *actor) {
    f32 sp24[3];

    ml_vec3f_copy(sp24, _subaddiefind_findActorByPropId(0x3FC, 0)->position);
    character_pushOutOfCylinder(character_getActiveIndex(), sp24, 500.0f, 0.0f, 200.0f);
}

void chfactorymagnet_setState(Actor *actor, s32 state) {
    void *mem;

    switch (state) {
        case 1:
            actor->unk58 = 0.0f;
            actor_disableMarkerCollision(actor);
            break;
        case 2:
            actor_enableMarkerCollision(actor);
            break;
        case 4:
            event_sendToActorsOfType(0x50F, 0xA, 0);
            actor->unk58 = 1.0f;
            actor->actorDataf[0] = 20.0f;
            if (!flag_getValue(FLAG_19E_UNK)) {
                _capod_entrypoint_13(actor->marker, NULL, 0, 0x850);
            }
            break;
        case 5:
            event_sendToActorsOfType(0x50F, 0x4F, 0);
            actor->unk6C_0 = 0x3C;
            if (actor->unk70_10 == 4) {
                chfactorymagnet_spawnParticles(actor);
            }
            break;
        case 6:
            if (!flag_getValue(FLAG_19E_UNK)) {
                flag_setValueTrue(FLAG_19E_UNK);
            }
            break;
        case 8:
            mem = chfactorymagnet_initEffect(actor);
            _capod_entrypoint_13(actor->marker, NULL, 2, 0x10);
            flag_setValueTrue(FLAG3_A06_UNK);
            event_sendToActorsOfType(0x2B0, 0xBB, 0xA);
            _sumumbofx_startFadeIn(mem, 3.0f);
            flag_setValueTrue(FLAG_57E_MAGIC_EMP_ELECTROMAGNET);
            actor_enableMarkerCollision(actor);
            break;
        case 9:
            _sumumbofx_startParticlePulse(actor_getAdditionalMem(actor, 0), 3.0f);
            _chglowbo_queueSpawn();
            break;
        case 11:
            _sumumbofx_startParticleAnimation(actor_getAdditionalMem(actor, 0), 2.0f);
            actor_enableMarkerCollision(actor);
            break;
        case 12:
            _sumumbofx_startParticleAnimation(actor_getAdditionalMem(actor, 0), 2.0f);
            break;
        case 13:
            _sumumbofx_startFadeOut(actor_getAdditionalMem(actor, 0), 4.0f);
            break;
        case 14:
            actor_getAdditionalMem(actor, 0);
            _sumumbofx_free(actor, 0);
            actor_setDrawListBit(actor, 0);
            break;
        case 15:
            actor->actorDataf[1] = 1.5f;
            break;
        case 17:
            actor_enableMarkerCollision(actor);
            actor->actorDataf[7] = actor->unk58 = 1.0f;
            actor->actorDataf[0] = rand_fBounded(2.0f, 20.0f);
            break;
    }
    func_80101FDC(actor, state);
}

s32 chfactorymagnet_updateEvent(Actor *actor, s32 event, s32 arg2) {
    Actor *sp4C;
    f32 sp40[3];
    f32 sp34[3];
    f32 sp30;
    Actor *sp2C;
    void *sp28;

    switch (event) {
        case EVENT_4B_MUMBO_MAGIC:
            chfactorymagnet_setState(actor, 7);
            return 1;
        case 0x30:
            if (*(s16 *)&arg2 == 0x1337) {
                return 0x5A;
            }
            return 0;
        case 0xB:
            if (arg2 == 2) {
                func_800CE8D8(0, 90.0f, 0x5A);
                meter_setEmptyCallback(0, (s32) _chfactorymagnet_entrypoint_0, (s32) actor->marker);
                func_800CE88C(0, 1);
            }
            return 3;
        case 0x3D:
            switch (arg2) {
                case 0:
                    sp4C = func_80108528(0x3F6, D_80802910_chfactorymagnet, 0, &actor);
                    sp4C->unk3C = actor->marker;
                    actor->unk3C = sp4C->marker;
                    chfactorymagnet_getEffectEndpoints(actor, NULL, sp40);
                    func_80108528(0x50F, sp40, 0, &actor)->scale = actor->scale;
                    break;
                case 1:
                    sp30 = rand_fBounded(0.0f, 360.0f);
                    chfactorymagnet_getEffectEndpoints(actor, NULL, sp34);
                    ml_translateAngleDist_3D(sp34, rand_fBounded(0.0f, 360.0f), sp30, actor_getModelRadius(actor));
                    sp4C = func_80108528(0x52F, sp34, 0, &actor);
                    sp4C->scale = actor->scale;
                    sp4C->rotation[1] = rand_fBounded(160.0f, 200.0f) + sp30;
                    sp4C->rotation[0] = rand_fBounded(-20.0f, 20.0f);
                    sp4C->unk58 = sp4C->actorDataf[7] = rand_fBounded(0.5f, 1.25f);
                    break;
            }
            return 1;
        case EVENT_95_ACTOR_SPAWNED:
            sp2C = _subaddiefind_findActorByPropId(0x3F6, 0);
            ((Struct_chfactorymagnet_FE8 *)actor)->unk24 = 0;
            ((Struct_chfactorymagnet_FE8 *)actor)->unk54 = 0;
            chfactorymagnet_initLights(actor);
            if (sp2C == NULL) {
                func_80108B04(actor, 0);
                actor->unk3C = NULL;
            } else {
                actor->unk3C = sp2C->marker;
            }
            if (flag_getValue(FLAG3_A06_UNK)) {
                sp28 = chfactorymagnet_initEffect(actor);
                _sumumbofx_completeParticleProgress(sp28);
                _sumumbofx_resetParticles(sp28, 10.0f);
                chfactorymagnet_setState(actor, 0xC);
                if (flag_getValue(FLAG_1B8_UNK)) {
                    flag_setValueFalse(FLAG3_A06_UNK);
                }
            } else if (flag_getValue(FLAG_1B8_UNK)) {
                chfactorymagnet_setState(actor, 0x11);
            } else {
                chfactorymagnet_setState(actor, 1);
            }
            return 1;
        default:
            return 0;
    }
}

void *chfactorymagnet_initEffect(Actor *actor) {
    void *temp_v0;
    s32 zeros[3];
    zeros[0] = 0;
    zeros[1] = 0;
    zeros[2] = 0;
    _sumumbofx_init(actor, 0, 0x28, (s16)_chmumbopad_getMagicEffectAsset(0xA));
    temp_v0 = actor_getAdditionalMem(actor, 0);
    _sumumbofx_initParticles(temp_v0);
    _sumumbofx_setLightParameters(temp_v0, 0x8C, zeros);
    _sumumbofx_setParticleScale(temp_v0, 0.65f);
    actor_setDrawListBit(actor, 2);
    _sumumbofx_setSoundFalloff(temp_v0, actor->position, 2000.0f, 4000.0f);
    return temp_v0;
}

void chfactorymagnet_draw(Actor *actor, GraphicsBuffers *gfx) {
    f32 sp4C[3];
    f32 sp40[3];
    f32 t;
    Struct_chfactorymagnet_vec sp30;
    void *mem;

    t = ml_mapEaseInOut_f(actor->unk58, 0.25f, 1.0f, 0.0f, 1.0f);
    sp30 = D_8080291C_chfactorymagnet;
    mem = actor_getAdditionalMem(actor, 0);
    chfactorymagnet_getEffectEndpoints(actor, sp4C, sp40);
    ml_vec3f_interpolate(actor->position, sp4C, sp40, t);
    if (mem != NULL) {
        _sumumbofx_drawScreenTint(mem, gfx);
    }
    if ((s32) actor->unk70_10 == 4) {
        chfactorymagnet_drawParticles(actor, gfx);
    }
    func_80101870(actor, gfx);
    if (mem != NULL) {
        _sumumbofx_drawParticles(mem, gfx);
    }
}

void chfactorymagnet_updateEffects(Actor *actor) {
    s32 emitter;
    Actor *child;
    f32 sp64[3];
    f32 sp58[3];
    f32 sp4C[3];
    f32 sp40[3];
    f32 radius;

    ((Struct_chfactorymagnet_FE8 *)actor)->unk24 = _subaddieaudioloop_setActive(((Struct_chfactorymagnet_FE8 *)actor)->unk24, actor->position, actor->unk58 > 0.25f && actor->unk58 < 1.0f, D_80802940_chfactorymagnet, actor->unk70_0);
    ((Struct_chfactorymagnet_FE8 *)actor)->unk54 = _subaddieaudioloop_setActive(((Struct_chfactorymagnet_FE8 *)actor)->unk54, actor->position, actor->unk58 > 0.0f && actor->unk58 < 0.75f, D_80802940_chfactorymagnet, actor->unk70_0);
    if ((actor->unk58 <= 0.0f && actor->actorDataf[7] > 0.0f) || (actor->unk58 >= 0.75f && actor->actorDataf[7] < 0.75f)) {
        emitter = func_800B53A4(4);
        child = actorList_getFromMarker(actor->unk3C);
        radius = actor_getModelHeight(child);
        ml_vec3f_copy(sp4C, child->position);
        ml_vec3f_copy(sp40, sp4C);
        sp4C[0] -= radius;
        sp40[0] += radius;
        ml_vec3f_copy(sp64, sp4C);
        ml_vec3f_copy(sp58, sp40);
        sp64[1] += radius * func_800138D0(child->rotation[0]);
        sp58[1] += radius * func_800138D0(child->rotation[0]);
        sp64[2] += radius * func_80013970(child->rotation[0]);
        sp58[2] += radius * func_80013970(child->rotation[0]);
        func_800BABB8(emitter, child->position, NULL, child->scale, D_80802954_chfactorymagnet);
        particleEmitter_emitAlongLine(emitter, sp4C, sp64, 1);
        particleEmitter_emitAlongLine(emitter, sp64, sp58, 2);
        particleEmitter_emitAlongLine(emitter, sp58, sp40, 1);
        _subaddieaudioquick_playSound(actor, child->position, D_80802934_chfactorymagnet);
    }
    if (actor->unk58 >= 1.0f && actor->actorDataf[7] < 1.0f) {
        _subaddieaudioquick_playSound(actor, actor->position, D_8080294C_chfactorymagnet);
    }
}

s32 chfactorymagnet_isPlayerNearby(Actor *actor, f32 arg1) {
    f32 sp24[3];
    Actor *sp20;

    if (activePlayer_includedInTransformMask(0x40)) {
        sp20 = _subaddiefind_findActorByPropId(0x3FC, 0);
        character_getCoords(character_getActiveIndex(), sp24);
        return ml_get_dist_sq_horiz_vec3f(sp24, sp20->position) < arg1;
    }
    return FALSE;
}

void chfactorymagnet_updateFlickerTimer(Actor *actor) {
    s32 reached;

    if (actor->actorDataf[1] < actor->unk58) {
        reached = timer_reachedValueDec(&actor->unk58, actor->actorDataf[1]);
    } else {
        reached = timer_reachedValueInc(&actor->unk58, actor->actorDataf[1]);
    }
    if (reached) {
        actor->actorDataf[1] = rand_fBounded(0.0f, 1.0f);
    }
}

void chfactorymagnet_entrypoint_0(s32 arg0, s32 arg1) {
    flag_setValueFalse(FLAG3_A06_UNK);
    if (map_getCurrent() != 0x107) {
        flag_setValueFalse(FLAG3_9DE_UNK);
    }
    if (flag_getValue(FLAG_1B8_UNK) == 0) {
        _chmrtannoy_playAlarmSound();
        func_800C05B8(0x1338, 4, 0, 0, 0, 0, 0xA3);
    }
}

void chfactorymagnet_drawEffect(Actor *actor, void *mem) {
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    f32 t;

    t = ml_mapEaseInOut_f(actor->unk58, 0.25f, 1.0f, 0.0f, 1.0f);
    chfactorymagnet_getEffectEndpoints(actor, sp40, sp34);
    ml_vec3f_interpolate(sp4C, sp40, sp34, t);
    _sumumbofx_updatePitchYawParticles(mem, actor_getModelRadius(actor) * 0.6f, 0, 0x28, sp4C, NULL, NULL);
}

void chfactorymagnet_initParticles(Actor *arg0, s32 arg1) {
    Struct_chfactorymagnet_entry *mem = (Struct_chfactorymagnet_entry *)actor_getAdditionalMem(arg0, 1);
    Struct_chfactorymagnet_entry *entry;

    if (rand_f() < 0.2f) {
        entry = mem;
        entry += arg1;
        entry->unk19 = rand_iBounded(0, 3);
        entry->unk14 = rand_f() * 0.15f + 0.35f;
        entry->unkC = entry->unk10 = rand_fBounded(1.0f, 3.0f);
        if (rand_f() < 0.5f) { entry->unk18 = 1; } else { entry->unk18 = 2; }
        if (rand_f() < 0.2f) {
            character_getCoords(character_getActiveIndex(), entry->unk0);
            entry->unk0[0] += rand_fBounded(-100.0f, 100.0f);
            entry->unk0[1] += rand_fBounded(0.0f, 200.0f);
        } else {
            entry->unk0[0] = rand_fBounded(-2000.0f, 1500.0f);
            entry->unk0[1] = rand_fBounded(0.0f, 1600.0f);
            entry->unk0[2] = rand_fBounded(1200.0f, 1800.0f);
        }
    }
}

void chfactorymagnet_drawParticles(Actor *actor, GraphicsBuffers *gfx) {
    f32 spC4[3];
    f32 spB8[3];
    Struct_chfactorymagnet_entry *mem;
    s32 i;
    f32 t;
    f32 spA0[3];
    f32 sp94[3];
    s32 alpha;
    Struct_chfactorymagnet_entry *entry;

    mem = actor_getAdditionalMem(actor, 1);
    chfactorymagnet_getLightPositions(actor, spC4, spB8);
    draw_setImageRenderState(gfx, asset_load(0x9D8));
    for (i = 0, entry = mem; i < 20; i++, entry++) {
        if (entry->unk18 != 0) {
            if (timer_reachedZero_dupe(&entry->unkC)) {
                entry->unk18 = 0;
            } else {
                t = ml_mapEaseInOut_f(entry->unkC, entry->unk10, 0.0f, 0.0f, 1.0f);
                if (t > 0.5f) {
                    t -= 0.5f;
                    t *= 2.0f;
                    alpha = 0xFF;
                    ml_vec3f_interpolate(spA0, entry->unk0, (entry->unk18 == 1U) ? spC4 : spB8, t);
                    sp94[2] = ml_map_f(entry->unkC, entry->unk10, 0.0f, 0.0f, 1.0f);
                    t = func_800138D0(sp94[2] * 720.0f);
                    sp94[0] = entry->unk14 * t;
                    t = func_80013970(sp94[2] * 360.0f);
                    sp94[1] = entry->unk14 * t;
                } else {
                    ml_vec3f_copy(spA0, (entry->unk18 == 1U) ? spC4 : spB8);
                    sp94[0] = sp94[1] = sp94[2] = entry->unk14;
                    alpha = 511.0f * t;
                }
                draw_setRenderMode(1);
                draw_drawImageAtPosition(gfx, entry->unk19, 0, spA0, sp94, alpha);
            }
        } else {
            chfactorymagnet_initParticles(actor, i);
        }
    }
    draw_finishImage(gfx);
    draw_setImageRenderState(gfx, asset_load(0x9DF));
    for (; i < 30; i++, entry++) {
        f32 sp80[3];
        f32 sp74[3];
        s32 pad;

        if (entry->unk18 != 0) {
            if (timer_reachedZero_dupe(&entry->unkC)) {
                entry->unk18 = 0;
            } else {
                t = ml_mapEaseInOut_f(entry->unkC, entry->unk10, 0.0f, 0.0f, 1.0f);
                ml_vec3f_interpolate(sp80, entry->unk0, (entry->unk18 == 1U) ? spC4 : spB8, t);
                sp74[2] = entry->unk14;
                sp74[0] = entry->unk14;
                sp74[1] = entry->unk14;
                draw_setRenderMode(1);
                draw_drawImageAtPosition(gfx, 0, 0, sp80, sp74, 0xFF);
            }
        } else {
            chfactorymagnet_initParticles(actor, i);
        }
    }
    draw_finishImage(gfx);
}

void chfactorymagnet_getLightPositions(Actor *actor, f32 *arg1, f32 *arg2) {
    f32 v[3];

    ml_vec3f_assign_value(v, actor->scale * -195.0f, actor->scale * 60.0f, actor->scale * 390.0f);
    ml_vec3f_sum(arg1, actor->position, v);
    v[0] = actor->scale * 205.0f;
    ml_vec3f_sum(arg2, actor->position, v);
}

void chfactorymagnet_getEffectEndpoints(Actor *actor, f32 *arg1, f32 *arg2) {
    void *unused = &actor;

    if (arg1 != NULL) {
        ml_vec3f_copy(arg1, D_8080298C_chfactorymagnet);
    }
    if (arg2 != NULL) {
        ml_vec3f_copy(arg2, D_80802998_chfactorymagnet);
    }
}

void chfactorymagnet_initLights(Actor *arg0) {
    Struct_chfactorymagnet_mem *temp_s0;

    temp_s0 = actor_getAdditionalMem(arg0, 1);
    temp_s0->unk348 = light_createNew();
    temp_s0->unk34C = light_createNew();
    light_setNearFar(temp_s0->unk348, 300.0f, 450.0f);
    light_setNearFar(temp_s0->unk34C, 300.0f, 450.0f);
    light_setEnabled(temp_s0->unk348, 0);
    light_setEnabled(temp_s0->unk34C, 0);
    light_setFlags(temp_s0->unk348, 3);
    light_setFlags(temp_s0->unk34C, 3);
}

void chfactorymagnet_updateLights(Actor *arg0) {
    Struct_chfactorymagnet_vec sp3C = D_808029A4_chfactorymagnet;
    Struct_chfactorymagnet_vec sp30 = D_808029B0_chfactorymagnet;
    Struct_chfactorymagnet_mem *mem;

    mem = actor_getAdditionalMem(arg0, 1);
    if (arg0->unk70_10 == 4) {
        light_setEnabled(mem->unk348, 1);
        light_setEnabled(mem->unk34C, 1);
        light_setPosition(mem->unk348, sp3C.v);
        light_setPosition(mem->unk34C, sp30.v);
        spawnQueue_bundle_s32_2(mem->unk348, rand_iBounded(0xE6, 0x100), rand_iBounded(0, 0x29), rand_iBounded(0xE6, 0x100));
        spawnQueue_bundle_s32_2(mem->unk34C, rand_iBounded(0xE6, 0x100), rand_iBounded(0, 0x29), rand_iBounded(0xE6, 0x100));
    } else {
        light_setEnabled(mem->unk348, 0);
        light_setEnabled(mem->unk34C, 0);
    }
}

void chfactorymagnet_spawnParticles(Actor *arg0) {
    f32 sp9C[3];
    f32 sp90[3];
    Struct_chfactorymagnet_entry *mem;
    s32 i;
    f32 t;
    f32 sp78[3];
    s32 emitter;

    mem = (Struct_chfactorymagnet_entry *)actor_getAdditionalMem(arg0, 1);
    chfactorymagnet_getLightPositions(arg0, sp9C, sp90);
    for (i = 0; i < 20; i++) {
        if (mem[i].unk18 != 0) {
            t = ml_mapEaseInOut_f(mem[i].unkC, mem[i].unk10, 0.0f, 0.0f, 1.0f);
            emitter = func_800B53A4(1);
            if (t > 0.5f) {
                t -= 0.5f;
                t *= 2.0f;
                ml_vec3f_interpolate(sp78, mem[i].unk0, (mem[i].unk18 == 1) ? sp9C : sp90, t);
            } else {
                ml_vec3f_copy(sp78, (mem[i].unk18 == 1) ? sp9C : sp90);
            }
            particleEmitter_setConstantSize(emitter, mem[i].unk14);
            particleEmitter_setStartFrameRange(emitter, mem[i].unk19, mem[i].unk19);
            func_800BABB8(emitter, sp78, 0, 1.0f, D_808029BC_chfactorymagnet);
        }
    }
}

void chfactorymagnet_freeEffect(Actor *arg0) {
    if (arg0->unk82[0] != 0) {
        _sumumbofx_free(arg0, 0);
    }
}

ActorData* chfactorymagnet_actor3F5_getActorData()
{
    return &D_80802A04_chfactorymagnet;
}

void chfactorymagnet_updateChild(Actor *actor) {
    f32 sp3C[3];
    f32 s;

    if (flag_getValue(FLAG3_A06_UNK)) {
        s = actor_getModelHeight(actor) * 1.2f;
        ml_vec3f_assign_value(sp3C, actor->position[0], actor->position[1] + s * 0.5f, actor->position[2] - s);
        character_pushOutOfBoxAroundPoint(character_getActiveIndex(), sp3C, s, s * 0.5f, func_80013970(actor->rotation[0]) * s + s);
    }
    actor->rotation[0] = ml_mapEaseInOut_f(actorList_getFromMarker(actor->unk3C)->unk58, 0.0f, 0.75f, 0.0f, 90.0f);
}

ActorData* chfactorymagnet_actor3F6_getActorData()
{
    return &D_80802A4C_chfactorymagnet;
}

void chfactorymagnet_updateEffect(Actor *actor) {
    switch (actor->unk70_10) {
        case 1:
            break;
        case 2:
            if (timer_reachedValueInc(&actor->unk58, 0.5f)) {
                actor->alpha = 0xFF;
                func_80101FDC(actor, 3);
            }
            break;
        case 3:
            rumble_playEven(0, 2.0f, 0.5f);
            break;
        case 4:
            actor->alpha = ml_map_f(actor->unk58, 0.5f, 0.0f, 0.0f, 255.0f);
            if (timer_reachedZero_dupe(&actor->unk58)) {
                actor->unk64_16 = 0;
                func_80101FDC(actor, 1);
            }
            break;
    }
    ((Struct_chfactorymagnet_1FB8 *)actor)->unk28 = _subaddieaudioloop_setActive(((Struct_chfactorymagnet_1FB8 *)actor)->unk28, actor->position, actor->unk58 != 0.0f, D_80802A94_chfactorymagnet, actor->unk70_0);
    ((Struct_chfactorymagnet_1FB8 *)actor)->unk2C = _subaddieaudioloop_setActive(((Struct_chfactorymagnet_1FB8 *)actor)->unk2C, actor->position, actor->unk58 != 0.0f, D_80802AA4_chfactorymagnet, actor->unk70_0);
    if (actor->unk58 == 0.0f) {
        actor->unk64_16 = 0;
    } else {
        actor->unk64_16 = 1;
        actor->alpha = ml_map_f(actor->unk58, 0.5f, 0.0f, 255.0f, 0.0f);
        sfxsource_setPitch(((Struct_chfactorymagnet_1FB8 *)actor)->unk28, ml_map_f(actor->unk58, 0.5f, 0.0f, 1.1f, 0.9f));
        sfxsource_setPitch(((Struct_chfactorymagnet_1FB8 *)actor)->unk2C, ml_map_f(actor->unk58, 0.5f, 0.0f, 1.1f, 0.9f));
    }
}

s32 chfactorymagnet_handleEffectEvent(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {                                 /* irregular */
    case EVENT_1F_ACTOR_ONSCREEN:
        actor_preDraw(arg0);
        func_800DF830(2);
        return 1;
    case 0xA:
        arg0->unk64_16 = 1;
        func_80101FDC(arg0, 2);
        rumble_play(0, 1.0f, 2.0f, 0.5f);
        return 1;
    case 0x4F:
        func_80101FDC(arg0, 4);
        rumble_play(0, 2.0f, 1.0f, 0.5f);
        return 1;
    default:
        return 0;
    }
}

ActorData* chfactorymagnet_actor50F_getActorData()
{
    return &D_80802AB4_chfactorymagnet;
}

void chfactorymagnet_updateSpark(Actor *actor) {
    s32 temp_v0;
    s32 pad;

    switch (actor->unk70_10) {
        case 1:
            if (timer_reachedZero_dupe(&actor->unk58)) {
                if (_subaddiefind_findActorByPropId(0x3F5, 0)->unk70_10 == 0x11) {
                    particleEmitter_spawnFromCommands(&actor->actorDataf[4], &actor->actorDataf[0], 1.0f, 0xA, D_80802AFC_chfactorymagnet);
                    particleEmitter_spawnFromCommands(&actor->actorDataf[0], &actor->actorDataf[4], 1.0f, 0xA, D_80802AFC_chfactorymagnet);
                    actor->actorData[3] = light_createNew();
                    light_setRange(actor->actorData[3], D_80802B50_chfactorymagnet);
                    light_setEnabled(actor->actorData[3], 1);
                    light_setFlags(actor->actorData[3], 0xF);
                    light_setPosition(actor->actorData[3], actor->position);
                    spawnQueue_bundle_s32_2(actor->actorData[3], 0xC8, 0xC8, 0xFF);
                    actor->unk58 = actor->actorDataf[7] = rand_fBounded(0.5f, 1.25f);
                    func_80101FDC(actor, 2);
                    actor->unk64_16 = 1;
                } else {
                    actor->unk58 = actor->actorDataf[7] = rand_fBounded(2.0f, 20.0f);
                }
            }
            break;
        case 2:
            if (timer_reachedZero_dupe(&actor->unk58)) {
                _subaddieaudioloop_freeActorSource(actor);
                light_free(actor->actorData[3]);
                actor->actorData[3] = 0;
                func_80101FDC(actor, 1);
                actor->unk58 = actor->actorDataf[7] = rand_fBounded(2.0f, 20.0f);
                actor->unk64_16 = 0;
            } else {
                temp_v0 = main_getFrameCountBits(1);
                spawnQueue_bundle_s32_2(actor->actorData[3], temp_v0 ? 0xC8 : 0xA0, temp_v0 ? 0xC8 : 0xA0, temp_v0 ? 0xFF : 0xC8);
                _subaddieaudioloop_update(actor, actor->position, 1, D_80802B58_chfactorymagnet);
            }
            break;
    }
}

s32 chfactorymagnet_actor52F_eventHandler(Actor *actor, s32 event, s32 arg2) {
    Prop *props[20];
    s32 count;
    s32 i;
    f32 sp48[4];
    f32 sp44;

    switch (event) {
        case EVENT_1F_ACTOR_ONSCREEN:
            actor->alpha = ml_map_f(actor->unk58, actor->actorDataf[7], 0.0f, 255.0f, 50.0f);
            actor_preDraw(actor);
            modelRender_setAppendageVisibility(1, 1);
            modelRender_setAppendageVisibility(2, rand_iBounded(1, 5));
            return 1;
        case EVENT_95_ACTOR_SPAWNED:
            count = _gccubesearch_findPropsByActorId(0x511, props, 0x14);
            for (i = 0; i < count; i++) {
                if (_gspropctrl_getPosition(props[i]) == actor->unk74_7) {
                    sp44 = actor_getModelRadius(actor);
                    sp48[2] = rand_f() * 200.0f;
                    sp48[3] = sp48[2] + rand_f() * 200.0f;
                    _nodeprop_getPosition(props[i], &actor->actorDataf[0]);
                    ml_vec3f_copy(&actor->actorDataf[4], actor->position);
                    ml_getAnglesBetween(actor->position, &actor->actorDataf[0], sp48);
                    actor->rotation[0] = sp48[0];
                    actor->rotation[1] = sp48[1];
                    sp44 = ml_vec3f_distance(&actor->actorDataf[4], &actor->actorDataf[0]) / sp44;
                    actor->scale = sp44;
                    ml_translateAngleDist_3D(actor->position, sp48[0], sp48[1], -sp44);
                    actor->unk64_16 = 0;
                    actor->unk58 = actor->actorDataf[7] = rand_fBounded(2.0f, 20.0f);
                    return 1;
                }
            }
            actor_mark_delete(actor);
            return 0;
        default:
            return 0;
    }
}

void chfactorymagnet_freeLight(Struct_chfactorymagnet_2390 *arg0) {
    if (arg0->unk24 != 0) {
        light_free(arg0->unk24);
    }
}

ActorData* chfactorymagnet_actor52F_getActorData()
{
    return &D_80802B68_chfactorymagnet;
}
