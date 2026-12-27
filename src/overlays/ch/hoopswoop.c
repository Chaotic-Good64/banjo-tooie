#include "common.h"
#include "gameflags.h"

typedef struct {
    s32 count;
    u8 pad4[0x10];
    struct {
        s32 unk0_1 : 15;
        u32 unk0_0 : 1;
        s16 position[3];
        f32 unk8;
    } hoops[100];
} Struct_chhoopswoop_Hoops;
s32 _gccubesearch_findPropsByActorId(s32, Prop **, s32);
void ml_vec3s_copy(s16 *, s16 *);
void chhoopswoop_initHoops(Actor *);
void func_800CE88C(s32, s32);
void _susubgame_stopCameras(Actor*, void*);

typedef struct {
    u8 pad0[0x6E];
    u16 unk6E;
    u8 pad70[0x2];
    u16 unk72;
} Struct_ch_hoopswoop_arg0;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chhoopswoop_13F8_arg2;

void chhoopswoop_actor355_update(Actor *arg0);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chhoopswoop_stopChallenge(Actor *);
void chhoopswoop_actor355_init(Struct_ch_hoopswoop_arg0 *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chhoopswoop_actor355_eventHandler(Actor *arg0, s32 arg1, s32 arg2);
void chhoopswoop_actor44A_update(Actor *arg0);
void chhoopswoop_actor44A_draw(s32 arg0, s32 arg1);
void chhoopswoop_actor44A_init(Struct_ch_hoopswoop_arg0 *arg0);
s32 chhoopswoop_actor44A_eventHandler(Actor *this, s32 arg1, Struct_chhoopswoop_13F8_arg2 arg2);
void chhoopswoop_actor356_update(Actor *arg0);
void chhoopswoop_actor356_draw(Actor* actor, GraphicsBuffers* buf);
void chhoopswoop_actor356_init(Actor *);
s32 chhoopswoop_actor356_eventHandler(Actor *, s32, s32);

ActorData D_80801EC0_chhoopswoop = {
    /*0x0*/ 0x2B7,
    /*0x2*/ 0x355,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chhoopswoop_actor355_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0,
    /*0x28*/ chhoopswoop_stopChallenge,
    /*0x2C*/ NULL,
    /*0x30*/ 0x9FC,
    /*0x32*/ 0,
    /*0x34*/ chhoopswoop_actor355_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x602,
    /*0x40*/ chhoopswoop_actor355_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80801F08_chhoopswoop = {
    /*0x0*/ 0x2B7,
    /*0x2*/ 0x44A,
    /*0x4*/ 0xFFFF,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chhoopswoop_actor44A_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chhoopswoop_actor44A_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x40,
    /*0x26*/ 0x400,
    /*0x28*/ chhoopswoop_stopChallenge,
    /*0x2C*/ NULL,
    /*0x30*/ 0x9FC,
    /*0x32*/ 0,
    /*0x34*/ chhoopswoop_actor44A_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x402,
    /*0x40*/ chhoopswoop_actor44A_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80801F50_chhoopswoop = {
    /*0x0*/ 0x2B8,
    /*0x2*/ 0x356,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chhoopswoop_actor356_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chhoopswoop_actor356_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x804,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0x44,
    /*0x32*/ 0,
    /*0x34*/ chhoopswoop_actor356_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x82,
    /*0x40*/ chhoopswoop_actor356_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80801F98_chhoopswoop[6] = { 0x001304EE, 0x000D0119, 0x01330016, 0x46500001, 0x03200640, 0x00000000 };

s32 D_80801FB0_chhoopswoop[11] = {
    0x00161000, 0x00150000, 0x00CC002B, 0x00C00100, 0x0022004C, 0x00590026, 0x0033002D, 0x01900258,
    0x000D0014, 0x001BFCE0, 0xFDA80000,
};

s32 D_80801FDC_chhoopswoop[6] = { 0x001304ED, 0x000D0119, 0x01330016, 0x46500001, 0x03200640, 0x00000000 };

ActorData* chhoopswoop_actor355_getActorData()
{
    return &D_80801EC0_chhoopswoop;
}

ActorData* chhoopswoop_actor44A_getActorData()
{
    return &D_80801F08_chhoopswoop;
}

ActorData* chhoopswoop_actor356_getActorData()
{
    return &D_80801F50_chhoopswoop;
}

void chhoopswoop_actor355_init(Struct_ch_hoopswoop_arg0 *arg0) {
    player_setModelFlags(character_getPlayerState(character_getActiveIndex()), 1);
    flag_setValueFalse(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG);
    flag_setValueFalse(FLAG0_003_UNK);
    flag_setValueFalse(FLAG0_002_UNK);
    flag_setValueFalse(FLAG0_001_STATE_CANARY_MARY_CAGE_BROKEN);
    arg0->unk6E = (u16) (arg0->unk6E & 0xFE00);
    chhoopswoop_initHoops(arg0);
    _susubgame_disableMeter(0);
}

typedef struct {
    f32 unk0;
    u8 pad4[8];
} Struct_chhoopswoop_Hoop;
typedef struct {
    s32 unk0;
    s32 unk4;
    u8 pad8[4];
    s32 unkC;
    s32 unk10;
    u8 pad14[8];
    Struct_chhoopswoop_Hoop unk1C[1];
    u8 pad28[0x49C];
    s32 unk4C4;
    u8 pad4C8[0x530];
    f32 unk9F8;
} Struct_chhoopswoop_16C;
void _susubgame_setPlayerViews(Actor *, s32, s32, s32, s32);
s32 _subaddiedialog_show(ActorMarker *, u32, u32, f32 *, u32);
f32 rand_fBounded(f32, f32);
s32 timer_reachedZero(f32 *);
s32 chhoopswoop_getRoundResult(Actor *, s32 *);
s32 timer_reachedZero_dupe(f32 *);
s32 meter_isEmpty(s32);
s32 timer_countDownRepeating(f32 *, f32);
void func_80108B04(Actor *, s32);
void character_statetimer_set(s32, s32, f32);

void chhoopswoop_initHoops(Actor *this) {
    Prop *props[100];
    Struct_chhoopswoop_Hoops *mem;
    s32 i;

    mem = (Struct_chhoopswoop_Hoops *)actor_getAdditionalMem(this, 0);
    mem->count = _gccubesearch_findPropsByActorId(0x154, props, 100);
    for (i = 0; i < mem->count; i++) {
        ml_vec3s_copy(mem->hoops[i].position, props[i]->position);
        mem->hoops[i].unk0_1 = (s16)props[i]->FlagOrRotation;
        mem->hoops[i].unk0_0 = 0;
        mem->hoops[i].unk8 = 0.0f;
    }
}

void chhoopswoop_actor355_update(Actor *arg0) {
    Struct_chhoopswoop_16C *mem;
    s32 i;
    f32 *dialogPosition;
    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg0->unk70_10) {
        case 3:
            i = mem->unk4;
            func_800D24E8(0xC2, i, 0);
            for (i = 0; i < mem->unk0; i++) {
                timer_reachedZero_dupe(&mem->unk1C[i].unk0);
            }

            if (timer_countDownRepeating(&arg0->unk58, rand_fBounded(0.5f, 1.0f))) {
                func_80108B04(arg0, -1);
            }
            if (meter_isEmpty((s32)arg0->unk6C_0)) {
                mem->unkC = chhoopswoop_getRoundResult(arg0, &mem->unk10);
                character_statetimer_set(character_getActiveIndex(), 3, 0.0f);
                if (!arg0->unk70_10) {
                }
                character_setControlStateWithPosition(character_getActiveIndex(), 2, 0);
                mem->unk9F8 = 3.0f;
                func_80101FDC(arg0, 4);
            }
            break;

        case 4:
            if (_susubgame_arePlayersMotionless() || timer_reachedZero(&mem->unk9F8)) {
                _susubgame_setPlayerViews(arg0, &mem->unk4C4, 5, 1, 0);
                func_80101FDC(arg0, 5);
                dialogPosition = NULL;
                _subaddiedialog_show(arg0->marker, mem->unkC, mem->unk10, dialogPosition, 0x22);
            }
            break;

        case 1:

        case 2:

        case 5:

        case 6:
            break;
    }
}

s32 _subaddiedialog_show(ActorMarker*, u32, u32, f32*, u32);
s32 game_isReplayMinigame();
void character_setControlState(s32, s32);
s32 _susubgame_handleDialogCamera(Actor*, s32, s32, u32);

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chhoopswoop_320_arg2;

typedef struct {
    u8 pad0[0x4C4];
    s32 unk4C4;
} Struct_chhoopswoop_320;

void chhoopswoop_enterHoopChallenge(Actor *);
void chhoopswoop_handleRoundDialogue(Actor *, s32, s32);
s32 chhoopswoop_getDialogueScore(Actor *, s32, s32);
void chhoopswoop_handleHoopEvent(Actor *, s32, s32);
void chhoopswoop_spawnHoop(Actor *, s32);

s32 chhoopswoop_actor355_eventHandler(Actor *arg0, s32 arg1, s32 arg2) {
    Struct_chhoopswoop_320 *temp_v1;

    temp_v1 = (Struct_chhoopswoop_320 *) actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
        case 0x2E:
            chhoopswoop_handleRoundDialogue(arg0, ((Struct_chhoopswoop_320_arg2 *) &arg2)->unk0, ((Struct_chhoopswoop_320_arg2 *) &arg2)->unk2);
            break;
        case 0x2F:
            chhoopswoop_handleHoopEvent(arg0, ((Struct_chhoopswoop_320_arg2 *) &arg2)->unk0, ((Struct_chhoopswoop_320_arg2 *) &arg2)->unk2);
            break;
        case 0x30:
            return chhoopswoop_getDialogueScore(arg0, ((Struct_chhoopswoop_320_arg2 *) &arg2)->unk0, ((Struct_chhoopswoop_320_arg2 *) &arg2)->unk2);
        case 0x3D:
            chhoopswoop_spawnHoop(arg0, arg2);
            break;
        case 0x32:
            _subaddiedialog_show(arg0->marker, game_isReplayMinigame() ? 0x1119 : 0x10C1, 0x46, arg0->position, 0x22);
            character_setControlState(character_getActiveIndex(), 2);
            break;
        case 0x57:
            return _susubgame_handleDialogCamera(arg0, &temp_v1->unk4C4, arg2 & 0xFFFF, (u32) (arg2 & 0xFFFF0000) >> 0x10);
        case 0x95:
            chhoopswoop_enterHoopChallenge(arg0);
            break;
        default:
            return 0;
    }
    return 1;
}

typedef struct {
    u8 pad0[0x4C4];
    s32 unk4C4;
} Struct_chhoopswoop_4BC;

void chhoopswoop_enterHoopChallenge(Actor *arg0) {
    Struct_chhoopswoop_4BC *sp2C;

    sp2C = (Struct_chhoopswoop_4BC *)actor_getAdditionalMem(arg0, 0);
    mapModel_setAppendageVisibility(1, 0);
    mapModel_setAppendageVisibility(2, 1);
    if (game_isReplayMinigame()) {
        player_setHealthHudHidden(1);
    }
    if (arg0->unk70_10 == 1) {
        if (_susubgame_movePlayerToMarker(arg0, 1, 0x320, 0x1AD)) {
            _chintrotext_showPending(1);
            _susubgame_switchPlayerToUcam(arg0, &sp2C->unk4C4, 0, 0x20, 0);
        } else {
            _susubgame_setPlayerViews(arg0, &sp2C->unk4C4, 5, 1, 0);
            _subaddiedialog_show(arg0->marker, 0xCEC, 7, arg0->position, 0x22);
            character_setControlState(character_getActiveIndex(), 2);
        }
        func_80101FDC(arg0, 2);
    } else {
        character_setControlStateWithPosition(character_getActiveIndex(), 2, 0);
        _susubgame_setPlayerViews(arg0, &sp2C->unk4C4, 5, 1, 0);
        _subaddiedialog_show(arg0->marker, 0xCEB, 0x46, NULL, 0x22);
    }
}

void chhoopswoop_stopChallenge(Actor *this) {
    Struct_chhoopswoop_320 *mem = (Struct_chhoopswoop_320 *)actor_getAdditionalMem(this, 0);

    if (meter_isActive(this->unk6C_0)) {
        func_800CE88C(this->unk6C_0, 0);
    }
    if (_susubgame_getState(this, &mem->unk4C4)) {
        _susubgame_stopCameras(this, &mem->unk4C4);
    }
}

typedef struct {
    u32 unk0_17 : 15;
    u32 unk0_16 : 1;
    u32 unk0_0 : 16;
    s32 unk4;
    f32 unk8;
} Struct_chhoopswoop_6A0_Hoop;

typedef struct {
    s32 unk0;
    u8 pad4[0x10];
    Struct_chhoopswoop_6A0_Hoop unk14[1];
} Struct_chhoopswoop_6A0;

void func_800D2770(s32, s32);
void func_800CE8D8(s32, f32, s32);
void func_800CE88C(s32, s32);
void func_800FDC28();

void chhoopswoop_startHoopRound(Actor *actor) {
    Struct_chhoopswoop_6A0 *mem = (Struct_chhoopswoop_6A0 *) actor_getAdditionalMem(actor, 0);
    s32 i;
    f32 time = actor->unk74_7;

    _subaddiemulti_resetPlayerControlState();
    for (i = 0; i < mem->unk0; i++) {
        mem->unk14[i].unk8 = 0.0f;
        mem->unk14[i].unk0_16 = FALSE;
    }
    func_80101FDC(actor, 3);
    func_800D2770(0xC2, 0);
    func_800CE8D8(actor->unk6C_0, time, time);
    func_800CE88C(actor->unk6C_0, 1);
    flag_setValueFalse(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG);
    func_800FDC28(0xC);
}

typedef struct {
    s32 unk0;
    s32 unk4;
} Struct_chhoopswoop_Score;

void func_800FC6B0(s32);
void func_800FDC28(s32, s32);
s32 func_800D2054(s32, s32, s32);

s32 chhoopswoop_getRoundResult(Actor *actor, s32 *arg1) {
    s32 text;
    s32 score;
    s32 pad34;
    s32 newRecord;
    s32 pad2C;
    s32 won;
    s32 spawned;
    s32 replay;
    s32 result;

    score = ((Struct_chhoopswoop_Score *) actor_getAdditionalMem(actor, 0))->unk4;
    spawned = collectable_isSpawned(0x15, 1);
    replay = game_isReplayMinigame();
    result = func_800D2054(0, 0x81, score);
    newRecord = result == 1 && (spawned || replay);
    func_800FDC28(0, won = (score >= 30) != 0 && !spawned && !replay);
    func_800FC6B0((won || newRecord) ? 0x16 : 0x17);
    *arg1 = 6;
    if (won) {
        text = 0x10D1;
    } else if (newRecord) {
        text = 0x10C3;
    } else if (!game_isReplayMinigame()) {
        if (spawned) {
            if (!result) {
                text = 0x10F7;
            } else {
                text = 0x10F6;
            }
        } else {
            text = 0x10F5;
        }
    } else {
        text = 0xCEB;
        *arg1 = 0x46;
    }
    return text;
}

void flag_setValueTrue(s32);
void _plcamera_resetBehindCharacter(s32);
void _gcfrontend_markEntryComplete(s32);
void _gcfrontend_resetAction();
void _gcfrontend_resetCurrentAction();
u32 _gcgoto_warpToMap(u32, u32);
void _subaddiefade_startFadeOut(Actor*);
void _susubgame_stopCameras(Actor*, void*);
void _glcutDll_startCutscene(s32, u32);
Actor *_subaddiefind_findActorByPropId(s32, s32);
s32 actor_disableCollision(Actor *);

void chhoopswoop_handleRoundDialogue(Actor *actor, s32 arg1, s32 arg2) {
    Struct_chhoopswoop_16C *mem = actor_getAdditionalMem(actor, 0);
    Actor *other;

    switch (arg1) {
        case 0x10C1:
        case 0x1119:
            if (arg2 > 0) {
                flag_setValueTrue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG);
                _susubgame_switchPlayerToUcam(actor, &mem->unk4C4, 7, 0x20, 0);
                _subaddiedialog_show(actor->marker, 0x10C2, 0x44, NULL, 0x22);
                func_80108B04(actor, 0);
            } else {
                _plcamera_resetBehindCharacter(character_getActiveIndex());
                _susubgame_setPlayerViews(actor, &mem->unk4C4, 5, 1, 0);
                _subaddiedialog_show(actor->marker, 0xCEC, 7, NULL, 0x22);
            }
            flag_setValueTrue(FLAG_1AD_UNK);
            _gcfrontend_markEntryComplete(0x67);
            break;
        case 0x10C2:
            _plcamera_resetBehindCharacter(character_getActiveIndex());
            _susubgame_setPlayerViews(actor, &mem->unk4C4, 5, 1, 0);
            _subaddiedialog_show(actor->marker, 0xCEC, 7, NULL, 0x22);
            break;
        case 0x10C3:
        case 0x10F5:
        case 0x10F6:
        case 0x10F7:
            _subaddiedialog_show(actor->marker, 0xCEB, 0x46, NULL, 0x22);
            break;
        case 0xCEB:
            character_setControlState(character_getActiveIndex(), 0);
            func_80101FDC(actor, 6);
            if (game_isReplayMinigame()) {
                player_setHealthHudHidden(0);
                if (arg2 > 0) {
                    _gcfrontend_resetAction();
                } else {
                    _gcfrontend_resetCurrentAction();
                }
            } else if (arg2 > 0) {
                _gcgoto_warpToMap(0xE5, 1);
            } else {
                other = _subaddiefind_findActorByPropId(0x21A, 0);
                if (other != NULL) {
                    _subaddiefade_startFadeOut(other);
                    actor_disableCollision(other);
                }
                _susubgame_stopCameras(actor, &mem->unk4C4);
            }
            break;
        case 0xCEC:
            _susubgame_stopCameras(actor, &mem->unk4C4);
            chhoopswoop_startHoopRound(actor);
            break;
        case 0x10D1:
            _susubgame_stopCameras(actor, &mem->unk4C4);
            character_setControlState(character_getActiveIndex(), 0);
            _glcutDll_startCutscene(0xE1, 0x21);
            break;
    }
}

s32 chhoopswoop_getDialogueScore(Actor *this, s32 textId, s32 useScore) {
    switch (textId) {
        case 0x10C1:
            return useScore == 0 ? this->unk74_7 : 30;
        case 0x10C3:
        case 0x10F6:
            return func_800D211C(0x81);
        case 0x1119:
            return useScore == 0 ? this->unk74_7 : func_800D211C(0x81);
    }
    return 0;
}

void chhoopswoop_handleHoopEvent(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg2) {
    case 1:
        func_80108B04(arg0, 1);
        flag_setValueTrue(FLAG0_003_UNK);
        return;
    case 2:
        func_80108B04(arg0, 2);
        flag_setValueTrue(FLAG0_002_UNK);
        return;
    case 3:
        flag_setValueTrue(FLAG0_001_STATE_CANARY_MARY_CAGE_BROKEN);
        arg0->unk3C = NULL;
        return;
    }
}


