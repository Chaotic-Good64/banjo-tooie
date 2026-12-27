#include "common.h"
#include "gameflags.h"
#include "ca/pod.h"
#include "ch/door.h"
#include "ch/switch.h"
#include "core2/1E691A0.h"
#include "core2/1EA5180.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1EB5980.h"
#include "core2/1EC3810.h"
#include "core2/1EC8070.h"
#include "core2/1EC9740.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC070.h"
#include "core2/1EDED00.h"
#include "core2/1EE4270.h"
#include "core2/1EE5DF0.h"
#include "gc/cubesearch.h"
#include "gc/dialogcamera.h"
#include "gl/cutDll.h"
#include "gs/propctrl.h"
#include "su/baddieDll.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/baddiefind.h"
#include "su/expression.h"
#include "su/subgame.h"

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chprisonbits_state;

typedef struct {
    u8 code[3][5];
} Struct_chprisonbits_codes;

typedef struct {
    u8 code[5];
    u8 unk5;
    u8 unk6;
} Struct_chprisonbits_switch;

typedef struct {
    f32 unk0[3];
    s32 unkC;
    f32 unk10[3];
    s32 unk1C[6];
} Struct_chprisonbits_mem;

s32 _chdoormake_openAlongYaw(Actor *, f32, u32, s32);
void _chdoormake_setMotionSpeed(Actor *, f32);
void _chdoormake_setPreset(Actor *, u32);
void _chdoormake_entrypoint_9(Actor *, s32, s32, s32);
s32 _glsplinefind_findIndexByActorId(s32);
void func_8010C820(Actor *, s32, s32);
s32 actor_trySetStateAtFrame(Actor *, s32, s32, f32, s32);
void actor_turnToPosition(Actor *, f32, s32, f32 *);
s32 actor_turnAndMove(Actor *, f32 *, f32, s32, s32);
void player_turnActorToward(Actor *, s32, s32);

void chprisonbits_positionSwitch(Actor *actor, s32 arg1, s32 arg2);
void chprisonbits_actor121_init(Actor *actor);
void chprisonbits_actor11E_init(Actor *actor);
void chprisonbits_checkCode(Actor *actor);
s32 chprisonbits_showDialog(Actor *actor);
void chprisonbits_playSounds(Actor *actor);
s32 chprisonbits_checkProgress(Actor *arg0);
void chprisonbits_handleDialogResult(Actor *actor, s32 arg1, s32 arg2);
void chprisonbits_chooseRandomHeight(Actor *actor);
int chprisonbits_isPlayerInIntroZone(Actor *arg0);

void chprisonbits_actor11E_init(Actor *arg0);
extern s32 D_8011A270[];
void chprisonbits_actor11F_init(Actor *actor);
s32 chprisonbits_eventHandler(Actor *actor, ActorEventId arg1, s32 arg2);
void chprisonbits_actor120_init(Actor *actor);
void chprisonbits_actor121_init(Actor *arg0);
void chprisonbits_actor117_update(Actor *actor);
void chprisonbits_followPath(Actor *actor);
void chprisonbits_actor117_free(Actor *actor);
void chprisonbits_actor117_init(Actor *actor);
s32 chprisonbits_actor117_eventHandler(Actor *actor, ActorEventId arg1, s32 arg2);

Struct_chprisonbits_state D_80800F20_chprisonbits[11] = {
    { 0.0f, 0, 0 },
    { 0.0f, 0, 0 },
    { 0.4f, 474, 1 },
    { 5.2f, 473, 1 },
    { 2.1f, 475, 1 },
    { 0.3f, 474, 1 },
    { 5.2f, 473, 1 },
    { 0.3f, 474, 1 },
    { 0.3f, 474, 1 },
    { 5.2f, 473, 1 },
    { 5.2f, 473, 1 },
};

