#include "common.h"
#include "gameflags.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chdinofamilysmall_eh_arg2;

typedef struct {
    f32 duration;
    u16 animId;
    u16 unk6;
} Struct_chdinofamilysmall_anim;

extern f32 B_80800F70_chdinofamilysmall[5][3];

void _capod_entrypoint_13(ActorMarker *, ActorMarker *, u32, u32);
void _capod_entrypoint_14(void);
void _chdinofamilyfx_updateEffects(Actor *);
void _chglowbo_queueSpawn(void);
s16 _chmumbopad_getMagicEffectAsset(s32);
void _gcdialogcamera_setScaledView(f32 *, f32);
void _gcdialogcamera_setFocusPosition(f32 *);
s32 _glcutDll_isSpecialCutsceneActive(void);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
s32 _subaddiedialog_isPlayerPressingButton(f32 *, s32, s32);
s32 _subaddiedialog_show(ActorMarker *, u32, u32, f32 *, u32);
void _sudeflect_updateCylinderCollisions(f32 *, f32, f32, f32, s32);
void _sumumbofx_init(Actor *, s32, s32, s16);
void _sumumbofx_free(Actor *, s32);
void _sumumbofx_initParticles(void *);
s32 _sumumbofx_updateParticleProgress(void *, f32);
void _sumumbofx_updatePitchYawParticles(void *, f32, s32, s32, f32 *, f32 *, f32 *);
void _sumumbofx_drawParticles(void *, GraphicsBuffers *);
void _sumumbofx_drawScreenTint(void *, GraphicsBuffers *);
void _sumumbofx_updateFade(void *);
void _sumumbofx_startFadeIn(void *, f32);
void _sumumbofx_startFadeOut(void *, f32);
void _sumumbofx_startParticleAnimation(void *, f32);
void _sumumbofx_startParticlePulse(void *, f32);
void _sumumbofx_setFadeDuration(void *, f32);
f32 _sumumbofx_getSize(void *);
void _sumumbofx_setParticleScale(void *, f32);
void _sumumbofx_setLightParameters(void *, s32, s32 *);
f32 _sumumbofx_getFadeProgress(void *);
s32 _sumumbofx_isSizeZero(void *);
void *actor_getAdditionalMem(Actor *, u32);
void *asset_load(s32);
s32 event_sendToActorsOfType(s32, s32, s32);
s32 flag_getValue(s32);
void flag_setValueFalse(s32);
void flag_setValueTrue(s32);
f32 func_800138D0(f32);
f32 func_80013970(f32);
void sfxsource_playAtPositionUnfiltered(s32, f32, u32, f32 *, f32, f32);
void *modelRender_drawModelToBuffer(GraphicsBuffers *, f32 *, f32 *, f32, f32 *, s32);
void modelRender_setEnvAlpha(s32);
void modelRender_setAxisScale(f32, f32, f32);
void func_800DF830(s32);
s32 func_800E1610(s32, f32, f32, f32 *);
f32 ml_mapEaseInOut_f(f32, f32, f32, f32, f32);
void actor_preDraw(Actor *);
void actor_drawWithOnscreenEvent(Actor *, GraphicsBuffers *);
void func_80101FDC(Actor *, u32);
void func_80102424(Actor *, s32);
void actor_getCenterPosition(Actor *, f32 *);
f32 actor_getModelRadius(Actor *);
void actor_setDrawListBit(Actor *, s32);
f32 ml_map_f(f32, f32, f32, f32, f32);
void ml_vec3f_assign_value(f32 *, f32, f32, f32);
void ml_vec3f_copy(f32 *, f32 *);
void modelRender_setAppendageVisibility(s32, s32);

void chdinofamilysmall_setState(Actor *arg0, s32 state);

