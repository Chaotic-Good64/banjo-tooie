#include "common.h"
#include "gameflags.h"

typedef struct {
    f32 v[2];
} Struct_chchuffy_vec2;

typedef struct {
    f32 v[3];
} Struct_chchuffy_vec3;

typedef struct {
    u8 pad0[0xA];
    u16 unkA_11 : 5;
    u16 padA_0 : 11;
} Struct_chchuffy_marker_unk0;

typedef struct {
    u8 unk0;
    u8 unk1;
    f32 unk4;
    f32 unk8[3];
    f32 unk14[3];
    f32 unk20[3];
    f32 unk2C[3];
    f32 unk38;
    f32 unk3C;
    u8 pad40[8];
    f32 unk48;
    f32 unk4C[3];
    f32 unk58[3];
    f32 unk64[10][3];
    f32 unkDC[10][3];
    f32 unk154[10][3];
    f32 unk1CC[10][3];
    f32 unk244[10];
    u8 unk26C[10];
    f32 unk278;
    s32 unk27C[10];
    u8 pad2A4[4];
    s32 unk2A8;
} Struct_chchuffy_mem;

void _capod_entrypoint_13(ActorMarker *, ActorMarker *, u32, u32);
void _capod_entrypoint_14(void);
void _chbaddiesetup_addCallbackWithArg(void *, ActorMarker *);
void _chchuffyglow_spawnChild();
void _chglowbo_queueSpawn();
void _chintrotext_showPending(s32);
s16 _chmumbopad_getMagicEffectAsset(s32);
s16 *_gccubesearch_findNearestPropHorizontal(s32 *, f32 *);
void _gcsectionskip_trySectionTransition(s32, s32, s32, s32, s32);
void _glcutDll_startCutscene(s32, u32);
void _glcutDll_finishMapTransition();
s32 _glcutDll_isCutsceneActive(u32);
void _glcutDll_markCutsceneComplete(void);
void _glcutDll_setCutscene(u32, u32, u32);
u8 _subaddieaudioloop_setActive(u8, f32 *, s32, s32 *, s32);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
s32 _subaddieaudioquick_playAtAnimTime(Actor *, f32 *, s32 *, f32);
s32 _subaddiedialog_show(ActorMarker *, u32, u32, f32 *, u32);
void _sumumbofx_init(Actor *, s32, s32, s16);
void _sumumbofx_free(Actor *, s32);
void _sumumbofx_initParticles(void *);
s32 _sumumbofx_updateParticleProgress(void *, f32);
void _sumumbofx_updateYawParticles(void *, f32, f32, s32, s32, Struct_chchuffy_vec3 *, f32 *, f32 *);
void _sumumbofx_drawParticles(void *, GraphicsBuffers *);
s32 _sumumbofx_getParticleAlpha(void *);
void _sumumbofx_setLightPosition(void *, f32 *);
void _sumumbofx_createLight(void *, Struct_chchuffy_vec3 *, Struct_chchuffy_vec2 *, Struct_chchuffy_vec3 *);
void _sumumbofx_updateFade(void *);
void _sumumbofx_startFadeIn(void *, f32);
void _sumumbofx_startFadeOut(void *, f32);
void _sumumbofx_startParticlePulse(void *, f32);
f32 _sumumbofx_getOpacity(void *);
void _sumumbofx_setParticleScale(void *, f32);
s32 _sumumbofx_isSizeZero(void *);
s32 activePlayer_includedInTransformMask(s32);
Actor *actorList_getFromMarker(ActorMarker *);
s32 actor_disableCollision(Actor *);
s32 actor_enableCollision(Actor *);
void *actor_getAdditionalMem(Actor *, u32);
s32 actor_getAnimIndex(Actor *);
f32 actor_getAnimTimer(Actor *);
s32 actor_isAnimAt(Actor *, f32);
s32 actor_isAnimStopped(Actor *);
void actor_mark_delete(Actor *);
s32 actor_setCollision(Actor *, s32);
void *asset_load(s32);
u32 character_getActiveIndex(void);
void character_getCoords(s32, f32 *);
ActorMarker *character_getFloorMarker(s32);
s32 character_isStable(s32);
void character_startLadderClimb(s32, f32 *, f32 *, f32, s32, s32, f32);
s32 flag_getAndSetValue(s32, s32);
s32 flag_getValue(s32);
void flag_setValue(s32, s32);
void flag_setValueFalse(s32);
void flag_setValueTrue(s32);
void activePlayer_pushOutOfBox(f32 *, f32 *);
void func_80090708(s32);
void activePlayer_setControlStateAtPosition(s32, f32 *);
s32 particleEmitter_spawnFromCommands(f32 *, f32 *, f32, s32, s32 *);
void sfxsource_setVolume(u8, s32);
u8 sfxsource_playSoundList(u8, f32 *, s16 *);
void multiChar_createExisting();
int func_800DB9B0(void);
void refPoints_getPosition(u32 *, s32, f32 *);
void modelRender_setEnvColorAndAlpha(s32, s32, s32, s32);
s32 func_800E1610(s32, f32, f32, f32 *);
void draw_setRenderMode(u32);
void draw_setImageRenderState(GraphicsBuffers *, void *);
s32 draw_drawImageAtPosition(GraphicsBuffers *, s32, s32, f32 *, f32 *, s32);
void draw_finishImage(GraphicsBuffers *);
f32 ml_getPitchBetween(f32 *, f32 *);
f32 ml_getYawBetween(f32 *, f32 *);
void character_launchToPosition(u32, f32 *);
void comusic_setUpdateMode(u32);
void func_800FE844(u32);
void func_80101870(Actor *, GraphicsBuffers *);
s32 actor_findReachedAnimTime(Actor *, f32 *);
s32 actor_isAnimTimerInRange(Actor *, f32, f32);
void func_80102424(Actor *, s32);
s32 func_80103140(Actor *, u32, u16);
Actor *actor_spawnChild(s32, Actor **);
void func_80108B04(Actor *, u32);
u32 actor_setMarkerCollision(Actor *, s32);
void player_getCachedCoords(f32 *);
s32 map_getCurrent(void);
void ml_translateAngleDist(f32 *, f32, f32);
void ml_vec3f_assign_value(Struct_chchuffy_vec3 *, f32, f32, f32);
void ml_vec3f_clear(f32 *);
void ml_vec3f_copy(f32 *, f32 *);
void ml_vec3f_sum(f32 *, f32 *, f32 *);
int ml_vec3f_within_horizontal_distance(f32 *, f32, f32 *);
f32 rand_f(void);
f32 rand_fBounded(f32, f32);
s32 rand_iBounded(s32, s32);
void rom_read_word(u32, u32 *);
s32 sfxsource_freeSfxsourceByIndex(u8);
f32 time_getDelta(void);

