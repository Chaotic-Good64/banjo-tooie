#include "common.h"

void flag_setValueFalse(s32);
void chballoonburst_playPopEffects(Actor *);
s32 sfxsource_playPooled(s32, s32, f32 *, s32 *);
s32 chballoonburst_spawnBurstParticles(Actor *);
void chballoonburst_spawnAssetParticles(Actor *, s32, s32);
s32 chballoonburst_spawnExtraParticles(Actor *);



typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chballoonburst_arg2;

void chballoonburst_actor34F_update(Actor *arg0);
void func_80105834(Actor *);
void func_8010A730(Actor *, GraphicsBuffers *);
void chballoonburst_stopGame(Actor *);
void chballoonburst_actor34F_init(Actor *);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chballoonburst_actor34F_eventHandler(Actor *actor, s32 arg1, s32 arg2);
void chballoonburst_actor44C_update(Actor *actor);
void chballoonburst_actor44C_draw(s32 arg0, s32 arg1);
void chballoonburst_actor44C_init(Actor *);
s32 chballoonburst_actor44C_eventHandler(Actor *this, s32 arg1, Struct_chballoonburst_arg2 arg2);
void chballoonburst_actor350_update(Actor *actor);
void actor_drawWithOnscreenEvent(Actor *, GraphicsBuffers *);
void *func_80108ED0();
void chballoonburst_actor350_init(Actor *);
s32 chballoonburst_actor350_eventHandler(Actor *arg0, s32 arg1, s32 arg2);