typedef struct {
    s32 unk0_17 : 15;
    u32 unk0_16 : 1;
    u32 unk0_0 : 16;
    s32 unk4;
    f32 unk8;
} Struct_chhoopswoop_D28_Hoop;

typedef struct {
    s32 unk0;
    u8 pad4[0x10];
    Struct_chhoopswoop_D28_Hoop unk14[1];
} Struct_chhoopswoop_D28;

typedef struct {
    s32 unk0[8];
    s32 unk20[8];
    s32 unk40;
} Struct_chhoopswoop_D28_Child;

s32 game_isMultiplayer();
s32 rand_iBounded(s32, s32);
f32 rand_f(void);
s32 flag_getValue(s32 index);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void ml_vec3s_to_vec3f(f32 dst[3], s16 src[3]);
Actor *actor_spawnWithYaw_f32(u32, f32 *, s32);
void _subaddiefade_startFadeIn(Actor *);
s32 func_80103140(Actor *, u32, u16);
void func_80102424(Actor *, s32);
s32 event_sendToActorByMarker(ActorMarker *, s32, s32);

void chhoopswoop_spawnHoop(Actor *actor, s32 arg1) {
    f32 position[3];
    Actor *child;
    Struct_chhoopswoop_D28 *mem;
    s32 index;
    s32 found;
    s32 i;
    s32 kind;
    s32 height;
    s32 isIntro;
    Struct_chhoopswoop_D28_Child *childMem;
    f32 chance;

    isIntro = flag_getValue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG);
    mem = (Struct_chhoopswoop_D28 *) actor_getAdditionalMem(actor, 0);
    index = rand_iBounded(0, mem->unk0);
    if (isIntro) {
        ml_vec3f_assign_value(position, 1400.0f, 260.0f, -1400.0f);
        index = -1;
    } else {
        found = FALSE;
        for (i = 0; i < mem->unk0; i++) {
            if (mem->unk14[index].unk8 == 0.0f && !mem->unk14[index].unk0_16) {
                found = TRUE;
                break;
            }
            index++;
            if (index >= mem->unk0) {
                index = 0;
            }
        }
        if (!found) {
            return;
        }
        ml_vec3s_to_vec3f(position, (s16 *) &mem->unk14[index] + 1);
    }
    child = actor_spawnWithYaw_f32(0x356, position, mem->unk14[index].unk0_17);
    childMem = (Struct_chhoopswoop_D28_Child *) actor_getAdditionalMem(child, 0);
    _subaddiefade_startFadeIn(child);
    chance = rand_f();
    if (chance < 0.1666f) {
        kind = 0;
    } else if (chance < 0.5f) {
        kind = 1;
    } else {
        kind = 2;
    }
    if (arg1 != -1) {
        kind = arg1;
    }
    childMem->unk40 = 2 - kind;
    switch (kind) {
        case 0:
            func_80103140(child, (u16) (game_isMultiplayer() ? 0x958 : 0x878), actor->marker->unk16);
            func_80102424(child, 4);
            height = 100;
            child->unk58 = 10.0f;
            break;
        case 1:
            func_80103140(child, (u16) (game_isMultiplayer() ? 0x957 : 0x877), actor->marker->unk16);
            func_80102424(child, 3);
            height = 150;
            child->unk58 = 10.0f;
            break;
        case 2:
            func_80103140(child, (u16) (game_isMultiplayer() ? 0x956 : 0x7A1), actor->marker->unk16);
            func_80102424(child, 2);
            height = 200;
            child->unk58 = 10.0f;
            break;
    }
    if (!isIntro) {
        child->position[1] = height + 80.0f;
    }
    child->unk3C = actor->marker;
    child->actorData[5] = index;
    child->unk6C_0 = actor->unk6C_0;
    if (index != -1) {
        mem->unk14[index].unk0_16 = TRUE;
    }
    if (isIntro) {
        child->unk58 = 60.0f;
        if (actor->unk3C != NULL) {
            event_sendToActorByMarker(actor->unk3C, 0x4F, 1);
        }
        actor->unk3C = child->marker;
    }
}