extern s32 D_80802320_chchuffy[];
extern s32 D_80802334_chchuffy[];
extern s32 D_80802348_chchuffy[];
extern s32 D_8080235C_chchuffy[];
extern s32 D_80802374_chchuffy[];
extern s32 D_8080238C_chchuffy[];
extern s32 D_808023A0_chchuffy[];
extern s32 D_808023C8_chchuffy[];
extern s16 D_808023DC_chchuffy[];
extern ActorData D_80802434_chchuffy;
extern s16 D_8080247C_chchuffy[7][4];
extern u32 D_808024B4_chchuffy[];
extern f32 D_808024D0_chchuffy[];
extern f32 D_808024E8_chchuffy[];
extern f32 D_808024FC_chchuffy[];
extern f32 D_80802534_chchuffy[];
extern Struct_chchuffy_vec2 D_80802568_chchuffy;
extern Struct_chchuffy_vec3 D_80802570_chchuffy;
extern Struct_chchuffy_vec3 D_8080257C_chchuffy;
extern Struct_chchuffy_vec3 D_80802588_chchuffy;
extern Struct_chchuffy_vec3 D_80802594_chchuffy;
extern s32 D_808025A0_chchuffy[];
extern s32 D_808025E4_chchuffy[];
extern s32 D_80802630_chchuffy[];
extern s16 D_8080267C_chchuffy[];
extern s32 D_80802690_chchuffy[];
extern s32 D_808026A4_chchuffy[];
extern f32 D_808026AC_chchuffy[3];
extern f32 D_808026B8_chchuffy[3];
extern f32 D_808026C4_chchuffy[3];
extern f32 D_808026D0_chchuffy[3];
extern f32 D_808026DC_chchuffy[3];
extern f32 D_808026E8_chchuffy[3];
extern ActorData D_808026F4_chchuffy;

void chchuffy_updateLevitationEffect(Actor *actor, f32 *arg1, f32 *arg2);
void chchuffy_initLevitationEffect(Actor *arg0);
void chchuffy_setState(Actor *actor, s32 state);
s32 chchuffy_checkIslandCutscene(Actor *actor);
void chchuffy_updateRaisingSounds(Actor *actor);
void chchuffy_updateLevitationSounds(Actor *actor);
void chchuffy_spawnHeadParticles(Actor *actor, s32 arg1);
void chchuffy_updateFootstepSound(Actor *actor);
void chchuffy_updateVoiceSound(Actor *actor);
void chchuffy_updateAmbientSound(Actor *actor);
void chchuffy_spawnTimedParticles(Actor *actor, s32 arg1);
void chchuffy_spawnGroundParticles(Actor *actor, s32 arg1);
void chchuffy_launchPlayer(Actor *actor, ActorMarker *arg1);

ActorData* chchuffy_getIslandActorData()
{
    return &D_80802434_chchuffy;
}

s32 chchuffy_getIslandMap(s32 arg0) {
    u32 v;
    u32 sp28;
    u32 pad;
    u32 hi;
    u32 lo;

    v = D_808024B4_chchuffy[arg0];
    lo = (v & 0xFFFF) + 0xB0000000;
    hi = (v & 0xFFFF0000) >> 0x10;
    if (lo & 2) {
        lo = (lo >> 2) << 2;
        rom_read_word(lo, &sp28);
        v = (sp28 & 0xFFFF0000) >> 0x10;
    } else {
        rom_read_word(lo, &sp28);
        v = sp28 & 0xFFFF;
    }
    if (hi != 0) {
        hi += 0xB0000000;
        if (hi & 2) {
            hi = (hi >> 2) << 2;
            rom_read_word(hi, &sp28);
            v += (sp28 & 0xFFFF0000) >> 0x10;
        } else {
            rom_read_word(hi, &sp28);
            v += sp28 & 0xFFFF;
        }
    }
    return v + 0xA0;
}

