#include "common.h"
#include "gameflags.h"
#include "actorevents.h"
#include "ca/pod.h"
#include "ch/glowbo.h"
#include "ch/mrtannoy.h"
#include "ch/mumbo/pad.h"
#include "core2/1E93440.h"
#include "core2/1E9A960.h"
#include "core2/1EA1DA0.h"
#include "core2/1EA78C0.h"
#include "core2/1EAF950.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1EB5980.h"
#include "core2/1EB5E70.h"
#include "core2/1EBCFC0.h"
#include "core2/1EC8070.h"
#include "core2/1EC9740.h"
#include "core2/1ECA640.h"
#include "core2/1ECB9F0.h"
#include "core2/1ECBCC0.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDCA30.h"
#include "su/baddieaudioloop.h"
#include "su/baddieDll.h"
#include "su/baddiedialog.h"
#include "su/baddiefind.h"
#include "su/mumbofx.h"

typedef struct {
    f32 unk0;
    f32 unk4;
    u8 unk8;
    u8 pad9[3];
    s32 unkC;
    u32 unk10_25 : 7;
    u32 unk10_18 : 7;
    u32 unk10_17 : 1;
    u32 unk10_0 : 17;
} Struct_chfactoryempspell_entry;

typedef struct {
    Struct_chfactoryempspell_entry unk0[3];
    s32 unk3C[4];
    s32 unk4C;
    s16 unk50[15];
} Struct_chfactoryempspell_mem;

typedef struct {
    f32 v[3];
} Struct_chfactoryempspell_vec;

typedef struct {
    u8 pad0[0x28];
    u8 unk28;
    u8 pad29[0x59];
    s16 unk82;
} Struct_factory_empspell_arg0;

s32 _chfactoryempspell_handleTimerEmpty();
void _sumumbofx_drawScreenTint(void *, GraphicsBuffers *);
void _sumumbofx_startParticlePulse(void *, f32);
void _sumumbofx_setFadeDuration(void *, f32);
void _sumumbofx_setLightParameters(void *, s32, s32 *);
f32 _sumumbofx_getFadeProgress(void *);
s32 _sumumbofx_isSizeZero(void *);
void _sumumbofx_setSoundFalloff(void *, f32 *, f32, f32);

void chfactoryempspell_updateCurrent(Actor *actor);
void chfactoryempspell_initEffect(Actor *actor);
void chfactoryempspell_updateEffectPath(s32 arg0, void *arg1, f32 arg2);
void chfactoryempspell_updatePlayerLights(Actor *actor, f32 arg1);
void chfactoryempspell_spawnEffectParticles(f32 arg0, f32 arg1);
void chfactoryempspell_updateLoopPitch(Actor *actor, f32 arg1);
void chfactoryempspell_resetLights(Actor *actor);
void chfactoryempspell_updateLights(Actor *actor);
void chfactoryempspell_freeLights(Actor *actor);
void chfactoryempspell_freePlayerLights(Actor *actor);

void chfactoryempspell_update(Actor *actor);
void chfactoryempspell_draw(Actor *actor, GraphicsBuffers *gfx);
void chfactoryempspell_free(Struct_factory_empspell_arg0 *arg0);
s32 chfactoryempspell_eventHandler(Actor *actor, ActorEventId arg1, s32 arg2);
void chfactoryempspell_startTimer(Actor *actor);

u32 D_80802170_chfactoryempspell[4] = { 0x00130527, 0x001636B0, 0x000100C8, 0x17700000 };
Struct_chfactoryempspell_vec D_80802180_chfactoryempspell = { { -5200.0f, -650.0f, 700.0f } };
Struct_chfactoryempspell_vec D_8080218C_chfactoryempspell = { { 5200.0f, 2200.0f, 4800.0f } };
Struct_chfactoryempspell_vec D_80802198_chfactoryempspell = { { -5950.0f, -20.0f, 4000.0f } };
Struct_chfactoryempspell_vec D_808021A4_chfactoryempspell = { { 0.0f, 90.0f, 0.0f } };
Struct_chfactoryempspell_vec D_808021B0_chfactoryempspell = { { 0.0f, 270.0f, 0.0f } };

f32 D_808021BC_chfactoryempspell[2][3] = {
    { -2140.0f, 1350.0f, 3250.0f },
    { 3460.0f, 1350.0f, 3250.0f },
};

f32 D_808021D4_chfactoryempspell[2][3] = {
    { -2140.0f, 230.0f, 3250.0f },
    { 3460.0f, 230.0f, 3250.0f },
};

f32 D_808021EC_chfactoryempspell[2][3] = {
    { -2140.0f, 1350.0f, 4750.0f },
    { 3460.0f, 1350.0f, 4750.0f },
};

f32 D_80802204_chfactoryempspell[2][3] = {
    { -2140.0f, 230.0f, 4750.0f },
    { 3460.0f, 230.0f, 4750.0f },
};

