#include "common.h"
#include "gameflags.h"
#include "ca/pod.h"
#include "core2/1E691A0.h"
#include "core2/1E99980.h"
#include "core2/1EA9160.h"
#include "core2/1EAAD80.h"
#include "core2/1EB3750.h"
#include "core2/1EB5980.h"
#include "core2/1EC3810.h"
#include "core2/1EC8070.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDCA30.h"
#include "core2/1EDDC40.h"
#include "core2/1EDED00.h"
#include "core2/1EDFED0.h"
#include "core2/1EE27C0.h"
#include "core2/1EE4020.h"
#include "core2/1EE5DF0.h"
#include "gc/dialogcamera.h"
#include "gl/cutDll.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/baddiefind.h"
#include "su/baddieitem.h"
#include "su/deflect.h"
#include "su/expression.h"

s32 _chbadshad_updateSkeletonShadow(Actor *, s32, f32, f32 *);
s32 _chdoor_eventHandler(Actor *, s32, s32);
s32 _chdoormake_openAlongYaw(Actor *, f32, u32, s32);
void _chdoormake_setMotionSpeed(Actor *, f32);
void _chdoormake_setPreset(Actor *, u32);
void _chexploder_queueAtPosition(void *, void *, u32);
void _chexploder_setScaledCollisionRadius(Actor *, s32);
void actor_followPathThenDelete(Actor *);
void func_80105BAC(Actor *);
s32 actor_isWithinHorizontalRangeOfPlayer(f32 *, s32);

void chjollyroger_updateSound(Actor *actor);
s32 chjollyroger_updateDialogue(Actor *actor, subaddiedialog_UnkStruct1 *arg1, volatile s32 arg2, s32 arg3);
void chjollyroger_updateEvent(Actor *actor, s32 arg1, s32 arg2);
void chjollyroger_startDialogue(Actor *actor);
void chjollyroger_updateDialogueResult(Actor *actor, s32 arg1, s32 arg2);
s32 chjollyroger_updateCameraState(Actor *actor, s32 arg1, s32 arg2);
void chjollyroger_stopCamera(Actor *actor);
void chjollyroger_setCameraMode(Actor *actor, s32 arg1, s32 arg2);
void chjollyroger_switchCamera(Actor *actor, s32 arg1, s32 arg2);
void chjollyroger_switchCameraToFixedPosition(Actor *actor, s32 arg1, s32 arg2);
void chjollyroger_spawnExploder(Actor *actor);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chjollyroger_Anim;

void chjollyroger_actor360_update(Actor *actor);
void chjollyroger_freeExpression(Actor *actor);
void chjollyroger_actor360_init(Actor *actor);
s32 chjollyroger_actor360_eventHandler(Actor *actor, s32 arg1, s32 arg2);
void chjollyroger_actor361_update(Actor *actor);
void chjollyroger_actor361_init(Actor *actor);
s32 chjollyroger_actor361_eventHandler(Actor *actor, s32 event, s32 arg2);
void _chdoor_update(Actor *);
void chjollyroger_actor36A_init(Actor *actor);
void _bsbtrot_ttrotWalk_init(Actor *);
s32 chjollyroger_actor36A_eventHandler(Actor *actor, s32 arg1, s32 arg2);

subaddiedialog_UnkStruct1 D_80801200_chjollyroger[7] = {
    { 1, 0xFFE, 1, 0 },
    { 1, 0xFFF, 2, 0 },
    { 512, 0x1050, 1, 0 },
    { 512, 0xFFF, 2, 0 },
    { 0x400, 0x1051, 1, 0 },
    { 0x400, 0xFFF, 2, 0 },
    { 0xFFFEDFFF, 0x1210, 3, 0 },
};

subaddiedialog_UnkStruct1 D_80801238_chjollyroger[7] = {
    { 1, 0x1000, 1, 0 },
    { 1, 0x1001, 2, 0 },
    { 512, 0x1052, 1, 0 },
    { 512, 0x1001, 2, 0 },
    { 0x400, 0x1053, 1, 0 },
    { 0x400, 0x1001, 2, 0 },
    { 0xFFFEDFFF, 0x1210, 3, 0 },
};