s32 chchuffy_findIslandIndex(s32 arg0) {
    u32 i;
    s32 map;

    switch (arg0) {
        case 4:
            map = map_getCurrent();
            for (i = 0; i < 7; i++) {
                if (chchuffy_getIslandMap(i) == map) {
                    break;
                }
            }
            break;
        case 0:
        case 1:
            for (i = 0; i < 7; i++) {
                if (flag_getValue(D_8080247C_chchuffy[i][arg0])) {
                    break;
                }
            }
            break;
    }
    if (i >= 7) {
        return -1;
    }
    return i;
}

void chchuffy_updateIslandFlags(void) {
    s32 i;
    s32 map;

    map = map_getCurrent();
    for (i = 0; i < 7; i++) {
        if (chchuffy_getIslandMap(i) == map) {
            flag_setValueTrue(D_8080247C_chchuffy[i][0]);
            flag_setValueFalse(D_8080247C_chchuffy[i][1]);
        } else {
            flag_setValueFalse(D_8080247C_chchuffy[i][0]);
        }
    }
}

s32 chchuffy_hasOtherIslandProgress(void) {
    s32 i;
    s32 map;

    map = map_getCurrent();
    for (i = 0; i < 7; i++) {
        if (chchuffy_getIslandMap(i) != map && flag_getValue(D_8080247C_chchuffy[i][1])) {
            return TRUE;
        }
    }
    return FALSE;
}

s32 chchuffy_getActorAim(ActorMarker *arg0, f32 *arg1, f32 *arg2) {
    Actor *actor;
    Struct_chchuffy_mem *mem;

    actor = actorList_getFromMarker(arg0);
    mem = actor_getAdditionalMem(actor, 0);
    ml_vec3f_copy(arg1, mem->unk4C);
    arg2[0] = 90.0f - ml_getPitchBetween(mem->unk4C, mem->unk58);
    arg2[1] = ml_getYawBetween(mem->unk4C, mem->unk58);
    arg2[2] = 0.0f;
    if ((s32)actor->unk70_10 < 4) {
        return TRUE;
    }
    return FALSE;
}

void chchuffy_updateActorAim(Actor *actor) {
    Struct_chchuffy_mem *mem = actor_getAdditionalMem(actor, 0);
    f32 sp20[3];

    sp20[0] = 90.0f - ml_getPitchBetween(mem->unk4C, mem->unk58);
    sp20[1] = ml_getYawBetween(mem->unk4C, mem->unk58);
    sp20[2] = 0.0f;
    chchuffy_updateLevitationEffect(actor, mem->unk4C, sp20);
}

void chchuffy_initMagicParticles(Actor *actor, s32 index) {
    Struct_chchuffy_mem *mem = actor_getAdditionalMem(actor, 0);

    mem->unk154[index][0] = rand_fBounded(-13.0f, 13.0f);
    mem->unk154[index][1] = rand_fBounded(10.0f, 20.0f);
    mem->unk154[index][2] = rand_fBounded(-13.0f, 13.0f);
    mem->unk1CC[index][1] = rand_fBounded(250.0f, 450.0f);
    ml_vec3f_copy(mem->unk64[index], mem->unk14);
    mem->unk64[index][2] += 25.0f;
    mem->unk244[index] = rand_fBounded(0.2f, 0.4f);
    mem->unk27C[index] = rand_iBounded(0xB9, 0xFA);
    mem->unk26C[index] = rand_iBounded(0, 6);
}

void chchuffy_initMagicEffect(Actor *actor) {
    Struct_chchuffy_mem *mem = actor_getAdditionalMem(actor, 0);
    s32 i;

    mem->unk2A8 = 0x9DD;
    for (i = 0; i < 10; i++) {
        chchuffy_initMagicParticles(actor, i);
    }
    ((Struct_chchuffy_marker_unk0 *)actor->marker->unk0)->unkA_11 = 3;
}

