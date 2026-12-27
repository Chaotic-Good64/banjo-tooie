#include "common.h"
#include "gameflags.h"
#include "core1/1E29B60.h"
#include "core2/1E9A960.h"
#include "core2/1EA9160.h"
#include "core2/1EB3750.h"
#include "core2/1EC8070.h"
#include "core2/1ECD070.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED4E30.h"
#include "core2/1ED8C80.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDED00.h"
#include "core2/1EDFED0.h"
#include "core2/1EE27C0.h"
#include "gc/dialogcamera.h"
#include "gl/cutDll.h"
#include "pl/su.h"
#include "su/baddieDll.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/baddiefind.h"
#include "su/baddiesect.h"
#include "su/deflect.h"

typedef struct {
    u8 pad0[0x28];
    u8 unk28; // sound source id
} Struct_chtiptup_actor;

typedef struct {
    u8 pad0[0x95];
    u8 pad95_1 : 7;
    u8 unk95_0 : 1;
} Struct_chtiptup_C70;

s32 _chbadshad_updateShadow(Actor *, f32 *, f32);
s32 _subaddieskeleton_tryGetReferencePosition(ActorMarker *, s32, f32 *);
s32 _subaddieskeleton_getReferenceOrActorPosition(ActorMarker *, s32, f32 *);
void actor_followPathThenDelete(Actor *);
void func_80105BAC(Actor *);
void chtiptup_checkDialogue(Actor *arg0);
void chtiptup_giveReward(Actor *arg0, s32 arg1, s32 arg2);
void chtiptup_handleDialogueEvent(Actor *arg0, s32 arg1, s32 arg2);
void chtiptup_spawnParticles(f32 *arg0, f32 *arg1, s32 arg2, f32 arg3, s32 *arg4);
void chtiptup_playAnimationSounds(Actor *arg0);
s32 chtiptup_handleCameraEvent(Actor *arg0, s32 arg1, s32 arg2);
void chtiptup_stopCamera(Actor *arg0);
void chtiptup_startDialogueCamera(Actor *arg0, s32 arg1, s32 arg2);
void chtiptup_switchToActorCamera(Actor *arg0, s32 arg1, s32 arg2);
void chtiptup_switchCamera(Actor *arg0, s32 arg1, s32 arg2);
void chtiptup_playRewardSounds(Actor *arg0);
void chtiptup_updatePathEffects(Actor *arg0);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chtiptup_Anim;

void chtiptup_updateState(Actor *actor);
void chtiptup_actor358_free(Actor *arg0);
void chtiptup_actor358_init(Actor *actor);
s32 chtiptup_actor358_eventHandler(Actor *actor, s32 arg1, s32 arg2);
void chtiptup_updateActor(Actor *actor);
void chtiptup_actor359_init(Actor *actor);
s32 chtiptup_actor359_eventHandler(Actor *actor, s32 arg1, s32 arg2);
void chtiptup_actor35A_update(Actor *actor);
void chtiptup_actor35A_init(Actor *actor);
s32 chtiptup_actor35A_eventHandler(Actor *actor, s32 arg1, s32 arg2);

subaddiedialog_UnkStruct1 D_80801360_chtiptup[7] = {
    { 1, 0xFF6, 1, 0 },
    { 1, -1, 2, 0 },
    { 512, 0x104D, 1, 0 },
    { 512, -2, 2, 0 },
    { 0x400, 0x104E, 1, 0 },
    { 0x400, -3, 2, 0 },
    { 0xFFFEDFFF, 0x120B, 3, 0 },
};

f32 D_80801398_chtiptup[4] = { 220.0f, 200.0f, 140.0f, 80.0f };

Struct_chtiptup_Anim D_808013A8_chtiptup[7] = {
    { 0.0f, 0, 0 },
    { 6.7f, 0x18A, 1 },
    { 6.7f, 0x18A, 1 },
    { 4.5f, 0x189, 1 },
    { 1.25f, 0x188, 2 },
    { 1.0f, 0x187, 257 },
    { 4.5f, 0x189, 1 },
};

