#include "common.h"
#include "gameflags.h"
#include "ca/pod.h"
#include "ch/appearfx.h"
#include "ch/bad/shad.h"
#include "core2/1E691A0.h"
#include "core2/1E8BFE0.h"
#include "core2/1E93440.h"
#include "core2/1E99980.h"
#include "core2/1E9A960.h"
#include "core2/1EAAD80.h"
#include "core2/1EB3750.h"
#include "core2/1EB45C0.h"
#include "core2/1EB5980.h"
#include "core2/1EC8070.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED4E30.h"
#include "core2/1ED8C80.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDED00.h"
#include "core2/1EE1510.h"
#include "core2/1EE5DF0.h"
#include "gc/cubesearch.h"
#include "gc/dialogcamera.h"
#include "gl/cutDll.h"
#include "gs/propctrl.h"
#include "su/baddiedialog.h"
#include "su/baddieitem.h"
#include "su/baddieskeleton.h"
#include "su/expression.h"

typedef struct {
    f32 duration;
    u16 animId;
    u16 unk6;
} Struct_chcaptainblubber_state;

typedef struct {
    f32 unk0[3];
} Struct_chcaptainblubber_times3;

typedef struct {
    f32 unk0[4];
} Struct_chcaptainblubber_times4;

typedef struct {
    f32 unk0[7];
} Struct_chcaptainblubber_times7;

void camera_copyFixedPosition(f32 *);

void chcaptainblubber_updateAnimationSounds(Actor *actor);
void chcaptainblubber_updateShadow(Actor *actor);

void chcaptainblubber_updateActor(Actor *actor);
void chcaptainblubber_free(Actor *arg0);
void chcaptainblubber_init(Actor *actor);
s32 chcaptainblubber_eventHandler(Actor *actor, ActorEventId arg1, s32 arg2);

Struct_chcaptainblubber_state D_80801650_chcaptainblubber[14] = {
    { 0.0f, 0, 0 },
    { 9.5f, 345, 1 },
    { 9.5f, 345, 1 },
    { 9.5f, 345, 1 },
    { 9.5f, 345, 1 },
    { 9.5f, 345, 1 },
    { 1.2f, 448, 66 },
    { 1.2f, 346, 577 },
    { 0.7f, 447, 65 },
    { 1.2f, 346, 66 },
    { 0.7f, 447, 65 },
    { 1.2f, 346, 65 },
    { 3.5f, 379, 322 },
    { 2.0f, 365, 322 },
};

f32 D_808016C0_chcaptainblubber[3] = { 352.0f, 0.0f, -425.0f };
f32 D_808016CC_chcaptainblubber[3] = { 636.0f, 0.0f, -340.0f };
f32 D_808016D8_chcaptainblubber[4] = { 280.0f, 120.0f, 160.0f, 150.0f };
Struct_chcaptainblubber_times4 D_808016E8_chcaptainblubber = { { 0.72f, 0.775f, 0.83f, -1.0f } };
Struct_chcaptainblubber_times3 D_808016F8_chcaptainblubber = { { 0.24f, 0.7f, -1.0f } };
Struct_chcaptainblubber_times3 D_80801704_chcaptainblubber = { { 0.43f, 0.98f, -1.0f } };
Struct_chcaptainblubber_times3 D_80801710_chcaptainblubber = { { 0.42f, 0.92f, -1.0f } };
Struct_chcaptainblubber_times7 D_8080171C_chcaptainblubber = { { 0.06f, 0.15f, 0.24f, 0.33f, 0.42f, 0.51f, -1.0f } };
Struct_chcaptainblubber_times3 D_80801738_chcaptainblubber = { { 0.66f, 0.77f, -1.0f } };

s32 D_80801744_chcaptainblubber[10] = {
    0x001D09C9, 0x002B0100, 0x01800022, 0x00800100, 0x02000200, 0x00150033, 0x00330019, 0x00000007,
    0x00206464, 0x50780000,
};