void chhoopswoop_actor44A_init(Struct_ch_hoopswoop_arg0 *arg0) {
    s32 sp24;
    s32 temp_s0;
    s32 var_s0;

    sp24 = actor_getAdditionalMem(arg0, 0);
    arg0->unk6E = (u16) ((arg0->unk6E & 0xFE00) | 5);
    chhoopswoop_initHoops(arg0);
    _subaddiemulti_warpPlayersToProps(0xA);
    temp_s0 = sp24 + 0x4DC;
    _sumultiscore_init(temp_s0);
    _sumultiscore_addEntryType(temp_s0, 7, 0, 1);
    var_s0 = 0;
    if (_gcstatusDll_getPlayerCount() > 0) {
        do {
            player_setModelFlags(character_getPlayerState(var_s0), 1);
            var_s0 += 1;
        } while (var_s0 < _gcstatusDll_getPlayerCount());
    }
}

s32 gctransitionDll_isMapTransitionActive();
s32 flag_getValue(s32 index);
s32 timer_reachedZero_dupe(f32*);
s32 meter_isEmpty(s32);
s32 timer_reachedZero(f32*);

typedef struct {
    s32 unk0;
    u8 pad4[8];
    s32 unkC;
    s32 unk10;
    u8 pad14[8];
    struct {
        f32 unk0;
        u8 pad4[8];
    } unk1C[1];
    u8 pad28[0x49C];
    s32 unk4C4;
    u8 pad4C8[0x14];
    s32 unk4DC;
    u8 pad4E0[0x518];
    f32 unk9F8;
} Struct_chhoopswoop_11DC;

