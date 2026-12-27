#include "common.h"
#include "gameflags.h"
#include "core1/1E2D890.h"
#include "core2/1E9A960.h"
#include "core2/1EA0AA0.h"
#include "core2/1EA1270.h"
#include "core2/1EA9160.h"
#include "core2/1EAF950.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1EB5980.h"
#include "core2/1EC3810.h"
#include "core2/1EC8070.h"
#include "core2/1EC9740.h"
#include "core2/1ECA640.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECD070.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED4E30.h"
#include "core2/1ED68A0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC070.h"
#include "core2/1EDED00.h"
#include "core2/1EE5DF0.h"
#include "gc/cubesearch.h"
#include "gc/goto.h"
#include "gl/cutDll.h"
#include "gl/splinefind.h"
#include "gs/propctrl.h"
#include "su/baddieDll.h"
#include "su/baddiedialog.h"

typedef struct {
    f32 unk0[3];
    f32 unkC[3];
    f32 unk18[3];
    f32 unk24;
} Struct_chfantasyathlete_line;

typedef struct {
    Struct_chfantasyathlete_line unk0[3];
    s32 unk78[7];
    f32 unk94[7];
} Struct_chfantasyathlete_mem;

typedef struct {
    f32 unk0;
    u16 unk4;
    u16 unk6;
} Struct_chfantasyathlete_state;

typedef struct {
    Vec2f unk0[6];
} Struct_chfantasyathlete_curve6;

typedef struct {
    Vec2f unk0[5];
} Struct_chfantasyathlete_curve5;

s32 character_getMoveCategory(s32);
s32 actor_isAtIdealYaw(Actor *);
f32 actor_getPathYaw(Actor *, f32);

void chfantasyathlete_setState(Actor *actor, s32 arg1);
void chfantasyathlete_findCourseProps(Actor *actor, Struct_chfantasyathlete_mem *mem);
void chfantasyathlete_getSegmentMidpoint(f32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4);
s32 chfantasyathlete_updateDialogue(Actor *actor, s32 arg1, s32 arg2, s16 arg3, s16 arg4, s32 arg5);
int chfantasyathlete_isPlayerCrossing(Actor *actor, f32 *arg1, f32 *arg2, f32 *arg3, f32 arg4, f32 *arg5, f32 *arg6);
s32 chfantasyathlete_isAtIdealYaw(Actor *actor);
void chfantasyathlete_updatePathSpeed(Actor *actor);
s32 chfantasyathlete_updateRaceProgress(Actor *actor, f32 *arg1, f32 *arg2, f32 *arg3, f32 arg4);
void chfantasyathlete_stopCamera(Actor *actor);
void chfantasyathlete_playFootsteps(Actor *actor);
void chfantasyathlete_startPath(Actor *actor, Struct_chfantasyathlete_mem *mem, s32 arg2, u8 arg3);
void chfantasyathlete_switchCamera(Actor *actor, ActorMarker *arg1, s32 arg2, s32 arg3);
void chfantasyathlete_updateCamera(Actor *actor, s32 arg1, s32 arg2);
void chfantasyathlete_startDialogueCamera(Actor *actor);

void chfantasyathlete_update(Actor *actor);
void chfantasyathlete_updateState(Actor *actor);
void chfantasyathlete_init(Actor *actor);
s32 chfantasyathlete_eventHandler(Actor *actor, ActorEventId arg1, s32 arg2);

Struct_chfantasyathlete_state D_80803030_chfantasyathlete[36] = {
    { 0.0f, 0, 0 },
    { 5.7f, 1017, 9 },
    { 5.7f, 1017, 9 },
    { 5.7f, 1017, 9 },
    { 4.4f, 1022, 9 },
    { 1.0f, 1018, 9 },
    { 1.0f, 1018, 9 },
    { 2.2f, 1020, 9 },
    { 1.0f, 1019, 9 },
    { 1.0f, 1019, 9 },
    { 1.0f, 1019, 9 },
    { 1.0f, 1019, 9 },
    { 1.0f, 1020, 9 },
    { 1.0f, 1019, 9 },
    { 2.6f, 1023, 9 },
    { 2.6f, 0x400, 9 },
    { 2.6f, 1023, 9 },
    { 2.6f, 1023, 9 },
    { 2.6f, 1023, 9 },
    { 1.0f, 1020, 9 },
    { 1.0f, 1020, 9 },
    { 2.2f, 1018, 9 },
    { 5.7f, 1017, 9 },
    { 5.7f, 1017, 9 },
    { 5.7f, 1017, 9 },
    { 5.7f, 1017, 9 },
    { 5.7f, 1018, 9 },
    { 5.7f, 1017, 9 },
    { 2.6f, 1021, 9 },
    { 4.4f, 1022, 9 },
    { 5.7f, 1017, 9 },
    { 2.6f, 1021, 9 },
    { 5.7f, 1017, 9 },
    { 1.0f, 1018, 9 },
    { 2.6f, 1021, 74 },
    { 5.7f, 1017, 9 },
};

f32 D_80803150_chfantasyathlete[3] = { 13950.0f, 4045.0f, -13990.0f };
Struct_chfantasyathlete_curve6 D_8080315C_chfantasyathlete = { { { 0.0f, 0.4f }, { 0.2f, 1.0f }, { 0.3f, 1.0f }, { 0.5f, 0.4f }, { 0.7f, 1.0f }, { 0.8f, 1.0f } } };
Struct_chfantasyathlete_curve5 D_8080318C_chfantasyathlete = { { { 0.16f, 0.0f }, { 0.2f, 0.75f }, { 0.43f, 1.0f }, { 0.7f, 0.75f }, { 0.64f, 0.0f } } };