f32 D_8080221C_chfactoryempspell[3] = { 0.0f, 0.0f, 0.0f };
f32 D_80802228_chfactoryempspell[3] = { 90.0f, 0.0f, 0.0f };
f32 D_80802234_chfactoryempspell[3] = { 270.0f, 0.0f, 0.0f };

s32 D_80802240_chfactoryempspell[15] = {
    0x001D09C9, 0x002B0200, 0x03000022, 0x02000280, 0x06000800, 0x00161000, 0x00150000, 0x00330019,
    0x00000007, 0x002CFFEC, 0x00140014, 0x00140028, 0x00140020, 0x60606080, 0x00000000,
};

s32 D_8080227C_chfactoryempspell[19] = {
    0x001D09CD, 0x001BFC18, 0xFCE0002D, 0x015E02EE, 0x00161000, 0x00270000, 0x00C80000, 0x01900022,
    0x0019001E, 0x00000000, 0x00150000, 0x0099000E, 0x00000032, 0x002B0100, 0x0180002F, 0x00800080,
    0x00000033, 0x004C0000, 0x00660000,
};

f32 D_808022C8_chfactoryempspell[2][3] = {
    { -2400.0f, 1350.0f, 3300.0f },
    { 3600.0f, 1350.0f, 3300.0f },
};

f32 D_808022E0_chfactoryempspell[2][3] = {
    { -2400.0f, 230.0f, 3300.0f },
    { 3600.0f, 230.0f, 3300.0f },
};

f32 D_808022F8_chfactoryempspell[2][3] = {
    { -2400.0f, 1350.0f, 4700.0f },
    { 3600.0f, 1350.0f, 4700.0f },
};

f32 D_80802310_chfactoryempspell[2][3] = {
    { -2400.0f, 230.0f, 4700.0f },
    { 3600.0f, 230.0f, 4700.0f },
};

s32 D_80802328_chfactoryempspell[19] = {
    0x001D09CD, 0x001BFC18, 0xFCE0002D, 0x015E02EE, 0x00161000, 0x00270000, 0x00C80000, 0x01900022,
    0x0019001E, 0x00000000, 0x00150000, 0x0099000E, 0x00000032, 0x002B0080, 0x00B3002F, 0x00800080,
    0x00000033, 0x004C0000, 0x00660000,
};

s32 D_80802374_chfactoryempspell[4] = { 0x0013052E, 0x000A00CC, 0x00167FFF, 0x00000000 };
f32 D_80802384_chfactoryempspell[3] = { 0.0f, 0.0f, 4500.0f };
f32 D_80802390_chfactoryempspell[3] = { 0.0f, 0.0f, 4600.0f };
f32 D_8080239C_chfactoryempspell[3] = { 0.0f, 0.0f, 3500.0f };
f32 D_808023A8_chfactoryempspell[3] = { 0.0f, 0.0f, 3400.0f };
f32 D_808023B4_chfactoryempspell[3] = { 0.0f, 850.0f, 4000.0f };
f32 D_808023C0_chfactoryempspell[3] = { -2500.0f, 1350.0f, 3300.0f };
f32 D_808023CC_chfactoryempspell[3] = { -2500.0f, 230.0f, 3300.0f };
f32 D_808023D8_chfactoryempspell[3] = { -2500.0f, 1350.0f, 4700.0f };
f32 D_808023E4_chfactoryempspell[3] = { -2500.0f, 230.0f, 4700.0f };
s32 D_808023F0_chfactoryempspell[3] = { 200, 200, 255 };
s32 D_808023FC_chfactoryempspell[3] = { 60, 60, 60 };
s32 D_80802408_chfactoryempspell[3] = { 0x001304C0, 0x00020016, 0x59D80000 };

