#include "common.h"
void _susubgame_stopCameras(Actor *, void *);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chmonsterinterior_Anim;

void chmonsterinterior_actor451_update(Actor *actor);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chmonsterinterior_freeMinigame(Actor *);
void chmonsterinterior_actor451_init(Actor *);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chmonsterinterior_actor451_eventHandler(Actor *actor, s32 arg1, s32 arg2);
void chmonsterinterior_actor455_update(Actor *actor);
void chmonsterinterior_actor455_draw(s32 arg0, s32 arg1);
void chmonsterinterior_actor455_init(Actor *);
s32 chmonsterinterior_actor455_eventHandler(Actor *, ActorEventId, s32);
void chmonsterinterior_updateMonster(Actor *actor);
void actor_drawWithOnscreenEvent(Actor *, GraphicsBuffers *);
void func_808017E8_chmonsterinterior(s32 arg0);
void *func_80108ED0();
void chmonsterinterior_initMonster(Actor *this);
s32 chmonsterinterior_handleMonsterEvent(Actor *actor, s32 event, s32 arg2);

s16 D_80801E50_chmonsterinterior[4] = { 3, 2, 1, 0 };

Struct_chmonsterinterior_Anim D_80801E58_chmonsterinterior[5] = {
    { 0.0f, 0, 0 },
    { 1.0f, 0x361, 74 },
    { 4.0f, 0x362, 9 },
    { 1.0f, 0x361, 146 },
    { 1.0f, 0x361, 9 },
};