ActorData D_808031B4_chfantasyathlete = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x477,
    /*0x4*/ 0x89E,
    /*0x6*/ 1,
    /*0x8*/ D_80803030_chfantasyathlete,
    /*0xC*/ chfantasyathlete_update,
    /*0x10*/ chfantasyathlete_updateState,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0xBB8,
    /*0x1A*/ 0,
    /*0x1C*/ 1.5f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x84,
    /*0x26*/ 0x100,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0xB0,
    /*0x32*/ 0,
    /*0x34*/ chfantasyathlete_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8400,
    /*0x3E*/ 0x4402,
    /*0x40*/ chfantasyathlete_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chfantasyathlete_updateMusic(Actor *actor, s32 arg1) {
    if (arg1 != 0) {
        if (flag_getAndSetValue(FLAG3_A51_UNK, 1) == 0) {
            comusic_updateModeFade(1);
        }
    } else if (flag_getAndSetValue(FLAG3_A51_UNK, 0) != 0) {
        comusic_updateModeFade(0);
    }
}

void chfantasyathlete_init(Actor *actor) {
    Struct_chfantasyathlete_mem *mem;
    Prop *props[2];
    f32 position[3];

    if (_glcutDll_isSpecialCutsceneActive()) {
        chfantasyathlete_setState(actor, 0x22);
        return;
    }
    mem = actor_getAdditionalMem(actor, 0);
    if (!collectable_isSpawned(0x48, 1)) {
        chfantasyathlete_findCourseProps(actor, mem);
        _gccubesearch_findPropsByActorId(0x47B, props, 2);
        _nodeprop_getPosition(props[0], position);
        _nodeprop_getPosition(props[1], mem->unk0[2].unk0);
        chfantasyathlete_getSegmentMidpoint(position, mem->unk0[2].unk0, mem->unk0[2].unk18, mem->unk0[2].unkC, &mem->unk0[2].unk24);
        if (flag_getValue(FLAG_3DD_UNK)) {
            if (map_getReturnMap() != 0x18) {
                chfantasyathlete_setState(actor, 0x16);
            }
        } else {
            _gccubesearch_findPropsByActorId(0x47A, props, 2);
            _nodeprop_getPosition(props[0], mem->unk0[1].unk0);
            _nodeprop_getPosition(props[1], position);
            chfantasyathlete_getSegmentMidpoint(position, mem->unk0[1].unk0, mem->unk0[1].unk18, mem->unk0[1].unkC, &mem->unk0[1].unk24);
            if (flag_getValue(FLAG_3DC_UNK)) {
                if (map_getReturnMap() != 0x17) {
                    chfantasyathlete_setState(actor, 8);
                }
            } else {
                _gccubesearch_findPropsByActorId(0x478, props, 2);
                _nodeprop_getPosition(props[1], mem->unk0[0].unk0);
                _nodeprop_getPosition(props[0], position);
                chfantasyathlete_getSegmentMidpoint(position, mem->unk0[0].unk0, mem->unk0[0].unk18, mem->unk0[0].unkC, &mem->unk0[0].unk24);
                chfantasyathlete_setState(actor, 1);
            }
        }
        if (map_getReturnMap() == 0x17) {
            character_applySwapControlState(character_getActiveIndex(), 3);
            if (flag_getValue(FLAG2_6D6_UNK)) {
                if (flag_getValue(FLAG2_6D7_UNK)) {
                    chfantasyathlete_setState(actor, 0xF);
                } else {
                    chfantasyathlete_setState(actor, 0xE);
                }
                flag_setValueFalse(FLAG2_6D6_UNK);
            } else {
                chfantasyathlete_setState(actor, 0xB);
            }
        } else if (map_getReturnMap() == 0x18) {
            if (flag_getValue(FLAG2_6D6_UNK)) {
                if (flag_getValue(FLAG2_6D7_UNK)) {
                    chfantasyathlete_setState(actor, 0x1D);
                } else {
                    chfantasyathlete_setState(actor, 0x1C);
                }
                flag_setValueFalse(FLAG2_6D6_UNK);
            } else {
                chfantasyathlete_setState(actor, 0x19);
            }
        }
    } else {
        actorMarker_mark_delete(actor->marker);
    }
}

