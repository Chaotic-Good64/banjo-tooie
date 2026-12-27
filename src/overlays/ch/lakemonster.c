#include "common.h"
#include "gameflags.h"
#include "ca/pod.h"
#include "ch/introtext.h"
#include "ch/switch.h"
#include "core1/1E29B60.h"
#include "core1/1E2F380.h"
#include "core2/1E691A0.h"
#include "core2/1E875C0.h"
#include "core2/1E8BFE0.h"
#include "core2/1E8DFA0.h"
#include "core2/1E93440.h"
#include "core2/1E9A960.h"
#include "core2/1EA0690.h"
#include "core2/1EAF950.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1EB57A0.h"
#include "core2/1EB5980.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED68A0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDCA30.h"
#include "core2/1EE27C0.h"
#include "core2/1EE5DF0.h"
#include "fx/ripple.h"
#include "gc/goto.h"
#include "gl/cutDll.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"

typedef struct {
    f32 unk0[3];
    f32 unkC[3];
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    f32 unk28;
    u8 unk2C[0x10];
    u8 unk3C;
    u8 unk3D;
    u8 unk3E;
    u8 unk3F;
} Struct_chlakemonster_mem;

typedef struct {
    s32 unk0;
    s32 unk4;
} Struct_chlakemonster_bones;

typedef struct {
    f32 unk0[2];
} Struct_chlakemonster_times2;

typedef struct {
    f32 unk0[3];
} Struct_chlakemonster_times3;

typedef struct {
    f32 unk0[5];
} Struct_chlakemonster_times5;

extern s32 _chlakemonster_getTargetPosition;

void _dbmorph_applyTargets(void *, void *, void *, s32, void *);
void _dbmorph_transformVertices(void *, void *, void *, s32, s32);
void activePlayer_droneToPositionInTime(f32 *, f32);
s32 activePlayer_isUncontrolled(void);
void activePlayer_warpToPosition(f32 *);
void activePlayer_setControlStatePosition(f32 *);
void activePlayer_setStateFlag(s32);
s32 func_800AE0E8(s16);
void *modelbin_getMorphList(s32);

void animation_getBoneValues(s32, f32, s32, s32, s32, void *);
void chlakemonster_setState(Actor *arg0, s32 arg1);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chlakemonster_Anim;

void chlakemonster_actor300_update(Actor *arg0);
void chlakemonster_actor300_free(Actor *arg0);
void chlakemonster_actor300_init(Actor *arg0);
s32 chlakemonster_actor300_eventHandler(Actor *actor, s32 arg1, s32 arg2);
void chlakemonster_actor301_update(Actor *arg0);
void chlakemonster_actor301_free(Actor *arg0);
void chlakemonster_actor301_init(Actor *arg0);
s32 chlakemonster_actor301_eventHandler(Actor *arg0, s32 arg1, s32 arg2);
void chlakemonster_actor370_free(Actor *arg0);
void chlakemonster_actor370_init(Actor *arg0);
s32 chlakemonster_actor370_eventHandler(Actor *arg0, s32 arg1, s32 arg2);

Struct_chlakemonster_Anim D_80801FF0_chlakemonster[8] = {
    { 0.0f, 0, 0 },
    { 51.0f, 0x169, 68 },
    { 17.0f, 0x169, 66 },
    { 7.7f, 0x1FD, 66 },
    { 2.4f, 0x1FE, 66 },
    { 7.7f, 0x1FD, 132 },
    { 51.0f, 0x169, 68 },
    { 17.0f, 0x169, 2 },
};

s32 D_80802030_chlakemonster[5] = { 0x0013054F, 0x000D00F3, 0x01000018, 0x000109C4, 0x13880000 };
s32 D_80802044_chlakemonster[5] = { 0x0013054E, 0x000D00F3, 0x01000018, 0x000109C4, 0x13880000 };

s32 D_80802058_chlakemonster[9] = {
    0x00130551, 0x000D00CC, 0x00E60018, 0x000109C4, 0x13880000, 0x001304EF, 0x00180001, 0x09C41388,
    0x00000000,
};

s32 D_8080207C_chlakemonster[4] = { 0x00130554, 0x00180001, 0x09C41388, 0x00000000 };
s32 D_8080208C_chlakemonster[6] = { 0x00130550, 0x000D00D9, 0x00F30016, 0x3E800001, 0x09C41388, 0x00000000 };
s32 D_808020A4_chlakemonster[6] = { 0x00130550, 0x000D010F, 0x01280016, 0x3E800001, 0x09C41388, 0x00000000 };
s32 D_808020BC_chlakemonster[6] = { 0x001303ED, 0x000D0066, 0x00800016, 0x2EE00001, 0x09C41388, 0x00000000 };
f32 D_808020D4_chlakemonster[3] = { 0.0f, -1900.0f, 0.0f };

