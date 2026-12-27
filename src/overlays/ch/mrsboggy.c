#include "ch/mrsboggy.h"
#include "gameflags.h"

typedef struct {
    ActorMarker *unk0;
    u8 pad4[0x24];
    s32 unk28;
    u8 pad2C[0xC];
    f32 unk38;
    u8 pad3C[8];
    f32 unk44[3];
} Struct_ch_mrsboggy_arg0;

typedef struct {
    u8 pad0[0x28];
    s32 unk28;
} Struct_func_80800790_chmrsboggy;

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chmrsboggy_Anim;

typedef struct {
    s16 textId;
    s16 choice;
} Struct_chmrsboggy_2B0_message;

typedef struct {
    ActorMarker *unk0;
    u8 pad4[0x24];
    s32 unk28;
} Struct_chmrsboggy_878;

void *_suexpression_get();
void _sudeflect_updateCylinderCollisions(f32 *, f32, f32, f32, s32);
void _suexpression_update(void *, ActorMarker *, u32);
s32 _subaddiedialog_tryStartDialogSet(Actor *, f32 *, s32 *, s32 *, s32);
s32 _subaddiedialog_findDialogOption(Actor *, s32, s32, s32);
s32 actor_isAnimStopped(Actor *);
void func_80102424(Actor *, s32);
u32 character_getActiveIndex(void);
void character_setControlState(s32, s32);
s32 flag_countSet(GameFlag, s32);
s32 _subaddiedialog_show(ActorMarker *, u32, u32, f32 *, u32);
Actor *_subaddiefind_findActorByPropId(s32, s32);
void func_80105834(Actor *);
s32 actor_playFootstep(Actor*, s32);
s32 actor_isAtPathEnd(Actor *);
void actor_mark_delete(Actor *);
void func_80102FE8(Actor *this, s32 arg1);
void _subaddieDll_entrypoint_4(Actor *, u32);
void collectable_spawnItem(u32, s32, f32 *, u32, ActorMarker *);
void flag_setValueTrue(s32);
void flag_setValueFalse(s32);
void func_80102EC0(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
void _gcdialogcamera_setScaledView(f32 *, f32);
void _capod_entrypoint_7(s32, s32);
void _capod_entrypoint_8(s32);
void _gcdialogcamera_setFocusPosition(f32 *);
void _gcdialogcamera_setFocusRotation(f32 *);
void _gcdialogcamera_updatePlayerCamera(void);
void _capod_entrypoint_3(s32, void *);

void chmrsboggy_init(s32 arg0);
void chmrsboggy_updateState(Actor *actor);
void chmrsboggy_free(Actor* arg0);
s32 chmrsboggy_eventHandler(Actor *actor, s32 arg1, s32 arg2);
void chmrsboggy_initExpression(s32 arg0);
void chmrsboggy_freeExpression(Actor* arg0);
void chmrsboggy_updateDialogue(Actor *actor);
void func_808005D8_chmrsboggy(Actor *actor, s32 arg1, s32 arg2);
s32 chmrsboggy_getRemainingCount(s32 arg0, s32 arg1, s32 arg2);
s32 chmrsboggy_updateDialogCameraMode(Struct_ch_mrsboggy_arg0 *arg0, s32 arg1, s32 arg2);
void chmrsboggy_stopCamera(Struct_func_80800790_chmrsboggy *this);
void chmrsboggy_setCameraMode(Struct_ch_mrsboggy_arg0 *arg0, s32 arg1, s32 arg2);
void chmrsboggy_switchCamera(void *arg0, s32 arg1, s32 arg2, ActorMarker *arg3);
void chmrsboggy_startFixedCamera(s32 *arg0, s32 arg1, s32 arg2);
s32 chmrsboggy_getReturnedCount(void);

s32 D_80800A20_chmrsboggy[14] = {
    0x00000001, 0x109A0100, 0x00000001, 0xFFFF0200, 0x00000200, 0x110C0100, 0x00000200, 0xFFFF0200,
    0x00000400, 0x110D0100, 0x00000400, 0xFFFF0200, 0xFFFEDFFF, 0x120B0300,
};

s32 D_80800A58_chmrsboggy[10] = {
    0x00000201, 0x109E0100, 0x00000201, 0x109E0200, 0x00000400, 0x110E0100, 0x00000400, 0x110E0200,
    0xFFFEDFFF, 0x120B0300,
};

f32 D_80800A80_chmrsboggy[4] = { 215.0f, 215.0f, 215.0f, 107.5f };

Struct_chmrsboggy_Anim D_80800A90_chmrsboggy[9] = {
    { 0.0f, 0, 0 },
    { 10.0f, 0xFF, 1 },
    { 10.0f, 0xFF, 1 },
    { 1.3f, 0x102, 2 },
    { 1.3f, 0x103, 1 },
    { 5.0f, 0x101, 2 },
    { 2.1f, 0x3EE, 1 },
    { 2.1f, 0x3EE, 1 },
    { 0.8f, 0x104, 1 },
};

ActorData D_80800AD8_chmrsboggy = {
    /*0x0*/ 0x191,
    /*0x2*/ 0x13F,
    /*0x4*/ 0x6B7,
    /*0x6*/ 1,
    /*0x8*/ D_80800A90_chmrsboggy,
    /*0xC*/ func_80102EC0,
    /*0x10*/ chmrsboggy_updateState,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x5DC,
    /*0x1A*/ 0,
    /*0x1C*/ 1.75f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4004,
    /*0x26*/ 0x121,
    /*0x28*/ chmrsboggy_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chmrsboggy_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8410,
    /*0x3E*/ 0x7416,
    /*0x40*/ chmrsboggy_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80800B20_chmrsboggy[4] = { 0x008B0000, 0x012C003E, 0x0000000E, 0x063C0700 };
s32 D_80800B30_chmrsboggy[4] = { 0x008B0000, 0x012C003E, 0x0000000E, 0x063C0200 };

ActorData* chmrsboggy_getActorData()
{
    return &D_80800AD8_chmrsboggy;
}

void chmrsboggy_init(s32 arg0) {
    if (flag_countSet(FLAG_08C_PROGRESS_WW_MOGGY_RETURNED, 3) == 3) {
        if (flag_getValue(FLAG_1CD_UNK) != 0) {
            actor_mark_delete(arg0);
            return;
        }
        flag_setValueFalse(FLAG_08B_FTT_WW_MRS_BOGGY);
        func_80102424(arg0, 6);
        goto block_4;
    }
block_4:
    actor_setPathSpeed(arg0, 0x43AF0000);
    func_80105BAC(arg0);
}

void chmrsboggy_updateState(Actor *actor) {
    s32 result;
    f32 *position = actor->position;

    _sudeflect_updateCylinderCollisions(position, 200.0f, 0.0f, 100.0f, 0xA);
    if (_suexpression_get(actor)) {
        _suexpression_update(_suexpression_get(actor), actor->marker, 0);
    }
    switch (actor->unk70_10) {
        case 1:
            chmrsboggy_updateDialogue(actor);
            break;
        case 6:
            result = _subaddiedialog_tryStartDialogSet(actor, position, D_80800B20_chmrsboggy, D_80800A58_chmrsboggy, 5);
            if (result) {
                if (_subaddiedialog_findDialogOption(actor, result, D_80800A58_chmrsboggy, 5) != 3) {
                    chmrsboggy_setCameraMode(actor, 3, 0);
                }
            }
            break;
        case 3:
            if (actor_isAnimStopped(actor)) {
                func_80102424(actor, 4);
            }
            break;
        case 5:
            if (actor_isAnimStopped(actor)) {
                character_setControlState(character_getActiveIndex(), 0);
                if (flag_countSet(FLAG_08C_PROGRESS_WW_MOGGY_RETURNED, 3) == 3) {
                    chmrsboggy_startFixedCamera(actor, 0x4B, 0x10);
                    _subaddiedialog_show(actor->marker, 0x109E, 0x4E, position, 0x3E);
                    func_80102424(actor, 7);
                } else {
                    chmrsboggy_switchCamera(actor, 0xE, 0x31, _subaddiefind_findActorByPropId(0x142, 0)->marker);
                    func_80102424(actor, 1);
                }
            }
            break;
        case 8:
            func_80105834(actor);
            actor_playFootstep(actor, 0);
            if (actor_isAtPathEnd(actor)) {
                chmrsboggy_stopCamera(actor);
                actor_mark_delete(actor);
            }
            break;
    }
}

void chmrsboggy_free(Actor* arg0)
{
    chmrsboggy_freeExpression(arg0);
}

s32 chmrsboggy_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    Struct_chmrsboggy_2B0_message *message;

    switch (arg1) {
        case 0x2E:
            message = (Struct_chmrsboggy_2B0_message *) &arg2;
            func_808005D8_chmrsboggy(actor, message->textId, message->choice);
            break;
        case 0x30:
            message = (Struct_chmrsboggy_2B0_message *) &arg2;
            return chmrsboggy_getRemainingCount(actor, message->textId, message->choice);
        case 0x31:
            if (actor->unk70_10 == 2) {
                return 0;
            }
            flag_setValueTrue(FLAG_08B_FTT_WW_MRS_BOGGY);
            func_80102424(actor, 3);
            chmrsboggy_setCameraMode(actor, 3, 1);
            _subaddiedialog_show(actor->marker, 0x109D, 6, actor->position, 0x3E);
            character_setControlState(character_getActiveIndex(), 2);
            break;
        case 0x29:
            chmrsboggy_initExpression(actor);
            break;
        case 0x2A:
            chmrsboggy_freeExpression(actor);
            break;
        case 0x52:
            _gcdialogcamera_setScaledView(D_80800A80_chmrsboggy, actor->scale);
            break;
        case 0x57:
            return chmrsboggy_updateDialogCameraMode(actor, arg2 & 0xFFFF, (arg2 & 0xFFFF0000) >> 16);
        case 0x4F:
            chmrsboggy_stopCamera(actor);
            break;
        case 0xB8:
            return chmrsboggy_getReturnedCount() ? 0x109C : 0x109B;
        case 0x95:
            actor->actorData[5] = _glsplinefind_getIndexFromActorId(0x357, actor->actorDataf);
            break;
        case 0x23:
            if (flag_countSet(FLAG_08C_PROGRESS_WW_MOGGY_RETURNED, 3) == 3) {
                flag_setValueFalse(FLAG_08B_FTT_WW_MRS_BOGGY);
                func_80102424(actor, 6);
            }
            break;
        default:
            return 0;
    }
    return 1;
}

void chmrsboggy_initExpression(s32 arg0) {
    s32 sp1C;
    s32 temp_v0;

    if (_suexpression_get() == 0) {
        temp_v0 = _suexpression_initActorData(arg0, 1, 0x3E);
        sp1C = temp_v0;
        _suexpression_setGazeAngleLimits(temp_v0, 0x42700000, 0x41A00000);
        _suexpression_setGazeRange(sp1C, 0x3E8);
    }
}

void chmrsboggy_freeExpression(Actor* arg0) 
{
    _suexpression_free(arg0, 1);
}

void chmrsboggy_updateDialogue(Actor *actor) { s32 result = _subaddiedialog_tryStartDialogSet(actor, (s32)actor + 4, D_80800B30_chmrsboggy, D_80800A20_chmrsboggy, 7); if (result) { result = _subaddiedialog_findDialogOption(actor, result, D_80800A20_chmrsboggy, 7); if (result != 3) chmrsboggy_setCameraMode(actor,3,0); } }

void func_808005D8_chmrsboggy(Actor *actor, s32 arg1, s32 arg2) {
    s32 result;

    if (arg1 == 0x109D) {
        func_80102424(_subaddiefind_findActorByPropId(0x142, 0), 0xE);
        func_80102424(actor, 5);
        chmrsboggy_switchCamera(actor, 0x99, 0x30, NULL);
        return;
    }
    result = _subaddiedialog_findDialogOption(actor, arg1, D_80800A58_chmrsboggy, 5);
    if (result != 3 && result) {
        func_80102FE8(actor, 0);
        func_80102424(actor, 8);
        _subaddieDll_entrypoint_4(actor, 1);
        collectable_spawnItem(0x1B, 1, actor->position, 0, NULL);
        flag_setValueTrue(FLAG_1CD_UNK);
        flag_setValueFalse(FLAG_0B8_FTT_WW_MOGGY);
        flag_setValueFalse(FLAG_0B9_FTT_WW_SOGGY);
        flag_setValueFalse(FLAG_0BA_FTT_WW_GROGGY);
        flag_setValueFalse(FLAG_08B_FTT_WW_MRS_BOGGY);
        chmrsboggy_switchCamera(actor, 0xE, 0x31, NULL);
        return;
    }
    if (actor->actorData[4]) {
        chmrsboggy_stopCamera(actor);
    }
    func_80102424(actor, 1);
}

s32 chmrsboggy_getRemainingCount(s32 arg0, s32 arg1, s32 arg2) {
    return 3 - chmrsboggy_getReturnedCount();
}

s32 chmrsboggy_updateDialogCameraMode(Struct_ch_mrsboggy_arg0 *arg0, s32 arg1, s32 arg2) {
    if (_gcdialogcamera_isDialogStateDifferent(arg1, arg2) != 0) {
        if (arg0->unk28 != 2) {
            chmrsboggy_setCameraMode(arg0, 2, 1);
        }
        return 2;
    }
    return 1;
}

void chmrsboggy_stopCamera(Struct_func_80800790_chmrsboggy *this) {
    if (this->unk28 != 0) {
        _capod_entrypoint_3(0, this);
        this->unk28 = 0;
    }
}

void chmrsboggy_setCameraMode(Struct_ch_mrsboggy_arg0 *arg0, s32 arg1, s32 arg2) {
    switch (arg0->unk28) {
    case 0:
        _capod_entrypoint_2(arg0->unk0, 0x12, 0);
    case 1:
    case 3:
        _capod_entrypoint_8(1);
        arg0->unk28 = 2;
        _gcdialogcamera_setScaledView(D_80800A80_chmrsboggy, arg0->unk38);
        _gcdialogcamera_setFocusPosition((f32 *)((u8 *)arg0 + 4));
        _gcdialogcamera_setFocusRotation(arg0->unk44);
        _gcdialogcamera_updatePlayerCamera();
    case 2:
        _capod_entrypoint_7(arg1, arg2);
    }
}

void chmrsboggy_switchCamera(void *arg0, s32 arg1, s32 arg2, ActorMarker *arg3) {
    Struct_chmrsboggy_878 *this = arg0;

    if (arg3 == NULL) {
        arg3 = this->unk0;
    }
    switch (this->unk28) {
        case 0:
            _capod_entrypoint_2(this->unk0, 0x12, arg2);
        case 2:
        case 3:
            this->unk28 = 1;
        case 1:
            _capod_entrypoint_6(arg3, arg1, arg2);
            break;
    }
}

void chmrsboggy_startFixedCamera(s32 *arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;

    temp_v0 = (*(s32 *)((s8 *)(arg0) + 0x28));
    switch (temp_v0) {                              /* irregular */
    case 0:
        _capod_entrypoint_2((*(s32 *)((s8 *)(arg0) + 0)), 0x12, arg2, arg0);
        /* fallthrough */
    case 1:
    case 2:
        (*(s32 *)((s8 *)(arg0) + 0x28)) = 1;
        /* fallthrough */
    case 3:
        _capod_entrypoint_20((*(s32 *)((s8 *)(arg0) + 0)), arg1, arg2, arg0);
        return;
    }
}

s32 chmrsboggy_getReturnedCount(void) {
    return flag_countSet(FLAG_08C_PROGRESS_WW_MOGGY_RETURNED, 3);
}
