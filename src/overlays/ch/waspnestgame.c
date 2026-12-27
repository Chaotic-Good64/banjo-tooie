#include "common.h"
#include "gameflags.h"
#include "core1/1E2B200.h"
#include "core2/1E691A0.h"
#include "core2/1E93440.h"
#include "core2/1E97EF0.h"
#include "core2/1E9A960.h"
#include "core2/1EA78C0.h"
#include "core2/1EA9160.h"
#include "core2/1EAB8B0.h"
#include "core2/1EABAC0.h"
#include "core2/1EAD060.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1EB5980.h"
#include "core2/1EBCFC0.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ECB0F0.h"
#include "core2/1ED4E30.h"
#include "core2/1ED68A0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC070.h"
#include "core2/1EDCA30.h"
#include "core2/1EDFED0.h"
#include "core2/1EE1510.h"
#include "core2/1EE27C0.h"
#include "core2/1EE5DF0.h"
#include "core2/1EE73D0.h"
#include "gc/frontend.h"
#include "su/baddiedialog.h"
#include "su/baddiefade.h"
#include "su/baddiemarker.h"
#include "su/subgame.h"

typedef struct {
    f32 unk0[2][3];
    f32 unk18[2];
    u8 unk20[2];
    s32 unk24[6];
    f32 unk3C[3][3];
} Struct_chwaspnestgame_mem;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chwaspnestgame_arg2;

typedef struct {
    s32 unk0;
} Struct_chwaspnestgame_event;

void _chscorepoints_queueSpawn(s32, s32, f32[3], s32);
s32 _subaddiemarker_findPoints(Actor *, s32, s32, f32 *, s32);
u32 _gcgoto_warpToMap(u32, u32);
s32 _subaddiemulti_getPlayerIndex(s32);
void _susubgame_disableMeter(s32);
s32 func_800D211C(s32);
s32 ml_clipSegmentToCylinder(f32 *, f32 *, f32 *, f32, f32, f32 *, f32 *);
s32 ml_getSlopeTiltAndYaw(f32 *, f32 *, f32 *);

void chwaspnestgame_setState(Actor *actor, s32 arg1);
Actor *chwaspnestgame_spawnWasp(Actor *actor, f32 *arg1, f32 *arg2, s32 arg3);
void chwaspnestgame_spawnStarterWasp(Actor *actor);
void chwaspnestgame_spawnWaspInCylinder(Actor *actor, s32 arg1);
void chwaspnestgame_spawnWaspAtStoredPosition(Actor *actor, s32 arg1);
s32 chwaspnestgame_updateSpawnState(Actor *actor, s32 arg1);
s32 chwaspnestgame_getScoreTarget(Actor *actor, s32 arg1, s32 arg2);
void chwaspnestgame_updateDialogue(Actor *actor, s32 arg1, s32 arg2);
void chwaspnestgame_updateWaspState(Actor *actor, s32 arg1);
s32 chwaspnestgame_moveTowardTarget(Actor *actor, f32 arg1, f32 arg2);
int chwaspnestgame_updateFallPhysics(Actor *actor, f32 arg1, s32 arg2);
void chwaspnestgame_updateRotation(Actor *actor);
void chwaspnestgame_recordSpawnPosition(Actor *actor);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chwaspnestgame_Anim;

void chwaspnestgame_actor1E3_update(Actor *actor);
void chwaspnestgame_actor1E3_free(Actor *actor);
void chwaspnestgame_actor1E3_init(Actor *actor);
s32 chwaspnestgame_actor1E3_eventHandler(Actor *actor, s32 arg1, s32 arg2);
void chwaspnestgame_actor1E4_update(Actor *actor);
void chwaspnestgame_actor1E4_free(Actor *actor);
void chwaspnestgame_actor1E4_init(Actor *actor);
s32 chwaspnestgame_actor1E4_eventHandler(Actor *actor, s32 arg1, Struct_chwaspnestgame_event arg2);

Struct_chwaspnestgame_Anim D_80801F30_chwaspnestgame[8] = {
    { 0.0f, 0, 0 },
    { 0.65f, 0x3CB, 1 },
    { 0.0f, 0, 0 },
    { 0.2f, 0x3CD, 1 },
    { 1.0f, 0x3CE, 2 },
    { 0.0f, 0, 0 },
    { 0.65f, 0x3CB, 1 },
    { 1.0f, 0x3CE, 132 },
};