ActorData D_80801C40_chballoonburst = {
    /*0x0*/ 0x2B1,
    /*0x2*/ 0x34F,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chballoonburst_actor34F_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x40,
    /*0x26*/ 0,
    /*0x28*/ chballoonburst_stopGame,
    /*0x2C*/ NULL,
    /*0x30*/ 0x54C,
    /*0x32*/ 0,
    /*0x34*/ chballoonburst_actor34F_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x602,
    /*0x40*/ chballoonburst_actor34F_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80801C88_chballoonburst = {
    /*0x0*/ 0x2B1,
    /*0x2*/ 0x44C,
    /*0x4*/ 0xFFFF,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chballoonburst_actor44C_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chballoonburst_actor44C_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x40,
    /*0x26*/ 0x400,
    /*0x28*/ chballoonburst_stopGame,
    /*0x2C*/ NULL,
    /*0x30*/ 0x54C,
    /*0x32*/ 0,
    /*0x34*/ chballoonburst_actor44C_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x402,
    /*0x40*/ chballoonburst_actor44C_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80801CD0_chballoonburst = {
    /*0x0*/ 0x2B2,
    /*0x2*/ 0x350,
    /*0x4*/ 0xFFFF,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chballoonburst_actor350_update,
    /*0x10*/ func_80105834,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x4,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chballoonburst_actor350_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8020,
    /*0x3E*/ 0x80,
    /*0x40*/ chballoonburst_actor350_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80801D18_chballoonburst[4] = { 0x001304FB, 0x00180001, 0x07D01388, 0x00000000 };

s32 D_80801D28_chballoonburst[13] = {
    0x0113001D, 0x09E20016, 0x10000015, 0x000000B3, 0x002B0133, 0x01990022, 0x004C0059, 0x00260033,
    0x000E000A, 0x0014002D, 0x04B005DC, 0x001BFF9C, 0xFF380000,
};

s32 D_80801D5C_chballoonburst[15] = {
    0x01130016, 0x10000015, 0x000000CC, 0x002B0133, 0x01990022, 0x01000100, 0x00660099, 0x000E000A,
    0x0014002D, 0x04B005DC, 0x001BFF9C, 0xFF380027, 0x00C800C8, 0x01900190, 0x00000000,
};

s32 D_80801D98_chballoonburst[9] = {
    0x001D09DD, 0x002B0200, 0x02800022, 0x03000380, 0x08000A00, 0x00150000, 0x00260019, 0x00000007,
    0x00000000,
};

s32 D_80801DBC_chballoonburst[13] = {
    0x0113001D, 0x09E5001B, 0x00C80320, 0x000B0078, 0x008C0064, 0x00000023, 0x0099002B, 0x01330166,
    0x00150000, 0x008C0016, 0x1200001E, 0xFFB0FFB0, 0x00000000,
};

s32 D_80801DF0_chballoonburst[3] = { 0x001303ED, 0x000103E8, 0x09C40000 };
s32 D_80801DFC_chballoonburst[7] = { 0x001304FD, 0x000D00F3, 0x010C0015, 0x00000133, 0x00330001, 0x03E809C4, 0x00000000 };

ActorData* chballoonburst_actor34F_getActorData()
{
    return &D_80801C40_chballoonburst;
}

ActorData* chballoonburst_actor44C_getActorData()
{
    return &D_80801C88_chballoonburst;
}

ActorData* chballoonburst_actor350_getActorData()
{
    return &D_80801CD0_chballoonburst;
}

void chballoonburst_actor34F_init(Actor *arg0) {
    void *mem = actor_getAdditionalMem(arg0, 0);
    flag_setValueFalse(0);
    flag_setValueFalse(3);
    flag_setValueFalse(2);
    flag_setValueFalse(1);
    *(u16 *)((u8 *)arg0 + 0x6E) &= 0xFE00;
    *(s32 *)((u8 *)mem + 0xC) = 0;
    _susubgame_init(arg0, (u8 *)mem + 0x18, 0);
    _susubgame_disableMeter(0);
}

void func_800D24E8(s32,s32,s32);
s32 timer_countDownRepeating(f32*, f32);
f32 rand_fBounded(f32, f32);
void func_80108B04(Actor*, u32);
s32 meter_isEmpty(s32);
void character_setControlStateWithPosition(s32, s32, f32*);
u32 character_getActiveIndex(void);
s32 character_checkInterruptWithFloat(s32, s32, f32);
void func_80101FDC(s32, s32);
void _susubgame_setPlayerViews(Actor*, s32, s32, s32, s32);
s32 _subaddiedialog_show(ActorMarker*, u32, u32, f32*, u32);

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8[2];
    s32 unk10;
    s32 unk14;
    s32 unk18;
} Struct_chballoonburst_98;

s32 chballoonburst_getRoundResult(Actor *, s32 *);

void chballoonburst_actor34F_update(Actor *arg0) {
    Struct_chballoonburst_98 *mem = (Struct_chballoonburst_98 *) actor_getAdditionalMem(arg0, 0);

    switch (arg0->unk70_10) {
        case 1:
        case 2:
            break;
        case 3:
            func_800D24E8(0xC1, mem->unk4, 0);
            if (timer_countDownRepeating(&arg0->unk58, rand_fBounded(0.5f, 1.0f))) {
                func_80108B04(arg0, -1);
            }
            if (meter_isEmpty(arg0->unk6C_0)) {
                mem->unk10 = chballoonburst_getRoundResult(arg0, &mem->unk14);
                character_setControlStateWithPosition(character_getActiveIndex(), 2, 0);
                character_checkInterruptWithFloat(character_getActiveIndex(), 0x5F, 0.0f);
                func_80101FDC((s32) arg0, 4);
            }
            break;
        case 4:
            if (_susubgame_arePlayersMotionless()) {
                _susubgame_setPlayerViews(arg0, &mem->unk18, 5, 1, 0);
                func_80101FDC((s32) arg0, 5);
                _subaddiedialog_show(arg0->marker, mem->unk10, mem->unk14, 0, 0x22);
            }
            break;
        case 5:
        case 6:
            break;
    }
}

s32 game_isReplayMinigame();
typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chballoonburst_Text;

void character_setControlState(s32, s32);
Actor *actorList_getFromMarker(ActorMarker *);
void chballoonburst_handleResultDialogue(Actor *, s32, s32);
void chballoonburst_handleFlagEvent();
s32 chballoonburst_getDialogScore();
void chballoonburst_startGame(Actor *);
void chballoonburst_spawnBalloon(Actor *, s32);

s32 chballoonburst_actor34F_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    Struct_chballoonburst_98 *mem = (Struct_chballoonburst_98 *) actor_getAdditionalMem(actor, 0);

    switch (arg1) {
        default:
            return 0;
        case 0x2E:
            chballoonburst_handleResultDialogue(actor, ((Struct_chballoonburst_Text *) &arg2)->unk0, ((Struct_chballoonburst_Text *) &arg2)->unk2);
            break;
        case 0x2F:
            chballoonburst_handleFlagEvent(actor, ((Struct_chballoonburst_Text *) &arg2)->unk0, ((Struct_chballoonburst_Text *) &arg2)->unk2);
            break;
        case 0x30:
            return chballoonburst_getDialogScore(actor, ((Struct_chballoonburst_Text *) &arg2)->unk0, ((Struct_chballoonburst_Text *) &arg2)->unk2);
        case 0x3D:
            chballoonburst_spawnBalloon(actor, arg2);
            break;
        case 0xE:
            if (arg2 == 4 && actor->unk3C) {
                _capod_entrypoint_19(actorList_getFromMarker(actor->unk3C)->position);
            }
            return 3;
        case 0x32:
            _subaddiedialog_show(actor->marker, game_isReplayMinigame() ? 0x1118 : 0x10BE, 0x46, NULL, 0x22);
            character_setControlState(character_getActiveIndex(), 2);
            break;
        case 0x57:
            return _susubgame_handleDialogCamera(actor, &mem->unk18, arg2 & 0xFFFF, (arg2 & 0xFFFF0000) >> 16);
        case 0x95:
            chballoonburst_startGame(actor);
            break;
    }
    return 1;
}

#include "gameflags.h"

void flag_setValueTrue(s32);
void _plcamera_resetBehindCharacter(s32);
void _gcfrontend_markEntryComplete(s32);
s32 game_isReplayMinigame();
void _gcfrontend_resetAction();
u32 _gcgoto_warpToMap(u32, u32);
void _susubgame_stopCameras(Actor*, void*);
void _glcutDll_startCutscene(s32, u32);
void character_popControlFlags(s32);
s32 character_checkInterruptWithValue(s32, s32, s32);
void character_setControlState(s32, s32);
s32 _gcfrontend_resetCurrentAction();
void chballoonburst_resetRoundControls(Actor *, s32);

void chballoonburst_handleResultDialogue(Actor *actor, s32 arg1, s32 arg2) {
    Struct_chballoonburst_98 *mem = (Struct_chballoonburst_98 *) actor_getAdditionalMem(actor, 0);
    s32 index;

    switch (arg1) {
        case 0x10BE:
        case 0x1118:
            if (arg2 > 0) {
                flag_setValueTrue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG);
                _subaddiedialog_show(actor->marker, 0x10BF, 0x44, NULL, 0x22);
                func_80108B04(actor, 0);
            } else {
                _plcamera_resetBehindCharacter(character_getActiveIndex());
                _susubgame_setPlayerViews(actor, (s32) &mem->unk18, 5, 1, 0);
                _subaddiedialog_show(actor->marker, 0xCEC, 7, NULL, 0x22);
            }
            _gcfrontend_markEntryComplete(0x68);
            break;
        case 0x10BF:
            _susubgame_setPlayerViews(actor, (s32) &mem->unk18, 5, 1, 0);
            _subaddiedialog_show(actor->marker, 0xCEC, 7, NULL, 0x22);
            break;
        case 0x10C0:
        case 0x10F8:
        case 0x10F9:
        case 0x10FA:
            _subaddiedialog_show(actor->marker, 0xCEB, 0x46, NULL, 0x22);
            break;
        case 0xCEB:
            index = character_getActiveIndex();
            character_setControlState(index, 0);
            func_80101FDC((s32) actor, 6);
            if (game_isReplayMinigame()) {
                if (arg2 > 0) {
                    _gcfrontend_resetAction();
                } else {
                    _gcfrontend_resetCurrentAction();
                }
            } else {
                if (arg2 > 0) {
                    _gcgoto_warpToMap(0xE4, 1);
                } else {
                    character_popControlFlags(index);
                    _susubgame_stopCameras(actor, &mem->unk18);
                }
                character_checkInterruptWithValue(index, 0x5D, 0);
            }
            break;
        case 0xCEC:
            _susubgame_stopCameras(actor, &mem->unk18);
            chballoonburst_resetRoundControls(actor, 0);
            break;
        case 0x10D2:
            _susubgame_stopCameras(actor, &mem->unk18);
            character_setControlState(character_getActiveIndex(), 0);
            _glcutDll_startCutscene(0xE1, 0x22);
            break;
    }
}

