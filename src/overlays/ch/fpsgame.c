#include "common.h"
#include "ba/playerstate.h"
#include "core2/1ED4E30.h"
#include "core2/1ED68A0.h"
#include "gc/frontend.h"
#include "su/deathmatch.h"

typedef struct {
    ActorMarker *marker;
    u32 unk4;
} Struct_chfpsgame_egg;

typedef struct {
    s32 count;
    Struct_chfpsgame_egg items[10];
} Struct_chfpsgame_eggs;

typedef struct {
    s32 unk0;
    f32 unk4;
} Struct_chfpsgame_player;

typedef struct {
    u8 unk0[0x51C]; // state of _sumultiscore
} Struct_chfpsgame_score;

typedef struct {
    s32 unk0; // number of players
    s32 unk4; // flags
    s32 unk8;
    f32 unkC;
    f32 unk10;
    Struct_chfpsgame_score score;
    Struct_chfpsgame_player unk530[4];
    s32 unk550; // state
    f32 unk554;
    u8 unk558;
    u8 unk559;
    u8 unk55A; // minutes left
    u8 unk55B; // seconds left
    f32 unk55C;
    f32 unk560;
    f32 unk564;
    Struct_chfpsgame_eggs unk568[4];
} Struct_chfpsgame_mem;

void _bainvisible_setTransitionAlpha(PlayerState *, s32, f32, f32);
void _bsfirstp_setDeathmatchCapacity(void *, s32);
void _bsfirstp_setMinigameHealth(void *, s32, s32);
u32 _bsfirstp_getMapActorValue(s32, s32, s32);
void _fxdialog_setPosition(s32, s32);
void _fxdialog_setScale(f32);
void _fxdialog_drawIcon(GraphicsBuffers *, s32, s32, f32, f32, s32, s32);
s32 _gcstatusDll_getPlayerCount(void);
s32 _gcstatusDll_getPlayerCharacter();
s32 _gcstatusDll_getGameStatus(void);
s32 _gcstatusDll_getWinner(void);
s32 _gcstatusDll_getPlayerTeam(s32);
s32 _gcstatusDll_getTimeLimitMinutes(void);
s32 _gcstatusDll_entrypoint_19(void);
s32 _suegg_getOwnerIndex(ActorMarker *);
void _sumultiscore_init(void *);
void _sumultiscore_addEntryType(void *, s32, s32, s32);
void _sumultiscore_showPlayerEntry(void *, s32, s32, s32);
void _sumultiscore_update(void *);
void _sumultiscore_addValue(void *, s32, s32, s32);
s32 _sumultiscore_getValue(void *, s32, s32);
void _sumultiscore_setValue(void *, s32, s32, s32);
void _sumultiscore_blinkEntry(void *, s32);
void _sumultiscore_setTimer(void *, s32, s32, f32);
s32 _badeathmatch_getCount(PlayerState*, s32);
void _bainvisible_reset(PlayerState*);
s32 _gccubesearch_findPropsByActorId(s32, Prop**, s32);
s32 _subaddiedialog_show(ActorMarker*, u32, u32, f32*, u32);
void* actor_getAdditionalMem(Actor*, u32);
Actor *actor_spawnWithYaw_s16(s32 id, s16 pos[3], u32 yaw);
Actor *actorList_getFromMarker(ActorMarker *);
s32 character_existsAtIndex(s32);
u32 character_getActiveIndex(void);
s32 character_getControllerIndex(s32);
s32 character_getMaxCharacters();
PlayerState* character_getPlayerState(s32 arg0);
s32 character_getTransform(s32);
void character_setRotation(s32, f32*);
s32 controller_isPressed(s32, u16);
s32 event_sendToActor(Actor*, ActorEventId, s32);
s32 event_sendToActorByMarker(ActorMarker*, ActorEventId, s32);
s32 func_8001211C(void);
void player_setModelDrawEnabled(PlayerState*, s32);
void player_setOwnViewportModelEnabled(PlayerState*, s32);
void func_800A38F0(PlayerState *, s32, s32);
s32 camera_getViewport(PlayerState*);
void jiggyscore_setPlayerScore(s32, s32);
void graphics_startTextDraw(GraphicsBuffers *);
void graphics_stopTextDraw(GraphicsBuffers *);
s32 gctransitionDll_isMapTransitionActive();
void gctransitionDll_startTransitionStyle(s32, s32);
s32 gctransitionDll_isStyleComplete(s32);
s32 gctransitionDll_isStyleActive(s32);
s32 actor_getDrawListIndex();
void player_setUpdateFlag(PlayerState*, s32);
s32 character_checkInterruptWithFloat(s32, s32, f32);
void character_setControlsLocked(u32, s32);
void character_warpToPosition(s32, f32*);
void event_sendToAllActors(s32, s32);
void actor_setDrawListMask(Actor*, u32);
void graphics_drawString(GraphicsBuffers*, s32, s32, char*);
void graphics_resetTextParams(void);
void graphics_setTextAlpha(s32 Transparency);
void graphics_setTextColors(s32, s32, s32);
void graphics_setTextFont(s32 Font);
s32 map_getCurrent(void);
s32 ml_max_i(s32, s32);
s32 ml_min_i(s32, s32);
int ml_timer_update(f32* timer, f32 delta);
f32 ml_vec3f_distance_sq(f32[3], f32[3]);
s32 player_getMaxHealth(PlayerState*);
void player_setCurrentHealth(PlayerState *, s32);
f32 time_getDelta(void);
void chfpsgame_initTeamMatch(Actor *arg0, s32 arg1);
void chfpsgame_initEliminationMatch(Actor *arg0);
void chfpsgame_initTimedMatch(Actor *arg0);
void chfpsgame_initDeathmatch(Actor *arg0);
void chfpsgame_initLastPlayerStanding(Actor *arg0);
void chfpsgame_updatePlayerScore(Actor *arg0, s32 arg1, s32 arg2);
void chfpsgame_setMatchState(Actor *arg0, s32 arg1);
void chfpsgame_updateMatchState(Actor *arg0);
s32 chfpsgame_isMatchWon(Actor *arg0);
s32 chfpsgame_arePlayersEliminated(Actor *arg0);
void chfpsgame_updateTimedScore(Actor *arg0);
void chfpsgame_setPlayerTransition(Actor *arg0, s32 arg1, s32 arg2);
void chfpsgame_updatePlayerTransitions(Actor *arg0);
void chfpsgame_resetScores(Actor *arg0);
void chfpsgame_startMatchTimer(Actor *arg0);
void chfpsgame_resetMatchTimer(Actor *arg0);
int chfpsgame_updateMatchTimer(Actor *arg0);
void chfpsgame_setTimerWarning(Actor *arg0, f32 arg1);
s32 chfpsgame_isMatchTimerExpired(Actor *arg0);
void chfpsgame_drawMatchTimer(Actor *arg0, GraphicsBuffers *arg1);
void chfpsgame_clearEggLists(Actor *arg0);
void chfpsgame_notifyEggsReleased(Actor *arg0);
void chfpsgame_trackEgg(Actor *arg0, s32 arg1, ActorMarker *arg2);
void chfpsgame_checkNearbyEggs(Actor *arg0, s32 arg1, ActorMarker *arg2);
void chfpsgame_removeOldestEgg(Actor *arg0, s32 arg1);
void chfpsgame_untrackEgg(Actor *arg0, s32 arg1, ActorMarker *arg2);