Struct_chtiptup_Anim D_808013E0_chtiptup[8] = {
    { 0.0f, 0, 0 },
    { 7.18f, 0x184, 68 },
    { 7.18f, 0x184, 2 },
    { 2.0f, 0x185, 1 },
    { 0.8f, 0x186, 2 },
    { 0.67f, 0x18B, 1 },
    { 7.18f, 0x184, 2 },
    { 2.0f, 0x185, 1 },
};

Struct_chtiptup_Anim D_80801420_chtiptup[5] = {
    { 0.0f, 0, 0 },
    { 7.18f, 0x183, 68 },
    { 7.18f, 0x183, 2 },
    { 7.18f, 0x183, 132 },
    { 7.18f, 0x183, 2 },
};

ActorData D_80801448_chtiptup = {
    /*0x0*/ 0x2B9,
    /*0x2*/ 0x358,
    /*0x4*/ 0x6C8,
    /*0x6*/ 1,
    /*0x8*/ D_808013A8_chtiptup,
    /*0xC*/ func_80102EC0,
    /*0x10*/ chtiptup_updateState,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x5DC,
    /*0x1A*/ 0,
    /*0x1C*/ 1.6f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4,
    /*0x26*/ 0x100,
    /*0x28*/ chtiptup_actor358_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chtiptup_actor358_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8600,
    /*0x3E*/ 0x4412,
    /*0x40*/ chtiptup_actor358_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80801490_chtiptup = {
    /*0x0*/ 0x2BA,
    /*0x2*/ 0x359,
    /*0x4*/ 0x6C7,
    /*0x6*/ 1,
    /*0x8*/ D_808013E0_chtiptup,
    /*0xC*/ func_80102EC0,
    /*0x10*/ chtiptup_updateActor,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x5DC,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4,
    /*0x26*/ 0x140,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chtiptup_actor359_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8400,
    /*0x3E*/ 0x412,
    /*0x40*/ chtiptup_actor359_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_808014D8_chtiptup = {
    /*0x0*/ 0x2BB,
    /*0x2*/ 0x35A,
    /*0x4*/ 0x6C6,
    /*0x6*/ 1,
    /*0x8*/ D_80801420_chtiptup,
    /*0xC*/ chtiptup_actor35A_update,
    /*0x10*/ chtiptup_actor35A_update,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x5DC,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4,
    /*0x26*/ 0x68,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chtiptup_actor35A_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8200,
    /*0x3E*/ 0x2410,
    /*0x40*/ chtiptup_actor35A_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

u32 D_80801520_chtiptup[3] = { 0x00130417, 0x00163E80, 0x00000000 };
s32 D_8080152C_chtiptup[8] = { 0x000B0014, 0x00140000, 0x0000002D, 0x00C800FA, 0x001EFFFB, 0xFFFB001B, 0x00C8012C, 0x00000000 };
u32 D_8080154C_chtiptup[3] = { 0x00130410, 0x00166D60, 0x00000000 };
s32 D_80801558_chtiptup[4] = { 0x00130612, 0x000D0166, 0x01800016, 0x6D600000 };
s32 D_80801568_chtiptup[2] = { 0x0020E0E0, 0xE0C00000 };
subaddiedialog_UnkStruct2 D_80801570_chtiptup = { 188, 0, 350, 84, 0, 12, 6, 50, 2 };

s32 D_80801580_chtiptup[12] = {
    0x001D09C9, 0x00206046, 0x1EC80016, 0x00080022, 0x00660080, 0x009900CC, 0x00150033, 0x0099002B,
    0x009900CC, 0x000D0014, 0x002D0032, 0x00640000,
};

u32 D_808015B0_chtiptup[4] = { 0x00130626, 0x000D00C0, 0x00D90016, 0x46500000 };
u32 D_808015C0_chtiptup[3] = { 0x001304D7, 0x000D0166, 0x01800000 };
u32 D_808015CC_chtiptup[4] = { 0x00130449, 0x00162710, 0x000D00F3, 0x010C0000 };
f32 D_808015DC_chtiptup[4] = { 0.06f, 0.1f, 0.14f, -1.0f };

s16 D_808015EC_chtiptup[10] = {
    0x0306, 0x0013, 0x062F, 0x000D, 0x00F3, 0x010C, 0x0018, 0x0011,
    0x0000, 0x0000,
};

f32 D_80801600_chtiptup[8] = { 0.06f, 0.13f, 0.21f, 0.3f, 0.4f, 0.48f, 0.56f, -1.0f };
s32 D_80801620_chtiptup[3] = { 0x00130532, 0x000D0173, 0x018C0000 };
u32 D_8080162C_chtiptup[3] = { 0x0013043A, 0x000A017D, 0x00020000 };
s32 D_80801638_chtiptup[3] = { 0x0013061F, 0x000A00E6, 0x00000000 };

Vec2f D_80801644_chtiptup[3] = {
    { 0.0f, 0.0f },
    { 0.2f, 1.0f },
    { 0.45f, 0.0f },
};

u32 D_8080165C_chtiptup[3] = { 0x0013041D, 0x000A0133, 0x00020000 };
u32 D_80801668_chtiptup[3] = { 0x00130561, 0x00180002, 0x00000000 };
u32 D_80801674_chtiptup[2] = { 0x0013044A, 0x00020000 };
f32 D_8080167C_chtiptup[5] = { 0.48f, 0.5f, 0.85f, 0.88f, -1.0f };
u32 D_80801690_chtiptup[4] = { 0x0013041B, 0x000D00B3, 0x00CC0016, 0x3E800000 };
s32 D_808016A0_chtiptup[3] = { 0x0013063B, 0x000D00F3, 0x010C0000 };
s32 D_808016AC_chtiptup[5] = { 0x000C0000, 0x002D0064, 0x00960000, 0x00000000, 0x00000000 };

ActorData* chtiptup_actor358_getActorData()
{
    return &D_80801448_chtiptup;
}
ActorData* chtiptup_actor359_getActorData()
{
    return &D_80801490_chtiptup;
}
ActorData* chtiptup_actor35A_getActorData()
{
    return &D_808014D8_chtiptup;
}

void chtiptup_updateState(Actor *actor) {
    s32 *sparks;
    f32 position[3];

    _sudeflect_updateCylinderCollisions(actor->position, 250.0f, 0.0f, 70.0f, 0xE);
    chtiptup_playAnimationSounds(actor);
    switch (actor->unk70_10) {
        case 1:
            chtiptup_checkDialogue(actor);
            break;
        case 4:
            if (_subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80801520_chtiptup, 0.7f)) {
                chtiptup_spawnParticles(actor->position, actor->position, 8, 1.5f, D_8080152C_chtiptup);
            }
            if (actor_isAnimStopped(actor)) {
                func_80102424(actor, 5);
                _subaddieDll_entrypoint_4(actor, 1);
            }
            break;
        case 5:
            if (!actor_isAtPathEnd(actor) && timer_countDownRepeating(&actor->unk58, 2.4f)) {
                _subaddieaudioquick_playSound(actor, actor->position, D_80801558_chtiptup);
            }
            if (!main_getFrameCountBits(3)) {
                sparks = (actor_getPathProgress(actor) < 0.45f) ? NULL : D_80801568_chtiptup;
                ml_vec3f_copy(position, actor->position);
                ml_translateAngleDist(position, actor->rotation[1], 50.0f);
                position[1] -= 40.0f;
                chtiptup_spawnParticles(actor->position, position, 3, 1.0f, sparks);
            }
            func_80105834(actor);
            _subaddieaudioloop_update(actor, actor->position, !actor_isAtPathEnd(actor), D_8080154C_chtiptup);
            break;
    }
}

void chtiptup_actor358_init(Actor *actor) {
    Actor *other;

    if (collectable_isSpawned(0x20, 1) && !_glcutDll_isSpecialCutsceneActive()) {
        actor_mark_delete(actor);
        return;
    }
    actor->unk6C_0 = _subaddiesect_findSection(actor);
    _subaddiesect_snapToSection(actor, actor->unk6C_0, 0);
    other = _subaddiefind_findActorByPropId(0x359, 0);
    if (other != NULL) {
        actor->unk3C = other->marker;
    }
    actor_setPathSpeed(actor, 400.0f);
    if (_glcutDll_isSpecialCutsceneActive()) {
        func_80102424(actor, 6);
    }
}

void chtiptup_actor358_free(Actor *arg0) {
    ((Struct_chtiptup_actor *)arg0)->unk28 = _subaddieaudioloop_freeSource(((Struct_chtiptup_actor *)arg0)->unk28);
}

s32 chtiptup_actor358_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    s32 value;
    s32 unlocked;

    switch (arg1) {
        case 0x2E: {
            s16 *split = (s16 *)&arg2;

            chtiptup_handleDialogueEvent(actor, split[0], split[1]);
            return 1;
        }
        case 0x2F: {
            s16 *split = (s16 *)&arg2;

            chtiptup_giveReward(actor, split[0], split[1]);
            return 1;
        }
        case 0x52:
            _gcdialogcamera_setScaledView(D_80801398_chtiptup, actor->scale);
            return 1;
        case 0x57:
            return chtiptup_handleCameraEvent(actor, arg2 & 0xFFFF, (u32)(arg2 & 0xFFFF0000) >> 16);
        case 0xB:
            if (arg2 == 4) {
                chtiptup_stopCamera(actor);
                actorMarker_mark_delete(actor->unk3C);
                actor_mark_delete(actor);
                return 4;
            }
            return 3;
        case 0x95:
            ((Struct_chtiptup_actor *)actor)->unk28 = 0;
            break;
        case 0xB8:
            value = arg2 & 0xFFFF;
            unlocked = flag_getValue(FLAG_0BD_UNK);
            switch (value) {
                case 1:
                    return unlocked ? 0xFF8 : 0xFF7;
                case 2:
                    return unlocked ? 0xFF8 : 0x104F;
                case 3:
                    return unlocked ? 0xFF8 : 0xFF7;
            }
        default:
            return 0;
        case 0x29:
        case 0x2A:
            break;
    }
    return 1;
}

void chtiptup_checkDialogue(Actor *actor) {
    s32 dialog;
    subaddiedialog_UnkStruct1 *options = D_80801360_chtiptup;

    dialog = _subaddiedialog_tryStartDialogSet(actor, actor->position, &D_80801570_chtiptup, options, 7);
    if (dialog && _subaddiedialog_findDialogOption(actor, dialog, options, 7) != 3) {
        chtiptup_startDialogueCamera(actor, 2, 0);
    }
}

void chtiptup_giveReward(Actor *arg0, s32 arg1, s32 arg2) {
    chtiptup_switchCamera(arg0, 0x40, 0);
    collectable_spawnItem(0x20, 1, 0, 0, 0);
}

void chtiptup_handleDialogueEvent(Actor *actor, s32 arg1, s32 arg2) {
    if (arg1 == 0xFFA) {
        character_setControlState(character_getActiveIndex(), 0);
        func_80102424(actor, 4);
        chtiptup_switchToActorCamera(actor, 4, 0x30);
    } else {
        if (actor->actorData[5]) {
            chtiptup_stopCamera(actor);
        }
        func_80102424(actor, flag_getValue(FLAG_0BE_UNK) ? 3 : 1);
    }
}

void chtiptup_spawnParticles(f32 *arg0, f32 *arg1, s32 arg2, f32 arg3, s32 *arg4) {
    s32 sp24;
    s32 temp_v0;

    temp_v0 = func_800B53A4(arg2);
    sp24 = temp_v0;
    func_800BABB8(temp_v0, arg0, arg1, arg3, D_80801580_chtiptup);
    if (arg4 != NULL) {
        func_800BABB8(sp24, arg0, arg1, arg3, arg4);
    }
    particleEmitter_emitN(sp24, arg2);
}

void chtiptup_playAnimationSounds(Actor *actor) {
    switch (actor_getAnimIndex(actor)) {
        case 0x18A:
            _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_808015B0_chtiptup, 0.7f);
            _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_808015C0_chtiptup, 0.35f);
            _subaddieaudioquick_playAtAnimTimes(actor, actor->position, D_808015CC_chtiptup, (u32 *)D_808015DC_chtiptup);
            break;
        case 0x189:
            if (actor_findReachedAnimTime(actor, D_80801600_chtiptup)) {
                if (((Struct_chtiptup_actor *)actor)->unk28 == 0) {
                    ((Struct_chtiptup_actor *)actor)->unk28 = _subaddieaudioquick_newSoundSource(actor, actor->position);
                }
                sfxsource_playSoundList(((Struct_chtiptup_actor *)actor)->unk28, actor->position, D_808015EC_chtiptup);
            }
            break;
    }
}