s32 D_808020E0_chlakemonster[10] = {
    0x001D09F3, 0x0020FFFF, 0xFEB4001B, 0xF254F254, 0x00070001, 0x00150000, 0x00CC002B, 0x00800100,
    0x00161000, 0x00000000,
};

s32 D_80802108_chlakemonster[9] = {
    0x001D09DD, 0x00160200, 0x80020022, 0x00800080, 0x05800780, 0x00150033, 0x0080002B, 0x00190040,
    0x00000000,
};

s32 D_8080212C_chlakemonster[9] = {
    0x001D09DD, 0x00160200, 0x80020022, 0x00000000, 0x01CC0280, 0x00150000, 0x0080002B, 0x01990200,
    0x00000000,
};

s32 D_80802150_chlakemonster[9] = {
    0x001D09DD, 0x00160200, 0x80020022, 0x00000000, 0x00CC0180, 0x00150000, 0x004C002B, 0x01990200,
    0x00000000,
};

Struct_chlakemonster_bones D_80802174_chlakemonster[8] = {
    { 4, 9 },
    { 9, 11 },
    { 11, 10 },
    { 10, 5 },
    { 5, 7 },
    { 7, 8 },
    { 8, 6 },
    { 6, 4 },
};

Struct_chlakemonster_times5 D_808021B4_chlakemonster = { { 0.059f, 0.41f, 0.78f, 0.94f, -1.0f } };
Struct_chlakemonster_times2 D_808021C8_chlakemonster = { { 0.24f, -1.0f } };
Struct_chlakemonster_times5 D_808021D0_chlakemonster = { { 0.61f, 0.67f, 0.697f, 0.75f, -1.0f } };
Struct_chlakemonster_times2 D_808021E4_chlakemonster = { { 0.023f, -1.0f } };
Struct_chlakemonster_times3 D_808021EC_chlakemonster = { { 0.55f, 0.75f, -1.0f } };
f32 D_808021F8_chlakemonster[3] = { 0.0f, -1900.0f, 0.0f };