void chfpsgame_update(Actor *arg0);
void func_80105834(Actor *);
void chfpsgame_draw(Actor *arg0, GraphicsBuffers *arg1);
void chfpsgame_free(Actor *arg0);
void chfpsgame_init(Actor *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chfpsgame_eventHandler(Actor *actor, s32 arg1, s32 arg2);

ActorData D_808021A0_chfpsgame = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x2C4,
    /*0x4*/ 0xFFFF,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chfpsgame_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chfpsgame_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x840,
    /*0x26*/ 0x400,
    /*0x28*/ chfpsgame_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0x6B8,
    /*0x32*/ 0,
    /*0x34*/ chfpsgame_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x8402,
    /*0x40*/ chfpsgame_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData* chfpsgame_getActorData()
{
    return &D_808021A0_chfpsgame;
}

void chfpsgame_setPlayerFlag(Actor *arg0, s32 arg1, s32 arg2) {
    Struct_chfpsgame_mem *temp_v0;

    temp_v0 = actor_getAdditionalMem(arg0, 0);
    if (arg2 != 0) {
        temp_v0->unk4 = (s32) (temp_v0->unk4 | (1 << arg1));
        return;
    }
    temp_v0->unk4 = (s32) (temp_v0->unk4 & ~(1 << arg1));
}

s32 chfpsgame_hasPlayerFlag(Actor *arg0, s32 arg1) {
    s32 var_v1;

    if (((Struct_chfpsgame_mem *)actor_getAdditionalMem(arg0, 0))->unk4 & (1 << arg1)) {
        var_v1 = 1;
    } else {
        var_v1 = 0;
    }
    return var_v1;
}

s32 chfpsgame_isButtonPressed(s32 arg0) {
    s32 pressed = 0;
    s32 i;

    for (i = 0; i < _gcstatusDll_getPlayerCount(); i++) {
        pressed |= controller_isPressed(i, arg0);
    }
    return pressed ? TRUE : FALSE;
}

void chfpsgame_setAllControlsLocked(s32 arg0) {
    s32 var_s0;

    var_s0 = 0;
    if (character_getMaxCharacters() > 0) {
        do {
            if (character_existsAtIndex(var_s0) != 0) {
                character_setControlsLocked(var_s0, arg0);
            }
            var_s0 += 1;
        } while (var_s0 < character_getMaxCharacters());
    }
}

void chfpsgame_spawnMapActors(Actor **arg0) {
    Actor *actor = *arg0;
    ActorMarker *marker = actor->marker;
    Prop *props[0x1C];
    s32 count;
    s32 map;
    s32 mode;
    s32 i;
    Actor *spawned;
    s32 id;

    count = _gccubesearch_findPropsByActorId(0x2BA, props, 0x1C);
    map = map_getCurrent();
    mode = _gcstatusDll_entrypoint_19();
    for (i = 0; i < count; i++) {
        switch (_bsfirstp_getMapActorValue(map, mode, props[i]->unk6_7 - 0x32)) {
            case 0:
                id = 0;
                break;
            case 1:
                id = 0x1C8;
                break;
            case 2:
                id = 0x1C9;
                break;
            case 3:
                id = 0x1CA;
                break;
            case 4:
                id = 0x1CB;
                break;
            case 5:
                id = 0x1CC;
                break;
            case 6:
                id = 0x2B8;
                break;
            case 7:
                id = 0x1CD;
                break;
        }
        if (id != 0) {
            spawned = actor_spawnWithYaw_s16(id, props[i]->position, props[i]->FlagOrRotation);
            spawned->unk74_7 = 0x33;
            actor = actorList_getFromMarker(marker);
        }
    }
    *arg0 = actor;
}

void chfpsgame_init(Actor *arg0) {
    Struct_chfpsgame_mem *sp24;
    s32 sp20;

    sp24 = actor_getAdditionalMem(arg0, 0);
    sp20 = _gcstatusDll_getGameStatus();
    sp24->unk4 = 0;
    chfpsgame_setMatchState(arg0, 0);
    chfpsgame_clearEggLists(arg0);
    sp24->unk0 = _gcstatusDll_getPlayerCount();
    switch (sp20) {
    case 1:
    case 4:
        chfpsgame_initTeamMatch(arg0, sp20);
        break;
    case 3:
        chfpsgame_initEliminationMatch(arg0);
        break;
    case 2:
        chfpsgame_initTimedMatch(arg0);
        break;
    case 6:
        chfpsgame_initDeathmatch(arg0);
        break;
    case 5:
        chfpsgame_initLastPlayerStanding(arg0);
        break;
    }
}

void chfpsgame_initTeamMatch(Actor *actor, s32 arg1) {
    Struct_chfpsgame_mem *mem = actor_getAdditionalMem(actor, 0);
    void *score = &mem->score;
    s32 status = _gcstatusDll_entrypoint_19();
    s32 i;
    void *ps;
    s32 x;

    for (i = 0; i < mem->unk0; i++) {
        ps = character_getPlayerState(i);
        x = _gcstatusDll_getPlayerCharacter(i);
        _bsfirstp_setDeathmatchCapacity(ps, status);
        _bsfirstp_setMinigameHealth(ps, 1, x);
    }
    _sumultiscore_init(score);
    _sumultiscore_addEntryType(score, 1, 0, 1);
    _sumultiscore_addEntryType(score, 2, 1, 1);
    _sumultiscore_addEntryType(score, 3, 2, 1);
    _sumultiscore_addEntryType(score, 4, 3, 0);
}

void chfpsgame_initEliminationMatch(Actor *actor) {
    Struct_chfpsgame_mem *mem = actor_getAdditionalMem(actor, 0);
    void *score = &mem->score;
    s32 i;
    void *ps;
    s32 x;

    for (i = 0; i < mem->unk0; i++) {
        ps = character_getPlayerState(i);
        x = _gcstatusDll_getPlayerCharacter(i);
        _bsfirstp_setDeathmatchCapacity(ps, 0);
        _bsfirstp_setMinigameHealth(ps, 3, x);
    }
    _sumultiscore_init(score);
    _sumultiscore_addEntryType(score, 2, 0, 1);
    _sumultiscore_addEntryType(score, 3, 2, 1);
}

void chfpsgame_initTimedMatch(Actor *actor) {
    Struct_chfpsgame_mem *mem = actor_getAdditionalMem(actor, 0);
    void *score = &mem->score;
    s32 status = _gcstatusDll_entrypoint_19();
    s32 i;
    void *ps;
    s32 x;

    for (i = 0; i < mem->unk0; i++) {
        ps = character_getPlayerState(i);
        x = _gcstatusDll_getPlayerCharacter(i);
        _bsfirstp_setDeathmatchCapacity(ps, status);
        _bsfirstp_setMinigameHealth(ps, 2, x);
    }
    _sumultiscore_init(score);
    _sumultiscore_addEntryType(score, 2, 0, 1);
    _sumultiscore_addEntryType(score, 3, 2, 1);
    _sumultiscore_addEntryType(score, 4, 3, 0);
}

void chfpsgame_initDeathmatch(Actor *actor) {
    Struct_chfpsgame_mem *mem = actor_getAdditionalMem(actor, 0);
    void *score = &mem->score;
    s32 i;
    void *ps;

    for (i = 0; i < mem->unk0; i++) {
        ps = character_getPlayerState(i);
        player_setCharacterMaxHealth(ps, 1);
        player_setCurrentHealth(ps, 1);
        _badeathmatch_entrypoint_11(ps, 1, 1);
    }
    _sumultiscore_init(score);
    _sumultiscore_addEntryType(score, 2, 0, 1);
}

void chfpsgame_initLastPlayerStanding(Actor *actor) {
    Struct_chfpsgame_mem *mem = actor_getAdditionalMem(actor, 0);
    u8 *score = mem->score.unk0;
    s32 winner = _gcstatusDll_getWinner();
    s32 i;
    void *ps;

    switch (mem->unk0) {
        case 2:
            mem->unk10 = 6.0f;
            break;
        case 3:
            mem->unk10 = 4.0f;
            break;
        case 4:
            mem->unk10 = 2.0f;
            break;
    }
    mem->unkC = mem->unk10;
    _sumultiscore_init(score);
    _sumultiscore_addEntryType(score, 2, 0, 1);
    _sumultiscore_addEntryType(score, 3, 2, 1);
    for (i = 0; i < mem->unk0; i++) {
        ps = character_getPlayerState(i);
        if (i == winner) {
            _badeathmatch_setCapacity(ps, 3, 0x19, 0x19);
            _badeathmatch_setEggType(ps, 3);
        } else {
            _badeathmatch_setCapacity(ps, 1, 1, -1);
            score[i * 0x13C + 0x86] = 0;
        }
    }
}

void chfpsgame_update(Actor *arg0) {
    chfpsgame_updatePlayerTransitions(arg0);
    chfpsgame_updateMatchState(arg0);
    chfpsgame_resetScores(arg0);
    chfpsgame_updateMatchTimer(arg0);
}

void chfpsgame_free(Actor *arg0)
{
}
s32 chfpsgame_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    Struct_chfpsgame_mem *mem = actor_getAdditionalMem(actor, 0);

    switch (arg1) {
        case 0x49:
            chfpsgame_spawnMapActors(&actor);
            break;
        case 0x70: {
            s32 player = arg2 & 0xF;
            s32 other = arg2 >> 4;

            switch (_gcstatusDll_getGameStatus()) {
                case 5:
                    if (_gcstatusDll_getWinner() == other) {
                        soundEffect_play(0x19);
                        chfpsgame_updatePlayerScore(actor, player, other);
                        mem->unkC = mem->unk10;
                    } else {
                        mem->unk8++;
                    }
                    break;
                case 3:
                    soundEffect_play(0x19);
                    chfpsgame_updatePlayerScore(actor, player, other);
                    break;
                case 6:
                    chfpsgame_updatePlayerScore(actor, player, other);
                    if (character_getTransform(other) == 0xC) {
                        mem->unk8++;
                    }
                    break;
                default:
                    chfpsgame_updatePlayerScore(actor, player, other);
                    mem->unk8++;
                    break;
            }
            break;
        }
        case 0x71: {
            s32 pad;

            if (_gcstatusDll_getGameStatus() == 6) {
                character_checkInterruptWithFloat(arg2, 0x83, 4.0f);
            } else {
                chfpsgame_setPlayerTransition(actor, arg2, 1);
            }
            mem->unk8--;
            break;
        }
        case 0x72:
            _sumultiscore_showPlayerEntry(&mem->score, arg2 & 0xF, 3, (arg2 >> 4) & 0xF);
            break;
        case 0x73: {
            s32 player;
            ActorMarker *marker = (ActorMarker *)arg2;

            player = _suegg_getOwnerIndex(marker);
            chfpsgame_trackEgg(actor, player, marker);
            break;
        }
        case 0x74: {
            s32 player;
            ActorMarker *marker = (ActorMarker *)arg2;

            player = _suegg_getOwnerIndex(marker);
            chfpsgame_untrackEgg(actor, player, marker);
            break;
        }
        case 0x75:
            _sumultiscore_setValue(&mem->score, arg2 & 0xFFFF, 4, (arg2 >> 16) & 0xFFFF);
            break;
        case 0x2E:
            if (*(s16 *)&arg2 == 0xCEC) {
                chfpsgame_setMatchState(actor, 2);
            }
            break;
        default:
            return 0;
    }
    return 1;
}

