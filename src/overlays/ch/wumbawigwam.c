#include "ch/wumbawigwam.h"
#include "gameflags.h"

typedef struct {
    f32 unk0[3];
} Struct_chwumbawigwam_vec3;

extern f32 B_808011C0_chwumbawigwam[5][3];

u32 character_getActiveIndex(void);
f32 actor_getModelRadius(Actor *);
s32 player_isPointInTargetCylinder(s32, s32, s32, s32);
void _gcgoto_movePlayerToYaw(s32, s32, f32);
void _sumumbofx_drawScreenTint(void *, GraphicsBuffers *);
void _sumumbofx_startParticlePulse(void *, f32);
void _sumumbofx_setLightParameters(void *, s32, s32 *);
s32 _sumumbofx_isSizeZero(void *);

void chwumbawigwam_applyState(Actor *arg0, s32 state);

void chwumbawigwam_update(Actor *arg0);
void chwumbawigwam_draw(Actor *arg0, GraphicsBuffers *arg1);
void chwumbawigwam_init(Actor *arg0);
s32 chwumbawigwam_eventHandler(Actor *arg0, ActorEventId arg1, s32 arg2);

Struct_chwumbawigwam_vec3 D_808010E0_chwumbawigwam = { { 0.0f, 4000.0f, 1850.0f } };
s32 D_808010EC_chwumbawigwam[5] = { 0x0013041D, 0x000A0059, 0x00166D60, 0x00010BB8, 0x17700000 };
s32 D_80801100_chwumbawigwam[5] = { 0x0013041E, 0x000A0100, 0x00166D60, 0x00010BB8, 0x17700000 };

s32 D_80801114_chwumbawigwam[17] = {
    0x001D06A0, 0x001BFD44, 0xFDA8002C, 0xFD440000, 0xFD4402BC, 0x000002BC, 0x000E003C, 0x003C0016,
    0x04020027, 0x02BC02BC, 0x03E803E8, 0x002400C0, 0x0100002B, 0x05000600, 0x00040066, 0x00070003,
    0x00000000,
};

s32 D_80801158_chwumbawigwam[5] = { 0x0013041E, 0x000A0100, 0x00010BB8, 0x17700016, 0x6D600000 };

