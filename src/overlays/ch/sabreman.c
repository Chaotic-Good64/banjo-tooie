#include "common.h"
#include "gameflags.h"
#include "core1/1E29B60.h"
#include "core2/1E691A0.h"
#include "core2/1E93440.h"
#include "core2/1E97EF0.h"
#include "core2/1E99980.h"
#include "core2/1E9A960.h"
#include "core2/1EA4CD0.h"
#include "core2/1EA5180.h"
#include "core2/1EA9160.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1EB5980.h"
#include "core2/1EB5E70.h"
#include "core2/1EC3810.h"
#include "core2/1EC8070.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED4E30.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC070.h"
#include "core2/1EDC7B0.h"
#include "core2/1EE1510.h"
#include "core2/1EE27C0.h"
#include "core2/1EE4020.h"
#include "core2/1EE4270.h"
#include "core2/1EE5DF0.h"
#include "ca/pod.h"
#include "ch/baddiesetup.h"
#include "gc/dialogcamera.h"
#include "gl/cutDll.h"
#include "su/baddieDll.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/baddiefade.h"
#include "su/baddielink.h"
#include "su/baddieskeleton.h"
#include "su/baddietaxi.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0x80A];
    s32 unk810[2];
    s16 unk818;
    s16 unk81A[3];
    s16 unk820;
} Struct_chsabreman_mem;

typedef struct {
    u8 pad0[0x50];
    s32 unk50;
} Struct_chsabreman_actor;

typedef struct {
    s16 position[3];
    u8 pad6[6];
    u32 unkC_31 : 9;
} Struct_chsabreman_cube;

typedef struct {
    f32 unk0[3];
} Struct_chsabreman_times3;

s32 _chlifeforcespell_spawn(Actor **, f32 *, s32, f32, s32);
void _chlifeforcespell_updateColor(Actor *, ActorMarker *, f32 *);
extern s32 _chsabreman_getTaxiCallbacks;
s32 _gccubesearch_findByActorIdAtPosition(s32, s32, f32 *);
void _subaddiepalette_setModelPalette(Actor *, void *, s32);
void _subaddiepalette_updateBlend(Actor *, void *);
void _subaddiepalette_startBlend(Actor *, void *, s32, f32);
void _subaddiepalette_apply(Actor *, void *, s32);
void _subaddiepalette_setTimer(Actor *, void *);
s32 _subaddietaxi_updateTransition(Actor *, s32);
s32 _subaddietaxi_loadLocation(Actor *, s32);
void _subaddietaxi_saveLocation(Actor *, s32);
s32 _subaddietaxi_updateFall(Actor *, s32);
s32 _subaddietaxi_entrypoint_12(Actor *, s32);
void _subaddietaxi_entrypoint_14(Actor *, s32);
s32 _subaddietaxi_updateFadeOut(Actor *, s32);
s32 _subaddieskeleton_getBonePosition(Actor *, s32, f32 *);
void _sudeflect_updateSphereCollisions(f32 *, f32, f32, s32);
s32 actor_sendOnscreenEvent(Actor *);

s32 chsabreman_initProgressState(Actor *actor);
void chsabreman_drawAppendages(Actor *actor, s32 arg1);
void chsabreman_handleTaxiEvent(Actor *actor, s32 arg1);
f32 chsabreman_getGroundHeight(Actor *actor);
void chsabreman_facePlayer(Actor *actor);
void chsabreman_setState(Actor *actor, s32 arg1);
void chsabreman_playAnimationEffects(Actor *actor);
s32 chsabreman_handleCameraEvent(Actor *actor, s32 arg1, s32 arg2);
void chsabreman_stopCamera(Actor *actor);
void chsabreman_startCamera(Actor *actor, s32 arg1, s32 arg2);
void chsabreman_switchCamera(Actor *actor, s32 arg1, s32 arg2);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chsabreman_Anim;

s32 func_80800F74_chsabreman(s32 arg0, f32 *arg1, f32 *arg2);
void chsabreman_scheduleTaxiSpawn(s32 arg0, s32 *arg1, s32 arg2, s32 arg3);
void chsabreman_actor346_update(Actor *actor);
void chsabreman_actor346_draw(Actor *actor, void *arg1);
s32 chsabreman_actor346_eventHandler(Actor *actor, s32 arg1, s32 arg2);
void chsabreman_actor347_update(Actor *actor);
void chsabreman_actor347_draw(Actor *actor, GraphicsBuffers *arg1);
void chsabreman_actor347_init(Actor *actor);
void chsabreman_actor1FE_update(Actor *actor);
void chsabreman_actor1FE_draw(Actor *actor, GraphicsBuffers *arg1);
void chsabreman_actor1FE_init(Actor *actor);
s32 chsabreman_actor1FE_eventHandler(Actor *actor, s32 arg1, s32 arg2);