ActorData D_80801E80_chmonsterinterior = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x451,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chmonsterinterior_actor451_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x1,
    /*0x28*/ chmonsterinterior_freeMinigame,
    /*0x2C*/ NULL,
    /*0x30*/ 0x544,
    /*0x32*/ 0,
    /*0x34*/ chmonsterinterior_actor451_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x602,
    /*0x40*/ chmonsterinterior_actor451_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80801EC8_chmonsterinterior = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x455,
    /*0x4*/ 0xFFFF,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chmonsterinterior_actor455_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chmonsterinterior_actor455_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x40,
    /*0x26*/ 0x401,
    /*0x28*/ chmonsterinterior_freeMinigame,
    /*0x2C*/ NULL,
    /*0x30*/ 0x544,
    /*0x32*/ 0,
    /*0x34*/ chmonsterinterior_actor455_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x402,
    /*0x40*/ chmonsterinterior_actor455_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80801F10_chmonsterinterior = {
    /*0x0*/ 0x2A6,
    /*0x2*/ 0x452,
    /*0x4*/ 0xFFFF,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chmonsterinterior_updateMonster,
    /*0x10*/ func_80105834,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x124,
    /*0x28*/ func_808017E8_chmonsterinterior,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0x2C,
    /*0x32*/ 0,
    /*0x34*/ chmonsterinterior_initMonster,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8024,
    /*0x3E*/ 0x1001,
    /*0x40*/ chmonsterinterior_handleMonsterEvent,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80801F58_chmonsterinterior = {
    /*0x0*/ 0x2A6,
    /*0x2*/ 0x453,
    /*0x4*/ 0xFFFF,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chmonsterinterior_updateMonster,
    /*0x10*/ func_80105834,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x124,
    /*0x28*/ func_808017E8_chmonsterinterior,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0x2C,
    /*0x32*/ 0,
    /*0x34*/ chmonsterinterior_initMonster,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8024,
    /*0x3E*/ 0x1001,
    /*0x40*/ chmonsterinterior_handleMonsterEvent,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80801FA0_chmonsterinterior = {
    /*0x0*/ 0x2A6,
    /*0x2*/ 0x454,
    /*0x4*/ 0xFFFF,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chmonsterinterior_updateMonster,
    /*0x10*/ func_80105834,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x124,
    /*0x28*/ func_808017E8_chmonsterinterior,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0x2C,
    /*0x32*/ 0,
    /*0x34*/ chmonsterinterior_initMonster,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8024,
    /*0x3E*/ 0x1001,
    /*0x40*/ chmonsterinterior_handleMonsterEvent,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

u16 D_80801FE8_chmonsterinterior[4] = { 0x0806, 0x0804, 0x0805, 0x0000 };

u16 D_80801FF0_chmonsterinterior[22] = {
    0x099F, 0x099E, 0x099D, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x00FF, 0x0000, 0x0000, 0x0000, 0x00FF, 0x0000, 0x0000,
    0x0000, 0x00FF, 0x0000, 0x0000, 0x0000, 0x0000,
};

s32 D_8080201C_chmonsterinterior[5] = { 0x001304B2, 0x000D00A6, 0x00C00001, 0x03200898, 0x00000000 };
s32 D_80802030_chmonsterinterior[5] = { 0x0013060F, 0x000D00F3, 0x010C0001, 0x03200898, 0x00000000 };

s32 D_80802044_chmonsterinterior[14] = {
    0x00161200, 0x00150000, 0x00CC002B, 0x00B300CC, 0x002200CC, 0x01330080, 0x0099002D, 0x02580320,
    0x0027FF38, 0xFF3800C8, 0x00C8000E, 0x00190032, 0x001BFC18, 0xFCE00000,
};

s32 D_8080207C_chmonsterinterior[4] = { 0x0013041F, 0x0018000D, 0x00F3010C, 0x00000000 };
s16 D_8080208C_chmonsterinterior[4] = { 0x0922, 0x0921, 0x0920, 0x0000 };

ActorData* chmonsterinterior_actor451_getActorData()
{
    return &D_80801E80_chmonsterinterior;
}
ActorData* chmonsterinterior_actor455_getActorData()
{
    return &D_80801EC8_chmonsterinterior;
}
ActorData* chmonsterinterior_actor452_getActorData()
{
    return &D_80801F10_chmonsterinterior;
}
ActorData* chmonsterinterior_actor453_getActorData()
{
    return &D_80801F58_chmonsterinterior;
}
ActorData* chmonsterinterior_actor454_getActorData()
{
    return &D_80801FA0_chmonsterinterior;
}
s32 func_800F6438(u32);
u32 character_getActiveIndex(void);
void _susubgame_init(Actor *, void *, s32);
void _susubgame_disableMeter(s32);
void actor_mark_delete(Actor *);
void chmonsterinterior_actor451_init(Actor *arg0) {
    void *mem = actor_getAdditionalMem(arg0, 0);
    if (func_800F6438(character_getActiveIndex()) == 0) {
        actor_mark_delete(arg0);
        return;
    }
    *(s32 *)mem = 0;
    _susubgame_init(arg0, (u8 *)mem + 0x10, 0);
    _susubgame_disableMeter(0);
    *(u16 *)((u8 *)arg0 + 0x6E) &= 0xFE00;
}

void func_80101FDC(Actor*, u32);
void _susubgame_setPlayerViews(Actor*, s32, s32, s32, s32);

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    u8 unk10[0x18];
    s32 unk28;
} Struct_chmonsterinterior_BC;

u32 character_getActiveIndex(void);
void hud_setItemValue(u32, u32, u32);
s32 meter_isEmpty(s32);
void character_setControlStateWithPosition(s32, s32, f32 *);
s32 character_checkInterruptWithFloat(s32, s32, f32);
f32 rand_f(void);
f32 rand_fBounded(f32, f32);
s32 timer_countDownRepeating(f32 *, f32);
void func_80108B04(Actor *, u32);
s32 _subaddiedialog_show(ActorMarker *, u32, u32, f32 *, u32);
s32 collectable_isCollected(s32, s32);
s32 chmonsterinterior_getResultDialog(Actor *, s32 *);

void chmonsterinterior_actor451_update(Actor *actor) {
    Struct_chmonsterinterior_BC *mem = (Struct_chmonsterinterior_BC *) actor_getAdditionalMem(actor, 0);
    s32 index;
    s32 kind;
    f32 temp;

    switch (actor->unk70_10) {
        case 1:
            break;
        case 3:
            index = character_getActiveIndex();
            hud_setItemValue(0xF7, mem->unk0, 0);
            if (meter_isEmpty(actor->unk6C_0)) {
                mem->unk8 = chmonsterinterior_getResultDialog(actor, &mem->unkC);
                character_setControlStateWithPosition(index, 2, NULL);
                character_checkInterruptWithFloat(index, 0x5F, 0.0f);
                func_80101FDC(actor, 4);
            } else if (timer_countDownRepeating(&actor->unk58, rand_fBounded(0.5f, 1.0f))) {
                temp = rand_f();
                if (temp < 0.166666f) {
                    kind = 0;
                } else if (temp < 0.5f) {
                    kind = 1;
                } else {
                    kind = 2;
                }
                func_80108B04(actor, kind);
            }
            break;
        case 4:
            if (_susubgame_arePlayersMotionless()) {
                _susubgame_setPlayerViews(actor, mem->unk10, 5, 1, 0);
                _subaddiedialog_show(actor->marker, mem->unk8, mem->unkC, NULL, 0xB3);
                func_80101FDC(actor, 5);
            }
            break;
        case 7:
            if (collectable_isCollected(0x2E, 1)) {
                character_setControlStateWithPosition(character_getActiveIndex(), 2, 0);
                mem->unk8 = 0xCEB;
                mem->unkC = 0x46;
                func_80101FDC(actor, 4);
            }
            break;
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chmonsterinterior_Text;

s32 game_isReplayMinigame();
s32 flag_getAndSetValue(GameFlag, s32);
s32 _glcutDll_isSpecialCutsceneActive();
void actor_mark_delete(Actor *);
void _bsfirstp_enterFirstPersonForPlayer();
void character_setDroneCallback(s32, void (*)(), s32);
s32 character_checkInterrupt(s32, u32);
s32 character_checkInterruptWithValue(s32, s32, s32);
void character_setControlState(s32, s32);
s32 _susubgame_handleDialogCamera(Actor *, void *, s32, u32);
void chmonsterinterior_startMinigame(Actor *);
void chmonsterinterior_setResultState(Actor *, s32, s32);
void chmonsterinterior_spawnMonster(Actor *, s32);
s32 chmonsterinterior_getScore(s32, s32, s32);

s32 chmonsterinterior_actor451_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    Struct_chmonsterinterior_BC *mem = (Struct_chmonsterinterior_BC *) actor_getAdditionalMem(actor, 0);
    s32 index;

    switch (arg1) {
        default:
            return 0;
        case 0x2E:
            chmonsterinterior_setResultState(actor, ((Struct_chmonsterinterior_Text *) &arg2)->unk0, ((Struct_chmonsterinterior_Text *) &arg2)->unk2);
            break;
        case 0x30:
            return chmonsterinterior_getScore((s32) actor, ((Struct_chmonsterinterior_Text *) &arg2)->unk0, ((Struct_chmonsterinterior_Text *) &arg2)->unk2);
        case 0x3D:
            chmonsterinterior_spawnMonster(actor, arg2);
            break;
        case 0xB:
            if (arg2 == 6) {
                _susubgame_stopCameras(actor, mem->unk10);
                character_checkInterrupt(character_getActiveIndex(), 0x62);
                character_setControlState(character_getActiveIndex(), 0);
                func_80101FDC(actor, 7);
                return 4;
            }
            return 3;
        case 0x49:
            index = character_getActiveIndex();
            if (actor->unk70_10 != 1) {
                return 0;
            }
            if (_glcutDll_isSpecialCutsceneActive()) {
                actor_mark_delete(actor);
                return 0;
            }
            if (!flag_getAndSetValue(0x370, TRUE)) {
                character_setDroneCallback(index, _bsfirstp_enterFirstPersonForPlayer, 0);
                _susubgame_switchPlayerToUcam(actor, mem->unk10, 0, 0x20, 0);
                _chintrotext_showPending(1);
            } else {
                character_setDroneCallback(index, NULL, 0);
                character_checkInterrupt(index, 0x8F);
                character_checkInterrupt(index, 0x63);
                character_checkInterruptWithValue(index, 0x61, 0);
                _susubgame_setPlayerViews(actor, mem->unk10, 5, 1, 0);
                _subaddiedialog_show(actor->marker, 0xCEC, 0x46, NULL, 0xB3);
                character_setControlState(character_getActiveIndex(), 2);
            }
            func_80101FDC(actor, 2);
            break;
        case 0x77:
            _subaddiedialog_show(actor->marker, game_isReplayMinigame() ? 0x181A : 0x17F2, 0x46, NULL, 0xB3);
            character_setControlState(character_getActiveIndex(), 2);
            break;
        case 0x57:
            return _susubgame_handleDialogCamera(actor, mem->unk10, arg2 & 0xFFFF, (arg2 & 0xFFFF0000) >> 16);
        case 0x59:
            switch (arg2) {
                case 0xCEC:
                    chmonsterinterior_startMinigame(actor);
                    _susubgame_stopCameras(actor, mem->unk10);
                    break;
                case 0xCEB:
                    _susubgame_stopCameras(actor, mem->unk10);
                    break;
            }
            break;
    }
    return 1;
}

s32 meter_isActive(s32);
void func_800CE88C(s32, s32);
s32 _susubgame_getState(Actor *, void *);
void chmonsterinterior_freeMinigame(Actor *arg0) {
    void *mem = actor_getAdditionalMem(arg0, 0);
    if (meter_isActive(arg0->unk6C_0) != 0) func_800CE88C(arg0->unk6C_0, 0);
    if (_susubgame_getState(arg0, (u8 *)mem + 0x10) != 0) _susubgame_stopCameras(arg0, (u8 *)mem + 0x10);
}

void func_80101FDC(Actor*, u32);
s32 game_isMultiplayer();
void func_800CE8D8(s32, f32, s32);
void func_800CE88C(s32, s32);
s32 character_checkInterrupt(s32, u32);
s32 character_checkInterruptWithFloat(s32, s32, f32);
s32 _gcstatusDll_getPlayerCount(void);
void func_800FDC28();

void chmonsterinterior_startMinigame(Actor *actor) {
    s32 i;
    u32 time = 60;
    Actor **unused = &actor;

    _subaddiemulti_resetPlayerControlState(actor);
    func_80101FDC(actor, 3);
    for (i = 0; i < _gcstatusDll_getPlayerCount(); i++) {
        if (!game_isMultiplayer()) {
            character_checkInterrupt(i, 0x73);
            character_checkInterruptWithFloat(i, 0x5F, -1.0f);
        } else {
            character_checkInterruptWithFloat(i, 0x5F, -1.0f);
        }
    }
    func_800CE8D8(actor->unk6C_0, time, time);
    func_800CE88C(actor->unk6C_0, 1);
    actor->unk58 = 0.01f;
    func_800FDC28(0xC);
}

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    u8 unk10[0x18];
    s32 unk28;
} Struct_chmonsterinterior_78C;

u32 character_getActiveIndex(void);
void character_setControlState(s32, s32);
void func_80108B04(Actor *, u32);
s32 _subaddiedialog_show(ActorMarker *, u32, u32, f32 *, u32);

void chmonsterinterior_setResultState(Actor *actor, s32 arg1, s32 arg2) {
    Struct_chmonsterinterior_78C *mem = (Struct_chmonsterinterior_78C *) actor_getAdditionalMem(actor, 0);

    switch (arg1) {
        case 0x17F2:
        case 0x181A:
            if (arg2 > 0) {
                _susubgame_switchPlayerToUcam(actor, mem->unk10, 3, 0x20, 0);
                _subaddiedialog_show(actor->marker, 0x17F3, 0x44, NULL, 0xB3);
                func_80108B04(actor, 0);
            } else {
                _subaddiedialog_show(actor->marker, 0xCEC, 7, NULL, 0xB3);
            }
            _gcfrontend_markEntryComplete(0x6B);
            break;
        case 0x17F3:
            _susubgame_setPlayerViews(actor, mem->unk10, 5, 1, 0);
            _subaddiedialog_show(actor->marker, 0xCEC, 7, NULL, 0xB3);
            break;
        case 0xCEB:
            character_setControlState(character_getActiveIndex(), 0);
            func_80101FDC(actor, 6);
            if (game_isReplayMinigame()) {
                if (arg2 > 0) {
                    _gcfrontend_resetAction();
                } else {
                    _gcfrontend_resetCurrentAction();
                }
            } else if (arg2 > 0) {
                _gcgoto_warpToMap(0x123, 1);
            } else {
                actor_scheduleEventToMarker(actor, 0xCEB);
            }
            break;
        case 0xCEC:
            actor_scheduleEventToMarker(actor, 0xCEC);
            break;
        case 0x17FA:
            _susubgame_switchPlayerToUcam(actor, mem->unk10, 6, 0x20, 0);
            collectable_spawnItem(0x2E, 1, 0, 1, 0);
            break;
        case 0x17F7:
        case 0x1807:
        case 0x1808:
        case 0x1809:
            _subaddiedialog_show(actor->marker, 0xCEB, 0x46, NULL, 0xB3);
            break;
    }
}

s32 chmonsterinterior_getScore(s32 arg0, s32 arg1, s32 arg2) {
    s32 *temp_v1;

    temp_v1 = actor_getAdditionalMem(arg0, 0, arg1);
    switch (arg1) {                                 /* irregular */
    case 0x17F7:
        return *temp_v1;
    case 0x17F3:
        return 0x4B;
    case 0x1808:
    case 0x181A:
        return func_800D211C(0x85);
    default:
        return 0;
    }
}

typedef struct {
    u8 pad0[0x10];
    s32 unk10;
} Struct_chmonsterinterior_A44;

void chmonsterinterior_setMonsterModel(Actor *, s32);
void gcbound_getRandomPoint(s32, f32[3]);
void actor_findFloor(Actor *, f32[3], f32, f32, f32 *);
Actor *func_80108528(s32, f32 *, s32, Actor **);

void chmonsterinterior_spawnMonster(Actor *actor, s32 arg1) {
    Actor *child;
    f32 sp40[3];
    f32 sp3C;
    s32 pad;
    s32 isMultiplayer;
    Struct_chmonsterinterior_A44 *mem;

    if (arg1 == 0 || arg1 == 1 || arg1 == 2) {
        isMultiplayer = game_isMultiplayer();
        mem = actor_getAdditionalMem(actor, 0);
        if (_susubgame_getState(actor, &mem->unk10)) {
            ml_vec3f_copy(sp40, actor->position);
        } else {
            gcbound_getRandomPoint(actor->unk70_25 - 1, sp40);
        }
        sp40[1] = actor->position[1];
        actor_findFloor(actor, sp40, 200.0f, -200.0f, &sp3C);
        sp40[1] = sp3C;
        child = func_80108528(arg1 + 0x452, sp40, rand_iBounded(0, 0x167), &actor);
        child->unk3C = actor->marker;
        child->unk64_20 = isMultiplayer;
        child->actorData[5] = arg1;
        child->unk6C_0 = actor->unk6C_0;
        child->unk64_19 = _susubgame_getState(actor, &mem->unk10);
        child->unk70_24 = !isMultiplayer;
        chmonsterinterior_setMonsterModel(child, arg1);
    }
}

void chmonsterinterior_setMonsterModel(Actor *this, s32 arg1) {
    if (game_isMultiplayer()) {
        actor_setModelKeepAnimCtrl(this, D_80801FF0_chmonsterinterior[arg1], *(u16 *)((u8 *)this->marker + 0x16));
    } else {
        actor_setModelKeepAnimCtrl(this, D_80801FE8_chmonsterinterior[arg1], *(u16 *)((u8 *)this->marker + 0x16));
    }
}

typedef struct {
    s32 unk0;
} Struct_chmonsterinterior_Score;

void func_800FC6B0(s32);
void func_800FDC28(s32, s32);
s32 func_800D2054(s32, s32, s32);

s32 chmonsterinterior_getResultDialog(Actor *actor, s32 *arg1) {
    s32 text;
    s32 score;
    s32 pad34;
    s32 newRecord;
    s32 pad2C;
    s32 won;
    s32 spawned;
    s32 replay;
    s32 result;

    score = ((Struct_chmonsterinterior_Score *) actor_getAdditionalMem(actor, 0))->unk0;
    spawned = collectable_isSpawned(0x2E, 1);
    replay = game_isReplayMinigame();
    result = func_800D2054(0, 0x85, score);
    newRecord = result == 1 && (spawned || replay);
    func_800FDC28(0, won = (score >= 75) != 0 && !spawned && !replay);
    func_800FC6B0((won || newRecord) ? 0x16 : 0x17);
    *arg1 = 6;
    if (won) {
        text = 0x17FA;
    } else if (newRecord) {
        text = 0x17F7;
    } else if (!game_isReplayMinigame()) {
        if (spawned) {
            if (!result) {
                text = 0x1809;
            } else {
                text = 0x1808;
            }
        } else {
            text = 0x1807;
        }
    } else {
        text = 0xCEB;
        *arg1 = 0x46;
    }
    return text;
}

void _subaddiemulti_warpPlayersToProps(s32);

void chmonsterinterior_actor455_init(Actor *this) {
    s32 *mem;

    mem = (s32 *)actor_getAdditionalMem(this, 0);
    _subaddiemulti_warpPlayersToProps(0xA);
    this->unk6C_0 = 5;
    _sumultiscore_init(&mem[0xA]);
    _sumultiscore_addEntryType(&mem[0xA], 8, 0, 1);
}

void func_80101FDC(Actor*, u32);
void _susubgame_setPlayerViews(Actor*, s32, s32, s32, s32);

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    u8 unk10[0x18];
    s32 unk28;
} Struct_chmonsterinterior_E0C;

#include "gameflags.h"
s32 gctransitionDll_isMapTransitionActive();
s32 flag_getValue(GameFlag index);
s32 _subaddiefind_countActorsByPropId(s32);
s32 _gcstatusDll_getPlayerCount(void);
u32 character_getActiveIndex(void);
void hud_setItemValue(u32, u32, u32);
s32 meter_isEmpty(s32);
void character_setControlStateWithPosition(s32, s32, f32 *);
s32 character_checkInterruptWithFloat(s32, s32, f32);
f32 rand_f(void);
f32 rand_fBounded(f32, f32);
s32 timer_countDownRepeating(f32 *, f32);
void func_80108B04(Actor *, u32);
s32 _subaddiedialog_show(ActorMarker *, u32, u32, f32 *, u32);
s32 collectable_isCollected(s32, s32);
void _sumultiscore_update(void *);
void chmonsterinterior_finishMinigame(Actor *);

void chmonsterinterior_actor455_update(Actor *actor) {
    Struct_chmonsterinterior_E0C *mem = (Struct_chmonsterinterior_E0C *) actor_getAdditionalMem(actor, 0);
    f32 temp;
    s32 kind;
    s32 count2;
    s32 count;

    _sumultiscore_update(&mem->unk28);
    count2 = actor->unk70_10;
    switch (count2) {
        case 1:
            if (!gctransitionDll_isMapTransitionActive() && !flag_getValue(FLAG2_6AD_CURRENTLY_SHOWING_INTROTEXT)) {
                _subaddiedialog_show(actor->marker, 0xCEC, 7, NULL, 0xB3);
                func_80101FDC(actor, 2);
            }
            break;
        case 3:
            if (meter_isEmpty(actor->unk6C_0)) {
                chmonsterinterior_finishMinigame(actor);
                break;
            }
            count = _subaddiefind_countActorsByPropId(0x453);
            count2 = _subaddiefind_countActorsByPropId(0x452);
            if (_subaddiefind_countActorsByPropId(0x454) + count2 + count < 5) {
                if (timer_countDownRepeating(&actor->unk58, rand_fBounded(0.5f, 1.0f) / _gcstatusDll_getPlayerCount())) {
                    temp = rand_f();
                    if (temp < 0.25f) {
                        kind = 0;
                    } else if (temp < 0.6f) {
                        kind = 1;
                    } else {
                        kind = 2;
                    }
                    func_80108B04(actor, kind);
                }
            }
            break;
        case 4:
            if (_susubgame_arePlayersMotionless()) {
                _susubgame_setPlayerViews(actor, mem->unk10, 5, 1, 0);
                _subaddiedialog_show(actor->marker, mem->unk8, mem->unkC, NULL, 0xB3);
                func_80101FDC(actor, 5);
            }
            break;
    }
}

void chmonsterinterior_actor455_draw(s32 arg0, s32 arg1) {
    _sumultiscore_drawEntries(actor_getAdditionalMem(arg0, 0) + 0x28, arg1, 1);
}

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chmonsterinterior_arg2;

void chmonsterinterior_setReplayState(Actor *, s32, s32);
s32 chmonsterinterior_getPlacement(s32, s32, s32);

s32 chmonsterinterior_actor455_eventHandler(Actor *actor, ActorEventId event, s32 arg2) {
    Struct_chmonsterinterior_arg2 *text = (Struct_chmonsterinterior_arg2 *)&arg2;

    switch (event) {
        case 0x2E:
            chmonsterinterior_setReplayState(actor, text->unk0, text->unk2);
            break;
        case 0x30:
            return chmonsterinterior_getPlacement((s32)actor, text->unk0, text->unk2);
        case 0x3D:
            chmonsterinterior_spawnMonster(actor, arg2);
            break;
        case 0x95:
            _subaddiemulti_setPlayerControlPosition(0, 0);
            mapModel_setSectionState(0, 0, 0);
            mapModel_setSectionState(1, 0, 0);
            break;
        default:
            return 0;
    }
    return 1;
}

void chmonsterinterior_setReplayState(Actor *this, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0xCEC:
            chmonsterinterior_startMinigame(this);
            break;
        case 0x17F8:
        case 0x17F9:
            _subaddiemulti_resetPlayerControlState(this);
            func_80101FDC(this, 6);
            _gcfrontend_resetCurrentAction();
            break;
    }
}