s32 chtiptup_handleCameraEvent(Actor *arg0, s32 arg1, s32 arg2) {
    if (_gcdialogcamera_isDialogStateDifferent(arg1, arg2) != 0) {
        if (arg0->actorData[5] != 2) {
            chtiptup_startDialogueCamera(arg0, 2, 1);
        }
        return 2;
    }
    return 1;
}

void chtiptup_stopCamera(Actor *actor) {
    if (actor->actorData[5] != 0) {
        _capod_entrypoint_3(0, actor);
        actor->actorData[5] = 0;
    }
}

void chtiptup_startDialogueCamera(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg0->actorData[5]) {
    case 0:
        _capod_entrypoint_2(arg0->marker, 0x16, 0);
    case 1:
    case 3:
        _capod_entrypoint_8(1);
        arg0->actorData[5] = 2;
        _gcdialogcamera_setScaledView(D_80801398_chtiptup, arg0->scale);
        _gcdialogcamera_setFocusPosition(arg0->position);
        _gcdialogcamera_setFocusRotation(arg0->rotation);
        _gcdialogcamera_updatePlayerCamera();
    case 2:
        _capod_entrypoint_7(arg1, arg2);
    }
}

void chtiptup_switchToActorCamera(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg0->actorData[5]) {
    case 0:
        _capod_entrypoint_2(arg0->marker, 0x16, arg2, arg0);
        /* fallthrough */
    case 2:
    case 3:
        arg0->actorData[5] = 1;
        /* fallthrough */
    case 1:
        _capod_entrypoint_6(arg0->marker, arg1, arg2, arg0);
        return;
    }
}