void chfantasyathlete_updateState(Actor *actor) {
    Struct_chfantasyathlete_mem *mem = actor_getAdditionalMem(actor, 0);

    switch (actor->unk70_10) {
        case 1: {
            s32 text = 0;
            s32 repeatText;
            f32 position[3];

            switch (character_getTransform(character_getActiveIndex())) {
                case 1:
                    text = 0x13E0;
                    repeatText = 0x13E1;
                    break;
                case 0xA:
                    text = 0x1454;
                    repeatText = 0x13E1;
                    break;
                case 0xB:
                    text = 0x1455;
                    repeatText = 0x1456;
                    break;
            }
            if (text != 0) {
                chfantasyathlete_updateDialogue(actor, FLAG_3D9_UNK, 500, text, repeatText, 0);
            }
            if (!character_isFlying(character_getActiveIndex()) && flag_getValue(FLAG_3D9_UNK)) {
                character_getCoords(character_getActiveIndex(), position);
                if (chfantasyathlete_isPlayerCrossing(actor, mem->unk0[0].unkC, mem->unk0[0].unk18, mem->unk0[0].unk0, mem->unk0[0].unk24, position, &actor->actorDataf[5])) {
                    chfantasyathlete_setState(actor, 2);
                }
            }
            break;
        }
        case 2:
            if (character_isStable(character_getActiveIndex())) {
                chfantasyathlete_setState(actor, 3);
            }
            break;
        case 3:
            if (timer_reachedZero_dupe(&actor->unk58)) {
                chfantasyathlete_setState(actor, 4);
            }
            break;
        case 4:
            chfantasyathlete_updateDialogue(actor, 0, 0, 0x13E2, 0, 0);
            break;
        case 5:
            if (chfantasyathlete_isAtIdealYaw(actor)) {
                chfantasyathlete_setState(actor, actor->unk70_10 + 1);
            }
            break;
        case 6:
        case 7:
        case 0x14:
        case 0x15:
            chfantasyathlete_updatePathSpeed(actor);
            func_80105834(actor);
            if (actor_isAtPathEnd(actor)) {
                chfantasyathlete_setState(actor, actor->unk70_10 + 1);
            }
            break;
        case 8:
            if (character_includedInTransformMask(character_getActiveIndex(), 0x200) && character_getMoveCategory(character_getActiveIndex()) == 0xC) {
                if (timer_reachedZero_dupe(&actor->unk58)) {
                    chfantasyathlete_updateDialogue(actor, 0, 500, flag_getValue(FLAG_341_UNK) ? 0x1435 : 0x1434, 0, 1);
                }
            } else {
                actor->unk58 = 2.0f;
                chfantasyathlete_updateDialogue(actor, FLAG_3DA_UNK, 500, 0x13E3, 0x13E4, 0);
            }
            break;
        case 0xB:
            actor->unk54 = actor_getPathYaw(actor, 0.0f);
            chfantasyathlete_isAtIdealYaw(actor);
            break;
        case 0xC:
            if (chfantasyathlete_updateRaceProgress(actor, mem->unk0[1].unkC, mem->unk0[1].unk18, mem->unk0[1].unk0, mem->unk0[1].unk24)) {
                chfantasyathlete_setState(actor, 0xD);
                flag_setValueTrue(FLAG_341_UNK);
            }
            break;
        case 0xE:
            chfantasyathlete_updateDialogue(actor, 0, 0, 0x13E7, 0, 1);
            break;
        case 0xF:
            chfantasyathlete_updateDialogue(actor, 0, 0, 0x13E6, 0, 0);
            break;
        case 0x11:
            if (chfantasyathlete_isAtIdealYaw(actor)) {
                chfantasyathlete_setState(actor, 0x12);
            }
            break;
        case 0x12:
            if (!func_8010C9B0(actor->position, 500) || controller_getButtonFrames(0, 1)) {
                chfantasyathlete_setState(actor, 8);
            }
            break;
        case 0x13:
            if (chfantasyathlete_isAtIdealYaw(actor)) {
                chfantasyathlete_setState(actor, 0x14);
            }
            break;
        case 0x16:
            if (character_statetimer_get(character_getActiveIndex(), 3) > 0.0f) {
                chfantasyathlete_updateDialogue(actor, 0x448, 500, 0x1437, 0x1437, 1);
            } else {
                chfantasyathlete_updateDialogue(actor, FLAG_3DB_UNK, 500, 0x13E8, 0x13E9, 1);
            }
            break;
        case 0x19:
            actor->unk54 = actor_getPathYaw(actor, 0.0f);
            chfantasyathlete_isAtIdealYaw(actor);
            break;
        case 0x1A:
            if (chfantasyathlete_updateRaceProgress(actor, mem->unk0[2].unkC, mem->unk0[2].unk18, mem->unk0[2].unk0, mem->unk0[2].unk24)) {
                chfantasyathlete_setState(actor, 0x1B);
            }
            break;
        case 0x1B:
            if (!comusic_isTrackQueued(0x16) && !comusic_isTrackQueued(0x17)) {
                _gcgoto_warpToMap(map_getCurrent(), 0x18);
            }
            break;
        case 0x1C:
            chfantasyathlete_updateDialogue(actor, 0, 0, 0x13EC, 0, 1);
            break;
        case 0x1D:
            chfantasyathlete_updateDialogue(actor, 0, 0, 0x13EB, 0, 0);
            break;
        case 0x1F:
            if (chfantasyathlete_isAtIdealYaw(actor)) {
                chfantasyathlete_setState(actor, 0x20);
            }
            break;
        case 0x20:
            if (!func_8010C9B0(actor->position, 500) || controller_getButtonFrames(0, 1)) {
                chfantasyathlete_setState(actor, 0x16);
            }
            break;
        case 0x21:
            chfantasyathlete_updatePathSpeed(actor);
            func_80105834(actor);
            if (actor_isAtPathEnd(actor)) {
                chfantasyathlete_stopCamera(actor);
                chfantasyathlete_updateMusic(actor, 0);
                actorMarker_mark_delete(actor->marker);
            }
            break;
        case 0x22:
            if (actor_isAnimStopped(actor)) {
                chfantasyathlete_setState(actor, 0x23);
            }
            break;
    }
    player_pushOutOfActorBody(actor, actor->position);
    chfantasyathlete_playFootsteps(actor);
}