ActorData D_80802204_chlakemonster = {
    /*0x0*/ 0x2E5,
    /*0x2*/ 0x300,
    /*0x4*/ 0x6D5,
    /*0x6*/ 1,
    /*0x8*/ D_80801FF0_chlakemonster,
    /*0xC*/ chlakemonster_actor300_update,
    /*0x10*/ func_80105834,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x8,
    /*0x26*/ 0x46C,
    /*0x28*/ chlakemonster_actor300_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chlakemonster_actor300_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8080,
    /*0x3E*/ 0x2,
    /*0x40*/ chlakemonster_actor300_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_8080224C_chlakemonster[20] = {
    0x001D09D9, 0x00160004, 0x001B0096, 0x00960007, 0x00010015, 0x000000CC, 0x0020FFFF, 0xFEFF002F,
    0x00400040, 0x00000000, 0x00190000, 0x0033002B, 0x008000C0, 0x0022000C, 0x00190026, 0x0059002C,
    0xFFD80190, 0xFFD80028, 0x01F40028, 0x00000000,
};

s32 D_8080229C_chlakemonster[11] = {
    0x001D09DD, 0x002A0000, 0x00190180, 0x01800015, 0x003300B3, 0x00160200, 0x0020C4C4, 0xFF600022,
    0x008000C0, 0x01800280, 0x00000000,
};

s16 D_808022C8_chlakemonster[12] = {
    0x0206, 0x0013, 0x03EC, 0x000A, 0x0025, 0x0016, 0x0000, 0x0001,
    0x09C4, 0x1388, 0x0000, 0x0000,
};

ActorData D_808022E0_chlakemonster = {
    /*0x0*/ 0x2E6,
    /*0x2*/ 0x301,
    /*0x4*/ 0x74B,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chlakemonster_actor301_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x1770,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0xC00,
    /*0x28*/ chlakemonster_actor301_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chlakemonster_actor301_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x402,
    /*0x40*/ chlakemonster_actor301_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80802328_chlakemonster = {
    /*0x0*/ 0x2E7,
    /*0x2*/ 0x370,
    /*0x4*/ 0x94B,
    /*0x6*/ 1,
    /*0x8*/ (void *)0x8011A298,
    /*0xC*/ _chswitch_updateTimedState,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x808,
    /*0x28*/ chlakemonster_actor370_free,
    /*0x2C*/ _chswitch_getContactCallbacks,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chlakemonster_actor370_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0xC00,
    /*0x40*/ chlakemonster_actor370_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chlakemonster_actor300_init(Actor *arg0) {
    ml_vec3f_assign_value(arg0->position, 0, -3050.0f, 0);
    if (_glcutDll_isSpecialCutsceneActive() != 0) {
        chlakemonster_setState(arg0, 7);
        return;
    }
    chlakemonster_setState(arg0, 1);
}

void chlakemonster_actor300_free(Actor *arg0) {
    actor_resizeAdditionalMem(arg0, 0, 0);
    func_800FDC28(0);
}

void chlakemonster_spawnLineParticles(Actor *arg0, f32 *arg1, f32 *arg2, s32 arg3) {
    s32 emitter;

    emitter = func_800B53A4(arg3);
    particleEmitter_setStartSizeRange(emitter, arg0->scale * 0.02f, arg0->scale * 0.15f);
    particleEmitter_setAlphaRange(emitter, arg0->scale * 0.05f, arg0->scale * 0.1f);
    particleEmitter_setSphericalVelocityRange(emitter, -0x2D, arg0->rotation[1] - 25.0f, 0x19, -0x19, arg0->rotation[1] + 25.0f, 0x4B);
    func_800BABB8(emitter, arg0->position, 0, 1.0f, D_808020E0_chlakemonster);
    particleEmitter_emitAlongLine(emitter, arg1, arg2, arg3);
}

void chlakemonster_spawnBurstParticles(Actor *arg0) {
    Struct_chlakemonster_mem *mem;
    s32 emitter;
    f32 pos[3];

    mem = actor_getAdditionalMem(arg0, 0);
    emitter = func_800B53A4(2);
    ml_vec3f_copy(pos, &arg0->actorDataf[4]);
    ml_translateAngleDist_3D(pos, mem->unk20, mem->unk1C - 30.0f, 150.0f);
    func_800BABB8(emitter, pos, 0, 1.0f, D_80802108_chlakemonster);
    particleEmitter_setSphericalVelocityRange(emitter, mem->unk20 - 10.0f, mem->unk1C - 10.0f, arg0->scale * 150.0f, mem->unk20 + 10.0f, mem->unk1C + 10.0f, arg0->scale * 300.0f);
    particleEmitter_emitN(emitter, 2);
}

void chlakemonster_spawnImpactParticles(Actor *arg0) {
    s32 emitter;
    Struct_chlakemonster_mem *mem;

    emitter = func_800B53A4(6);
    mem = actor_getAdditionalMem(arg0, 0);
    func_800BABB8(emitter, &arg0->actorDataf[4], 0, 1.0f, D_8080212C_chlakemonster);
    particleEmitter_setSphericalVelocityRange(emitter, mem->unk20 - 10.0f, mem->unk1C - 10.0f, arg0->scale * 100.0f, mem->unk20 + 10.0f, mem->unk1C + 10.0f, arg0->scale * 200.0f);
    particleEmitter_emitN(emitter, 6);
}

void chlakemonster_spawnJointParticles(Actor *arg0) {
    f32 pos[3];
    s32 emitter;
    Struct_chlakemonster_mem *mem;

    emitter = func_800B53A4(3);
    mem = actor_getAdditionalMem(arg0, 0);
    refPoints_getPosition(arg0->marker->unk4, 0xC, pos);
    func_800BABB8(emitter, pos, 0, 1.0f, D_80802150_chlakemonster);
    particleEmitter_setSphericalVelocityRange(emitter, mem->unk20 - 5.0f - 15.0f, mem->unk1C - 5.0f - 25.0f, arg0->scale * 50.0f, mem->unk20 + 5.0f - 15.0f, mem->unk1C + 5.0f - 25.0f, arg0->scale * 100.0f);
    particleEmitter_emitN(emitter, 3);
    emitter = func_800B53A4(3);
    refPoints_getPosition(arg0->marker->unk4, 0xD, pos);
    func_800BABB8(emitter, pos, 0, 1.0f, D_80802150_chlakemonster);
    particleEmitter_setSphericalVelocityRange(emitter, mem->unk20 - 5.0f - 15.0f, mem->unk1C - 5.0f + 25.0f, arg0->scale * 50.0f, mem->unk20 + 5.0f - 15.0f, mem->unk1C + 5.0f + 25.0f, arg0->scale * 100.0f);
    particleEmitter_emitN(emitter, 3);
}

void chlakemonster_spawnAttackParticles(Actor *arg0) {
    Struct_chlakemonster_mem *mem;
    f32 start[3];
    f32 end[3];
    s32 index;

    mem = actor_getAdditionalMem(arg0, 0);
    index = rand_iBounded(4, 7);
    refPoints_getPosition(arg0->marker->unk4, D_80802174_chlakemonster[index].unk0, start);
    refPoints_getPosition(arg0->marker->unk4, D_80802174_chlakemonster[index].unk4, end);
    if (mem->unk3F) {
        ml_vec3f_add(start, mem->unkC);
        ml_vec3f_add(end, mem->unkC);
    }
    chlakemonster_spawnLineParticles(arg0, start, end, rand_iBounded(1, 3) + mem->unk3E);
}

void chlakemonster_updateMorph(Actor *actor) {
    s32 model;
    s16 asset;
    Struct_chlakemonster_mem *mem;
    s32 pad;
    s32 tmp;
    void *sp30;
    void *sp2C;

    model = marker_loadModel(actor->marker);
    asset = 0;
    mem = actor_getAdditionalMem(actor, 0);
    tmp = actor->unk70_10;
    switch (tmp) {
        case 2:
            asset = 0x1F2;
            break;
        case 3:
            asset = 0x1F3;
            break;
        case 4:
            asset = 0x1F4;
            break;
    }
    if (asset) {
        tmp = (s32)asset_load(asset);
        animation_getBoneValues(tmp, actor_getAnimTimer(actor), 0, 0x2A, 0x2D, mem->unk2C);
    }
    tmp = (s32)mem->unk2C;
    sp2C = modelbin_getMorphList(model);
    sp30 = actor_getMorphVtxBuffer(actor, model);
    _dbmorph_applyTargets(sp2C, sp30, modelbin_getVtxList((ModelBin *)model), 1, (void *)tmp);
}

void chlakemonster_drawMorph(Actor *arg0) {
    s32 model;
    void *sp30;
    unkStruct80103CB8 *sp2C;
    void *vertices;

    model = marker_loadModel(arg0->marker);
    sp30 = modelbin_getMorphList(model);
    sp2C = actor_getMorphVtxBuffer(arg0, model);
    vertices = modelbin_getVtxList((ModelBin *)model);
    chlakemonster_updateMorph(arg0);
    if (actor_preDraw(arg0)) {}
    sp2C->unk0 = TRUE;
    if (func_800AE0E8(arg0->marker->unk10)) {
        _dbmorph_transformVertices(sp30, sp2C, vertices, 1, animMtxList_getFromId(arg0->marker->unk10));
    }
}

void chlakemonster_playPeriodicSound(Actor *arg0) {
    Struct_chlakemonster_mem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unk24 <= 0.0f) {
        _subaddieaudioquick_playSound(arg0, &arg0->actorDataf[4], D_80802030_chlakemonster);
        mem->unk24 = 2.5f;
    } else {
        mem->unk24 -= time_getDelta();
    }
}

void chlakemonster_playSecondarySound(Actor *arg0) {
    Struct_chlakemonster_mem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unk28 <= 0.0f) {
        _subaddieaudioquick_playSound(arg0, &arg0->actorDataf[4], D_80802044_chlakemonster);
        mem->unk28 = 1.5f;
    }
}

void chlakemonster_leaveArea(void) {
    character_checkInterruptWithTwoValues(character_getActiveIndex(), 0x95, 0x116, 0xA);
    _gcgoto_warpToMap(0x123, 1);
    flag_setValueTrue(FLAG2_6E8_UNK);
}

void chlakemonster_updateAnimationEffects(Actor *arg0, s32 arg1, s32 arg2) {
    Struct_chlakemonster_mem *mem;
    Struct_chlakemonster_times5 sp48;
    Struct_chlakemonster_times2 sp40;
    Struct_chlakemonster_times5 sp2C;
    Struct_chlakemonster_times2 sp24;
    f32 timer;

    mem = actor_getAdditionalMem(arg0, 0);
    if (arg2) {
        chlakemonster_spawnAttackParticles(arg0);
    }
    if (arg0->unk7C_12) {
        sp48 = D_808021B4_chlakemonster;
        sp40 = D_808021C8_chlakemonster;
        sp2C = D_808021D0_chlakemonster;
        sp24 = D_808021E4_chlakemonster;
        timer = actor_getAnimTimer(arg0);
        if (actor_findReachedAnimTime(arg0, sp2C.unk0)) {
            _subaddieaudioquick_playSound(arg0, &arg0->actorDataf[4], D_80802058_chlakemonster);
            mem->unk18 = 0.85f;
        } else if (actor_findReachedAnimTime(arg0, sp40.unk0)) {
            chlakemonster_playPeriodicSound(arg0);
            chlakemonster_spawnBurstParticles(arg0);
        } else if (actor_findReachedAnimTime(arg0, sp48.unk0)) {
            chlakemonster_playSecondarySound(arg0);
        } else if (!actor_findReachedAnimTime(arg0, sp24.unk0)) {
            if (actor_isAnimAt(arg0, 0.965f)) {
                _subaddieaudioquick_playSound(arg0, &arg0->actorDataf[4], D_8080207C_chlakemonster);
                rumble_playEven(0, 2.0f, 0.25f);
                if (arg1) {
                    event_sendToActorsOfType(0x501, 0xBC, 0);
                } else {
                    mem->unk3D = 1;
                    activePlayer_setStateFlag(0);
                }
            } else if (actor_isAnimStopped(arg0)) {
                if (!arg1) {
                    chlakemonster_leaveArea();
                }
            }
        }
        if (timer > 0.24f && timer < 0.31f && main_getFrameCountBits(0xF)) {
            chlakemonster_spawnBurstParticles(arg0);
        }
    }
}

void chlakemonster_actor300_update(Actor *arg0) {
    Struct_chlakemonster_mem *mem;
    s32 sp90;
    f32 sp84[3];
    f32 sp78[3];
    f32 sp6C[3];
    f32 sp60[3];
    s32 state;
    s32 sp58;
    s32 blaster;
    Struct_chlakemonster_times3 sp48;
    f32 sp3C[3];
    f32 delta;
    f32 timer;
    s32 hit;

    mem = actor_getAdditionalMem(arg0, 0);
    sp90 = FALSE;
    if (mem) {
        if (arg0->unk7C_12) {
            refPoints_getPosition(arg0->marker->unk4, 8, sp84);
            refPoints_getPosition(arg0->marker->unk4, 0xB, sp78);
            if (ml_vec3f_distance_sq(sp84, sp78) > 12000.0f) {
                if (!mem->unk3E) {
                    mem->unk3E = 0xA;
                }
                sp90 = TRUE;
            }
            refPoints_getPosition(arg0->marker->unk4, 5, &arg0->actorDataf[4]);
            refPoints_getPosition(arg0->marker->unk4, 4, sp6C);
            ml_vec3f_add(&arg0->actorDataf[4], sp6C);
            ml_vec3f_apply_scale(&arg0->actorDataf[4], 0.5f);
            if (mem->unk3F) {
                ml_getdiff_vec3f(mem->unkC, &arg0->actorDataf[4], mem->unk0);
                ml_vec3f_copy(mem->unk0, &arg0->actorDataf[4]);
                ml_vec3f_apply_scale(mem->unkC, 2.0f);
                ml_vec3f_add(&arg0->actorDataf[4], mem->unkC);
            } else {
                ml_vec3f_copy(mem->unk0, &arg0->actorDataf[4]);
                mem->unk3F = TRUE;
            }
            refPoints_getPosition(arg0->marker->unk4, 0xB, sp6C);
            refPoints_getPosition(arg0->marker->unk4, 8, sp60);
            ml_vec3f_add(sp6C, sp60);
            ml_vec3f_apply_scale(sp6C, 0.5f);
            mem->unk1C = ml_getYawBetween(&arg0->actorDataf[4], sp6C);
            mem->unk20 = -ml_getPitchBetween(&arg0->actorDataf[4], sp6C);
        }
        if (mem->unk3E > 0) {
            mem->unk3E--;
        }
    }
    switch (arg0->unk70_10) {
        case 1:
            if (player_isCachedWithinRange(D_808020D4_chlakemonster, 0xBE) && activePlayer_isStable()) {
                state = 6;
                sp58 = activePlayer_getTransformationBit() == 1;
                blaster = ability_getValue(ABILITY_15_BREEGULL_BLASTER);
                if (sp58 && blaster) {
                    if (!flag_getValue(FLAG_1B9_UNK)) {
                        _chintrotext_queueText(0x18B9, 2, 1, 0);
                        flag_setValueTrue(FLAG_1B9_UNK);
                        state = 2;
                    } else {
                        state = 4;
                    }
                }
                chlakemonster_setState(arg0, state);
            }
            break;
        case 2:
            if (activePlayer_isUncontrolled()) {
                activePlayer_setControlStatePosition(&arg0->actorDataf[4]);
            }
            chlakemonster_updateAnimationEffects(arg0, FALSE, sp90);
            if (arg0->unk7C_12 && mem->unk3D) {
                activePlayer_setPendingCoords(&arg0->actorDataf[4]);
            }
            break;
        case 3:
            sp48 = D_808021EC_chlakemonster;
            if (sp90) {
                chlakemonster_spawnAttackParticles(arg0);
            }
            if (actor_isAnimAt(arg0, 0.4f)) {
                chlakemonster_playPeriodicSound(arg0);
                chlakemonster_spawnBurstParticles(arg0);
            } else if (actor_findReachedAnimTime(arg0, sp48.unk0)) {
                chlakemonster_playSecondarySound(arg0);
                chlakemonster_spawnBurstParticles(arg0);
            }
            if (actor_isAnimStopped(arg0)) {
                chlakemonster_setState(arg0, 5);
            }
            if (arg0->unk7C_12 && mem->unk3D) {
                ml_vec3f_copy(sp3C, &arg0->actorDataf[4]);
                sp3C[1] -= 275.0f;
                activePlayer_warpToPosition(sp3C);
                if (actor_isAnimAt(arg0, 0.4f)) {
                    func_80090708(0);
                    activePlayer_checkInterruptWithPosition(0x2F, D_808021F8_chlakemonster);
                    activePlayer_setStateFlag(1);
                    mem->unk3D = 0;
                }
            }
            break;
        case 4:
            if (activePlayer_isUncontrolled()) {
                activePlayer_setControlStatePosition(&arg0->actorDataf[4]);
            }
            if (sp90) {
                chlakemonster_spawnAttackParticles(arg0);
            }
            if (actor_isAnimAt(arg0, 0.07f)) {
                chlakemonster_playSecondarySound(arg0);
            } else if (actor_isAnimAt(arg0, 0.8f)) {
                _subaddieaudioquick_playSound(arg0, &arg0->actorDataf[4], D_8080207C_chlakemonster);
                mem->unk3D = 1;
                activePlayer_setStateFlag(0);
            } else if (actor_isAnimAt(arg0, 0.7f)) {
                chlakemonster_playPeriodicSound(arg0);
            } else if (actor_isAnimStopped(arg0)) {
                chlakemonster_leaveArea();
            }
            if (arg0->unk7C_12 && mem->unk3D) {
                activePlayer_setPendingCoords(&arg0->actorDataf[4]);
            }
            break;
        case 5:
            if (!player_isCachedWithinHorizontalRange(D_808020D4_chlakemonster, 0xC8)) {
                chlakemonster_setState(arg0, 1);
            }
            break;
        case 6:
            break;
        case 7:
            chlakemonster_updateAnimationEffects(arg0, TRUE, sp90);
            break;
    }
    if (mem) {
        if (mem->unk24 > 0.0f) {
            mem->unk24 -= time_getDelta();
        }
        if (mem->unk28 > 0.0f) {
            mem->unk28 -= time_getDelta();
        }
        if (arg0->unk7C_12) {
            delta = time_getDelta();
            timer = actor_getAnimTimer(arg0);
            if (mem->unk24 <= 0.0f && mem->unk28 <= 0.0f) {
                hit = FALSE;
                switch (actor_getAnimIndex(arg0)) {
                    case 0x169:
                        if (timer < 0.61f || timer > 0.77f) {
                            hit = TRUE;
                        }
                        break;
                    case 0x1FD:
                    case 0x1FE:
                        hit = TRUE;
                        break;
                }
                if (hit) {
                    if (mem->unk18 > 0.0f) {
                        mem->unk18 -= delta;
                    } else {
                        mem->unk18 = 2.5f;
                        if (arg0->unk64_19) {
                            _subaddieaudioquick_playSound(arg0, &arg0->actorDataf[4], D_8080208C_chlakemonster);
                            if (sp90) {
                                chlakemonster_spawnImpactParticles(arg0);
                            } else {
                                chlakemonster_spawnJointParticles(arg0);
                            }
                            arg0->unk64_19 = FALSE;
                        } else {
                            _subaddieaudioquick_playSound(arg0, arg0->position, D_808020A4_chlakemonster);
                            arg0->unk64_19 = TRUE;
                        }
                    }
                }
            }
        }
    }
}

void chlakemonster_startDrone(Actor *arg0) {
    activePlayer_resetDrone();
    activePlayer_setDroneTargetPosition(D_808020D4_chlakemonster);
    func_8008F8D8(0);
    func_8008F938(1);
    activePlayer_setDroneCallback(&func_8010D5DC, arg0->marker);
    activePlayer_droneToPositionInTime(D_808020D4_chlakemonster, 0.75f);
}

void chlakemonster_startDialogue(Actor *arg0, s32 arg1, s32 arg2) {
    arg2 |= 7;
    _subaddiedialog_show(arg0->marker, arg1, arg2, arg0->position, 0xB3);
    arg0->unk74_30 = TRUE;
}

void chlakemonster_setState(Actor *arg0, s32 arg1) {
    Struct_chlakemonster_mem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg0->unk70_10) {
        case 1:
            actor_resizeAdditionalMem(arg0, 0, 0x40);
            mem = actor_getAdditionalMem(arg0, 0);
            mem->unk18 = 0.0f;
            mem->unk3C = 0;
            mem->unk3D = 0;
            mem->unk3E = 0;
            activePlayer_setControlsLocked(1);
            arg0->unk64_16 = TRUE;
            break;
        case 2:
            func_800FDC28(0);
            break;
    }
    func_80102424(arg0, arg1);
    switch (arg1) {
        case 0:
            break;
        case 7:
            actor_setAnimTimer(arg0, 0.35f);
            break;
        case 1:
            arg0->unk64_16 = FALSE;
            activePlayer_setControlsLocked(0);
            actor_resizeAdditionalMem(arg0, 0, 0);
            break;
        case 2:
            chlakemonster_startDrone(arg0);
            func_800FDC28(1);
            _capod_entrypoint_13(arg0->marker, 0, 6, 0x20);
            break;
        case 3:
            _capod_entrypoint_13(arg0->marker, 0, 8, 0x10);
            character_checkInterrupt(character_getActiveIndex(), 0x96);
            mem->unk3D = 1;
            activePlayer_setStateFlag(0);
            activePlayer_setControlsLocked(0);
            func_80090708(2);
            break;
        case 4:
            chlakemonster_startDrone(arg0);
            _capod_entrypoint_13(arg0->marker, 0, 0xA, 0x20);
            break;
        case 5:
            arg0->unk64_16 = FALSE;
            break;
        case 6:
            activePlayer_setControlsLocked(0);
            arg0->unk64_16 = FALSE;
            if (!ability_getValue(ABILITY_15_BREEGULL_BLASTER)) {
                chlakemonster_startDialogue(arg0, 0x1819, 0);
            } else {
                chlakemonster_startDialogue(arg0, 0x180E, 0);
            }
            break;
    }
}