u16 D_80801F70_chwaspnestgame[4] = { 0x085F, 0x076B, 0x076C, 0x076D };
s16 D_80801F78_chwaspnestgame[4] = { 24, 20, 16, 0 };

ActorData D_80801F80_chwaspnestgame = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x1E3,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chwaspnestgame_actor1E3_update,
    /*0x10*/ func_80102EC0,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0,
    /*0x28*/ chwaspnestgame_actor1E3_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0x60,
    /*0x32*/ 0,
    /*0x34*/ chwaspnestgame_actor1E3_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2402,
    /*0x40*/ chwaspnestgame_actor1E3_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80801FC8_chwaspnestgame = {
    /*0x0*/ 0x1C2,
    /*0x2*/ 0x1E4,
    /*0x4*/ 0x85F,
    /*0x6*/ 1,
    /*0x8*/ D_80801F30_chwaspnestgame,
    /*0xC*/ chwaspnestgame_actor1E4_update,
    /*0x10*/ func_80102EC0,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 1.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x104,
    /*0x28*/ chwaspnestgame_actor1E4_free,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chwaspnestgame_actor1E4_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8020,
    /*0x3E*/ 0,
    /*0x40*/ chwaspnestgame_actor1E4_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s16 D_80802010_chwaspnestgame[10] = {
    0x0206, 0x0013, 0x049B, 0x0001, 0x03E8, 0x1770, 0x0016, 0x2710,
    0x0007, 0x0000,
};

s16 D_80802024_chwaspnestgame[10] = {
    0x0013, 0x060E, 0x0001, 0x03E8, 0x1770, 0x000D, 0x0199, 0x01B3,
    0x0000, 0x0000,
};

s16 D_80802038_chwaspnestgame[6] = { 0x0013, 0x041F, 0x0001, 0x03E8, 0x1770, 0x0000 };

s16 D_80802044_chwaspnestgame[18] = {
    0x0110, 0x001D, 0x0821, 0x002B, 0x0200, 0x0280, 0x0022, 0x0180,
    0x0200, 0x0480, 0x0500, 0x0015, 0x0000, 0x0080, 0x0033, 0x0003,
    0x0000, 0x0000,
};

s16 D_80802068_chwaspnestgame[10] = {
    0x0013, 0x060F, 0x0001, 0x03E8, 0x1770, 0x000D, 0x00D9, 0x00F3,
    0x0000, 0x0000,
};

s16 D_8080207C_chwaspnestgame[9] = {
    0x0013, 0x0610, 0x0001, 0x03E8, 0x1770, 0x000D, 0x00F3, 0x0119,
    0x0000,
};

ActorData *chwaspnestgame_actor1E3_getActorData() {
    return &D_80801F80_chwaspnestgame;
}

ActorData *chwaspnestgame_actor1E4_getActorData() {
    return &D_80801FC8_chwaspnestgame;
}

void chwaspnestgame_setState(Actor *actor, s32 arg1) {
    Struct_chwaspnestgame_mem *mem = actor_getAdditionalMem(actor, 0);
    s32 textId;
    s32 pad;
    s32 musicId;
    s32 result;

    switch (arg1) {
        case 2:
            flag_setValueFalse(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG);
            _susubgame_stopCameras(actor, mem->unk24);
            flag_setValueTrue(FLAG2_6E6_UNK);
            _gcfrontend_markEntryComplete(0x73);
            func_800FDC28(0xC);
            func_80090708(0);
            actor->actorData[7] = 0;
            actor->actorData[3] = 0;
            func_800CE8D8(0, 60.0f, 0x3C);
            func_800CE88C(0, 1);
            func_800D2770(0xF5, 0);
            break;
        case 3:
            result = func_800D2054(0, 0x87, actor->actorData[3]);
            func_80090708(2);
            _susubgame_setPlayerViews(actor, mem->unk24, 5, 1, 0);
            event_sendToActorsOfType(0x1E4, 0x45, 0);
            if (game_isReplayMinigame()) {
                if (result == 1) {
                    textId = 0x144E;
                    musicId = 0x16;
                } else if (result == 0) {
                    textId = 0x144F;
                    musicId = 0x17;
                } else {
                    textId = 0x1450;
                    musicId = 0x17;
                }
            } else if (!collectable_isSpawned(0x18, 4) && (s32)actor->actorData[3] >= 0x28) {
                textId = 0x140A;
                musicId = 0x16;
            } else if (!collectable_isSpawned(0x4B, 1) && (s32)actor->actorData[3] >= 0x32) {
                textId = 0x140C;
                musicId = 0x16;
            } else if (!collectable_isSpawned(0x4B, 1) + !collectable_isSpawned(0x18, 4)) {
                switch (actor->actorData[3]) {
                    default:
                        textId = 0x140E;
                        musicId = 0x17;
                        break;
                    case 0:
                        textId = 0x1410;
                        musicId = 0x17;
                        break;
                    case 1:
                        textId = 0x144C;
                        musicId = 0x17;
                        break;
                }
            } else if (result == 1) {
                textId = 0x140D;
                musicId = 0x16;
            } else {
                textId = (actor->actorData[3] != 0) ? 0x140F : 0x1410;
                musicId = 0x17;
            }
            func_800FDC28(0);
            func_800FC6B0(musicId);
            _subaddiedialog_show(actor->marker, textId, 6, NULL, 0x99);
            break;
        case 5:
            func_80090708(0);
            _susubgame_stopCameras(actor, mem->unk24);
            actor->unk58 = 0.5f;
            break;
    }
    func_80101FDC(actor, arg1);
}

void chwaspnestgame_actor1E3_init(Actor *actor) {
    s32 i;
    Struct_chwaspnestgame_mem *mem;
    s32 pad[3];
    f32 position[3];

    mem = actor_getAdditionalMem(actor, 0);
    _subaddiemarker_getPoints(actor, 0x201, position, 1);
    ml_vec3f_copy(actor->actorDataf, position);
    for (i = 0; i < 2; i++) {
        ml_vec3f_clear(mem->unk0[i]);
        mem->unk18[i] = -1.0f;
    }
    for (i = 0; i < 3; i++) {
        _subaddiemarker_findPoints(actor, 0x1C0, i + 0x33, position, 1);
        ml_vec3f_copy(mem->unk3C[i], position);
    }
    _susubgame_init(actor, mem->unk24, 0);
    _susubgame_disableMeter(0);
}

void chwaspnestgame_actor1E3_free(Actor *actor) {
    Struct_chwaspnestgame_mem *mem = actor_getAdditionalMem(actor, 0);
    s32 i;

    for (i = 0; i < 2; i++) {
        mem->unk20[i] = 0;
    }
    _susubgame_disableMeter(0);
    if (_susubgame_getState(actor, mem->unk24)) {
        _susubgame_stopCameras(actor, mem->unk24);
    }
    func_800FDC28(0xC);
}

void chwaspnestgame_actor1E3_update(Actor *actor) {
    Struct_chwaspnestgame_mem *mem = actor_getAdditionalMem(actor, 0);
    s32 i;

    for (i = 0; i < 2; i++) {
        if (mem->unk18[i] > 0.0f) {
            if (mem->unk20[i] == 0) {
                mem->unk20[i] = sfxsource_playSoundList(0, mem->unk0[i], D_80802010_chwaspnestgame);
            }
            if ((s32)actor->unk70_10 == 2) {
                sfxsource_wanderPitch(mem->unk20[i], 1.0f, 1.1f, 0.05f);
            } else {
                sfxsource_wanderPitch(mem->unk20[i], 0.8f, 0.9f, 0.05f);
            }
            sfxsource_playSoundList(mem->unk20[i], mem->unk0[i], NULL);
            mem->unk18[i] = -1.0f;
        }
    }
    switch ((s32)actor->unk70_10) {
        case 1:
            break;
        case 2:
            func_800D24E8(0xF5, actor->actorData[3], 0);
            if ((s32)actor->actorData[7] < 0xA && rand_percentChance(0.0999908447f)) {
                s32 type = 1;
                f32 chance = rand_f();

                if (chance < 0.1666666f) {
                    type = 3;
                } else if (chance < 0.5f) {
                    type = 2;
                }
                func_80108B04(actor, type);
            }
            if (meter_isEmpty(0)) {
                chwaspnestgame_setState(actor, 3);
            }
            break;
        case 5:
            if ((!collectable_isSpawned(0x4B, 1) || collectable_isCollected(0x4B, 1)) &&
                (!collectable_isSpawned(0x18, 4) || collectable_isCollected(0x18, 4)) &&
                timer_reachedZero_dupe(&actor->unk58)) {
                Struct_chwaspnestgame_mem *mem = actor_getAdditionalMem(actor, 0);

                func_80090708(2);
                _susubgame_setPlayerViews(actor, mem->unk24, 5, 1, 0);
                _subaddiedialog_show(actor->marker, 0xCEB, 0x46, NULL, 0x99);
                func_80101FDC(actor, 3);
            }
            break;
    }
}

s32 chwaspnestgame_actor1E3_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    Struct_chwaspnestgame_mem *mem = actor_getAdditionalMem(actor, 0);
    s32 type;

    switch (arg1) {
        case 0x95:
            if ((collectable_isSpawned(0x4B, 1) && !collectable_isCollected(0x4B, 1)) ||
                (collectable_isSpawned(0x18, 4) && !collectable_isCollected(0x18, 4))) {
                actor->unk58 = 0.5f;
                func_80101FDC(actor, 5);
                break;
            }
            func_80090708(2);
            if (game_isReplayMinigame()) {
                _susubgame_setPlayerViews(actor, mem->unk24, 5, 1, 0);
                _subaddiedialog_show(actor->marker, 0x144D, 6, NULL, 0x99);
            } else if (flag_getValue(FLAG2_6E6_UNK)) {
                _susubgame_setPlayerViews(actor, mem->unk24, 5, 1, 0);
                _subaddiedialog_show(actor->marker, 0x144B - (!collectable_isSpawned(0x4B, 1) + !collectable_isSpawned(0x18, 4)), 6, NULL, 0x99);
            } else {
                _susubgame_switchPlayerToUcam(actor, mem->unk24, 8, 0x20, 0);
                _subaddiedialog_show(actor->marker, 0x1407 - (!collectable_isSpawned(0x4B, 1) + !collectable_isSpawned(0x18, 4)), 6, NULL, 0x99);
                flag_setValueTrue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG);
                func_80108B04(actor, 0);
            }
            chwaspnestgame_setState(actor, 1);
            break;
        case 0x3D:
            if (arg2 > 0) {
                chwaspnestgame_spawnWaspInCylinder(actor, arg2);
            } else if (arg2 < 0) {
                chwaspnestgame_spawnWaspAtStoredPosition(actor, -arg2);
            } else {
                chwaspnestgame_spawnStarterWasp(actor);
            }
            break;
        case 0x2E:
            chwaspnestgame_updateDialogue(actor, ((Struct_chwaspnestgame_arg2 *)&arg2)->unk0, ((Struct_chwaspnestgame_arg2 *)&arg2)->unk2);
            break;
        case 0x30:
            return chwaspnestgame_getScoreTarget(actor, ((Struct_chwaspnestgame_arg2 *)&arg2)->unk0, ((Struct_chwaspnestgame_arg2 *)&arg2)->unk2);
        case 0x2F:
            type = ((Struct_chwaspnestgame_arg2 *)&arg2)->unk2;
            event_sendToActorsOfType(0x1E4, 0x45, 0);
            _susubgame_switchPlayerToUcam(actor, mem->unk24, D_80801F78_chwaspnestgame[type - 1], 0x20, 0);
            func_80108B04(actor, -type);
            break;
        case 0xB:
            return chwaspnestgame_updateSpawnState(actor, arg2);
        case 0x57:
            return _susubgame_handleDialogCamera(actor, mem->unk24, arg2 & 0xFFFF, (arg2 & 0xFFFF0000) >> 0x10);
        case 0x96:
            if (!game_isReplayMinigame()) {
                return 0;
            }
            event_sendToActorsOfType(0x1E4, 0x45, 0);
            _subaddiedialog_show(actor->marker, 0xCEB, 0x46, NULL, 0x99);
            func_80101FDC(actor, 3);
            break;
        default:
            return 0;
    }
    return 1;
}