void chfantasyathlete_setState(Actor *actor, s32 arg1) {
    Struct_chfantasyathlete_mem *mem = actor_getAdditionalMem(actor, 0);

    if (actor->unk70_10 == 0x16) {
        chfantasyathlete_updateMusic(actor, 1);
    }
    switch (arg1) {
        case 1:
            actor->actorDataf[5] = 1.0f;
            chfantasyathlete_startPath(actor, mem, 0, 0xA);
            actor->actorDataf[3] = actor->actorDataf[6] = 0.0f;
            break;
        case 2:
            func_800FC6B0(0x10);
            break;
        case 3:
            flag_setValueTrue(FLAG_3DC_UNK);
            actor->unk58 = 0.0f;
            break;
        case 5: {
            f32 yaw = actor->rotation[1];

            chfantasyathlete_switchCamera(actor, actor->marker, 0x3B, 0x2810);
            _subaddieDll_entrypoint_4(actor, 1);
            actor_setPathProgressAndFacing(actor, 0.0f);
            actor->unk54 = actor->rotation[1];
            actor->rotation[1] = yaw;
            break;
        }
        case 6:
            actor->actorDataf[6] = 750.0f;
            break;
        case 7:
            chfantasyathlete_startPath(actor, mem, 1, 6);
            chfantasyathlete_switchCamera(actor, actor->marker, 0x3C, 0x2810);
            actor->actorDataf[3] = actor->actorDataf[6] = 800.0f;
            break;
        case 8:
            if (actor->unk70_10 == 7) {
                chfantasyathlete_startPath(actor, mem, 2, 5);
            } else {
                chfantasyathlete_startPath(actor, mem, 2, 0xA);
            }
            _subaddieDll_entrypoint_4(actor, 0);
            actor->actorDataf[3] = actor->actorDataf[6] = 0.0f;
            actor->unk58 = 2.0f;
            chfantasyathlete_stopCamera(actor);
            break;
        case 9:
            actor->unk79_4 = 2;
            _subaddiedialog_show(actor->marker, 0x1412, 0xF, actor->position, 0x6B);
            break;
        case 0xA:
            chfantasyathlete_stopCamera(actor);
            flag_setValueFalse(FLAG2_6D6_UNK);
            _gcgoto_warpToMap(map_getCurrent(), 0x17);
            break;
        case 0xB: {
            f32 target[3];
            f32 position[3];

            character_getCoords(character_getActiveIndex(), position);
            ml_vec3f_getVecFromYaw(target, 65.0f, 200.0f);
            ml_vec3f_add(target, position);
            chfantasyathlete_startPath(actor, mem, 2, 6);
            _subaddiedialog_show(actor->marker, 0x13E5, 0xF, target, 0x6B);
            chfantasyathlete_updateCamera(actor, 2, 0);
            _subaddieDll_entrypoint_4(actor, 1);
            character_checkInterrupt(character_getActiveIndex(), 0x7F);
            break;
        }
        case 0xC:
            actor->unk64_20 = FALSE;
            actor->unk64_19 = FALSE;
            actor->actorDataf[5] = 1.0f;
            actor->actorDataf[7] = 1.0f;
            actor->actorDataf[6] = 1050.0f;
            func_800FDC28(0x13);
            chfantasyathlete_stopCamera(actor);
            break;
        case 0xD:
            flag_setValue(FLAG2_6D7_UNK, !actor->unk64_19);
            flag_setValueTrue(FLAG2_6D6_UNK);
            _gcgoto_warpToMap(map_getCurrent(), 0x17);
            break;
        case 0xE:
            chfantasyathlete_startPath(actor, mem, 2, 0xA);
            actor->rotation[1] = func_8010CD28(actor);
            break;
        case 0xF:
            flag_setValueTrue(FLAG_3DD_UNK);
            chfantasyathlete_startPath(actor, mem, 2, 0xA);
            actor->rotation[1] = func_8010CD28(actor);
            break;
        case 0x10:
            _subaddiedialog_show(actor->marker, 0x1413, 0xF, actor->position, 0x6B);
            character_checkInterrupt(character_getActiveIndex(), 0x80);
            break;
        case 0x11:
            actor->unk54 = mem->unk94[2];
            chfantasyathlete_stopCamera(actor);
            break;
        case 0x13: {
            f32 yaw = actor->rotation[1];

            chfantasyathlete_startPath(actor, mem, 3, 5);
            actor->unk54 = actor->rotation[1];
            actor->rotation[1] = yaw;
            chfantasyathlete_switchCamera(actor, actor->marker, 0x3D, 0x2811);
            break;
        }
        case 0x14:
            _subaddieDll_entrypoint_4(actor, 1);
            actor->actorDataf[3] = 0.0f;
            actor->actorDataf[6] = 750.0f;
            break;
        case 0x15:
            chfantasyathlete_switchCamera(actor, actor->marker, 0x3E, 0x2811);
            chfantasyathlete_startPath(actor, mem, 4, 6);
            actor->actorDataf[3] = actor->actorDataf[6] = 750.0f;
            character_checkInterrupt(character_getActiveIndex(), 0x80);
            break;
        case 0x16:
            _subaddieDll_entrypoint_4(actor, 0);
            if (actor->unk70_10 == 0x15) {
                chfantasyathlete_startPath(actor, mem, 5, 5);
            } else {
                chfantasyathlete_startPath(actor, mem, 5, 0xA);
            }
            actor->actorDataf[3] = actor->actorDataf[6] = 0.0f;
            chfantasyathlete_updateMusic(actor, 0);
            chfantasyathlete_stopCamera(actor);
            break;
        case 0x17:
            actor->unk79_4 = 2;
            _subaddiedialog_show(actor->marker, 0x1414, 0xF, actor->position, 0x6B);
            break;
        case 0x18:
            chfantasyathlete_stopCamera(actor);
            flag_setValueFalse(FLAG2_6D6_UNK);
            _gcgoto_warpToMap(map_getCurrent(), 0x18);
            break;
        case 0x19: {
            f32 target[3];
            f32 position[3];

            character_getCoords(character_getActiveIndex(), position);
            ml_vec3f_getVecFromYaw(target, 335.0f, 200.0f);
            ml_vec3f_add(target, position);
            chfantasyathlete_startPath(actor, mem, 5, 6);
            _subaddiedialog_show(actor->marker, 0x13EA, 0xF, target, 0x6B);
            break;
        }
        case 0x1A:
            chfantasyathlete_stopCamera(actor);
            actor->unk64_20 = FALSE;
            actor->unk64_19 = FALSE;
            actor->actorDataf[5] = 1.0f;
            actor->actorDataf[7] = 1.0f;
            _subaddieDll_entrypoint_4(actor, 1);
            actor->actorDataf[3] = 0.0f;
            actor->actorDataf[6] = 1400.0f;
            func_800FDC28(0x13);
            break;
        case 0x1B:
            flag_setValue(FLAG2_6D7_UNK, !actor->unk64_19);
            flag_setValueTrue(FLAG2_6D6_UNK);
            _gcgoto_warpToMap(map_getCurrent(), 0x18);
            break;
        case 0x1C:
            chfantasyathlete_startPath(actor, mem, 5, 0xA);
            actor->rotation[1] = func_8010CD28(actor);
            break;
        case 0x1D:
            chfantasyathlete_startPath(actor, mem, 5, 0xA);
            actor->rotation[1] = func_8010CD28(actor);
            break;
        case 0x1E:
            character_setControlState(character_getActiveIndex(), 0);
            _subaddiedialog_show(actor->marker, 0x1415, 0xF, actor->position, 0x6B);
            break;
        case 0x1F:
            actor->unk54 = mem->unk94[5];
            break;
        case 0x20:
            chfantasyathlete_stopCamera(actor);
            break;
        case 0x21:
            collectable_spawnItem(0x48, 1, actor->position, 0, NULL);
            chfantasyathlete_switchCamera(actor, actor->marker, 0x40, 0x2830);
            chfantasyathlete_startPath(actor, mem, 6, 5);
            _subaddieDll_entrypoint_4(actor, 1);
            actor->unk58 = 1.0f;
            actor->actorDataf[3] = 0.0f;
            actor->actorDataf[6] = 700.0f;
            break;
        case 0x22:
            ml_vec3f_copy(actor->position, D_80803150_chfantasyathlete);
            break;
    }
    func_80102424(actor, arg1);
}