void chfpsgame_updatePlayerScore(Actor *actor, s32 player, s32 other) {
    Struct_chfpsgame_mem *local;
    s32 team;
    s32 sign;
    s32 i;

    local = (Struct_chfpsgame_mem *)actor_getAdditionalMem(actor, 0);
    team = _gcstatusDll_getPlayerTeam(player);
    sign = 1;
    if ((other >= 0) && (_gcstatusDll_getPlayerTeam(other) == team)) {
        sign = -1;
    }
    if (team < 4) {
        _sumultiscore_addValue(&local->score, player, 2, sign);
        _sumultiscore_setTimer(&local->score, player, 2, 0.75f);
    } else {
        for (i = 0; i < local->unk0; i++) {
            if (_gcstatusDll_getPlayerTeam(i) == team) {
                _sumultiscore_addValue(&local->score, i, 2, sign);
                _sumultiscore_setTimer(&local->score, i, 2, 0.75f);
            }
        }
    }
}

void chfpsgame_setMatchState(Actor *arg0, s32 arg1) {
    Struct_chfpsgame_mem *mem = actor_getAdditionalMem(arg0, 0);
    s32 i;
    s32 j;
    s32 k;
    s32 value;
    s32 best;

    switch (arg1) {
        case 0:
            chfpsgame_setAllControlsLocked(1);
            break;
        case 1:
            chfpsgame_setPlayerFlag(arg0, 0, 0);
            break;
        case 2:
            chfpsgame_setAllControlsLocked(0);
            actor_setDrawListMask(arg0, 0x18);
            chfpsgame_startMatchTimer(arg0);
            switch (character_getTransform(character_getActiveIndex())) {
                case 6:
                case 0xC:
                    func_800FDC28(0xC);
                    break;
            }
            break;
        case 3:
            mem->unk554 = 2.0f;
            chfpsgame_setPlayerFlag(arg0, 0, 1);
            break;
        case 4:
            chfpsgame_setAllControlsLocked(1);
            chfpsgame_setPlayerFlag(arg0, 0, 1);
            chfpsgame_resetMatchTimer(arg0);
            chfpsgame_notifyEggsReleased(arg0);
            event_sendToAllActors(0x78, 0);
            break;
        case 5:
            for (i = 0; i < mem->unk0; i++) {
                chfpsgame_setPlayerTransition(arg0, i, 4);
            }
            func_800FC6B0(0x16);
            switch (character_getTransform(character_getActiveIndex())) {
                case 6:
                case 0xC:
                    func_800FDC28(0);
                    break;
            }
            break;
        case 6:
            best = _sumultiscore_getValue(&mem->score, 0, 2);
            mem->unk554 = 5.0f;
            _sumultiscore_addEntryType(&mem->score, 5, 5, 2);
            for (j = 0; j < _gcstatusDll_getPlayerCount(); j++) {
                value = _sumultiscore_getValue(&mem->score, j, 2);
                _sumultiscore_setValue(&mem->score, j, 5, value);
                if (value == best) {
                    continue;
                }
                if (best < value) {
                    best = value;
                }
            }
            for (j = 0; j < _gcstatusDll_getPlayerCount(); j++) {
                if (_sumultiscore_getValue(&mem->score, j, 2) == best) {
                    _sumultiscore_blinkEntry(&mem->score, j);
                }
            }
            break;
        case 7:
            for (k = 0; k < _gcstatusDll_getPlayerCount(); k++) {
                jiggyscore_setPlayerScore(k, _sumultiscore_getValue(&mem->score, k, 2));
            }
            _gcfrontend_resetCurrentAction();
            break;
    }
    mem->unk550 = arg1;
}