void chchuffy_updateMagicParticles(Actor *actor) {
    f32 delta;
    Struct_chchuffy_mem *mem;
    s32 i;

    delta = time_getDelta();
    mem = actor_getAdditionalMem(actor, 0);
    for (i = 0; i < 10; i++) {
        if (mem->unk27C[i] < 0xA) {
            if (mem->unk278 > 0.0f) {
                chchuffy_initMagicParticles(actor, i);
            } else {
                mem->unk1CC[i][1] = 0.0f;
                ml_vec3f_clear(mem->unk154[i]);
                ml_vec3f_copy(mem->unk64[i], mem->unk14);
                mem->unk244[i] = 0.0f;
            }
        }
        if (mem->unk27C[i] >= 0x3D) {
            mem->unk244[i] += 0.12f;
        } else {
            mem->unk1CC[i][1] -= 10.0f;
            mem->unk244[i] *= 0.9f;
        }
        mem->unk27C[i] -= rand_iBounded(6, 0xC);
        mem->unk154[i][0] += mem->unk1CC[i][1] * delta;
        mem->unk154[i][1] *= 1.1f;
        mem->unk154[i][2] *= 1.1f;
        ml_vec3f_sum(mem->unkDC[i], mem->unk64[i], mem->unk154[i]);
    }
    if (mem->unk38 > 0.0f) {
        chchuffy_initMagicParticles(actor, actor->unk6C_0);
        actor->unk6C_0++;
        if (actor->unk6C_0 == 10) {
            mem->unk278 = 0.2f;
            actor->unk6C_0 = 0;
        }
        mem->unk3C = rand_fBounded(27000.0f, 30000.0f);
    } else {
        mem->unk278 -= time_getDelta();
    }
}

void chchuffy_startDialogue(Actor *actor, s32 arg1, s32 arg2) {
    arg2 |= 4;
    _subaddiedialog_show(actor->marker, arg1, arg2, actor->position, 0x6F);
    actor->unk74_30 = TRUE;
}

s32 chchuffy_handleActorEvent(Actor *actor, s32 arg1, ActorMarker *arg2) {
    Actor *other;

    switch (arg1) {
        case 0x3D:
            other = actor_spawnChild(0x316, &actor);
            actor->unk3C = other->marker;
            other->unk3C = actor->marker;
            break;
        case 0x3E:
            if (actor->unk3C != NULL) {
                other = actorList_getFromMarker(actor->unk3C);
                if (arg2->unk24_22 == 0) {
                    switch (actor->marker->unk18_17) {
                        case 1:
                            other->unk64_20 = TRUE;
                            if (activePlayer_includedInTransformMask(1)) {
                                _gcsectionskip_trySectionTransition(0, 0, 0, 1, 0);
                            } else if (!actor->unk74_30) {
                                chchuffy_startDialogue(actor, 0x121E, 0);
                            }
                            break;
                        case 2:
                            other->unk64_19 = TRUE;
                            if (activePlayer_includedInTransformMask(-1)) {
                                _gcsectionskip_trySectionTransition(0, 0, 0, 2, 0);
                            }
                            break;
                    }
                }
            }
            break;
        default:
            return 0;
    }
    return 1;
}

void chchuffy_updateState(Actor *actor) {
    Struct_chchuffy_mem *mem = actor_getAdditionalMem(actor, 0);
    Actor *other;

    switch (actor->unk70_10) {
        case 1:
            if (flag_getValue(FLAG3_9DE_UNK)) {
                flag_setValue(FLAG3_9DE_UNK, 0);
                _capod_entrypoint_13(actor->marker, NULL, 0, 0);
                activePlayer_setControlStateAtPosition(2, mem->unk2C);
                chchuffy_initLevitationEffect(actor);
                chchuffy_setState(actor, 2);
                mem->unk4 = 0.0f;
                _chbaddiesetup_addCallbackWithArg(_chchuffyglow_spawnChild, actor->marker);
            }
            break;
        case 2:
            chchuffy_updateActorAim(actor);
            break;
        case 3:
            chchuffy_updateActorAim(actor);
            flag_setValueTrue(FLAG_095_PROGRESS_MUMBO_MAGIC_LEVITATE_CHUFFY_RAISED);
            flag_setValueTrue(FLAG_4ED_STATION_TRAIN_PARKED_IN_GGM);
            other = actorList_getFromMarker(actor->unk3C);
            func_80103140(other, 0x87A, other->marker->unk16);
            actor_enableCollision(other);
            if (actor_isAnimAt(actor, 0.73f) || actor_isAnimAt(actor, 0.75f)) {
                func_800E1610(2, 100.0f, 0.65f, mem->unk20);
                _subaddieaudioquick_playSound(actor, actor->position, D_80802320_chchuffy);
            }
            _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80802334_chchuffy, 0.9f);
            _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80802348_chchuffy, 0.95f);
            if (actor_getAnimTimer(actor) < 0.1f) {
                if (rand_f() < 0.04f) {
                    _subaddieaudioquick_playSound(actor, mem->unk4C, D_8080235C_chchuffy);
                }
            } else if (actor_getAnimTimer(actor) < 0.95f) {
                if (rand_f() < 0.04f) {
                    _subaddieaudioquick_playSound(actor, mem->unk4C, D_80802374_chchuffy);
                }
            }
            if (actor_isAnimAt(actor, 0.95f)) {
                flag_setValue(FLAG3_9DF_UNK, 1);
            }
            break;
        case 4:
            chchuffy_updateActorAim(actor);
            if (_sumumbofx_getOpacity(actor_getAdditionalMem(actor, 1)) < 0.05f) {
                _sumumbofx_free(actor, 1);
                chchuffy_setState(actor, 5);
            }
            /* fallthrough */
        case 5:
            if (mem->unk4 < 20000.0f) {
                mem->unk4 += 250.0f;
            }
            break;
        case 6:
            if (mem->unk38 <= 0.0f) {
                chchuffy_setState(actor, 7);
            }
            break;
        case 7:
            if (mem->unk4 > 10000.0f) {
                mem->unk4 -= 250.0f;
            }
            if (actor_isAnimStopped(actor)) {
                flag_setValue(FLAG2_66B_UNK, 1);
                if (flag_getValue(FLAG2_6B7_UNK)) {
                    _glcutDll_finishMapTransition();
                    _capod_entrypoint_14();
                } else {
                    _glcutDll_setCutscene(chchuffy_getIslandMap(chchuffy_findIslandIndex(1)), -1, 0x70);
                    func_800FE844(0);
                    comusic_setUpdateMode(0);
                }
            }
            break;
        case 8:
            if (actor_getAnimTimer(actor) > 0.75f && mem->unk4 < 20000.0f) {
                mem->unk4 += 250.0f;
            }
            if (actor->unk74_30) {
                if (actor->unk58 > 0.0f) {
                    actor->unk58 -= time_getDelta();
                } else {
                    if (!chchuffy_checkIslandCutscene(actor)) {
                        _glcutDll_finishMapTransition();
                        _capod_entrypoint_14();
                    }
                    chchuffy_setState(actor, 5);
                }
            } else if (actor_isAnimStopped(actor)) {
                actor->unk74_30 = TRUE;
                actor->unk58 = 2.0f;
            }
            break;
    }
    switch (actor_getAnimIndex(actor)) {
        case 0x99:
            chchuffy_updateRaisingSounds(actor);
            break;
        case 0x9A:
            chchuffy_updateLevitationSounds(actor);
            break;
    }
    mem->unk38 -= time_getDelta();
}