void _sumultiscore_update(s32 *);
void chhoopswoop_finishMultiplayerRound(Actor *);

void chhoopswoop_actor44A_update(Actor *arg0) {
    Struct_chhoopswoop_11DC *temp_s1;
    s32 i;

    temp_s1 = (Struct_chhoopswoop_11DC *) actor_getAdditionalMem(arg0, 0);
    _sumultiscore_update(&temp_s1->unk4DC);
    switch (arg0->unk70_10) {
        case 1:
            if (!gctransitionDll_isMapTransitionActive() && !flag_getValue(FLAG2_6AD_CURRENTLY_SHOWING_INTROTEXT)) {
                _subaddiedialog_show(arg0->marker, 0xCEC, 7, NULL, 0x22);
                func_80101FDC(arg0, 2);
            }
            break;
        case 3:
            for (i = 0; i < temp_s1->unk0; i++) {
                timer_reachedZero_dupe(&temp_s1->unk1C[i].unk0);
            }
            if (_subaddiefind_countActorsByPropId(0x356) < 5) {
                if (timer_countDownRepeating(&arg0->unk58, rand_fBounded(0.5f, 1.0f) / _gcstatusDll_getPlayerCount())) {
                    func_80108B04(arg0, -1);
                }
            }
            if (meter_isEmpty(arg0->unk6C_0)) {
                chhoopswoop_finishMultiplayerRound(arg0);
            }
            break;
        case 4:
            if (_susubgame_arePlayersMotionless() || timer_reachedZero(&temp_s1->unk9F8)) {
                _susubgame_setPlayerViews(arg0, &temp_s1->unk4C4, 5, 1, 0);
                _subaddiedialog_show(arg0->marker, temp_s1->unkC, temp_s1->unk10, NULL, 0x22);
                func_80101FDC(arg0, 5);
            }
            break;
    }
}