void chfpsgame_updateMatchState(Actor *arg0) {
    Struct_chfpsgame_mem *mem = actor_getAdditionalMem(arg0, 0);
    s32 i;
    s32 pad;
    s32 done;

    switch (mem->unk550) {
        case 0:
            if (!gctransitionDll_isMapTransitionActive()) {
                _subaddiedialog_show(arg0->marker, 0xCEC, 0x22, NULL, 0x6F);
                chfpsgame_setMatchState(arg0, 1);
            }
            break;
        case 2:
            chfpsgame_updateTimedScore(arg0);
            if (chfpsgame_isMatchWon(arg0)) {
                chfpsgame_setMatchState(arg0, 4);
            } else if (chfpsgame_arePlayersEliminated(arg0)) {
                chfpsgame_setMatchState(arg0, 3);
            }
            break;
        case 3:
            chfpsgame_updateTimedScore(arg0);
            if (ml_timer_update(&mem->unk554, time_getDelta())) {
                chfpsgame_setMatchState(arg0, 4);
            } else if (chfpsgame_isMatchWon(arg0)) {
                chfpsgame_setMatchState(arg0, 4);
            }
            break;
        case 4:
            if (mem->unk8 == 0) {
                chfpsgame_setMatchState(arg0, 5);
            }
            break;
        case 5:
            done = TRUE;
            for (i = 0; i < mem->unk0; i++) {
                if (!gctransitionDll_isStyleComplete(camera_getViewport(character_getPlayerState(i)))) {
                    done = FALSE;
                    break;
                }
            }
            if (done) {
                chfpsgame_setMatchState(arg0, 6);
            }
            // fallthrough
        case 6:
            if (ml_timer_update(&mem->unk554, time_getDelta())) {
                chfpsgame_setMatchState(arg0, 7);
            } else if (mem->unk554 < 4.5f && chfpsgame_isButtonPressed(0xD000)) {
                chfpsgame_setMatchState(arg0, 7);
            }
            break;
    }
}