Actor *chwaspnestgame_spawnWasp(Actor *actor, f32 *arg1, f32 *arg2, s32 arg3) {
    Actor *wasp = func_80108528(0x1E4, arg1, 0, &actor);

    wasp->unk3C = actor->marker;
    ml_vec3f_copy(wasp->actorDataf, arg2);
    wasp->unk6C_0 = arg3;
    func_80103140(wasp, D_80801F70_chwaspnestgame[arg3], 0);
    return wasp;
}

void chwaspnestgame_spawnStarterWasp(Actor *actor) {
    f32 position[3];
    f32 offset[3];
    Actor *wasp;

    activePlayer_getCoords(position);
    ml_vec3f_getVecFromYaw(offset, activePlayer_getYaw(), 300.0f);
    offset[1] = 100.0f;
    ml_vec3f_add(position, offset);
    wasp = chwaspnestgame_spawnWasp(actor, actor->position, actor->position, 0);
    actor->unk3C = wasp->marker;
    wasp->unk74_20 = FALSE;
}

void chwaspnestgame_getRandomVector(f32 *arg0, f32 arg1) {
    arg0[0] = rand_fBounded(-100.0f, 100.0f);
    arg0[1] = rand_fBounded(-100.0f, 100.0f);
    arg0[2] = rand_fBounded(-100.0f, 100.0f);
    ml_vec3f_set_length(arg0, arg1);
}