int chfantasyathlete_isPlayerCrossing(Actor *actor, f32 *arg1, f32 *arg2, f32 *arg3, f32 arg4, f32 *arg5, f32 *arg6) {
    f32 side;
    f32 direction[3];
    int crossed;

    if (ml_isPointInCylinder(arg2, arg4, 1000.0f, 0.0f, arg5)) {
        ml_getdiff_vec3f(direction, arg5, arg3);
        ml_vec3f_normalizeMagnitude(direction);
        side = ml_getSignedYawSine(arg1, direction);
        crossed = side >= 0.0f && *arg6 <= 0.0f;
        *arg6 = side;
        return crossed;
    }
    *arg6 = 1.0f;
    return FALSE;
}

s32 chfantasyathlete_eventHandler(Actor *actor, ActorEventId arg1, s32 arg2) {
    f32 sp28[4];
    s32 lo;
    u32 hi;

    switch (arg1) {
        case 0x2E:
            actor->unk79_4 = 3;
            switch (((s16 *)&arg2)[0]) {
                case 0x13E2:
                    chfantasyathlete_setState(actor, 5);
                    return 1;
                case 0x1434:
                case 0x1435:
                    if (((s16 *)&arg2)[1] == 1) {
                        chfantasyathlete_setState(actor, 0xA);
                    } else {
                        chfantasyathlete_setState(actor, 9);
                    }
                    return 1;
                case 0x1412:
                    chfantasyathlete_setState(actor, 8);
                    return 1;
                case 0x1411:
                    chfantasyathlete_setState(actor, 8);
                    return 1;
                case 0x13E5:
                    chfantasyathlete_setState(actor, 0xC);
                    return 1;
                case 0x13E7:
                    if (((s16 *)&arg2)[1] == 1) {
                        chfantasyathlete_setState(actor, 0xB);
                    } else {
                        chfantasyathlete_setState(actor, 0x10);
                    }
                    return 1;
                case 0x1413:
                    chfantasyathlete_setState(actor, 0x11);
                    return 1;
                case 0x13E6:
                    func_800C01A8(0x6B, 0x4000);
                    chfantasyathlete_setState(actor, 0x13);
                    return 1;
                case 0x13E8:
                case 0x13E9:
                case 0x1437:
                    if (((s16 *)&arg2)[1] == 1) {
                        chfantasyathlete_setState(actor, 0x18);
                    } else {
                        chfantasyathlete_setState(actor, 0x17);
                    }
                    return 1;
                case 0x1414:
                    chfantasyathlete_setState(actor, 0x16);
                    return 1;
                case 0x13EA:
                    chfantasyathlete_setState(actor, 0x1A);
                    return 1;
                case 0x13EC:
                    if (((s16 *)&arg2)[1] == 1) {
                        chfantasyathlete_setState(actor, 0x19);
                    } else {
                        chfantasyathlete_setState(actor, 0x1E);
                    }
                    return 1;
                case 0x1415:
                    chfantasyathlete_setState(actor, 0x20);
                    return 1;
                case 0x13EB:
                    chfantasyathlete_setState(actor, 0x21);
                    return 1;
                case 0x13E0:
                case 0x13E1:
                case 0x13E3:
                case 0x13E4:
                case 0x1454:
                case 0x1455:
                case 0x1456:
                    chfantasyathlete_stopCamera(actor);
                    break;
            }
            return 1;
        case 0x52:
            sp28[0] = actor_getModelHeight(actor);
            sp28[1] = actor_getModelRadius(actor);
            sp28[2] = actor_getModelRadius(actor);
            sp28[3] = sp28[0] * 0.25f;
            _gcdialogcamera_setScaledView(sp28, actor->scale);
            return 1;
        case 0x57:
            lo = arg2 & 0xFFFF;
            hi = (arg2 & 0xFFFF0000) >> 0x10;
            if (_gcdialogcamera_isDialogStateDifferent(lo, hi)) {
                chfantasyathlete_updateCamera(actor, lo, hi);
                return 2;
            }
            return 1;
        case 0x1F:
            actor_preDraw(actor);
            switch (D_80803030_chfantasyathlete[actor->unk70_10].unk4) {
                case 0x3F9:
                case 0x3FA:
                case 0x3FD:
                case 0x3FE:
                    modelRender_setAppendageVisibility(3, 0);
                    modelRender_setAppendageVisibility(4, 1);
                    return 1;
                case 0x3FB:
                case 0x3FC:
                case 0x3FF:
                case 0x400:
                    modelRender_setAppendageVisibility(3, 1);
                    modelRender_setAppendageVisibility(4, 2);
                    break;
            }
            return 1;
        default:
            return 0;
    }
}