void *D_80801BE0_chsabreman[2] = {
    func_80800F74_chsabreman,
    chsabreman_scheduleTaxiSpawn,
};

f32 D_80801BE8_chsabreman[4] = { 260.0f, 245.0f, 245.0f, 180.0f };

subaddiedialog_UnkStruct1 D_80801BF8_chsabreman[5] = {
    { 1, 0x1272, 2, 0 },
    { 512, 0x1272, 2, 0 },
    { 0x400, 0x1272, 2, 0 },
    { 0x1000, 0x1272, 2, 0 },
    { 0xFFFEDFFF, 0x120B, 3, 0 },
};

subaddiedialog_UnkStruct1 D_80801C20_chsabreman[4] = {
    { 0x401, 0x1274, 2, 0 },
    { 512, 0x12DA, 2, 0 },
    { 0x1000, 0x12DB, 2, 0 },
    { 0xFFFEDFFF, 0x120B, 3, 0 },
};

Struct_chsabreman_Anim D_80801C40_chsabreman[26] = {
    { 0.0f, 0, 0 },
    { 5.36f, 0x2F7, 32 },
    { 5.36f, 0x2F7, 32 },
    { 5.36f, 0x2F7, 2 },
    { 1.02f, 0x2F8, 2 },
    { 5.65f, 0x2F9, 1 },
    { 5.65f, 0x2F9, 1 },
    { 1.2f, 0x2FA, 2 },
    { 7.8f, 0x2FC, 1 },
    { 2.67f, 0x2FB, 2 },
    { 7.8f, 0x2FC, 1 },
    { 7.8f, 0x2FC, 1 },
    { 7.8f, 0x2FC, 1 },
    { 7.8f, 0x2FC, 1 },
    { 7.8f, 0x2FC, 1 },
    { 7.8f, 0x2FC, 1 },
    { 7.8f, 0x2FC, 1 },
    { 7.8f, 0x2FC, 1 },
    { 7.8f, 0x2FC, 1 },
    { 1.4f, 0x2FD, 1 },
    { 1.4f, 0x2FD, 1 },
    { 1.4f, 0x2FD, 1 },
    { 0.7f, 0x2FE, 2 },
    { 1.93f, 0x2FF, 1 },
    { 1.93f, 0x2FF, 1 },
    { 7.8f, 0x2FC, 1 },
};

Struct_chsabreman_Anim D_80801D10_chsabreman[4] = {
    { 0.0f, 0, 0 },
    { 5.36f, 0x2EC, 32 },
    { 5.36f, 0x2EC, 2 },
    { 5.36f, 0x2EC, 132 },
};