void chwaspnestgame_spawnWaspInCylinder(Actor *actor, s32 arg1) {
    s32 pad7C;
    f32 sp70[3];
    f32 sp64[3];
    f32 sp58[3];
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    f32 sp28[3];

    chwaspnestgame_getRandomVector(sp40, 500.0f);
    sp40[1] += 1950.0f;
    chwaspnestgame_getRandomVector(sp34, 100.0f);
    ml_vec3f_scaled_sum(sp64, sp40, sp34, 100.0f);
    ml_vec3f_scaled_sum(sp70, sp40, sp34, -100.0f);
    ml_vec3f_assign_value(sp28, 0.0f, -600.0f, 0.0f);
    if (ml_clipSegmentToCylinder(sp70, sp64, sp28, 4000.0f, 5100.0f, sp58, sp4C)) {
        ml_vec3f_subtract(sp58, sp34);
        ml_vec3f_add(sp4C, sp34);
        chwaspnestgame_spawnWasp(actor, sp58, sp4C, arg1);
        actor->actorData[7]++;
    }
}

void chwaspnestgame_spawnWaspAtStoredPosition(Actor *actor, s32 arg1) {
    Struct_chwaspnestgame_mem *mem = actor_getAdditionalMem(actor, 0);
    f32 sp28[3];
    f32 sp1C[3];

    ml_vec3f_copy(sp28, mem->unk3C[arg1 - 1]);
    ml_vec3f_copy(sp1C, sp28);
    chwaspnestgame_spawnWasp(actor, sp28, sp1C, arg1);
}