ActorData D_80802414_chfactoryempspell = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x3EE,
    /*0x4*/ 0x88A,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chfactoryempspell_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chfactoryempspell_draw,
    /*0x18*/ 0x1F40,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x802,
    /*0x26*/ 0x400,
    /*0x28*/ chfactoryempspell_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0x70,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x402,
    /*0x40*/ chfactoryempspell_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chfactoryempspell_update(Actor *actor) {
    chfactoryempspell_updateCurrent(actor);
    switch (actor->unk70_10) {
        case 1:
            break;
        case 2: {
            void *fx;

            if (flag_getValue(FLAG3_9DE_UNK)) {
                chfactoryempspell_initEffect(actor);
                fx = actor_getAdditionalMem(actor, 0);
                _sumumbofx_startFadeIn(fx, 3.0f);
                _capod_entrypoint_13(actor->marker, NULL, 0xA, 0x810);
                actor->unk64_20 = FALSE;
                flag_setValueTrue(FLAG3_A05_UNK);
                event_sendToActorsOfType(0x2B0, 0xBB, 0xB);
                func_80101FDC(actor, 3);
                flag_setValueTrue(FLAG_57F_MAGIC_EMP_WALL_CRUSHERS);
            }
            break;
        }
        case 3: {
            void *fx = actor_getAdditionalMem(actor, 0);

            chfactoryempspell_updateEffectPath(actor, fx, 1.0f);
            chfactoryempspell_updatePlayerLights(actor, 1.0f);
            if (_sumumbofx_isSizeZero(fx)) {
                _sumumbofx_startParticlePulse(fx, 3.0f);
                func_80101FDC(actor, 4);
            }
            break;
        }
        case 4: {
            void *fx = actor_getAdditionalMem(actor, 0);

            chfactoryempspell_updateEffectPath(actor, fx, 0.75f);
            _sumumbofx_updateParticleProgress(fx, 0x3FC00000 /* 1.5f */);
            chfactoryempspell_updatePlayerLights(actor, _sumumbofx_getFadeProgress(fx));
            if (_sumumbofx_isSizeZero(fx)) {
                _sumumbofx_startParticleAnimation(fx, 5.0f);
                func_80101FDC(actor, 5);
            }
            break;
        }
        case 5: {
            s32 iter;
            Actor *first = _subaddiefind_findActorByPropId(0x3BA, (s32) &iter);
            Actor *second = _subaddiefind_findNextActorByPropId(0x3BA, &iter);
            void *fx = actor_getAdditionalMem(actor, 0);

            chfactoryempspell_updateEffectPath(actor, fx, first->actorDataf[7]);
            chfactoryempspell_updatePlayerLights(actor, first->actorDataf[7]);
            if (first->unk70_10 == 3) {
                func_80101FDC(first, 5);
                first->actorDataf[7] = 1.0f;
                func_80101FDC(second, 5);
                second->actorDataf[7] = 1.0f;
                func_80101FDC(actor, 6);
                _sumumbofx_setFadeDuration(fx, 5.0f);
            }
            break;
        }
        case 6: {
            void *fx = actor_getAdditionalMem(actor, 0);

            chfactoryempspell_updateEffectPath(actor, fx, 1.0f);
            chfactoryempspell_spawnEffectParticles(0.1f, 0.1f);
            chfactoryempspell_updateLoopPitch(actor, 1.0f);
            chfactoryempspell_updatePlayerLights(actor, 1.0f);
            if (_sumumbofx_isSizeZero(fx)) {
                actor->unk64_19 = TRUE;
                func_80101FDC(actor, 7);
                _sumumbofx_setFadeDuration(fx, 5.0f);
            }
            break;
        }
        case 7: {
            s32 iter;
            Actor *first = _subaddiefind_findActorByPropId(0x3BA, (s32) &iter);
            Actor *second = _subaddiefind_findNextActorByPropId(0x3BA, &iter);
            void *fx = actor_getAdditionalMem(actor, 0);
            f32 temp = 1.0f - _sumumbofx_getFadeProgress(fx);

            first->actorDataf[7] = temp;
            second->actorDataf[7] = temp;
            chfactoryempspell_updateEffectPath(actor, fx, temp);
            chfactoryempspell_spawnEffectParticles(0.2f, 0.2f);
            chfactoryempspell_updateLoopPitch(actor, temp);
            chfactoryempspell_updatePlayerLights(actor, 1.0f);
            if (_sumumbofx_isSizeZero(fx)) {
                _chmrtannoy_playAlarmSound();
                _subaddiedialog_show(actor->marker, 0x1339, 4, actor->position, 0);
                flag_setValueTrue(FLAG3_9DF_UNK);
                _chglowbo_queueSpawn();
                chfactoryempspell_resetLights(actor);
                func_80101FDC(actor, 8);
            }
            break;
        }
        case 8: {
            s32 iter;
            Actor *first = _subaddiefind_findActorByPropId(0x3BA, (s32) &iter);
            void *fx = actor_getAdditionalMem(actor, 0);

            chfactoryempspell_updateEffectPath(actor, fx, first->actorDataf[7]);
            chfactoryempspell_spawnEffectParticles(0.07f, 0.05f);
            chfactoryempspell_updateLights(actor);
            chfactoryempspell_updateLoopPitch(actor, first->actorDataf[7]);
            if (meter_isActive(0)) {
                func_80101FDC(actor, 9);
            }
            break;
        }
        case 9: {
            s32 iter;
            Actor *first = _subaddiefind_findActorByPropId(0x3BA, (s32) &iter);
            void *fx = actor_getAdditionalMem(actor, 0);

            chfactoryempspell_updateEffectPath(actor, fx, first->actorDataf[7]);
            chfactoryempspell_spawnEffectParticles(0.07f, 0.05f);
            chfactoryempspell_updateLights(actor);
            chfactoryempspell_updateLoopPitch(actor, first->actorDataf[7]);
            if (!flag_getValue(FLAG3_A05_UNK) || meter_getCount(0) < 2.0f) {
                ((Struct_factory_empspell_arg0 *) actor)->unk28 = _subaddieaudioloop_freeSource(((Struct_factory_empspell_arg0 *) actor)->unk28);
                _sumumbofx_startFadeOut(fx, 2.0f);
                func_80101FDC(actor, 0xA);
            }
            break;
        }
        case 10: {
            s32 iter;
            Actor *first = _subaddiefind_findActorByPropId(0x3BA, (s32) &iter);
            void *fx = actor_getAdditionalMem(actor, 0);

            chfactoryempspell_updateEffectPath(actor, fx, first->actorDataf[7]);
            chfactoryempspell_updatePlayerLights(actor, first->actorDataf[7]);
            chfactoryempspell_updateLights(actor);
            if (_sumumbofx_isSizeZero(fx)) {
                if (!flag_getValue(FLAG_329_PHYSICAL_GI_WallCrusherTurnedOff)) {
                    chfactoryempspell_spawnEffectParticles(1.0f, 1.0f);
                }
                chfactoryempspell_freeLights(actor);
                chfactoryempspell_freePlayerLights(actor);
                actor->unk64_19 = FALSE;
                func_80101FDC(actor, 0xB);
            }
            break;
        }
        case 11: {
            s32 iter;
            Actor *first = _subaddiefind_findActorByPropId(0x3BA, (s32) &iter);
            Actor *second = _subaddiefind_findNextActorByPropId(0x3BA, &iter);

            _sumumbofx_free(actor, 0);
            func_80101FDC(first, 1);
            func_80101FDC(second, 1);
            first->unk58 = 1.2f;
            second->unk58 = 1.2f;
            _subaddieDll_entrypoint_4(actor, 0);
            flag_setValueFalse(FLAG3_9DE_UNK);
            func_80101FDC(actor, 1);
            break;
        }
    }
}