ActorData D_80800F78_chprisonbits = {
    /*0x0*/ 0xE,
    /*0x2*/ 0x11E,
    /*0x4*/ 0x647,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ _chdoor_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x800,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chprisonbits_actor11E_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2C02,
    /*0x40*/ _chdoor_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800FC0_chprisonbits = {
    /*0x0*/ 0xF,
    /*0x2*/ 0x11F,
    /*0x4*/ 0x644,
    /*0x6*/ 1,
    /*0x8*/ D_8011A270,
    /*0xC*/ _chswitch_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x808,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0x7,
    /*0x34*/ chprisonbits_actor11F_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2C02,
    /*0x40*/ chprisonbits_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80801008_chprisonbits = {
    /*0x0*/ 0x13,
    /*0x2*/ 0x120,
    /*0x4*/ 0x645,
    /*0x6*/ 1,
    /*0x8*/ D_8011A270,
    /*0xC*/ _chswitch_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x808,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chprisonbits_actor120_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2C02,
    /*0x40*/ chprisonbits_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80801050_chprisonbits = {
    /*0x0*/ 0x15,
    /*0x2*/ 0x121,
    /*0x4*/ 0x646,
    /*0x6*/ 1,
    /*0x8*/ D_8011A270,
    /*0xC*/ _chswitch_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x808,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chprisonbits_actor121_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2C02,
    /*0x40*/ chprisonbits_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

f32 D_80801098_chprisonbits[4] = { 80.0f, 80.0f, 80.0f, 10.0f };

ActorData D_808010A8_chprisonbits = {
    /*0x0*/ 0x36,
    /*0x2*/ 0x117,
    /*0x4*/ 0x66D,
    /*0x6*/ 3,
    /*0x8*/ D_80800F20_chprisonbits,
    /*0xC*/ chprisonbits_actor117_update,
    /*0x10*/ chprisonbits_followPath,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x9C4,
    /*0x1A*/ 0,
    /*0x1C*/ 1.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x121,
    /*0x28*/ chprisonbits_actor117_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0x34,
    /*0x32*/ 0,
    /*0x34*/ chprisonbits_actor117_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x4482,
    /*0x40*/ chprisonbits_actor117_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

Struct_chprisonbits_codes D_808010F0_chprisonbits = { { { 3, 2, 1, 2, 3 }, { 1, 3, 1, 2, 2 }, { 2, 1, 3, 1, 1 } } };
subaddiedialog_UnkStruct0 D_80801100_chprisonbits = { 91, 350, 0xF16, 0xF17, 641, 0x1208, 0, 50, 0, 12, 0, 0, 6 };
u32 D_8080111C_chprisonbits[4] = { 0x00130402, 0x001636B0, 0x000A0119, 0x00000000 };
u32 D_8080112C_chprisonbits[3] = { 0x0013044C, 0x00163A98, 0x00000000 };
u32 D_80801138_chprisonbits[3] = { 0x0013043A, 0x000D01CC, 0x01FD0000 };
f32 D_80801144_chprisonbits[3] = { 0.27f, 0.5f, -1.0f };

ActorData *chprisonbits_actor11E_getActorData() {
    return &D_80800F78_chprisonbits;
}

ActorData *chprisonbits_actor11F_getActorData() {
    return &D_80800FC0_chprisonbits;
}

ActorData *chprisonbits_actor120_getActorData() {
    return &D_80801008_chprisonbits;
}

ActorData *chprisonbits_actor121_getActorData() {
    return &D_80801050_chprisonbits;
}

ActorData *chprisonbits_actor117_getActorData() {
    return &D_808010A8_chprisonbits;
}

void chprisonbits_initSwitch(Actor *actor, s32 arg1) {
    _chswitch_initWithAnimation(actor, arg1);
}

void chprisonbits_positionSwitch(Actor *actor, s32 arg1, s32 arg2) {
    Actor *temp_v0;

    temp_v0 = _subaddiefind_findActorByPropId(0x120, 0);
    actor->position[0] = temp_v0->position[0] + arg2;
    actor->position[2] = temp_v0->position[2];
    chprisonbits_initSwitch(actor, arg1);
}

void chprisonbits_actor11F_init(Actor *actor) {
    Struct_chprisonbits_codes codes = D_808010F0_chprisonbits;
    Struct_chprisonbits_switch *local;
    u8 *row;
    s32 i;

    local = actor_getAdditionalMem(actor, 1);
    local->unk6 = 0;
    local->code[0] = 0;
    if (!flag_getMultipleValue(FLAG_32B_RANDOMISER_MT_PRISON_CODE_1, 2)) {
        flag_setMultipleValue(FLAG_32B_RANDOMISER_MT_PRISON_CODE_1, rand_iBounded(0, 3) + 1, 2);
    }
    row = codes.code[flag_getMultipleValue(FLAG_32B_RANDOMISER_MT_PRISON_CODE_1, 2) - 1];
    for (i = 0; i < 5; i++) {
        local->code[i] = row[i];
    }
    local->unk5 = 0;
    chprisonbits_positionSwitch(actor, 0, -0xAF);
    actor->unk64_19 = flag_getValue(FLAG_0D5_PROGRESS_MT_PRISON_COMPOUND_OPEN);
}

void chprisonbits_actor120_init(Actor *actor) {
    chprisonbits_initSwitch(actor, 1);
}

void chprisonbits_actor121_init(Actor *arg0) {
    chprisonbits_positionSwitch(arg0, 2, 0xAF);
}

void chprisonbits_actor11E_init(Actor *arg0) {
    if (_chdoormake_openAlongYaw(arg0, 90.0f, 0x60, 0xD5)) {
        _chdoormake_setPreset(arg0, 5);
        _chdoormake_setMotionSpeed(arg0, 3.0f);
        _chdoormake_entrypoint_9(arg0, 0, 0, 0x10);
    }
}

s32 chprisonbits_getFlag(s32 arg0) {
    return flag_getValue(arg0);
}

s32 chprisonbits_eventHandler(Actor *actor, ActorEventId arg1, s32 arg2) {
    switch (arg1) {
        case 7:
            event_sendToActorsOfType(0x11F, 0xA, 0);
            break;
        case 0xA:
            chprisonbits_checkCode(actor);
            break;
        case 0x91:
            if (flag_getValue(FLAG_0D5_PROGRESS_MT_PRISON_COMPOUND_OPEN)) {
                return 0;
            }
        default:
            return _chswitch_actor33F_eventHandler(actor, arg1, arg2);
    }
    return 1;
}

void chprisonbits_checkCode(Actor *actor) {
    s32 v;
    Struct_chprisonbits_switch *m = actor_getAdditionalMem(actor, 1);
    if (m->code[m->unk6] == 0) {
        return;
    }
    v = chprisonbits_getFlag(m->code[m->unk6] - 1);
    if (!v) {
        v = chprisonbits_getFlag(m->code[0] - 1);
        if (v) {
            m->unk6 = 0;
        }
    }
    if (v) {
        if (flag_getValue(FLAG_0D5_PROGRESS_MT_PRISON_COMPOUND_OPEN)) {
            m->unk6 = 0;
            return;
        }
        v = (m->unk6 = m->unk6 + 1);
        if (m->code[v] == 0) {
            flag_setValueTrue(FLAG_0D5_PROGRESS_MT_PRISON_COMPOUND_OPEN);
            v = m->unk6;
            event_sendToActorsOfType(0x11E, 7, 0);
        }
        return;
    }
    if ((chprisonbits_getFlag(0) || chprisonbits_getFlag(1)) || chprisonbits_getFlag(2)) {
        m->unk6 = 0;
    }
}

void chprisonbits_actor117_init(Actor *actor) {
    Struct_chprisonbits_mem *mem;

    mem = actor_getAdditionalMem(actor, 0);
    _susubgame_init(actor, mem->unk1C, 1);
    _susubgame_setViewBounds(mem->unk1C, D_80801098_chprisonbits);
    if (_glcutDll_isSpecialCutsceneActive()) {
        func_80102424(actor, 0xA);
        return;
    }
    if (flag_getValue(FLAG_05C_PROGRESS_DilbertaInGGM) && map_getCurrent() == 0xB9) {
        actor_mark_delete(actor);
        return;
    }
    chprisonbits_chooseRandomHeight(actor);
    _nodeprop_getPosition(_nodeprop_findByActorIdAndActorPosition(0x127, actor), mem->unk10);
}

void chprisonbits_actor117_update(Actor *actor) {
    Struct_chprisonbits_mem *mem;
    s32 pad;
    f32 position[3];

    mem = actor_getAdditionalMem(actor, 0);
    func_8010C820(actor, 0x28, 0x1E);
    if (actor_getAdditionalMem(actor, 1) != NULL) {
        _suexpression_update(actor_getAdditionalMem(actor, 1), actor->marker, 0);
    }
    switch (actor->unk70_10) {
        case 3:
            if (chprisonbits_showDialog(actor)) {
                break;
            }
            if (chprisonbits_checkProgress(actor)) {
                break;
            }
            actor_trySetStateAtFrame(actor, 0x1F, 0x11, chprisonbits_isPlayerInIntroZone(actor) ? 1.0f : 0.4f, 2);
            break;
        case 2:
            if (chprisonbits_isPlayerInIntroZone(actor)) {
                actor->actorDataf[3] = 450.0f;
                player_turnActorToward(actor, time_getDelta() * 350.0f, -1);
                actor_updateMovement(actor, 0x300105);
                chprisonbits_showDialog(actor);
                break;
            }
            if (!chprisonbits_showDialog(actor) && !chprisonbits_checkProgress(actor)) {
                actor_trySetStateAtFrame(actor, 0x1F, 7, 0.3f, 3);
            }
            if ((actor_turnAndMove(actor, mem->unk0, 420.0f, time_getDelta() * 350.0f, 0x300105) & 0x24) && actor_isNearIdealYaw(actor, 20.0f)) {
                chprisonbits_chooseRandomHeight(actor);
            }
            if (ml_vec3f_within_horizontal_distance(actor->position, 100.0f, mem->unk0)) {
                chprisonbits_chooseRandomHeight(actor);
            }
            break;
        case 5:
            chprisonbits_checkProgress(actor);
            player_turnActorToward(actor, 5, 6);
            break;
        case 6:
            player_turnActorToward(actor, 6, -1);
            break;
        case 7:
            actor->actorDataf[3] = 350.0f;
            actor_turnToPosition(actor, time_getDelta() * 350.0f, -1, mem->unk10);
            actor_updateMovement(actor, 5);
            if (ml_vec3f_within_horizontal_distance(mem->unk10, 120.0f, actor->position)) {
                _capod_entrypoint_22();
                character_setControlsLocked(character_getActiveIndex(), 0);
                _susubgame_setPlayerViews(actor, mem->unk1C, 3, 1, 0x2000);
                _subaddiedialog_show(actor->marker, 0xF18, 0xE, actor->position, 0x32);
                func_80102424(actor, 4);
            }
            break;
        case 4:
            chprisonbits_playSounds(actor);
            player_turnActorToward(actor, 9, -1);
            break;
        case 8:
            actor_turnToPosition(actor, 8.0f, -1, mem->unk10);
            if (actor_isNearIdealYaw(actor, 60.0f)) {
                position[0] = mem->unk10[0];
                position[1] = actor->position[1];
                position[2] = mem->unk10[2];
                actor->actorDataf[3] = 300.0f;
                actor_turnAndMove(actor, mem->unk10, 300.0f, 6, 0x1005);
                if (ml_vec3f_within_horizontal_distance(actor->position, 100.0f, position)) {
                    actor_startPath(actor, _glsplinefind_findIndexByActorId(0x127), actor->actorDataf[3], 1);
                }
            }
            break;
        case 9:
        case 10:
            break;
    }
}

void chprisonbits_followPath(Actor *actor) {
    Struct_chprisonbits_mem *mem;

    func_80105834(actor);
    if (actor_isAtPathEnd(actor)) {
        mem = actor_getAdditionalMem(actor, 0);
        flag_setValueTrue(FLAG_05C_PROGRESS_DilbertaInGGM);
        _susubgame_stopCameras(actor, mem->unk1C);
        actor_mark_delete(actor);
    }
}

void chprisonbits_actor117_free(Actor *actor) {
    Struct_chprisonbits_mem *mem;

    mem = actor_getAdditionalMem(actor, 0);
    if (actor_getAdditionalMem(actor, 1) != NULL) {
        _suexpression_free(actor, 1);
    }
    _susubgame_stopCameras(actor, mem->unk1C);
}

s32 chprisonbits_actor117_eventHandler(Actor *actor, ActorEventId arg1, s32 arg2) {
    Struct_chprisonbits_mem *mem;
    s32 pad;
    f32 rotation[3];

    mem = actor_getAdditionalMem(actor, 0);
    switch (arg1) {
        case 0x2E:
            chprisonbits_handleDialogResult(actor, ((s16 *) &arg2)[0], ((s16 *) &arg2)[1]);
            break;
        case 0x49:
            if (arg2 == 0xC) {
                _susubgame_switchPlayerToUcam(actor, ((Struct_chprisonbits_mem *) actor_getAdditionalMem(actor, 0))->unk1C, 0x11, 0x2820, 0);
                _subaddiedialog_show(actor->marker, 0xF42, 0x44, actor->position, 0x32);
                func_80102424(actor, 9);
                return 1;
            }
            return 0;
        case 0x29:
            _suexpression_initActorData(actor, 1, 0x32);
            _suexpression_setGazeAngleLimits(actor_getAdditionalMem(actor, 1), 45.0f, 15.0f);
            _suexpression_setGazeJointWeights(actor_getAdditionalMem(actor, 1), 1.0f, 1.0f);
            break;
        case 0x2A:
            _suexpression_free(actor, 1);
            break;
        case 0x57:
            return _susubgame_handleDialogCamera(actor, mem->unk1C, arg2 & 0xFFFF, (arg2 & 0xFFFF0000) >> 16);
        case 0x52:
            ml_vec3f_assign_value(rotation, 0.0f, func_8010CD28(actor), 0.0f);
            _gcdialogcamera_setScaledView(D_80801098_chprisonbits, actor->scale);
            _gcdialogcamera_setFocusRotation(rotation);
            break;
        default:
            return 0;
    }
    return 1;
}

s32 chprisonbits_showDialog(Actor *actor) {
    s32 dialog;

    dialog = _subaddiedialog_tryStartConfiguredDialog(actor, actor->position, &D_80801100_chprisonbits);
    if (dialog && dialog != 0x1208) {
        _susubgame_setPlayerViews(actor, ((Struct_chprisonbits_mem *) actor_getAdditionalMem(actor, 0))->unk1C, 4, 0, 0);
    }
    return dialog;
}

void chprisonbits_playSounds(Actor *actor) {
    _subaddieaudioquick_playAtAnimTimes(actor, actor->position, D_8080111C_chprisonbits, D_80801144_chprisonbits);
    _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_8080112C_chprisonbits, 0.75f);
    _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80801138_chprisonbits, 0.6f);
}

s32 chprisonbits_checkProgress(Actor *arg0) {
    if (flag_getValue(FLAG_514_UNK) != 0) {
        func_80102424(arg0, 7);
        return 1;
    }
    return 0;
}

void chprisonbits_handleDialogResult(Actor *actor, s32 arg1, s32 arg2) {
    Struct_chprisonbits_mem *mem;

    mem = actor_getAdditionalMem(actor, 0);
    switch (arg1) {
        case 0xF18:
            func_80102424(actor, 8);
            _susubgame_switchPlayerToUcam(actor, mem->unk1C, 0xE, 0x2030, 0);
            break;
        case 0xF42:
            _susubgame_stopCameras(actor, mem->unk1C);
            _glcutDll_finishMapTransition();
            break;
        case 0xF4F:
            _susubgame_stopCameras(actor, mem->unk1C);
            func_80102424(actor, 3);
            break;
        default:
            _susubgame_stopCameras(actor, mem->unk1C);
            func_80102424(actor, 3);
            break;
    }
}

void chprisonbits_chooseRandomHeight(Actor *actor) {
    Struct_chprisonbits_mem *mem;

    mem = actor_getAdditionalMem(actor, 0);
    gcbound_getRandomPoint(actor->unk70_25 - 1, mem->unk0);
    mem->unk0[1] = actor->position[1];
}

int chprisonbits_isPlayerInIntroZone(Actor *arg0) {
    return (flag_getValue(FLAG_05B_FTT_MT_DilbertaIntro) == 0) && ((func_80090128() != 0) && (actor_isWithinActiveRegion(arg0) != 0));
}

void chprisonbits_startIntro(s32 arg0, s32 arg1) {
    Actor *actor;

    actor = _subaddiefind_findActorByPropId(0x117, 0);
    if ((actor != NULL) && (flag_getValue(FLAG2_6A4_UNK) == 0)) {
        _susubgame_switchPlayerToUcam(actor, ((Struct_chprisonbits_mem *) actor_getAdditionalMem(actor, 0))->unk1C, 2, 0x430, 0);
        _subaddiedialog_show(actor->marker, 0xF4F, 0x44, actor->position, 0x32);
        func_80102424(actor, 9);
        flag_setValueTrue(FLAG2_6A4_UNK);
    }
}