void chtiptup_switchCamera(Actor *actor, s32 arg1, s32 arg2) {
    switch (actor->actorData[5]) {
        case 0:
            _capod_entrypoint_2(actor->marker, 0x16, arg2);
        case 1:
        case 2:
            actor->actorData[5] = 3;
        case 3:
            _capod_entrypoint_20(actor->marker, arg1, arg2);
            break;
    }
}

void chtiptup_updateActor(Actor *actor) {
    if (_subaddieskeleton_getReferenceOrActorPosition(actor->marker, 4, actor->actorDataf)) {
        _chbadshad_updateShadow(actor, actor->actorDataf, 0.8f);
    }
    switch (actor->unk70_10) {
        case 1:
            return;
        case 2: {
            Actor *other;

            chtiptup_playRewardSounds(actor);
            if (actor_isAnimStopped(actor)) {
                func_80102424(actor, 3);
                actor_enableCollision(actor);
                other = actorList_getFromMarker(actor->unk3C);
                character_setControlState(character_getActiveIndex(), 0);
                _subaddiedialog_show(other->marker, 0xFF9, 0xC, other->position, 0x54);
            }
            break;
        }
        case 3:
        case 7:
            if (actor_isAnimAt(actor, 0.2f)) {
                actor->unk64_19 = (s32)actor->unk64_19 ^ 1;
                if (actor->unk64_19) {
                    _subaddieaudioquick_playSound(actor, actor->position, D_80801620_chtiptup);
                }
            }
            break;
        case 4: {
            Actor *other;

            _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_8080162C_chtiptup, 0.4f);
            if (actor_isAnimStopped(actor)) {
                func_80102424(actor, 5);
                _subaddieDll_entrypoint_4(actor, 1);
                flag_setValueTrue(FLAG_0BE_UNK);
                other = actorList_getFromMarker(actor->unk3C);
                func_80102424(other, 3);
                _subaddieaudioquick_playSound(other, other->position, D_80801638_chtiptup);
                chtiptup_startDialogueCamera(other, 3, 1);
                _subaddiedialog_show(other->marker, 0xFFA, 0x46, other->position, 0x54);
                _subaddieDll_entrypoint_4(other, 1);
            }
            break;
        }
        case 5:
            chtiptup_updatePathEffects(actor);
            actor_setPathSpeed(actor, func_800F3780(actor_getAnimTimer(actor), D_80801644_chtiptup, 3) * 200.0f);
            actor_followPathThenDelete(actor);
            break;
        case 6:
            chtiptup_playRewardSounds(actor);
            if (actor_isAnimStopped(actor)) {
                func_80102424(actor, 7);
            }
            break;
    }
    if (character_getActionForTarget(character_getActiveIndex(), actor->marker) != 1) {
        character_pushOutOfSphere(character_getActiveIndex(), actor->actorDataf, 0.0f, 30.0f);
    }
}