s32 chwaspnestgame_updateSpawnState(Actor *actor, s32 arg1) {
    Struct_chwaspnestgame_mem *mem = actor_getAdditionalMem(actor, 0);

    switch (arg1) {
        case 0:
            if (!collectable_isSpawned(0x4B, 1) && (s32)actor->actorData[3] >= 0x32) {
                _susubgame_setPlayerViews(actor, mem->unk24, 5, 1, 0);
                _subaddiedialog_show(actor->marker, 0x140B, 4, NULL, 0x99);
                return 4;
            }
            chwaspnestgame_setState(actor, 5);
            return 4;
        case 4:
            chwaspnestgame_setState(actor, 5);
            return 4;
        default:
            return 3;
    }
}

s32 chwaspnestgame_getScoreTarget(Actor *actor, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x1405:
        case 0x1449:
            return (arg2 != 0) ? 0x32 : 0x28;
        case 0x1406:
        case 0x144A:
            return 0x32;
        case 0x1409:
            return 0x3C;
        case 0x140E:
        case 0x144C:
            return actor->actorData[3];
        case 0x140F:
        case 0x1450:
            if (arg2 == 0) {
                return actor->actorData[3];
            }
            break;
    }
    return func_800D211C(0x87);
}

void chwaspnestgame_updateDialogue(Actor *actor, s32 arg1, s32 arg2) {
    Struct_chwaspnestgame_mem *mem = actor_getAdditionalMem(actor, 0);
    s32 nextText;
    s32 priority;
    s32 map;
    s32 exit;

    priority = 4;
    nextText = 0;

    switch (arg1) {
        case 0x1405:
        case 0x1406:
        case 0x1407:
            _susubgame_setPlayerViews(actor, mem->unk24, 5, 1, 0);
            nextText = 0x1408;
            priority = 0x46;
            break;
        case 0x1408:
            if (arg2 == 1) {
                nextText = 0x1409;
                _susubgame_switchPlayerToUcam(actor, mem->unk24, 0xC, 0x20, 0);
            } else {
                nextText = 0xCEC;
                event_sendToActorsOfType(0x1E4, 0x45, 0);
            }
            break;
        case 0x1409:
            event_sendToActorsOfType(0x1E4, 0x45, 0);
            _susubgame_setPlayerViews(actor, mem->unk24, 5, 1, 0);
            /* fallthrough */
        case 0x1449:
        case 0x144A:
        case 0x144B:
        case 0x144D:
            nextText = 0xCEC;
            break;
        case 0xCEC:
            chwaspnestgame_setState(actor, 2);
            break;
        case 0xCEB:
            if (game_isReplayMinigame()) {
                if (arg2 == 1) {
                    _gcfrontend_resetAction();
                } else {
                    _gcfrontend_resetCurrentAction();
                }
            } else {
                if (arg2 == 1) {
                    map = 0x139;
                    exit = 1;
                } else {
                    map = 0x136;
                    exit = 0x13;
                }
                func_80090708(0);
                chwaspnestgame_setState(actor, 4);
                _gcgoto_warpToMap(map, exit);
            }
            break;
        case 0x140A:
            collectable_spawnItem(0x18, 4, actor->actorDataf, 1, 0);
            _susubgame_switchPlayerToUcam(actor, mem->unk24, 0, 0x20, 0);
            break;
        case 0x140B:
        case 0x140C:
            collectable_spawnItem(0x4B, 1, NULL, 1, 0);
            _susubgame_switchPlayerToUcam(actor, mem->unk24, 4, 0x20, 0);
            break;
        case 0x140D:
        case 0x140E:
        case 0x140F:
        case 0x1410:
        case 0x144C:
        case 0x144E:
        case 0x144F:
        case 0x1450:
            nextText = 0xCEB;
            priority = 0x46;
            break;
    }
    if (nextText) {
        _subaddiedialog_show(actor->marker, nextText, priority, NULL, 0x99);
    }
}