void chhoopswoop_actor44A_draw(s32 arg0, s32 arg1) {
    _sumultiscore_drawEntries(actor_getAdditionalMem(arg0, 0) + 0x4DC, arg1, 1);
}

void chhoopswoop_handleGameDialogue();
void chhoopswoop_initGameMode();
s32 chhoopswoop_getCollectedCount();

s32 chhoopswoop_actor44A_eventHandler(Actor *this, s32 arg1, Struct_chhoopswoop_13F8_arg2 arg2) {
    switch (arg1) {
        case 0x2E:
            chhoopswoop_handleGameDialogue(this, arg2.unk0, arg2.unk2);
            break;
        case 0x30:
            return chhoopswoop_getCollectedCount(this, arg2.unk0, arg2.unk2);
        case 0x3D:
            chhoopswoop_spawnHoop(this, -1);
            break;
        case 0x95:
            chhoopswoop_initGameMode(this);
            break;
        default:
            return 0;
    }
    return 1;
}

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chhoopswoop_arg2;

void chhoopswoop_handleGameDialogue(Actor *this, s32 arg1, Struct_chhoopswoop_arg2 arg2) {
    switch (arg1) {
        case 0xCEC:
            chhoopswoop_startHoopRound(this);
            break;
        case 0x10CD:
        case 0x10CE:
            _subaddiemulti_resetPlayerControlState(this);
            func_80101FDC(this, 6);
            _gcfrontend_resetCurrentAction();
            break;
    }
}