ActorData D_80801D30_chsabreman = {
    /*0x0*/ 0xB0,
    /*0x2*/ 0x346,
    /*0x4*/ 0x7EF,
    /*0x6*/ 1,
    /*0x8*/ D_80801C40_chsabreman,
    /*0xC*/ chsabreman_actor346_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chsabreman_actor346_draw,
    /*0x18*/ 0xBB8,
    /*0x1A*/ 0,
    /*0x1C*/ 2.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x84,
    /*0x26*/ 0x164,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0x824,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8400,
    /*0x3E*/ 0x10,
    /*0x40*/ chsabreman_actor346_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80801D78_chsabreman = {
    /*0x0*/ 0xB0,
    /*0x2*/ 0x347,
    /*0x4*/ 0x7EF,
    /*0x6*/ 23,
    /*0x8*/ D_80801C40_chsabreman,
    /*0xC*/ chsabreman_actor347_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chsabreman_actor347_draw,
    /*0x18*/ 0xBB8,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0x7F1,
    /*0x24*/ 0x84,
    /*0x26*/ 0x20,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chsabreman_actor347_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8400,
    /*0x3E*/ 0x2412,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80801DC0_chsabreman = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x1FE,
    /*0x4*/ 0x7ED,
    /*0x6*/ 1,
    /*0x8*/ D_80801D10_chsabreman,
    /*0xC*/ chsabreman_actor1FE_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chsabreman_actor1FE_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x80C,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chsabreman_actor1FE_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2A02,
    /*0x40*/ chsabreman_actor1FE_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

subaddiedialog_UnkStruct2 D_80801E08_chsabreman[1] = { { 0, 0, 300, 170, 0, 14, 6, 60, 0 } };
Struct_chsabreman_times3 D_80801E18_chsabreman = { { 0.24f, 0.28f, -1.0f } };
Struct_chsabreman_times3 D_80801E24_chsabreman = { { 0.1f, 0.6f, -1.0f } };
s16 D_80801E30_chsabreman[8] = { 0x0013, 0x0404, 0x000D, 0x00F3, 0x010C, 0x0016, 0x2710, 0x0000 };
s16 D_80801E40_chsabreman[8] = { 0x0013, 0x03FF, 0x000D, 0x00F3, 0x010C, 0x0016, 0x4650, 0x0000 };
s16 D_80801E50_chsabreman[8] = { 0x0013, 0x056B, 0x000D, 0x00D9, 0x00F3, 0x0016, 0x4650, 0x0000 };

s16 D_80801E60_chsabreman[22] = {
    0x0410, 0x001D, 0x09DD, 0x0022, 0x0033, 0x0040, 0x004C, 0x0059,
    0x0015, 0x0033, 0x00B3, 0x002D, 0x001E, 0x0028, 0x002A, 0x000C,
    0x0033, 0x0100, 0x0180, 0x000F, 0x0000, 0x0000,
};

s16 D_80801E8C_chsabreman[8] = { 0x0013, 0x05CA, 0x000D, 0x00F3, 0x010C, 0x0018, 0x0000, 0x0000 };

f32 D_80801E9C_chsabreman[10] = {
    0.26f, 0.29f, 0.32f, 0.35f, 0.5f, 0.53f, 0.56f, 0.59f,
    0.62f, -1.0f,
};

s16 D_80801EC4_chsabreman[8] = { 0x0013, 0x05C5, 0x0018, 0x000D, 0x00F3, 0x010C, 0x0000, 0x0000 };

s16 D_80801ED4_chsabreman[20] = {
    0x001D, 0x09DD, 0x0022, 0x004C, 0x0059, 0x0066, 0x0073, 0x0015,
    0x0033, 0x00B3, 0x002A, 0x000C, 0x0033, 0x0100, 0x0180, 0x000E,
    0x0005, 0x000F, 0x0000, 0x0000,
};

s16 D_80801EFC_chsabreman[6] = { 0x0013, 0x04A2, 0x0016, 0x36B0, 0x0000, 0x0000 };
s16 D_80801F08_chsabreman[6] = { 0x0013, 0x0417, 0x0016, 0x36B0, 0x0000, 0x0000 };

s16 D_80801F14_chsabreman[12] = {
    0x0013, 0x05C8, 0x000D, 0x00F3, 0x010C, 0x0016, 0x36B0, 0x0001,
    0x003C, 0x0384, 0x0000, 0x0000,
};

s16 D_80801F2C_chsabreman[12] = {
    0x0013, 0x05C9, 0x000D, 0x00F3, 0x010C, 0x0016, 0x36B0, 0x0001,
    0x003C, 0x0384, 0x0000, 0x0000,
};

s16 D_80801F44_chsabreman[12] = {
    0x0013, 0x0449, 0x000D, 0x00D9, 0x00F3, 0x0016, 0x2EE0, 0x0001,
    0x003C, 0x0384, 0x0000, 0x0000,
};

f32 D_80801F5C_chsabreman[4] = { 0.3f, 0.36f, 0.42f, -1.0f };
s16 D_80801F6C_chsabreman[6] = { 0x0013, 0x0417, 0x0016, 0x36B0, 0x0000, 0x0000 };
s16 D_80801F78_chsabreman[8] = { 0x0306, 0x0001, 0x003C, 0x0384, 0x0007, 0x0016, 0x36B0, 0x0000 };
s16 D_80801F88_chsabreman[8] = { 0x0013, 0x05C6, 0x000D, 0x00F3, 0x010C, 0x0011, 0x0000, 0x0000 };
s16 D_80801F98_chsabreman[7] = { 0x0013, 0x05C7, 0x000D, 0x00F3, 0x010C, 0x0011, 0x0000 };

void *chsabreman_getTaxiCallbacks(void) {
    return D_80801BE0_chsabreman;
}

ActorData *chsabreman_actor346_getActorData() {
    return &D_80801D30_chsabreman;
}

ActorData *chsabreman_actor347_getActorData() {
    return &D_80801D78_chsabreman;
}

ActorData *chsabreman_actor1FE_getActorData() {
    return &D_80801DC0_chsabreman;
}

s32 chsabreman_initProgressState(Actor *actor) {
    Struct_chsabreman_mem *mem = actor_getAdditionalMem(actor, 0);

    actor_setScale(actor, 0.45f);
    func_801088A8(actor, 0x10002000, 0, 0);
    _subaddielink_init(mem->unk810);
    if (_glcutDll_isSpecialCutsceneActive()) {
        _subaddiepalette_setModelPalette(actor, actor_getAdditionalMem(actor, 0), 0x7F1);
        func_80102424(actor, 0x19);
        actor->position[1] = chsabreman_getGroundHeight(actor);
        return 1;
    }
    switch (flag_getMultipleValue(FLAG_1CA_PROGRESS_SABREMAN_STATE_1, 2)) {
        case 0:
            func_8010A85C(actor, 2);
            _subaddiepalette_setModelPalette(actor, actor_getAdditionalMem(actor, 0), 0x7F0);
            func_80108B04(actor, 0);
            chsabreman_setState(actor, 1);
            actor_disableCollision(actor);
            actor->unk74_20 = FALSE;
            break;
        case 1:
            _subaddiepalette_setModelPalette(actor, actor_getAdditionalMem(actor, 0), 0x7F0);
            if (taxi_getState(0xB) == 1) {
                func_80108B04(actor, 0);
            }
            chsabreman_setState(actor, 5);
            actor_enableCollision(actor);
            actor->position[1] = chsabreman_getGroundHeight(actor);
            break;
        case 2:
            _subaddiepalette_setModelPalette(actor, actor_getAdditionalMem(actor, 0), 0x7F1);
            chsabreman_setState(actor, 0xA);
            actor_enableCollision(actor);
            actor->position[1] = chsabreman_getGroundHeight(actor);
            break;
        case 3:
            actor_mark_delete(actor);
            return 0;
    }
    return 1;
}

void chsabreman_actor346_update(Actor *actor) {
    Struct_chsabreman_mem *mem = actor_getAdditionalMem(actor, 0);
    s32 sp60 = 2;
    s32 sp5C = 8;
    s32 var_v0 = 0; // dialog entry, later the text id
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];

    switch (actor->unk70_10) {
        case 1:
            break;
        case 2:
            if (timer_reachedZero(&actor->unk58)) {
                chsabreman_setState(actor, 3);
                event_sendToActorsOfType(0x1FE, 0xA, 0);
                func_8010A85C(actor, 1);
                actor->unk74_20 = TRUE;
            }
            break;
        case 3:
            if (actor_isAnimStopped(actor)) {
                chsabreman_setState(actor, 4);
            }
            break;
        case 4:
            if (actor_isAnimStopped(actor)) {
                chsabreman_startCamera(actor, 3, 1);
                actor_enableCollision(actor);
                _subaddiedialog_show(actor->marker, 0x1271, 0xE, actor->position, 0xAA);
                chsabreman_setState(actor, 6);
                flag_setMultipleValue(FLAG_1CA_PROGRESS_SABREMAN_STATE_1, 1, 2);
            }
            break;
        case 5:
            sp5C = 0;
            D_80801E08_chsabreman[var_v0].unkE = 6;
            _subaddiedialog_tryStartDialogSet(actor, actor->position, &D_80801E08_chsabreman[var_v0], D_80801BF8_chsabreman, 5);
            break;
        case 7:
            if (actor_isAnimStopped(actor)) {
                _subaddieDll_entrypoint_4(actor, 0);
                if (((Struct_chsabreman_actor *)actor)->unk50 >= 3) {
                    character_setControlState(character_getActiveIndex(), 0);
                    if (!character_isUninterruptible(character_getActiveIndex())) {
                        _subaddiepalette_startBlend(actor, actor_getAdditionalMem(actor, 0), 0x7F1, 3.0f);
                        chsabreman_setState(actor, 8);
                        chsabreman_switchCamera(actor, 1, 0x30);
                    } else {
                        chsabreman_setState(actor, 5);
                    }
                } else {
                    chsabreman_setState(actor, 5);
                }
            }
            break;
        case 8:
            if (((Struct_chsabreman_mem *)actor_getAdditionalMem(actor, 0))->unk4 == 0) {
                chsabreman_setState(actor, 9);
                actor->unk64_20 = FALSE;
            }
            break;
        case 9:
            if (actor_isAnimAt(actor, 0.23f)) {
                event_sendToActorsOfType(0x1FE, 0x48, 3);
                actor->unk64_20 = TRUE;
            }
            if (actor_isAnimStopped(actor)) {
                var_v0 = character_includedInTransformMask(character_getActiveIndex(), 0x400) ? 0x12D9 : 0x1273;
                chsabreman_setState(actor, 0xB);
                flag_setMultipleValue(FLAG_1CA_PROGRESS_SABREMAN_STATE_1, 2, 2);
                chsabreman_startCamera(actor, 2, 1);
                _subaddiedialog_show(actor->marker, var_v0, 0xE, actor->position, 0xAA);
            }
            break;
        case 10:
            chsabreman_facePlayer(actor);
            D_80801E08_chsabreman[var_v0].unkE = 0xB;
            _subaddiedialog_tryStartDialogSet(actor, actor->position, &D_80801E08_chsabreman[var_v0], D_80801C20_chsabreman, 4);
            break;
        case 11:
            chsabreman_facePlayer(actor);
            break;
        case 13:
            sp60 = 0;
            break;
        case 14:
            sp60 = 0;
            chsabreman_facePlayer(actor);
            if (_subaddietaxi_updateTransition(actor, 0xB)) {
                chsabreman_setState(actor, 0x11);
                _subaddiedialog_show(actor->marker, 0x1275, 0xE, actor->position, 0xAA);
                flag_setMultipleValue(FLAG_1CA_PROGRESS_SABREMAN_STATE_1, 3, 2);
            }
            break;
        case 15:
            if (_subaddietaxi_updateFall(actor, 0xB) && _subaddietaxi_loadLocation(actor, 0xB)) {
                _subaddietaxi_entrypoint_14(actor, 0xB);
                chsabreman_setState(actor, 0x12);
                actor_enableCollision(actor);
            }
            sp60 = _subaddietaxi_entrypoint_12(actor, 0xB);
            break;
        case 16:
            chsabreman_facePlayer(actor);
            break;
        case 17:
            chsabreman_facePlayer(actor);
            break;
        case 18:
            if (_subaddietaxi_updateFadeOut(actor, 0xB)) {
                chsabreman_setState(actor, 0xC);
            }
            break;
        case 19:
            ml_vec3s_to_vec3f(sp4C, mem->unk81A);
            actor->unk54 = func_80102D78(actor, sp4C);
            func_80102BF8(actor, 0.1f, 4.0f, 150.0f);
            if (actor_isNearIdealYaw(actor, 8.0f)) {
                chsabreman_setState(actor, 0x14);
                actor->actorDataf[3] = 50.0f;
            }
            break;
        case 20:
            ml_vec3s_to_vec3f(sp40, mem->unk81A);
            actor->unk54 = func_80102D78(actor, sp40);
            func_80102BF8(actor, 0.1f, 4.0f, 150.0f);
            actor_updateMovement(actor, 0x1005);
            if (ml_vec3f_distance_sq(actor->position, sp40) < 2500.0f) {
                chsabreman_setState(actor, 0x15);
            }
            break;
        case 21:
            actor->unk54 = mem->unk818;
            func_80102BF8(actor, 0.1f, 4.0f, 150.0f);
            if (actor_isNearIdealYaw(actor, 8.0f)) {
                chsabreman_setState(actor, 0x16);
            }
            break;
        case 22:
            if (actor_isAnimStopped(actor)) {
                chsabreman_setState(actor, 0x17);
            }
            break;
        case 23:
            if (!func_800C0638() && timer_reachedZero_dupe(&actor->unk58) && player_isCachedWithinRange(actor->position, 0x190) && actor->unk58 <= 0.0f) {
                _subaddiedialog_show(actor->marker, rand_iBounded(0, 3) + 0x1293, 0, actor->position, 0xAA);
                func_80102424(actor, 0x18);
                actor->unk58 = rand_fBounded(8.0f, 12.0f);
            }
            break;
        case 24:
            break;
    }
    _subaddietaxi_saveLocation(actor, 0xB);
    _subaddiepalette_updateBlend(actor, actor_getAdditionalMem(actor, 0));
    chsabreman_playAnimationEffects(actor);
    if ((sp60 | sp5C) && _subaddieskeleton_getBonePosition(actor, 1, sp34)) {
        _sudeflect_updateSphereCollisions(sp34, 0.0f, 90.0f, sp60 | sp5C);
    }
}

s32 chsabreman_actor346_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    Struct_chsabreman_mem *mem;
    Actor *other;

    switch (arg1) {
        case 0x3E:
            if (flag_getMultipleValue(FLAG_1CA_PROGRESS_SABREMAN_STATE_1, 2) == 2 && _subaddietaxi_isInteractionAllowed(actor, 0xB)) {
                chsabreman_setState(actor, 0xD);
            }
            break;
        case 0x40:
            if (flag_getMultipleValue(FLAG_1CA_PROGRESS_SABREMAN_STATE_1, 2) == 1 && actor->unk70_10 == 5) {
                soundEffect_play(0xE);
                chsabreman_setState(actor, 7);
                _subaddieDll_entrypoint_4(actor, 1);
                ((Struct_chsabreman_actor *)actor)->unk50++;
                if (((Struct_chsabreman_actor *)actor)->unk50 == 3) {
                    character_setControlStateWithPosition(character_getActiveIndex(), 2, actor->position);
                }
            }
            break;
        case 0x3D:
            mem = actor_getAdditionalMem(actor, 0);
            switch (arg2) {
                case 0:
                    other = actor_spawnChild(0x1FE, &actor);
                    _subaddielink_setMarker(mem->unk810, other->marker);
                    actor_setScale(other, actor->scale);
                    other->unk3C = actor->marker;
                    break;
                case 1:
                    actor->unk3C = _chlifeforcespell_spawn(&actor, actor->position, 0x64, 4.0f, 0x12);
                    chsabreman_switchCamera(actor, 0x1B, 0x30);
                    break;
            }
            break;
        case 0x2E:
            switch (actor->unk70_10) {
                case 6:
                    chsabreman_stopCamera(actor);
                    chsabreman_setState(actor, 5);
                    _subaddieDll_entrypoint_4(actor, 0);
                    break;
                case 11:
                    chsabreman_stopCamera(actor);
                    chsabreman_setState(actor, 0xA);
                    break;
                case 24:
                    chsabreman_setState(actor, 0x17);
                    break;
            }
            if (*(s16 *)&arg2 == 0x1275) {
                func_800C01A8(0x64, 0);
                chsabreman_switchCamera(actor, 8, 0x2030);
                collectable_spawnItem(0x3F, 1, NULL, 1, NULL);
            }
            break;
        case 0xB:
            if (arg2 == 8) {
                chsabreman_stopCamera(actor);
                chsabreman_setState(actor, 0x13);
                return 4;
            }
            return 3;
        case 0x44:
            chsabreman_handleTaxiEvent(actor, arg2);
            break;
        case 0x4B:
            func_80108B04(actor, 1);
            _subaddieDll_entrypoint_4(actor, 1);
            chsabreman_setState(actor, 2);
            actor->unk58 = 14.0f;
            break;
        case 0x4C:
            actor->unk3C = NULL;
            break;
        case 0x52:
            _gcdialogcamera_setScaledView(D_80801BE8_chsabreman, actor->scale);
            break;
        case 0x1F:
            chsabreman_drawAppendages(actor, arg2);
            break;
        case 0x57:
            return chsabreman_handleCameraEvent(actor, arg2 & 0xFFFF, (arg2 & 0xFFFF0000) >> 0x10);
        case 0x95:
            ((Struct_chsabreman_actor *)actor)->unk50 = 0;
            if (_glcutDll_isSpecialCutsceneActive() || _subaddietaxi_claimRouteAndSaveDestination(actor, 0xB, &_chsabreman_getTaxiCallbacks, 3)) {
                chsabreman_initProgressState(actor);
            } else if (actor->unk7A_5) {
                actor_mark_delete(actor);
            }
            break;
        case 0x29:
            _subaddiepalette_setTimer(actor, actor_getAdditionalMem(actor, 0));
            break;
        default:
            return 0;
    }
    return 1;
}