s32 chlakemonster_actor300_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x32:
            func_80090708(2);
            return 1;
        case 0x2E:
            actor->unk74_30 = FALSE;
            if (((s16 *)&arg2)[0] == 0x180E) {
                chlakemonster_setState(actor, 5);
            }
            break;
        case 0x49:
            if (flag_getAndSetValue(FLAG2_6E8_UNK, 0)) {
                chlakemonster_setState(actor, 3);
                return 1;
            }
            break;
        case 0x1F:
            chlakemonster_drawMorph(actor);
            return 1;
        default:
            return 0;
    }
    return 1;
}

ActorData *chlakemonster_actor300_getActorData(void) {
    return &D_80802204_chlakemonster;
}

void chlakemonster_setProjectileState(Actor *arg0, s32 arg1) {
    func_80101FDC(arg0, arg1);
    switch (arg0->unk70_10) {
        case 1:
            arg0->position[1] = -1000.0f;
            break;
        case 3:
            arg0->unk7C_14 = FALSE;
            arg0->position[1] = 0.0f;
            break;
        case 2:
            _capod_entrypoint_13(arg0->marker, 0, 0, 0x10);
            arg0->actorDataf[7] = 0.0f;
            arg0->unk50 = 50.0f;
            break;
    }
}

void chlakemonster_actor301_init(Actor *arg0) {
    ml_vec3f_copy(arg0->actorDataf, arg0->position);
    ml_vec3f_assign_value(arg0->position, 0.0f, 0.0f, 0.0f);
    if (flag_getValue(FLAG_187_UNK)) {
        chlakemonster_setProjectileState(arg0, 3);
    } else {
        chlakemonster_setProjectileState(arg0, 1);
    }
}

