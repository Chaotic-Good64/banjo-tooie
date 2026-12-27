#include "ch/factory/workerdirty.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    u16 textId;
    u16 unk6;
    s32 unk8;
    s32 unkC;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s32 unk18;
} Struct_chfactoryworkerdirty_Dialog;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chfactoryworkerdirty_event;

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chfactoryworkerdirty_Anim;

void chfactoryworkerdirty_update(Actor *this);
void chfactoryworkerdirty_free(Actor* arg0);
void chfactoryworkerdirty_init(Actor *);
void chfactoryworkerdirty_setWashedCount(Actor *);
s32 chfactoryworkerdirty_countUnwashedItems(void);
s32 chfactoryworkerdirty_isAllWashed();
s32 chfactoryworkerdirty_isLastItem(s32);
int chfactoryworkerdirty_isWorkerDone(s32);
s32 chfactoryworkerdirty_eventHandler(Actor *actor, s32 event, Struct_chfactoryworkerdirty_event arg2);

Struct_chfactoryworkerdirty_Anim D_80800ED0_chfactoryworkerdirty[5] = {
    { 0.0f, 0, 0 },
    { 5.9f, 0x35D, 1 },
    { 1.9f, 0x123, 10 },
    { 0.12f, 0x14B, 1 },
    { 2.7f, 0x35E, 1 },
};