subaddiedialog_UnkStruct1 D_80801270_chjollyroger[7] = {
    { 1, 0xFFC, 1, 0 },
    { 1, 0xFFD, 2, 0 },
    { 512, 0xFFC, 1, 0 },
    { 512, 0x1056, 2, 0 },
    { 0x400, 0x1055, 1, 0 },
    { 0x400, 0xFFD, 2, 0 },
    { 0xFFFEDFFF, 0x1210, 3, 0 },
};

f32 D_808012A8_chjollyroger[4] = { 315.0f, 120.0f, 80.0f, 160.0f };
f32 D_808012B8_chjollyroger[4] = { 180.0f, 200.0f, 120.0f, 150.0f };

Struct_chjollyroger_Anim D_808012C8_chjollyroger[10] = {
    { 0.0f, 0, 0 },
    { 9.5f, 0x154, 1 },
    { 9.9f, 0x154, 1 },
    { 3.8f, 0x3E4, 1 },
    { 7.1f, 0x155, 2 },
    { 3.8f, 0x3E4, 1 },
    { 7.1f, 0x155, 1 },
    { 9.9f, 0x154, 1 },
    { 3.8f, 0x3E4, 1 },
    { 7.1f, 0x155, 1 },
};

Struct_chjollyroger_Anim D_80801318_chjollyroger[8] = {
    { 0.0f, 0, 0 },
    { 9.0f, 0x156, 1 },
    { 9.0f, 0x156, 1 },
    { 9.0f, 0x156, 1 },
    { 0.8f, 0x157, 1 },
    { 9.0f, 0x156, 1 },
    { 9.0f, 0x156, 1 },
    { 9.0f, 0x156, 1 },
};