void chtiptup_actor359_init(Actor *actor) {
    if (flag_getValue(FLAG_0BE_UNK) && !_glcutDll_isSpecialCutsceneActive()) {
        actor_mark_delete(actor);
        return;
    }
    actor->unk6C_0 = _subaddiesect_findSection(actor);
    _subaddiesect_snapToSection(actor, actor->unk6C_0, 0);
    if (_glcutDll_isSpecialCutsceneActive()) {
        func_80102424(actor, 6);
    } else if (flag_getValue(FLAG_0BD_UNK)) {
        func_80102424(actor, 3);
        actor_enableCollision(actor);
    } else {
        func_80102424(actor, 1);
        func_80103110(actor, 0);
        actor->unk64_16 = FALSE;
    }
    func_80105BAC(actor);
    ((Struct_chtiptup_C70 *)actor)->unk95_0 = TRUE;
}

s32 chtiptup_actor359_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    Actor *other;

    switch (arg1) {
        case 0x40:
            character_setControlStateWithPosition(character_getActiveIndex(), 2, actor->position);
            actor_disableCollision(actor);
            func_80102424(actor, 4);
            _subaddieDll_entrypoint_4(actor, 1);
            soundEffect_play(0xE);
            return 1;
        case 0x95:
            other = _subaddiefind_findActorByPropId(0x358, 0);
            if (other != NULL) {
                actor->unk3C = other->marker;
            }
            break;
        default:
            return 0;
    }
    return 1;
}

