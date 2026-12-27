#include "common.h"
#include "gameflags.h"

typedef struct {
    f32 time;
    f32 speed;
    u8 effects;
    f32 pitch;
} Struct_choildrill_Key;

void *asset_load(s32);
void actor_mark_delete(Actor *);
s32 actor_enableCollision(Actor *);
u32 character_getActiveIndex(void);
f32 func_80013970(f32);
s32 main_getFrameCountBits(s32);
void func_80102424(Actor *, s32);
s32 actor_getBoneOverrides(ActorMarker *, u32);
void func_80103110(Actor *, u32);
s32 func_80103140(Actor *, u32, u16);
void actor_getCenterPosition(Actor *, f32 *);
void func_80108B04(Actor *, u32);
void actor_disableMarkerCollision(Actor *);
void particleEmitter_setMinHeight(s32, s16);
void particleEmitter_setPositionCallback(s32, void *);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
s32 particleEmitter_spawnFromCommands(f32 *, f32 *, f32, s32, s32 *);
s32 mapModel_checkFloorCollision(f32[3], f32[3], f32[3], s32);
void gcsfx_playPacked(u32);
void sfxsource_playPackedAtPosition(u32, f32 *, u32);
f32 collision_getFloorHeight(f32 *, f32, f32, s32);
void *modelRender_drawModelToBuffer(GraphicsBuffers *, f32 *, f32 *, f32, f32 *, s32);
void func_800DF830(s32);
void boneList_addRotation(s32, u8, f32, f32, f32, f32);
void ml_getOffsetFromPitchYaw(f32[3], f32, f32, f32);
s32 character_isLargeSnowball(s32);
void func_800FC6B0(s32);
f32 ml_map_f(f32, f32, f32, f32, f32);
f32 ml_normalizeAngle_f(f32);
void ml_translateAngleDist_3D(f32[3], f32, f32, f32);
void ml_vec3f_add(f32[3], f32[3]);
void ml_vec3f_assign_value(f32 *, f32, f32, f32);
void ml_vec3f_copy(f32[3], f32[3]);
void ml_vec3f_interpolate(f32 *, f32 *, f32 *, f32);
f32 rand_f(void);
f32 rand_fBounded(f32, f32);
f32 time_getDelta(void);
s32 timer_reachedValueInc(f32 *, f32);
s32 timer_reachedZero_dupe(f32 *);
void _capod_entrypoint_13(ActorMarker *, ActorMarker *, u32, u32);
void _chjigsawcollect_spawn(Actor **, s32, s32);
void _choildrill_spawnParticles(void);
s32 _chswitch_initWithAnimation(Actor *, enum flag_e);
void _chswitch_entrypoint_9(Actor *);
s32 _chswitch_actor33F_eventHandler(Actor *, s32, s32);
void _fxtwinkle_spawnGold(f32 *);
void _fxtwinkle_spawnAlternate(f32[3], s32);
void _glcutDll_startCutscene(s32, u32);
void _subaddieaudioloop_setPitch(Actor *, f32);
void _subaddieaudioloop_freeActorSource(Actor *);
s32 _subaddieaudioloop_update(Actor *, f32 *, u32, u32 *);
s32 _subaddiedialog_show(ActorMarker *, u32, u32, f32 *, u32);
s32 _subaddieskeleton_getBonePosition(Actor *, s32, f32[3]);

void choildrill_updateSound(Actor *arg0, f32 arg1, s32 arg2);
void choildrill_spawnParticles(s32 arg0, f32 *arg1);
void choildrill_spawnGroundParticles(f32 *pos);
void choildrill_spawnTimedParticles(Actor *arg0);
void choildrill_setState(Actor *arg0, s32 arg1);
void choildrill_enableCollision(Actor *arg0);
void choildrill_updateAnimationEffects(Actor *arg0, u8 arg1, f32 arg2);
ActorData *choildrill_actor484_getActorData(void);
ActorData *choildrill_actor485_getActorData(void);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_choildrill_Anim;