ActorData D_80800EF8_chfactoryworkerdirty = {
    /*0x0*/ 0x27E,
    /*0x2*/ 0x170,
    /*0x4*/ 0x802,
    /*0x6*/ 1,
    /*0x8*/ D_80800ED0_chfactoryworkerdirty,
    /*0xC*/ chfactoryworkerdirty_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x7D0,
    /*0x1A*/ 0,
    /*0x1C*/ 1.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4000,
    /*0x26*/ 0x120,
    /*0x28*/ chfactoryworkerdirty_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0x14,
    /*0x32*/ 0,
    /*0x34*/ chfactoryworkerdirty_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2412,
    /*0x40*/ chfactoryworkerdirty_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80800F40_chfactoryworkerdirty[16] = {
    0x001D09EA, 0x00150033, 0x0080000B, 0x0032003C, 0x00780000, 0x002CFFD8, 0x0050FFD8, 0x00280078,
    0x00280027, 0x000000C8, 0x000000FA, 0x00240023, 0x00230025, 0x000A000A, 0x002B004C, 0x004C0000,
};

s32 D_80800F80_chfactoryworkerdirty[4] = { 0x001304A2, 0x00166D60, 0x000A0180, 0x00000000 };
s32 D_80800F90_chfactoryworkerdirty[4] = { 0x001305CA, 0x001655F0, 0x000D00D9, 0x00F30000 };
u32 D_80800FA0_chfactoryworkerdirty[4] = { 0x0013055E, 0x000D014C, 0x014C0016, 0x46500000 };
u32 D_80800FB0_chfactoryworkerdirty[4] = { 0x001304E4, 0x001655F0, 0x000D0159, 0x01660000 };
s32 D_80800FC0_chfactoryworkerdirty[4] = { 0x001304E5, 0x001655F0, 0x000D0159, 0x01660000 };
Struct_chfactoryworkerdirty_Dialog D_80800FD0_chfactoryworkerdirty = { 0, 230, 0x134C, 0x134D, 64, 0, 143, 0, 6, 0x4732, 0 };
Struct_chfactoryworkerdirty_Dialog D_80800FEC_chfactoryworkerdirty = { 0x42C, 230, 0x134A, 0x134B, -1, 0, 143, 0, 6, 0x732, 0 };
s32 D_80801008_chfactoryworkerdirty[1] = { 230 };
s32 D_8080100C_chfactoryworkerdirty[6] = { 0x00001351, 0x00000040, 0x13510000, 0x008E0000, 0x00064732, 0x00000000 };
f32 D_80801024_chfactoryworkerdirty[4] = { 180.0f, 100.0f, 100.0f, 30.0f };
f32 D_80801034_chfactoryworkerdirty[4] = { 150.0f, 100.0f, 100.0f, 30.0f };

ActorData* chfactoryworkerdirty_getActorData()
{
    return &D_80800EF8_chfactoryworkerdirty;
}
void chfactoryworkerdirty_queueEvent(Actor* arg0)
{
    func_80108B04(arg0,1);
}

void chfactoryworkerdirty_unlinkWorker(Actor *arg0) {
    ActorMarker **sp1C;
    ActorMarker **temp_v0;

    temp_v0 = actor_getAdditionalMem(arg0, 0U);
    sp1C = temp_v0;
    event_sendToActorByMarker(*temp_v0, 0x2C, 0);
    *sp1C = NULL;
}

typedef union {
    struct {
        s16 unk0;
        s16 unk2;
    } s;
    s32 w;
} Union_chfactoryworkerdirty_68;

void chfactoryworkerdirty_sendWorkerEvent(ActorMarker **arg0, s32 arg1, s32 arg2) {
    Union_chfactoryworkerdirty_68 u;
    void *unused1 = &arg1;
    void *unused2 = &arg2;

    if (*arg0 != NULL) {
        u.s.unk0 = arg1;
        u.s.unk2 = arg2;
        event_sendToActorByMarker(*arg0, 0x21, u.w);
    }
}

typedef struct {
    ActorMarker *unk0;
    u8 pad4[4];
    f32 unk8;
    f32 unkC;
    u8 unk10;
} Struct_chfactoryworkerdirty_AC;

typedef struct {
    u8 pad0[0x48];
    f32 unk48;
    u8 pad4C[8];
    f32 unk54;
} Struct_chfactoryworkerdirty_actor;

void func_80102424(Actor *, s32);
s32 actor_setModelKeepAnimCtrl(Actor *, u16, u16);
void chfactoryworkerdirty_markWashed();
void _subaddieaudioquick_playSound(Actor *, f32[3], s32 *);

void chfactoryworkerdirty_setState(Actor *actor, s32 arg1) {
    Struct_chfactoryworkerdirty_AC *mem = actor_getAdditionalMem(actor, 0);

    switch (arg1) {
        case 3:
            chfactoryworkerdirty_queueEvent(actor);
            actor_setModelKeepAnimCtrl(actor, 0x83B, actor->marker->unk16);
            func_80102424(actor, 2);
            _subaddieaudioquick_playSound(actor, actor->position, D_80800F80_chfactoryworkerdirty);
            break;
        case 4:
            chfactoryworkerdirty_sendWorkerEvent(&mem->unk0, 1, 1);
            break;
        case 5:
            chfactoryworkerdirty_sendWorkerEvent(&mem->unk0, 1, 2);
            break;
        case 6:
            chfactoryworkerdirty_sendWorkerEvent(&mem->unk0, 1, 3);
            break;
        case 7:
        case 8:
            func_80102424(actor, 4);
            actor_setModelKeepAnimCtrl(actor, 0x803, actor->marker->unk16);
            switch (mem->unk10) {
                case 6:
                    chfactoryworkerdirty_unlinkWorker(actor);
                    mem->unk8 = 8.0f;
                    mem->unkC = 0.0f;
                    chfactoryworkerdirty_markWashed(actor);
                    actor->unk74_30 = FALSE;
                    break;
                case 1:
                    if (_glcutDll_isSpecialCutsceneActive()) {
                        mem->unkC = 0.0f;
                        mem->unk8 = 8.0f;
                    } else {
                        mem->unk8 = 0.0f;
                    }
                    actor->unk74_30 = TRUE;
                    actor_setModelKeepAnimCtrl(actor, 0x803, actor->marker->unk16);
                    break;
            }
            break;
    }
    mem->unk10 = arg1;
}

void chfactoryworkerdirty_init(Actor *actor) {
    Struct_chfactoryworkerdirty_AC *mem;
    f32 position[3];

    mem = actor_getAdditionalMem(actor, 0);
    mem->unk10 = 1;
    mem->unk0 = NULL;
    if (chfactoryworkerdirty_isAllWashed() && chfactoryworkerdirty_isLastItem((s32)actor) && !_glcutDll_isSpecialCutsceneActive() && !collectable_isCollected(0x36, 1)) {
        ml_vec3f_getVecFromYaw(position, ((Struct_chfactoryworkerdirty_actor *)actor)->unk48, 100.0f);
        ml_vec3f_add(position, actor->position);
        collectable_spawnItem(0x36, 1, position, 3, NULL);
    }
    if (_glcutDll_isSpecialCutsceneActive()) {
        chfactoryworkerdirty_setState(actor, 8);
    } else if (chfactoryworkerdirty_isWorkerDone((s32)actor)) {
        chfactoryworkerdirty_setState(actor, 7);
    }
    ((Struct_chfactoryworkerdirty_actor *)actor)->unk54 = ((Struct_chfactoryworkerdirty_actor *)actor)->unk48;
}

void chfactoryworkerdirty_free(Actor* arg0)
{
    actor_getAdditionalMem(arg0,0);
    chfactoryworkerdirty_freeExpression(arg0);
}

void _subaddieaudioquick_playSound(Actor*, f32[3], s32*);

void chfactoryworkerdirty_playSound(s32 arg0) {
    _subaddieaudioquick_playSound(arg0, arg0 + 4, D_80800F90_chfactoryworkerdirty);
}

s32 _subaddieaudioquick_playAtAnimTime(Actor*, f32*, u32*, f32);
s32 actor_isAnimStopped(Actor*);
s32 actor_isAnimAt(Actor*, f32);
void _sudeflect_updateCylinderCollisions(f32[3], f32, f32, f32, s32);
f32 ml_map_f(f32 value, f32 in_min, f32 in_max, f32 out_min, f32 out_max);
s32 particleEmitter_spawnFromCommands(f32[3], f32[3], f32, s32, s32*);
s32 timer_reachedZero(f32*);
s32 func_800C0638();
void chfactoryworkerdirty_startDialog(Actor *arg0);
void chfactoryworkerdirty_startDialogue(Actor *);
void chfactoryworkerdirty_turnToTarget(s32 arg0);
void chfactoryworkerdirty_updateExpression(Actor *);

void chfactoryworkerdirty_update(Actor *this) {
    Struct_chfactoryworkerdirty_AC *mem;
    s32 count;

    mem = actor_getAdditionalMem(this, 0);
    chfactoryworkerdirty_updateExpression(this);
    if (this->unk70_10 == 2) {
        _subaddieaudioquick_playAtAnimTime(this, this->position, D_80800FA0_chfactoryworkerdirty, 0.5f);
        if (actor_isAnimStopped(this)) {
            func_80102424(this, 3);
        }
    }
    switch (mem->unk10) {
    case 1:
        if (!func_800C0638()) {
            if (actor_isAnimAt(this, 0.13f) || actor_isAnimAt(this, 0.215f) || actor_isAnimAt(this, 0.27f) || actor_isAnimAt(this, 0.34f)) {
                chfactoryworkerdirty_playSound((s32)this);
            }
            _subaddieaudioquick_playAtAnimTime(this, this->position, D_80800FB0_chfactoryworkerdirty, 0.4f);
        }
        _sudeflect_updateCylinderCollisions(this->position, 120.0f, 0, 70.0f, 0xA);
        chfactoryworkerdirty_startDialog(this);
        break;
    case 2:
        _sudeflect_updateCylinderCollisions(this->position, 120.0f, 0, 70.0f, 0xA);
        break;
    case 3:
        chfactoryworkerdirty_setState(this, 4);
        break;
    case 4:
    case 5:
    case 6:
        break;
    case 7:
    case 8:
        if (!func_800C0638() && actor_isAnimAt(this, 0.46f)) {
            _subaddieaudioquick_playSound(this, this->position, D_80800FC0_chfactoryworkerdirty);
        }
        if (mem->unk8 > 0.0f) {
            mem->unkC += ml_map_f(mem->unk8, 0.0f, 8.0f, 0.0f, 5.0f);
            count = mem->unkC;
            particleEmitter_spawnFromCommands(this->position, 0, 1.0f, count, D_80800F40_chfactoryworkerdirty);
            mem->unkC -= count;
            timer_reachedZero(&mem->unk8);
        }
        _sudeflect_updateCylinderCollisions(this->position, 120.0f, 0, 70.0f, 0xA);
        chfactoryworkerdirty_turnToTarget((s32)this);
        chfactoryworkerdirty_startDialogue(this);
        break;
    }
}

s32 chfactoryworkerdirty_getWashedCount(void);
s32 activePlayer_includedInTransformMask(s32);
void chfactoryworkerdirty_setState(Actor *arg0, s32 arg1);

void chfactoryworkerdirty_startDialog(Actor *arg0) {
    Struct_chfactoryworkerdirty_Dialog *var_a2;

    if (activePlayer_includedInTransformMask(0x40)) {
        var_a2 = &D_80800FD0_chfactoryworkerdirty;
        if (chfactoryworkerdirty_getWashedCount()) {
            var_a2->textId = var_a2->unk6;
        }
        arg0->unk74_30 = 0;
    } else {
        var_a2 = &D_80800FEC_chfactoryworkerdirty;
    }
    switch (_subaddiedialog_tryStartConfiguredDialog(arg0, arg0->position, var_a2)) {
    case 0:
        break;
    case 0x134C:
        activePlayer_setControlStateAtPosition(1, arg0->position);
        chfactoryworkerdirty_setState(arg0, 2);
        break;
    case 0x134D:
        activePlayer_setControlStateAtPosition(1, arg0->position);
        chfactoryworkerdirty_setState(arg0, 2);
        break;
    default:
        activePlayer_setControlStateAtPosition(1, arg0->position);
        break;
    }
}

void chfactoryworkerdirty_startDialogue(Actor *actor) {
    if (chfactoryworkerdirty_isAllWashed()) {
        ((s16 *)D_8080100C_chfactoryworkerdirty)[0] = 0x1350;
    } else if (chfactoryworkerdirty_countUnwashedItems() == 1) {
        ((s16 *)D_8080100C_chfactoryworkerdirty)[0] = 0x134F;
    } else {
        ((s16 *)D_8080100C_chfactoryworkerdirty)[0] = 0x134E;
    }
    if (_subaddiedialog_tryStartConfiguredDialog(actor, (s32)actor->position, D_80801008_chfactoryworkerdirty)) {
        activePlayer_setControlStateAtPosition(1, actor->position);
    }
}

s32 chfactoryworkerdirty_updateDialogueEvent(Actor *actor, s32 text, s32 arg2) {
    switch (text) {
        case 0x134C:
        case 0x134D:
            func_80090708(0);
            activePlayer_checkInterruptWithMarker(0x65, actor->marker);
            return;
        case 0x1350:
            chfactoryworkerdirty_setWashedCount(actor);
            func_80090708(0);
            collectable_spawnItem(0x36, 1, actor->position, 0, NULL);
            return;
        default:
            func_80090708(0);
            return;
    }
}

s32 chfactoryworkerdirty_getDialogScore(s32 arg0, s32 arg1, s32 arg2) {
    if (arg1 == 0x134E) {
        return chfactoryworkerdirty_countUnwashedItems();
    }
    return 0;
}

void chfactoryworkerdirty_spawnWorker(Actor *arg0) {
    void *sp1C;

    sp1C = actor_getAdditionalMem(arg0, 0U);
    _subaddielink_setMarker(sp1C, actor_spawnChild(0x239, &arg0)->marker);
}

s32 actor_getAnimIndex(Actor *);
void _gcdialogcamera_setScaledView(f32 *, f32);
s32 chfactoryworkerdirty_updateDialogueEvent(Actor *, s32, s32);
void chfactoryworkerdirty_initExpression(Actor *);

s32 chfactoryworkerdirty_eventHandler(Actor *actor, s32 event, Struct_chfactoryworkerdirty_event arg2) {
    switch (event) {
        case 0x3D:
            chfactoryworkerdirty_spawnWorker(actor);
            return 0;
        case 0x52:
            if (actor_getAnimIndex(actor) == 0x35E) {
                _gcdialogcamera_setScaledView(D_80801024_chfactoryworkerdirty, actor->scale);
                return 1;
            }
            _gcdialogcamera_setScaledView(D_80801034_chfactoryworkerdirty, actor->scale);
            return 1;
        case 0x2E:
            chfactoryworkerdirty_updateDialogueEvent(actor, arg2.unk0, arg2.unk2);
            return 1;
        case 0x30:
            return chfactoryworkerdirty_getDialogScore((s32) actor, arg2.unk0, arg2.unk2);
        case 0x29:
            chfactoryworkerdirty_initExpression(actor);
            return 1;
        case 0x2A:
            chfactoryworkerdirty_freeExpression(actor);
            return 1;
    }
    return 0;
}

void chfactoryworkerdirty_turnToTarget(s32 arg0) {
    func_80102BF8(arg0, 0.3f, 3.0f, 300.0f);
}

s32 chfactoryworkerdirty_getWashedCount(void) {
    return flag_getMultipleValue(FLAG_42D_PROGRESS_GI_SKIVVY_WASHED_OUTSIDE, 6);
}

s32 chfactoryworkerdirty_isAllWashed()
{
    return flag_getValue(FLAG_433_UNK);
}

int func_80800A04_chfactoryworkerdirty(arg0)
    u8 *arg0;
{
    return ((u32) *(u16 *)(arg0 + 0x76) >> 7) - 0x32;
}

s32 chfactoryworkerdirty_isLastItem(s32 arg0) {
    s32 sp1C;

    sp1C = flag_getMultipleValue(FLAG_42D_PROGRESS_GI_SKIVVY_WASHED_OUTSIDE, 6);
    return (func_80800A04_chfactoryworkerdirty(arg0) + 1) == sp1C;
}

s32 chfactoryworkerdirty_countUnwashedItems(void) {
    s32 i;
    s32 count;

    count = 0;
    for (i = 0; i < 6; i++) {
        count += (flag_getValue(i + 0x42D) == 0) ? 1 : 0;
    }
    return count;
}

int chfactoryworkerdirty_isWorkerDone(s32 arg0) {
    s32 temp_t6;
    s32 var_v0;

    return (chfactoryworkerdirty_isAllWashed() != 0) || (flag_getValue(func_80800A04_chfactoryworkerdirty(arg0) + 0x42D) != 0);
}

void chfactoryworkerdirty_markWashed(void) {
    flag_setValueTrue(func_80800A04_chfactoryworkerdirty() + 0x42D);
    if (flag_getMultipleValue(FLAG_42D_PROGRESS_GI_SKIVVY_WASHED_OUTSIDE, 6) == 0x3F) {
        flag_setValueTrue(FLAG_433_UNK);
    }
}

void chfactoryworkerdirty_setWashedCount(Actor *actor) {
    flag_setMultipleValue(FLAG_42D_PROGRESS_GI_SKIVVY_WASHED_OUTSIDE, func_80800A04_chfactoryworkerdirty(actor) + 1, 6);
}

void chfactoryworkerdirty_setWorkerState(ActorMarker *arg0, s32 arg1) {
    Actor *temp_a0;

    temp_a0 = actorList_getFromMarker(arg0);
    switch (arg1) {                                 /* irregular */
    case 1:
        chfactoryworkerdirty_setState(temp_a0, 3);
        return;
    case 2:
        chfactoryworkerdirty_setState(temp_a0, 5);
        return;
    case 3:
        chfactoryworkerdirty_setState(temp_a0, 6);
        return;
    case 4:
        chfactoryworkerdirty_setState(temp_a0, 7);
        return;
    }
}

void* actor_getAdditionalMem(Actor*, u32);
void event_setVector(f32*);
s32 event_setFloatArg(f32);                               /* extern */

void chfactoryworkerdirty_sendWorkerVector(ActorMarker *arg0, f32 *arg1, f32 arg2) {
    s32 pad_top;
    void *sp18;

    sp18 = actor_getAdditionalMem(actorList_getFromMarker(arg0), 0U);
    event_setVector(arg1);
    event_setFloatArg(arg2);
    chfactoryworkerdirty_sendWorkerEvent(sp18, 3, 0);
}

void* actor_getAdditionalMem(Actor*, u32);
s32 event_setFloatArg(f32);                               /* extern */

void chfactoryworkerdirty_sendWorkerValue(ActorMarker *arg0, f32 arg1) {
    s32 pad_top;
    void *sp18;

    sp18 = actor_getAdditionalMem(actorList_getFromMarker(arg0), 0U);
    event_setFloatArg(arg1);
    chfactoryworkerdirty_sendWorkerEvent(sp18, 2, 0);
}

void chfactoryworkerdirty_updateExpression(Actor *actor) {
    if (actor_getAdditionalMem(actor, 1) == NULL) {
        return;
    }
    if (actor_getAnimIndex(actor) == 0x35D) {
        if (actor_isAnimTimerInRange(actor, 0.4f, 0.75f)) {
            _suexpression_setPlayerGazeSuppression(actor_getAdditionalMem(actor, 1), 1);
        }
    } else {
        _suexpression_setPlayerGazeSuppression(actor_getAdditionalMem(actor, 1), 1);
    }
    _suexpression_update(actor_getAdditionalMem(actor, 1), actor->marker, 0);
}

void chfactoryworkerdirty_initExpression(Actor *arg0) {
    if (actor_getAdditionalMem(arg0, 1U) == NULL) {
        _suexpression_initActorData(arg0, 1, 0x8F);
        _suexpression_setGazeAngleLimits(actor_getAdditionalMem(arg0, 1U), 0x42700000, 0x41700000);
        _suexpression_setGazeRange(actor_getAdditionalMem(arg0, 1U), 0x4B0);
    }
}

void chfactoryworkerdirty_freeExpression(Actor *arg0) {
    if (actor_getAdditionalMem(arg0, 1U) != NULL) {
        _suexpression_free(arg0, 1);
    }
}
