#include "common.h"
#include "gameflags.h"
#include "ca/pod.h"
#include "ch/bad/shad.h"
#include "gc/dialogcamera.h"
#include "gl/cutDll.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/baddiemarker.h"
#include "su/expression.h"
#include "core1/1E2D890.h"
#include "core2/1E691A0.h"
#include "core2/1EA9160.h"
#include "core2/1EAF950.h"
#include "core2/1EB3750.h"
#include "core2/1EB5980.h"
#include "core2/1EC8070.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDED00.h"
#include "core2/1EDFED0.h"
#include "core2/1EE1510.h"
#include "core2/1EE5DF0.h"

typedef struct {
    /* 0x00 */ f32 position[3];
    /* 0x0C */ f32 yaw;
    /* 0x10 */ s32 unk10;
} Struct_chmineprospector;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chmineprospector_eventArg;

Actor *actor_spawnWithPitchYaw(s32 id, f32 *pos, f32 *rot);
s32 _subaddiedialog_entrypoint_10(s32);
s32 chmineprospector_checkDialogue(Actor *actor, subaddiedialog_UnkStruct1 *arg1, volatile s32 arg2, s32 arg3);
void chmineprospector_playRandomSound(Actor *actor);
void chmineprospector_playAmbientSounds(Actor *actor);
void chmineprospector_playStateSounds(Actor *actor);
void chmineprospector_handleDialogueEvent(Actor *actor, s32 arg1, s32 arg2);
void chmineprospector_handleChoiceEvent(Actor *actor, s32 arg1, s32 arg2);
void chmineprospector_spawnMineCart(Actor *actor);
s32 chmineprospector_handleCameraEvent(Actor *actor, s32 arg1, s32 arg2);
void chmineprospector_stopCamera(Actor *actor);
void chmineprospector_startDialogueCamera(Actor *actor, s32 arg1, s32 arg2);
void chmineprospector_switchToActorCamera(Actor *actor, s32 arg1, s32 arg2);
void chmineprospector_playWalkingSounds(Actor *actor);
void chmineprospector_playIdleSounds(Actor *actor);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chmineprospector_Anim;

void chmineprospector_update(Actor *actor);
void chmineprospector_actor143_draw(Actor *actor, GraphicsBuffers *gfx);
void chmineprospector_stopExpression(Actor *actor);
void chmineprospector_init(Actor *actor);
s32 chmineprospector_eventHandler(Actor *actor, s32 arg1, s32 arg2);
void chmineprospector_actor151_init(Actor *actor);
void chmineprospector_updateState(Actor *actor);
void chmineprospector_actor152_init(Actor *actor);
s32 chmineprospector_actor152_eventHandler(Actor *actor, s32 arg1, Struct_chmineprospector_eventArg arg2);

subaddiedialog_UnkStruct1 D_80800F20_chmineprospector[7] = {
    { 1, 0xF8B, 1, 0 },
    { 1, 0xF8D, 2, 0 },
    { 512, 0xFB8, 1, 0 },
    { 512, 0xFBA, 2, 0 },
    { 0x400, 0xFB9, 1, 0 },
    { 0x400, 0xF8D, 2, 0 },
    { 0xFFFEDFFF, 0x120B, 3, 0 },
};

subaddiedialog_UnkStruct1 D_80800F58_chmineprospector[7] = {
    { 1, 0xF8C, 1, 0 },
    { 1, 0xF8E, 2, 0 },
    { 512, 0xFBB, 1, 0 },
    { 512, 0xFBD, 2, 0 },
    { 0x400, 0xFBC, 1, 0 },
    { 0x400, 0xFBE, 2, 0 },
    { 0xFFFEDFFF, 0x120B, 3, 0 },
};

subaddiedialog_UnkStruct1 D_80800F90_chmineprospector[4] = {
    { 1, 0xF8F, 2, 0 },
    { 512, 0xF8F, 2, 0 },
    { 0x400, 0xF8F, 2, 0 },
    { 0xFFFEDFFF, 0x120B, 3, 0 },
};

u32 D_80800FB0_chmineprospector[3] = { 0x001304E4, 0x000D00C0, 0x00CC0000 };
f32 D_80800FBC_chmineprospector[4] = { 220.0f, 180.0f, 180.0f, 160.0f };