s32 chballoonburst_getDialogScore(Actor *this, s32 textId, s32 useScore) {
    switch (textId) {
        case 0x10BE:
            return useScore == 0 ? this->unk74_7 : 50;
        case 0x10C0:
        case 0x10F9:
            return func_800D211C(0x80);
        case 0x1118:
            return useScore == 0 ? this->unk74_7 : func_800D211C(0x80);
    }
    return 0;
}

void chballoonburst_handleFlagEvent(Actor *arg0, s32 arg1, s32 arg2)
{
  switch (arg2)
  {
    case 1:
      func_80108B04(arg0, 1U);
      flag_setValueTrue(FLAG0_003_UNK);
      return;

    case 2:
      func_80108B04(arg0, 2U);
      flag_setValueTrue(FLAG0_002_UNK);
      return;

    case 3:
      flag_setValueTrue(FLAG0_001_STATE_CANARY_MARY_CAGE_BROKEN);
      arg0->unk3C = NULL;
      return;

  }

}

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
} Struct_chballoonburst_790;

u32 character_getActiveIndex(void);
void mapModel_setAppendageVisibility(s32, s32);
void character_pushControlFlags(s32, u32);
s32 character_checkInterruptWithValue(s32, s32, s32);
void character_setControlState(s32, s32);
void character_setControlStateWithPosition(s32, s32, f32 *);
void func_80101FDC(s32, s32);