void chdinofamilysmall_update(Actor *arg0);
void func_80105834(Actor *);
void chdinofamilysmall_draw(Actor *arg0, GraphicsBuffers *arg1);
void chdinofamilysmall_init(Actor *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chdinofamilysmall_eventHandler(Actor *this, s32 event, Struct_chdinofamilysmall_eh_arg2 arg2);

Struct_chdinofamilysmall_anim D_80800E90_chdinofamilysmall[11] = {
    { 0.0f, 0, 0 },
    { 5.0f, 333, 1 },
    { 5.0f, 333, 1 },
    { 5.0f, 333, 1 },
    { 5.0f, 333, 1 },
    { 5.0f, 333, 1 },
    { 5.0f, 333, 1 },
    { 2.2f, 1016, 65 },
    { 2.2f, 1016, 1 },
    { 2.2f, 1016, 1 },
    { 2.2f, 1016, 1 },
};

s32 D_80800EE8_chdinofamilysmall[5] = { 0x0013041D, 0x000A0080, 0x00166D60, 0x00010BB8, 0x17700000 };
s32 D_80800EFC_chdinofamilysmall[5] = { 0x0013041E, 0x000A0100, 0x00166D60, 0x00010BB8, 0x17700000 };
f32 D_80800F10_chdinofamilysmall[4] = { 200.0f, 100.0f, 200.0f, 100.0f };

ActorData D_80800F20_chdinofamilysmall = {
    /*0x0*/ 0x12A,
    /*0x2*/ 0x292,
    /*0x4*/ 0x89A,
    /*0x6*/ 2,
    /*0x8*/ D_80800E90_chdinofamilysmall,
    /*0xC*/ chdinofamilysmall_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chdinofamilysmall_draw,
    /*0x18*/ 0x1388,
    /*0x1A*/ 0,
    /*0x1C*/ 2.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x80,
    /*0x26*/ 0x100,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chdinofamilysmall_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x5406,
    /*0x40*/ chdinofamilysmall_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chdinofamilysmall_init(Actor *arg0) {
    if (_glcutDll_isSpecialCutsceneActive() != 0) {
        chdinofamilysmall_setState(arg0, 0xA);
    } else if (flag_getValue(FLAG_15F_UNK) == 0) {
        chdinofamilysmall_setState(arg0, 1);
    } else {
        chdinofamilysmall_setState(arg0, 9);
    }
    arg0->actorDataf[7] = arg0->position[1];
    ml_vec3f_assign_value(&arg0->actorDataf[4], 1.0f, 1.0f, 1.0f);
}

void chdinofamilysmall_update(Actor *arg0) {
    f32 sp84[3];
    f32 sp78[3];
    f32 sp6C[3];
    f32 sp60[3];
    f32 progress;
    f32 sp50[3];
    f32 timeLeft;

    switch (arg0->unk70_10) {
        case 1:
            if (_subaddiedialog_isPlayerPressingButton(arg0->position, 0x258, 0) != 0) {
                _subaddiedialog_show(arg0->marker, 0x17CB, 0xF, arg0->position, 0x39);
            }
            _sudeflect_updateCylinderCollisions(arg0->position, arg0->scale * 235.0f, 0.0f, arg0->scale * 179.0f, 0x1E);
            _chdinofamilyfx_updateEffects(arg0);
            break;
        case 2:
            if (flag_getValue(FLAG3_9DE_UNK)) {
                chdinofamilysmall_setState(arg0, 3);
            }
            _chdinofamilyfx_updateEffects(arg0);
            break;
        case 3:
            actor_getCenterPosition(arg0, sp84);
            _sumumbofx_updatePitchYawParticles(actor_getAdditionalMem(arg0, 1), actor_getModelRadius(arg0), 0, 0x28, sp84, NULL, NULL);
            _sumumbofx_updateFade(actor_getAdditionalMem(arg0, 1));
            if (_sumumbofx_isSizeZero(actor_getAdditionalMem(arg0, 1))) {
                chdinofamilysmall_setState(arg0, 4);
            }
            _chdinofamilyfx_updateEffects(arg0);
            break;
        case 4:
            actor_getCenterPosition(arg0, sp78);
            _sumumbofx_updatePitchYawParticles(actor_getAdditionalMem(arg0, 1), actor_getModelRadius(arg0), 0, 0x28, sp78, NULL, NULL);
            _sumumbofx_updateFade(actor_getAdditionalMem(arg0, 1));
            _sumumbofx_updateParticleProgress(actor_getAdditionalMem(arg0, 1), 2.0f);
            if (_sumumbofx_isSizeZero(actor_getAdditionalMem(arg0, 1))) {
                chdinofamilysmall_setState(arg0, 5);
            }
            break;
        case 5:
            actor_getCenterPosition(arg0, sp6C);
            _sumumbofx_updatePitchYawParticles(actor_getAdditionalMem(arg0, 1), actor_getModelRadius(arg0), 0, 0x28, sp6C, NULL, NULL);
            _sumumbofx_updateFade(actor_getAdditionalMem(arg0, 1));
            arg0->position[1] = arg0->actorDataf[7] + ml_mapEaseInOut_f(_sumumbofx_getFadeProgress(actor_getAdditionalMem(arg0, 1)), 0.0f, 1.0f, 0.0f, 800.0f);
            if (_sumumbofx_isSizeZero(actor_getAdditionalMem(arg0, 1))) {
                chdinofamilysmall_setState(arg0, 6);
            }
            break;
        case 6:
            actor_getCenterPosition(arg0, sp60);
            if (_sumumbofx_getSize(actor_getAdditionalMem(arg0, 1)) > 2.0f) {
                if (!arg0->unk64_20) {
                    _subaddieaudioquick_playSound(arg0, arg0->position, D_80800EE8_chdinofamilysmall);
                    arg0->unk64_20 = TRUE;
                }
                arg0->scale = ml_mapEaseInOut_f(_sumumbofx_getSize(actor_getAdditionalMem(arg0, 1)), 4.0f, 2.0f, 0.5f, 0.50f);
                arg0->actorDataf[6] = arg0->actorDataf[5] = arg0->actorDataf[4] = ml_mapEaseInOut_f(_sumumbofx_getSize(actor_getAdditionalMem(arg0, 1)), 4.0f, 2.0f, 1.0f, 2.0f);
            } else {
                progress = ml_map_f(_sumumbofx_getSize(actor_getAdditionalMem(arg0, 1)), 2.0f, 0.0f, 1.0f, 0.0f);
                if (!arg0->unk64_19) {
                    _subaddieaudioquick_playSound(arg0, arg0->position, D_80800EFC_chdinofamilysmall);
                    arg0->unk64_19 = TRUE;
                }
                arg0->scale = ml_mapEaseInOut_f(_sumumbofx_getSize(actor_getAdditionalMem(arg0, 1)), 2.0f, 0.0f, 0.5f, 1.0f);
                arg0->actorDataf[4] = func_800138D0(progress * 3.0f * 360.0f) * progress + 1.0f;
                arg0->actorDataf[5] = func_800138D0(progress * 5.0f * 360.0f) * progress + 1.0f;
                arg0->actorDataf[6] = func_800138D0(progress * 4.0f * 360.0f) * progress + 1.0f;
            }
            _sumumbofx_updatePitchYawParticles(actor_getAdditionalMem(arg0, 1), actor_getModelRadius(arg0) * (func_80013970(_sumumbofx_getFadeProgress(actor_getAdditionalMem(arg0, 1)) * 180.0f) * 2.0f + 1.0f), 0, 0x28, sp60, NULL, NULL);
            _sumumbofx_updateFade(actor_getAdditionalMem(arg0, 1));
            if (_sumumbofx_isSizeZero(actor_getAdditionalMem(arg0, 1))) {
                chdinofamilysmall_setState(arg0, 7);
            }
            break;
        case 7:
            actor_getCenterPosition(arg0, sp50);
            _sumumbofx_updatePitchYawParticles(actor_getAdditionalMem(arg0, 1), actor_getModelRadius(arg0), 0, 0x28, sp50, NULL, NULL);
            _sumumbofx_updateFade(actor_getAdditionalMem(arg0, 1));
            timeLeft = _sumumbofx_getSize(actor_getAdditionalMem(arg0, 1));
            if (timeLeft <= 1.35f + 0.3f && timeLeft >= 1.35f - 0.3f) {
                arg0->position[1] = arg0->actorDataf[7] + func_800138D0(ml_map_f(timeLeft, 1.35f + 0.3f, 1.35f - 0.3f, 0.0f, 90.0f)) * 800.0f;
            } else if (timeLeft < 1.35f - 0.3f && !arg0->unk74_30) {
                sfxsource_playAtPositionUnfiltered(0x416, 0.9f, 0x55F0, arg0->position, 100.0f, 2500.0f);
                arg0->unk74_30 = TRUE;
                func_800E1610(3, 100.0f, 0.6f, arg0->position);
                arg0->position[1] = arg0->actorDataf[7];
            }
            if (timeLeft <= 0.0f) {
                chdinofamilysmall_setState(arg0, 8);
            }
            break;
        case 8:
            chdinofamilysmall_setState(arg0, 9);
            break;
        case 9:
            if (_subaddiedialog_isPlayerPressingButton(arg0->position, 0x258, 0) != 0) {
                _subaddiedialog_show(arg0->marker, 0x17CC, 0xF, arg0->position, 0x39);
            }
            _sudeflect_updateCylinderCollisions(arg0->position, arg0->scale * 235.0f, 0.0f, arg0->scale * 179.0f, 0x1E);
            _chdinofamilyfx_updateEffects(arg0);
            break;
        case 10:
            _chdinofamilyfx_updateEffects(arg0);
            break;
    }
}

void chdinofamilysmall_setState(Actor *arg0, s32 state) {
    switch (state) {
        case 1:
            arg0->scale = 0.5f;
            break;
        case 3: {
            s32 sp2C[3];

            sp2C[0] = 0;
            sp2C[1] = 0;
            sp2C[2] = 0;
            _sumumbofx_init(arg0, 1, 0x28, _chmumbopad_getMagicEffectAsset(7));
            _sumumbofx_initParticles(actor_getAdditionalMem(arg0, 1));
            _sumumbofx_setLightParameters(actor_getAdditionalMem(arg0, 1), 0x7D, sp2C);
            _sumumbofx_setParticleScale(actor_getAdditionalMem(arg0, 1), 0.2f);
            _sumumbofx_startFadeIn(actor_getAdditionalMem(arg0, 1), 3.0f);
            _capod_entrypoint_13(arg0->marker, NULL, 0x15, 0x210);
            actor_setDrawListBit(arg0, 2);
            break;
        }
        case 4:
            _sumumbofx_startParticlePulse(actor_getAdditionalMem(arg0, 1), 2.0f);
            _chglowbo_queueSpawn();
            break;
        case 5:
            _sumumbofx_startParticleAnimation(actor_getAdditionalMem(arg0, 1), 3.0f);
            break;
        case 6:
            arg0->unk64_19 = FALSE;
            arg0->unk64_20 = FALSE;
            _sumumbofx_setFadeDuration(actor_getAdditionalMem(arg0, 1), 4.0f);
            arg0->position[1] = arg0->actorDataf[7] + 800.0f;
            break;
        case 7:
            arg0->unk74_30 = FALSE;
            _sumumbofx_startFadeOut(actor_getAdditionalMem(arg0, 1), 3.0f);
            arg0->unk74_0 = 0;
            arg0->scale = 1.0f;
            break;
        case 8:
            _sumumbofx_free(arg0, 1);
            actor_setDrawListBit(arg0, 0);
            arg0->position[1] = arg0->actorDataf[7];
            flag_setValueFalse(FLAG3_9DE_UNK);
            flag_setValueTrue(FLAG3_9DF_UNK);
            flag_setValueTrue(FLAG_15F_UNK);
            break;
        case 9:
        case 10:
            arg0->scale = 1.0f;
            break;
    }
    func_80102424(arg0, state);
}

s32 chdinofamilysmall_eventHandler(Actor *this, s32 event, Struct_chdinofamilysmall_eh_arg2 arg2) {
    switch (event) {
        case 0xB:
            _capod_entrypoint_14();
            event_sendToActorsOfType(0x290, 0x33, 1);
            return 4;
        case 0x4B:
            func_80101FDC(this, 2);
            return 1;
        case 0x52:
            _gcdialogcamera_setFocusPosition(this->position);
            _gcdialogcamera_setScaledView(D_80800F10_chdinofamilysmall, this->scale);
            return 3;
        case 0x1F:
            actor_preDraw(this);
            if (D_80800E90_chdinofamilysmall[this->unk70_10].animId == 0x14D) {
                modelRender_setAppendageVisibility(3, 1);
            } else {
                modelRender_setAppendageVisibility(1, 0);
                modelRender_setAppendageVisibility(2, 1);
                modelRender_setAppendageVisibility(3, 2);
            }
            return 1;
    }
    return 0;
}

void chdinofamilysmall_draw(Actor *arg0, GraphicsBuffers *arg1) {
    s32 i;
    s32 alpha;

    if (actor_getAdditionalMem(arg0, 1)) {
        _sumumbofx_drawScreenTint(actor_getAdditionalMem(arg0, 1), arg1);
    }
    if (arg0->unk70_10 == 6) {
        actor_preDraw(arg0);
        for (i = 4; i > 0; i--) {
            ml_vec3f_copy(B_80800F70_chdinofamilysmall[i], B_80800F70_chdinofamilysmall[i - 1]);
            if (B_80800F70_chdinofamilysmall[i][0] != 0.0f && B_80800F70_chdinofamilysmall[i][1] != 0.0f && B_80800F70_chdinofamilysmall[i][2] != 0.0f) {
                alpha = 0xA0 - i * 0x1E;
                modelRender_setAppendageVisibility(3, 1);
                modelRender_setAxisScale(B_80800F70_chdinofamilysmall[i][0], B_80800F70_chdinofamilysmall[i][1], B_80800F70_chdinofamilysmall[i][2]);
                modelRender_setEnvAlpha(alpha);
                func_800DF830(2);
                modelRender_drawModelToBuffer(arg1, arg0->position, arg0->rotation, arg0->scale, NULL, asset_load(arg0->marker->unk14));
            }
        }
        ml_vec3f_copy(B_80800F70_chdinofamilysmall[0], &arg0->actorDataf[4]);
        if (arg0->actorDataf[4] != 0.0f && arg0->actorDataf[5] != 0.0f && arg0->actorDataf[6] != 0.0f) {
            modelRender_setAxisScale(arg0->actorDataf[4], arg0->actorDataf[5], arg0->actorDataf[6]);
        }
    }
    actor_drawWithOnscreenEvent(arg0, arg1);
    if (actor_getAdditionalMem(arg0, 1)) {
        _sumumbofx_drawParticles(actor_getAdditionalMem(arg0, 1), arg1);
    }
}

ActorData* chdinofamilysmall_getActorData()
{
    return &D_80800F20_chdinofamilysmall;
}