void chchuffy_startIslandCamera(Actor *actor) {
    s32 index;

    index = chchuffy_findIslandIndex(4);
    if (D_8080247C_chchuffy[index][2] != -1) {
        _capod_entrypoint_13(actor->marker, NULL, D_8080247C_chchuffy[index][2], 0x2830);
    }
}

void chchuffy_startIslandIntroCamera(Actor *actor) {
    s32 index;

    index = chchuffy_findIslandIndex(4);
    if (D_8080247C_chchuffy[index][3] != -1) {
        _capod_entrypoint_13(actor->marker, NULL, D_8080247C_chchuffy[index][3], 0x2830);
        _chintrotext_showPending(1);
    }
}

void chchuffy_updateLevitationSounds(Actor *actor) {
    Struct_chchuffy_mem *mem = actor_getAdditionalMem(actor, 0);

    if (rand_f() < 0.25f) {
        chchuffy_spawnHeadParticles(actor, 1);
    }
    chchuffy_updateMagicParticles(actor);
    if (actor_isAnimTimerInRange(actor, 0.65f, 0.72f)) {
        chchuffy_updateFootstepSound(actor);
    }
    chchuffy_updateVoiceSound(actor);
    chchuffy_updateAmbientSound(actor);
    if (actor_findReachedAnimTime(actor, D_808024D0_chchuffy)) {
        _subaddieaudioquick_playSound(actor, mem->unk8, D_8080238C_chchuffy);
        chchuffy_spawnTimedParticles(actor, 5);
        mem->unk38 = 0.3f;
    }
    if (actor_findReachedAnimTime(actor, D_808024E8_chchuffy)) {
        _subaddieaudioquick_playSound(actor, mem->unk8, D_8080238C_chchuffy);
    }
    if (actor_isAnimAt(actor, 0.925f) || actor_isAnimAt(actor, 0.965f)) {
        _subaddieaudioquick_playSound(actor, mem->unk2C, D_808023A0_chchuffy);
        chchuffy_spawnGroundParticles(actor, 5);
    }
    if (actor_isAnimAt(actor, 0.7f)) {
        mem->unk38 = 3.0f;
    }
    _subaddieaudioquick_playAtAnimTime(actor, mem->unk4C, D_808023C8_chchuffy, 0.88f);
}

void chchuffy_updateRaisingSounds(Actor *actor) {
    Struct_chchuffy_mem *mem = actor_getAdditionalMem(actor, 0);

    if (rand_f() < 0.25f) {
        chchuffy_spawnHeadParticles(actor, 1);
    }
    chchuffy_updateVoiceSound(actor);
    chchuffy_updateMagicParticles(actor);
    if (actor->unk70_10 != 5) {
        if (actor_isAnimTimerInRange(actor, 0.21f, 0.31f)) {
            chchuffy_updateFootstepSound(actor);
        }
        chchuffy_updateAmbientSound(actor);
        if (actor_findReachedAnimTime(actor, D_808024FC_chchuffy)) {
            _subaddieaudioquick_playSound(actor, mem->unk8, D_8080238C_chchuffy);
            chchuffy_spawnTimedParticles(actor, 5);
            mem->unk38 = 0.3f;
        }
        if (actor_findReachedAnimTime(actor, D_80802534_chchuffy)) {
            _subaddieaudioquick_playSound(actor, mem->unk8, D_8080238C_chchuffy);
        }
        if (actor_isAnimAt(actor, 0.02f) || actor_isAnimAt(actor, 0.035f)) {
            _subaddieaudioquick_playSound(actor, mem->unk2C, D_808023A0_chchuffy);
            chchuffy_spawnGroundParticles(actor, 5);
        }
        if (actor_isAnimAt(actor, 0.59f) || actor_isAnimAt(actor, 0.49f)) {
            _subaddieaudioquick_playSound(actor, mem->unk20, D_808023C8_chchuffy);
        }
    }
}