s32 chfpsgame_isMatchWon(Actor *arg0) {
    Struct_chfpsgame_mem *sp2C;
    s32 temp_s2;
    s32 var_s0;

    sp2C = actor_getAdditionalMem(arg0, 0);
    temp_s2 = _gcstatusDll_getTargetScore();
    if (chfpsgame_isMatchTimerExpired(arg0) != 0) {
        return 1;
    }
    if (temp_s2 != 0) {
        var_s0 = 0;
        if (_gcstatusDll_getPlayerCount() > 0) {
loop_5:
            if (_sumultiscore_getValue(&sp2C->score, var_s0, 2) == temp_s2) {
                return 1;
            }
            var_s0 += 1;
            if (var_s0 >= _gcstatusDll_getPlayerCount()) {
                goto block_8;
            }
            goto loop_5;
        }
    }
block_8:
    return 0;
}

s32 chfpsgame_arePlayersEliminated(Actor *arg0) {
    s32 i;
    s32 count;

    if (_gcstatusDll_getGameStatus() == 3) {
        count = 0;
        for (i = 0; i < _gcstatusDll_getPlayerCount(); i++) {
            count += _badeathmatch_getCount(character_getPlayerState(i), 1);
        }
        return count ? FALSE : TRUE;
    }
    return FALSE;
}