Struct_chmineprospector_Anim D_80800FCC_chmineprospector[9] = {
    { 0.0f, 0, 0 },
    { 2.0f, 0x2A5, 9 },
    { 2.0f, 0x2A6, 10 },
    { 10.5f, 0x2A2, 9 },
    { 2.0f, 0x2A6, 146 },
    { 2.6f, 0x2A3, 10 },
    { 2.8f, 0x2A4, 9 },
    { 2.8f, 0x2A4, 9 },
    { 2.8f, 0x2A4, 9 },
};

Struct_chmineprospector_Anim D_80801014_chmineprospector[3] = {
    { 0.0f, 0, 0 },
    { 0.3f, 0x1DA, 1 },
    { 2.1f, 0x1DB, 1 },
};

ActorData D_8080102C_chmineprospector = {
    /*0x0*/ 0x195,
    /*0x2*/ 0x143,
    /*0x4*/ 0x790,
    /*0x6*/ 1,
    /*0x8*/ D_80800FCC_chmineprospector,
    /*0xC*/ chmineprospector_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chmineprospector_actor143_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4000,
    /*0x26*/ 0x122,
    /*0x28*/ chmineprospector_stopExpression,
    /*0x2C*/ NULL,
    /*0x30*/ 0x14,
    /*0x32*/ 0,
    /*0x34*/ chmineprospector_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8200,
    /*0x3E*/ 0x592,
    /*0x40*/ chmineprospector_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80801074_chmineprospector = {
    /*0x0*/ 0x1A6,
    /*0x2*/ 0x151,
    /*0x4*/ 0x791,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ func_80102EC0,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4000,
    /*0x26*/ 0x800,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chmineprospector_actor151_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0xC12,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_808010BC_chmineprospector = {
    /*0x0*/ 0x1A7,
    /*0x2*/ 0x152,
    /*0x4*/ 0x66D,
    /*0x6*/ 1,
    /*0x8*/ D_80801014_chmineprospector,
    /*0xC*/ func_80102EC0,
    /*0x10*/ chmineprospector_updateState,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 1.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4004,
    /*0x26*/ 0x120,
    /*0x28*/ chmineprospector_stopExpression,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chmineprospector_actor152_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8200,
    /*0x3E*/ 0x592,
    /*0x40*/ chmineprospector_actor152_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

u32 D_80801104_chmineprospector[2] = { 0x00130451, 0x00180000 };
subaddiedialog_UnkStruct2 D_8080110C_chmineprospector = { 130, 0, 300, 63, 0, 12, 6, 50, 2 };
u32 D_8080111C_chmineprospector[3] = { 0x001304E3, 0x000D00C0, 0x00CC0000 };
u32 D_80801128_chmineprospector[3] = { 0x00130419, 0x00162328, 0x00000000 };
u32 D_80801134_chmineprospector[4] = { 0x001304E5, 0x00166D60, 0x000D00C0, 0x00D90000 };

f32 D_80801144_chmineprospector[9] = {
    0.14f, 0.32f, 0.5f, 0.596f, 0.678f, 0.762f, 0.855f, 0.965f,
    -1.0f,
};

u32 D_80801168_chmineprospector[4] = { 0x00130419, 0x00161770, 0x000D0173, 0x018C0000 };
s32 D_80801178_chmineprospector[3] = { 0x00130419, 0x000D0119, 0x01330000 };
u32 D_80801184_chmineprospector[4] = { 0x00130419, 0x001636B0, 0x000A0119, 0x00000000 };
u32 D_80801194_chmineprospector[3] = { 0x00130451, 0x00163A98, 0x00000000 };
u32 D_808011A0_chmineprospector[3] = { 0x0013043A, 0x000D01CC, 0x01FD0000 };
f32 D_808011AC_chmineprospector[3] = { 0.27f, 0.5f, -1.0f };

ActorData* chmineprospector_actor143_getActorData()
{
    return &D_8080102C_chmineprospector;
}
ActorData* chmineprospector_actor151_getActorData()
{
    return &D_80801074_chmineprospector;
}
ActorData* chmineprospector_actor152_getActorData()
{
    return &D_808010BC_chmineprospector;
}
void chmineprospector_update(Actor *actor) {
    f32 sp34[3];

    _suexpression_update(actor_getAdditionalMem(actor, 1), actor->marker, 0);
    ml_vec3f_copy(sp34, &actor->actorDataf[4]);
    sp34[1] = actor->position[1];
    activePlayer_pushOutOfCylinder(sp34, 200.0f, -20.0f, ((s32)actor->unk70_10 < 5) ? 120.0f : 80.0f);
    if (actor->unk7C_12) {
        _chbadshad_updateShadow(actor, sp34, actor->scale);
    }
    switch (actor->unk70_10) {
        case 1:
            _suexpression_setPlayerGazeSuppression(actor_getAdditionalMem(actor, 1), 1);
            chmineprospector_playRandomSound(actor);
            if (flag_getValue(FLAG_05C_PROGRESS_DilbertaInGGM)) {
                chmineprospector_checkDialogue(actor, D_80800F58_chmineprospector, 7, 2);
            } else {
                chmineprospector_checkDialogue(actor, D_80800F20_chmineprospector, 7, 2);
            }
            break;
        case 2:
            if (actor_isAnimStopped(actor)) {
                func_80102424(actor, 3);
            }
            break;
        case 3:
            if (!actor_isAnimTimerInRange(actor, 0.38f, 0.8f)) {
                _suexpression_setPlayerGazeSuppression(actor_getAdditionalMem(actor, 1), 1);
            }
            chmineprospector_playAmbientSounds(actor);
            break;
        case 4:
            if (actor_isAnimStopped(actor)) {
                func_80102424(actor, 1);
            }
            break;
        case 5:
            if (actor_isAnimStopped(actor)) {
                chmineprospector_startDialogueCamera(actor, 3, 1);
                _subaddiedialog_show(actor->marker, 0xF90, 0xE, &actor->actorDataf[4], 0x3F);
                func_80102424(actor, 7);
            }
            _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80801104_chmineprospector, 0.8f);
            break;
        case 6:
            chmineprospector_playStateSounds(actor);
            chmineprospector_checkDialogue(actor, D_80800F90_chmineprospector, 4, 7);
            break;
        case 7:
            chmineprospector_playStateSounds(actor);
            break;
        case 8:
            chmineprospector_playStateSounds(actor);
            break;
    }
}

void chmineprospector_init(Actor *actor) {
    f32 sp28[6];
    Struct_chmineprospector *mem;

    mem = actor_getAdditionalMem(actor, 0);
    ml_vec3f_copy(&actor->actorDataf[4], actor->position);
    if (_subaddiemarker_getPoints(actor, 0x152, sp28, 1)) {
        ml_vec3f_copy(mem->position, sp28);
        mem->yaw = sp28[4];
    }
    if (_glcutDll_isSpecialCutsceneActive()) {
        func_80102424(actor, 8);
    } else if (flag_getValue(FLAG_083_UNK)) {
        func_80102424(actor, 6);
    }
}

void chmineprospector_actor143_draw(Actor *actor, GraphicsBuffers *gfx) {
    func_80101870(actor, gfx);
    if (!actor->unk7C_12) {
        return;
    }
    refPoints_getPosition(refPoints_getBuffer(), 4, &actor->actorDataf[4]);
    actor->actorDataf[5] = actor->position[1];
}

s32 chmineprospector_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    Struct_chmineprospector *mem;

    switch (arg1) {
        case 0xB:
            if (arg2 == 8) {
                chmineprospector_stopCamera(actor);
                return 4;
            }
            return 3;
        case 0x2E:
            chmineprospector_handleDialogueEvent(actor, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
            break;
        case 0x2F:
            chmineprospector_handleChoiceEvent(actor, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
            break;
        case 0x31:
            flag_setValueTrue(FLAG_083_UNK);
            func_80102424(actor, 5);
            break;
        case 0x3D:
            chmineprospector_spawnMineCart(actor);
            break;
        case 0x52:
            _gcdialogcamera_setScaledView(D_80800FBC_chmineprospector, actor->scale);
            _gcdialogcamera_setFocusPosition(&actor->actorDataf[4]);
            break;
        case 0x57:
            return chmineprospector_handleCameraEvent(actor, arg2 & 0xFFFF, (arg2 & 0xFFFF0000) >> 16);
        case 0x95:
            mem = actor_getAdditionalMem(actor, 0);
            _suexpression_initActorData(actor, 1, 0x3F);
            _suexpression_setGazeAngleLimits(actor_getAdditionalMem(actor, 1), 60.0f, 20.0f);
            mem->unk10 = 0;
            break;
        default:
            return 0;
    }
    return 1;
}

s32 chmineprospector_checkDialogue(Actor *actor, subaddiedialog_UnkStruct1 *arg1, volatile s32 arg2, s32 arg3) {
    subaddiedialog_UnkStruct2 *dialog = &D_8080110C_chmineprospector;
    s32 ret;

    if (arg3) {
    }
    dialog->unkE = arg3;
    ret = _subaddiedialog_tryStartDialogSet(actor, &actor->actorDataf[4], (s32)&D_8080110C_chmineprospector, (s32)arg1, arg2);
    if (ret == 0) {
        return 0;
    }
    switch (_subaddiedialog_findDialogOption(actor, ret, (s32)arg1, arg2)) {
        case 1:
            chmineprospector_startDialogueCamera(actor, 3, 0);
            break;
        case 2:
            chmineprospector_startDialogueCamera(actor, 3, 1);
            break;
    }
    return 1;
}

void chmineprospector_playRandomSound(Actor *actor) {
    if (rand_percentChance(0.2f)) {
        _subaddieaudioquick_playAtAnimTime(actor, &actor->actorDataf[4], D_80800FB0_chmineprospector, 0.8f);
    }
}

void chmineprospector_playAmbientSounds(Actor *actor) {
    _subaddieaudioquick_playAtAnimTime(actor, &actor->actorDataf[4], D_8080111C_chmineprospector, 0.03f);
    _subaddieaudioquick_playAtAnimTime(actor, &actor->actorDataf[4], D_80800FB0_chmineprospector, 0.65f);
}

void chmineprospector_playStateSounds(Actor *actor) {
    _subaddieaudioquick_playAtAnimTimes(actor, &actor->actorDataf[4], D_80801128_chmineprospector, (u32 *)D_80801144_chmineprospector);
    if (rand_percentChance(0.3f)) {
        _subaddieaudioquick_playAtAnimTime(actor, &actor->actorDataf[4], D_80801134_chmineprospector, 0.5f);
    }
}

void chmineprospector_handleDialogueEvent(Actor *actor, s32 arg1, s32 arg2) {
    s32 sp34;
    s32 sp30;
    s32 temp_v0;
    s32 temp_a1;

    if (arg1 == 0xF90) {
        collectable_spawnItem(0x10, 1, 0, 1, 0);
        chmineprospector_switchToActorCamera(actor, 8, 0x30);
        func_80102424(actor, 6);
        return;
    }
    sp34 = _subaddiedialog_findDialogOption(actor, arg1, (s32)D_80800F20_chmineprospector, 7);
    sp30 = _subaddiedialog_findDialogOption(actor, arg1, (s32)D_80800F58_chmineprospector, 7);
    temp_v0 = _subaddiedialog_findDialogOption(actor, arg1, (s32)D_80800F90_chmineprospector, 4);
    if (_subaddiedialog_entrypoint_10(temp_v0)) {
        chmineprospector_stopCamera(actor);
        func_80102424(actor, 6);
    } else if (sp34 == 1) {
        chmineprospector_stopCamera(actor);
        func_80102424(actor, 4);
        _glcutDll_startCutscene(0xB9, 0xC);
    } else if (!_subaddiedialog_entrypoint_10(sp30)) {
        temp_a1 = (actor->unk70_10 == 7) ? 6 : 4;
        chmineprospector_stopCamera(actor);
        func_80102424(actor, temp_a1);
    }
}

void chmineprospector_handleChoiceEvent(Actor *actor, s32 arg1, s32 arg2) {
    if (_subaddiedialog_entrypoint_10(_subaddiedialog_findDialogOption(actor, arg1, (s32)D_80800F58_chmineprospector, 7))) {
        chmineprospector_switchToActorCamera(actor, 1, 0x30);
        func_80108B04(actor, 0);
    }
}

void chmineprospector_spawnMineCart(Actor *actor) {
    Actor *spawned;
    ActorMarker *marker;
    f32 rotation[3];
    Struct_chmineprospector *mem;

    marker = actor->marker;
    mem = actor_getAdditionalMem(actor, 0);
    rotation[0] = 0.0f;
    rotation[1] = mem->yaw;
    spawned = actor_spawnWithPitchYaw(0x152, mem->position, rotation);
    actor = actorList_getFromMarker(marker);
    actor_copySpawnSettings(spawned, actor);
    actor_setPathSpeed(spawned, 450.0f);
}

s32 chmineprospector_handleCameraEvent(Actor *actor, s32 arg1, s32 arg2) {
    if (_gcdialogcamera_isDialogStateDifferent(arg1, arg2) != 0) {
        if (((Struct_chmineprospector *)actor_getAdditionalMem(actor, 0))->unk10 != 2) {
            chmineprospector_startDialogueCamera(actor, 2, 1);
        }
        return 2;
    }
    return 1;
}

void chmineprospector_stopCamera(Actor *actor) {
    Struct_chmineprospector *mem;

    mem = actor_getAdditionalMem(actor, 0);
    if (mem->unk10 != 0) {
        _capod_entrypoint_3(0);
        mem->unk10 = 0;
    }
}

void chmineprospector_startDialogueCamera(Actor *actor, s32 arg1, s32 arg2) {
    Struct_chmineprospector *mem;

    mem = actor_getAdditionalMem(actor, 0);
    switch (mem->unk10) {
        case 0:
            _capod_entrypoint_2(actor->marker, 0xF, 0);
            /* fallthrough */
        case 1:
            _capod_entrypoint_8(1);
            mem->unk10 = 2;
            _gcdialogcamera_setScaledView(D_80800FBC_chmineprospector, actor->scale);
            _gcdialogcamera_setFocusPosition(&actor->actorDataf[4]);
            _gcdialogcamera_setFocusRotation(actor->rotation);
            _gcdialogcamera_updatePlayerCamera();
            /* fallthrough */
        case 2:
            _capod_entrypoint_7(arg1, arg2);
            break;
    }
}

void chmineprospector_switchToActorCamera(Actor *actor, s32 arg1, s32 arg2) {
    Struct_chmineprospector *mem;

    mem = actor_getAdditionalMem(actor, 0);
    switch (mem->unk10) {
        case 0:
            _capod_entrypoint_2(actor->marker, 0xF, arg2);
            /* fallthrough */
        case 2:
            mem->unk10 = 1;
            /* fallthrough */
        case 1:
            _capod_entrypoint_6(actor->marker, arg1, arg2);
            break;
    }
}

void chmineprospector_updateState(Actor *actor) {
    _suexpression_update(actor_getAdditionalMem(actor, 1), actor->marker, 0);
    activePlayer_pushOutOfCylinder(actor->position, 60.0f, 0, 40.0f);
    if (actor->unk70_10) {
    }
    switch (actor->unk70_10) {
        case 1:
            func_80105834(actor);
            if (actor_hasPassedPathProgress(actor, 0.2f)) {
                _subaddiedialog_show(actor->marker, 0xF91, 6, actor->position, 0x32);
            }
            if (actor_hasPassedPathProgress(actor, 0.6f)) {
                event_sendToActorsOfType(0x143, 0x31, 0);
            }
            if (actor_isAtPathEnd(actor)) {
                func_80102424(actor, 2);
            }
            chmineprospector_playWalkingSounds(actor);
            break;
        case 2:
            chmineprospector_playIdleSounds(actor);
            break;
    }
}

void chmineprospector_actor152_init(Actor *actor) {
    if (!flag_getValue(FLAG_05C_PROGRESS_DilbertaInGGM) && !_glcutDll_isSpecialCutsceneActive()) {
        actor_mark_delete(actor);
        return;
    }
    if (flag_getValue(FLAG_083_UNK) || _glcutDll_isSpecialCutsceneActive()) {
        spline_getPointAtProgress(spline_get(actor_getPathState(actor)->track), 0.999f, actor->position);
        func_80102424(actor, 2);
    } else if (actor->unk7A_5) {
        actor_mark_delete(actor);
        return;
    }
    actor_setPathSpeed(actor, 450.0f);
}

s32 chmineprospector_actor152_eventHandler(Actor *actor, s32 arg1, Struct_chmineprospector_eventArg arg2) {
    switch (arg1) {
        case 0x95:
            _suexpression_initActorData(actor, 1, 0x32);
            _suexpression_setGazeAngleLimits(actor_getAdditionalMem(actor, 1), 60.0f, 20.0f);
            break;
        default:
            return 0;
    }
    return 1;
}

void chmineprospector_playWalkingSounds(Actor *actor) {
    _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80801168_chmineprospector, 0.5f);
    if (rand_percentChance(0.1f)) {
        _subaddieaudioquick_playSound(actor, actor->position, D_80801178_chmineprospector);
    }
}

void chmineprospector_playIdleSounds(Actor *actor) {
    _subaddieaudioquick_playAtAnimTimes(actor, actor->position, D_80801184_chmineprospector, (u32 *)D_808011AC_chmineprospector);
    _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80801194_chmineprospector, 0.75f);
    _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_808011A0_chmineprospector, 0.6f);
}

void chmineprospector_actor151_init(Actor *actor)
{
}
void chmineprospector_stopExpression(Actor *actor) {
    if (actor_getAdditionalMem(actor, 1) != NULL) {
        _suexpression_free(actor, 1);
    }
}