void chchuffy_initLevitationEffect(Actor *arg0) {
    void *sp3C;
    Struct_chchuffy_vec2 sp34;
    Struct_chchuffy_vec3 sp28;
    Struct_chchuffy_vec3 sp1C;

    _sumumbofx_init(arg0, 1, 0x41, _chmumbopad_getMagicEffectAsset(0));
    sp3C = actor_getAdditionalMem(arg0, 1);
    _sumumbofx_initParticles(sp3C);
    _sumumbofx_setParticleScale(sp3C, 2.25f);
    _sumumbofx_startFadeIn(sp3C, 3.0f);
    sp34 = D_80802568_chchuffy;
    sp28 = D_80802570_chchuffy;
    sp1C = D_8080257C_chchuffy;
    _sumumbofx_createLight(sp3C, &sp28, &sp34, &sp1C);
}

void chchuffy_updateLevitationEffect(Actor *actor, f32 *arg1, f32 *arg2) {
    void *fx;
    Struct_chchuffy_vec3 sp58;
    Struct_chchuffy_vec3 sp4C;
    f32 sp40[3];
    f32 sp34[3];

    fx = actor_getAdditionalMem(actor, 1);
    sp58 = D_80802588_chchuffy;
    sp4C = D_80802594_chchuffy;
    player_getCachedCoords(sp40);
    ml_vec3f_assign_value(&sp58, 0.0f, -675.0f, -155.0f);
    _sumumbofx_updateYawParticles(fx, 700.0f, 300.0f, 0, 0x14, &sp58, arg1, arg2);
    ml_vec3f_clear(sp58.v);
    _sumumbofx_updateYawParticles(fx, 900.0f, 150.0f, 0x14, 0x2D, &sp58, arg1, arg2);
    ml_vec3f_assign_value(&sp58, 160.0f, -150.0f, 260.0f);
    _sumumbofx_updateYawParticles(fx, 750.0f, 45.0f, 0x2D, 0x37, &sp58, arg1, arg2);
    ml_vec3f_assign_value(&sp58, 160.0f, 650.0f, 235.0f);
    _sumumbofx_updateYawParticles(fx, 275.0f, 90.0f, 0x37, 0x41, &sp58, arg1, arg2);
    switch (actor->unk70_10) {
        case 2:
            if (_sumumbofx_isSizeZero(fx) && _sumumbofx_updateParticleProgress(fx, 4.6f)) {
                _sumumbofx_startParticlePulse(fx, 4.0f);
                chchuffy_setState(actor, 3);
            }
            break;
        case 3:
            if (actor_isAnimAt(actor, 0.8f)) {
                _chglowbo_queueSpawn();
            }
            if (actor_isAnimStopped(actor)) {
                _sumumbofx_startFadeOut(fx, 2.0f);
                chchuffy_setState(actor, 4);
                func_80090708(0);
            }
            break;
    }
    ml_vec3f_copy(sp34, actor->actorDataf);
    sp34[1] += 500.0f;
    _sumumbofx_setLightPosition(fx, sp34);
    _sumumbofx_updateFade(fx);
}

void chchuffy_finishCutscene(s32 *arg0) {
    if (_glcutDll_isCutsceneActive(0x72) != 0) {
        _capod_entrypoint_14();
        multiChar_createExisting();
        _glcutDll_markCutsceneComplete();
        return;
    }
    *arg0 = 0xD0;
}

s32 chchuffy_checkIslandCutscene(Actor *actor) {
    s32 map;

    map = map_getCurrent();
    switch (map) {
        case 0xEC:
            if (flag_getValue(FLAG_098_UNK) && !flag_getValue(FLAG_588_UNK) && !flag_getValue(FLAG_08A_UNK)) {
                chchuffy_finishCutscene(&map);
                _glcutDll_setCutscene(0xEA, map, 0x1F);
                return TRUE;
            }
            break;
        case 0x114:
            if (flag_getValue(FLAG_588_UNK)) {
                chchuffy_finishCutscene(&map);
                _glcutDll_setCutscene(0x114, -1, 0x35);
                return TRUE;
            }
            if (flag_getValue(FLAG_189_UNK) && flag_getValue(FLAG_15E_UNK)) {
                chchuffy_finishCutscene(&map);
                _glcutDll_setCutscene(0x114, -1, 0x38);
                return TRUE;
            }
            break;
    }
    return FALSE;
}