void choildrill_update(Actor *arg0);
void func_80105834(Actor *);
void choildrill_actor484_draw(Actor *arg0, GraphicsBuffers *arg1);
void *func_80108ED0();
void choildrill_init(Actor *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 choildrill_eventHandler(Actor *arg0, s32 event, s32 arg2);
void _chswitch_update(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void choildrill_actor485_init(Actor *arg0);
s32 choildrill_actor485_eventHandler(Actor *arg0, s32 event, s32 arg2);

Struct_choildrill_Anim D_808012B0_choildrill[10] = {
    { 0.0f, 0, 0 },
    { 0.0f, 0, 0 },
    { 1.0f, 0x4A, 0 },
    { 1.0f, 0x4A, 0 },
    { 1.0f, 0x4A, 0 },
    { 1.0f, 0x4A, 0 },
    { 1.0f, 0x4A, 0 },
    { 1.0f, 0x4A, 0 },
    { 1.0f, 0x4A, 0 },
    { 1.0f, 0x4A, 0 },
};

Vec3f D_80801300_choildrill = { { -6460.0f, 0.0f, 1777.0f } };

Struct_choildrill_Key D_8080130C_choildrill[8] = {
    { 0.0f, 0.0f, 0, 0.0f },
    { 2.0f, 0.0f, 1, 0.0f },
    { 6.0f, 0.0f, 5, 1.1f },
    { 6.5f, 0.3f, 5, 1.1f },
    { 7.0f, 0.1f, 5, 1.1f },
    { 9.0f, 0.4f, 1, 0.0f },
    { 18.0f, 1.0f, 1, 0.0f },
    { -1.0f, 0.0f, 0, 0.0f },
};

u32 D_8080138C_choildrill[3] = { 0x001304B4, 0x000103E8, 0x27100000 };

s32 D_80801398_choildrill[14] = {
    0x001D09DC, 0x00180000, 0x00131400, 0x1E00001B, 0x012C020D, 0x000D001E, 0x001F5A5A, 0x5A000016,
    0x12000025, 0x05000700, 0x0015004F, 0x0099002B, 0x02820300, 0x00000000,
};

f32 D_808013D0_choildrill[3] = { -5260.0f, 3600.0f, 4510.0f };

s32 D_808013DC_choildrill[10] = {
    0x001D09DB, 0x00161001, 0x002B0200, 0x03000015, 0x004000C0, 0x00220100, 0x01000300, 0x0500001F,
    0xB4AA8C00, 0x88020000,
};

s32 D_80801404_choildrill[19] = {
    0x001D09D9, 0x001BFC18, 0xFC7C002D, 0x012C0190, 0x00161000, 0x0023001E, 0x0015000C, 0x00E6002B,
    0x04000400, 0x002F0080, 0x00800000, 0x00330059, 0x00000099, 0x0031FFCE, 0xFFF60007, 0x0001000B,
    0x00140032, 0x00050000, 0x00000000,
};

s32 D_80801450_choildrill[16] = {
    0x001D09F4, 0x001BFE3E, 0xFDDA002D, 0x009600FA, 0x000D001E, 0x00161400, 0x002600FA, 0x00FA0000,
    0x01900190, 0x00000022, 0x00B30100, 0x004C0080, 0x00040099, 0x00070002, 0x0031FFF6, 0xFFE20000,
};

f32 D_80801490_choildrill[3] = { -5530.0f, 3015.0f, 4600.0f };
f32 D_8080149C_choildrill[3] = { -6230.0f, 2980.0f, 6520.0f };

ActorData D_808014A8_choildrill = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x484,
    /*0x4*/ 0x91F,
    /*0x6*/ 2,
    /*0x8*/ D_808012B0_choildrill,
    /*0xC*/ choildrill_update,
    /*0x10*/ func_80105834,
    /*0x14*/ choildrill_actor484_draw,
    /*0x18*/ 0xFA0,
    /*0x1A*/ 0x4E20,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x80,
    /*0x26*/ 0xC20,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ choildrill_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x402,
    /*0x40*/ choildrill_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_808014F0_choildrill = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x485,
    /*0x4*/ 0x932,
    /*0x6*/ 1,
    /*0x8*/ (void *)0x8011A220,
    /*0xC*/ _chswitch_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x808,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ choildrill_actor485_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2C02,
    /*0x40*/ choildrill_actor485_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void choildrill_init(Actor *arg0) {
    f32 sp34[3];
    f32 sp28[3];

    if (map_getCurrent() == 0x111) {
        if (collectable_isCollected(0x42, 1)) {
            actor_mark_delete(arg0);
        } else if (collectable_isSpawned(0x42, 1)) {
            choildrill_setState(arg0, 8);
        } else {
            choildrill_setState(arg0, 1);
        }
        return;
    }
    choildrill_setState(arg0, 2);
    if (flag_getValue(FLAG_351_UNK)) {
        func_80103110(arg0, 0);
        return;
    }
    _subaddieskeleton_getBonePosition(arg0, 0x2B, sp34);
    ml_vec3f_assign_value(arg0->actorDataf, sp34[0], sp34[1] - 5000.0f, sp34[2]);
    mapModel_checkFloorCollision(sp34, arg0->actorDataf, sp28, 0);
}

void choildrill_update(Actor *arg0) {
    s32 skeleton;
    s32 i;
    Vec3f sp7C;
    f32 progress;
    f32 sp74;
    f32 sp70;
    f32 sp64[3];
    s32 pad;

    switch (arg0->unk70_10) {
        case 1:
            actor_mark_delete(arg0);
            break;
        case 2:
        case 3:
            break;
        case 4:
            i = timer_reachedValueInc(&arg0->unk58, D_8080130C_choildrill[arg0->unk74_7].time);
            arg0->actorDataf[7] = ml_map_f(arg0->unk58, D_8080130C_choildrill[(s32)arg0->unk74_7 - 1].time, D_8080130C_choildrill[arg0->unk74_7].time,
                D_8080130C_choildrill[(s32)arg0->unk74_7 - 1].speed, D_8080130C_choildrill[arg0->unk74_7].speed) * 180.0f;
            if (arg0->unk58 > 3.0f) {
                choildrill_updateSound(arg0, ml_map_f(arg0->actorDataf[7], 0.0f, 180.0f, 0.2f, 0.5f), TRUE);
            }
            if (i) {
                if (D_8080130C_choildrill[arg0->unk74_7].effects) {
                    choildrill_updateAnimationEffects(arg0, D_8080130C_choildrill[arg0->unk74_7].effects, D_8080130C_choildrill[arg0->unk74_7].pitch);
                }
                arg0->unk74_7++;
                if (D_8080130C_choildrill[arg0->unk74_7].time == -1.0f) {
                    choildrill_setState(arg0, 5);
                }
            }
            break;
        case 5:
            if (timer_reachedZero_dupe(&arg0->actorDataf[3])) {
                gcsfx_playPacked(0x8CBB5BE9);
                arg0->actorDataf[3] = arg0->actorDataf[5] = rand_fBounded(0.4f, 0.5f);
            }
            timer_reachedZero_dupe(&arg0->unk58);
            choildrill_updateSound(arg0, 0.5f, TRUE);
            break;
        case 6:
            sp7C = D_80801300_choildrill;
            if (timer_reachedZero_dupe(&arg0->unk58)) {
                arg0->unk79_4--;
                if (arg0->unk79_4 == 0) {
                    gcsfx_playPacked(0x7FFFFC09);
                    choildrill_setState(arg0, 7);
                    ml_vec3f_copy(arg0->position, arg0->actorDataf);
                } else {
                    gcsfx_playPacked(0x7FFFFC0A);
                    arg0->unk58 = 0.75f;
                }
                choildrill_spawnGroundParticles(arg0->position);
            }
            if (arg0->unk79_4 != 0) {
                progress = ml_map_f(arg0->unk58, 0.75f, 0.0f, 0.25f, 0.0f) + ml_map_f(arg0->unk79_4 - 1.0f, 3.0f, 0.0f, 1, 0.0f);
                ml_vec3f_interpolate(arg0->position, arg0->actorDataf, (f32 *)&sp7C, progress);
                arg0->position[1] += func_80013970(ml_map_f(arg0->unk58, 0.75f, 0.0f, 0.0f, 180.0f)) * arg0->unk79_4 * 50.0f;
            }
            break;
        case 7:
            choildrill_spawnTimedParticles(arg0);
            break;
        case 8:
            choildrill_spawnTimedParticles(arg0);
            break;
        case 9:
            arg0->actorDataf[7] = ml_map_f(arg0->unk58, 4.0f, 0.0f, 180.0f, 0.0f);
            if (timer_reachedZero_dupe(&arg0->unk58)) {
                choildrill_setState(arg0, 2);
                func_80103110(arg0, 0);
            }
            break;
    }
    if (arg0->marker->unk14 == 0x91F) {
        arg0->unk50 += arg0->actorDataf[7] * time_getDelta();
        if (arg0->unk50 >= 360.0f) {
            arg0->unk50 -= 360.0f;
        }
        choildrill_updateAnimationEffects(arg0,
            ((arg0->unk50 > 272.0f && arg0->unk54 < 272.0f) ? 9 : 0)
            | (((arg0->unk50 > 92.0f && arg0->unk54 < 92.0f) ? 5 : 0) | ((arg0->unk50 > 180.0f && arg0->unk50 < 270.0f) ? 2 : 0)),
            ml_map_f(arg0->actorDataf[7], 0.0f, 180.0f, 0.8f, 1.1f));
        arg0->unk54 = arg0->unk50;
        skeleton = actor_getBoneOverrides(arg0->marker, 2);
        if (skeleton) {
            sp74 = ml_normalizeAngle_f(func_80013970(arg0->unk50) * 20.0f);
            sp70 = ml_normalizeAngle_f(-sp74);
            boneList_addRotation(skeleton, 0x2A, -1.0f, sp74, 0.0f, 0.0f);
            boneList_addRotation(skeleton, 0x2B, -1.0f, sp70, 0.0f, 0.0f);
        }
    } else {
        if (arg0->unk7C_12) {
            for (i = 0; i < 4; i++) {
                if (rand_f() < 0.015f) {
                    actor_getCenterPosition(arg0, sp64);
                    ml_translateAngleDist_3D(sp64, rand_fBounded(0.0f, 360.0f), rand_fBounded(0.0f, 360.0f), 40.0f);
                    _fxtwinkle_spawnAlternate(sp64, 0x9E2);
                }
            }
        }
        arg0->rotation[1] += time_getDelta() * 230.0f;
        arg0->rotation[1] = ml_normalizeAngle_f(arg0->rotation[1]);
    }
}

void choildrill_updateSound(Actor *arg0, f32 arg1, s32 arg2) {
    if (arg2) {
        _subaddieaudioloop_update(arg0, arg0->position, 1, D_8080138C_choildrill);
        _subaddieaudioloop_setPitch(arg0, arg1);
        if (rand_f() < 0.4f) {
            particleEmitter_spawnFromCommands(D_808013D0_choildrill, NULL, 1.0f, 1, D_80801398_choildrill);
        }
    } else {
        _subaddieaudioloop_freeActorSource(arg0);
    }
}

void choildrill_spawnParticles(s32 arg0, f32 *arg1) {
    particleEmitter_spawnFromCommands(arg1, NULL, 1.0f, 1, D_808013DC_choildrill);
}

void choildrill_spawnGroundParticles(f32 *pos) {
    s32 pad;
    f32 y;
    s32 p;

    p = func_800B53A4(8);
    y = pos[1];
    pos[1] = collision_getFloorHeight(pos, 200.0f, -200.0f, 0) + 5.0f;
    func_800BABB8(p, pos, pos, 1.0f, D_80801404_choildrill);
    particleEmitter_setMinHeight(p, pos[1]);
    particleEmitter_setPositionCallback(p, _choildrill_spawnParticles);
    particleEmitter_emitN(p, 8);
    choildrill_spawnParticles(0, pos);
    pos[1] = y;
}

void choildrill_spawnTimedParticles(Actor *arg0) {
    f32 sp1C[3];

    if (timer_reachedZero_dupe(&arg0->unk58)) {
        ml_vec3f_copy(sp1C, arg0->position);
        sp1C[1] = collision_getFloorHeight(sp1C, 200.0f, -200.0f, 0) + 5.0f;
        choildrill_spawnParticles(0, sp1C);
        arg0->unk58 = rand_f() * 2.0f;
    }
}

void choildrill_setState(Actor *arg0, s32 arg1) {
    switch (arg1) {
        case 1:
            choildrill_enableCollision(arg0);
            arg0->unk64_16 = FALSE;
            break;
        case 2:
            arg0->actorDataf[7] = arg0->unk54 = arg0->unk50 = 0.0f;
            break;
        case 3:
            break;
        case 4:
            arg0->unk58 = 0.0f;
            _capod_entrypoint_13(arg0->marker, NULL, 0x54, 0x810);
            gcsfx_playPacked(0x7FFFFD1C);
            arg0->unk74_7 = 1;
            break;
        case 5:
            func_800FC6B0(0x18);
            arg0->actorDataf[7] = 180.0f;
            arg0->actorDataf[3] = arg0->actorDataf[5] = rand_fBounded(0.4f, 0.5f);
            arg0->unk58 = 5.0f;
            break;
        case 6:
            ml_vec3f_copy(arg0->actorDataf, arg0->position);
            choildrill_enableCollision(arg0);
            arg0->unk79_4 = 4;
            arg0->unk58 = 0.75f;
            break;
        case 7:
            arg0->unk58 = rand_f() * 2.0f;
            break;
        case 8:
            choildrill_enableCollision(arg0);
            arg0->unk58 = rand_f() * 2.0f;
            break;
        case 9:
            arg0->actorDataf[7] = 180.0f;
            arg0->unk58 = 4.0f;
            choildrill_updateSound(arg0, 0.0f, FALSE);
            break;
    }
    func_80102424(arg0, arg1);
}

void choildrill_enableCollision(Actor *arg0) {
    actor_disableMarkerCollision(arg0);
    actor_enableCollision(arg0);
    func_80103140(arg0, 0x610, arg0->marker->unk16);
}

s32 choildrill_eventHandler(Actor *arg0, s32 event, s32 arg2) {
    switch (event) {
        case 0xB:
            if (arg2 == 0x54) {
                choildrill_setState(arg0, 9);
                collectable_spawnItem(0x42, 1, arg0->position, 3, NULL);
                _glcutDll_startCutscene(0x111, 0x85);
            }
            return 3;
        case 0x49:
            if (arg2 == 0x85) {
                choildrill_setState(arg0, 6);
                _capod_entrypoint_13(arg0->marker, NULL, 8, 0x900);
                return 1;
            }
            return 0;
        case 0x3D:
            _chjigsawcollect_spawn(&arg0, 0x42, 0);
            actor_mark_delete(arg0);
            return 1;
        case 0x3E:
            func_80108B04(arg0, 0);
            collectable_collectItem(0x42, 1);
            return 1;
        case 0xA:
            choildrill_setState(arg0, 4);
            return 1;
    }
    return 0;
}

void choildrill_updateAnimationEffects(Actor *arg0, u8 arg1, f32 arg2) {
    if (arg1 & 4) {
        sfxsource_playPackedAtPosition((((u32)(arg2 * 1023.0f) & 0x7FF) << 21) + 0x9C608, arg0->position, 0x12C000FA);
    }
    if (arg1 & 8) {
        sfxsource_playPackedAtPosition((((u32)(arg2 * 1023.0f) & 0x7FF) << 21) + 0x9C609, arg0->position, 0x12C000FA);
    }
    if ((arg1 & 2) && arg0->actorDataf[7] > 135.0f && main_getFrameCountBits(1)) {
        particleEmitter_spawnFromCommands(arg0->actorDataf, arg0->actorDataf, 1.0f, 1, D_80801450_choildrill);
    }
}

void choildrill_actor484_draw(Actor *arg0, GraphicsBuffers *arg1) {
    s32 model;
    f32 progress;
    f32 sp54[3];
    f32 sp48[3];
    f32 sp3C[3];
    s32 pad;
    f32 height;

    func_80101870(arg0, arg1);
    if (arg0->unk70_10 == 5) {
        model = asset_load(0x610);
        progress = ml_map_f(arg0->unk58, 5.0f, 0.0f, 0.0f, 1.0f);
        ml_vec3f_interpolate(sp54, D_80801490_choildrill, D_8080149C_choildrill, progress);
        sp48[0] = sp48[2] = 0.0f;
        sp48[1] = progress * 360.0f;
        progress = ml_map_f(arg0->actorDataf[3], arg0->actorDataf[5], 0.0f, 0.0f, 1.0f);
        height = ml_map_f(arg0->actorDataf[5], 0.5f, 0.4f, 300.0f, 200.0f);
        sp54[1] += func_80013970(180.0f * progress) * height;
        height = rand_fBounded(0.0f, 360.0f);
        ml_getOffsetFromPitchYaw(sp3C, height, rand_fBounded(0.0f, 360.0f), 40.0f);
        ml_vec3f_add(sp3C, sp54);
        _fxtwinkle_spawnGold(sp3C);
        func_800DF830(1);
        modelRender_drawModelToBuffer(arg1, sp54, sp48, 1.0f, NULL, model);
    }
}

ActorData *choildrill_actor484_getActorData(void) {
    return &D_808014A8_choildrill;
}

void choildrill_actor485_init(Actor *arg0) {
    _chswitch_initWithAnimation(arg0, FLAG_351_UNK);
    _chswitch_entrypoint_9(arg0);
    arg0->unk64_20 = flag_getValue(FLAG_351_UNK);
}

s32 choildrill_actor485_eventHandler(Actor *arg0, s32 event, s32 arg2) {
    switch (event) {
        case 0x91:
            if (character_isLargeSnowball(character_getActiveIndex())) {
                if (!arg0->unk74_29 && !flag_getValue(FLAG_351_UNK)) {
                    _subaddiedialog_show(arg0->marker, 0x12BE, 0xC, arg0->position, 0x6F);
                    arg0->unk74_29 = TRUE;
                    return _chswitch_actor33F_eventHandler(arg0, event, arg2);
                }
            } else if (!arg0->unk74_30 && !flag_getValue(FLAG_351_UNK)) {
                _subaddiedialog_show(arg0->marker, 0x12BD, 4, arg0->position, 0x6F);
                arg0->unk74_30 = TRUE;
            }
            return 0;
        case 7:
            event_sendToActorsOfType(0x484, 0xA, 0);
            break;
    }
    return _chswitch_actor33F_eventHandler(arg0, event, arg2);
}

ActorData *choildrill_actor485_getActorData(void) {
    return &D_808014F0_choildrill;
}