void chtiptup_playRewardSounds(Actor *actor) {
    _subaddieaudioquick_playAtAnimTime(actor, actor->actorDataf, D_8080165C_chtiptup, 0.02f);
    _subaddieaudioquick_playAtAnimTime(actor, actor->actorDataf, D_80801668_chtiptup, 0.14f);
    _subaddieaudioquick_playAtAnimTimes(actor, actor->actorDataf, D_80801674_chtiptup, D_8080167C_chtiptup);
}

void chtiptup_updatePathEffects(Actor *actor) {
    f32 sp44[3];
    f32 sp38[3];
    f32 sp2C[3];

    if (timer_countDownRepeating(&actor->unk58, 2.2f)) {
        _subaddieaudioquick_playSound(actor, actor->actorDataf, D_808016A0_chtiptup);
    }
    if (_subaddieaudioquick_playAtAnimTime(actor, actor->actorDataf, D_80801690_chtiptup, 0.1f)) {
        ml_vec3f_assign_value(sp44, actor->actorDataf[0], actor->position[1], actor->actorDataf[2]);
        ml_vec3f_assign_value(sp38, actor->actorDataf[0], actor->position[1], actor->actorDataf[2]);
        ml_vec3f_assign_value(sp2C, actor->actorDataf[0], actor->position[1], actor->actorDataf[2]);
        ml_translateAngleDist(sp44, actor->rotation[1], 20.0f);
        ml_translateAngleDist(sp38, actor->rotation[1] + 70.0f, 10.0f);
        ml_translateAngleDist(sp2C, actor->rotation[1] - 70.0f, 10.0f);
        sp44[1] -= 10.0f;
        chtiptup_spawnParticles(sp38, sp44, 1, 0.5f, D_808016AC_chtiptup);
        chtiptup_spawnParticles(sp2C, sp44, 1, 0.5f, D_808016AC_chtiptup);
    }
}