s32 chmonsterinterior_getPlacement(s32 arg0, s32 arg1, s32 arg2) {
    if (arg1 == 0x17F8) {
        return (*(s32 *)((s8 *)(actor_getAdditionalMem(arg0, 0)) + 0x4)) + 1;
    }
    return 0;
}

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    u8 unk10[0x18];
    s32 unk28;
} Struct_chmonsterinterior_11BC;

s32 _gcstatusDll_getPlayerCount(void);
s32 _sumultiscore_getValue(void *, s32, s32);
void _sumultiscore_setTimer(void *, s32, s32, f32);
void jiggyscore_setPlayerScore(s32, s32);
void func_800FC6B0(s32);

void chmonsterinterior_finishMinigame(Actor *actor) {
    Struct_chmonsterinterior_11BC *mem;
    s32 scores[8];
    s32 best;
    s32 i;
    s32 j;
    s32 k;
    s32 temp;
    s32 text;

    mem = (Struct_chmonsterinterior_11BC *) actor_getAdditionalMem(actor, 0);
    best = -1;
    for (i = 0; i < _gcstatusDll_getPlayerCount(); i++) {
        scores[i] = _sumultiscore_getValue(&mem->unk28, i, 8);
        if (best < scores[i]) {
            best = scores[i];
        }
        jiggyscore_setPlayerScore(i, scores[i]);
    }
    for (i = 0; i < _gcstatusDll_getPlayerCount(); i++) {
        if (best == scores[i]) {
            _sumultiscore_setTimer(&mem->unk28, i, 8, 3.0f);
        }
    }
    for (j = 1; j < _gcstatusDll_getPlayerCount(); j++) {
        for (k = j; k > 0 && scores[k - 1] < scores[k]; k--) {
            temp = scores[k];
            scores[k] = scores[k - 1];
            scores[k - 1] = temp;
        }
    }
    func_800FC6B0(0x16);
    if (scores[0] != scores[1]) {
        for (k = 0; _sumultiscore_getValue(&mem->unk28, k, 8) != scores[0]; k++) {
        }
        mem->unk4 = k;
        text = 0x17F8;
    } else {
        text = 0x17F9;
    }
    _subaddiemulti_setPlayerControlPosition(0, 0);
    func_80101FDC(actor, 4);
    mem->unk8 = text;
    mem->unkC = 6;
}