void chballoonburst_startGame(Actor *arg0) {
    Struct_chballoonburst_790 *mem;
    s32 character;

    mem = (Struct_chballoonburst_790 *)actor_getAdditionalMem(arg0, 0);
    character = character_getActiveIndex();
    mapModel_setAppendageVisibility(1, 1);
    mapModel_setAppendageVisibility(2, 0);
    character_pushControlFlags(character, 0x77);
    if (arg0->unk70_10 == 1) {
        if (_susubgame_movePlayerToMarker(arg0, 2, 0x320, 0x1AE)) {
            _chintrotext_showPending(1);
            _susubgame_switchPlayerToUcam(arg0, &mem->unk18, 0, 0x20, 0);
        } else {
            _susubgame_setPlayerViews(arg0, &mem->unk18, 5, 1, 0);
            _subaddiedialog_show(arg0->marker, 0xCEC, 5, NULL, 0x22);
            character_setControlState(character, 2);
        }
        character_checkInterruptWithValue(character, 0x5D, 1);
        func_80101FDC((s32)arg0, 2);
    } else {
        character_setControlStateWithPosition(character, 2, NULL);
        _susubgame_setPlayerViews(arg0, &mem->unk18, 5, 1, 0);
        _subaddiedialog_show(arg0->marker, 0xCEB, 0x46, NULL, 0x22);
    }
}

s32 meter_isActive(s32);
void func_800CE88C(s32, s32);
s32 _susubgame_getState(Actor *, void *);
void chballoonburst_stopGame(Actor *arg0) {
    void *mem = actor_getAdditionalMem(arg0, 0);
    if (meter_isActive(arg0->unk6C_0) != 0) func_800CE88C(arg0->unk6C_0, 0);
    if (_susubgame_getState(arg0, (u8 *)mem + 0x18) != 0) _susubgame_stopCameras(arg0, (u8 *)mem + 0x18);
}

s32 _subaddiemulti_resetPlayerControlState();
void func_800D2770(s32, s32);
void func_800CE8D8(s32, f32, s32);
void func_800CE88C(s32, s32);
s32 character_checkInterrupt(s32, u32);
s32 _gcstatusDll_getPlayerCount(void);
void func_800FDC28();

void chballoonburst_resetRoundControls(Actor *actor, s32 arg1) {
    s32 i;

    _subaddiemulti_resetPlayerControlState();
    func_80101FDC((s32) actor, 3);
    func_800D2770(0xC1, 0);
    func_800CE8D8(actor->unk6C_0, actor->unk74_7, actor->unk74_7);
    func_800CE88C(actor->unk6C_0, 1);
    flag_setValueFalse(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG);
    flag_setValueFalse(FLAG0_003_UNK);
    flag_setValueFalse(FLAG0_002_UNK);
    flag_setValueFalse(FLAG0_001_STATE_CANARY_MARY_CAGE_BROKEN);
    func_800FDC28(0xC);
    for (i = 0; i < _gcstatusDll_getPlayerCount(); i++) {
        character_checkInterrupt(i, 0x69);
        character_checkInterruptWithFloat(i, 0x5F, -1.0f);
    }
}

typedef struct {
    s32 unk0;
    s32 unk4;
} Struct_chballoonburst_Score;

void func_800FC6B0(s32);
void func_800FDC28(s32, s32);
s32 func_800D2054(s32, s32, s32);

s32 chballoonburst_getRoundResult(Actor *actor, s32 *arg1) {
    s32 text;
    s32 score;
    s32 pad34;
    s32 newRecord;
    s32 pad2C;
    s32 won;
    s32 spawned;
    s32 replay;
    s32 result;

    score = ((Struct_chballoonburst_Score *) actor_getAdditionalMem(actor, 0))->unk4;
    spawned = collectable_isSpawned(0x19, 1);
    replay = game_isReplayMinigame();
    result = func_800D2054(0, 0x80, score);
    newRecord = result == 1 && (spawned || replay);
    func_800FDC28(0, won = (score >= 50) != 0 && !spawned && !replay);
    func_800FC6B0((won || newRecord) ? 0x16 : 0x17);
    *arg1 = 6;
    if (won) {
        text = 0x10D2;
    } else if (newRecord) {
        text = 0x10C0;
    } else if (!game_isReplayMinigame()) {
        if (spawned) {
            if (!result) {
                text = 0x10FA;
            } else {
                text = 0x10F9;
            }
        } else {
            text = 0x10F8;
        }
    } else {
        text = 0xCEB;
        *arg1 = 0x46;
    }
    return text;
}