void _sumumbofx_resetParticles(void *, f32);
void _sumumbofx_completeParticleProgress(void *);
void modelRender_setLighting(s32, s32, s32, s32);
void modelRender_setVertexColors(s32);
void modelRender_setVertexList(s32);
s32 vtxList_getColorList(s16);

s32 chfactoryempspell_eventHandler(Actor *actor, ActorEventId arg1, s32 arg2) {
    Struct_chfactoryempspell_mem *mem;
    s32 i;

    mem = actor_getAdditionalMem(actor, 1);
    switch (arg1) {
        case 0x2E:
            if (((s16 *)&arg2)[0] == 0x1339) {
                chfactoryempspell_startTimer(actor);
            }
            return 1;
        case 0x30:
            if (((s16 *)&arg2)[0] == 0x1339) {
                return 0x2D;
            }
            /* fallthrough */
        case 0xB:
            if (arg2 == 0xA) {
                chfactoryempspell_startTimer(actor);
            }
            return 3;
        case 0x4B:
            _subaddieDll_entrypoint_4(actor, 1);
            func_80101FDC(actor, 2);
            return 1;
        case 0x95: {
            Actor *sp5C;
            Actor *sp58;
            void *fx;
            s32 j;

            flag_setValue(FLAG3_9DE_UNK, flag_getValue(FLAG3_A06_UNK) || flag_getValue(FLAG3_A05_UNK));
            if (flag_getValue(FLAG3_A05_UNK)) {
                sp5C = _subaddiefind_findActorByPropId(0x3BA, (s32)&i);
                sp58 = _subaddiefind_findNextActorByPropId(0x3BA, &i);
                chfactoryempspell_initEffect(actor);
                func_80101FDC(actor, 9);
                func_80101FDC(sp5C, 5);
                func_80101FDC(sp58, 5);
                fx = actor_getAdditionalMem(actor, 0);
                _sumumbofx_startParticleAnimation(fx, 5.0f);
                _sumumbofx_completeParticleProgress(fx);
                _sumumbofx_resetParticles(fx, 10.0f);
                sp5C->actorDataf[7] = 0.0f;
                sp58->actorDataf[7] = 0.0f;
                ((Struct_factory_empspell_arg0 *)actor)->unk28 = 0;
                for (j = 0; j < 3; j++) {
                    mem->unk0[j].unk8 = 0;
                }
                actor->unk5F = 0;
                actor->unk64_19 = TRUE;
                actor->actorDataf[5] = 2.0f;
            } else {
                actor->unk64_19 = FALSE;
                actor->actorDataf[5] = -2.0f;
                func_80101FDC(actor, 1);
            }
            actor->actorDataf[3] = 0.0f;
            for (i = 0; i < 15; i++) {
                mem->unk50[i] = 0;
            }
            return 1;
        }
        case 0x29: {
            ActorMarker *marker = *(ActorMarker **)&arg2;
            s32 j;

            for (j = 0; j < 15; j++) {
                mem->unk50[j] = vtxList_createBuffers(marker, actor->marker->unk14, 1, 1, actor->marker->unk16, 0);
            }
            return 1;
        }
        case 0x2A: {
            s32 j;

            for (j = 0; j < 15; j++) {
                if (mem->unk50[j]) {
                    vtxList_markBuffersForFree(mem->unk50[j]);
                    mem->unk50[j] = 0;
                }
            }
            return 1;
        }
        case 0x1F: {
            s32 temp;
            s16 sp3E = mem->unk50[mem->unk4C];

            temp = vtxList_getVertexBuffer(sp3E, 0);
            modelRender_setVertexList(temp);
            modelRender_setLighting(2, -1, 0, actor->alpha);
            modelRender_setVertexColors(vtxList_getColorList(sp3E));
            return 1;
        }
        case 0xB9:
            actor->actorDataf[5] = 0.0f;
            actor->actorDataf[6] = 1.0f;
            return 1;
        case 0xBA:
            actor->actorDataf[6] = 0;
            return 1;
        default:
            return 0;
    }
}

