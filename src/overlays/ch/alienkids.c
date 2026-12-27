#include "common.h"
#include "ch/alienkids.h"
#include "ca/pod.h"
#include "ch/bad/shad.h"
#include "ch/exploder.h"
#include "core1/1E2B200.h"
#include "core2/1E691A0.h"
#include "core2/1E8DFA0.h"
#include "core2/1E93440.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1EB5E70.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED4E30.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDCA30.h"
#include "core2/1EDDC40.h"
#include "core2/1EDFED0.h"
#include "core2/1EE1510.h"
#include "core2/1EE27C0.h"
#include "core2/1EE4020.h"
#include "core2/1EE4270.h"
#include "gc/dialogcamera.h"
#include "gl/cutDll.h"
#include "pl/su.h"
#include "su/baddieDll.h"
#include "su/baddiedialog.h"
#include "su/baddiefade.h"
#include "su/baddieskeleton.h"
#include "su/expression.h"

typedef struct {
    f32 position[3];
    f32 rotation[3];
    f32 unk18;
    f32 innerYaw;
    f32 outerYaw;
    f32 innerPhase;
    f32 outerPhase;
    ActorMarker *lifeForceSpell;
    ActorMarker *iceBlock;
} Struct_chalienkids;

typedef struct {
    f32 unk0[3];
} Struct_chalienkids_position;

// The D_808021B4 actor: unk50 is the flag to set when it breaks.
typedef struct {
    u8 pad0[0x50];
    s32 unk50;
} Struct_chalienkids_iceBlock;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chalienkids_1B40;

ActorMarker *_chlifeforcespell_spawn(Actor **, f32 *, s32, f32, s32);
void _chlifeforcespell_updateColor(Actor *, ActorMarker *, f32 *);
void _subaddiemarker_findPoints(Actor *, s32, s32, f32 *, s32);

void chalienkids_handleDialogResult(Actor *actor, s32 textId, s32 arg2);
void chalienkids_updateRescue(Actor *actor, s32 arg1, s32 arg2, s32 arg3);
s32 chalienkids_spawnOrbitParticles(Actor *actor, s32 assetId);
void chalienkids_restorePosition(Actor *actor, s32 flag);
void chalienkids_startFrozenState(Actor *actor, s32 flag);
void chalienkids_pushPlayer(Actor *actor);
void chalienkids_updateShadow(Actor *actor);
void chalienkids_updateState(Actor *actor);
void chalienkids_showDialog(Actor *actor, subaddiedialog_UnkStruct1 *arg1, s32 arg2);
void chalienkids_updateTimer(Actor *actor);
void chalienkids_initExpression(Actor *actor);
void chalienkids_resetExpression(Actor *actor);
void chalienkids_updateExpression(Actor *actor);
void chalienkids_breakIceBlock(Actor *actor);

#include "ch/alienkids.h"

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chalienkids_Anim;

void chalienkids_actor456_update(Actor *actor);
void chalienkids_drawIceBlock(Actor *actor, GraphicsBuffers *gfx);
void chalienkids_resetActorExpression(Actor* arg0);
void chalienkids_actor456_init(Actor *actor);
s32 chalienkids_handleActorEvent(Actor *actor, ActorEventId event, s32 arg2);
void chalienkids_actor457_update(Actor *actor);
void chalienkids_actor457_draw(Actor *actor, GraphicsBuffers *gfx);
void chalienkids_actor457_init(Actor *actor);
void chalienkids_actor458_update(Actor *actor);
void chalienkids_actor458_init(Actor *actor);
void chalienkids_actor459_update(Actor *actor);
void chalienkids_actor459_draw(Actor *actor, GraphicsBuffers *gfx);
void chalienkids_actor459_init(Actor *actor);
s32 chalienkids_actor459_eventHandler(Actor *actor, s32 arg1, Struct_chalienkids_1B40 arg2);

subaddiedialog_UnkStruct1 D_80801E60_chalienkids[4] = {
    { 513, 0x12AB, 2, 0 },
    { 0x400, 0x12D6, 2, 0 },
    { 0x1000, 0x12D7, 2, 0 },
    { 0xFFFEDFFF, 0x120F, 3, 0 },
};

subaddiedialog_UnkStruct1 D_80801E80_chalienkids[3] = {
    { 0x601, 0x12D6, 2, 0 },
    { 0x1000, 0x12AC, 2, 0 },
    { 0xFFFEDFFF, 0x120F, 3, 0 },
};

subaddiedialog_UnkStruct1 D_80801E98_chalienkids[2] = {
    { 0x400, 0x1282, 1, 0 },
    { 0x400, 0x1283, 2, 0 },
};

subaddiedialog_UnkStruct1 D_80801EA8_chalienkids[3] = {
    { 0x601, 0x12AD, 2, 0 },
    { 0x1000, 0x12D7, 2, 0 },
    { 0xFFFEDFFF, 0x120F, 3, 0 },
};

