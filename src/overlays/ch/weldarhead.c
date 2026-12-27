#include "common.h"
#include "gameflags.h"
#include "ch/appearfx.h"
#include "gc/dialogcamera.h"
#include "su/baddiedialog.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EE1510.h"

typedef struct {
    /* 0x00 */ f32 position[3];
    /* 0x0C */ u8 padC[4];
    /* 0x10 */ f32 yaw;
    /* 0x14 */ f32 scale;
    /* 0x18 */ s32 unk18;
} Struct_chweldarhead;

void _subaddiemarker_findPoints(Actor *, s32, s32, f32 *, s32);
void _sudeflect_updateSphereCollisions(f32 *, f32, f32, s32);
s32 _susubgame_handleDialogCamera(Actor *, void *, s32, u32);
void _susubgame_stopCameras(Actor *, void *);
void _susubgame_switchPlayerToUcam(Actor *, void *, s32, s32, s32);
void character_droneToPositionAtSpeed(s32, f32 *, f32);
void func_80108B04(Actor *, u32);
s32 func_8010D5DC();
s32 rand_iBounded(s32, s32);
void chweldarhead_handleDialogResult(Actor *arg0, s32 arg1, s32 arg2);

void chweldarhead_update(Actor *actor);
void chweldarhead_init(Actor *arg0);
s32 chweldarhead_eventHandler(Actor *actor, s32 arg1, s32 arg2);

f32 D_808004E0_chweldarhead[4] = { 146.0f, 146.0f, 146.0f, 73.0f };

ActorData D_808004F0_chweldarhead = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x146,
    /*0x4*/ 0x870,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chweldarhead_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x3E8,
    /*0x1A*/ 0,
    /*0x1C*/ 2.4f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x500,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0x30,
    /*0x32*/ 0,
    /*0x34*/ chweldarhead_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x402,
    /*0x40*/ chweldarhead_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

subaddiedialog_UnkStruct0 D_80800538_chweldarhead = { 0, 400, 0, 0, 513, 0x120F, 0, 181, 0, 12, 0, 0, 2 };

ActorData* chweldarhead_getActorData()
{
    return &D_808004F0_chweldarhead;
}

void chweldarhead_init(Actor *arg0) {
    Struct_chweldarhead *sp64;
    f32 sp4C[6];
    f32 sp34[6];
    s32 sp30;

    sp64 = actor_getAdditionalMem(arg0, 0);
    _susubgame_init(arg0, &sp64->unk18, 0);
    _susubgame_setViewBounds(&sp64->unk18, &D_808004E0_chweldarhead);
    if (!flag_getValue(FLAG_18C_UNK)) {
        actor_mark_delete(arg0);
        return;
    }
    _subaddiemarker_findPoints(arg0, 0x320, 0x32, sp64->position, 1);
    if (flag_getAndSetValue(FLAG3_9C9_UNK, 0)) {
        sp30 = character_getActiveIndex();
        _subaddiemarker_findPoints(arg0, 0x320, 0x33, sp4C, 1);
        _subaddiemarker_findPoints(arg0, 0x320, 0x34, sp34, 1);
        character_warpToPosition(sp30, sp4C);
        character_resetDrone(sp30);
        character_setDroneCallback(sp30, func_8010D5DC, arg0->marker);
        character_droneToPositionAtSpeed(sp30, sp34, 250.0f);
        _susubgame_switchPlayerToUcam(arg0, &sp64->unk18, 0x44, 0x2030, 0);
        func_80102424(arg0, 2);
    } else {
        arg0->unk64_20 = FALSE;
        func_80108B04(arg0, 0);
    }
}

void chweldarhead_update(Actor *actor) {
    subaddiedialog_UnkStruct0 *dialog = &D_80800538_chweldarhead;

    if (actor->unk70_10 == 1) {
        dialog->unk6 = rand_iBounded(0, 4) + 0x1361;
        _subaddiedialog_tryStartConfiguredDialog(actor, (s32)actor->position, (s32 *)&D_80800538_chweldarhead);
    }
    _sudeflect_updateSphereCollisions(actor->position, 20.0f, 120.0f, 10);
}

s32 chweldarhead_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    Struct_chweldarhead *mem;
    Actor *spawned;

    mem = actor_getAdditionalMem(actor, 0);
    switch (arg1) {
        case 0x2E:
            chweldarhead_handleDialogResult(actor, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
            return 1;
        case 0x57:
            return _susubgame_handleDialogCamera(actor, &mem->unk18, arg2 & 0xFFFF, (arg2 & 0xFFFF0000) >> 16);
        case 0x52:
            _gcdialogcamera_setScaledView(D_808004E0_chweldarhead, actor->scale);
            return 1;
        case 0x32:
            _subaddiedialog_show(actor->marker, 0x1360, 0xE, actor->position, 0xB5);
            return 1;
        case 0xB:
            if (arg2 == 0x48) {
                _subaddiedialog_show(actor->marker, 0x1384, 0xE, actor->position, 0xB5);
                return 4;
            }
            return 3;
        case 0x3D:
            spawned = func_80108528(0x210, mem->position, mem->yaw, &actor);
            actor_setScale(spawned, mem->scale);
            if (actor->unk64_20) {
                _chappearfx_queueSpawn(spawned, 0x22, 1, 1.0f);
            }
            break;
        default:
            return 0;
    }
    return 1;
}

void chweldarhead_handleDialogResult(Actor *arg0, s32 arg1, s32 arg2) {
    Struct_chweldarhead *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {                                 /* irregular */
    case 0x1360:
        _susubgame_switchPlayerToUcam(arg0, &mem->unk18, 0x48, 0x30, 0);
        func_80108B04(arg0, 0);
        arg0->unk64_20 = 1;
        return;
    case 0x1384:
        _susubgame_stopCameras(arg0, &mem->unk18);
        /* fallthrough */
    default:
        func_80102424(arg0, 1);
        return;
    }
}