ActorData D_8080176C_chcaptainblubber = {
    /*0x0*/ 0x12C,
    /*0x2*/ 0x294,
    /*0x4*/ 0x6DB,
    /*0x6*/ 1,
    /*0x8*/ D_80801650_chcaptainblubber,
    /*0xC*/ NULL,
    /*0x10*/ chcaptainblubber_updateActor,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x10,
    /*0x26*/ 0x120,
    /*0x28*/ chcaptainblubber_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chcaptainblubber_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8200,
    /*0x3E*/ 0x482,
    /*0x40*/ chcaptainblubber_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chcaptainblubber_startDrone(Actor *actor) {
    if (!actor->unk64_20) {
        activePlayer_resetDrone();
        func_8008F8D8(1);
        activePlayer_setDroneCallback(func_8010D5DC, actor->marker);
        func_8008F938(1);
        activePlayer_droneToPositionAtSpeed(D_808016C0_chcaptainblubber, 500.0f);
        actor->unk64_20 = TRUE;
    }
}

void chcaptainblubber_initItem(Actor *actor) {
    s32 temp_v0;

    temp_v0 = actor_getOrAllocAdditionalMem(actor, 0, 0x14);
    _subaddieitem_init(temp_v0, 0x4E4, 0x3E8, 3);
    _subaddieitem_lockControls(temp_v0);
    func_80102424(actor, 5);
}

void chcaptainblubber_init(Actor *actor) {
    Prop *node;

    if (_glcutDll_isSpecialCutsceneActive()) {
        ml_vec3f_copy(actor->position, D_808016CC_chcaptainblubber);
        func_80102424(actor, 0xB);
        return;
    }
    node = _nodeprop_findByActorIdAndPosition_f32(0x299, actor->position);
    if (node == NULL) {
        actorMarker_mark_delete(actor->marker);
        return;
    }
    _nodeprop_getPosition(node, actor->actorDataf);
    actor->unk54 = _gspropctrl_entrypoint_12((s32) node);
    actor->unk79_4 = 0;
    if (1000000.0f < ml_vec3f_distance(actor->position, actor->actorDataf)) {
        actorMarker_mark_delete(actor->marker);
        return;
    }
    actor->actorDataf[7] = 0.0f;
    actor->position[0] += 175.0f;
    actor->position[2] += -33.0f;
    if (flag_getValue(FLAG_0E0_PROGRESS_JRL_BLUBBERS_ITEM_UNLOCKED)) {
        func_80108B04(actor, 1);
    }
}

void chcaptainblubber_updateActor(Actor *actor) {
    f32 position[3];
    s32 *mem;

    player_setClimbParams(actor, actor->position, 0.75f);
    if (actor->unk70_3) {
        _suexpression_update(actor_getAdditionalMem(actor, 1), actor->marker, 0);
    }
    inventory_showValue(0x4E);
    switch (actor->unk70_10) {
        case 1:
        case 2:
            if (character_includedInTransformMask(character_getActiveIndex(), 0x201)) {
                if (flag_getValue(FLAG_0DF_UNK)) {
                    if (_subaddiedialog_isPlayerPressingChoiceButton(actor->position, actor->rotation[1], 0x12C, 0x3C, 0)) {
                        chcaptainblubber_startDrone(actor);
                    }
                } else if (_subaddiedialog_canStartAtYaw(actor->position, actor->rotation[1], 0x12C, 0x3C, 0)) {
                    chcaptainblubber_startDrone(actor);
                }
            } else if (_subaddiedialog_isPlayerPressingChoiceButton(actor->position, actor->rotation[1], 0x12C, 0x3C, 0)) {
                _subaddiedialog_show(actor->marker, 0x1208, 0xE, actor->position, 0x64);
            }
            break;
        case 5:
            mem = actor_getAdditionalMem(actor, 0);
            _subaddieskeleton_getBonePosition(actor, 0x1E, position);
            if (_subaddieitem_updateInteraction(actor, position, mem)) {
                func_80102424(actor, 6);
                actor_resizeAdditionalMem(actor, 0, 0);
                character_setControlState(character_getActiveIndex(), 1);
            }
            break;
        case 6:
            if (actor_isAnimStopped(actor)) {
                _subaddiedialog_show(actor->marker, 0x100B, 0xE, actor->position, 0x64);
                actor->unk64_19 = FALSE;
                func_80102424(actor, 7);
                actor->position[0] -= 175.0f;
                actor->position[2] -= -33.0f;
            }
            break;
        case 7:
            if (actor_isAnimAt(actor, 0.999f) && actor->unk64_19) {
                character_setControlState(character_getActiveIndex(), 0);
                func_80102424(actor, 8);
                actor_setPathSpeed(actor, 500.0f);
            }
            break;
        case 8:
            func_80105834(actor);
            camera_copyFixedPosition(actor->position);
            if (actor_hasPassedPathProgress(actor, 0.84f)) {
                func_80102424(actor, 9);
            }
            break;
        case 9:
            camera_copyFixedPosition(actor->position);
            if (actor_isAnimStopped(actor)) {
                func_80102424(actor, 0xA);
            }
            break;
        case 10:
            func_80105834(actor);
            if (actor_isAtPathEnd(actor)) {
                _capod_entrypoint_22();
                actorMarker_mark_delete(actor->marker);
            }
            break;
        case 12:
            if (actor_isAnimStopped(actor)) {
                func_80102424(actor, 0xD);
            }
            break;
        case 13:
            if (actor_isAnimStopped(actor)) {
                func_80102424(actor, 0xC);
            }
            break;
    }
    chcaptainblubber_updateAnimationSounds(actor);
    chcaptainblubber_updateShadow(actor);
}

s32 chcaptainblubber_eventHandler(Actor *actor, ActorEventId arg1, s32 arg2) {
    Actor *spawned;
    s32 dialog;
    s32 flags;

    switch (arg1) {
        case 0x95:
            _suexpression_initActorData(actor, 1, 0x64);
            _suexpression_setGazeAngleLimits(actor_getAdditionalMem(actor, 1), 30.0f, 15.0f);
            return 1;
        case 0x2E:
            switch (((s16 *) &arg2)[0]) {
                case 0x1006:
                case 0x1007:
                case 0x106B:
                    _subaddiedialog_show(actor->marker, 0x1008, 0x4E, actor->position, 0x64);
                    func_80102424(actor, 2);
                    return 1;
                case 0x1008:
                    if (((s16 *) &arg2)[1] > 0) {
                        if (inventory_getValue(0x4E) <= 0) {
                            _subaddiedialog_show(actor->marker, 0x100A, 0xE, actor->position, 0x64);
                            return 1;
                        }
                        chcaptainblubber_initItem(actor);
                        return 1;
                    }
                    _subaddiedialog_show(actor->marker, 0x1009, 0xE, actor->position, 0x64);
                    return 1;
                case 0x1009:
                case 0x100A:
                    func_80102424(actor, 2);
                    return 1;
                case 0x100B:
                    _subaddiedialog_show(actor->marker, 0x103F, 0x4E, actor->position, 0x64);
                    flag_setValueTrue(FLAG_0E0_PROGRESS_JRL_BLUBBERS_ITEM_UNLOCKED);
                    inventory_addValue(0x4E, -1);
                    return 1;
                case 0x103F:
                    return 1;
                default:
                    return 0;
            }
        case 0x30:
            if (((s16 *) &arg2)[0] == 0x1006 || ((s16 *) &arg2)[0] == 0x1007 || ((s16 *) &arg2)[0] == 0x1008 || ((s16 *) &arg2)[0] == 0x106B) {
                return 1;
            }
            return 0;
        case 0xE:
            if (_capod_hasUcamPassedTime(0.3f)) {
                func_80108B04(actor, 0);
            }
            return 3;
        case 0xB:
            _capod_entrypoint_14();
            if (func_800C064C()) {
                func_800C01A8(0x6B, 0);
                _capod_entrypoint_21(actor->marker, actor->marker, 4, 0x2011);
            }
            return 4;
        case 0x2F:
            switch (((s16 *) &arg2)[0]) {
                case 0x100B:
                    func_800C01A8(0x6B, 0);
                    _capod_entrypoint_13(actor->marker, actor->marker, 0, 0x6010);
                    func_800FC6B0(0xE);
                    return 1;
                case 0x103F:
                    actor->unk64_19 = TRUE;
                    break;
            }
            return 1;
        case 0x52:
            _gcdialogcamera_setScaledView(D_808016D8_chcaptainblubber, actor->scale);
            return 1;
        case 0x3D:
            spawned = func_80108528(0x1F0, actor->actorDataf, actor->unk54, &actor);
            spawned->unk74_7 = 0x33;
            if (func_800DB9B0()) {
                _chappearfx_queueSpawn(spawned, 0x20, 0, 1.0f);
            }
            if (arg2) {
                actorMarker_mark_delete(actor->marker);
            }
            return 1;
        case 0x32:
            dialog = 0;
            flags = 0xE;
            switch (actor->unk70_10) {
                case 1:
                    if (flag_getValue(FLAG_0DF_UNK)) {
                        dialog = 0x1007;
                    } else {
                        flag_setValueTrue(FLAG_0DF_UNK);
                        switch (character_getTransform(character_getActiveIndex())) {
                            case 1:
                                dialog = 0x1006;
                                break;
                            case 10:
                                dialog = 0x106B;
                                break;
                        }
                    }
                    break;
                case 2:
                    dialog = 0x1008;
                    flags = 0x4E;
                    break;
            }
            if (dialog) {
                _subaddiedialog_show(actor->marker, dialog, flags, actor->position, 0x64);
            }
            actor->unk64_20 = FALSE;
            return 1;
        default:
            return 0;
    }
}

void chcaptainblubber_updateAnimationSounds(Actor *actor) {
    s32 splash = FALSE;

    switch (D_80801650_chcaptainblubber[actor->unk70_10].animId) {
        case 0x159: {
            Struct_chcaptainblubber_times4 times = D_808016E8_chcaptainblubber;

            if (actor_findReachedAnimTime(actor, times.unk0)) {
                sfxsource_playPackedAtPosition((((u32)(rand_fBounded(0.9f, 1.1f) * 1023.0f) & 0x7FF) << 21) + 0x119564, actor->position, 0x4B000FA);
                sfxsource_playPackedAtPosition((((u32)(rand_fBounded(0.9f, 1.1f) * 1023.0f) & 0x7FF) << 21) + 0x119614, actor->position, 0x4B000FA);
            }
            if (actor_isAnimAt(actor, 0.22f)) {
                sfxsource_playPackedAtPosition(0x4CB194E3, actor->position, 0x4B000FA);
            } else if (actor_isAnimAt(actor, 0.4f)) {
                sfxsource_playPackedAtPosition(0x4CB194E4, actor->position, 0x4B000FA);
            }
            break;
        }
        case 0x1C0:
            if (actor_isAnimAt(actor, 0.14f)) {
                sfxsource_playPackedAtPosition(0x7FF19612, actor->position, 0x4B000FA);
            } else if (actor_isAnimAt(actor, 0.55f)) {
                splash = TRUE;
                sfxsource_playPackedAtPosition((((u32)(rand_fBounded(0.95f, 1.05f) * 1023.0f) & 0x7FF) << 21) + 0x1B5C50, actor->position, 0x4B000FA);
            }
            break;
        case 0x15A: {
            Struct_chcaptainblubber_times3 times = D_808016F8_chcaptainblubber;
            Struct_chcaptainblubber_times3 splashTimes = D_80801704_chcaptainblubber;

            if (actor->unk70_10 == 0xB) {
                if (actor_isAnimAt(actor, 0.24f)) {
                    gcsfx_playPacked((((u32)(rand_fBounded(0.95f, 1.05f) * 1023.0f) & 0x7FF) << 21) + 0x9C612);
                }
            } else if (actor_findReachedAnimTime(actor, times.unk0)) {
                if (actor->unk70_10 == 9) {
                    gcsfx_playPacked(0x7FE7D612);
                } else {
                    sfxsource_playPackedAtPosition(0x7FE7D612, actor->position, 0x4B000FA);
                }
            }
            if (actor_findReachedAnimTime(actor, splashTimes.unk0)) {
                splash = TRUE;
                sfxsource_playPackedAtPosition((((u32)(rand_fBounded(0.95f, 1.05f) * 1023.0f) & 0x7FF) << 21) + 0x177450, actor->position, 0x4B000FA);
            }
            break;
        }
        case 0x1BF: {
            Struct_chcaptainblubber_times3 times = D_80801710_chcaptainblubber;

            if (actor_findReachedAnimTime(actor, times.unk0)) {
                splash = TRUE;
                sfxsource_playPackedAtPosition((((u32)(rand_fBounded(0.95f, 1.05f) * 1023.0f) & 0x7FF) << 21) + 0x119451, actor->position, 0x4B000FA);
            }
            break;
        }
        case 0x17B: {
            Struct_chcaptainblubber_times7 times = D_8080171C_chcaptainblubber;
            Struct_chcaptainblubber_times3 unused = D_80801738_chcaptainblubber;

            if (actor_findReachedAnimTime(actor, times.unk0)) {
                splash = TRUE;
                sfxsource_playPackedAtPosition((0x451 + (((rand_iBounded(0x36B0, 0x3E81) >> 5) & 0x3FF) << 11)) + (((u32)(rand_fBounded(0.95f, 1.05f) * 1023.0f) & 0x7FF) << 21), actor->position, 0x4B000FA);
            }
            break;
        }
        case 0x16D:
            if (actor_isAnimAt(actor, 0.07f)) {
                sfxsource_playPackedAtPosition(0x7FF19612, actor->position, 0x4B000FA);
            } else if (actor_isAnimAt(actor, 0.9f)) {
                splash = TRUE;
                sfxsource_playPackedAtPosition((((u32)(rand_fBounded(0.95f, 1.05f) * 1023.0f) & 0x7FF) << 21) + 0x9C451, actor->position, 0x4B000FA);
            }
            break;
    }
    if (splash) {
        f32 sp44[3];
        f32 sp38[3];

        _subaddieskeleton_getBonePosition(actor, 0x14, sp38);
        _subaddieskeleton_getBonePosition(actor, 6, sp44);
        particleEmitter_spawnFromCommands(sp38, NULL, 1.0f, 1, D_80801744_chcaptainblubber);
        particleEmitter_spawnFromCommands(sp44, NULL, 1.0f, 1, D_80801744_chcaptainblubber);
    }
}

void chcaptainblubber_updateShadow(Actor *actor) {
    f32 position[3];

    if (D_80801650_chcaptainblubber[actor->unk70_10].animId == 0x1C0) {
        _subaddieskeleton_getBonePosition(actor, 3, position);
        position[1] = 0.0f;
    } else {
        ml_vec3f_assign_value(position, actor->position[0], 0.0f, actor->position[2]);
    }
    _chbadshad_updateShadow(actor, position, actor->scale * 2.0f);
}

void chcaptainblubber_free(Actor *arg0) {
    _suexpression_free(arg0, 1);
}

ActorData *chcaptainblubber_getActorData() {
    return &D_8080176C_chcaptainblubber;
}