void chfactoryempspell_updateCurrent(Actor *actor) {
    f32 position[3];
    f32 temp;

    if (actor->actorDataf[6] == 0.0f) {
        character_getCoords(character_getActiveIndex(), position);
        if (actor->unk64_19) {
            timer_reachedValueInc(&actor->actorDataf[5], 2.0f);
        } else {
            timer_reachedValueDec(&actor->actorDataf[5], -2.0f);
        }
        actor->actorDataf[3] += time_getDelta() * actor->actorDataf[5];
        if (actor->actorDataf[3] >= 2.6666667f) {
            actor->actorDataf[3] -= 2.6666667f;
        } else if (actor->actorDataf[3] < 0.0f) {
            actor->actorDataf[3] += 2.6666667f;
        }
        if (position[2] >= 3700.0f && position[2] <= 4300.0f && position[1] < 0.0f && character_isStable(character_getActiveIndex())) {
            temp = actor->actorDataf[5] * 297.49997f;
            ml_vec3f_assign_value(position, temp, func_800138D0(ml_map_f(position[0], -5950.0f, 5950.0f, 0.0f, 1.5f) * 360.0f * 15.0f) * 1.5f * 5.0f, 0.0f);
            character_addVelocityToPosition(character_getActiveIndex(), position);
        }
        position[0] = ml_clamp_f(position[0], -5950.0f, 5950.0f);
        position[1] = -20.0f;
        position[2] = 4000.0f;
        _subaddieaudioloop_update(actor, position, 1, D_80802170_chfactoryempspell);
        _subaddieaudioloop_setPitch(actor, ml_map_f(mlAbsF(actor->actorDataf[5]), 2.0f, 0.0f, 0.55f, 0.4f));
    }
}

void chfactoryempspell_draw(Actor *actor, GraphicsBuffers *gfx) {
    f32 position[3];
    Struct_chfactoryempspell_vec min = D_80802180_chfactoryempspell;
    Struct_chfactoryempspell_vec max = D_8080218C_chfactoryempspell;

    character_getCoords(character_getActiveIndex(), position);
    if (ml_vec3f_within_bounds(min.v, max.v, position)) {
        Struct_chfactoryempspell_mem *mem = actor_getAdditionalMem(actor, 1);
        void *fx = actor_getAdditionalMem(actor, 0);
        Struct_chfactoryempspell_vec spB0 = D_80802198_chfactoryempspell;
        s32 i;
        s32 model;
        f32 angle;

        model = marker_loadModel(actor->marker);
        spB0.v[0] += ml_map_f(actor->actorDataf[3], 0.0f, 2.6666667f, 0.0f, 793.3333f);
        for (i = 0; i < 15; i++) {
            Struct_chfactoryempspell_vec sp98;

            angle = ml_map_f(spB0.v[0], -5950.0f, 5950.0f, 0.0f, 1.5f);
            sp98 = D_808021A4_chfactoryempspell;
            spB0.v[1] = func_800138D0(angle * 360.0f * 15.0f) * 1.5f + -20.0f;
            sp98.v[0] = func_800138D0(angle * 360.0f * 15.0f);
            mem->unk4C = i;
            func_800DF830(1);
            modelRender_setPreDrawCallback(actor_sendOnscreenEvent, actor);
            modelRender_drawModelToBuffer(gfx, spB0.v, sp98.v, 1.0f, NULL, model);
            spB0.v[0] += 793.3333f;
        }
        if (fx) {
            _sumumbofx_drawScreenTint(fx, gfx);
            _sumumbofx_drawParticles(fx, gfx);
        }
        if (actor->unk70_10 == 9) {
            Struct_chfactoryempspell_vec sp8C = D_808021B0_chfactoryempspell;
            f32 sp80[3];

            model = (s32) asset_load(0x8D3);
            for (i = 0; i < 3; i++) {
                ml_vec3f_assign_value(sp80, mem->unk0[i].unk0, ml_map_f(mem->unk0[i].unk10_25, mem->unk0[i].unk10_18, 0.0f, mem->unk0[i].unk4, 1600.0f), 4000.0f);
                sp8C.v[2] = mem->unk0[i].unk10_17 ? 180.0f : 0.0f;
                modelRender_setAppendageVisibility(1, rand_iBounded(1, 4));
                func_800DF830(2);
                modelRender_drawModelToBuffer(gfx, sp80, sp8C.v, 1.5f, NULL, model);
            }
        }
    }
}