void chfpsgame_updateTimedScore(Actor *arg0) {
    Struct_chfpsgame_mem *mem = actor_getAdditionalMem(arg0, 0);

    if (_gcstatusDll_getGameStatus() == 5) {
        if (ml_timer_update(&mem->unkC, time_getDelta())) {
            soundEffect_play(0xE);
            mem->unkC = mem->unk10;
            chfpsgame_updatePlayerScore(arg0, _gcstatusDll_getWinner(), -1);
        }
    }
}

void chfpsgame_setPlayerTransition(Actor *arg0, s32 arg1, s32 arg2) {
    Struct_chfpsgame_mem *mem = actor_getAdditionalMem(arg0, 0);
    PlayerState *player = character_getPlayerState(arg1);
    f32 position[3];
    f32 rotation[3];

    switch (arg2) {
        case 1:
            gctransitionDll_startTransitionStyle(camera_getViewport(player), 0x13);
            _bainvisible_setTransitionAlpha(player, 1, 0.0f, 1.0f);
            _bainvisible_setTransitionAlpha(player, 2, 1.0f, 0.01f);
            break;
        case 2:
            func_800A38F0(player, 0, 0);
            player_setUpdateFlag(player, 0);
            player_setModelDrawEnabled(player, 0);
            mem->unk530[arg1].unk4 = 5.0f;
            break;
        case 3:
            gctransitionDll_startTransitionStyle(camera_getViewport(player), 0x12);
            if (_sudeathmatch_findSpawn(arg1, position, rotation)) {
                character_setRotation(arg1, rotation);
                character_warpToPosition(arg1, position);
            }
            player_setCurrentHealth(player, player_getMaxHealth(player));
            func_800A38F0(player, 1, 1);
            _bainvisible_reset(player);
            player_setModelDrawEnabled(player, 1);
            player_setOwnViewportModelEnabled(player, 1);
            player_setUpdateFlag(player, 1);
            character_checkInterruptWithFloat(arg1, 0x83, 0.0f);
            character_setControlsLocked(arg1, 1);
            break;
        case 0:
            character_setControlsLocked(arg1, 0);
            break;
        case 4:
            if (mem->unk530[arg1].unk0 == 0 || mem->unk530[arg1].unk0 == 3) {
                gctransitionDll_startTransitionStyle(camera_getViewport(player), 0x13);
            }
            break;
    }
    mem->unk530[arg1].unk0 = arg2;
}