void chsabreman_actor346_draw(Actor *actor, void *arg1) {
    s32 link;

    if (actor_drawModelWithCallback(actor, actor_sendOnscreenEvent)) {
        link = _subaddielink_getActor(((Struct_chsabreman_mem *)actor_getAdditionalMem(actor, 0))->unk810);
        if (link) {
            actor_drawModel(link, arg1);
        }
    }
}

void chsabreman_drawAppendages(Actor *actor, s32 arg1) {
    s32 anim = actor_getAnimIndex(actor);
    f32 sp40[3];
    f32 sp34[3];
    s32 sp30;
    s32 sp2C;
    s32 sp28;

    if (actor->unk3C != NULL) {
        _subaddiefade_getColor(actor, sp34);
        _chlifeforcespell_updateColor(actor, actor->unk3C, sp40);
        _subaddiefade_setColor(actor, sp40);
        actor_preDraw(actor);
        _subaddiefade_setColor(actor, sp34);
    } else {
        actor_preDraw(actor);
    }
    switch (anim) {
        case 0x2FB:
            sp30 = actor_getAnimTimer(actor) < 0.602f ? TRUE : FALSE;
            sp2C = actor_isAnimTimerInRange(actor, 0.602f, 0.819f);
            modelRender_setAppendageVisibility(5, 1);
            modelRender_setAppendageVisibility(3, 0);
            modelRender_setAppendageVisibility(6, sp30 && actor->unk64_20);
            modelRender_setAppendageVisibility(4, sp2C);
            break;
        case 0x2FA:
            sp28 = actor_isAnimTimerInRange(actor, 0.33f, 0.93f);
            modelRender_setAppendageVisibility(5, !sp28);
            modelRender_setAppendageVisibility(3, sp28);
            modelRender_setAppendageVisibility(6, 0);
            modelRender_setAppendageVisibility(4, 0);
            break;
        default:
            modelRender_setAppendageVisibility(5, 1);
            modelRender_setAppendageVisibility(3, 0);
            modelRender_setAppendageVisibility(6, 0);
            modelRender_setAppendageVisibility(4, 0);
            break;
    }
    _subaddiepalette_apply(actor, actor_getAdditionalMem(actor, 0), arg1);
}