void chtiptup_actor35A_update(Actor *actor) {
    s32 character;

    if (_subaddieskeleton_tryGetReferencePosition(actor->marker, 4, actor->actorDataf)) {
        _chbadshad_updateShadow(actor, actor->actorDataf, 1.0f);
    }
    switch (actor->unk70_10) {
        case 1:
            character = _marker_getCharacterOnTop(actor->marker);
            if (character != -1) {
                character_checkInterruptWithMarker(character, 0x53, actor->marker);
            }
            break;
        case 2:
            if (actor_isAnimStopped(actor)) {
                func_80102424(actor, 3);
                flag_setValueTrue(FLAG_0BD_UNK);
            }
            break;
        case 3:
            character_pushOutOfSphere(character_getActiveIndex(), actor->actorDataf, 30.0f, 80.0f);
            break;
    }
}

void chtiptup_actor35A_init(Actor *actor) {
    actor->unk6C_0 = _subaddiesect_findSection(actor);
    _subaddiesect_snapToSection(actor, actor->unk6C_0, 0);
    if (_glcutDll_isSpecialCutsceneActive()) {
        func_80102424(actor, 4);
    } else if (flag_getValue(FLAG_0BD_UNK)) {
        actor_disableCollision(actor);
        func_80102424(actor, 3);
    } else {
        actor_enableMarkerCollision(actor);
        func_80102424(actor, 1);
    }
}

s32 chtiptup_actor35A_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x18: {
            Actor *other;
            Actor *tiptup;
            f32 position[3];

            ml_vec3f_copy(position, actor->position);
            ml_translateAngleDist(position, actor->rotation[1] + 40.0f, 150.0f);
            character_launchToPosition(character_getActiveIndex(), position);
            character_setControlStateWithPosition(character_getActiveIndex(), 2, actor->position);
            func_80102424(actor, 2);
            actor_disableCollision(actor);
            other = actorList_getFromMarker(actor->unk3C);
            tiptup = actorList_getFromMarker(other->unk3C);
            actor_disableMarkerCollision(actor);
            func_80102424(other, 2);
            func_80103110(other, 1);
            other->unk64_16 = TRUE;
            flag_setValueTrue(FLAG_0BC_UNK);
            chtiptup_switchToActorCamera(tiptup, 0xB, 0x820);
            return 1;
        }
        case 0x95: {
            Actor *other = _subaddiefind_findActorByPropId(0x359, 0);

            if (other != NULL) {
                actor->unk3C = other->marker;
            } else {
                actor->unk3C = NULL;
            }
            break;
        }
        case 0x40: {
            Actor *other = _subaddiefind_findActorByPropId(0x358, 0);

            if (other != NULL && other->unk70_10 == 1) {
                _subaddiedialog_show(other->marker, 0x1045, 0xE, other->position, 0x54);
                func_80102424(other, 2);
                return 1;
            }
            break;
        }
        default:
            return 0;
    }
    return 1;
}