void chlakemonster_actor301_free(Actor *arg0) {
}

void chlakemonster_getTargetPosition(s32 arg0, f32 *arg1) {
    _fxripple_spawnAndEmit(0, arg1);
}

void chlakemonster_randomizeTargets(f32 *arg0, f32 *arg1, f32 arg2, f32 arg3) {
    s32 emitter;

    emitter = func_800B53A4(6);
    particleEmitter_setMaxHeight(emitter, (s16) (s32) arg3);
    particleEmitter_setPositionCallback(emitter, &_chlakemonster_getTargetPosition);
    if (rand_percentChance(0.5f) != 0) {
        *arg1 -= 100.0f;
        *arg0 -= 100.0f;
    } else {
        *arg1 += 100.0f;
        *arg0 += 100.0f;
    }
    func_800BABB8(emitter, arg1, 0, 1.0f, D_8080224C_chlakemonster);
    particleEmitter_emitAlongLine(emitter, arg0, arg1, 6);
}

void chlakemonster_spawnTrailParticles(f32 *arg0, f32 *arg1, f32 arg2, f32 arg3) {
    s32 sp24;
    s32 emitter;

    emitter = func_800B53A4(3);
    sp24 = emitter;
    arg1[1] += 200.0f;
    arg0[1] += 200.0f;
    func_800BABB8(emitter, arg1, 0, 1.0f, D_8080229C_chlakemonster);
    particleEmitter_emitAlongLine(sp24, arg0, arg1, 3);
}