f32 chmonsterinterior_getJumpHeight(s32, void *);
f32 chmonsterinterior_getJumpTimer(s32);
void actor_setCollisionScale(Actor *, f32);
void sfxsource_playPooled(s32, s32, f32[3], s32 *);
void _subaddierouteDll_initSearchResult(Actor *, void *, f32 *);
void _subaddierouteDll_cacheRouteNodes(Actor *);
s32 _subaddieDll_updateActorSurface(Actor *);
void actor_setScale(Actor *, f32);
f32 rand_fBounded(f32, f32);

typedef struct {
    u8 pad0[0xC];
    s32 unkC;
    u8 pad10[0x18];
    u8 unk28[1];
} Struct_chmonsterinterior_13D0;

void chmonsterinterior_initMonster(Actor *this) {
    Struct_chmonsterinterior_13D0 *local = (Struct_chmonsterinterior_13D0 *)actor_getAdditionalMem(this, 0);
    s32 type = this->actorData[5];

    actor_setCollisionScale(this, 0.3f);
    local->unkC = 0;
    this->position[1] -= 250.0f;
    this->actorDataf[4] = 0.6f;
    this->actorDataf[6] = chmonsterinterior_getJumpHeight(type, local->unk28);
    this->unk58 = chmonsterinterior_getJumpTimer(type);
    actor_setScale(this, rand_fBounded(0.6f, 0.8f));
    _subaddieDll_updateActorSurface(this);
    _subaddierouteDll_initSearchResult(this, local, this->position);
    _subaddierouteDll_cacheRouteNodes(this);
    if (this->unk64_19) {
        this->unk64_24 = FALSE;
        this->unk58 = 5.5f;
    }
    sfxsource_playPooled(4, this->unk70_0, this->position, D_8080201C_chmonsterinterior);
}