void chfantasyathlete_getSegmentMidpoint(f32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4) {
    ml_getdiff_vec3f(arg3, arg0, arg1);
    ml_vec3f_normalizeMagnitude(arg3);
    ml_vec3f_sum(arg2, arg1, arg0);
    ml_vec3f_apply_scale(arg2, 0.5f);
    *arg4 = ml_vec3f_distance(arg1, arg0) * 0.5f;
}

void chfantasyathlete_findCourseProps(Actor *actor, Struct_chfantasyathlete_mem *mem) {
    Prop *props[10];
    s32 count;
    s32 i;
    f32 position[3];
    s32 index;

    count = _gccubesearch_findPropsByActorId(0x479, props, 10);
    for (i = 0; i < count; i++) {
        index = _gspropctrl_getPosition(props[i]) - 0x32;
        _nodeprop_getPosition(props[i], position);
        mem->unk94[index] = _gspropctrl_entrypoint_12((s32) props[i]);
        mem->unk78[index] = _glsplinefind_getIndexAtPosition(position);
    }
}

void chfantasyathlete_updatePathSpeed(Actor *actor) {
    actor->actorDataf[3] = ml_moveTowards_f(actor->actorDataf[3], actor->actorDataf[6], 50.0f);
    switch (D_80803030_chfantasyathlete[actor->unk70_10].unk4) {
        case 0x3FA: {
            Struct_chfantasyathlete_curve6 curve = D_8080315C_chfantasyathlete;

            actor_setAnimDuration(actor, ml_map_f(actor->actorDataf[3], 250.0f, 1000.0f, 1.25f, 0.5f));
            actor_setPathSpeed(actor, actor->actorDataf[3] * func_800F3780(actor_getAnimTimer(actor), curve.unk0, 6));
            break;
        }
        case 0x3FC: {
            Struct_chfantasyathlete_curve5 curve = D_8080318C_chfantasyathlete;

            actor_setAnimDuration(actor, ml_map_f(actor->actorDataf[3], 250.0f, 800.0f, 1.5f, 0.75f));
            actor_setPathSpeed(actor, actor->actorDataf[3] * func_800F3780(actor_getAnimTimer(actor), curve.unk0, 5));
            break;
        }
    }
}

void chfantasyathlete_startPath(Actor *actor, Struct_chfantasyathlete_mem *mem, s32 arg2, u8 arg3) {
    if (arg3 & 2) {
        spline_getPointAtProgress(spline_get(mem->unk78[arg2]), 0.0f, actor->position);
    }
    actor_startPath(actor, mem->unk78[arg2], 0.0f, (arg3 & 2) ? 0 : 1);
    if (arg3 & 8) {
        actor->rotation[1] = mem->unk94[arg2];
    }
}