void chfactoryempspell_startTimer(Actor *actor) {
    if (actor->unk64_20) {
        func_800CE8D8(0, 45.0f, 0x2D);
        meter_setEmptyCallback(0, (s32) _chfactoryempspell_handleTimerEmpty, (s32) actor->marker);
        func_800CE88C(0, 1);
    } else {
        actor->unk64_20 = TRUE;
    }
}

void chfactoryempspell_handleTimerEmpty(s32 arg0, s32 arg1) {
    if (flag_getValue(FLAG_329_PHYSICAL_GI_WallCrusherTurnedOff) == 0) {
        _chmrtannoy_playAlarmSound();
        func_800C0534(0x133A, 4, 0, 0, 0, 0, 0, 0xA3);
    }
    if (map_getCurrent() != 0x10B) {
        flag_setValueFalse(FLAG3_9DE_UNK);
    }
    flag_setValueFalse(FLAG3_A05_UNK);
}

void chfactoryempspell_updateEffectPath(s32 arg0, void *arg1, f32 arg2) {
    f32 camera[3];
    s32 i;

    camera_getCoords(camera);
    i = camera[0] < 0.0f ? 0 : 1;
    _sumumbofx_updateYawParticles(arg1, 500.0f * arg2, 300.0f, 0, 10, D_8080221C_chfactoryempspell, D_808021BC_chfactoryempspell[i], D_80802228_chfactoryempspell);
    _sumumbofx_updateYawParticles(arg1, 500.0f * arg2, 300.0f, 10, 20, D_8080221C_chfactoryempspell, D_808021D4_chfactoryempspell[i], D_80802228_chfactoryempspell);
    _sumumbofx_updateYawParticles(arg1, 500.0f * arg2, 300.0f, 20, 30, D_8080221C_chfactoryempspell, D_808021EC_chfactoryempspell[i], D_80802234_chfactoryempspell);
    _sumumbofx_updateYawParticles(arg1, 500.0f * arg2, 300.0f, 30, 40, D_8080221C_chfactoryempspell, D_80802204_chfactoryempspell[i], D_80802234_chfactoryempspell);
    _sumumbofx_updateFade(arg1);
}

void chfactoryempspell_spawnEffectParticles(f32 arg0, f32 arg1) {
    f32 position[3];
    f32 temp;
    s32 side;

    camera_getCoords(position);
    side = position[0] < 0.0f ? 0 : 1;
    temp = rand_f();
    if (temp < arg0) {
        particleEmitter_spawnFromCommands(D_808022C8_chfactoryempspell[side], NULL, 1.0f, 1, D_80802240_chfactoryempspell);
    }
    if (temp < arg1) {
        ml_vec3f_assign_value(position, D_808022C8_chfactoryempspell[side][0] + 100.0f, D_808022C8_chfactoryempspell[side][1] - 30.0f, D_808022C8_chfactoryempspell[side][2] - 50.0f);
        particleEmitter_spawnFromCommands(D_808022C8_chfactoryempspell[side], position, 1.0f, 2, D_8080227C_chfactoryempspell);
    }
    temp = rand_f();
    if (temp < arg0) {
        particleEmitter_spawnFromCommands(D_808022E0_chfactoryempspell[side], NULL, 1.0f, 1, D_80802240_chfactoryempspell);
    }
    if (temp < arg1) {
        ml_vec3f_assign_value(position, D_808022E0_chfactoryempspell[side][0] + 100.0f, D_808022E0_chfactoryempspell[side][1] - 30.0f, D_808022E0_chfactoryempspell[side][2] - 50.0f);
        particleEmitter_spawnFromCommands(D_808022E0_chfactoryempspell[side], position, 1.0f, 2, D_8080227C_chfactoryempspell);
    }
    temp = rand_f();
    if (temp < arg0) {
        particleEmitter_spawnFromCommands(D_808022F8_chfactoryempspell[side], NULL, 1.0f, 1, D_80802240_chfactoryempspell);
    }
    if (temp < arg1) {
        ml_vec3f_assign_value(position, D_808022F8_chfactoryempspell[side][0] + 100.0f, D_808022F8_chfactoryempspell[side][1] - 30.0f, D_808022F8_chfactoryempspell[side][2] + 50.0f);
        particleEmitter_spawnFromCommands(D_808022F8_chfactoryempspell[side], position, 1.0f, 2, D_8080227C_chfactoryempspell);
    }
    temp = rand_f();
    if (temp < arg0) {
        particleEmitter_spawnFromCommands(D_80802310_chfactoryempspell[side], NULL, 1.0f, 1, D_80802240_chfactoryempspell);
    }
    if (temp < arg1) {
        ml_vec3f_assign_value(position, D_80802310_chfactoryempspell[side][0] + 100.0f, D_80802310_chfactoryempspell[side][1] - 30.0f, D_80802310_chfactoryempspell[side][2] + 50.0f);
        particleEmitter_spawnFromCommands(D_80802310_chfactoryempspell[side], position, 1.0f, 2, D_8080227C_chfactoryempspell);
    }
}