void ml_vec3f_copy(f32 dst[3], f32 src[3]);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);

#include "gameflags.h"

typedef struct {
    u8 pad0[0xC];
    s32 unkC;
    u8 pad10[8];
    s32 unk18;
} Struct_chballoonburst_BE8;

s32 flag_getValue(GameFlag index);
Actor *actorList_getFromMarker(ActorMarker *);
Actor *func_80108528(s32, f32 *, s32, Actor **);
f32 rand_f(void);
void func_80102424(Actor *, s32);
void actor_setModelKeepAnimCtrl(Actor *, s32, s32);
void chballoonburst_popBalloon(Actor *);

void chballoonburst_spawnBalloon(Actor *actor, s32 arg1) {
    f32 position[3];
    s32 pad;
    Struct_chballoonburst_BE8 *mem;
    Actor *child;
    s32 kind;
    s32 flag;
    f32 temp;

    mem = (Struct_chballoonburst_BE8 *) actor_getAdditionalMem(actor, 0);
    flag = flag_getValue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG);
    if (flag) {
        if (actor->unk3C) {
            ml_vec3f_copy(position, actorList_getFromMarker(actor->unk3C)->position);
        } else {
            ml_vec3f_assign_value(position, 1400.0f, 350.0f, -1400.0f);
        }
    } else {
        position[0] = rand_fBounded(-1800.0f, 1800.0f);
        position[1] = rand_fBounded(100.0f, 200.0f);
        position[2] = rand_fBounded(-1800.0f, 1800.0f);
    }
    child = func_80108528(0x350, position, rand_fBounded(0.0f, 360.0f), &actor);
    temp = rand_f();
    if (temp < 0.1666f) {
        kind = 0;
    } else if (temp < 0.5f) {
        kind = 1;
    } else {
        kind = 2;
    }
    if (arg1 != -1) {
        kind = arg1;
    }
    child->actorData[4] = 2 - kind;
    child->unk64_20 = !mem->unkC;
    switch (kind) {
        case 0:
            func_80102424(child, 4);
            actor_setModelKeepAnimCtrl(child, 0x78C, 0);
            child->unk54 = 350.0f;
            break;
        case 1:
            func_80102424(child, 3);
            actor_setModelKeepAnimCtrl(child, 0x78D, 0);
            child->unk54 = 300.0f;
            break;
        case 2:
            func_80102424(child, 2);
            actor_setModelKeepAnimCtrl(child, 0x796, 0);
            child->unk54 = 250.0f;
            break;
    }
    child->unk3C = actor->marker;
    child->unk6C_0 = actor->unk6C_0;
    child->unk64_19 = mem->unkC;
    if (flag) {
        child->unk54 = 50.0f;
        _susubgame_switchPlayerToUcam(actor, &mem->unk18, 4, 0xA0, 0);
        if (arg1 != -1 && actor->unk3C) {
            chballoonburst_popBalloon(actorList_getFromMarker(actor->unk3C));
        }
        actor->unk3C = child->marker;
    }
}

void chballoonburst_actor44C_init(Actor *arg0) {
    s32 *mem = (s32 *)actor_getAdditionalMem(arg0, 0);

    arg0->unk6C_0 = 5;
    mem[3] = 1;
    _subaddiemulti_warpPlayersToProps(0xA);
    _sumultiscore_init(&mem[0xC]);
    _sumultiscore_addEntryType(&mem[0xC], 6, 0, 1);
}

#include "gameflags.h"

s32 flag_getValue(GameFlag index);
s32 _gcstatusDll_getPlayerCount(void);
void _sumultiscore_update(void *);
s32 _subaddiefind_countActorsByPropId(s32);
s32 gctransitionDll_isMapTransitionActive();
void chballoonburst_finishRound(Actor *);