typedef struct {
    u8 pad0[6];
    u16 unk6;
    u8 pad8[4];
    s32 unkC;
    u8 pad10[0x18];
    f32 unk28;
} Struct_chmonsterinterior_14E8;

f32 time_getDelta(void);
s32 actor_disableCollision(Actor *);
void _subaddiefade_startFadeOut(Actor *);
s32 chmonsterinterior_lowerMonster(Actor *);
s32 chmonsterinterior_raiseMonster(Actor *);
void player_setClimbParams(Actor *, f32 *, f32);
f32 _subaddiejoy_updateStickMovement(Actor *, f32 *, s32);
void func_80102BF8(Actor *, f32, f32, f32);
void actor_moveWithScale(Actor *, u32, f32);
s32 _subaddierouteDll_isUpdateFrame(Actor *);
void _subaddierouteDll_updateIdealYaw(Actor *, void *, s32, f32, f32, f32);
void _subaddierouteDll_updateRandomYaw(Actor *, void *, s32, u32, f32, s32, s32);
s32 _subaddierouteDll_findOpenRouteDirection(Actor *, void *, f32, f32, f32, s32);
f32 ml_moveTowards_f(f32, f32, f32);
s32 actor_updateMovement(Actor *, s32);
s32 timer_reachedZero(f32 *);
f32 ml_map_f(f32, f32, f32, f32, f32);
void actor_mark_delete(Actor *);