void chsabreman_scheduleTaxiSpawn(s32 arg0, s32 *arg1, s32 arg2, s32 arg3) {
    if (flag_getMultipleValue(FLAG_1CA_PROGRESS_SABREMAN_STATE_1, 2) != 3) {
        _chbaddiesetup_addCallbackWithSixArgs((s32 *)&_subaddietaxi_spawn, arg0, arg1[0], arg1[1], arg1[2], arg2, arg3);
    }
}

s32 func_80800F74_chsabreman(s32 arg0, f32 *arg1, f32 *arg2) {
    s32 temp_v0;
    s32 sp28;

    if (map_getCurrent() == 0x127) {
        temp_v0 = _gccubesearch_findByActorIdAtPosition(0x154, 0, arg1);
        if (temp_v0 != 0) {
            ml_vec3s_to_vec3f(arg2, temp_v0);
            sp28 = func_800CBC3C(arg2);
            if (func_800CBC3C(arg1) == sp28) {
                return 2;
            }
        }
    }
    func_800C05B8(0x1276, 1, 0, 0, 0, 0, 0);
    return 1;
}

void chsabreman_handleTaxiEvent(Actor *actor, s32 arg1) {
    Struct_chsabreman_mem *mem;
    f32 position[3];
    Struct_chsabreman_cube *cube;

    mem = (Struct_chsabreman_mem *)actor_getAdditionalMem(actor, 0);
    if (!chsabreman_initProgressState(actor)) {
        return;
    }
    switch (taxi_getState(arg1)) {
        case 1:
            break;
        case 3:
            _subaddietaxi_startFall(actor, arg1, 0xF);
            break;
        case 4:
            ml_vec3s_to_vec3f(position, _gccubesearch_findByActorIdAtPosition(0x154, 0, actor->position));
            cube = (Struct_chsabreman_cube *)_gccubesearch_findByActorIdAtPosition(0x347, 0, actor->position);
            ml_vec3s_copy(mem->unk81A, cube->position);
            mem->unk818 = cube->unkC_31;
            actor_disableCollision(actor);
            _subaddietaxi_startTransition(actor, arg1, position, 0xE);
            break;
        case 6:
            chsabreman_setState(actor, 0x10);
            actor_disableCollision(actor);
            break;
    }
}