void chballoonburst_actor44C_update(Actor *actor) {
    Struct_chballoonburst_98 *mem = (Struct_chballoonburst_98 *) actor_getAdditionalMem(actor, 0);
    s32 pad;
    f32 temp;

    _sumultiscore_update((u8 *) mem + 0x30);
    switch (actor->unk70_10) {
        case 1:
            if (!gctransitionDll_isMapTransitionActive() && !flag_getValue(FLAG2_6AD_CURRENTLY_SHOWING_INTROTEXT)) {
                _subaddiedialog_show(actor->marker, 0xCEC, 7, NULL, 0x22);
                func_80101FDC((s32) actor, 2);
            }
            break;
        case 3:
            if (_subaddiefind_countActorsByPropId(0x350) < 8) {
                temp = rand_fBounded(0.5f, 1.0f);
                if (timer_countDownRepeating(&actor->unk58, temp / _gcstatusDll_getPlayerCount())) {
                    func_80108B04(actor, -1);
                }
            }
            if (meter_isEmpty(actor->unk6C_0)) {
                chballoonburst_finishRound(actor);
            }
            break;
        case 4:
            if (_susubgame_arePlayersMotionless()) {
                _susubgame_setPlayerViews(actor, (s32) &mem->unk18, 5, 1, 0);
                _subaddiedialog_show(actor->marker, mem->unk10, mem->unk14, NULL, 0x22);
                func_80101FDC((s32) actor, 5);
            }
            break;
    }
}


void chballoonburst_actor44C_draw(s32 arg0, s32 arg1) {
    _sumultiscore_drawEntries(actor_getAdditionalMem(arg0, 0) + 0x30, arg1, 1);
}

void chballoonburst_handleGameDialogue();
void chballoonburst_initGameMode();
s32 chballoonburst_getWinnerTextValue();

s32 chballoonburst_actor44C_eventHandler(Actor *this, s32 arg1, Struct_chballoonburst_arg2 arg2) {
    switch (arg1) {
        case 0x2E:
            chballoonburst_handleGameDialogue(this, arg2.unk0, arg2.unk2);
            break;
        case 0x30:
            return chballoonburst_getWinnerTextValue(this, arg2.unk0, arg2.unk2);
        case 0x3D:
            chballoonburst_spawnBalloon(this, -1);
            break;
        case 0x95:
            chballoonburst_initGameMode(this);
            break;
        default:
            return 0;
    }
    return 1;
}

s32 _gcfrontend_resetCurrentAction();                      /* extern */
s32 _gcstatusDll_getPlayerCount();                   /* extern */
s32 _subaddiemulti_resetPlayerControlState();                    /* extern */
s32 character_checkInterruptWithValue(s32, s32, s32);                         /* extern */
void func_80101FDC(s32, s32);                            /* extern */

void chballoonburst_handleGameDialogue(s32 arg0, s32 arg1, s32 arg2) {
    s32 var_s0;

    switch (arg1) {                                 /* irregular */
    case 0xCEC:
        chballoonburst_resetRoundControls((Actor *) arg0, 1);
        return;
    case 0x10CF:
    case 0x10D0:
        var_s0 = 0;
        if (_gcstatusDll_getPlayerCount() > 0) {
            do {
                character_checkInterruptWithValue(var_s0, 0x5D, 1);
                var_s0 += 1;
            } while (var_s0 < _gcstatusDll_getPlayerCount());
        }
        _subaddiemulti_resetPlayerControlState();
        func_80101FDC(arg0, 6);
        _gcfrontend_resetCurrentAction();
        return;
    }
}

s32 chballoonburst_getWinnerTextValue(s32 arg0, s32 arg1, s32 arg2) {
    if (arg1 == 0x10CF) {
        return (*(s32 *)((s8 *)(actor_getAdditionalMem(arg0, 0)) + 8)) + 1;
    }
    return 0;
}

typedef struct {
    u8 pad0[0x72];
    u16 unk72;
} Struct_ch_balloonburst_arg0;

void chballoonburst_initGameMode(Struct_ch_balloonburst_arg0 *arg0) {
    s32 var_s0;

    mapModel_setAppendageVisibility(1, 1);
    mapModel_setAppendageVisibility(2, 0);
    mapModel_setSectionState(0, 0, 0);
    if (((u32) arg0->unk72 >> 0xA) == 1) {
        _subaddiemulti_setPlayerControlPosition(2, 0);
    }
    var_s0 = 0;
    if (_gcstatusDll_getPlayerCount() > 0) {
        do {
            character_checkInterruptWithValue(var_s0, 0x5D, 1);
            character_pushControlFlags(var_s0, 0x77);
            var_s0 += 1;
        } while (var_s0 < _gcstatusDll_getPlayerCount());
    }
}

typedef struct {
    u8 pad0[8];
    s32 unk8;
    u8 padC[4];
    s32 unk10;
    s32 unk14;
    u8 pad18[0x18];
    s32 unk30;
} Struct_chballoonburst_1338;