ActorData D_8080116C_chwumbawigwam = {
    /*0x0*/ 0x158,
    /*0x2*/ PROP_28D_WUMBA_WIGWAM,
    /*0x4*/ 0x6F2,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chwumbawigwam_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chwumbawigwam_draw,
    /*0x18*/ 0x7D0,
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
    /*0x34*/ chwumbawigwam_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x402,
    /*0x40*/ chwumbawigwam_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chwumbawigwam_init(Actor *arg0) {
    f32 size;
    f32 height;
    f32 radius;
    s32 pad;
    f32 scale;

    if (map_getCurrent() == 0x112) {
        if (flag_getValue(FLAG_18A_TDL_WIGWAM_ENLARGED) && map_getCurrent() == 0x112) {
            arg0->scale = 2.8f;
        } else {
            arg0->scale = 1.0f;
        }
        scale = actor_getModelRadius(arg0);
        radius = character_includedInTransformMask(character_getActiveIndex(), 0x40000) ? 1.0f : 0.6f;
        height = character_includedInTransformMask(character_getActiveIndex(), 0x40000) ? 40.0f : arg0->scale * 280.0f;
        if (player_isPointInTargetCylinder((s32)arg0->position, radius * scale, height, 0)) {
            chwumbawigwam_applyState(arg0, 2);
        } else {
            chwumbawigwam_applyState(arg0, 3);
        }
        ml_vec3f_assign_value(&arg0->actorDataf[4], 1.0f, 1.0f, 1.0f);
    }
}

void chwumbawigwam_update(Actor *arg0) {
    f32 sp6C[3];
    f32 sp60[3];
    f32 progress;

    switch (arg0->unk70_10) {
        case 1:
            func_80103110(arg0, 0);
            break;
        case 2:
            character_getCoords(character_getActiveIndex(), sp6C);
            if (!ml_isPointInCylinder(arg0->position, actor_getModelRadius(arg0) * (character_includedInTransformMask(character_getActiveIndex(), 0x40000) ? 1.0f : 0.6f), character_includedInTransformMask(character_getActiveIndex(), 0x40000) ? 40.0f : arg0->scale * 280.0f, 0.0f, sp6C)) {
                chwumbawigwam_applyState(arg0, 3);
            }
            break;
        case 3:
            character_getCoords(character_getActiveIndex(), sp60);
            if (ml_isPointInCylinder(arg0->position, actor_getModelRadius(arg0) * (character_includedInTransformMask(character_getActiveIndex(), 0x40000) ? 1.0f : 0.6f), character_includedInTransformMask(character_getActiveIndex(), 0x40000) ? 40.0f : arg0->scale * 280.0f, 0.0f, sp60)) {
                actor_disableMarkerCollision(arg0);
                if (flag_getValue(FLAG_18A_TDL_WIGWAM_ENLARGED) && map_getCurrent() == 0x112) {
                    _gcgoto_movePlayerToYaw(0x122, 1, func_8010CD28(arg0) + 180.0f);
                } else {
                    _gcgoto_movePlayerToYaw(0x11E, 1, func_8010CD28(arg0) + 180.0f);
                }
            }
            break;
        case 4:
            if (flag_getValue(FLAG3_9DE_UNK)) {
                chwumbawigwam_applyState(arg0, 5);
            }
            break;
        case 5:
            _sumumbofx_updateYawParticles(actor_getAdditionalMem(arg0, 1), actor_getModelHeight(arg0), (u16)arg0->unk62 * arg0->scale, 0, 0x28, arg0->position, NULL, NULL);
            _sumumbofx_updateFade(actor_getAdditionalMem(arg0, 1));
            if (_sumumbofx_isSizeZero(actor_getAdditionalMem(arg0, 1))) {
                chwumbawigwam_applyState(arg0, 6);
            }
            break;
        case 6:
            _sumumbofx_updateYawParticles(actor_getAdditionalMem(arg0, 1), actor_getModelHeight(arg0), (u16)arg0->unk62 * arg0->scale, 0, 0x28, arg0->position, NULL, NULL);
            _sumumbofx_updateFade(actor_getAdditionalMem(arg0, 1));
            _sumumbofx_updateParticleProgress(actor_getAdditionalMem(arg0, 1), 0x40400000);
            if (_sumumbofx_isSizeZero(actor_getAdditionalMem(arg0, 1))) {
                if (flag_getValue(FLAG_18A_TDL_WIGWAM_ENLARGED)) {
                    chwumbawigwam_applyState(arg0, 8);
                } else {
                    chwumbawigwam_applyState(arg0, 7);
                }
            }
            break;
        case 7:
            if (_sumumbofx_getSize(actor_getAdditionalMem(arg0, 1)) > 2.5f) {
                if (!arg0->unk64_19) {
                    _subaddieaudioquick_playSound(arg0, arg0->position, D_808010EC_chwumbawigwam);
                    arg0->unk64_19 = TRUE;
                }
                arg0->actorDataf[6] = arg0->actorDataf[5] = arg0->actorDataf[4] = ml_mapEaseInOut_f(_sumumbofx_getSize(actor_getAdditionalMem(arg0, 1)), 4.0f, 2.5f, 1.0f, 2.0f);
            } else {
                progress = ml_map_f(_sumumbofx_getSize(actor_getAdditionalMem(arg0, 1)), 2.5f, 0.0f, 1.0f, 0.0f);
                if (!arg0->unk64_20) {
                    _subaddieaudioquick_playSound(arg0, arg0->position, D_80801100_chwumbawigwam);
                    arg0->unk64_20 = TRUE;
                }
                arg0->actorDataf[4] = func_800138D0(progress * 3.0f * 360.0f) * progress + 1.0f;
                arg0->actorDataf[5] = func_800138D0(progress * 5.0f * 360.0f) * progress + 1.0f;
                arg0->actorDataf[6] = arg0->actorDataf[4];
                arg0->scale = ml_mapEaseInOut_f(_sumumbofx_getSize(actor_getAdditionalMem(arg0, 1)), 2.5f, 0.0f, 1.0f, 2.8f);
            }
            _sumumbofx_updateYawParticles(actor_getAdditionalMem(arg0, 1), actor_getModelHeight(arg0) * arg0->actorDataf[5], ml_max_f(arg0->actorDataf[4], arg0->actorDataf[6]) * ((u16)arg0->unk62 * arg0->scale), 0, 0x28, arg0->position, NULL, NULL);
            _sumumbofx_updateFade(actor_getAdditionalMem(arg0, 1));
            if (_sumumbofx_isSizeZero(actor_getAdditionalMem(arg0, 1))) {
                chwumbawigwam_applyState(arg0, 9);
            }
            if (_sumumbofx_getSize(actor_getAdditionalMem(arg0, 1)) <= 2.0f && !arg0->unk74_29) {
                Struct_chwumbawigwam_vec3 position = D_808010E0_chwumbawigwam;

                particleEmitter_spawnFromCommands(position.unk0, position.unk0, 1.0f, 0xF, D_80801114_chwumbawigwam);
                sfxsource_playPackedAtPosition(0x7FFB5BF2, position.unk0, 0x1F4003E8);
                arg0->unk74_29 = TRUE;
            }
            break;
        case 8: {
            f32 shrink;

            shrink = ml_map_f(_sumumbofx_getSize(actor_getAdditionalMem(arg0, 1)), 4.0f, 0.0f, 1.0f, 0.0f);
            if (!arg0->unk64_20) {
                _subaddieaudioquick_playSound(arg0, arg0->position, D_80801158_chwumbawigwam);
                arg0->unk64_20 = TRUE;
            }
            arg0->actorDataf[4] = func_80013970(shrink * 6.0f * 360.0f) * (shrink * 0.5f) + 1.0f;
            arg0->actorDataf[5] = func_80013970(shrink * 7.0f * 360.0f) * (shrink * 0.5f) + 1.0f;
            arg0->actorDataf[6] = arg0->actorDataf[4];
            arg0->scale = ml_mapEaseInOut_f(_sumumbofx_getSize(actor_getAdditionalMem(arg0, 1)), 4.0f, 2.5f, 2.8f, 1.0f);
            _sumumbofx_updateYawParticles(actor_getAdditionalMem(arg0, 1), actor_getModelHeight(arg0) * arg0->actorDataf[5], ml_max_f(arg0->actorDataf[4], arg0->actorDataf[6]) * ((u16)arg0->unk62 * arg0->scale), 0, 0x28, arg0->position, NULL, NULL);
            _sumumbofx_updateFade(actor_getAdditionalMem(arg0, 1));
            if (_sumumbofx_isSizeZero(actor_getAdditionalMem(arg0, 1))) {
                chwumbawigwam_applyState(arg0, 9);
            }
            break;
        }
        case 9:
            _sumumbofx_updateYawParticles(actor_getAdditionalMem(arg0, 1), actor_getModelHeight(arg0), (u16)arg0->unk62 * arg0->scale, 0, 0x28, arg0->position, NULL, NULL);
            _sumumbofx_updateFade(actor_getAdditionalMem(arg0, 1));
            if (_sumumbofx_isSizeZero(actor_getAdditionalMem(arg0, 1))) {
                chwumbawigwam_applyState(arg0, 0xA);
            }
            break;
        case 10:
            chwumbawigwam_applyState(arg0, 3);
            break;
    }
}

void chwumbawigwam_applyState(Actor *arg0, s32 state) {
    switch (state) {
        case 4:
            _subaddieDll_entrypoint_4(arg0, 1);
            arg0->unk64_20 = FALSE;
            arg0->unk64_19 = FALSE;
            arg0->unk74_29 = FALSE;
            actor_setDrawListBit(arg0, 2);
            break;
        case 5: {
            s32 sp34[3];
            s32 pad;

            sp34[0] = 0;
            sp34[1] = 0;
            sp34[2] = 0;
            _sumumbofx_init(arg0, 1, 0x28, _chmumbopad_getMagicEffectAsset(9));
            _sumumbofx_initParticles(actor_getAdditionalMem(arg0, 1));
            _sumumbofx_setLightParameters(actor_getAdditionalMem(arg0, 1), 0x7D, sp34);
            _sumumbofx_setParticleScale(actor_getAdditionalMem(arg0, 1), flag_getValue(FLAG_18A_TDL_WIGWAM_ENLARGED) ? 1.5f : 1.5f);
            _sumumbofx_startFadeIn(actor_getAdditionalMem(arg0, 1), 3.0f);
            event_sendToActorsOfType(0x2B0, 0xBB, 9);
            _capod_entrypoint_13(arg0->marker, NULL, 0xE, 0x210);
            flag_setValueTrue(FLAG_57D_MAGIC_ENLARGE_WUMBAS_WIGWAM);
            break;
        }
        case 6:
            _sumumbofx_startParticlePulse(actor_getAdditionalMem(arg0, 1), 3.0f);
            break;
        case 7:
            _sumumbofx_startParticleAnimation(actor_getAdditionalMem(arg0, 1), 4.0f);
            flag_setValueTrue(FLAG_18A_TDL_WIGWAM_ENLARGED);
            break;
        case 8:
            _sumumbofx_startParticleAnimation(actor_getAdditionalMem(arg0, 1), 4.0f);
            flag_setValueFalse(FLAG_18A_TDL_WIGWAM_ENLARGED);
            break;
        case 9:
            _sumumbofx_startFadeOut(actor_getAdditionalMem(arg0, 1), 3.0f);
            if (flag_getValue(FLAG_18A_TDL_WIGWAM_ENLARGED)) {
                arg0->scale = 2.8f;
            } else {
                arg0->scale = 1.0f;
            }
            arg0->actorDataf[6] = arg0->actorDataf[5] = arg0->actorDataf[4] = 1.0f;
            _chglowbo_queueSpawn();
            break;
        case 10:
            _sumumbofx_free(arg0, 1);
            actor_setDrawListBit(arg0, 0);
            flag_setValueTrue(FLAG3_9DF_UNK);
            _subaddieDll_entrypoint_4(arg0, 0);
            break;
    }
    func_80101FDC(arg0, state);
}

void chwumbawigwam_draw(Actor *arg0, GraphicsBuffers *arg1) {
    s32 i;
    s32 alpha;

    if (actor_getAdditionalMem(arg0, 1)) {
        _sumumbofx_drawScreenTint(actor_getAdditionalMem(arg0, 1), arg1);
    }
    if (arg0->unk70_10 == 7 || arg0->unk70_10 == 8) {
        for (i = 4; i > 0; i--) {
            ml_vec3f_copy(B_808011C0_chwumbawigwam[i], B_808011C0_chwumbawigwam[i - 1]);
            if (B_808011C0_chwumbawigwam[i][0] != 0.0f && B_808011C0_chwumbawigwam[i][1] != 0.0f && B_808011C0_chwumbawigwam[i][2] != 0.0f) {
                alpha = 0xA0 - i * 0x1E;
                modelRender_setAxisScale(B_808011C0_chwumbawigwam[i][0], B_808011C0_chwumbawigwam[i][1], B_808011C0_chwumbawigwam[i][2]);
                _subaddiefade_setAlpha(arg0, alpha);
                arg0->unk7A_14 = 2;
                func_80101870(arg0, arg1);
            }
        }
        ml_vec3f_copy(B_808011C0_chwumbawigwam[0], &arg0->actorDataf[4]);
        if (arg0->actorDataf[4] != 0.0f && arg0->actorDataf[5] != 0.0f && arg0->actorDataf[6] != 0.0f) {
            modelRender_setAxisScale(arg0->actorDataf[4], arg0->actorDataf[5], arg0->actorDataf[6]);
        }
        arg0->unk7A_14 = 1;
    }
    _subaddiefade_setAlpha(arg0, 0xFF);
    func_80101870(arg0, arg1);
    if (actor_getAdditionalMem(arg0, 1)) {
        _sumumbofx_drawParticles(actor_getAdditionalMem(arg0, 1), arg1);
    }
}

s32 chwumbawigwam_eventHandler(Actor *arg0, ActorEventId arg1, s32 arg2) {
    switch (arg1) {
        case 0x4B:
            if (arg2 == 9 && (s32)arg0->unk70_10 < 5) {
                chwumbawigwam_applyState(arg0, 4);
                return 1;
            }
            return 0;
        case 0x2E:
            return 1;
        case 0xB:
            flag_setValueFalse(FLAG3_9DE_UNK);
            return 3;
        default:
            return 0;
    }
}

ActorData* chwumbawigwam_getActorData()
{
    return &D_8080116C_chwumbawigwam;
}