void chfactoryempspell_resetLights(Actor *actor) {
    s32 i;
    Struct_chfactoryempspell_mem *mem;
    f32 position[3];

    mem = actor_getAdditionalMem(actor, 1);
    for (i = 0; i < 3; i++) {
        mem->unk0[i].unk10_25 = mem->unk0[i].unk10_18 = rand_iBounded(0, 9);
        mem->unk0[i].unk8 = _subaddieaudioloop_freeSource(mem->unk0[i].unk8);
        mem->unk0[i].unk0 = position[0] = rand_fBounded(-2400.0f, 3600.0f);
        mem->unk0[i].unk4 = position[1] = rand_fBounded(200.0f, 1400.0f);
        mem->unk0[i].unk10_17 = rand_iBounded(0, 2);
        mem->unk0[i].unkC = light_createNew();
        light_setNearFar(mem->unk0[i].unkC, 400.0f, 500.0f);
        spawnQueue_bundle_s32_2(mem->unk0[i].unkC, 200, 200, 255);
        light_setFlags(mem->unk0[i].unkC, 1);
        position[2] = 4000.0f;
        light_setPosition(mem->unk0[i].unkC, position);
    }
}

void chfactoryempspell_updateLights(Actor *actor) {
    s32 i;
    Struct_chfactoryempspell_mem *mem;

    mem = actor_getAdditionalMem(actor, 1);
    for (i = 0; i < 3; i++) {
        if (mem->unk0[i].unk10_25-- == 0) {
            mem->unk0[i].unk10_25 = mem->unk0[i].unk10_18 = rand_iBounded(0, 9);
            mem->unk0[i].unk8 = _subaddieaudioloop_freeSource(mem->unk0[i].unk8);
            mem->unk0[i].unk0 = D_80802384_chfactoryempspell[0] = D_80802390_chfactoryempspell[0] = D_8080239C_chfactoryempspell[0] = D_808023A8_chfactoryempspell[0] = rand_fBounded(-2400.0f, 3600.0f);
            mem->unk0[i].unk4 = D_80802384_chfactoryempspell[1] = D_80802390_chfactoryempspell[1] = D_8080239C_chfactoryempspell[1] = D_808023A8_chfactoryempspell[1] = rand_fBounded(200.0f, 1400.0f);
            mem->unk0[i].unk10_17 = rand_iBounded(0, 2);
            particleEmitter_spawnFromCommands(D_80802384_chfactoryempspell, D_80802390_chfactoryempspell, 1.0f, 2, D_80802328_chfactoryempspell);
            particleEmitter_spawnFromCommands(D_8080239C_chfactoryempspell, D_808023A8_chfactoryempspell, 1.0f, 2, D_80802328_chfactoryempspell);
            D_80802384_chfactoryempspell[2] = 4000.0f;
            light_setPosition(mem->unk0[i].unkC, D_80802384_chfactoryempspell);
        } else {
            ml_vec3f_assign_value(D_808023B4_chfactoryempspell, mem->unk0[i].unk0, mem->unk0[i].unk4, 4000.0f);
            light_setPosition(mem->unk0[i].unkC, D_808023B4_chfactoryempspell);
            mem->unk0[i].unk8 = _subaddieaudioloop_setActive(mem->unk0[i].unk8, D_808023B4_chfactoryempspell, 1, D_80802374_chfactoryempspell, actor->unk70_0);
        }
    }
}

void chfactoryempspell_freeLights(Actor *actor) {
    s32 i;
    Struct_chfactoryempspell_mem *mem;
    Struct_chfactoryempspell_entry *entry;

    mem = actor_getAdditionalMem(actor, 1);
    for (i = 0, entry = mem->unk0; i < 3; i++, entry++) {
        if (entry->unkC) {
            light_free(entry->unkC);
        }
        entry->unk8 = _subaddieaudioloop_freeSource(entry->unk8);
        entry->unk10_25 = 0;
    }
}

