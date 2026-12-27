#include "common.h"
#include "gameflags.h"



typedef struct {
    u8 pad0[0x28];
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x46];
    u16 unk76;
} Struct_factory_twinklies_arg0;

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chfactorytwinklies_Anim;

void chfactorytwinklies_actor442_update(Actor *actor);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chfactorytwinklies_freeMinigame(s32 arg0);
s32 chfactorytwinklies_getScore(Actor *, s32, s32);
s32 func_800D211C(s32);
void chfactorytwinklies_actor442_init(Actor *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chfactorytwinklies_actor442_eventHandler(Actor *actor, s32 arg1, s32 arg2);
void chfactorytwinklies_actor44D_update(Actor *actor);
void chfactorytwinklies_actor44D_init(Actor *);
s32 chfactorytwinklies_actor44D_eventHandler(Actor *, ActorEventId, s32);
s32 chfactorytwinklies_getPlacement(s32, s32, s32);
void chfactorytwinklies_setReplayState(Actor *, s32, s32);
void _subaddiemulti_setPlayerControlPosition(s32, s32);
void _subaddiemulti_restorePlayerPositions(s32);
void chfactorytwinklies_actor446_update(Actor *arg0);
void chfactorytwinklies_actor446_init(Struct_factory_twinklies_arg0 *arg0);
s32 chfactorytwinklies_actor446_eventHandler(Actor *actor, s32 arg1, s32 arg2);
void chfactorytwinklies_updateTwinkly(Actor *actor);
void chfactorytwinklies_fadeLight(u8 *arg0);
void *func_80108ED0();
void chfactorytwinklies_initTwinkly(Actor *actor);
s32 chfactorytwinklies_handleCollectEvent(Actor *, ActorEventId, void *);
void chfactorytwinklies_collect(Actor *, s32);

f32 D_808021C0_chfactorytwinklies[10] = {
    0.0f, 0.5f, 0.25f, 0.0f, 0.5f, 0.5f, 0.75f, 1.0f,
    1.0f, 0.5f,
};

Struct_chfactorytwinklies_Anim D_808021E8_chfactorytwinklies[6] = {
    { 0.0f, 0, 0 },
    { 0.54f, 0x360, 0 },
    { 0.54f, 0x360, 0 },
    { 0.54f, 0x360, 0 },
    { 0.54f, 0x360, 0 },
    { 0.54f, 0x360, 0 },
};

ActorData D_80802218_chfactorytwinklies = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x442,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chfactorytwinklies_actor442_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x1,
    /*0x28*/ chfactorytwinklies_freeMinigame,
    /*0x2C*/ NULL,
    /*0x30*/ 0xC4,
    /*0x32*/ 0,
    /*0x34*/ chfactorytwinklies_actor442_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x602,
    /*0x40*/ chfactorytwinklies_actor442_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80802260_chfactorytwinklies = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x44D,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chfactorytwinklies_actor44D_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x1,
    /*0x28*/ chfactorytwinklies_freeMinigame,
    /*0x2C*/ NULL,
    /*0x30*/ 0xC4,
    /*0x32*/ 0,
    /*0x34*/ chfactorytwinklies_actor44D_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x602,
    /*0x40*/ chfactorytwinklies_actor44D_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_808022A8_chfactorytwinklies = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x446,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chfactorytwinklies_actor446_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfactorytwinklies_actor446_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x402,
    /*0x40*/ chfactorytwinklies_actor446_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_808022F0_chfactorytwinklies = {
    /*0x0*/ 0x1AB,
    /*0x2*/ 0x443,
    /*0x4*/ 0x7C5,
    /*0x6*/ 1,
    /*0x8*/ D_808021E8_chfactorytwinklies,
    /*0xC*/ chfactorytwinklies_updateTwinkly,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 1.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x6,
    /*0x26*/ 0x12C,
    /*0x28*/ chfactorytwinklies_fadeLight,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0x28,
    /*0x32*/ 0,
    /*0x34*/ chfactorytwinklies_initTwinkly,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x1001,
    /*0x40*/ chfactorytwinklies_handleCollectEvent,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80802338_chfactorytwinklies = {
    /*0x0*/ 0x1AB,
    /*0x2*/ 0x444,
    /*0x4*/ 0x7C6,
    /*0x6*/ 1,
    /*0x8*/ D_808021E8_chfactorytwinklies,
    /*0xC*/ chfactorytwinklies_updateTwinkly,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 1.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x6,
    /*0x26*/ 0x12C,
    /*0x28*/ chfactorytwinklies_fadeLight,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0x28,
    /*0x32*/ 0,
    /*0x34*/ chfactorytwinklies_initTwinkly,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x1001,
    /*0x40*/ chfactorytwinklies_handleCollectEvent,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80802380_chfactorytwinklies = {
    /*0x0*/ 0x1AB,
    /*0x2*/ 0x445,
    /*0x4*/ 0x7C7,
    /*0x6*/ 1,
    /*0x8*/ D_808021E8_chfactorytwinklies,
    /*0xC*/ chfactorytwinklies_updateTwinkly,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 1.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x6,
    /*0x26*/ 0x12C,
    /*0x28*/ chfactorytwinklies_fadeLight,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0x28,
    /*0x32*/ 0,
    /*0x34*/ chfactorytwinklies_initTwinkly,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x1001,
    /*0x40*/ chfactorytwinklies_handleCollectEvent,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

u32 D_808023C8_chfactorytwinklies[3][3] = {
    { 0, 0, 255 },
    { 0, 255, 0 },
    { 255, 0, 0 },
};

s32 D_808023EC_chfactorytwinklies[5] = { 0x0013061D, 0x000D0166, 0x01800001, 0x01F407D0, 0x00000000 };
s32 D_80802400_chfactorytwinklies[5] = { 0x0013043A, 0x000D00F3, 0x010C0001, 0x01F407D0, 0x00000000 };
s32 D_80802414_chfactorytwinklies[5] = { 0x001303F0, 0x000D0133, 0x014C0001, 0x01F407D0, 0x00000000 };
s32 D_80802428_chfactorytwinklies[5] = { 0x0013061E, 0x000D00F3, 0x010C0001, 0x01F407D0, 0x00000000 };

s32 D_8080243C_chfactorytwinklies[11] = {
    0x00161200, 0x00150000, 0x00CC002B, 0x00C00100, 0x0022004C, 0x00590026, 0x0033002D, 0x01900258,
    0x000D0014, 0x001BFCE0, 0xFDA80000,
};

s32 D_80802468_chfactorytwinklies[4] = { 0x001304FC, 0x00020018, 0x000D00F3, 0x010C0000 };
s16 D_80802478_chfactorytwinklies[4] = { 0x09E0, 0x09E8, 0x09E4, 0x0000 };

ActorData* chfactorytwinklies_actor442_getActorData()
{
    return &D_80802218_chfactorytwinklies;
}

ActorData* chfactorytwinklies_actor44D_getActorData()
{
    return &D_80802260_chfactorytwinklies;
}

ActorData* chfactorytwinklies_actor446_getActorData()
{
    return &D_808022A8_chfactorytwinklies;
}

ActorData* chfactorytwinklies_actor443_getActorData()
{
    return &D_808022F0_chfactorytwinklies;
}

ActorData* chfactorytwinklies_actor444_getActorData()
{
    return &D_80802338_chfactorytwinklies;
}

ActorData* chfactorytwinklies_actor445_getActorData()
{
    return &D_80802380_chfactorytwinklies;
}

void *character_getPlayerState(s32);
void player_setModelFlags(void *, s32);
u32 character_getActiveIndex(void);
s32 _gcstatusDll_getPlayerCount(void);
void hud_setItemIcon(s32, s32);
s32 character_getTransform(s32);
void player_setHealthHudHidden(s32);

typedef struct {
    s32 unk0[9];
    u8 pad24[0x1C];
    s32 unk40[9][3];
    u8 unkAC[4];
} Struct_chfactorytwinklies_48;

void chfactorytwinklies_actor442_init(Actor *arg0) {
    Struct_chfactorytwinklies_48 *mem;
    s32 i;
    s32 index;

    mem = actor_getAdditionalMem(arg0, 0);
    index = character_getActiveIndex();
    for (i = 0; i < _gcstatusDll_getPlayerCount(); i++) {
        mem->unk0[i] = 0;
        mem->unk40[i][0] = 0;
        mem->unk40[i][1] = 0;
        mem->unk40[i][2] = 0;
    }
    player_setModelFlags(character_getPlayerState(index), 1);
    _susubgame_init(arg0, mem->unkAC, 0);
    _susubgame_disableMeter(0);
    player_setHealthHudHidden(1);
    switch (character_getTransform(index)) {
        case 0xA:
            hud_setItemIcon(0xEF, 0x57);
            break;
        case 0xB:
            hud_setItemIcon(0xEF, 0x58);
            break;
        case 0xD:
            hud_setItemIcon(0xEF, 0x59);
            break;
        case 7:
            hud_setItemIcon(0xEF, 0x5A);
            break;
        default:
            hud_setItemIcon(0xEF, 0x5B);
            break;
    }
}

s32 gctransitionDll_isMapTransitionActive();
s32 meter_isEmpty(s32);
void func_80108B04(Actor *, u32);
s32 _subaddiefind_countActorsByPropId(s32);
s32 _subaddiedialog_show(ActorMarker *, u32, u32, f32 *, u32);
s32 timer_countDownRepeating(f32 *, f32);
void _chmrtannoy_playAlarmSound(void);
f32 ml_map_f(f32, f32, f32, f32, f32);
void character_setScale(s32, f32);
void chfactorytwinklies_updatePlayerScale(Actor *);
void _subaddiemulti_warpPlayersToProps(s32);
void chfactorytwinklies_showResults(Actor *);
void chfactorytwinklies_updateScoreHud(Actor *, s32);
f32 rand_f(void);
f32 rand_fBounded(f32, f32);

void func_80101FDC(Actor*, u32);
void _susubgame_setPlayerViews(Actor*, s32, s32, s32, s32);

typedef struct {
    s32 unk0[8];
    s32 unk20[8];
    s32 unk40[8][3];
    s32 unkA0;
    s32 unkA4;
    s32 unkA8;
    u8 unkAC[4];
} Struct_chfactorytwinklies_1A0;

void hud_setItemValue(u32, u32, u32);
void character_statetimer_set(s32, s32, f32);
void character_setControlStateWithPosition(s32, s32, f32 *);
s32 collectable_isCollected(s32, s32);
s32 chfactorytwinklies_getResultDialog(Actor *, s32 *);

void chfactorytwinklies_actor442_update(Actor *actor) {
    Struct_chfactorytwinklies_1A0 *mem = (Struct_chfactorytwinklies_1A0 *) actor_getAdditionalMem(actor, 0);
    s32 i;
    s32 index;
    s32 kind;
    f32 temp;

    switch (actor->unk70_10) {
        case 1:
            break;
        case 3:
            index = character_getActiveIndex();
            hud_setItemValue(0xEF, mem->unk0[index], 0);
            for (i = 0; i < 3; i++) {
                hud_setItemValue(i + 0xF0, mem->unk40[index][i], 0);
            }
            chfactorytwinklies_updatePlayerScale(actor);
            if (meter_isEmpty(0)) {
                mem->unkA4 = chfactorytwinklies_getResultDialog(actor, &mem->unkA8);
                character_statetimer_set(character_getActiveIndex(), 3, 0.0f);
                character_setControlStateWithPosition(character_getActiveIndex(), 2, NULL);
                func_80101FDC(actor, 4);
            } else if (timer_countDownRepeating(&actor->unk58, rand_fBounded(1.0f, 1.199997f))) {
                temp = rand_f();
                if (temp < 0.1666f) {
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
                _susubgame_setPlayerViews(actor, mem->unkAC, 5, 1, 0);
                _subaddiedialog_show(actor->marker, mem->unkA4, mem->unkA8, NULL, 0xA3);
                func_80101FDC(actor, 5);
            }
            break;
        case 7:
            if (collectable_isCollected(0x3B, 1)) {
                character_setControlStateWithPosition(character_getActiveIndex(), 2, 0);
                mem->unkA4 = 0xCEB;
                mem->unkA8 = 0x46;
                func_80101FDC(actor, 4);
            }
            break;
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chfactorytwinklies_Text;

s32 game_isReplayMinigame();
s32 _susubgame_handleDialogCamera(Actor *, void *, s32, u32);
void _susubgame_switchPlayerToUcam(Actor*, void*, s32, s32, s32);
void character_setControlState(s32, s32);
void chfactorytwinklies_setResultState(Actor *, s32, s32);
void chfactorytwinklies_spawnTwinkly(Actor *, s32);

s32 chfactorytwinklies_actor442_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    Struct_chfactorytwinklies_1A0 *mem = (Struct_chfactorytwinklies_1A0 *) actor_getAdditionalMem(actor, 0);

    switch (arg1) {
        default:
            return 0;
        case 0x2E:
            chfactorytwinklies_setResultState(actor, ((Struct_chfactorytwinklies_Text *) &arg2)->unk0, ((Struct_chfactorytwinklies_Text *) &arg2)->unk2);
            break;
        case 0x30:
            return chfactorytwinklies_getScore(actor, ((Struct_chfactorytwinklies_Text *) &arg2)->unk0, ((Struct_chfactorytwinklies_Text *) &arg2)->unk2);
        case 0x3D:
            chfactorytwinklies_spawnTwinkly(actor, arg2);
            break;
        case 0xB:
            if (arg2 == 0x15) {
                character_setControlState(character_getActiveIndex(), 0);
                func_80101FDC(actor, 7);
                _susubgame_stopCameras(actor, mem->unkAC);
                return 4;
            }
            return 3;
        case 0x49:
            if (_susubgame_movePlayerToMarker(actor, 1, 0x320, 0x1C8)) {
                _susubgame_switchPlayerToUcam(actor, mem->unkAC, 0, 0x20, 0);
                _chintrotext_showPending(1);
            } else {
                _chmrtannoy_playAlarmSound();
                _susubgame_setPlayerViews(actor, mem->unkAC, 5, 1, 0);
                _subaddiedialog_show(actor->marker, 0xCEC, 7, actor->position, 0xA3);
                character_setControlState(character_getActiveIndex(), 2);
            }
            break;
        case 0x57:
            return _susubgame_handleDialogCamera(actor, mem->unkAC, arg2 & 0xFFFF, (arg2 & 0xFFFF0000) >> 16);
        case 0x32:
            _chmrtannoy_playAlarmSound();
            _subaddiedialog_show(actor->marker, game_isReplayMinigame() ? 0x1385 : 0x1344, 0x46, actor->position, 0xA3);
            character_setControlState(character_getActiveIndex(), 2);
            break;
    }
    return 1;
}

void chfactorytwinklies_freeMinigame(s32 arg0) {
    s32 mem;

    mem = actor_getAdditionalMem(arg0, 0);
    player_setHealthHudHidden(0);
    if (meter_isActive(0) != 0) {
        func_800CE88C(0, 0);
    }
    if (_susubgame_getState(arg0, mem + 0xAC) != 0) {
        _susubgame_stopCameras(arg0, mem + 0xAC);
    }
    func_800FDC28(0);
}

void func_800CE8D8(s32, f32, s32);

void chfactorytwinklies_startMinigame(Actor *this) {
    f32 t;

    _subaddiemulti_resetPlayerControlState(this);
    func_80101FDC(this, 3);
    t = 60.0f;
    func_800CE8D8(0, t, (s32)t);
    func_800CE88C(0, 1);
    *(f32 *)((u8 *)this + 0x58) = 0.01f;
    if (flag_getValue(FLAG2_6A7_UNK)) {
        _subaddiemulti_restorePlayerPositions(0x17);
    }
    func_800FDC28(0xC);
}

void _susubgame_switchPlayerToUcam(Actor*, void*, s32, s32, s32);
void _susubgame_setPlayerViews(Actor*, s32, s32, s32, s32);
void _gcfrontend_markEntryComplete(s32);
void _gcfrontend_resetAction();
void _gcfrontend_resetCurrentAction();
u32 _gcgoto_warpToMap(u32, u32);
void _subaddiefade_startFadeOut(Actor*);
void collectable_spawnItem(u32, s32, f32*, u32, ActorMarker*);

typedef struct {
    s32 unk0[8];
    s32 unk20[8];
    s32 unk40[8][3];
    s32 unkA0;
    s32 unkA4;
    s32 unkA8;
    u8 unkAC[4];
} Struct_chfactorytwinklies_748;

void character_setControlState(s32, s32);
Actor *_subaddiefind_findActorByPropId(s32, s32);
s32 game_isReplayMinigame();
s32 actor_disableCollision(Actor *);

void chfactorytwinklies_setResultState(Actor *actor, s32 arg1, s32 arg2) {
    Struct_chfactorytwinklies_748 *mem = actor_getAdditionalMem(actor, 0);
    Actor *other;

    switch (arg1) {
        case 0x1344:
        case 0x1385:
            if (arg2 > 0) {
                _susubgame_switchPlayerToUcam(actor, mem->unkAC, 6, 0x20, 0);
                _subaddiedialog_show(actor->marker, 0x1345, 0x44, NULL, 0xA3);
                func_80108B04(actor, 0);
            } else {
                _susubgame_setPlayerViews(actor, mem->unkAC, 5, 1, 0);
                _subaddiedialog_show(actor->marker, 0xCEC, 7, NULL, 0xA3);
            }
            _gcfrontend_markEntryComplete(0x6D);
            break;
        case 0x1345:
            _susubgame_setPlayerViews(actor, mem->unkAC, 5, 1, 0);
            _subaddiedialog_show(actor->marker, 0xCEC, 7, NULL, 0xA3);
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
                _gcgoto_warpToMap(0x10A, 1);
            } else {
                other = _subaddiefind_findActorByPropId(0x21A, 0);
                if (other != NULL) {
                    _subaddiefade_startFadeOut(other);
                    actor_disableCollision(other);
                }
                _susubgame_stopCameras(actor, mem->unkAC);
            }
            break;
        case 0xCEC:
            _susubgame_stopCameras(actor, mem->unkAC);
            chfactorytwinklies_startMinigame(actor);
            break;
        case 0x1346:
            _susubgame_switchPlayerToUcam(actor, mem->unkAC, 0x15, 0x10, 0);
            collectable_spawnItem(0x3B, 1, 0, 1, 0);
            break;
        case 0x1347:
        case 0x1374:
        case 0x1375:
        case 0x1376:
            _subaddiedialog_show(actor->marker, 0xCEB, 0x46, NULL, 0xA3);
            break;
    }
}

s32 chfactorytwinklies_getScore(Actor *actor, s32 arg1, s32 arg2) {
    s32 *mem = actor_getAdditionalMem(actor, 0);

    switch (arg1) {
    case 0x1347:
        return mem[character_getActiveIndex()];
    case 0x1345:
        return 0x28;
    case 0x1375:
    case 0x1385:
        return func_800D211C(0x83);
    default:
        return 0;
    }
}

void ml_vec3f_copy(f32 dst[3], f32 src[3]);
s32 rand_iBounded(s32, s32);
void gcbound_getRandomPoint(s32, f32[3]);
Actor *func_80108528(s32, f32 *, s32, Actor **);

void chfactorytwinklies_spawnTwinkly(Actor *actor, s32 arg1) {
    Struct_chfactorytwinklies_48 *mem;
    Actor *child;
    f32 sp2C[3];
    s32 pad[2];

    if (arg1 == 0 || arg1 == 1 || arg1 == 2) {
        mem = actor_getAdditionalMem(actor, 0);
        if (_susubgame_getState(actor, mem->unkAC)) {
            ml_vec3f_copy(sp2C, actor->position);
        } else {
            gcbound_getRandomPoint(actor->unk70_25 - 1, sp2C);
        }
        sp2C[1] = 0.0f;
        child = func_80108528(arg1 + 0x443, sp2C, rand_iBounded(0, 0x167), &actor);
        child->unk3C = actor->marker;
        child->actorData[5] = arg1;
        child->marker->unk28_13 = _susubgame_getState(actor, mem->unkAC);
    }
}

void func_800FC6B0(s32);
s32 collectable_isSpawned(s32, s32);
s32 game_isReplayMinigame();
s32 func_800D2054(s32, s32, s32);

s32 chfactorytwinklies_getResultDialog(Actor *arg0, s32 *arg1) {
    s32 *mem;
    s32 score;
    s32 text;
    s32 newRecord;
    s32 pad2C;
    s32 won;
    s32 spawned;
    s32 replay;
    s32 result;

    mem = actor_getAdditionalMem(arg0, 0);
    score = mem[character_getActiveIndex()];
    spawned = collectable_isSpawned(0x3B, 1);
    replay = game_isReplayMinigame();
    result = func_800D2054(0, 0x83, score);
    newRecord = result == 1 && (spawned || replay);
    func_800FDC28(0, won = (score >= 40) != 0 && !spawned && !replay);
    func_800FC6B0((won || newRecord) ? 0x16 : 0x17);
    *arg1 = 6;
    if (won) {
        text = 0x1346;
    } else if (newRecord) {
        text = 0x1347;
    } else if (!game_isReplayMinigame()) {
        if (spawned) {
            if (!result) {
                text = 0x1376;
            } else {
                text = 0x1375;
            }
        } else {
            text = 0x1374;
        }
    } else {
        text = 0xCEB;
        *arg1 = 0x46;
    }
    return text;
}

void chfactorytwinklies_updatePlayerScale(Actor *this) {
    Struct_chfactorytwinklies_48 *mem;
    s32 i;
    s32 total;

    mem = (Struct_chfactorytwinklies_48 *)actor_getAdditionalMem(this, 0);
    for (i = 0; i < _gcstatusDll_getPlayerCount(); i++) {
        total = mem->unk40[i][0] + mem->unk40[i][1] + mem->unk40[i][2];
        character_setScale(i, ml_map_f(total, 0.0f, 10.0f, 1.0f, 0.6f));
    }
}

void chfactorytwinklies_actor44D_init(Actor *actor) {
    Struct_chfactorytwinklies_1A0 *mem = actor_getAdditionalMem(actor, 0);
    s32 i;

    player_setHealthHudHidden(1);
    for (i = 0; i < _gcstatusDll_getPlayerCount(); i++) {
        mem->unk0[i] = 0;
        mem->unk40[i][0] = 0;
        mem->unk40[i][1] = 0;
        mem->unk40[i][2] = 0;
        player_setModelFlags(character_getPlayerState(i), 1);
        hud_setItemIcon(i + 0xC3, i + 0x5B);
    }
    _subaddiemulti_warpPlayersToProps(0xA);
}

void chfactorytwinklies_actor44D_update(Actor *actor) {
    f32 temp_f0;
    s32 kind;
    s32 count2;
    s32 count;
    count2 = actor->unk70_10;
    switch (count2) {
        case 1:
            if ((!gctransitionDll_isMapTransitionActive()) && (!flag_getValue(FLAG2_6AD_CURRENTLY_SHOWING_INTROTEXT))) {
                _chmrtannoy_playAlarmSound();
                _subaddiedialog_show(actor->marker, 0xCEC, 7, NULL, 0xA3);
                func_80101FDC(actor, 2);
            }
            break;

        case 3:
            chfactorytwinklies_updateScoreHud(actor, 0);
            chfactorytwinklies_updatePlayerScale(actor);
            if (meter_isEmpty(0)) {
                chfactorytwinklies_showResults(actor);
                break;
            }
            count = _subaddiefind_countActorsByPropId(0x444);
            count2 = _subaddiefind_countActorsByPropId(0x443);
            if (((_subaddiefind_countActorsByPropId(0x445) + count2) + count) < 4) {
                if (timer_countDownRepeating(&actor->unk58, rand_fBounded(1.0f, 1.199997f) / _gcstatusDll_getPlayerCount())) {
                    temp_f0 = rand_f();
                    if (temp_f0 < 0.25f) {
                        kind = 0;
                    } else {
                        kind = 2;
                        if (temp_f0 < 0.6f) {
                            kind = 1;
                        } else {
                            kind = 2;
                        }
                    }
                    func_80108B04(actor, kind);
                }
            }
            break;

        case 5:

        case 6:
            chfactorytwinklies_updateScoreHud(actor, 1);
            break;
    }
}

s32 chfactorytwinklies_actor44D_eventHandler(Actor *actor, ActorEventId event, s32 arg2) {
    s16 *payload = (s16 *)&arg2;

    switch (event) {
        case 0x2E:
            chfactorytwinklies_setReplayState(actor, payload[0], payload[1]);
            break;
        case 0x30:
            return chfactorytwinklies_getPlacement((s32)actor, payload[0], payload[1]);
        case 0x3D:
            chfactorytwinklies_spawnTwinkly(actor, arg2);
            break;
        case 0x95:
            _subaddiemulti_setPlayerControlPosition(0, 0);
            _subaddiemulti_restorePlayerPositions(0);
            break;
        default:
            return 0;
    }
    return 1;
}

void chfactorytwinklies_setReplayState(Actor *this, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0xCEC:
            chfactorytwinklies_startMinigame(this);
            break;
        case 0x1348:
        case 0x1349:
            _subaddiemulti_resetPlayerControlState(this);
            func_80101FDC(this, 6);
            _gcfrontend_resetCurrentAction();
            break;
    }
}

s32 chfactorytwinklies_getPlacement(s32 arg0, s32 arg1, s32 arg2) {
    if (arg1 == 0x1348) {
        return (*(s32 *)((s8 *)(actor_getAdditionalMem(arg0, 0)) + 0xA0)) + 1;
    }
    return 0;
}

typedef struct {
    s32 unk0[8];
    s32 unk20[8];
    s32 unk40[8][3];
    s32 unkA0;
} Struct_chfactorytwinklies_11B0;

void jiggyscore_setPlayerScore(s32, s32);

void chfactorytwinklies_showResults(Actor *actor) {
    Struct_chfactorytwinklies_11B0 *mem;
    s32 scores[8];
    s32 best;
    s32 i;
    s32 j;
    s32 k;
    s32 temp;
    s32 text;

    mem = (Struct_chfactorytwinklies_11B0 *) actor_getAdditionalMem(actor, 0);
    best = -1;
    for (i = 0; i < _gcstatusDll_getPlayerCount(); i++) {
        scores[i] = mem->unk0[i];
        if (best < scores[i]) {
            best = scores[i];
        }
        jiggyscore_setPlayerScore(i, scores[i]);
    }
    for (i = 0; i < _gcstatusDll_getPlayerCount(); i++) {
        if (best == scores[i]) {
            mem->unk20[i] = 1;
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
        for (k = 0; mem->unk0[k] != scores[0]; k++) {
        }
        mem->unkA0 = k;
        text = 0x1348;
    } else {
        text = 0x1349;
    }
    _subaddiemulti_setPlayerControlPosition(0, 0);
    func_80101FDC(actor, 5);
    _subaddiedialog_show(actor->marker, text, 6, NULL, 0xA3);
}

void hud_triggerItemAnimation(s32);
void chfactorytwinklies_updateScoreHud(Actor *actor, s32 playSounds) {
    Struct_chfactorytwinklies_1A0 *mem = (Struct_chfactorytwinklies_1A0 *) actor_getAdditionalMem(actor, 0);
    s32 i;
    for (i = 0; i < _gcstatusDll_getPlayerCount(); i++) {
        s32 sound = i + 0xC3;
        func_800D24E8(sound, mem->unk0[i], 0);
        if (playSounds != 0 && mem->unk20[i] != 0) {
            hud_triggerItemAnimation(sound);
        }
    }
}

void chfactorytwinklies_actor446_init(Struct_factory_twinklies_arg0 *arg0) {
    s32 temp_v0;

    temp_v0 = ((u32) arg0->unk76 >> 7) - 0x32;
    arg0->unk2C = temp_v0;
    switch (temp_v0) {                              /* irregular */
    case 0:
        arg0->unk28 = 0x20000000;
        return;
    case 1:
        arg0->unk28 = 0x10000000;
        return;
    case 2:
        arg0->unk28 = 0x08000000;
        return;
    }
}

Actor *actorList_getFromMarker(ActorMarker *);
void character_getBodyPointPosition(s32, s32, f32[3]);

typedef struct {
    s32 unk0[9];
    u8 pad24[0x1C];
    s32 unk40[9][3];
} Struct_chfactorytwinklies_14B0;

void chfactorytwinklies_actor446_update(Actor *arg0) {
    Struct_chfactorytwinklies_14B0 *mem;
    s32 i;
    s32 points;
    s32 value;
    f32 sp44[3];
    s32 pad;

    mem = actor_getAdditionalMem(actorList_getFromMarker(arg0->unk3C), 0);
    if (meter_isActive(0) && !meter_isEmpty(0)) {
        for (i = 0; i < _gcstatusDll_getPlayerCount(); i++) {
            if (character_isStable(i) && (character_getFloorProperties(i) & arg0->actorData[4])) {
                value = mem->unk40[i][arg0->actorData[5]];
                if (value > 0) {
                    points = (3 - arg0->actorData[5]) * value;
                    mem->unk0[i] += points;
                    mem->unk40[i][arg0->actorData[5]] = 0;
                    character_getBodyPointPosition(i, 5, sp44);
                    _chscorepoints_queueSpawn(points, i, sp44, 1);
                    func_80108B04(arg0, i);
                }
            }
        }
    }
}

s32 rand_iBounded(s32, s32);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);

typedef struct {
    u8 pad0[0x10];
    f32 unk10[3];
    f32 unk1C[3];
} Struct_chfactorytwinklies_1608;

s32 map_getCurrent(void);
Actor *_subaddiefind_findActorByPropId(s32, s32);
Actor *func_80108528(s32, f32 *, s32, Actor **);
void actor_setScale(Actor *, f32);

s32 chfactorytwinklies_actor446_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    Struct_chfactorytwinklies_1608 *mem;
    Actor *child;
    f32 sp24[3];
    Actor *other;

    switch (arg1) {
        case 0x3D:
            character_getBodyPointPosition(arg2, 5, sp24);
            child = func_80108528(actor->actorData[5] + 0x443, sp24, rand_iBounded(0, 0x167), &actor);
            mem = actor_getAdditionalMem(child, 0);
            ml_vec3f_copy(mem->unk1C, actor->position);
            ml_vec3f_copy(mem->unk10, sp24);
            func_80101FDC(child, 5);
            actor_setScale(child, 0.2f);
            break;
        case 0x95:
            if (map_getCurrent() == 0x17D) {
                other = _subaddiefind_findActorByPropId(0x44D, 0);
            } else {
                other = _subaddiefind_findActorByPropId(0x442, 0);
            }
            actor->unk3C = other->marker;
            break;
        default:
            return 0;
    }
    return 1;
}

void actor_setCollisionScale(Actor*, f32);
s32 _subaddieDll_updateActorSurface(Actor*);
void _subaddierouteDll_initSearchResult(Actor*, void*, f32*);
void _subaddierouteDll_cacheRouteNodes(Actor*);
s32 light_createNew(void);
void light_setNearFar(s32, f32, f32);
void light_setColors(s32, u32[3]);
void sfxsource_playPooled(s32, s32, f32[3], s32*);
s32 actor_disableCollision(Actor*);

f32 chfactorytwinklies_getRandomMoveSpeed(Struct_factory_twinklies_arg0 *);
f32 chfactorytwinklies_getMoveLifetime(Struct_factory_twinklies_arg0 *);

typedef struct {
    u8 pad0[0xC];
    s32 unkC;
} Struct_chfactorytwinklies_171C;

void chfactorytwinklies_initTwinkly(Actor *actor) {
    Struct_chfactorytwinklies_171C *mem = actor_getAdditionalMem(actor, 0);

    actor_setCollisionScale(actor, 0.3f);
    if (actor->unk70_10 == 1) {
        actor->position[1] -= 250.0f;
        actor->actorDataf[4] = 0.6f;
        actor->actorDataf[6] = chfactorytwinklies_getRandomMoveSpeed((Struct_factory_twinklies_arg0 *) actor);
        actor->unk58 = chfactorytwinklies_getMoveLifetime((Struct_factory_twinklies_arg0 *) actor);
        _subaddieDll_updateActorSurface(actor);
        _subaddierouteDll_initSearchResult(actor, mem, actor->position);
        _subaddierouteDll_cacheRouteNodes(actor);
        mem->unkC = 0;
        *(s32 *) &actor->unk50 = light_createNew();
        light_setNearFar(*(s32 *) &actor->unk50, 500.0f, 800.0f);
        light_setColors(*(s32 *) &actor->unk50, D_808023C8_chfactorytwinklies[actor->actorData[5]]);
        if (actor->marker->unk28_13) {
            actor->unk64_24 = FALSE;
            actor->unk58 = 5.5f;
        }
        sfxsource_playPooled(4, actor->unk70_0, actor->position, D_808023EC_chfactorytwinklies);
    } else {
        sfxsource_playPooled(4, actor->unk70_0, actor->position, D_80802400_chfactorytwinklies);
        actor_disableCollision(actor);
        actor->unk58 = 1.2f;
        actor->unk64_24 = FALSE;
    }
}

typedef struct {
    u8 pad0[6];
    u16 unk6;
    u8 pad8[4];
    s32 unkC;
    f32 unk10[3];
    f32 unk1C[3];
} Struct_chfactorytwinklies_18A0;

f32 time_getDelta(void);
s32 actor_disableCollision(Actor *);
void _subaddiefade_startFadeOut(Actor *);
s32 chfactorytwinklies_updateSink(Actor *);
s32 chfactorytwinklies_raiseFromRoom(Actor *);
f32 _subaddiejoy_updateStickMovement(Actor *, f32 *, s32);
void func_80102BF8(Actor *, f32, f32, f32);
void actor_moveWithScale(Actor *, u32, f32);
s32 _subaddierouteDll_isUpdateFrame(Actor *);
void _subaddierouteDll_updateIdealYaw(Actor *, void *, s32, f32, f32, f32);
void _subaddierouteDll_updateRandomYaw(Actor *, void *, s32, u32, f32, s32, s32);
s32 _subaddierouteDll_findOpenRouteDirection(Actor *, void *, f32, f32, f32, s32);
f32 ml_moveTowards_f(f32, f32, f32);
s32 timer_reachedZero(f32 *);
void actor_mark_delete(Actor *);
s32 _chlightfader_updateLight(s32, f32, s32);
f32 func_800F3780(f32, f32 *, s16);
f32 actor_getAnimTimer(Actor *);
s32 actor_isAnimAt(Actor *, f32);
f32 ml_mapEaseInOut_f(f32, f32, f32, f32, f32);
void ml_vec3f_interpolate(f32 *, f32 *, f32 *, f32);
f32 func_80013970(f32);
void light_setPosition(s32, f32[3]);
void actor_getCenterPosition(Actor *, f32 *);
f32 chfactorytwinklies_getSpeed(Struct_factory_twinklies_arg0 *);

void chfactorytwinklies_updateTwinkly(Actor *actor) {
    Struct_chfactorytwinklies_18A0 *mem = (Struct_chfactorytwinklies_18A0 *) actor_getAdditionalMem(actor, 0);
    f32 delta = time_getDelta();
    f32 speed;
    f32 joy;
    s32 pad;
    s32 done;
    f32 progress;
    f32 lightPosition[3];

    if (actor->unk70_10 != 4 && meter_isEmpty(0) && !actor->marker->unk28_13) {
        if (*(s32 *) &actor->unk50 != 0) {
            *(s32 *) &actor->unk50 = _chlightfader_updateLight(*(s32 *) &actor->unk50, 0.65f, 2);
        }
        actor_disableCollision(actor);
        func_80101FDC(actor, 4);
        _subaddiefade_startFadeOut(actor);
    }
    switch (actor->unk70_10) {
        case 1:
            if (chfactorytwinklies_updateSink(actor)) {
                func_80101FDC(actor, 2);
            }
            break;
        case 2:
            speed = func_800F3780(actor_getAnimTimer(actor), D_808021C0_chfactorytwinklies, 5);
            if (actor_isAnimAt(actor, 0.25f)) {
                sfxsource_playPooled(2, actor->unk70_0, actor->position, D_80802414_chfactorytwinklies);
            }
            if (actor->unk64_29) {
                joy = _subaddiejoy_updateStickMovement(actor, &actor->unk54, 3);
                actor->actorDataf[3] = chfactorytwinklies_getSpeed((Struct_factory_twinklies_arg0 *) actor) * 1.4f;
                func_80102BF8(actor, 0.2f, 8.0f, 600.0f);
                actor_moveWithScale(actor, 0x201025, joy * speed);
            } else {
                if (_subaddierouteDll_isUpdateFrame(actor)) {
                    _subaddierouteDll_findOpenRouteDirection(actor, mem, actor->rotation[1], actor->unk54, 400.0f, 0x4802);
                    mem->unkC = mem->unk6;
                }
                _subaddierouteDll_updateRandomYaw(actor, mem, mem->unkC, 0x3F, 0.4f, 0x14, 0x28);
                _subaddierouteDll_updateIdealYaw(actor, mem, mem->unkC, 0.2f, 4.0f, 200.0f);
                actor->actorDataf[3] = ml_moveTowards_f(actor->actorDataf[3], actor->actorDataf[6], delta * 800.0f);
                if (!actor->marker->unk28_13) {
                    actor_moveWithScale(actor, 0x1325, speed);
                }
            }
            if (timer_reachedZero(&actor->unk58)) {
                if (*(s32 *) &actor->unk50 != 0) {
                    *(s32 *) &actor->unk50 = _chlightfader_updateLight(*(s32 *) &actor->unk50, 1.0f, 2);
                }
                func_80101FDC(actor, 3);
                actor->actorDataf[4] = 0.6f;
                actor->unk64_24 = FALSE;
            }
            break;
        case 3:
            if (!actor->unk64_19 && ml_map_f(actor->actorDataf[4], 0.0f, 0.6f, 1.0f, 0.0f) > 0.3f) {
                actor->unk74_20 = FALSE;
                sfxsource_playPooled(5, actor->unk70_0, actor->position, D_80802428_chfactorytwinklies);
                actor->unk64_19 = TRUE;
            }
            if (chfactorytwinklies_raiseFromRoom(actor)) {
                actor_mark_delete(actor);
            }
            break;
        case 5:
            done = timer_reachedZero(&actor->unk58);
            progress = ml_mapEaseInOut_f(actor->unk58, 0.0f, 1.2f, 1.0f, 0.0f);
            actor->rotation[0] += time_getDelta() * 100.0f;
            actor->rotation[1] += time_getDelta() * 60.0f;
            actor->scale = ml_moveTowards_f(actor->scale, 1.0f, 2.0f * time_getDelta());
            ml_vec3f_interpolate(actor->position, mem->unk10, mem->unk1C, progress);
            actor->position[1] += 80.0f * func_80013970(progress * 180.0f);
            if (done) {
                actor_mark_delete(actor);
            }
            break;
        case 4:
            break;
    }
    if (*(s32 *) &actor->unk50 != 0) {
        actor_getCenterPosition(actor, lightPosition);
        lightPosition[1] += 100.0f;
        light_setPosition(*(s32 *) &actor->unk50, lightPosition);
    }
}

s32 _chlightfader_updateLight(s32, f32, s32);
void chfactorytwinklies_fadeLight(u8 *arg0) {
    s32 p = *(s32 *)(arg0 + 0x50);
    if (p != 0) {
        *(s32 *)(arg0 + 0x50) = _chlightfader_updateLight(p, 1.0f, 2);
    }
}

s32 chfactorytwinklies_handleCollectEvent(Actor *this, ActorEventId event, void *arg2) {
    switch (event) {
        case 0x3E:
            chfactorytwinklies_collect(this, (*(ActorMarker **)&arg2)->unk18_5);
            break;
        default:
            return 0;
    }
    return 1;
}

s32 func_800B53A4(s32);
void actor_getCenterPosition(Actor *, f32 *);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
void particleEmitter_setAsset(s32, s32);
void particleEmitter_emitN(s32, s32);
void sfxsource_playPooled(s32, s32, f32[3], s32 *);

typedef struct {
    u8 pad0[0x40];
    s32 unk40[1][3];
} Struct_chfactorytwinklies_1DD8;

void chfactorytwinklies_collect(Actor *this, s32 arg1) {
    Actor *other;
    Struct_chfactorytwinklies_1DD8 *mem;
    s32 p;
    f32 sp28[3];

    other = actorList_getFromMarker(*(ActorMarker **)((u8 *)this + 0x3C));
    mem = actor_getAdditionalMem(other, 0);
    p = func_800B53A4(0xC);
    actor_getCenterPosition(this, sp28);
    func_800BABB8(p, sp28, sp28, 1.0f, D_8080243C_chfactorytwinklies);
    particleEmitter_setAsset(p, D_80802478_chfactorytwinklies[*(s32 *)((u8 *)this + 0x2C)]);
    particleEmitter_emitN(p, 0xC);
    mem->unk40[arg1][*(s32 *)((u8 *)this + 0x2C)]++;
    sfxsource_playPooled(1, *(s32 *)((u8 *)this + 0x70) & 1, this->position, D_80802468_chfactorytwinklies);
    actor_mark_delete(this);
}

f32 rand_fBounded(f32, f32);

f32 chfactorytwinklies_getRandomMoveSpeed(Struct_factory_twinklies_arg0 *arg0) {
    s32 temp_v0;

    temp_v0 = arg0->unk2C;
    switch (temp_v0) {                              /* irregular */
    case 0:
        return rand_fBounded(800.0f, 900.0f);
    case 1:
        return rand_fBounded(600.0f, 700.0f);
    default:
        return rand_fBounded(400.0f, 500.0f);
    }
}

f32 chfactorytwinklies_getSpeed(Struct_factory_twinklies_arg0 *arg0) {
    s32 temp_v0;

    temp_v0 = arg0->unk2C;
    switch (temp_v0) {                              /* irregular */
    case 0:
        return 900.0f;
    case 1:
        return 700.0f;
    default:
        return 500.0f;
    }
}

f32 chfactorytwinklies_getMoveLifetime(Struct_factory_twinklies_arg0 *arg0) {
    s32 temp_v0;

    temp_v0 = arg0->unk2C;
    switch (temp_v0) {                              /* irregular */
    case 0:
        return rand_fBounded(4.0f, 4.0f);
    case 1:
        return rand_fBounded(4.0f, 4.0f);
    default:
        return rand_fBounded(4.0f, 4.0f);
    }
}

s32 chfactorytwinklies_updateSink(Actor *actor) {
    s32 done = timer_reachedZero(&actor->actorDataf[4]);
    actor->position[1] = ml_mapEaseInOut_f(actor->actorDataf[4], 0.0f, 0.6f, 0.0f, -250.0f);
    return done;
}

s32 chfactorytwinklies_raiseFromRoom(Actor *actor) {
    s32 done = timer_reachedZero(&actor->actorDataf[4]);

    actor->position[1] = ml_mapEaseInOut_f(actor->actorDataf[4], 0.0f, 0.6f, -250.0f, 0.0f);
    return done;
}
