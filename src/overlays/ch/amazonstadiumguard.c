#include "common.h"
#include "gameflags.h"
#include "ca/pod.h"
#include "core2/1E99980.h"
#include "core2/1EB3750.h"
#include "core2/1EB45C0.h"
#include "core2/1EC3810.h"
#include "core2/1EC8070.h"
#include "core2/1ED8C80.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EE5DF0.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/baddieskeleton.h"
#include "su/expression.h"

s32 _chbadshad_updateSkeletonShadow(Actor *, s32, f32, f32 *);
s32 _sudeflect_updateCylinderCollisions(f32 *, f32, f32, f32, s32);
s32 _sudeflect_updateBoxPlayerCollisions(f32 *, f32 *, f32 *, f32 *, s32);
void _sudeflect_applyPlayerDeflect(s32, f32 *);
void actor_setAnimTransitionDuration(Actor *, f32);
s32 player_getCachedMoveCategory(void);
void chamazonstadiumguard_handleDialogResult(Actor *, s32, s32);
void chamazonstadiumguard_updateGuardState(Actor *);
void chamazonstadiumguard_showFormDialog(Actor *);
void chamazonstadiumguard_showFinalDialog(Actor *);
void chamazonstadiumguard_playVoice(Actor *);

typedef struct {
    u8 pad0[0x4];
    f32 unk4;
    f32 unk8;
    f32 unkC;
    u8 pad10[0x18];
    f32 unk28;
    f32 unk2C;
    f32 unk30;
} Struct_ch_amazonstadiumguard_arg0;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chamazonstadiumguard_arg2;

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chamazonstadiumguard_Anim;

void chamazonstadiumguard_update(Actor *arg0);
void chamazonstadiumguard_free(Actor* arg0);
void chamazonstadiumguard_init(Struct_ch_amazonstadiumguard_arg0 *arg0);
s32 chamazonstadiumguard_eventHandler(Actor *arg0, s32 arg1, Struct_chamazonstadiumguard_arg2 arg2);

f32 D_808006B0_chamazonstadiumguard[2] = { -6221.0f, -5709.0f };

Struct_chamazonstadiumguard_Anim D_808006B8_chamazonstadiumguard[9] = {
    { 0.0f, 0, 0 },
    { 7.0f, 0x199, 0 },
    { 1.1f, 0x19A, 74 },
    { 4.0f, 0x19B, 73 },
    { 4.0f, 0x19B, 0 },
    { 3.0f, 0x19C, 74 },
    { 7.0f, 0x199, 585 },
    { 7.0f, 0x199, 0 },
    { 7.0f, 0x199, 0 },
};

ActorData D_80800700_chamazonstadiumguard = {
    /*0x0*/ 0x15F,
    /*0x2*/ 0x116,
    /*0x4*/ 0x661,
    /*0x6*/ 1,
    /*0x8*/ D_808006B8_chamazonstadiumguard,
    /*0xC*/ chamazonstadiumguard_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x1F40,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x160,
    /*0x28*/ chamazonstadiumguard_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chamazonstadiumguard_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8600,
    /*0x3E*/ 0x6502,
    /*0x40*/ chamazonstadiumguard_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

f32 D_80800748_chamazonstadiumguard[3] = { -200.0f, -100.0f, -550.0f };
f32 D_80800754_chamazonstadiumguard[3] = { 200.0f, 450.0f, -50.0f };
f32 D_80800760_chamazonstadiumguard[4] = { 230.0f, 160.0f, 100.0f, 100.0f };
subaddiedialog_UnkStruct0 D_80800770_chamazonstadiumguard = { 89, 300, 0xF0A, 0, 0xFFFFFFFF, 0, 0, 48, 0, 14, 0, 0, 4 };
subaddiedialog_UnkStruct0 D_8080078C_chamazonstadiumguard = { 88, 300, 0xF09, 0xF0B, 513, 0x120E, 0, 48, 0, 14, 0, 0, 4 };
subaddiedialog_UnkStruct0 D_808007A8_chamazonstadiumguard = { 0, 300, 0, 0xF0C, 128, 0, 0, 48, 0, 14, 0, 0, 7 };
u32 D_808007C4_chamazonstadiumguard[3] = { 0x00130564, 0x000D00F3, 0x010C0000 };
f32 D_808007D0_chamazonstadiumguard[4] = { 0.68f, 0.8f, 0.92f, -1.0f };

ActorData* chamazonstadiumguard_getActorData()
{
    return &D_80800700_chamazonstadiumguard;
}

void chamazonstadiumguard_init(Struct_ch_amazonstadiumguard_arg0 *arg0) {
    arg0->unk28 = (f32) arg0->unk4;
    arg0->unk2C = (f32) arg0->unk8;
    arg0->unk30 = (f32) arg0->unkC;
}

void chamazonstadiumguard_update(Actor *arg0) {
    s32 deflect;
    f32 sp48[3];
    f32 sp3C[3];
    f32 scale;
    s32 pad;

    deflect = FALSE;
    if (actor_getAdditionalMem(arg0, 1)) {
        _suexpression_update(actor_getAdditionalMem(arg0, 1), arg0->marker, 0);
    }
    switch (arg0->unk70_10) {
        case 1:
            deflect = TRUE;
            chamazonstadiumguard_updateGuardState(arg0);
            chamazonstadiumguard_playVoice(arg0);
            break;
        case 2:
            deflect = TRUE;
            if (actor_isAnimStopped(arg0)) {
                func_80102424(arg0, 3);
            }
            break;
        case 3:
            deflect = TRUE;
            if (!player_isCachedWithinRange(arg0->position, 0x1F4)) {
                actor_setAnimTransitionDuration(arg0, 0.5f);
                func_80102424(arg0, 1);
            } else {
                chamazonstadiumguard_showFormDialog(arg0);
            }
            break;
        case 4:
            deflect = TRUE;
            break;
        case 5:
            if (actor_isAnimStopped(arg0)) {
                if (_subaddieskeleton_tryGetReferencePosition(arg0->marker, 4, sp48)) {
                    arg0->position[0] = sp48[0];
                    arg0->position[2] = sp48[2];
                } else {
                    arg0->position[0] = D_808006B0_chamazonstadiumguard[0];
                    arg0->position[2] = D_808006B0_chamazonstadiumguard[1];
                }
                actor_updateMarkerTransform(arg0);
                actor_setAnimSmoothTransition(arg0, 0);
                func_80102424(arg0, 6);
            }
            break;
        case 6:
            chamazonstadiumguard_showFinalDialog(arg0);
            chamazonstadiumguard_playVoice(arg0);
            if (!func_800DB9B0() && !player_isCachedWithinRange(arg0->position, 0xBB8) && !arg0->unk7C_12) {
                ml_vec3f_copy(arg0->position, &arg0->actorDataf[4]);
                actor_updateMarkerTransform(arg0);
                func_80102424(arg0, 1);
            }
            break;
        case 7:
            chamazonstadiumguard_playVoice(arg0);
            break;
        case 8:
            chamazonstadiumguard_playVoice(arg0);
            break;
    }
    if (arg0->unk7C_12) {
        scale = (s32)arg0->unk70_10 >= 5 ? 0.8f : 1.0f;
        if (_chbadshad_updateSkeletonShadow(arg0, 3, 2.5f, sp3C) && (_sudeflect_updateCylinderCollisions(sp3C, 350.0f, 0.0f, scale * 160.0f, 0xA) & 2)) {
            _sudeflect_applyPlayerDeflect(9, arg0->position);
        }
    }
    if (deflect) {
        _sudeflect_updateBoxPlayerCollisions(&arg0->actorDataf[4], arg0->rotation, D_80800748_chamazonstadiumguard, D_80800754_chamazonstadiumguard, 2);
    }
}

void chamazonstadiumguard_free(Actor* arg0) 
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_free(arg0, 1);
    }
}