void chmonsterinterior_updateMonster(Actor *actor) {
    Struct_chmonsterinterior_14E8 *mem = (Struct_chmonsterinterior_14E8 *) actor_getAdditionalMem(actor, 0);
    f32 delta = time_getDelta();
    f32 speed;

    if (actor->unk70_10 != 4 && meter_isEmpty(actor->unk6C_0) && !actor->unk64_19) {
        actor_disableCollision(actor);
        func_80101FDC(actor, 4);
        _subaddiefade_startFadeOut(actor);
    }
    switch (actor->unk70_10) {
        case 1:
            if (chmonsterinterior_lowerMonster(actor)) {
                func_80101FDC(actor, 2);
            }
            break;
        case 2:
            player_setClimbParams(actor, actor->position, 1.0f);
            if (actor->unk64_29) {
                speed = _subaddiejoy_updateStickMovement(actor, &actor->unk54, 3);
                actor->actorDataf[3] = mem->unk28 * 1.4f;
                func_80102BF8(actor, 0.2f, 8.0f, 600.0f);
                actor_moveWithScale(actor, 0x200025, speed);
            } else {
                if (_subaddierouteDll_isUpdateFrame(actor)) {
                    _subaddierouteDll_findOpenRouteDirection(actor, mem, actor->rotation[1], actor->unk54, 400.0f, 0x4802);
                    mem->unkC = mem->unk6;
                }
                _subaddierouteDll_updateRandomYaw(actor, mem, mem->unkC, 0x3F, 0.4f, 0x14, 0x28);
                _subaddierouteDll_updateIdealYaw(actor, mem, mem->unkC, 0.2f, 4.0f, 200.0f);
                actor->actorDataf[3] = ml_moveTowards_f(actor->actorDataf[3], actor->actorDataf[6], delta * 800.0f);
                if (!actor->unk64_19) {
                    actor_updateMovement(actor, 0x325);
                }
            }
            if (timer_reachedZero(&actor->unk58)) {
                func_80101FDC(actor, 3);
                actor->actorDataf[4] = 0.6f;
                actor->unk64_24 = FALSE;
            }
            break;
        case 3:
            if (!actor->unk64_19 && ml_map_f(actor->actorDataf[4], 0.0f, 0.6f, 1.0f, 0.0f) > 0.3f) {
                sfxsource_playPooled(5, actor->unk70_0, actor->position, D_80802030_chmonsterinterior);
                actor->unk64_19 = TRUE;
            }
            if (chmonsterinterior_raiseMonster(actor)) {
                actor_mark_delete(actor);
            }
            break;
        case 4:
            break;
    }
}