s32 _gcstatusDll_getPlayerCount(void);
s32 _sumultiscore_getValue(void *, s32, s32);
void _sumultiscore_setTimer(void *, s32, s32, f32);
void jiggyscore_setPlayerScore(s32, s32);
void func_800FC6B0(s32);

void chballoonburst_finishRound(Actor *actor) {
    Struct_chballoonburst_1338 *mem;
    s32 scores[8];
    s32 best;
    s32 i;
    s32 j;
    s32 k;
    s32 temp;
    s32 text;

    mem = (Struct_chballoonburst_1338 *) actor_getAdditionalMem(actor, 0);
    best = -1;
    for (i = 0; i < _gcstatusDll_getPlayerCount(); i++) {
        scores[i] = _sumultiscore_getValue(&mem->unk30, i, 6);
        if (best < scores[i]) {
            best = scores[i];
        }
        jiggyscore_setPlayerScore(i, scores[i]);
    }
    for (i = 0; i < _gcstatusDll_getPlayerCount(); i++) {
        if (best == scores[i]) {
            _sumultiscore_setTimer(&mem->unk30, i, 6, 3.0f);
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
        for (k = 0; _sumultiscore_getValue(&mem->unk30, k, 6) != scores[0]; k++) {
        }
        mem->unk8 = k;
        text = 0x10CF;
    } else {
        text = 0x10D0;
    }
    _subaddiemulti_setPlayerControlPosition(0, 0);
    mem->unk10 = text;
    mem->unk14 = 6;
    func_80101FDC((s32) actor, 4);
}

s32 rand_percentChance(f32);
void actor_setDrawListBit(Actor *, s32);
void chballoonburst_playBurstEffects(Actor *);

void chballoonburst_actor350_init(Actor *arg0) {
    f32 multiplier;
    if (rand_percentChance(0.5f)) {
        multiplier = 1.0f;
    } else {
        multiplier = -1.0f;
    }
    arg0->unk50 = rand_fBounded(100.0f, 200.0f) * multiplier;
    _subaddiefade_startFadeIn(arg0);
    actor_setDrawListBit(arg0, 2);
    chballoonburst_playBurstEffects(arg0);
}

s32 actor_disableCollision(Actor*);
void actor_setDrawListBit(Actor*, s32);
void actor_mark_delete(Actor*);
f32 time_getDelta(void);
f32 ml_normalizeAngle_f(f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
void actor_setScale(Actor *, f32);
s32 _subaddiefade_getAlpha(Actor *);
s32 timer_reachedZero_dupe(f32 *);
void chballoonburst_popBalloon(Actor *);

void chballoonburst_actor350_update(Actor *actor) {
    f32 delta = time_getDelta();
    s32 sp38 = FALSE;
    s32 sp34 = flag_getValue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG);
    s32 sp30 = FALSE;
    s32 sp2C = TRUE;
    f32 scale;

    if (meter_isEmpty(actor->unk6C_0)) {
        actor_disableCollision(actor);
    }
    actor->rotation[1] = ml_normalizeAngle_f(actor->rotation[1] + actor->unk50 * delta);
    if (actor->position[1] < 2800.0f) {
        actor->position[1] += delta * actor->unk54;
    } else {
        sp38 = TRUE;
    }
    if (_subaddiefade_getAlpha(actor) == 0xFF) {
        actor_setDrawListBit(actor, 0);
    }
    switch (actor->unk70_10) {
        case 4:
            sp30 = flag_getValue(FLAG0_003_UNK);
            break;
        case 3:
            sp30 = flag_getValue(FLAG0_002_UNK);
            break;
        case 2:
            sp30 = flag_getValue(FLAG0_001_STATE_CANARY_MARY_CAGE_BROKEN);
            break;
        case 5:
            scale = ml_map_f(actor->unk58, 0.0f, 1.4f, 0.2f, 1.0f);
            sp2C = FALSE;
            actor_setScale(actor, scale);
            if (timer_reachedZero_dupe(&actor->unk58)) {
                actor_disableCollision(actor);
                actor_mark_delete(actor);
                return;
            }
            break;
    }
    if (sp2C && ((!sp34 && sp38) || (sp34 && sp30))) {
        chballoonburst_popBalloon(actor);
    }
}

Actor* actorList_getFromMarker(ActorMarker *);
s32 actor_disableCollision(Actor*);
void actor_mark_delete(Actor*);
s32 event_sendToActorByMarker(ActorMarker*, s32, s32);
void actor_startAnimation(s32);
void actor_stopAnimation(s32);
void actor_updateAnimation(Actor*, s32, s32);
s32 actor_preDraw(Actor *);

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    u8 pad10[0x20];
    s32 unk30;
} Struct_chballoonburst_17A4;