void chwaspnestgame_addScore(ActorMarker *marker, s32 arg1) {
    Actor *actor = actorList_getFromMarker(marker);

    actor->actorData[3] += arg1;
    actor->actorData[7]--;
}

void chwaspnestgame_removeWasp(ActorMarker *marker) {
    actorList_getFromMarker(marker)->actorData[7]--;
}

void func_808012C8_chwaspnestgame(Actor *actor) {
}

void chwaspnestgame_turnToPlayer(Actor *actor) {
    f32 position[3];

    func_8010D600(position);
    actor->unk54 = func_80102D78(actor, position);
    func_80102BF8(actor, 0.1f, 4.0f, 180.0f);
    func_808012C8_chwaspnestgame(actor);
}

void chwaspnestgame_setVectorLength(f32 *arg0, f32 arg1, f32 arg2) {
    if (arg1 != 0.0f) {
        ml_vec3f_apply_scale(arg0, arg2 / arg1);
    }
}

void chwaspnestgame_updateWaspState(Actor *actor, s32 arg1) {
    f32 position[3];

    if (actor->unk70_10 == 2 && arg1 != 5) {
        actor_stopAnimation(0xA);
    }
    switch (arg1) {
        case 2:
            actor_startAnimation(0xA);
            break;
        case 1:
            activePlayer_getCoords(position);
            actor->actorDataf[4] = position[2] - actor->position[2];
            actor->actorDataf[5] = 0;
            actor->actorDataf[6] = position[0] - actor->position[0];
            ml_vec3f_normalizeMagnitude(&actor->actorDataf[4]);
            actor->actorDataf[3] = 0.0f;
            actor->actorDataf[7] = 0.0f;
            actor->actorDataf[5] = 1.0f;
            ml_vec3f_copy(actor->actorDataf, actor->position);
            break;
        case 5:
            actor_disableCollision(actor);
            break;
        case 3:
            func_800C4AF0(actor->position, D_80802024_chwaspnestgame);
            actor_disableCollision(actor);
            break;
        case 4:
            func_800C4AF0(actor->position, D_80802038_chwaspnestgame);
            actor->rotation[0] = 0.0f;
            break;
        case 6:
            ml_vec3f_clear(&actor->actorDataf[4]);
            break;
        case 7:
            _subaddiefade_startFadeOut(actor);
            break;
    }
    func_80102424(actor, arg1);
}