s32 chhoopswoop_getCollectedCount(s32 arg0, s32 arg1, s32 arg2) {
    if (arg1 == 0x10CD) {
        return (*(s32 *)((s8 *)(actor_getAdditionalMem(arg0, 0)) + 8)) + 1;
    }
    return 0;
}

void chhoopswoop_initGameMode(Struct_ch_hoopswoop_arg0 *arg0) {
    mapModel_setAppendageVisibility(1, 0);
    mapModel_setAppendageVisibility(2, 1);
    mapModel_setSectionState(0, 0, 0);
    if (((u32) arg0->unk72 >> 0xA) == 1) {
        _subaddiemulti_setPlayerControlPosition(0, 0);
    }
}

typedef struct {
    u8 pad0[8];
    s32 unk8;
    s32 unkC;
    s32 unk10;
    u8 pad14[0x4C8];
    s32 unk4DC;
    u8 pad4E0[0x518];
    f32 unk9F8;
} Struct_chhoopswoop_15A4;

s32 _sumultiscore_getValue(void *, s32, s32);
void _sumultiscore_setTimer(void *, s32, s32, f32);
void jiggyscore_setPlayerScore(s32, s32);
void func_800FC6B0(s32);

void chhoopswoop_finishMultiplayerRound(Actor *actor) {
    Struct_chhoopswoop_15A4 *mem;
    s32 scores[8];
    s32 best;
    s32 i;
    s32 j;
    s32 k;
    s32 temp;
    s32 text;

    mem = (Struct_chhoopswoop_15A4 *) actor_getAdditionalMem(actor, 0);
    best = -1;
    for (i = 0; i < _gcstatusDll_getPlayerCount(); i++) {
        scores[i] = _sumultiscore_getValue(&mem->unk4DC, i, 7);
        if (best < scores[i]) {
            best = scores[i];
        }
        jiggyscore_setPlayerScore(i, scores[i]);
    }
    for (i = 0; i < _gcstatusDll_getPlayerCount(); i++) {
        if (best == scores[i]) {
            _sumultiscore_setTimer(&mem->unk4DC, i, 7, 3.0f);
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
        for (k = 0; _sumultiscore_getValue(&mem->unk4DC, k, 7) != scores[0]; k++) {
        }
        mem->unk8 = k;
        text = 0x10CD;
    } else {
        text = 0x10CE;
    }
    _subaddiemulti_setPlayerControlPosition(0, 0);
    mem->unkC = text;
    mem->unk10 = 6;
    mem->unk9F8 = 3.0f;
    func_80101FDC(actor, 4);
}

void chhoopswoop_playActorSound(u8 *);
s32 rand_percentChance(f32);
f32 rand_fBounded(f32, f32);
void chhoopswoop_actor356_init(Actor *actor) {
    f32 sign = rand_percentChance(0.5f) ? 1.0f : -1.0f;
    f32 amount = rand_fBounded(50.0f, 100.0f);
    actor->unk50 = amount * sign;
    chhoopswoop_playActorSound((u8 *)actor);
}

f32 time_getDelta(void);
s32 flag_getValue(s32 index);
void actor_setDrawListBit(Actor*, s32);
s32 _subaddiefade_getAlpha(Actor*);
s32 timer_reachedZero_dupe(f32*);
void actor_mark_delete(Actor*);
f32 ml_normalizeAngle_f(f32);
s32 chhoopswoop_checkHoopScore(Actor *);
void func_80801DCC_chhoopswoop(Actor *);

void chhoopswoop_actor356_update(Actor *arg0) {
    f32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;

    sp34 = time_getDelta();
    sp2C = flag_getValue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG);
    sp28 = FALSE;
    sp24 = TRUE;
    actor_setDrawListBit(arg0, _subaddiefade_getAlpha(arg0) == 0xFF ? TRUE : FALSE);
    sp30 = timer_reachedZero_dupe(&arg0->unk58);
    if (!sp2C && meter_isEmpty(arg0->unk6C_0)) {
        arg0->unk64_20 = TRUE;
    }
    switch (arg0->unk70_10) {
        case 4:
            sp28 = flag_getValue(FLAG0_003_UNK);
            break;
        case 3:
            sp28 = flag_getValue(FLAG0_002_UNK);
            break;
        case 2:
            sp28 = flag_getValue(FLAG0_001_STATE_CANARY_MARY_CAGE_BROKEN);
            break;
        case 5:
            sp24 = FALSE;
            if (_subaddiefade_getAlpha(arg0) == 0) {
                func_80801DCC_chhoopswoop(arg0);
                actor_mark_delete(arg0);
                return;
            }
            break;
    }
    if (!sp2C) {
        chhoopswoop_checkHoopScore(arg0);
    }
    arg0->rotation[2] = ml_normalizeAngle_f(arg0->rotation[2] + arg0->unk50 * sp34);
    if (sp24) {
        if ((!sp2C && (sp30 != 0 || arg0->unk64_20)) || (sp2C && sp28)) {
            chhoopswoop_actor356_eventHandler(arg0, 0x4F, sp30 != 0 && sp2C == 0);
        }
    }
}