f32 D_80801EC0_chalienkids[3] = { 1.0f, 0.8f, 1.2f };

Struct_chalienkids_Anim D_80801ECC_chalienkids[22] = {
    { 0.0f, 0, 0 },
    { 0.0f, 0, 0 },
    { 0.0f, 0, 0 },
    { 7.29f, 0x32A, 1 },
    { 7.29f, 0x32A, 1 },
    { 1.75f, 0x32B, 2 },
    { 0.0f, 0, 0 },
    { 0.0f, 0, 0 },
    { 0.0f, 0, 0 },
    { 0.0f, 0, 0 },
    { 0.0f, 0, 0 },
    { 0.0f, 0, 0 },
    { 6.77f, 0x32C, 1 },
    { 6.77f, 0x32C, 1 },
    { 6.77f, 0x32C, 513 },
    { 0.5f, 0x329, 1 },
    { 6.77f, 0x32C, 0x401 },
    { 6.77f, 0x32C, 1 },
    { 6.77f, 0x32C, 1 },
    { 3.35f, 0x328, 66 },
    { 3.35f, 0x328, 132 },
    { 3.35f, 0x328, 132 },
};

Struct_chalienkids_Anim D_80801F7C_chalienkids[22] = {
    { 0.0f, 0, 0 },
    { 0.0f, 0, 0 },
    { 0.0f, 0, 0 },
    { 10.0f, 0x323, 68 },
    { 0.0f, 0, 0 },
    { 0.0f, 0, 0 },
    { 10.0f, 0x323, 68 },
    { 10.0f, 0x323, 68 },
    { 10.0f, 0x324, 2 },
    { 0.0f, 0, 0 },
    { 0.0f, 0, 0 },
    { 0.0f, 0, 0 },
    { 6.77f, 0x325, 1 },
    { 6.77f, 0x325, 1 },
    { 6.77f, 0x325, 513 },
    { 0.5f, 0x326, 1 },
    { 6.77f, 0x325, 1 },
    { 6.77f, 0x325, 1 },
    { 6.77f, 0x325, 1 },
    { 3.35f, 0x327, 66 },
    { 3.35f, 0x327, 132 },
    { 3.35f, 0x327, 132 },
};

Struct_chalienkids_Anim D_8080202C_chalienkids[22] = {
    { 0.0f, 0, 0 },
    { 0.0f, 0, 0 },
    { 0.0f, 0, 0 },
    { 6.0f, 0x32E, 1 },
    { 0.0f, 0, 0 },
    { 0.0f, 0, 0 },
    { 0.0f, 0, 0 },
    { 0.0f, 0, 0 },
    { 0.0f, 0, 0 },
    { 6.0f, 0x32E, 1 },
    { 6.0f, 0x32E, 1 },
    { 2.39f, 0x32F, 1 },
    { 2.39f, 0x32F, 1 },
    { 5.33f, 0x32C, 1 },
    { 2.39f, 0x32F, 1 },
    { 0.0f, 0, 0 },
    { 5.33f, 0x32C, 0x401 },
    { 5.33f, 0x32C, 1 },
    { 5.33f, 0x32C, 1 },
    { 3.35f, 0x327, 66 },
    { 3.35f, 0x327, 132 },
    { 3.35f, 0x327, 132 },
};