s32 chballoonburst_actor350_eventHandler(Actor *arg0, s32 arg1, s32 arg2) {
    Struct_chballoonburst_17A4 *mem;
    ActorMarker *sp28;
    s32 sp24;
    s32 sp20;

    switch (arg1) {
        case 0x40:
            if ((s32)arg0->unk70_10 >= 2 && (s32)arg0->unk70_10 < 6) {
                sp28 = *(ActorMarker **)&arg2;
                sp24 = _subaddiemulti_getPlayerIndex(sp28);
                sp20 = arg0->actorData[4] + 1;
                mem = (Struct_chballoonburst_17A4 *)actor_getAdditionalMem(actorList_getFromMarker(arg0->unk3C), 0);
                if (mem->unkC != 0) {
                    _sumultiscore_addValue(&mem->unk30, sp24, 6, sp20);
                } else {
                    mem->unk4 += sp20;
                }
                _chscorepoints_queueSpawn(sp20, sp24, arg0->position, 1);
                chballoonburst_playPopEffects(arg0);
                actor_disableCollision(arg0);
                actor_mark_delete(arg0);
                if (sp28->unk18_16) {
                    event_sendToActorByMarker(sp28, 0x98, 0);
                }
            }
            break;
        case 0x29:
            if (arg0->unk64_20) {
                actor_startAnimation(4);
            }
            break;
        case 0x2A:
            if (arg0->unk64_20) {
                actor_stopAnimation(4);
            }
            break;
        case 0x1F:
            sp28 = *(ActorMarker **)&arg2;
            if (arg0->unk64_20) {
                actor_updateAnimation(arg0, 4, sp28);
            } else {
                actor_preDraw(arg0);
            }
            break;
        default:
            return 0;
    }
    return 1;
}

void chballoonburst_playPopEffects(Actor *actor)
{
    sfxsource_playPooled(1, actor->unk70_0, actor->position, D_80801D18_chballoonburst);
    if (actor->unk64_20) {
        chballoonburst_spawnAssetParticles(actor, 0x771, 2);
        chballoonburst_spawnAssetParticles(actor, 0x772, 3);
        chballoonburst_spawnAssetParticles(actor, 0x773, 4);
        chballoonburst_spawnExtraParticles(actor);
        chballoonburst_spawnBurstParticles(actor);
    } else {
        chballoonburst_spawnAssetParticles(actor, 0x771, 2);
        chballoonburst_spawnAssetParticles(actor, 0x772, 2);
        chballoonburst_spawnAssetParticles(actor, 0x773, 2);
    }
}

s32 particleEmitter_spawnFromCommands(f32[3], f32[3], f32, s32, s32*);

s32 chballoonburst_spawnBurstParticles(Actor *actor) {
    return particleEmitter_spawnFromCommands(actor->position, actor->position, actor->scale, 8, D_80801D28_chballoonburst);
}

s32 func_800B53A4(s32);
void func_800BA670(s32, s32);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
void particleEmitter_emitN(s32, s32);

void chballoonburst_spawnAssetParticles(Actor *actor, s32 arg1, s32 count) {
    s32 emitter = func_800B53A4(count);
    func_800BA670(emitter, arg1);
    func_800BABB8(emitter, actor->position, actor->position, actor->scale, D_80801D5C_chballoonburst);
    particleEmitter_emitN(emitter, count);
}

s32 particleEmitter_spawnFromCommands(f32[3], f32[3], f32, s32, s32*);

s32 chballoonburst_spawnExtraParticles(Actor *actor) {
    return particleEmitter_spawnFromCommands(actor->position, NULL, actor->scale, 1, D_80801D98_chballoonburst);
}


void chballoonburst_playBurstEffects(Actor *arg0) {
    if (arg0->unk64_20) {
        particleEmitter_spawnFromCommands(arg0->position, NULL, arg0->scale, 0xE, D_80801DBC_chballoonburst);
    }
    sfxsource_playPooled(4, arg0->unk70_0, arg0->position, D_80801DF0_chballoonburst);
}


void chballoonburst_popBalloon(Actor *arg0)
{
  if ((((unsigned long) ((u16) (*((u16 *) (((s8 *) arg0) + 0x72))))) >> 0xA) != 5)
  {
    arg0->unk58 = 1.4f;
    func_80102424(arg0, 5);
    sfxsource_playPooled(5, (*((s32 *) (((s8 *) arg0) + 0x70))) & 1, arg0->position, D_80801DFC_chballoonburst);
  }
}