s32 sfxsource_playPooled(s32, s32, void *, s32 *);
void _subaddiefade_startFadeOutAndHold(Actor *);
s32 chhoopswoop_actor356_eventHandler(Actor *actor, s32 event, s32 arg2) {
    if (event == 0x4F) {
        if (actor->unk70_10 != 5) {
            if (arg2 != 0) {
                sfxsource_playPooled(5, actor->unk70_0, actor->position, D_80801F98_chhoopswoop);
            }
            _subaddiefade_startFadeOutAndHold(actor);
            func_80101FDC(actor, 5);
        }
        return 1;
    }
    return 0;
}

void chhoopswoop_actor356_draw(Actor* actor, GraphicsBuffers* buf)
{
    func_80101870(actor,buf);
}

typedef struct {
    s32 unk0[8];
    s32 unk20[8];
    s32 unk40;
} Struct_chhoopswoop_1AB4;

typedef struct {
    u8 pad0[4];
    s32 unk4;
    u8 pad8[0x4D4];
    s32 unk4DC;
} Struct_chhoopswoop_1AB4_Parent;

Actor *actorList_getFromMarker(ActorMarker *);
f32 actor_getBoundingSphere(Actor *, f32 *);
s32 func_800F6438(u32);
void character_getCoords(s32, f32[3]);
void ml_vec3f_subtract(f32 dst[3], f32 src[3]);
f32 ml_vec3f_magnitude_sq(f32[3]);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void ml_vec3f_rotate_yaw(f32[3], f32[3], f32);
f32 ml_vec3f_dot_product(f32 a[3], f32 b[3]);
s32 game_isMultiplayer();
void _sumultiscore_addValue(void *, s32, s32, s32);
void _chscorepoints_queueSpawn(s32, s32, f32[3], s32);
void chhoopswoop_spawnScoreParticles(s32, s32, s32);