void chfantasyathlete_playFootsteps(Actor *actor) {
    switch (D_80803030_chfantasyathlete[actor->unk70_10].unk4) {
        case 0x3F9:
            if (actor_isAnimAt(actor, 0.06f) || actor_isAnimAt(actor, 0.26f) || actor_isAnimAt(actor, 0.46f)) {
                sfxsource_playPackedAtPosition((((u32)(rand_fBounded(1.1f, 1.2f) * 1023.0f) & 0x7FF) << 21) + 0x1B5E23, actor->position, 0x4B000FA);
            }
            if (actor_isAnimAt(actor, 0.17f) || actor_isAnimAt(actor, 0.37f) || actor_isAnimAt(actor, 0.57f)) {
                sfxsource_playPackedAtPosition((((u32)(rand_fBounded(1.1f, 1.2f) * 1023.0f) & 0x7FF) << 21) + 0x1B5E24, actor->position, 0x4B000FA);
            }
            if (actor_isAnimAt(actor, 0.7f)) {
                sfxsource_playPackedAtPosition((((u32)(rand_fBounded(0.95f, 1.05f) * 1023.0f) & 0x7FF) << 21) + 0x1B5E26, actor->position, 0x4B000FA);
            }
            break;
        case 0x3FA:
            if (actor_isAnimAt(actor, 0.45f) || actor_isAnimAt(actor, 0.95f)) {
                sfxsource_playPackedAtPosition((((u32)(rand_fBounded(0.9f, 1.1f) * 1023.0f) & 0x7FF) << 21) + 0x1F4404, actor->position, 0x4B000FA);
            }
            if (actor_isAnimAt(actor, 0.4f)) {
                sfxsource_playPackedAtPosition((((u32)(rand_fBounded(1.25f, 1.35f) * 1023.0f) & 0x7FF) << 21) + 0xBBD8A, actor->position, 0x4B000FA);
            }
            if (actor_isAnimAt(actor, 0.9f)) {
                sfxsource_playPackedAtPosition((((u32)(rand_fBounded(1.25f, 1.35f) * 1023.0f) & 0x7FF) << 21) + 0x1F58B, actor->position, 0x4B000FA);
            }
            break;
        case 0x3FD:
            if (actor_isAnimAt(actor, 0.05f)) {
                sfxsource_playPackedAtPosition((((u32)(rand_fBounded(0.95f, 1.05f) * 1023.0f) & 0x7FF) << 21) + 0x1B5E26, actor->position, 0x4B000FA);
            }
            if (actor_isAnimAt(actor, 0.42f)) {
                sfxsource_playPackedAtPosition((((u32)(rand_fBounded(0.75f, 0.85f) * 1023.0f) & 0x7FF) << 21) + 0x1B5E1F, actor->position, 0x4B000FA);
            }
            if (actor_isAnimAt(actor, 0.66f)) {
                sfxsource_playPackedAtPosition((((u32)(rand_fBounded(0.75f, 0.85f) * 1023.0f) & 0x7FF) << 21) + 0x1B5E1F, actor->position, 0x4B000FA);
            }
            break;
        case 0x3FE:
            if (actor_isAnimAt(actor, 0.32f)) {
                sfxsource_playPackedAtPosition((((u32)(rand_fBounded(0.55f, 0.65f) * 1023.0f) & 0x7FF) << 21) + 0x1B5E1E, actor->position, 0x4B000FA);
            } else if (actor_isAnimAt(actor, 0.1f)) {
                sfxsource_playPackedAtPosition((((u32)(rand_fBounded(0.95f, 1.05f) * 1023.0f) & 0x7FF) << 21) + 0x1B5E25, actor->position, 0x4B000FA);
            }
            break;
        case 0x3FC:
            if (actor_isAnimAt(actor, 0.1f)) {
                sfxsource_playPackedAtPosition((((u32)(rand_fBounded(1.1f, 1.2f) * 1023.0f) & 0x7FF) << 21) + 0x138E23, actor->position, 0x4B000FA);
            }
            if (actor_isAnimAt(actor, 0.17f)) {
                sfxsource_playPackedAtPosition(0x7FF38CD5, actor->position, 0x4B000FA);
            }
            if (actor_isAnimAt(actor, 0.7f)) {
                sfxsource_playPackedAtPosition((((u32)(rand_fBounded(1.25f, 1.35f) * 1023.0f) & 0x7FF) << 21) + 0x9C58B, actor->position, 0x4B000FA);
            }
            break;
        case 0x3FF:
            if (actor_isAnimAt(actor, 0.1f) || actor_isAnimAt(actor, 0.42f) || actor_isAnimAt(actor, 0.6f)) {
                sfxsource_playPackedAtPosition(0x665B5E1F, actor->position, 0x4B000FA);
            }
            break;
        case 0x400:
            if (actor_isAnimAt(actor, 0.34f)) {
                sfxsource_playPackedAtPosition((((u32)(rand_fBounded(0.55f, 0.65f) * 1023.0f) & 0x7FF) << 21) + 0x1B5E1E, actor->position, 0x4B000FA);
            }
            break;
    }
}