void chwaspnestgame_updatePhysics(Actor *actor, f32 *arg1) {
    f32 dt = time_getDelta();

    actor->position[0] += actor->actorDataf[4] * dt + arg1[0] * dt * dt;
    actor->position[1] += actor->actorDataf[5] * dt + arg1[1] * dt * dt;
    actor->position[2] += actor->actorDataf[6] * dt + arg1[2] * dt * dt;
    actor->actorDataf[4] += arg1[0] * dt;
    actor->actorDataf[5] += arg1[1] * dt;
    actor->actorDataf[6] += arg1[2] * dt;
}

s32 chwaspnestgame_moveTowardTarget(Actor *actor, f32 arg1, f32 arg2) {
    f32 distance;
    s32 emitter;
    f32 sp64[3];
    f32 sp58[3];
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    f32 speed;

    ml_getdiff_vec3f(sp64, actor->actorDataf, actor->position);
    distance = ml_vec3f_magnitude(sp64);
    if (distance < arg1 + arg1) {
        chwaspnestgame_setVectorLength(sp64, distance, 8.0f * arg2);
    } else {
        chwaspnestgame_setVectorLength(sp64, distance, arg2 + arg2);
    }
    ml_vec3f_copy(sp58, actor->position);
    chwaspnestgame_updatePhysics(actor, sp64);
    speed = ml_vec3f_magnitude(&actor->actorDataf[4]);
    if (arg2 < speed) {
        chwaspnestgame_setVectorLength(&actor->actorDataf[4], speed, arg2);
    }
    ml_vec3f_copy(sp4C, actor->position);
    if (actor->unk74_30) {
        ml_vec3f_copy(sp4C, actor->position);
    } else {
        ml_vec3f_copy(sp4C, sp58);
        ml_vec3f_copy(sp58, actor->position);
    }
    if (mapModel_checkFloorCollision(sp58, sp4C, sp40, 0x20020)) {
        actor->unk74_30 = (s32)actor->unk74_30 ^ 1;
        ml_getSlopeTiltAndYaw(sp40, &sp34[0], &sp34[1]);
        sp34[2] = 0.0f;
        emitter = func_800BABB8(0, sp4C, NULL, 1.0f, D_80802044_chwaspnestgame);
        particleEmitter_setRotation(emitter, sp34[0], sp34[1], sp34[2]);
        particleEmitter_emitN(emitter, 1);
        func_800C4AF0(actor->position, D_80802068_chwaspnestgame);
    }
    return distance < 0.5f * arg1;
}

int chwaspnestgame_updateFallPhysics(Actor *actor, f32 arg1, s32 arg2) {
    f32 sp3C[3];
    f32 sp30[3];
    f32 sp24[3];

    ml_vec3f_assign_value(sp3C, 0.0f, -arg1, 0.0f);
    ml_vec3f_copy(sp30, actor->position);
    chwaspnestgame_updatePhysics(actor, sp3C);
    return arg2 ? (mapModel_checkFloorCollision(sp30, actor->position, sp24, 0x20020) ? TRUE : FALSE) : FALSE;
}

void chwaspnestgame_updateFlight(Actor *actor, f32 arg1, f32 arg2, f32 arg3) {
    f32 dt;

    dt = time_getDelta();
    actor->actorDataf[7] += arg2 * dt;
    actor->actorDataf[3] += arg3 * dt;
    actor->position[0] = actor->actorDataf[0] + (actor->actorDataf[4] * arg1) * func_800138D0(actor->actorDataf[7]);
    actor->position[2] = actor->actorDataf[2] + (actor->actorDataf[6] * arg1) * func_800138D0(actor->actorDataf[7]);
    actor->position[1] = actor->actorDataf[1] + (actor->actorDataf[5] * arg1) * func_80013970(actor->actorDataf[3]);
}

void chwaspnestgame_actor1E4_init(Actor *actor) {
    if (ml_vec3f_distance_sq(actor->actorDataf, actor->position) > 1.0f) {
        chwaspnestgame_updateWaspState(actor, 2);
    } else {
        chwaspnestgame_updateWaspState(actor, 1);
    }
    if (flag_getValue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG)) {
        actor_disableCollision(actor);
    }
}