f32 chsabreman_getGroundHeight(Actor *actor) {
    f32 top[3];
    f32 bottom[3];
    f32 hit[3];

    ml_vec3f_copy(top, actor->position);
    ml_vec3f_copy(bottom, actor->position);
    top[1] += 100.0f;
    bottom[1] -= 400.0f;
    mapModel_checkFloorCollision(top, bottom, hit, actor->unk14);
    return bottom[1];
}

void chsabreman_facePlayer(Actor *actor) {
    f32 position[3];

    func_8010D600(position);
    actor->unk54 = func_80102D78(actor, position);
    func_80102BF8(actor, 0.1f, 4.0f, 150.0f);
}

void chsabreman_setState(Actor *actor, s32 arg1) {
    func_80102424(actor, arg1);
}

void chsabreman_playAnimationEffects(Actor *actor) {
    switch (actor_getAnimIndex(actor)) {
        case 0x2F7: {
            Struct_chsabreman_times3 times = D_80801E18_chsabreman;

            _subaddieaudioquick_playAtAnimTimes(actor, actor->position, D_80801E30_chsabreman, times.unk0);
            _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80801E40_chsabreman, 0.2f);
            break;
        }
        case 0x2F9: {
            f32 start[3];
            f32 end[3];

            if (actor_isAnimAt(actor, 0.02f)) {
                if (_subaddieskeleton_tryGetReferencePosition(actor->marker, 5, start)) {
                    ml_vec3f_copy(end, start);
                    ml_translateAngleDist(end, actor->rotation[1], -50.0f);
                    end[1] += 30.0f;
                    func_800BABB8(0, start, end, 1.0f, D_80801E60_chsabreman);
                }
                _subaddieaudioquick_playSound(actor, actor->position, D_80801E50_chsabreman);
            }
            _subaddieaudioquick_playAtAnimTimes(actor, actor->position, D_80801E8C_chsabreman, D_80801E9C_chsabreman);
            break;
        }
        case 0x2FA: {
            f32 position[3];

            _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80801EC4_chsabreman, 0.0f);
            _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80801E30_chsabreman, 0.75f);
            if (actor_getAnimTimer(actor) < 0.7f && main_getFrameCountBits(1) && _subaddieskeleton_tryGetReferencePosition(actor->marker, 4, position)) {
                particleEmitter_spawnFromCommands(position, NULL, 1.0f, 1, D_80801ED4_chsabreman);
            }
            break;
        }
        case 0x2FB:
            _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80801EFC_chsabreman, 0.6f);
            _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80801F08_chsabreman, 0.8f);
            break;
        case 0x2FC:
            _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80801F14_chsabreman, 0.025f);
            _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80801F2C_chsabreman, 0.12f);
            _subaddieaudioquick_playAtAnimTimes(actor, actor->position, D_80801F44_chsabreman, D_80801F5C_chsabreman);
            break;
        case 0x2FD: {
            Struct_chsabreman_times3 times = D_80801E24_chsabreman;

            _subaddieaudioquick_playAtAnimTimes(actor, actor->position, D_80801E30_chsabreman, times.unk0);
            break;
        }
        case 0x2FE:
            _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80801F6C_chsabreman, 0.8f);
            break;
        case 0x2FF:
            if (actor->unk5F == 0) {
                actor->unk5F = sfxsource_playSoundList(0, actor->position, D_80801F78_chsabreman);
            }
            if (actor->unk5F != 0) {
                if (actor_isAnimAt(actor, 0.0f)) {
                    sfxsource_playSoundList(actor->unk5F, actor->position, D_80801F88_chsabreman);
                }
                if (actor_isAnimAt(actor, 0.65f)) {
                    sfxsource_playSoundList(actor->unk5F, actor->position, D_80801F98_chsabreman);
                }
            }
            break;
    }
}