s32 chfantasyathlete_updateDialogue(Actor *actor, s32 arg1, s32 arg2, s16 arg3, s16 arg4, s32 arg5) {
    s32 flags = (arg5 ? 0x40 : 1) | 0xE;

    switch (actor->unk79_4) {
        case 0:
            if ((arg2 ? func_8010C9B0(actor->position, arg2) : TRUE) && character_isStable(character_getActiveIndex())) {
                actor->unk54 = func_8010CD28(actor);
                actor->unk50 = actor->rotation[1];
                if (arg1) {
                    if (flag_getValue(arg1)) {
                        if (controller_getButtonFrames(0, 1)) {
                            actor->unk79_4 = 1;
                            _subaddiedialog_show(actor->marker, arg4, flags, actor->position, 0x6B);
                            chfantasyathlete_startDialogueCamera(actor);
                            return TRUE;
                        }
                    } else {
                        actor->unk79_4 = 1;
                        flag_setValueTrue(arg1);
                        _subaddiedialog_show(actor->marker, arg3, flags, actor->position, 0x6B);
                        chfantasyathlete_startDialogueCamera(actor);
                        return TRUE;
                    }
                } else {
                    actor->unk79_4 = 1;
                    _subaddiedialog_show(actor->marker, arg3, flags, actor->position, 0x6B);
                    chfantasyathlete_startDialogueCamera(actor);
                    return TRUE;
                }
            }
            return FALSE;
        case 1:
            if (chfantasyathlete_isAtIdealYaw(actor)) {
                actor->unk79_4 = 2;
            }
            return TRUE;
        case 2:
            return TRUE;
        case 3:
            actor->unk54 = actor->unk50;
            if (chfantasyathlete_isAtIdealYaw(actor)) {
                actor->unk79_4 = 0;
                return FALSE;
            }
            return TRUE;
    }
    return FALSE;
}

s32 chfantasyathlete_isAtIdealYaw(Actor *actor) {
    actor_turnToIdealYawWithEase(actor, 0.2f, 0.1f, 10.0f);
    return actor_isAtIdealYaw(actor);
}

s32 chfantasyathlete_updateRaceProgress(Actor *actor, f32 *arg1, f32 *arg2, f32 *arg3, f32 arg4) {
    f32 position[3];

    chfantasyathlete_updatePathSpeed(actor);
    func_80105834(actor);
    character_getCoords(character_getActiveIndex(), position);
    if (!actor->unk64_19) {
        if (position[1] < arg2[1] - 150.0f && !character_isStable(character_getActiveIndex())) {
            character_statetimer_set(character_getActiveIndex(), 3, 0.0f);
            func_800FDC28(0);
            if (!actor->unk64_20) {
                func_800FC6B0(0x17);
                actor->unk64_19 = TRUE;
            }
            return TRUE;
        }
        if (chfantasyathlete_isPlayerCrossing(actor, arg1, arg2, arg3, arg4, position, &actor->actorDataf[5])) {
            func_800FDC28(0);
            func_800FC6B0(0x16);
            actor->unk64_20 = TRUE;
        }
    }
    if (!actor->unk64_20) {
        if (position[1] < arg2[1] - 150.0f && !character_isStable(character_getActiveIndex())) {
            character_statetimer_set(character_getActiveIndex(), 3, 0.0f);
            func_800FDC28(0);
            func_800FC6B0(0x17);
            actor->unk64_19 = TRUE;
            return TRUE;
        }
        if (chfantasyathlete_isPlayerCrossing(actor, arg1, arg2, arg3, arg4, actor->position, &actor->actorDataf[7])) {
            func_800FDC28(0);
            func_800FC6B0(0x17);
            actor->unk64_19 = TRUE;
        }
    }
    if (actor->unk64_20 || actor->unk64_19) {
        character_statetimer_set(character_getActiveIndex(), 3, 0.0f);
        actor->actorDataf[3] *= 0.9f;
        if (!comusic_isTrackQueued(0x16) && !comusic_isTrackQueued(0x17)) {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

void chfantasyathlete_switchCamera(Actor *actor, ActorMarker *arg1, s32 arg2, s32 arg3) {
    switch (actor->actorData[0]) {
        case 0:
            _capod_entrypoint_2(actor->marker, 0x2B, 0x10);
            /* fallthrough */
        case 1:
            actor->actorData[0] = 2;
            /* fallthrough */
        case 2:
            _capod_entrypoint_6(arg1, arg2, arg3);
            break;
    }
}

void chfantasyathlete_updateCamera(Actor *actor, s32 arg1, s32 arg2) {
    switch (actor->actorData[0]) {
        case 0:
            _capod_entrypoint_2(actor->marker, 0x2B, 0, actor);
            /* fallthrough */
        case 2:
            _capod_entrypoint_8(1);
            actor->actorData[0] = 1;
            arg1 = 2;
            arg2 = 1;
            _gcdialogcamera_updateActorFocus(actor->marker);
            _gcdialogcamera_updatePlayerCamera();
            /* fallthrough */
        case 1:
            _capod_entrypoint_7(arg1, arg2);
            break;
    }
}

void chfantasyathlete_stopCamera(Actor *actor) {
    if (actor->actorData[0] != 0) {
        _capod_entrypoint_3(0, actor);
        actor->actorData[0] = 0;
    }
}

void chfantasyathlete_startDialogueCamera(Actor *actor) {
    if (actor->actorData[0] != 1) {
        chfantasyathlete_updateCamera(actor, 2, 0);
    }
}

void chfantasyathlete_update(Actor *actor) {
    if (_glcutDll_isSpecialCutsceneActive() != 0) {
        chfantasyathlete_updateState(actor);
    }
}

ActorData* chfantasyathlete_getActorData()
{
    return &D_808031B4_chfantasyathlete;
}