void chchuffy_setState(Actor *actor, s32 state) {
    Struct_chchuffy_mem *mem = actor_getAdditionalMem(actor, 0);

    if (actor->unk70_10 == 5) {
        actor_disableCollision(actor);
    }
    func_80102424(actor, state);
    switch (actor->unk70_10) {
        case 6:
            chchuffy_startIslandCamera(actor);
            mem->unk38 = 1.2f;
            break;
        case 8:
            flag_setValue(0x6E4, flag_getValue(FLAG2_6B7_UNK));
            if (flag_getAndSetValue(FLAG2_6B7_UNK, 0)) {
                _glcutDll_startCutscene(map_getCurrent(), 0x72);
            }
            actor->unk74_30 = FALSE;
            chchuffy_startIslandIntroCamera(actor);
            chchuffy_updateIslandFlags();
            break;
        case 5:
            actor_enableCollision(actor);
            break;
        case 1:
            actor_enableCollision(actor);
            break;
    }
}

void chchuffy_updateIslandState(Actor *actor) {
    s32 index;

    index = chchuffy_findIslandIndex(4);
    if (flag_getValue(D_8080247C_chchuffy[index][0])) {
        if (chchuffy_hasOtherIslandProgress()) {
            chchuffy_setState(actor, 6);
        } else {
            chchuffy_setState(actor, 5);
        }
    } else if (flag_getValue(D_8080247C_chchuffy[index][1])) {
        chchuffy_setState(actor, 8);
    } else {
        actor_mark_delete(actor);
    }
}

void chchuffy_drawMagicParticles(Actor *actor, GraphicsBuffers *arg1) {
    Struct_chchuffy_mem *mem = actor_getAdditionalMem(actor, 0);
    s32 alpha;
    s32 i;
    f32 sp58[3];

    ml_vec3f_clear(actor->position);
    if (actor_getAdditionalMem(actor, 1) != NULL) {
        alpha = _sumumbofx_getParticleAlpha(actor_getAdditionalMem(actor, 1));
        modelRender_setEnvColorAndAlpha(alpha, 0xFF, alpha, 0xFF);
    }
    func_80101870(actor, arg1);
    refPoints_getPosition(actor->marker->unk4, 7, mem->unk14);
    refPoints_getPosition(actor->marker->unk4, 5, mem->unk8);
    refPoints_getPosition(actor->marker->unk4, 8, mem->unk20);
    refPoints_getPosition(actor->marker->unk4, 4, mem->unk2C);
    refPoints_getPosition(actor->marker->unk4, 0xA, mem->unk4C);
    refPoints_getPosition(actor->marker->unk4, 9, mem->unk58);
    if (actor_getAdditionalMem(actor, 1) != NULL) {
        _sumumbofx_drawParticles(actor_getAdditionalMem(actor, 1), arg1);
    }
    if ((s32)actor->unk70_10 >= 6) {
        draw_setRenderMode(1);
        draw_setImageRenderState(arg1, asset_load(mem->unk2A8));
        for (i = 0; i < 10; i++) {
            sp58[0] = mem->unk244[i];
            sp58[1] = mem->unk244[i];
            sp58[2] = mem->unk244[i];
            draw_drawImageAtPosition(arg1, mem->unk26C[i], 0, mem->unkDC[i], sp58, mem->unk27C[i]);
        }
        draw_finishImage(arg1);
    }
}

void chchuffy_initActor(Actor *actor) {
    Struct_chchuffy_mem *mem = actor_getAdditionalMem(actor, 0);

    mem->unk1 = 0;
    mem->unk3C = 0.0f;
    mem->unk4 = 20000.0f;
    mem->unk0 = 0;
    mem->unk48 = 1.0f;
    chchuffy_initMagicEffect(actor);
    if (map_getCurrent() == 0xD7) {
        if (chchuffy_findIslandIndex(0) == -1) {
            if (!flag_getValue(FLAG_095_PROGRESS_MUMBO_MAGIC_LEVITATE_CHUFFY_RAISED)) {
                chchuffy_setState(actor, 1);
            } else {
                chchuffy_setState(actor, 5);
            }
        } else {
            chchuffy_updateIslandState(actor);
        }
    } else {
        chchuffy_updateIslandState(actor);
    }
    if (!actor->unk64_17) {
        func_80108B04(actor, 0);
    }
}

void chchuffy_freeActorEffects(Actor *actor) {
    Struct_chchuffy_mem *mem = actor_getAdditionalMem(actor, 0);

    if (mem->unk0) {
        sfxsource_freeSfxsourceByIndex(mem->unk0);
        mem->unk0 = 0;
    }
    if (mem->unk1) {
        sfxsource_freeSfxsourceByIndex(mem->unk1);
        mem->unk1 = 0;
    }
    if (actor_getAdditionalMem(actor, 1) != NULL) {
        _sumumbofx_free(actor, 1);
    }
}

void chchuffy_spawnGroundParticles(Actor *actor, s32 arg1) {
    Struct_chchuffy_mem *mem = actor_getAdditionalMem(actor, 0);

    particleEmitter_spawnFromCommands(mem->unk2C, NULL, 1.0f, arg1, D_808025A0_chchuffy);
}