void chwaspnestgame_actor1E4_free(Actor *actor) {
    if (actor->unk70_10 == 2 || actor->unk70_10 == 5) {
        actor_stopAnimation(0xA);
    }
}

void chwaspnestgame_actor1E4_update(Actor *actor) {
    switch (actor->unk70_10) {
        case 1:
            chwaspnestgame_recordSpawnPosition(actor);
            chwaspnestgame_turnToPlayer(actor);
            chwaspnestgame_updateFlight(actor, 50.0f, 240.0f, 190.0f);
            break;
        case 2:
            chwaspnestgame_recordSpawnPosition(actor);
            chwaspnestgame_updateRotation(actor);
            if (chwaspnestgame_moveTowardTarget(actor, 100.0f, 500.0f)) {
                if (!flag_getValue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG)) {
                    chwaspnestgame_removeWasp(actor->unk3C);
                    actorMarker_mark_delete(actor->marker);
                } else {
                    chwaspnestgame_updateWaspState(actor, 1);
                }
            }
            break;
        case 5:
            chwaspnestgame_recordSpawnPosition(actor);
            chwaspnestgame_updateRotation(actor);
            if (chwaspnestgame_moveTowardTarget(actor, 200.0f, 2000.0f)) {
                actorMarker_mark_delete(actor->marker);
            }
            break;
        case 3:
            func_808012C8_chwaspnestgame(actor);
            if (chwaspnestgame_updateFallPhysics(actor, 1000.0f, 1)) {
                chwaspnestgame_updateWaspState(actor, 4);
            }
            break;
        case 4:
            if (actor_isAnimStopped(actor)) {
                chwaspnestgame_updateWaspState(actor, 7);
            }
            break;
        case 6:
            chwaspnestgame_recordSpawnPosition(actor);
            if (chwaspnestgame_updateFallPhysics(actor, 500.0f, 1)) {
                chwaspnestgame_updateWaspState(actor, 7);
            }
            break;
    }
}

s32 chwaspnestgame_actor1E4_eventHandler(Actor *actor, s32 arg1, Struct_chwaspnestgame_event arg2) {
    s32 sp24;
    s32 sp20;

    switch (arg1) {
        case 0x3E:
            func_800C4AF0(actor->position, D_8080207C_chwaspnestgame);
            break;
        case 0x40:
            sp24 = _subaddiemulti_getPlayerIndex(arg2.unk0);
            sp20 = actor->unk6C_0;
            _chscorepoints_queueSpawn(sp20, sp24, actor->position, 1);
            chwaspnestgame_addScore(actor->unk3C, sp20);
            chwaspnestgame_updateWaspState(actor, 3);
            break;
        case 0x45:
            if (actor->unk70_10 == 2) {
                chwaspnestgame_updateWaspState(actor, 5);
            } else if (actor->unk70_10 == 1) {
                chwaspnestgame_updateWaspState(actor, 6);
            }
            break;
        case 0x1F:
            if ((actor->unk70_10 == 2) || (actor->unk70_10 == 5)) {
                actor_updateAnimation(actor, 0xA, arg2.unk0);
            } else {
                actor_preDraw(actor);
            }
            break;
        default:
            return 0;
    }
    return 1;
}

void chwaspnestgame_updateRotation(Actor *actor) {
    f32 result[2];

    ml_getPitchYawFromVector(&actor->actorDataf[4], result);
    actor->rotation[0] = -result[0];
    actor->rotation[1] = result[1];
}

void chwaspnestgame_recordSpawnPosition(Actor *actor) {
    s32 i;
    Struct_chwaspnestgame_mem *mem;
    s32 j;
    f32 sp50[3];
    f32 distance;

    mem = actor_getAdditionalMem(actorList_getFromMarker(actor->unk3C), 0);
    camera_getCoords(sp50);
    distance = ml_vec3f_distance(actor->position, sp50);
    for (i = 0; i < 2; i++) {
        if (mem->unk18[i] < 0.0f || distance < mem->unk18[i]) {
            break;
        }
    }
    if (i < 2) {
        for (j = 1; j > i; j--) {
            ml_vec3f_copy(mem->unk0[j], mem->unk0[j - 1]);
            mem->unk18[j] = mem->unk18[j - 1];
        }
        ml_vec3f_copy(mem->unk0[i], actor->position);
        mem->unk18[i] = distance;
    }
}