s32 chamazonstadiumguard_eventHandler(Actor *arg0, s32 arg1, Struct_chamazonstadiumguard_arg2 arg2) {
    switch (arg1) {
    case 0x2E:
        chamazonstadiumguard_handleDialogResult(arg0, arg2.unk0, arg2.unk2);
        break;
    case 0x52:
        _gcdialogcamera_setScaledView(D_80800760_chamazonstadiumguard, arg0->scale);
        break;
    case 0x95:
        if (_glcutDll_isSpecialCutsceneActive()) {
            func_80102424(arg0, 8);
        } else if (map_getReturnMap() == 4) {
            arg0->position[0] = D_808006B0_chamazonstadiumguard[0];
            arg0->position[2] = D_808006B0_chamazonstadiumguard[1];
            actor_updateMarkerTransform(arg0);
            actor_setAnimSmoothTransition(arg0, 0);
            func_80102424(arg0, 6);
        }
        break;
    case 0x29:
        _suexpression_initActorData(arg0, 1, 0x30);
        _suexpression_setGazeAngleLimits(actor_getAdditionalMem(arg0, 1), 65.0f, 15.0f);
        break;
    case 0x2A:
        if (actor_getAdditionalMem(arg0, 1)) {
            _suexpression_free(arg0, 1);
        }
        break;
    default:
        return 0;
    }
    return 1;
}

void chamazonstadiumguard_handleDialogResult(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0xF0A:
            func_800C01A8(0x64, 0);
            _capod_entrypoint_13(arg0->marker, NULL, 0x24, 0x2010);
            func_80102424(arg0, 5);
            break;
        case 0xF0C:
            func_80102424(arg0, 6);
            break;
        case 0xF09:
        case 0xF0B:
            func_80102424(arg0, 3);
            break;
    }
}

void chamazonstadiumguard_updateGuardState(Actor *arg0) {
    if (player_isCachedWithinRange(arg0->position, 0x1F4) && player_getCachedMoveCategory() != 5 && player_getCachedMoveCategory() != 0xA) {
        if (player_getCachedTransformation() == 8) {
            func_80102424(arg0, flag_getValue(FLAG_059_UNK) ? 5 : 2);
        } else {
            func_80102424(arg0, 2);
        }
    }
}

void chamazonstadiumguard_showFormDialog(Actor *arg0) {
    if (player_getCachedTransformation() == 8) {
        _subaddiedialog_tryStartConfiguredDialog(arg0, arg0->position, &D_80800770_chamazonstadiumguard);
        return;
    }
    _subaddiedialog_tryStartConfiguredDialog(arg0, arg0->position, &D_8080078C_chamazonstadiumguard);
}

void chamazonstadiumguard_showFinalDialog(Actor *arg0) {
    _subaddiedialog_tryStartConfiguredDialog(arg0, arg0->position, &D_808007A8_chamazonstadiumguard);
}

void chamazonstadiumguard_playVoice(Actor *arg0) {
    _subaddieaudioquick_playAtAnimTimes(arg0, arg0->position, D_808007C4_chamazonstadiumguard, D_808007D0_chamazonstadiumguard);
}