void chfactoryempspell_initPlayerLights(Actor *actor) {
    Struct_chfactoryempspell_mem *mem;
    s32 i;
    f32 position[3];

    mem = actor_getAdditionalMem(actor, 1);
    for (i = 0; i < 4; i++) {
        character_getCoords(character_getActiveIndex(), position);
        mem->unk3C[i] = light_createNew();
        light_setNearFar(mem->unk3C[i], 300.0f, 400.0f);
        spawnQueue_bundle_s32_2(mem->unk3C[i], 0x50, 0xFF, 0xFF);
        light_setFlags(mem->unk3C[i], 1);
        light_setPosition(mem->unk3C[i], position);
    }
}

void chfactoryempspell_updatePlayerLights(Actor *actor, f32 arg1) {
    Struct_chfactoryempspell_mem *mem;
    f32 sp68[3];
    s32 j;
    f32 sp58[3];
    f32 sp4C[3];
    u32 sp40[3];
    s32 i;
    f32 sp34[2];

    mem = actor_getAdditionalMem(actor, 1);
    switch (actor->unk70_10) {
        case 3:
            character_getCoords(character_getActiveIndex(), sp68);
            sp68[1] += 200.0f;
            for (j = 0; j < 4; j++) {
                light_setPosition(mem->unk3C[j], sp68);
            }
            break;
        case 4:
            character_getCoords(character_getActiveIndex(), sp58);
            ml_vec3f_interpolate(sp4C, sp58, D_808023C0_chfactoryempspell, arg1);
            light_setPosition(mem->unk3C[0], sp4C);
            ml_vec3f_interpolate(sp4C, sp58, D_808023CC_chfactoryempspell, arg1);
            light_setPosition(mem->unk3C[1], sp4C);
            ml_vec3f_interpolate(sp4C, sp58, D_808023D8_chfactoryempspell, arg1);
            light_setPosition(mem->unk3C[2], sp4C);
            ml_vec3f_interpolate(sp4C, sp58, D_808023E4_chfactoryempspell, arg1);
            light_setPosition(mem->unk3C[3], sp4C);
            break;
        case 5:
            light_setPosition(mem->unk3C[0], D_808023C0_chfactoryempspell);
            light_setPosition(mem->unk3C[1], D_808023CC_chfactoryempspell);
            light_setPosition(mem->unk3C[2], D_808023D8_chfactoryempspell);
            light_setPosition(mem->unk3C[3], D_808023E4_chfactoryempspell);
            break;
        case 10:
            ml_lerpColor(sp40, D_808023F0_chfactoryempspell, D_808023FC_chfactoryempspell, arg1);
            sp34[0] = ml_mapNormal_f(arg1, 300.0f, 0.0f);
            sp34[1] = ml_mapNormal_f(arg1, 400.0f, 0.0f);
            for (i = 0; i < 4; i++) {
                light_setRange(mem->unk3C[i], sp34);
                light_setColors(mem->unk3C[i], sp40);
            }
            break;
        case 11:
            break;
    }
}

void chfactoryempspell_freePlayerLights(Actor *actor) {
    Struct_chfactoryempspell_mem *mem;
    s32 i;

    mem = actor_getAdditionalMem(actor, 1);
    for (i = 0; i < 4; i++) {
        light_free(mem->unk3C[i]);
    }
}

void chfactoryempspell_updateLoopPitch(Actor *actor, f32 arg1) {
    ((Struct_factory_empspell_arg0 *) actor)->unk28 = _subaddieaudioloop_setActive(((Struct_factory_empspell_arg0 *) actor)->unk28, actor->position, 1, D_80802408_chfactoryempspell, actor->unk70_0);
    sfxsource_setPitch(((Struct_factory_empspell_arg0 *) actor)->unk28, ml_mapNormal_f(arg1, 1.0f, 0.8f) + rand_f() * 0.1f);
}

void chfactoryempspell_initEffect(Actor *actor) {
    s32 zeros[3];
    s16 text;
    void *fx;

    zeros[0] = 0;
    zeros[1] = 0;
    zeros[2] = 0;
    text = _chmumbopad_getMagicEffectAsset(0xB);
    _sumumbofx_init(actor, 0, 0x28, text);
    fx = actor_getAdditionalMem(actor, 0);
    _sumumbofx_initParticles(fx);
    _sumumbofx_setParticleScale(fx, 0.5f);
    _sumumbofx_setLightParameters(fx, 0x8C, zeros);
    chfactoryempspell_initPlayerLights(actor);
    chfactoryempspell_resetLights(actor);
    _sumumbofx_setSoundFalloff(fx, actor->position, 4000.0f, 5000.0f);
}

void chfactoryempspell_free(Struct_factory_empspell_arg0 *arg0) {
    _subaddieaudioloop_freeActorSource((Actor *) arg0);
    arg0->unk28 = _subaddieaudioloop_freeSource(arg0->unk28);
    chfactoryempspell_freeLights((Actor *) arg0);
    if (arg0->unk82 != 0) {
        _sumumbofx_free((Actor *) arg0, 0);
    }
}

ActorData* chfactoryempspell_getActorData()
{
    return &D_80802414_chfactoryempspell;
}