void chchuffy_spawnHeadParticles(Actor *actor, s32 arg1) {
    Struct_chchuffy_mem *mem = actor_getAdditionalMem(actor, 0);

    if (actor->unk7C_12) {
        particleEmitter_spawnFromCommands(mem->unk8, NULL, 1.0f, arg1, D_808025E4_chchuffy);
    }
}

void chchuffy_spawnTimedParticles(Actor *actor, s32 arg1) {
    Struct_chchuffy_mem *mem = actor_getAdditionalMem(actor, 0);
    Actor **unused = &actor;

    particleEmitter_spawnFromCommands(mem->unk8, NULL, 1.0f, arg1, D_80802630_chchuffy);
}

void chchuffy_updateAmbientSound(Actor *actor) {
    Struct_chchuffy_mem *mem = actor_getAdditionalMem(actor, 0);

    if (actor->unk5F == 0) {
        actor->unk5F = sfxsource_playSoundList(0, mem->unk14, D_8080267C_chchuffy);
    } else {
        if (mem->unk3C > 2000.0f && actor->unk7C_12) {
            sfxsource_setVolume(actor->unk5F, mem->unk3C);
            sfxsource_playSoundList(actor->unk5F, mem->unk14, NULL);
        }
        mem->unk3C -= 1000.0f;
    }
}

void chchuffy_updateFootstepSound(Actor *actor) {
    Struct_chchuffy_mem *mem = actor_getAdditionalMem(actor, 0);

    mem->unk0 = _subaddieaudioloop_setActive(mem->unk0, mem->unk20, 1, D_80802690_chchuffy, actor->unk70_0);
}

void chchuffy_updateVoiceSound(Actor *actor) {
    Struct_chchuffy_mem *mem = actor_getAdditionalMem(actor, 0);

    if (mem->unk1 == 0) {
        mem->unk1 = sfxsource_playSoundList(0, mem->unk20, D_808023DC_chchuffy);
    } else {
        sfxsource_setVolume(mem->unk1, mem->unk4);
        sfxsource_playSoundList(mem->unk1, mem->unk20, NULL);
    }
}

void chchuffy_clearPosition(Actor *actor) {
    ml_vec3f_clear(actor->position);
}

s32 chchuffy_handleStateEvent(Actor *actor, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x95:
            func_80103140(actor, (u16)(flag_getValue(FLAG_095_PROGRESS_MUMBO_MAGIC_LEVITATE_CHUFFY_RAISED) ? 0x87A : 0x879), actor->marker->unk16);
            actor_setCollision(actor, flag_getValue(FLAG_095_PROGRESS_MUMBO_MAGIC_LEVITATE_CHUFFY_RAISED));
            break;
        case 0x2E:
            actor->unk74_30 = FALSE;
            break;
        case 0x3E:
            chchuffy_launchPlayer(actor, *(ActorMarker **)&arg2);
            break;
        default:
            return FALSE;
    }
    return TRUE;
}

void chchuffy_launchPlayer(Actor *actor, ActorMarker *arg1) {
    s16 *prop;
    f32 sp38[3];
    f32 sp2C[3];
    s32 character;
    f32 sp1C[3];

    character = arg1->unk18_5;
    if (character_isStable(character) && (character_getFloorMarker(character) == actor->marker)) {
        character_getCoords(character, sp38);
        prop = _gccubesearch_findNearestPropHorizontal(D_808026A4_chchuffy, sp38);
        if (prop != NULL) {
            _nodeprop_getPosition(prop, sp2C);
        } else {
            chchuffy_getActorAim(actor->unk3C, sp2C, sp1C);
            if (sp38[2] < sp2C[2]) {
                ml_translateAngleDist(sp2C, actor->rotation[1] - 180.0f, 500.0f);
            } else {
                ml_translateAngleDist(sp2C, actor->rotation[1], 500.0f);
            }
            sp2C[0] = sp38[0];
        }
        character_launchToPosition(character, sp2C);
    }
}

void chchuffy_updatePlayerInteraction(Actor *actor) {
    f32 sp2C[3];

    actor_setMarkerCollision(actor, !func_800DB9B0());
    if (flag_getValue(FLAG_095_PROGRESS_MUMBO_MAGIC_LEVITATE_CHUFFY_RAISED)) {
        player_getCachedCoords(sp2C);
        if (ml_vec3f_within_horizontal_distance(sp2C, 130.0f, D_808026AC_chchuffy) && sp2C[1] > D_808026AC_chchuffy[1] && sp2C[1] <= D_808026B8_chchuffy[1]) {
            character_startLadderClimb(character_getActiveIndex(), D_808026AC_chchuffy, D_808026B8_chchuffy, 80.0f, 2, 2, 0.0f);
        }
        if (actor->unk64_20 && !activePlayer_includedInTransformMask(1)) {
            activePlayer_pushOutOfBox(D_808026C4_chchuffy, D_808026D0_chchuffy);
        }
        if (actor->unk64_19 && !activePlayer_includedInTransformMask(-1)) {
            activePlayer_pushOutOfBox(D_808026DC_chchuffy, D_808026E8_chchuffy);
        }
    }
}

ActorData* chchuffy_getMagicActorData()
{
    return &D_808026F4_chchuffy;
}