void func_808017E8_chmonsterinterior(s32 arg0) 
{
}

void event_setPointerArg(void *);
s32 actor_preDraw(Actor *);
void actor_startAnimation(s32);
void actor_stopAnimation(s32);
void actor_updateAnimation(Actor *, s32, s32);
void chmonsterinterior_collectMonster(Actor *, s32);

s32 chmonsterinterior_handleMonsterEvent(Actor *actor, s32 event, s32 arg2) {
    void *unused = &arg2;
    s32 temp;

    switch (event) {
    case 0x40:
        chmonsterinterior_collectMonster(actor, arg2);
        return 1;
    case 0x99:
        event_setPointerArg(actor->unk64_20 ? NULL : D_80801E58_chmonsterinterior);
        return 1;
    case 0x1F:
        temp = arg2;
        if (actor->unk64_20) {
            actor_updateAnimation(actor, actor->unk6C_9 - 0x44B, temp);
        } else {
            actor_preDraw(actor);
        }
        return 1;
    case 0x29:
        if (actor->unk64_20) {
            actor_startAnimation(actor->unk6C_9 - 0x44B);
        }
        break;
    case 0x2A:
        if (actor->unk64_20) {
            actor_stopAnimation(actor->unk6C_9 - 0x44B);
        }
        break;
    default:
        return 0;
    }
    return 1;
}