void chfpsgame_updatePlayerTransitions(Actor *arg0) {
    Struct_chfpsgame_mem *mem = actor_getAdditionalMem(arg0, 0);
    PlayerState *player;
    s32 i;
    Struct_chfpsgame_player *entry;

    for (i = 0; i < _gcstatusDll_getPlayerCount(); i++) {
        player = character_getPlayerState(i);
        entry = mem->unk530 + i;
        switch (entry->unk0) {
            case 1:
                if (gctransitionDll_isStyleComplete(camera_getViewport(player))) {
                    chfpsgame_setPlayerTransition(arg0, i, 2);
                }
                break;
            case 2:
                if (!chfpsgame_hasPlayerFlag(arg0, 0)) {
                    if (ml_timer_update(&entry->unk4, time_getDelta()) || controller_isPressed(character_getControllerIndex(i), 0xD000)) {
                        chfpsgame_setPlayerTransition(arg0, i, 3);
                    }
                }
                break;
            case 3:
                if (gctransitionDll_isStyleActive(camera_getViewport(player))) {
                    chfpsgame_setPlayerTransition(arg0, i, 0);
                }
                break;
        }
    }
}

void chfpsgame_resetScores(Actor *actor) {
    _sumultiscore_update(&((Struct_chfpsgame_mem *)actor_getAdditionalMem(actor, 0))->score);
}

void chfpsgame_draw(Actor *arg0, GraphicsBuffers *arg1) {
    Struct_chfpsgame_mem *sp1C;
    s32 temp_v0;

    sp1C = actor_getAdditionalMem(arg0, 0);
    temp_v0 = actor_getDrawListIndex();
    switch (temp_v0) {                              /* irregular */
    case 3:
        _sumultiscore_drawEntries(&sp1C->score, arg1, 1);
        _scradar_update();
        _scradar_draw(arg1);
        return;
    case 4:
        chfpsgame_drawMatchTimer(arg0, arg1);
        _sumultiscore_drawEntries(&sp1C->score, arg1, 2);
        return;
    }
}

void chfpsgame_startMatchTimer(Actor *arg0) {
    Struct_chfpsgame_mem *mem = actor_getAdditionalMem(arg0, 0);
    s32 minutes = _gcstatusDll_getTimeLimitMinutes();

    if (minutes) {
        mem->unk55A = minutes;
        mem->unk55B = 0;
        mem->unk55C = minutes * 60.0f + 0.99f;
        chfpsgame_setTimerWarning(arg0, 10.99f);
    } else {
        mem->unk55C = 0.0f;
        chfpsgame_setTimerWarning(arg0, 0);
    }
    mem->unk560 = mem->unk55C;
}

void chfpsgame_resetMatchTimer(Actor *arg0) {
    Struct_chfpsgame_mem *mem = actor_getAdditionalMem(arg0, 0);

    mem->unk558 = 0;
    mem->unk559 = 0;
    mem->unk55C = 0.0f;
}

int chfpsgame_updateMatchTimer(Actor *actor) {
    Struct_chfpsgame_mem *mem = actor_getAdditionalMem(actor, 0);
    f32 time;
    f32 seconds;
    s32 delta;

    if (mem->unk55C != 0.0f) {
        ml_timer_update(&mem->unk560, time_getDelta());
        time = mem->unk560 * (1.0f / 60.0f);
        seconds = (s32)time;
        mem->unk55A = (s32)seconds;
        mem->unk55B = (s32)((time - seconds) * 60.0f);
        if (mem->unk558) {
            delta = time_getDelta() * 256.0f;
            if (ml_timer_update(&mem->unk564, time_getDelta())) {
                chfpsgame_setTimerWarning(actor, 0);
            }
            if (mem->unk564 > 1.0f) {
                mem->unk559 = ml_min_i(mem->unk559 + delta * 4, 0xFF);
            } else if (mem->unk564 < 0.5f) {
                mem->unk559 = ml_max_i(mem->unk559 - delta * 2, 0);
            }
        } else if (mem->unk560 < 10.99f) {
            chfpsgame_setTimerWarning(actor, 60.0f);
        } else if (mem->unk55B == 0) {
            chfpsgame_setTimerWarning(actor, 2.5f);
        }
    }
}

void chfpsgame_setTimerWarning(Actor *arg0, f32 arg1) {
    Struct_chfpsgame_mem *temp_v0;

    temp_v0 = actor_getAdditionalMem(arg0, 0);
    temp_v0->unk564 = arg1;
    if (arg1 != 0.0f) {
        temp_v0->unk558 = 1;
        return;
    }
    temp_v0->unk558 = 0;
}

s32 chfpsgame_isMatchTimerExpired(Actor *actor) {
    Struct_chfpsgame_mem *mem = actor_getAdditionalMem(actor, 0);

    return (mem->unk55C != 0.0f && mem->unk560 == 0.0f) ? TRUE : FALSE;
}