void chlakemonster_actor301_update(Actor *arg0) {
    f32 start[3];
    f32 end[3];

    switch (arg0->unk70_10) {
        case 1:
            break;
        case 2:
            if (arg0->position[1] >= 0.0f) {
                chlakemonster_setProjectileState(arg0, 3);
                break;
            }
            arg0->position[1] += time_getDelta() * arg0->unk50;
            arg0->unk50 += 5.0f;
            if (main_getFrameCountBits(1)) {
                start[1] = arg0->position[1] + -3050.0f;
                end[1] = start[1];
                switch (rand_iBounded(0, 3)) {
                    case 0:
                    start[0] = 30.0f;
                    start[2] = 735.0f;
                    end[0] = 504.0f;
                    end[2] = 1423.0f;
                    chlakemonster_randomizeTargets(start, end, 50.0f, -3050.0f);
                    chlakemonster_spawnTrailParticles(start, end, 50.0f, -3050.0f);
                    break;
                    case 1:
                    end[0] = 504.0f;
                    end[2] = 1423.0f;
                    start[0] = -194.0f;
                    start[2] = 2263.0f;
                    chlakemonster_randomizeTargets(start, end, 50.0f, -3050.0f);
                    chlakemonster_spawnTrailParticles(start, end, 50.0f, -3050.0f);
                    break;
                    case 2:
                    start[0] = -194.0f;
                    start[2] = 2263.0f;
                    end[0] = 4.0f;
                    end[2] = 3081.0f;
                    chlakemonster_randomizeTargets(start, end, 50.0f, -3050.0f);
                    chlakemonster_spawnTrailParticles(start, end, 50.0f, -3050.0f);
                    break;
                }
                if (arg0->unk58 <= 0.0f) {
                    _subaddieaudioquick_playSound(arg0, end, D_808020BC_chlakemonster);
                    arg0->unk58 = rand_fBounded(1.0f, 2.0f) * 0.15f;
                } else {
                    arg0->unk58 -= time_getDelta();
                }
            }
            if (!arg0->unk5F) {
                arg0->unk5F = sfxsource_playSoundList(0, arg0->position, D_808022C8_chlakemonster);
            } else {
                if (arg0->position[1] < -750.0f) {
                    arg0->actorDataf[7] = ml_map_f(arg0->position[1], -1000.0f, -850.0f, 0.0f, 32000.0f);
                }
                arg0->unk54 = ml_map_f(arg0->position[1], -1000.0f, 0.0f, 0.05f, 1.0f);
                sfxsource_setVolume(arg0->unk5F, arg0->actorDataf[7]);
                sfxsource_setPitch(arg0->unk5F, arg0->unk54);
                sfxsource_playSoundList(arg0->unk5F, arg0->actorDataf, 0);
            }
            break;
        case 3:
            if (arg0->unk5F) {
                if (arg0->actorDataf[7] > 500.0f) {
                    arg0->actorDataf[7] *= 0.7f;
                    if (arg0->unk54 > 0.05f) {
                        arg0->unk54 *= 0.7f;
                    }
                    sfxsource_setVolume(arg0->unk5F, arg0->actorDataf[7]);
                    sfxsource_setPitch(arg0->unk5F, arg0->unk54);
                    sfxsource_playSoundList(arg0->unk5F, arg0->actorDataf, 0);
                } else {
                    sfxsource_freeSfxsourceByIndex(arg0->unk5F);
                    arg0->unk5F = 0;
                }
            }
            break;
    }
}

s32 chlakemonster_actor301_eventHandler(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 7:
            chlakemonster_setProjectileState(arg0, 2);
            break;
        default:
            return FALSE;
    }
    return TRUE;
}

ActorData *chlakemonster_actor301_getActorData(void) {
    return &D_808022E0_chlakemonster;
}

void chlakemonster_actor370_init(Actor *arg0) {
    _chswitch_initStateFromFlag(arg0, FLAG_187_UNK);
    if (flag_getValue(FLAG_187_UNK)) {
        actor_disableCollision(arg0);
    }
}

void chlakemonster_actor370_free(Actor *arg0) {
}

s32 chlakemonster_actor370_eventHandler(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 7:
            event_sendToActorsOfType(0x301, 7, 0);
            actor_disableCollision(arg0);
            break;
        default:
            return FALSE;
    }
    return TRUE;
}

ActorData *chlakemonster_actor370_getActorData(void) {
    return &D_80802328_chlakemonster;
}