Actor* actorList_getFromMarker(ActorMarker *);
s32 func_800B53A4(s32);
void actor_getCenterPosition(Actor*, f32*);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
void particleEmitter_emitN(s32, s32);
void actor_mark_delete(Actor*);
s32 event_sendToActorByMarker(ActorMarker*, s32, s32);

typedef struct {
    s32 unk0;
    u8 pad4[0x24];
    s32 unk28;
} Struct_chmonsterinterior_1930;

void _chscorepoints_queueSpawn(s32, s32, f32[3], s32);
s32 _subaddiemulti_getPlayerIndex(s32);
void _sumultiscore_addValue(void *, s32, s32, s32);
void func_800BA670(s32, s16);

void chmonsterinterior_collectMonster(Actor *actor, s32 arg1) {
    Actor *parent;
    Struct_chmonsterinterior_1930 *mem;
    s32 count;
    s32 emitter;
    s32 player;
    f32 sp38[3];
    f32 sp2C[3];

    parent = actorList_getFromMarker(actor->unk3C);
    mem = actor_getAdditionalMem(parent, 0);
    if (game_isMultiplayer()) {
        count = 2;
    } else {
        count = rand_iBounded(6, 8);
    }
    emitter = func_800B53A4(count);
    player = _subaddiemulti_getPlayerIndex(arg1);
    actor_getCenterPosition(actor, sp38);
    func_800BABB8(emitter, sp38, sp38, 1.0f, D_80802044_chmonsterinterior);
    func_800BA670(emitter, D_8080208C_chmonsterinterior[actor->actorData[5]]);
    particleEmitter_emitN(emitter, count);
    if (game_isMultiplayer()) {
        _sumultiscore_addValue(&mem->unk28, player, 8, D_80801E50_chmonsterinterior[actor->actorData[5]]);
    } else {
        mem->unk0 += D_80801E50_chmonsterinterior[actor->actorData[5]];
    }
    sfxsource_playPooled(1, actor->unk70_0, sp38, D_8080207C_chmonsterinterior);
    actor_getCenterPosition(actor, sp2C);
    _chscorepoints_queueSpawn(D_80801E50_chmonsterinterior[actor->actorData[5]], player, sp2C, 1);
    actor_mark_delete(actor);
    if (((ActorMarker *) arg1)->unk18_16) {
        event_sendToActorByMarker((ActorMarker *) arg1, 0x98, 0);
    }
}

f32 chmonsterinterior_getJumpHeight(s32 type, void *out) {
    switch (type) {
        case 0:
            *(f32 *)out = 600.0f;
            return rand_fBounded(500.0f, 600.0f);
        case 1:
            *(f32 *)out = 450.0f;
            return rand_fBounded(350.0f, 450.0f);
        case 2:
            *(f32 *)out = 300.0f;
            return rand_fBounded(200.0f, 300.0f);
        default:
            return -1.0f;
    }
}

f32 chmonsterinterior_getJumpTimer(s32 arg0)
{
  switch (arg0)
  {
    case 0:
      return rand_fBounded(2.5f, 3.0f);

    case 1:
      return rand_fBounded(3.0f, 3.5f);

    case 2:
      return rand_fBounded(3.5f, 4.5f);

    default:
      return -1.0f;

  }

}

f32 ml_mapEaseInOut_f(f32, f32, f32, f32, f32);

s32 chmonsterinterior_lowerMonster(Actor *actor) {
    s32 done = timer_reachedZero(&actor->actorDataf[4]);
    actor->position[1] = ml_mapEaseInOut_f(actor->actorDataf[4], 0.0f, 0.6f, 0.0f, -250.0f);
    return done;
}

s32 chmonsterinterior_raiseMonster(Actor *actor) {
    s32 done = timer_reachedZero(&actor->actorDataf[4]);

    actor->position[1] = ml_mapEaseInOut_f(actor->actorDataf[4], 0.0f, 0.6f, -250.0f, 0.0f);
    return done;
}