void chfpsgame_drawMatchTimer(Actor *arg0, GraphicsBuffers *arg1) {
    char sp40[8];
    Struct_chfpsgame_mem *mem;
    s32 seconds;
    f32 sp34;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unk558) {
        sp34 = mem->unk560 * 0.5f;
        seconds = sp34;
        sp34 = sp34 - seconds;
        _fxdialog_setPosition(0x8F, 0x72);
        _fxdialog_setScale(0.75f);
        _fxdialog_drawIcon(arg1, 0xB4F, (s32)(sp34 * 20.0f), 0.0f, 0.0f, mem->unk559, 0);
        graphics_resetTextParams();
        graphics_setTextAlpha(mem->unk559);
        graphics_setTextFont(3);
        graphics_setTextColors(0xFF, 0xFF, 0xFF);
        graphics_startTextDraw(arg1);
        sprintf(sp40, "%d:%02d", mem->unk55A, mem->unk55B);
        graphics_drawString(arg1, 0x99, 0x72, sp40);
        graphics_stopTextDraw(arg1);
    }
}

void chfpsgame_clearEggLists(Actor *arg0) {
    Struct_chfpsgame_mem *temp_v0;

    temp_v0 = actor_getAdditionalMem(arg0, 0);
    temp_v0->unk568[1].count = 0;
    temp_v0->unk568[1].items[0].marker = 0;
    temp_v0->unk568[2].count = 0;
    temp_v0->unk568[2].items[0].marker = 0;
    temp_v0->unk568[3].count = 0;
    temp_v0->unk568[3].items[0].marker = 0;
    temp_v0->unk568[0].count = 0;
    temp_v0->unk568[0].items[0].marker = 0;
}

void chfpsgame_notifyEggsReleased(Actor *arg0) {
    Struct_chfpsgame_mem *mem = actor_getAdditionalMem(arg0, 0);
    Struct_chfpsgame_eggs *eggs;
    s32 i;

    for (i = 0; i < 4; i++) {
        eggs = &mem->unk568[i];
        while (eggs->count) {
            event_sendToActorByMarker(eggs->items[--eggs->count].marker, 0x45, 0);
        }
    }
}

void chfpsgame_trackEgg(Actor *arg0, s32 arg1, ActorMarker *arg2) {
    Struct_chfpsgame_mem *mem = actor_getAdditionalMem(arg0, 0);
    Struct_chfpsgame_eggs *eggs = &mem->unk568[arg1];
    Struct_chfpsgame_egg *egg;

    chfpsgame_checkNearbyEggs(arg0, arg1, arg2);
    if (eggs->count >= 10) {
        chfpsgame_removeOldestEgg(arg0, arg1);
    }
    egg = &eggs->items[eggs->count];
    egg->marker = arg2;
    egg->unk4 = func_8001211C();
    eggs->count++;
}

void chfpsgame_checkNearbyEggs(Actor *arg0, s32 arg1, ActorMarker *arg2) {
    Struct_chfpsgame_mem *mem;
    Actor *target;
    Struct_chfpsgame_eggs *group;
    Actor *other;
    s32 found;
    s32 i;
    s32 j;

    mem = actor_getAdditionalMem(arg0, 0);
    target = actorList_getFromMarker(arg2);
    found = FALSE;
    for (i = 0; i < mem->unk0; i++) {
        group = &mem->unk568[i];
        for (j = 0; j < group->count; j++) {
            other = actorList_getFromMarker(group->items[j].marker);
            if (ml_vec3f_distance_sq(target->position, other->position) < 90000.0f) {
                found = TRUE;
                event_sendToActor(other, 0x40, 0);
            }
        }
    }
    if (found) {
        event_sendToActor(target, 0x40, 0);
    }
}

void chfpsgame_removeOldestEgg(Actor *arg0, s32 arg1) {
    Struct_chfpsgame_mem *mem = actor_getAdditionalMem(arg0, 0);
    Struct_chfpsgame_eggs *eggs = &mem->unk568[arg1];
    s32 i;
    u32 oldest = func_8001211C();
    s32 index;
    s32 pad;

    for (i = 0; i < eggs->count; i++) {
        if (eggs->items[i].unk4 < oldest) {
            oldest = eggs->items[i].unk4;
            index = i;
        }
    }
    event_sendToActorByMarker(eggs->items[index].marker, 0x4F, 0);
    eggs->count--;
    eggs->items[index].marker = eggs->items[eggs->count].marker;
    eggs->items[index].unk4 = eggs->items[eggs->count].unk4;
}

void chfpsgame_untrackEgg(Actor *actor, s32 arg1, ActorMarker *arg2) {
    Struct_chfpsgame_eggs *s = &((Struct_chfpsgame_mem *)actor_getAdditionalMem(actor, 0))->unk568[arg1];
    s32 i;

    s->count--;
    for (i = 0; i < s->count; i++) {
        if (arg2 == s->items[i].marker) {
            s->items[i].marker = s->items[s->count].marker;
            s->items[i].unk4 = s->items[s->count].unk4;
            break;
        }
    }
}