ActorData D_80801358_chjollyroger = {
    /*0x0*/ 0x2F3,
    /*0x2*/ 0x360,
    /*0x4*/ 0x6D6,
    /*0x6*/ 1,
    /*0x8*/ D_808012C8_chjollyroger,
    /*0xC*/ chjollyroger_actor360_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x520,
    /*0x28*/ chjollyroger_freeExpression,
    /*0x2C*/ NULL,
    /*0x30*/ 0x14,
    /*0x32*/ 0,
    /*0x34*/ chjollyroger_actor360_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8200,
    /*0x3E*/ 0x2502,
    /*0x40*/ chjollyroger_actor360_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_808013A0_chjollyroger = {
    /*0x0*/ 0x2F4,
    /*0x2*/ 0x361,
    /*0x4*/ 0x6D8,
    /*0x6*/ 1,
    /*0x8*/ D_80801318_chjollyroger,
    /*0xC*/ chjollyroger_actor361_update,
    /*0x10*/ chjollyroger_actor361_update,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 1.5f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4,
    /*0x26*/ 0x120,
    /*0x28*/ chjollyroger_freeExpression,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chjollyroger_actor361_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x502,
    /*0x40*/ chjollyroger_actor361_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_808013E8_chjollyroger = {
    /*0x0*/ 0x19C,
    /*0x2*/ 0x36A,
    /*0x4*/ 0x763,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ _chdoor_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0x41,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chjollyroger_actor36A_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x2C00,
    /*0x40*/ chjollyroger_actor36A_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

u16 D_80801430_chjollyroger[6] = { 0x0013, 0x0451, 0x000D, 0x00F3, 0x010C, 0x0000 };
f32 D_8080143C_chjollyroger[3] = { 0.11f, 0.95f, -1.0f };
subaddiedialog_UnkStruct2 D_80801448_chjollyroger = { 195, 0, 500, 85, 0, 14, 6, 60, 0 };
subaddiedialog_UnkStruct2 D_80801458_chjollyroger = { 196, 0, 580, 86, 0, 14, 6, 60, 6 };

s32 D_80801468_chjollyroger[17] = {
    0x0310001D, 0x09DD002B, 0x08000A00, 0x00220200, 0x02800600, 0x08000015, 0x00000026, 0x00190000,
    0x0007002D, 0x00320050, 0x0020DEA7, 0x71C0000A, 0xFFCE0019, 0xFFCE0032, 0x00280032, 0x031A0000,
    0x00000000,
};

ActorData *chjollyroger_actor360_getActorData() {
    return &D_80801358_chjollyroger;
}

ActorData *chjollyroger_actor361_getActorData() {
    return &D_808013A0_chjollyroger;
}

ActorData *chjollyroger_actor36A_getActorData() {
    return &D_808013E8_chjollyroger;
}

void chjollyroger_actor360_update(Actor *actor) {
    SUEXPRESSION_STRUCT_2 *expression = _suexpression_get(actor);
    f32 sp38[3];

    if (!flag_getValue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG) && !_glcutDll_isSpecialCutsceneActive()) {
        inventory_showValue(0x4E);
    }
    _suexpression_update(expression, actor->marker, 0);
    if (actor_getAnimIndex(actor) == 0x155) {
        _suexpression_setPlayerGazeSuppression(expression, 1);
    }
    ml_vec3f_copy(actor->actorDataf, actor->position);
    if (actor->unk7C_12 && _chbadshad_updateSkeletonShadow(actor, 3, 1.5f, actor->actorDataf)) {
        _sudeflect_updateCylinderCollisions(actor->actorDataf, 250.0f, 0.0f, 80.0f, 0xA);
    }
    switch (actor->unk70_10) {
        case 1:
            chjollyroger_updateDialogue(actor, D_80801200_chjollyroger, 7, 2);
            break;
        case 3:
            if (!chjollyroger_updateDialogue(actor, D_80801238_chjollyroger, 7, 5) && actor_isAnimAt(actor, 0.999f)) {
                if (actor->unk64_19) {
                    actor->unk64_19 = FALSE;
                } else if (flag_getValue(FLAG_0C3_FTT_JRL_JOLLY) && rand_percentChance(0.35f)) {
                    func_80102424(actor, 4);
                    actor->unk64_19 = TRUE;
                }
            }
            break;
        case 4:
            if (actor_isAnimStopped(actor)) {
                func_80102424(actor, 3);
            } else {
                chjollyroger_updateDialogue(actor, D_80801238_chjollyroger, 7, 6);
            }
            chjollyroger_updateSound(actor);
            break;
        case 6:
            if (actor_isAnimAt(actor, 0.999f)) {
                func_80102424(actor, 5);
            }
            break;
        case 7:
        case 8:
            actor_getCenterPosition(actor, sp38);
            if (_subaddieitem_updateInteraction(actor, (s32 *)sp38, actor_getAdditionalMem(actor, 0))) {
                _subaddiedialog_show(actor->marker, 0x1004, 0xE, actor->position, 0x55);
                func_80102424(actor, flag_getValue(FLAG_0C0_UNK) ? 5 : 2);
            }
            break;
        case 9:
            chjollyroger_updateSound(actor);
            break;
    }
    if (actor_getAnimIndex(actor) == 0x155) {
        actor->unk94_30 = FALSE;
    } else {
        actor->unk94_30 = TRUE;
    }
}

void chjollyroger_actor360_init(Actor *actor) {
    if (_glcutDll_isSpecialCutsceneActive()) {
        func_80102424(actor, 9);
    } else if (flag_getValue(FLAG_0C0_UNK)) {
        func_80102424(actor, 4);
    }
    _subaddieitem_init((s32)actor_getAdditionalMem(actor, 0), 0x4E4, -1, 3);
    _subaddieitem_setType(actor_getAdditionalMem(actor, 0), 2);
}

s32 chjollyroger_actor360_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    SUEXPRESSION_STRUCT_2 *expression;
    s32 enabled;

    switch (arg1) {
        case 0xB:
            switch (arg2) {
                case 1:
                    character_setControlsLocked(character_getActiveIndex(), 0);
                    if (!flag_getValue(FLAG_0C2_PHYSICAL_JRL_JollysRoomRented) && !flag_getValue(FLAG_041_UNK)) {
                        chjollyroger_setCameraMode(actor, 3, 1);
                        _subaddiedialog_show(actor->marker, 0x1002, 0x4E, actor->position, 0x55);
                        return 4;
                    }
                    chjollyroger_stopCamera(actor);
                    func_80102424(actor, 3);
                    return 4;
                case 3:
                    _subaddiedialog_show(actor->marker, flag_getValue(FLAG_0C0_UNK) ? 0x1043 : 0x1042, 0xE, actor->position, 0x55);
                    break;
            }
            return 3;
        case 0x2E:
            chjollyroger_updateEvent(actor, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
            break;
        case 0x52:
            _gcdialogcamera_setScaledView(D_808012A8_chjollyroger, actor->scale);
            break;
        case 0x57:
            return chjollyroger_updateCameraState(actor, arg2 & 0xFFFF, (u32)(arg2 & 0xFFFF0000) >> 16);
        case 0x95:
            expression = _suexpression_initActorData(actor, 1, 0x55);
            _suexpression_setGazeAngleLimits(expression, 60.0f, 20.0f);
            _suexpression_setGazeRange(expression, 1000);
            break;
        case 0x6E:
            enabled = (arg2 == 0);
            actor->unk64_16 = enabled;
            break;
        default:
            return 0;
    }
    return 1;
}

void chjollyroger_updateSound(Actor *actor) {
    _subaddieaudioquick_playAtAnimTimes(actor, actor->actorDataf, (u32 *)D_80801430_chjollyroger, (u32 *)D_8080143C_chjollyroger);
}

s32 chjollyroger_updateDialogue(Actor *actor, subaddiedialog_UnkStruct1 *arg1, volatile s32 arg2, s32 arg3) {
    s32 ret;

    (&D_80801458_chjollyroger)[-1].unkE = arg3; /* D_80801448, kept on its own base register */
    ret = _subaddiedialog_tryStartDialogSet(actor, actor->position, (s32)&D_80801448_chjollyroger, (s32)arg1, arg2);
    if (ret == 0) {
        return 0;
    }
    if (_subaddiedialog_findDialogOption(actor, ret, (s32)arg1, arg2) != 3) {
        chjollyroger_setCameraMode(actor, 3, 0);
    }
    return 1;
}

void chjollyroger_updateEvent(Actor *actor, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x1002:
            if (arg2 > 0) {
                if (inventory_getValue(0x4E) < 2) {
                    _subaddiedialog_show(actor->marker, 0x1005, 0xE, actor->position, 0x55);
                } else if (character_includedInTransformMask(character_getActiveIndex(), 0x201)) {
                    chjollyroger_switchCameraToFixedPosition(actor, 0xD, 0);
                    _subaddiedialog_show(actor->marker, 0x1041, 0xE, actor->position, 0x55);
                } else {
                    _subaddiedialog_show(actor->marker, 0x1225, 0xE, actor->position, 0x55);
                }
            } else {
                _subaddiedialog_show(actor->marker, 0x1003, 0xE, actor->position, 0x55);
            }
            break;
        case 0x1041:
            _subaddieitem_lockControls((s32)actor_getAdditionalMem(actor, 0));
            func_80102424(actor, flag_getValue(FLAG_0C0_UNK) ? 8 : 7);
            break;
        case 0x1004:
            event_sendToActorsOfType(0x36A, 7, 0);
            chjollyroger_switchCamera(actor, 3, 0x10);
            break;
        default:
            if (flag_getValue(FLAG_0C0_UNK)) {
                switch (_subaddiedialog_findDialogOption(actor, arg1, (s32)D_80801238_chjollyroger, 7)) {
                    case 1:
                        if (!collectable_isSpawned(0x24, 1)) {
                            character_setControlsLocked(character_getActiveIndex(), 1);
                            chjollyroger_switchCamera(actor, 1, 0x20);
                            collectable_spawnItem(0x24, 1, NULL, 1, NULL);
                            return;
                        }
                        /* fallthrough */
                    case 2:
                        if (!flag_getValue(FLAG_0C2_PHYSICAL_JRL_JollysRoomRented) && !flag_getValue(FLAG_041_UNK)) {
                            _subaddiedialog_show(actor->marker, 0x1002, 0x4E, actor->position, 0x55);
                            return;
                        }
                        func_800C01A8(0x64, 0);
                        func_800C0850();
                        break;
                }
                chjollyroger_stopCamera(actor);
                func_80102424(actor, 3);
            } else {
                switch (_subaddiedialog_findDialogOption(actor, arg1, (s32)D_80801200_chjollyroger, 7)) {
                    case 1:
                    case 2:
                        if (!flag_getValue(FLAG_0C2_PHYSICAL_JRL_JollysRoomRented) && !flag_getValue(FLAG_041_UNK)) {
                            _subaddiedialog_show(actor->marker, 0x1002, 0x4E, actor->position, 0x55);
                            return;
                        }
                        func_800C01A8(0x64, 0);
                        func_800C0850();
                        break;
                }
                chjollyroger_stopCamera(actor);
                func_80102424(actor, 1);
            }
            break;
    }
}

void chjollyroger_actor361_update(Actor *actor) {
    f32 sp34[3];

    _sudeflect_updateCylinderCollisions(actor->position, 230.0f, 0.0f, 100.0f, 0xA);
    _suexpression_update(_suexpression_get(actor), actor->marker, 0);
    switch (actor->unk70_10) {
        case 1:
            if (character_includedInTransformMask(character_getActiveIndex(), 0x201) && actor_isWithinHorizontalRangeOfPlayer(actor->position, 0x4B0)) {
                func_80102424(actor, 2);
                chjollyroger_switchCamera(actor, 1, 0x220);
                ml_vec3f_copy(sp34, actor->position);
                ml_translateAngleDist(sp34, actor->rotation[1] + 20.0f, 250.0f);
                activePlayer_resetDrone();
                func_8008F8D8(1);
                activePlayer_setDroneCallback(func_8010D5DC, actor->marker);
                activePlayer_droneToPositionAtSpeed(sp34, 250.0f);
            }
            break;
        case 2:
            if (actor->unk64_20) {
                chjollyroger_startDialogue(actor);
            }
            break;
        case 4:
            actor_playFootstep(actor, 0);
            actor_followPathThenDelete(actor);
            if (actor_isAtPathEnd(actor)) {
                flag_setValueTrue(FLAG_0C0_UNK);
                flag_setValueFalse(FLAG_0C3_FTT_JRL_JOLLY);
                chjollyroger_stopCamera(actor);
            }
            break;
        case 5:
            _subaddiedialog_tryStartDialogSet(actor, actor->position, (s32)&D_80801458_chjollyroger, (s32)D_80801270_chjollyroger, 7);
            break;
    }
}

void chjollyroger_actor361_init(Actor *actor) {
    s32 found = flag_getValue(FLAG_0C0_UNK) || _glcutDll_isSpecialCutsceneActive();

    switch (map_getCurrent()) {
        case 0xED:
            if (!found) {
                actor_mark_delete(actor);
            } else {
                func_80102424(actor, _glcutDll_isSpecialCutsceneActive() ? 7 : 5);
            }
            break;
        case 0xF8:
            if (found) {
                actor_mark_delete(actor);
            }
            break;
    }
}

s32 chjollyroger_actor361_eventHandler(Actor *actor, s32 event, s32 arg2) {
    SUEXPRESSION_STRUCT_2 *expression;

    switch (event) {
        case 0x2E:
            chjollyroger_updateDialogueResult(actor, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
            break;
        case 0x32:
            actor->unk64_20 = TRUE;
            character_setControlStateWithPosition(character_getActiveIndex(), 1, actor->position);
            break;
        case 0x57:
            return chjollyroger_updateCameraState(actor, arg2 & 0xFFFF, (u32)(arg2 & 0xFFFF0000) >> 16);
        case 0x52:
            _gcdialogcamera_setScaledView(D_808012B8_chjollyroger, actor->scale);
            break;
        case 0x95:
            expression = _suexpression_initActorData(actor, 1, 0x56);
            _suexpression_setGazeAngleLimits(expression, 60.0f, 20.0f);
            _suexpression_setGazeRange(expression, 1000);
            break;
        default:
            return 0;
    }
    return 1;
}

void chjollyroger_startDialogue(Actor *actor) {
    _subaddiedialog_show(actor->marker, character_includedInTransformMask(character_getActiveIndex(), 0x200) ? 0x1054 : 0xFFB, 6, actor->position, 0x56);
    func_80102424(actor, 3);
}

void chjollyroger_updateDialogueResult(Actor *actor, s32 arg1, s32 arg2) {
    if (arg1 == 0xFFB || arg1 == 0x1054) {
        func_80102424(actor, 4);
        actor_setPathSpeed(actor, 350.0f);
        func_80105BAC(actor);
        character_setControlState(character_getActiveIndex(), 0);
        chjollyroger_switchCamera(actor, 4, 0x30);
    } else {
        func_80102424(actor, 5);
    }
}

void chjollyroger_freeExpression(Actor *actor) {
    _suexpression_free(actor, 1);
}

s32 chjollyroger_updateCameraState(Actor *actor, s32 arg1, s32 arg2) {
    if (_gcdialogcamera_isDialogStateDifferent(arg1, arg2)) {
        if (actor->actorData[4] != 2) {
            chjollyroger_setCameraMode(actor, 2, 1);
        }
        return 2;
    }
    return 1;
}

void chjollyroger_stopCamera(Actor *actor) {
    if (actor->actorData[4] != 0) {
        _capod_entrypoint_3(0);
        actor->actorData[4] = 0;
    }
}

void chjollyroger_setCameraMode(Actor *actor, s32 arg1, s32 arg2) {
    switch (actor->actorData[4]) {
        case 0:
            _capod_entrypoint_2(actor->marker, 0x10, 0);
            /* fallthrough */
        case 1:
        case 3:
            _capod_entrypoint_8(1);
            actor->actorData[4] = 2;
            _gcdialogcamera_setScaledView((actor->unk6C_9 == 0x360) ? D_808012A8_chjollyroger : D_808012B8_chjollyroger, actor->scale);
            _gcdialogcamera_setFocusPosition(actor->position);
            _gcdialogcamera_setFocusRotation(actor->rotation);
            _gcdialogcamera_updatePlayerCamera();
            /* fallthrough */
        case 2:
            _capod_entrypoint_7(arg1, arg2);
            break;
    }
}

void chjollyroger_switchCamera(Actor *actor, s32 arg1, s32 arg2) {
    switch (actor->actorData[4]) {
        case 0:
            _capod_entrypoint_2(actor->marker, 0x10, arg2);
            /* fallthrough */
        case 2:
        case 3:
            actor->actorData[4] = 1;
            /* fallthrough */
        case 1:
            _capod_entrypoint_6(actor->marker, arg1, arg2);
            break;
    }
}

void chjollyroger_switchCameraToFixedPosition(Actor *actor, s32 arg1, s32 arg2) {
    switch (actor->actorData[4]) {
        case 0:
            _capod_entrypoint_2(actor->marker, 0x10, arg2);
            /* fallthrough */
        case 1:
        case 2:
            actor->actorData[4] = 1;
            /* fallthrough */
        case 3:
            _capod_entrypoint_20(actor->marker, arg1, arg2);
            break;
    }
}

void chjollyroger_actor36A_init(Actor *actor) {
    if (_chdoormake_openAlongYaw(actor, -120.0f, 0x8000, 0xC2)) {
        _chdoormake_setPreset(actor, 1);
        _chdoormake_setMotionSpeed(actor, 3.5f);
    }
    actor_setDrawListBit(actor, 0);
    actor_enableMarkerCollision(actor);
}

s32 chjollyroger_actor36A_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    f32 sp34[3];
    Actor *other;

    switch (arg1) {
        case 0x90:
            chjollyroger_spawnExploder(actor);
            break;
        case 0x40:
            other = _subaddiefind_findActorByPropId(0x360, 0);
            ml_vec3f_copy(sp34, actor->position);
            ml_translateAngleDist(sp34, actor->rotation[1] - 90.0f, 100.0f);
            sp34[1] += 25.0f;
            _chexploder_queueAtPosition(actor, sp34, 0x28);
            _subaddiedialog_show(other->marker, 0x1044, 0x4C, other->position, 0x55);
            func_80102424(other, 2);
            break;
        default:
            return _chdoor_eventHandler(actor, arg1, arg2);
    }
    return 1;
}

void chjollyroger_spawnExploder(Actor *actor) {
    _chexploder_setScaledCollisionRadius(actorList_getFromMarker(event_getPointerArg()), 0x3C);
    flag_setValueTrue(FLAG_041_UNK);
}