ActorData D_808020DC_chalienkids = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x456,
    /*0x4*/ 0x7F6,
    /*0x6*/ 1,
    /*0x8*/ D_80801ECC_chalienkids,
    /*0xC*/ chalienkids_actor456_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chalienkids_drawIceBlock,
    /*0x18*/ 0x7D0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4004,
    /*0x26*/ 0x160,
    /*0x28*/ chalienkids_resetActorExpression,
    /*0x2C*/ NULL,
    /*0x30*/ 0x34,
    /*0x32*/ 0,
    /*0x34*/ chalienkids_actor456_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x7412,
    /*0x40*/ chalienkids_handleActorEvent,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80802124_chalienkids = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x457,
    /*0x4*/ 0x7F5,
    /*0x6*/ 1,
    /*0x8*/ D_80801F7C_chalienkids,
    /*0xC*/ chalienkids_actor457_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chalienkids_actor457_draw,
    /*0x18*/ 0x7D0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4004,
    /*0x26*/ 0x160,
    /*0x28*/ chalienkids_resetActorExpression,
    /*0x2C*/ NULL,
    /*0x30*/ 0x34,
    /*0x32*/ 0,
    /*0x34*/ chalienkids_actor457_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x7412,
    /*0x40*/ chalienkids_handleActorEvent,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_8080216C_chalienkids = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x458,
    /*0x4*/ 0x7F7,
    /*0x6*/ 1,
    /*0x8*/ D_8080202C_chalienkids,
    /*0xC*/ chalienkids_actor458_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chalienkids_drawIceBlock,
    /*0x18*/ 0x7D0,
    /*0x1A*/ 0,
    /*0x1C*/ 1.4f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4004,
    /*0x26*/ 0x120,
    /*0x28*/ chalienkids_resetActorExpression,
    /*0x2C*/ NULL,
    /*0x30*/ 0x34,
    /*0x32*/ 0,
    /*0x34*/ chalienkids_actor458_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x7412,
    /*0x40*/ chalienkids_handleActorEvent,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_808021B4_chalienkids = {
    /*0x0*/ 0xA8,
    /*0x2*/ 0x459,
    /*0x4*/ 0x7F8,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chalienkids_actor459_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chalienkids_actor459_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x804,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chalienkids_actor459_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2800,
    /*0x40*/ chalienkids_actor459_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

subaddiedialog_UnkStruct2 D_808021FC_chalienkids = { 881, 0, 250, 183, 0, 12, 6, 60, 10 };
Struct_chalienkids_position D_8080220C_chalienkids = { { -6300.0f, -180.0f, -4800.0f } };
Struct_chalienkids_position D_80802218_chalienkids = { { -3350.0f, -340.0f, -150.0f } };
f32 D_80802224_chalienkids[4] = { 115.0f, 115.0f, 115.0f, 57.5f };
s32 D_80802234_chalienkids[2] = { 0x001304EE, 0x00020000 };

s32 D_8080223C_chalienkids[9] = {
    0x00161104, 0x00220040, 0x0059000A, 0x000F0015, 0x00000099, 0x002B0026, 0x0033002D, 0x00320064,
    0x011A0000,
};

s32 D_80802260_chalienkids[3] = { 0x001305F1, 0x000D00F3, 0x010C0000 };
subaddiedialog_UnkStruct2 D_8080226C_chalienkids = { 0, 0, 350, 183, 0, 12, 6, 60, 17 };
s32 D_8080227C_chalienkids[2] = { 0x001304ED, 0x00020000 };
s32 D_80802284_chalienkids[4] = { 0x0013048D, 0x0018000D, 0x0133014C, 0x00000000 };

ActorData* chalienkids_actor456_getActorData(void) {
    return &D_808020DC_chalienkids;
}

ActorData* chalienkids_actor457_getActorData(void) {
    return &D_80802124_chalienkids;
}

ActorData* chalienkids_actor458_getActorData(void) {
    return &D_8080216C_chalienkids;
}
ActorData* chalienkids_actor459_getActorData(void) {
    return &D_808021B4_chalienkids;
}
void chalienkids_actor456_init(Actor *actor) {
    chalienkids_updateRescue(actor, 0x32, FLAG_372_PROGRESS_HFP_SAVED_KID_1, 4);
}

void chalienkids_actor456_update(Actor *actor) {
    chalienkids_updateExpression(actor);
    switch (actor->unk70_10) {
    case 2:
        chalienkids_updateTimer(actor);
        break;
    case 3:
        if (chalienkids_spawnOrbitParticles(actor, 0x9E5)) {
            func_80102424(actor, 4);
            _subaddieDll_entrypoint_4(actor, 0);
        }
        break;
    case 5:
        if (actor_isAnimStopped(actor)) {
            _subaddieskeleton_tryGetReferencePosition(actor->marker, 4, actor->position);
            func_80102424(actor, 0xE);
            _subaddiedialog_show(actor->marker, 0x1284, 6, actor->position, 0xB7);
        }
        break;
    case 15:
        actor_updateMovement(actor, 0x1005);
        break;
    case 16:
        chalienkids_showDialog(actor, D_80801E60_chalienkids, 4);
        break;
    }
    chalienkids_updateState(actor);
    chalienkids_pushPlayer(actor);
    chalienkids_updateShadow(actor);
}

void chalienkids_actor457_init(Actor *actor) {
    chalienkids_updateRescue(actor, 0x33, FLAG_373_PROGRESS_HFP_SAVED_KID_2, 6);
    if (!flag_getValue(FLAG_373_PROGRESS_HFP_SAVED_KID_2) && !_glcutDll_isSpecialCutsceneActive()) {
        func_8010A85C(actor, 2);
    }
}

void chalienkids_actor457_update(Actor *actor) {
    s32 input;

    chalienkids_updateExpression(actor);
    switch (actor->unk70_10) {
        case 2:
            chalienkids_updateTimer(actor);
            break;
        case 3:
            if (chalienkids_spawnOrbitParticles(actor, 0x9E5)) {
                func_80102424(actor, 6);
                _subaddieDll_entrypoint_4(actor, 0);
            }
            break;
        case 7:
            if (timer_reachedZero(&actor->unk58)) {
                func_80102424(actor, 8);
                actor->unk74_5 = FALSE;
            }
            break;
        case 8:
            if (actor_isAnimAt(actor, 0.4f)) {
                func_8010A85C(actor, 1);
            }
            if (actor_isAnimStopped(actor)) {
                _subaddieskeleton_tryGetReferencePosition(actor->marker, 4, actor->position);
                _subaddiedialog_show(actor->marker, 0x1285, 4, actor->position, 0xB7);
                func_80102424(actor, 0xE);
            }
            break;
        case 15:
            input = 5;
            if (actor->unk6C_0 != 0) {
                actor->unk6C_0--;
            } else {
                input = 0x1005;
            }
            actor_updateMovement(actor, input);
            break;
        case 16:
            chalienkids_showDialog(actor, D_80801E80_chalienkids, 3);
            break;
    }
    chalienkids_updateState(actor);
    chalienkids_pushPlayer(actor);
    chalienkids_updateShadow(actor);
}

void chalienkids_actor457_draw(Actor *actor, GraphicsBuffers *gfx) {
    Struct_chalienkids *mem = actor_getAdditionalMem(actor, 0);
    f32 spellColor[3];
    f32 color[3];

    if (mem->lifeForceSpell != NULL) {
        _subaddiefade_getColor(actor, color);
        _chlifeforcespell_updateColor(actor, mem->lifeForceSpell, spellColor);
        _subaddiefade_setColor(actor, spellColor);
        chalienkids_drawIceBlock(actor, gfx);
        _subaddiefade_setColor(actor, color);
    } else {
        chalienkids_drawIceBlock(actor, gfx);
    }
}

void chalienkids_actor458_init(Actor *actor) {
    chalienkids_updateRescue(actor, 0x34, FLAG_374_PROGRESS_HFP_SAVED_KID_3, 9);
    if (actor->unk70_10 == 9) {
        actor_enableMarkerCollision(actor);
    }
}

void chalienkids_actor458_update(Actor *actor) {
    s32 character;

    chalienkids_updateExpression(actor);
    switch (actor->unk70_10) {
        case 2:
            chalienkids_updateTimer(actor);
            break;
        case 3:
            if (chalienkids_spawnOrbitParticles(actor, 0x9E5)) {
                func_80102424(actor, 9);
                _subaddieDll_entrypoint_4(actor, 0);
            }
            break;
        case 9:
            if (!_subaddiedialog_tryStartDialogSet(actor, actor->position, &D_808021FC_chalienkids, D_80801E98_chalienkids, 2)) {
                character = _marker_getCharacterOnTop(actor->marker);
                if (character != -1 && flag_getValue(FLAG_371_UNK)) {
                    character_checkInterruptWithMarker(character, 0x53, actor->marker);
                }
            }
            break;
        case 11:
            if (timer_reachedZero(&actor->unk58)) {
                character_setControlState(character_getActiveIndex(), 0);
                func_80102424(actor, 0xE);
                _subaddiedialog_show(actor->marker, 0x1286, 6, actor->position, 0xB7);
                actor_disableMarkerCollision(actor);
            }
            break;
        case 12:
            if (chalienkids_spawnOrbitParticles(actor, 0x9E6)) {
                chalienkids_startFrozenState(actor, FLAG_374_PROGRESS_HFP_SAVED_KID_3);
            }
            break;
        case 13:
            if (chalienkids_spawnOrbitParticles(actor, 0x9E6)) {
                _capod_entrypoint_14();
                _subaddieDll_entrypoint_4(actor, 0);
                func_80102424(actor, 0x10);
                event_sendToActorsOfType(0x45A, 0x31, actor->unk6C_9);
            }
            break;
        case 16:
            chalienkids_showDialog(actor, D_80801EA8_chalienkids, 3);
            break;
    }
    chalienkids_updateState(actor);
    chalienkids_pushPlayer(actor);
}

s32 chalienkids_handleActorEvent(Actor *actor, ActorEventId event, s32 arg2) {
    Struct_chalienkids *mem = actor_getAdditionalMem(actor, 0);

    switch (event) {
        case 0x3D:
            switch (arg2) {
                case 0:
                case 1: {
                    Actor *iceBlock = actor_spawnChild(0x459, &actor);

                    mem->iceBlock = iceBlock->marker;
                    iceBlock->unk3C = actor->marker;
                    iceBlock->rotation[1] = 0.0f;
                    if (arg2 == 1) {
                        ((Struct_chalienkids_iceBlock *)iceBlock)->unk50 = FLAG2_6B4_UNK;
                    } else {
                        ((Struct_chalienkids_iceBlock *)iceBlock)->unk50 = 0;
                    }
                    if (!flag_getValue(FLAG_376_PROGRESS_MUMBO_MAGIC_LIFEFORCE_ALIEN_ALIVE)) {
                        actor_disableCollision(iceBlock);
                    } else {
                        iceBlock->unk64_16 = FALSE;
                    }
                    break;
                }
                case 2: {
                    f32 position[3];

                    ml_vec3f_copy(position, actor->position);
                    position[1] -= 120.0f;
                    mem->lifeForceSpell = _chlifeforcespell_spawn(&actor, position, 0x64, 4.0f, 0x12);
                    break;
                }
                case 3: {
                    Actor *child = func_80108528(0x466, actor->position, 0, &actor);

                    actor->unk3C = child->marker;
                    break;
                }
            }
            break;
        case 0xA:
            if (actor->unk6C_9 == 0x456) {
                Struct_chalienkids_position position = D_8080220C_chalienkids;

                character_launchToPosition(character_getActiveIndex(), position.unk0);
                func_80102424(actor, 5);
                actor->unk74_5 = FALSE;
                _capod_entrypoint_13(actor->marker, NULL, 0x60, 0x30);
            } else if (actor->unk6C_9 == 0x457) {
                Struct_chalienkids_position position = D_80802218_chalienkids;

                character_launchToPosition(character_getActiveIndex(), position.unk0);
                _subaddiedialog_show(actor->marker, 0x12CE, 6, actor->position, 0xB7);
                _capod_entrypoint_13(actor->marker, NULL, 0x5D, 0x30);
            }
            mem->iceBlock = NULL;
            break;
        case 0x18: {
            f32 position[3];

            ml_vec3f_copy(position, actor->position);
            ml_translateAngleDist(position, actor->rotation[1] + 40.0f, 150.0f);
            character_launchToPosition(character_getActiveIndex(), position);
            character_setControlStateWithPosition(character_getActiveIndex(), 2, actor->position);
            _capod_entrypoint_13(actor->marker, NULL, 0x65, 0x30);
            func_80102424(actor, 0xB);
            actor->unk58 = 2.0f;
            break;
        }
        case 0x2E:
            chalienkids_handleDialogResult(actor, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
            return 1;
        case 0xB:
            switch (arg2) {
                case 0xC:
                    event_sendToActorsOfType(0x457, 0x4A, 0);
                    return 4;
                case 0xF:
                    event_sendToActorsOfType(0x458, 0x4A, 0);
                    return 4;
                case 0x13:
                    chalienkids_restorePosition(actor, FLAG_372_PROGRESS_HFP_SAVED_KID_1);
                    _subaddieDll_entrypoint_4(actor, 0);
                    func_80102424(actor, 0x10);
                    _capod_entrypoint_14();
                    event_sendToActorsOfType(0x45A, 0x31, actor->unk6C_9);
                    return 4;
                case 0x16:
                    chalienkids_restorePosition(actor, FLAG_373_PROGRESS_HFP_SAVED_KID_2);
                    _subaddieDll_entrypoint_4(actor, 0);
                    func_80102424(actor, 0x10);
                    _capod_entrypoint_14();
                    event_sendToActorsOfType(0x45A, 0x31, actor->unk6C_9);
                    return 4;
            }
            return 2;
        case 0x4A:
            func_80102424(actor, 2);
            func_80103110(actor, 1);
            _subaddieDll_entrypoint_4(actor, 1);
            switch (actor->unk6C_9) {
                case 0x456:
                    actor->unk58 = 4.0f;
                    _capod_entrypoint_13(actor->marker, NULL, 0xC, 0x2030);
                    break;
                case 0x457:
                    actor->unk58 = 2.5f;
                    _capod_entrypoint_14();
                    _capod_entrypoint_13(actor->marker, NULL, 0xF, 0x2030);
                    break;
                case 0x458:
                    actor->unk58 = 2.0f;
                    actor_enableMarkerCollision(actor);
                    _capod_entrypoint_14();
                    _capod_entrypoint_13(actor->marker, NULL, 0x12, 0x2010);
                    break;
            }
            break;
        case 0x4B:
            func_80108B04(actor, 2);
            _capod_entrypoint_13(actor->marker, NULL, 0x31, 0x30);
            _subaddieDll_entrypoint_4(actor, 1);
            actor->unk58 = 6.0f;
            func_80102424(actor, 7);
            return 1;
        case 0x4C: {
            Struct_chalienkids *mem2 = actor_getAdditionalMem(actor, 0);

            mem2->lifeForceSpell = NULL;
            break;
        }
        case 0x4E:
            if (actor->unk70_10 == 0x10) {
                _subaddieDll_entrypoint_4(actor, 1);
                func_80102424(actor, 0x12);
                func_80108B04(actor, 3);
                actor->unk58 = 1.2f;
            }
            break;
        case 0x29:
            chalienkids_initExpression(actor);
            return 1;
        case 0x2A:
            chalienkids_resetExpression(actor);
            return 1;
        case 0x95: {
            Struct_chalienkids *mem2 = actor_getAdditionalMem(actor, 0);

            mem2->iceBlock = NULL;
            switch (actor->unk6C_9) {
                case 0x456:
                    if (!flag_getValue(FLAG_372_PROGRESS_HFP_SAVED_KID_1) && !_glcutDll_isSpecialCutsceneActive()) {
                        func_80108B04(actor, 0);
                    }
                    break;
                case 0x457:
                    if (!flag_getValue(FLAG_373_PROGRESS_HFP_SAVED_KID_2) && !flag_getValue(FLAG2_6B4_UNK) && !_glcutDll_isSpecialCutsceneActive()) {
                        func_80108B04(actor, 1);
                    }
                    break;
            }
            break;
        }
        case 0x52:
            _gcdialogcamera_setScaledView(D_80802224_chalienkids, actor->scale);
            return 1;
        default:
            return 0;
    }
    return 1;
}

void chalienkids_drawIceBlock(Actor *actor, GraphicsBuffers *gfx) {
    Struct_chalienkids *mem;

    func_80101870(actor, gfx);
    if (actor->unk7C_12) {
        mem = actor_getAdditionalMem(actor, 0);
        if (mem->iceBlock != NULL) {
            actor_drawModel(actorList_getFromMarker(mem->iceBlock), gfx);
        }
    }
}

void chalienkids_handleDialogResult(Actor *actor, s32 textId, s32 arg2) {
    s32 isFirst;
    s32 isSecond;

    switch (textId) {
        case 0x1284:
            actor->actorDataf[3] = 200.0f;
            func_80102424(actor, 0xF);
            _subaddieDll_entrypoint_4(actor, 1);
            _capod_entrypoint_14();
            _capod_entrypoint_13(actor->marker, NULL, 0x13, 0x2010);
            break;
        case 0x1285:
            actor->unk6C_0 = 5;
            actor->actorDataf[3] = 200.0f;
            func_80102424(actor, 0xF);
            _subaddieDll_entrypoint_4(actor, 1);
            _capod_entrypoint_14();
            _capod_entrypoint_13(actor->marker, NULL, 0x16, 0x2010);
            break;
        case 0x1286:
            _subaddieaudioquick_playSound(actor, actor->position, D_80802234_chalienkids);
            func_80102424(actor, 0xC);
            _subaddiefade_startFadeOutAndHold(actor);
            actor->unk58 = 2.0f;
            break;
        case 0x12CE:
            _capod_entrypoint_14();
            break;
        default:
            isFirst = _subaddiedialog_findDialogOption(actor, textId, D_80801E60_chalienkids, 4) != 0;
            isSecond = _subaddiedialog_findDialogOption(actor, textId, D_80801E80_chalienkids, 3) != 0;
            if (isFirst || isSecond) {
                func_80102424(actor, 0x10);
            } else if (_subaddiedialog_findDialogOption(actor, textId, D_80801EA8_chalienkids, 3)) {
                func_80102424(actor, 0x10);
            } else if (_subaddiedialog_findDialogOption(actor, textId, D_80801E98_chalienkids, 2)) {
                func_80102424(actor, 9);
            }
            break;
    }
}

void chalienkids_updateRescue(Actor *actor, s32 arg1, s32 arg2, s32 arg3) {
    Struct_chalienkids *mem;
    int done;

    mem = actor_getAdditionalMem(actor, 0);
    done = flag_getValue(FLAG_372_PROGRESS_HFP_SAVED_KID_1) && flag_getValue(FLAG_373_PROGRESS_HFP_SAVED_KID_2) && flag_getValue(FLAG_374_PROGRESS_HFP_SAVED_KID_3);
    if (done && !_glcutDll_isSpecialCutsceneActive()) {
        actor_mark_delete(actor);
        return;
    }
    actor->unk94_16 = TRUE;
    _subaddiemarker_findPoints(actor, 0x154, arg1, mem->position, 1);
    if (_glcutDll_isSpecialCutsceneActive()) {
        func_8010A85C(actor, 1);
        ml_vec3f_copy(actor->position, mem->position);
        actor->rotation[1] = mem->rotation[1];
        func_80102424(actor, 0x10);
        actor_updateMarkerTransform(actor);
    } else if (!flag_getValue(FLAG_376_PROGRESS_MUMBO_MAGIC_LIFEFORCE_ALIEN_ALIVE)) {
        actor->unk64_16 = FALSE;
        func_80103110(actor, 0);
    } else if (flag_getValue(arg2)) {
        func_8010A85C(actor, 1);
        ml_vec3f_copy(actor->position, mem->position);
        actor->rotation[1] = mem->rotation[1];
        func_80102424(actor, 0x10);
        actor_updateMarkerTransform(actor);
    } else {
        func_80102424(actor, arg3);
    }
}

void chalienkids_resetActorExpression(Actor* arg0)
{
    chalienkids_resetExpression(arg0);
}

s32 chalienkids_spawnOrbitParticles(Actor *actor, s32 assetId) {
    Struct_chalienkids *mem = actor_getAdditionalMem(actor, 0);
    s32 done = timer_reachedZero(&actor->unk58);
    f32 center[3];
    f32 position[3];
    f32 offset[3];
    s32 emitter;
    f32 innerHeight;
    f32 outerHeight;
    f32 dt;
    f32 target[3];
    f32 radius;
    f32 height;
    f32 angle;
    s32 i;

    if (!_subaddieskeleton_getBonePosition(actor, 3, center)) {
        ml_vec3f_copy(center, actor->position);
    }
    dt = time_getDelta();
    emitter = func_800B53A4(8);
    height = actor_getModelHeight(actor);
    radius = actor_getModelRadius(actor) * 1.25f;
    ml_vec3f_copy(target, center);
    target[1] += 0.5f * height;
    innerHeight = ml_mapEaseInOut_f(actor->unk58, 0.0f, 2.0f, height, 0.5f * height);
    outerHeight = ml_mapEaseInOut_f(actor->unk58, 0.0f, 2.0f, 0.5f * height, height);
    radius = ml_mapEaseInOut_f(actor->unk58, 0.0f, 2.0f, 0.25f * radius, radius);
    particleEmitter_setAsset(emitter, assetId);
    for (i = 0, angle = 0.0f; i < 4; i++, angle += 90.0f) {
        ml_vec3f_getVecFromYaw(offset, mem->innerYaw + angle, radius);
        ml_vec3f_sum(position, center, offset);
        position[1] += innerHeight + 10.0f * func_80013970(mem->innerPhase + angle);
        func_800BABB8(emitter, position, target, 1.0f, D_8080223C_chalienkids);
        ml_vec3f_getVecFromYaw(offset, mem->outerYaw + angle, radius);
        ml_vec3f_sum(position, center, offset);
        position[1] += outerHeight + 10.0f * func_80013970(mem->outerPhase + angle);
        func_800BABB8(emitter, position, target, 1.0f, D_8080223C_chalienkids);
    }
    angle = dt * 380.0f;
    mem->innerYaw = ml_normalizeAngle_f(mem->innerYaw - angle);
    mem->outerYaw = ml_normalizeAngle_f(mem->outerYaw + angle);
    mem->innerPhase += dt * 100.0f;
    mem->outerPhase += dt * 150.0f;
    if (done) {
        comusic_fadeTrack(0x1C, 0, 0x1F4);
    } else {
        comusic_fadeTrack(0x1C, -1, 0x1F4);
    }
    return done;
}

void chalienkids_restorePosition(Actor *actor, s32 flag) {
    Struct_chalienkids *mem = actor_getAdditionalMem(actor, 0);

    ml_vec3f_copy(actor->position, mem->position);
    actor->rotation[1] = mem->rotation[1];
    actor->unk74_5 = TRUE;
    actor_updateMarkerTransform(actor);
    actor_updateGroundShadow(actor);
    flag_setValueTrue(flag);
}

void chalienkids_startFrozenState(Actor *actor, s32 flag) {
    actor->unk58 = 2.0f;
    _subaddiefade_startFadeIn(actor);
    _subaddieDll_entrypoint_4(actor, 1);
    actor_setCollisionScale(actor, 0.6f);
    func_80102424(actor, 0xD);
    chalienkids_restorePosition(actor, flag);
}

void chalienkids_pushPlayer(Actor *actor) {
    f32 position[3];
    f32 radius;

    radius = actor_getModelRadius(actor) * actor_getCollisionScale(actor);
    if (actor->unk64_16 && !actor_hasMarkerCollision(actor) && _subaddieskeleton_getBonePosition(actor, 3, position)) {
        activePlayer_pushOutOfSphere(position, 0.5f * radius, radius);
    }
}

void chalienkids_updateShadow(Actor *actor) {
    Struct_chalienkids *mem;
    s32 alpha;
    Actor *iceBlock;

    if (actor->unk7C_12) {
        mem = actor_getAdditionalMem(actor, 0);
        alpha = 0;
        iceBlock = mem->iceBlock != NULL ? actorList_getFromMarker(mem->iceBlock) : NULL;
        if (iceBlock != NULL) {
            alpha = actor_setMarkerCollision(iceBlock, 0);
        }
        _chbadshad_updateSkeletonShadow(actor, 3, actor->scale * 1.4f, 0);
        if (iceBlock != NULL) {
            actor_setMarkerCollision(iceBlock, alpha);
        }
    }
}

extern f32 func_80800D68_chalienkids[]; // float table base: D_80802224 - 0x52F * 4

void chalienkids_updateState(Actor *actor) {
    f32 temp_f2;
    s32 sp20;

    switch (actor->unk70_10) {
    case 18:
        if (timer_reachedZero(&actor->unk58)) {
            func_80102424(actor, 0x13);
        }
        break;
    case 19:
        if (actor_isAnimStopped(actor)) {
            func_80102424(actor, 0x14);
            actor->unk58 = D_80801EC0_chalienkids[actor->unk6C_9 - 0x456];
        }
        break;
    case 20:
        if (timer_reachedZero(&actor->unk58)) {
            func_80102424(actor, 0x15);
            actor->actorDataf[7] = 50.0f;
            actor->unk58 = 4.0f;
            actor->actorDataf[4] = 0.5f;
        }
        break;
    case 21:
        sp20 = timer_reachedZero(&actor->unk58);
        actor->actorDataf[7] += time_getDelta() * 100.0f;
        temp_f2 = actor->actorDataf[7] * time_getDelta();
        actor->position[1] += temp_f2;
        if (timer_reachedZero(&actor->actorDataf[4])) {
            _subaddieaudioquick_playSound(actor, actor->position, D_80802260_chalienkids);
        }
        if (sp20) {
            event_sendToActorByMarker(actor->unk3C, 0x4F, 0);
            actor_mark_delete(actor);
        }
        break;
    }
}

void chalienkids_showDialog(Actor *actor, subaddiedialog_UnkStruct1 *arg1, s32 arg2) {
    _subaddiedialog_tryStartDialogSet(actor, actor->position, &D_8080226C_chalienkids, arg1, arg2);
}

void chalienkids_updateTimer(Actor *actor) {
    Struct_chalienkids *mem;
    Actor *iceBlock;

    if (timer_reachedZero(&actor->unk58)) {
        mem = actor_getAdditionalMem(actor, 0);
        func_80102424(actor, 3);
        _subaddieaudioquick_playSound(actor, actor->position, D_8080227C_chalienkids);
        actor->unk64_16 = TRUE;
        actor->unk58 = 2.0f;
        _subaddiefade_startFadeIn(actor);
        actor_setDrawListBit(actor, 0);
        if (mem->iceBlock != NULL) {
            iceBlock = actorList_getFromMarker(mem->iceBlock);
            iceBlock->unk64_16 = FALSE;
            actor_enableCollision(iceBlock);
        }
    }
}

void chalienkids_initExpression(Actor *actor) {
    SUEXPRESSION_STRUCT_2 *expression;

    if (actor_getAdditionalMem(actor, 1) == NULL) {
        expression = _suexpression_initActorData(actor, 1, 0xB7);
        _suexpression_setGazeAngleLimits(expression, 60.0f, 15.0f);
        _suexpression_setGazeRange(expression, 0x3E8);
    }
}

void chalienkids_resetExpression(Actor* arg0) 
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_free(arg0, 1);
    }
}
void chalienkids_updateExpression(Actor *actor) {
    SUEXPRESSION_STRUCT_2 *expression;

    if (actor->unk64_16) {
        expression = actor_getAdditionalMem(actor, 1);
        if (expression != NULL) {
            switch (actor_getAnimIndex(actor)) {
                case 0x325:
                case 0x326:
                case 0x329:
                case 0x32C:
                case 0x32E:
                    break;
                default:
                    _suexpression_setPlayerGazeSuppression(expression, 1);
                    break;
            }
            _suexpression_update(expression, actor->marker, 0);
        }
    }
}