void chsabreman_actor347_init(Actor *actor) {
    actor_setScale(actor, 0.45f);
    if (flag_getMultipleValue(FLAG_1CA_PROGRESS_SABREMAN_STATE_1, 2) != 3) {
        actor_mark_delete(actor);
    }
}

void chsabreman_actor347_update(Actor *actor) {
    f32 position[3];

    if (_subaddieskeleton_getBonePosition(actor, 1, position)) {
        _sudeflect_updateSphereCollisions(actor->position, 0.0f, 100.0f, 0xA);
    }
    chsabreman_playAnimationEffects(actor);
}

void chsabreman_actor347_draw(Actor *actor, GraphicsBuffers *arg1) {
    modelRender_setAppendageVisibility(5, 1);
    modelRender_setAppendageVisibility(3, 0);
    modelRender_setAppendageVisibility(6, 0);
    modelRender_setAppendageVisibility(4, 0);
    func_80101870(actor, arg1);
}

s32 chsabreman_handleCameraEvent(Actor *actor, s32 arg1, s32 arg2) {
    Struct_chsabreman_mem *mem;

    if (_gcdialogcamera_isDialogStateDifferent(arg1, arg2) != 0) {
        mem = actor_getAdditionalMem(actor, 0);
        if (mem != NULL && mem->unk820 != 2) {
            chsabreman_startCamera(actor, 2, 1);
        }
        return 2;
    }
    return 1;
}