s32 chhoopswoop_checkHoopScore(Actor *actor) {
    f32 offset[3];
    s32 side;
    s32 i;
    f32 radius;
    Struct_chhoopswoop_1AB4_Parent *parentMem;
    Struct_chhoopswoop_1AB4 *mem;
    f32 normal[3];
    s32 points;

    parentMem = (Struct_chhoopswoop_1AB4_Parent *) actor_getAdditionalMem(actorList_getFromMarker(actor->unk3C), 0);
    radius = actor_getBoundingSphere(actor, NULL);
    if (actor->unk64_20) {
        return FALSE;
    }
    mem = (Struct_chhoopswoop_1AB4 *) actor_getAdditionalMem(actor, 0);
    for (i = 0; i < _gcstatusDll_getPlayerCount(); i++) {
        if (!func_800F6438(i)) {
            continue;
        }
        character_getCoords(i, offset);
        offset[1] += 50.0f;
        ml_vec3f_subtract(offset, actor->position);
        if (mem->unk20[i] && ml_vec3f_magnitude_sq(offset) < radius * radius) {
            ml_vec3f_assign_value(normal, 0.0f, 0.0f, 1.0f);
            ml_vec3f_rotate_yaw(normal, normal, actor->rotation[1]);
            side = (ml_vec3f_dot_product(offset, normal) >= 0) ? 1 : -1;
            if (side == -mem->unk0[i]) {
                points = mem->unk40 + 1;
                if (game_isMultiplayer()) {
                    _sumultiscore_addValue(&parentMem->unk4DC, i, 7, points);
                } else {
                    parentMem->unk4 += points;
                    chhoopswoop_spawnScoreParticles((s32) actor, 0x9E2, 0xA);
                }
                actor->unk64_20 = TRUE;
                _chscorepoints_queueSpawn(points, i, actor->position, 1);
                return TRUE;
            }
        }
        mem->unk20[i] = TRUE;
        mem->unk0[i] = side;
    }
    return FALSE;
}

void chhoopswoop_spawnScoreParticles(s32 arg0, s32 arg1, s32 arg2) {
    s32 sp24;
    s32 temp_a1;
    s32 temp_v0;

    temp_v0 = func_800B53A4(arg2);
    temp_a1 = arg0 + 4;
    sp24 = temp_v0;
    func_800BABB8(temp_v0, temp_a1, temp_a1, 0x3F800000, D_80801FB0_chhoopswoop);
    particleEmitter_setAsset(sp24, arg1);
    particleEmitter_emitN(sp24, arg2);
}

s32 sfxsource_playPooled(s32, s32, void *, s32 *);

void chhoopswoop_playActorSound(u8 *arg0)
{
  sfxsource_playPooled(4, (*((s32 *) (((s8 *) arg0) + 0x70))) & 1, arg0 + 4, D_80801FDC_chhoopswoop);
}

void func_80801DCC_chhoopswoop(Actor *arg0)
{
  int new_var;
  s32 temp_a0;
  s32 temp_v0;
  void *temp_v1;
  temp_a0 = actorList_getFromMarker(arg0->unk3C);
  if (arg0->actorData[5] != (-1U))
  {
    temp_v0 = actor_getAdditionalMem(temp_a0, 0, arg0);
    ;
    *((u8 *) (((s8 *) (temp_v0 + (arg0->actorData[5] * 0xC))) + 0x15)) = (u8) ((*((u8 *) (((s8 *) (temp_v0 + (arg0->actorData[5] * 0xC))) + 0x15))) & (new_var = 0xFFFE));
    *((f32 *) (((s8 *) (temp_v0 + (arg0->actorData[5] * 0xC))) + 0x1C)) = 5.0f;
  }
}