void chalienkids_actor459_init(Actor *actor) {
    actor_addFlags(actor, 0x44);
    actor->unk7A_14 = 2;
}

void chalienkids_actor459_update(Actor *actor) {
    f32 position[3];

    if (actor->unk70_10 == 2 && _subaddieDll_offsetBoundsIfNotTargeted(actor, 0xA)) {
        actor_disableCollision(actor);
        ml_vec3f_copy(position, actor->position);
        position[1] -= 100.0f;
        _chexploder_queueAtPosition(actor, position, 0);
    }
}

void chalienkids_actor459_draw(Actor *actor, GraphicsBuffers *gfx) {
    modelRender_setAppendageVisibility(3, 1);
    func_80101870(actor, gfx);
}

s32 chalienkids_actor459_eventHandler(Actor *actor, s32 arg1, Struct_chalienkids_1B40 arg2) {
    switch (arg1) {
        case 0x40:
            if (_subaddieDll_isPlayerTargetingActor(actor, *(s32 *)&arg2)) {
                func_80103110(actor, 1);
                func_80101FDC(actor, 2);
                return 0;
            }
            break;
        case 0x90:
            chalienkids_breakIceBlock(actor);
            return 0;
        default:
            return 0;
    }
    return 0;
}

void chalienkids_breakIceBlock(Actor *actor) {
    _chexploder_setAppendageVisibility(actorList_getFromMarker(event_getPointerArg()), 3, 2);
    event_sendToActorByMarker(actor->unk3C, 0xA, 0);
    _subaddieaudioquick_playSound(actor, actor->position, D_80802284_chalienkids);
    if (((Struct_chalienkids_iceBlock *)actor)->unk50 != 0) {
        flag_setValueTrue(((Struct_chalienkids_iceBlock *)actor)->unk50);
    }
    actor_mark_delete(actor);
}