void chsabreman_stopCamera(Actor *actor) {
    Struct_chsabreman_mem *mem = actor_getAdditionalMem(actor, 0);

    if (mem->unk820 != 0) {
        _capod_entrypoint_3(0);
        mem->unk820 = 0;
    }
}

void chsabreman_startCamera(Actor *actor, s32 arg1, s32 arg2) {
    Struct_chsabreman_mem *mem = actor_getAdditionalMem(actor, 0);

    switch (mem->unk820) {
        case 0:
            _capod_entrypoint_2(actor->marker, 0xE, 0);
            /* fallthrough */
        case 1:
            _capod_entrypoint_8(1);
            mem->unk820 = 2;
            _gcdialogcamera_setScaledView(D_80801BE8_chsabreman, actor->scale);
            _gcdialogcamera_setFocusPosition(actor->position);
            _gcdialogcamera_setFocusRotation(actor->rotation);
            _gcdialogcamera_updatePlayerCamera();
            /* fallthrough */
        case 2:
            _capod_entrypoint_7(arg1, arg2);
            break;
    }
}

void chsabreman_switchCamera(Actor *actor, s32 arg1, s32 arg2) {
    Struct_chsabreman_mem *mem = actor_getAdditionalMem(actor, 0);

    switch (mem->unk820) {
        case 0:
            _capod_entrypoint_2(actor->marker, 0xE, arg2);
            /* fallthrough */
        case 2:
            mem->unk820 = 1;
            /* fallthrough */
        case 1:
            _capod_entrypoint_6(actor->marker, arg1, arg2);
            break;
    }
}

void chsabreman_actor1FE_init(Actor *actor) {
    if (flag_getMultipleValue(FLAG_1CA_PROGRESS_SABREMAN_STATE_1, 2) > 0) {
        func_80102424(actor, 3);
        func_80103110(actor, 0);
    }
    if (flag_getMultipleValue(FLAG_1CA_PROGRESS_SABREMAN_STATE_1, 2) >= 2) {
        actor->unk64_20 = TRUE;
    }
    actor_setDrawListBit(actor, 2);
}

void chsabreman_actor1FE_update(Actor *actor) {
    switch (actor->unk70_10) {
        case 2:
            if (actor_isAnimStopped(actor)) {
                func_80102424(actor, 3);
                func_80103110(actor, 0);
            }
            break;
        case 3:
            break;
    }
}

void chsabreman_actor1FE_draw(Actor *actor, GraphicsBuffers *arg1) {
    modelRender_setAppendageVisibility(3, actor->unk64_20 ? 0 : 1);
    modelRender_setAppendageVisibility(4, 1);
    modelRender_setAppendageVisibility(5, 1);
    func_80101870(actor, arg1);
}

s32 chsabreman_actor1FE_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0xA:
            func_80102424(actor, 2);
            break;
        case 0x48:
            actor->unk64_20 = TRUE;
            break;
        default:
            return 0;
    }
    return 1;
}
