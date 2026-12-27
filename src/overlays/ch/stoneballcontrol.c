#include "common.h"
#include "gameflags.h"

typedef struct {
    f32 unk0;
    f32 unk4;
    u8 pad8[2];
    u8 state[6];
    ActorMarker *balls[4];
    s32 unk20[4];
    u8 unk30[4];
    u8 unk34[5];
    u8 unk39;
    u8 unk3A;
    u8 unk3B;
    u8 unk3C;
} Struct_chstoneballcontrol_mem;

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8[3];
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    u8 unk20;
} Struct_chstoneballcontrol_ballMem;

typedef struct {
    void *inputHistory;
    f32 unk4;
    f32 unk8[3];
    u8 unk14;
} Struct_chstoneballcontrol_kickerMem;

typedef struct {
    u8 pad0[0x64];
    u32 unk64_29 : 3;
    u32 unk64_27 : 2;
    u32 unk64_0 : 27;
} Struct_chstoneballcontrol_kicker;

void _chintrotext_queueText(s32, s32, s32, s32);
void _chintrotext_showPending(s32);
void _subaddieaudioquick_playSound(Actor *, f32[3], s32 *);
void _subaddiefade_startFadeOut(Actor *);
s32 _sukickball_isPlayerBallOwner(Actor *, s32);
void _sukickball_clearPlayerReady(Actor *, s32);
s32 _sukickball_isPlayerReady(Actor *, s32);
s32 _sukickball_separatePlayers(f32 *, f32 *, f32);
f32 _sukickball_getPlayerYaw(s32);
void _sukickball_setPlayerStartPosition(s32, f32 *);
s32 actor_enableCollision(Actor *);
void character_getCoords(s32, f32[3]);
void character_setRotation(s32, f32 *);
void flag_setValue(s32, s32);
void particleEmitter_spawnFromCommands(f32 *, f32 *, f32, s32, s32 *);
void character_popControlFlags(s32);
void func_800F4F98(s32, ActorMarker *);
s32 func_800F6438(u32);
void character_warpToPosition(s32, f32 *);
void character_setControlState(s32, s32);
void func_80108B04(Actor *, u32);
s32 game_isReplayMinigame(void);
void sfxsource_playPackedAtPosition(u32, f32 *, u32);
void inputHistory_free(void *);
void inputHistory_setController(void *, s32);
f32 rand_f(void);
f32 rand_fBounded(f32, f32);
f32 time_getDelta(void);
void chstoneballcontrol_finishRound(Actor *arg0);
void chstoneballcontrol_checkGameEnd(Actor *this);
void chstoneballcontrol_countBalls(Actor *this, s32 *arg1);
void chstoneballcontrol_updatePlayers(Actor *arg0, s32 arg1);
void chstoneballcontrol_queueRandomEvent(Actor *arg0, s32 arg1, s32 arg2);
void chstoneballcontrol_setBallState(Actor *arg0);
void chstoneballcontrol_updateGoal(Actor *arg0);
void chstoneballcontrol_spawnGoalParticles(Actor *this, s32 arg1);
void chstoneballcontrol_spawnGoalEffects(f32 *arg0);
s32 chstoneballcontrol_getBoundarySide(Actor *this);
void chstoneballcontrol_resolveBoundary(Actor *this, s32 side);
void chstoneballcontrol_playCollisionSound(Actor *arg0, Actor *arg1);
void chstoneballcontrol_separatePlayer(Actor *arg0, s32 arg1);
void chstoneballcontrol_pushBall(Actor *arg0, Actor *arg1);
void chstoneballcontrol_resetKicker(Actor *arg0);
void chstoneballcontrol_scoreGoal(Actor *this, s32 player);
void chstoneballcontrol_setKickTarget(Actor *this);
void chstoneballcontrol_updateTarget(Actor *this);
void chstoneballcontrol_getPlayerPosition(Actor *this, s32 player);
void chstoneballcontrol_alignToTarget(Actor *this);
void chstoneballcontrol_resolveCollisions(Actor *this);
Actor *chstoneballcontrol_findTargetActor(Actor *this);
void chstoneballcontrol_moveTowardTarget(Actor *this);
void chstoneballcontrol_increaseSpeed(Actor *arg0);
void chstoneballcontrol_decreaseSpeed(u8 *this);

typedef struct {
    f32 v[3];
} Struct_chstoneballcontrol_50B0;

typedef struct {
    s32 unk0[4];
} Struct_chstoneballcontrol_145C;

typedef struct {
    s32 unk0;
    s32 unk4;
} Struct_chstoneballcontrol_1638;

typedef struct {
    f32 f[4];
} Struct_chstoneballcontrol_808052B0;

typedef struct {
    f32 f[3];
} Struct_chstoneballcontrol_808052C0;

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chstoneballcontrol_Anim;

void chstoneballcontrol_actor1B7_update(Actor *arg0);
void func_80105834(Actor *);
void func_8010A730(Actor *, GraphicsBuffers *);
void chstoneballcontrol_actor1B7_free(Actor *arg0);
void chstoneballcontrol_actor1B7_init(Actor *this);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chstoneballcontrol_actor1B7_eventHandler(Actor *this, s32 msg, s32 arg2);
void chstoneballcontrol_updateBallMotion(Actor *this);
void _sukickball_drawBall(Actor *, GraphicsBuffers *);
void chstoneballcontrol_updateKickState(s32 arg0);
void chstoneballcontrol_initBallAtFloor(Actor *arg0);
void chstoneballcontrol_actor1B6_update(Actor *this);
void _sukickball_drawController(Actor *, GraphicsBuffers *);
void chstoneballcontrol_actor1B6_free(Actor *arg0);
void chstoneballcontrol_actor1B6_init(Actor *this);
s32 chstoneballcontrol_actor1B6_eventHandler(Actor *arg0, s32 arg1, s32 arg2);

s32 D_80804FC0_chstoneballcontrol[5] = { 0x001304B1, 0x000A00A6, 0x00164E20, 0x000101F4, 0x13880000 };
s32 D_80804FD4_chstoneballcontrol[5] = { 0x00130413, 0x000A0100, 0x00167D00, 0x000101F4, 0x13880000 };
s32 D_80804FE8_chstoneballcontrol[5] = { 0x001304F4, 0x000A0100, 0x00164E20, 0x000101F4, 0x13880000 };
f32 D_80804FFC_chstoneballcontrol[5] = { 100.0f, 150.0f, 200.0f, 0.0f, 400.0f };

f32 D_80805010_chstoneballcontrol[5][2] = {
    { 1.0f, 0.0f },
    { 0.75f, 1.0f },
    { 0.75f, 1.0f },
    { 0.3333f, 0.6666f },
    { 0.3333f, 0.6666f },
};

s32 D_80805038_chstoneballcontrol[5][4] = {
    { 2, 0, 0, 0 },
    { 3, 1, 1, 0 },
    { 4, 1, 0, 1 },
    { 4, 0, 0, 2 },
    { 5, 2, 1, 1 },
};

s32 D_80805088_chstoneballcontrol[5] = { 45, 45, 45, 0, 60 };
s32 D_8080509C_chstoneballcontrol[5] = { 4, 4, 4, 1, 4 };
Struct_chstoneballcontrol_50B0 D_808050B0_chstoneballcontrol = { { 0.0f, 0.0f, 0.0f } };
Struct_chstoneballcontrol_145C D_808050BC_chstoneballcontrol = { { 0, 0, 0, 0 } };
Struct_chstoneballcontrol_1638 D_808050CC_chstoneballcontrol = { 0x15501B8, 0x29EFFFF };

ActorData D_808050D4_chstoneballcontrol = {
    /*0x0*/ 0x239,
    /*0x2*/ 0x1B7,
    /*0x4*/ 0x637,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chstoneballcontrol_actor1B7_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x8,
    /*0x26*/ 0x4,
    /*0x28*/ chstoneballcontrol_actor1B7_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0x40,
    /*0x32*/ 0,
    /*0x34*/ chstoneballcontrol_actor1B7_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x202,
    /*0x40*/ chstoneballcontrol_actor1B7_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_8080511C_chstoneballcontrol = -56;
s32 D_80805120_chstoneballcontrol[5] = { -56, 255, 255, 255, 200 };

s32 D_80805134_chstoneballcontrol[17] = {
    0x0A10000A, 0xFFCE0000, 0xFFCE0032, 0x00320032, 0x002CFF83, 0x004BFF83, 0x007D0096, 0x007D001B,
    0xFF06FEA2, 0x0027FD30, 0xFD3002D0, 0x02D00022, 0x01000180, 0x00800100, 0x002A0080, 0x01000300,
    0x04000000,
};

s32 D_80805178_chstoneballcontrol[18] = {
    0x001D09E2, 0x001BFF06, 0xFF060015, 0x006600CC, 0x00220040, 0x004C0007, 0x00070027, 0x000000C8,
    0x000000F0, 0x00161000, 0x000C000F, 0x002C0000, 0x00640000, 0x000000FA, 0x0000002A, 0x00800100,
    0x03000400, 0x00000000,
};

s32 D_808051C0_chstoneballcontrol[20] = {
    0x001D0678, 0x00150066, 0x00CC000A, 0xFFFB0000, 0xFFFB0005, 0x00000005, 0x002CFF06, 0x0064FF06,
    0x012C00FA, 0x012C001B, 0xFF6AFED4, 0x00220080, 0x00800100, 0x03000027, 0xFD30FD30, 0x02D002D0,
    0x00161000, 0x002A0080, 0x01000300, 0x04000000,
};

s32 D_80805210_chstoneballcontrol[18] = {
    0x001D09DC, 0x00190001, 0x00062302, 0x000AFFFB, 0x0019FFF1, 0x00050032, 0x000F002C, 0x00000060,
    0x00000000, 0x00D80000, 0x0022010A, 0x03000200, 0x0500002A, 0x00000002, 0x04000700, 0x0015004C,
    0x00B30016, 0x00040000,
};

f32 D_80805258_chstoneballcontrol[6][3] = {
    { -1150.0f, -300.0f, -1000.0f },
    { -1550.0f, -300.0f, -400.0f },
    { -2100.0f, -300.0f, -400.0f },
    { -2650.0f, -300.0f, -400.0f },
    { -1550.0f, -300.0f, -1600.0f },
    { -2650.0f, -300.0f, -1600.0f },
};

s32 D_808052A0_chstoneballcontrol[4] = { 0, 2, 1, 3 };
Struct_chstoneballcontrol_808052B0 D_808052B0_chstoneballcontrol = { { 10000000.0f, 10000000.0f, 10000000.0f, 10000000.0f } };
Struct_chstoneballcontrol_808052C0 D_808052C0_chstoneballcontrol = { { 0.0f, 0.0f, 0.0f } };

ActorData D_808052CC_chstoneballcontrol = {
    /*0x0*/ 0x267,
    /*0x2*/ 0x155,
    /*0x4*/ 0x670,
    /*0x6*/ 5,
    /*0x8*/ NULL,
    /*0xC*/ chstoneballcontrol_updateBallMotion,
    /*0x10*/ func_80105834,
    /*0x14*/ _sukickball_drawBall,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x80,
    /*0x26*/ 0x4,
    /*0x28*/ chstoneballcontrol_updateKickState,
    /*0x2C*/ NULL,
    /*0x30*/ 0x24,
    /*0x32*/ 0,
    /*0x34*/ chstoneballcontrol_initBallAtFloor,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80805314_chstoneballcontrol = {
    /*0x0*/ 0x253,
    /*0x2*/ 0x1B8,
    /*0x4*/ 0x677,
    /*0x6*/ 5,
    /*0x8*/ NULL,
    /*0xC*/ chstoneballcontrol_updateBallMotion,
    /*0x10*/ func_80105834,
    /*0x14*/ _sukickball_drawBall,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x80,
    /*0x26*/ 0x6,
    /*0x28*/ chstoneballcontrol_updateKickState,
    /*0x2C*/ NULL,
    /*0x30*/ 0x24,
    /*0x32*/ 0,
    /*0x34*/ chstoneballcontrol_initBallAtFloor,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_8080535C_chstoneballcontrol = {
    /*0x0*/ 0x254,
    /*0x2*/ 0x29E,
    /*0x4*/ 0x672,
    /*0x6*/ 5,
    /*0x8*/ NULL,
    /*0xC*/ chstoneballcontrol_updateBallMotion,
    /*0x10*/ func_80105834,
    /*0x14*/ _sukickball_drawBall,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x80,
    /*0x26*/ 0x4,
    /*0x28*/ chstoneballcontrol_updateKickState,
    /*0x2C*/ NULL,
    /*0x30*/ 0x24,
    /*0x32*/ 0,
    /*0x34*/ chstoneballcontrol_initBallAtFloor,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

Struct_chstoneballcontrol_Anim D_808053A4_chstoneballcontrol[13] = {
    { 0.0f, 0, 0 },
    { 1.0f, 0x1D7, 1 },
    { 1.0f, 0x1D7, 1 },
    { 1.2f, 0x1D7, 1 },
    { 1.0f, 0x1D7, 1 },
    { 1.0f, 0x1D7, 1 },
    { 1.0f, 0x1D7, 1 },
    { 1.0f, 0x1D7, 1 },
    { 1.0f, 0x1EB, 2 },
    { 10000000.0f, 0x1D7, 1 },
    { 1.0f, 0x1D7, 1 },
    { 2.0f, 0x1D7, 1 },
    { 10000000.0f, 0x1D7, 1 },
};

Struct_chstoneballcontrol_50B0 D_8080540C_chstoneballcontrol = { { 0.0f, 0.0f, 0.0f } };
s32 D_80805418_chstoneballcontrol = -56;
Struct_chstoneballcontrol_50B0 D_8080541C_chstoneballcontrol = { { 0.0f, 0.0f, 0.0f } };
Struct_chstoneballcontrol_50B0 D_80805428_chstoneballcontrol = { { 0.0f, 0.0f, 0.0f } };

ActorData D_80805434_chstoneballcontrol = {
    /*0x0*/ 0x237,
    /*0x2*/ 0x1B6,
    /*0x4*/ 0x66A,
    /*0x6*/ 11,
    /*0x8*/ D_808053A4_chstoneballcontrol,
    /*0xC*/ chstoneballcontrol_actor1B6_update,
    /*0x10*/ func_80105834,
    /*0x14*/ _sukickball_drawController,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x4,
    /*0x28*/ chstoneballcontrol_actor1B6_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0x18,
    /*0x32*/ 0,
    /*0x34*/ chstoneballcontrol_actor1B6_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x3,
    /*0x40*/ chstoneballcontrol_actor1B6_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chstoneballcontrol_startDialogue(ActorMarker **arg0, s32 arg1, s32 arg2) {
    void *unused0 = &arg0;
    void *unused2 = &arg2;

    _subaddiedialog_show(*arg0, arg1, arg2 | 0xE, (u8 *)arg0 + 4, 0x33);
}

f32 func_80800040_chstoneballcontrol(arg0)
    Actor *arg0;
{
    return D_80804FFC_chstoneballcontrol[((u8 *)actor_getAdditionalMem(arg0, 0))[0x14]];
}

f32 func_80800040_chstoneballcontrol();             /* extern */

f32 func_80800070_chstoneballcontrol() {
    return func_80800040_chstoneballcontrol() * 0.75f;
}

f32 func_8080009C_chstoneballcontrol() {
    return func_80800040_chstoneballcontrol() * 0.33f;
}

f32 chstoneballcontrol_getSpeedIncrement() {
    return func_80800040_chstoneballcontrol() * 0.05f;
}

f32 chstoneballcontrol_getSpeedDecrement() {
    return chstoneballcontrol_getSpeedIncrement();
}

s32 func_80800114_chstoneballcontrol(s32 arg0, s32 arg1) {
    return D_80805038_chstoneballcontrol[arg0][arg1];
}

s32 func_80800130_chstoneballcontrol(s32 arg0) {
    return D_80805088_chstoneballcontrol[arg0];
}

typedef struct {
    u8 pad0[0x39];
    u8 unk39;
} Struct_chstoneballcontrol_144;

void chstoneballcontrol_updateDialogue(Actor *this) {
    Struct_chstoneballcontrol_144 *local = actor_getAdditionalMem(this, 0);

    _sukickball_warpPlayersToStart(this);
    if (flag_getValue(FLAG2_6AD_CURRENTLY_SHOWING_INTROTEXT)) {
        return;
    }
    if (this->unk79_4 == 1) {
        return;
    }
    if (this->unk64_20) {
        return;
    }
    if (this->unk79_4 == 2) {
        _capod_entrypoint_14();
    }
    switch (local->unk39) {
        case 0:
        case 1:
        case 2:
            camera_setFixedPosition(0);
            break;
    }
    chstoneballcontrol_startDialogue((ActorMarker **)this, 0xF1C, 0);
    this->unk70_10 = 3;
}

f32 rand_fBounded(f32, f32);
Actor *actor_spawnChild(s32, Actor **);

void chstoneballcontrol_spawnBall(Actor *actor, s32 arg1) {
    Actor *child;

    switch (arg1) {
        case 1:
        case 6:
            child = actor_spawnChild(0x155, &actor);
            break;
        case 3:
            child = actor_spawnChild(0x1B8, &actor);
            break;
        case 2:
            child = actor_spawnChild(0x29E, &actor);
            break;
    }
    if (map_getCurrent() != 0xBB) {
        child->position[0] = rand_fBounded(-470.0f, 470.0f);
        child->position[2] = rand_fBounded(-470.0f, 470.0f);
        do {
        } while (0);
    } else if (arg1 != 6) {
        child->position[0] = rand_fBounded(-2850.0f, -1350.0f);
        child->position[2] = rand_fBounded(-1350.0f, -650.0f);
    } else {
        child->position[0] = -2100.0f;
        child->position[2] = -1000.0f;
    }
    child->unk3C = actor->marker;
}

typedef struct {
    s16 textId;
    s16 choice;
} Struct_chstoneballcontrol_360_message;

typedef struct {
    u8 pad0[0x10];
    ActorMarker *balls[4];
    s32 unk20[4];
    u8 pad30[9];
    u8 unk39;
    u8 unk3A;
    u8 unk3B;
} Struct_chstoneballcontrol_360;

s32 _capod_hasUcamPassedTime(f32);
s32 _capod_entrypoint_13(ActorMarker *, ActorMarker *, u32, u32);
s32 func_800D2054(s32, s32, s32);
s32 func_800D211C(s32);
void func_800FDC28();
void func_800CE8D8(s32, f32, s32);
void func_800CE88C(s32, s32);
s32 flag_getAndSetValue(s32, s32);
s32 game_isReplayMinigame(void);
void _gcfrontend_resetCurrentAction();
void _gcfrontend_resetAction();
u32 _gcgoto_warpToMap(u32, u32);
void chstoneballcontrol_updatePlayers(Actor *, s32);
ActorMarker *_sukickball_getPlayerMarker(Actor *, s32);

s32 chstoneballcontrol_actor1B7_eventHandler(Actor *this, s32 msg, s32 arg2) {
    Struct_chstoneballcontrol_360 *mem = actor_getAdditionalMem(this, 0);
    f32 delay;

    switch (msg) {
        case 0xB:
            this->unk79_4 = 2;
            return 3;
        case 0xE:
            switch (mem->unk39) {
                case 0:
                    delay = 0.5f;
                    break;
                case 1:
                    delay = 0.5f;
                    break;
                case 2:
                    delay = 0.5f;
                    break;
            }
            if (_capod_hasUcamPassedTime(delay)) {
                _subaddiedialog_show(this->marker, mem->unk39 + 0xF3E, 6, ((Actor *)actorList_getFromMarker(_sukickball_getPlayerMarker(this, mem->unk39 + 1)))->position, 0);
                this->unk64_20 = TRUE;
            }
            return 3;
        case 0x2E: switch (((Struct_chstoneballcontrol_360_message *)&arg2)->textId) {
                case 0xF4D:
                case 0xF4E:
                    if (func_800D2054(0, mem->unk39 + 0x8E, mem->unk20[0]) == 1) {
                        chstoneballcontrol_startDialogue((ActorMarker **)this, 0xF57, 0);
                        break;
                    }
                    /* fallthrough */
                case 0xF21:
                case 0xF22:
                case 0xF57:
                    chstoneballcontrol_startDialogue((ActorMarker **)this, 0xCEB, 0x40);
                    break;
                case 0xF51:
                case 0xF52:
                    _gcfrontend_resetCurrentAction();
                    break;
                case 0xCEB:
                    if (game_isReplayMinigame()) {
                        if (((Struct_chstoneballcontrol_360_message *)&arg2)->choice == 1) {
                            _gcfrontend_resetAction();
                        } else {
                            _gcfrontend_resetCurrentAction();
                        }
                    } else if (((Struct_chstoneballcontrol_360_message *)&arg2)->choice == 1) {
                        _gcgoto_warpToMap(map_getCurrent(), 1);
                    } else {
                        _gcgoto_warpToMap(0xBB, 4);
                    }
                    break;
                case 0xF1C:
                    func_800FDC28(0xD);
                    func_800CE8D8(0, func_80800130_chstoneballcontrol(mem->unk39), (f32)func_80800130_chstoneballcontrol(mem->unk39));
                    func_800CE88C(0, 1);
                    chstoneballcontrol_updatePlayers(this, 0);
                    this->unk70_10 = 4;
                    break;
                case 0xF3E:
                case 0xF3F:
                case 0xF40:
                    this->unk64_20 = FALSE;
                    break;
            }
            break;
        case 0x30:
            switch (((Struct_chstoneballcontrol_360_message *)&arg2)->textId) {
                case 0xF51:
                    return mem->unk3B;
                case 0xF57:
                    return func_800D211C(mem->unk39 + 0x8E);
            }
            break;
        case 0x3D:
            chstoneballcontrol_spawnBall(this, arg2);
            break;
        case 0x49:
            switch (mem->unk39) {
                case 0:
                case 1:
                case 2:
                    if (!game_isReplayMinigame() && !flag_getAndSetValue(mem->unk39 + 0x41C, TRUE)) {
                        _capod_entrypoint_13(this->marker, NULL, 1, 0x2020);
                        this->unk79_4 = 1;
                    } else {
                        camera_setFixedPosition(0);
                    }
                    break;
                case 3:
                    break;
                case 4:
                    _subaddiemulti_restorePlayerPositions(0);
                    break;
            }
            break;
        default:
            return FALSE;
    }
    return TRUE;
}

f32 time_getDelta(void);
s32 meter_isEmpty(s32);

typedef struct {
    f32 unk0;
    f32 unk4;
    u8 pad8[0x32];
    u8 unk3A;
} Struct_chstoneballcontrol_79C;

u32 _gcgoto_warpToMap(u32, u32);
void _sukickball_updateScoreHud(Actor *, s32, s32);
s32 meter_hasDroppedBelow(s32, f32);
void func_800FDC28();
void chstoneballcontrol_finishRound(Actor *);
void chstoneballcontrol_checkGameEnd(Actor *);

void chstoneballcontrol_actor1B7_update(Actor *arg0) {
    Struct_chstoneballcontrol_79C *mem;
    f32 delta;

    mem = actor_getAdditionalMem(arg0, 0);
    delta = time_getDelta();
    mem->unk0 -= delta;
    mem->unk4 -= delta;
    switch (arg0->unk70_10) {
        case 1:
            chstoneballcontrol_updateDialogue(arg0);
            break;
        case 3:
            _sukickball_warpPlayersToStart(arg0);
            break;
        case 6:
            _sukickball_updateScoreHud(arg0, 1, mem->unk3A);
            break;
        case 4:
            _sukickball_updateScoreHud(arg0, 0, mem->unk3A);
            chstoneballcontrol_checkGameEnd(arg0);
            if (meter_hasDroppedBelow(0, 6.0f)) {
                func_800FDC28(0xE);
            } else if (meter_isEmpty(0)) {
                chstoneballcontrol_finishRound(arg0);
            }
            break;
        case 7:
            chstoneballcontrol_checkGameEnd(arg0);
            break;
        case 8:
            _sukickball_updateScoreHud(arg0, 1, mem->unk3A);
            if (arg0->unk58 > 0.0f) {
                arg0->unk58 -= time_getDelta();
            } else {
                _gcgoto_warpToMap(0xBB, 4);
            }
            break;
    }
}

typedef struct {
    u8 pad0[0x20];
    s32 unk20[4];
    u8 unk30[4];
    u8 pad34[0x5];
    u8 unk39;
    u8 unk3A;
    u8 unk3B;
} Struct_chstoneballcontrol_908;

void func_800FC6B0(s32);
void func_800FDC28();
s32 func_800D2054(s32, s32, s32);
void func_80101FDC(Actor *, s32);
void chstoneballcontrol_updatePlayers(Actor *, s32);
s32 _sumultiscore_rankPlayers(s32 *, s32 *, s32 *, s32, s32);

void chstoneballcontrol_finishRound(Actor *arg0) {
    Struct_chstoneballcontrol_908 *mem;
    s32 sp4C[4];
    s32 sp3C[4];
    s32 won;
    s32 text;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    arg0->unk70_10 = 6;
    func_800FDC28(0);
    chstoneballcontrol_updatePlayers(arg0, 1);
    won = _sumultiscore_rankPlayers(mem->unk20, sp4C, sp3C, 0, mem->unk3A);
    if (mem->unk39 < 3) {
        if (arg0->unk64_19) {
            switch (sp4C[0]) {
                case 1:
                    if (sp3C[0] == 0) {
                        func_800FC6B0(0x16);
                        chstoneballcontrol_startDialogue((ActorMarker **)arg0, 0xF4D, 0x200);
                        break;
                    }
                    /* fallthrough */
                case 2:
                case 3:
                case 4:
                    chstoneballcontrol_startDialogue((ActorMarker **)arg0, 0xF4E, 0x200);
                    func_800FC6B0(0x17);
                    break;
            }
        } else {
            switch (sp4C[0]) {
                case 1:
                    if (sp3C[0] == 0) {
                        func_800D2054(0, mem->unk39 + 0x8E, mem->unk20[0]);
                        flag_setValueTrue(FLAG3_9CB_UNK);
                        func_800FC6B0(0x16);
                        func_80101FDC(arg0, 8);
                        arg0->unk58 = 2.5f;
                        break;
                    }
                    /* fallthrough */
                case 2:
                case 3:
                    func_800FC6B0(0x17);
                    chstoneballcontrol_startDialogue((ActorMarker **)arg0, 0xF21, 0x200);
                    break;
                case 4:
                    chstoneballcontrol_startDialogue((ActorMarker **)arg0, 0xF22, 0x200);
                    func_800FC6B0(0x17);
                    break;
            }
        }
    } else {
        for (i = 0; i < mem->unk3A; i++) {
            mem->unk30[i] = (sp4C[i] == 1) ? 1 : 0;
        }
        if (won) {
            text = 0xF51;
            mem->unk3B = won;
        } else {
            text = 0xF52;
        }
        func_800FC6B0(0x10);
        chstoneballcontrol_startDialogue((ActorMarker **)arg0, text, 0);
    }
}

typedef struct {
    u8 pad0[0x64];
    u32 pad64_30 : 2;
    u32 unk64_29 : 1;
    u32 pad64_0 : 29;
    u8 pad68[0xA];
    u16 unk72_10 : 6;
    u16 unk72_0 : 10;
} Struct_chstoneballcontrol_B4C;

void chstoneballcontrol_setState(Actor *this, s32 arg1) {
    Struct_chstoneballcontrol_B4C *a = (Struct_chstoneballcontrol_B4C *)this;

    func_80102424(this, arg1);
    switch (a->unk72_10) {
        case 2:
            if (a->unk64_29) {
                a->unk72_10 = 0xA;
                *(f32 *)((u8 *)this + 0x58) = 0.0f;
            }
            break;
        case 8:
            *(f32 *)((u8 *)this + 0x50) = 0.0f;
            break;
    }
}

f32 func_80102D78(Actor *, f32 *);
void ml_getHorizontalOffsetByYaw(f32[3], f32, f32);
void ml_vec3f_sum(f32[3], f32[3], f32[3]);
f32 rand_fBounded(f32, f32);

void chstoneballcontrol_setRandomTarget(Actor *arg0, f32 *arg1) {
    Struct_chstoneballcontrol_50B0 sp2C = D_808050B0_chstoneballcontrol;
    f32 yaw;

    if (arg1 == NULL) {
        yaw = arg0->rotation[1] + rand_fBounded(110.0f, 250.0f);
    } else {
        yaw = func_80102D78(arg0, arg1) + rand_fBounded(110.0f, 250.0f);
    }
    ml_getHorizontalOffsetByYaw(sp2C.v, yaw, 500.0f);
    ml_vec3f_sum(arg0->actorDataf, arg0->position, sp2C.v);
    arg0->actorDataf[3] = func_8080009C_chstoneballcontrol(arg0);
    if (arg0->actorDataf[0] > 720.0f) {
        arg0->actorDataf[0] = 720.0f;
    }
    if (arg0->actorDataf[2] > 720.0f) {
        arg0->actorDataf[2] = 720.0f;
    }
    if (arg0->actorDataf[0] < -720.0f) {
        arg0->actorDataf[0] = -720.0f;
    }
    if (arg0->actorDataf[2] < -720.0f) {
        arg0->actorDataf[2] = -720.0f;
    }
    arg0->actorDataf[7] = rand_fBounded(0.25f, 1.0f);
    chstoneballcontrol_setState(arg0, 7);
}

void chstoneballcontrol_startSpin(Actor *arg0) {
    arg0->actorDataf[3] = func_8080009C_chstoneballcontrol(arg0);
    arg0->actorDataf[7] = rand_fBounded(0.9f, 1.1f) * 45.0f;
    if (rand_f() < 0.5f) {
        arg0->actorDataf[7] = -arg0->actorDataf[7];
    }
    chstoneballcontrol_setState(arg0, 9);
    arg0->unk64_20 = TRUE;
}

s32 _sukickball_isPlayerBallOwner(Actor *, s32);
ActorMarker *_sukickball_getPlayerMarker(Actor *, s32);
int ml_vec3f_within_horizontal_distance(f32 *, f32, f32 *);

typedef struct {
    u8 pad0[0x3A];
    u8 unk3A;
} Struct_chstoneballcontrol_BF0;

void chstoneballcontrol_checkNearbyPlayers(Actor *this, f32 *arg1) {
    s32 pad;
    Struct_chstoneballcontrol_BF0 *mem = actor_getAdditionalMem(this, 0);
    f32 sp44[3];
    Actor *a;
    s32 i;

    for (i = 0; i < mem->unk3A; i++) {
        if (_sukickball_isPlayerBallOwner(this, i)) {
            character_getCoords(i, sp44);
            if (ml_vec3f_within_horizontal_distance(sp44, 200.0f, arg1)) {
                character_checkInterrupt(i, 0x38);
            }
        } else {
            a = actorList_getFromMarker(_sukickball_getPlayerMarker(this, i));
            if (ml_vec3f_within_horizontal_distance(a->position, 200.0f, arg1)) {
                chstoneballcontrol_startSpin(a);
            }
        }
    }
}

void chstoneballcontrol_setPlayerControl(s32 arg0, s32 arg1) {
    switch (arg1) {                                 /* irregular */
    case 0:
        character_setControlState(arg0, 0);
        return;
    case 1:
        character_setControlState(arg0, 2);
        _baattach_sendEvent(character_getPlayerState(arg0), 3, 0, 0);
        return;
    }
}

void chstoneballcontrol_updateIntroText(Actor *arg0, s32 arg1, s32 arg2) {
    if (arg1 || game_isReplayMinigame()) {
        arg0->unk64_19 = TRUE;
        _chintrotext_queueText(0x18AF, arg2 + 0xF, 0, 0);
        return;
    }
    arg0->unk64_19 = FALSE;
    _chintrotext_showPending(1);
}

s32 activePlayer_includedInTransformMask(s32); 
void actor_mark_delete(Actor*);
void flag_setValue(s32 index, s32 set);
s32 collectable_isSpawned(s32, s32);
s32 func_800F6438(u32);
void character_pushControlFlags(s32, u32);

typedef struct {
    u8 pad0[0xA];
    u8 state[6];
    ActorMarker *balls[9];
    u8 unk34[5];
    u8 unk39;
    u8 unk3A;
    u8 unk3B;
    u8 unk3C;
} Struct_chstoneballcontrol_F9C;

s32 _gcstatusDll_getPlayerCount(void);
u8 _sukickball_getArenaIndex(void);
void chstoneballcontrol_updateIntroText(Actor *, s32, s32);
void chstoneballcontrol_resetPlayers(Actor *);
void chstoneballcontrol_updatePlayerBall(Actor *, s32);

void chstoneballcontrol_actor1B7_init(Actor *this) {
    Struct_chstoneballcontrol_F9C *mem = actor_getAdditionalMem(this, 0);
    Actor *ball;
    s32 i;

    mem->unk39 = _sukickball_getArenaIndex();
    mem->unk3C = FALSE;
    if (flag_getValue(FLAG2_667_UNK) || !activePlayer_includedInTransformMask(0x80)) {
        actor_mark_delete(this);
        return;
    }
    if (map_getCurrent() != 0xBB) {
        flag_setValue(
            FLAG2_65A_UNK, TRUE
        );
    }
    mem->unk3A = D_8080509C_chstoneballcontrol[mem->unk39];
    switch (mem->unk39) {
        case 0:
            mem->unk39 = 0;
            chstoneballcontrol_updateIntroText(this, flag_getValue(FLAG_05E_UNK), mem->unk39);
            break;
        case 1:
            chstoneballcontrol_updateIntroText(this, flag_getValue(FLAG_05F_UNK), mem->unk39);
            break;
        case 2:
            chstoneballcontrol_updateIntroText(this, collectable_isSpawned(3, 1), mem->unk39);
            break;
        case 3:
            break;
        case 4:
            for (i = 0; i < 8; i++) {
                if (func_800F6438(i)) {
                    character_pushControlFlags(i, 0);
                }
            }
            mem->unk3A = _gcstatusDll_getPlayerCount();
            break;
    }
    chstoneballcontrol_resetPlayers(this);
    if (mem->unk39 == 4) {
        mem->state[0] = 1;
    } else {
        mem->state[0] = 2;
    }
    mem->state[1] = 1;
    mem->state[2] = 1;
    mem->state[3] = 1;
    for (i = 0; i < mem->unk3A; i++) {
        switch (mem->state[i]) {
            case 1:
                ball = actor_spawnChild(0x1B6, &this);
                mem->balls[i] = ball->marker;
                ball->unk3C = this->marker;
                break;
            case 2:
                break;
        }
        chstoneballcontrol_updatePlayerBall(this, i);
    }
    if (map_getCurrent() == 0xBB) {
        chstoneballcontrol_checkGameEnd(this);
        this->unk70_10 = 7;
    }
    _sukickball_setHudItems(this);
    mem->unk3C = TRUE;
}

void chstoneballcontrol_actor1B7_free(Actor *arg0) {
    Struct_chstoneballcontrol_mem *mem = actor_getAdditionalMem(arg0, 0);
    s32 i;

    if (mem->unk3C) {
        flag_setValue(FLAG2_65A_UNK, FALSE);
        if (mem->unk39 == 4) {
            for (i = 0; i < 8; i++) {
                if (func_800F6438(i)) {
                    character_popControlFlags(i);
                }
            }
        }
    }
}

void chstoneballcontrol_resetPlayers(Actor *arg0) {
    Struct_chstoneballcontrol_mem *mem = actor_getAdditionalMem(arg0, 0);
    s32 i;

    for (i = 0; i < mem->unk3A; i++) {
        mem->unk34[i] = 0;
        mem->balls[i] = NULL;
    }
}

void chstoneballcontrol_setPlayerIndex(Actor *arg0, s32 arg1) {
    arg0->unk6C_0 = arg1;
    if (arg1 == 2) {
        arg0->unk64_24 = TRUE;
    } else {
        arg0->unk64_24 = FALSE;
    }
}

s32 chstoneballcontrol_getPlayerIndex(Actor *arg0) {
    return arg0->unk6C_0;
}

void _sukickball_setPlayerStartPosition(s32, f32 *);
f32 _sukickball_getPlayerYaw(s32);
void chstoneballcontrol_setPlayerIndex(Actor *, s32);
void character_setRotation(s32, f32 *);
void character_warpToPosition(s32, f32 *);

typedef struct {
    u8 pad0[0xA];
    u8 state[6];
    ActorMarker *balls[9];
    u8 unk34[4];
} Struct_chstoneballcontrol_1330;

typedef struct {
    u8 pad0[8];
    f32 unk8[3];
} Struct_chstoneballcontrol_1330_ball;

void chstoneballcontrol_updatePlayerBall(Actor *this, s32 player) {
    Struct_chstoneballcontrol_1330 *local = (Struct_chstoneballcontrol_1330 *)actor_getAdditionalMem(this, 0);
    Actor *ball;
    Struct_chstoneballcontrol_1330_ball *ballMem;
    f32 rotation[3];

    switch (local->state[player]) {
        case 1:
            ball = actorList_getFromMarker(local->balls[player]);
            ballMem = (Struct_chstoneballcontrol_1330_ball *)actor_getAdditionalMem(ball, 0);
            _sukickball_setPlayerStartPosition(player, ball->position);
            ml_vec3f_copy(ballMem->unk8, ball->position);
            ball->rotation[1] = _sukickball_getPlayerYaw(player);
            ball->unk54 = ball->rotation[1];
            chstoneballcontrol_setPlayerIndex(ball, player);
            break;
        case 2:
            if (map_getCurrent() != 0xBB) {
                character_setControlState(player, 2);
                rotation[0] = 0.0f;
                rotation[1] = _sukickball_getPlayerYaw(player);
                rotation[2] = 0.0f;
                character_setRotation(player, rotation);
                _sukickball_setPlayerStartPosition(player, rotation);
                character_warpToPosition(player, rotation);
            }
            break;
    }
    local->unk34[player] = 0;
}

void func_80108B04(Actor *, u32);
void chstoneballcontrol_countBalls(Actor *, s32 *);
void chstoneballcontrol_setBallState(Actor *);

void chstoneballcontrol_checkGameEnd(Actor *this) {
    Struct_chstoneballcontrol_144 *mem = actor_getAdditionalMem(this, 0);
    Struct_chstoneballcontrol_145C counts = D_808050BC_chstoneballcontrol;
    s32 type = -1;

    chstoneballcontrol_countBalls(this, counts.unk0);
    if (mem->unk39 == 3) {
        if (flag_getValue(FLAG_05F_UNK) || flag_getValue(FLAG3_9EA_UNK)) {
            if (counts.unk0[0] <= 0) {
                type = 3;
            }
        } else if (flag_getValue(FLAG_05E_UNK) || flag_getValue(FLAG3_9E9_UNK)) {
            if (counts.unk0[0] <= 0) {
                type = 2;
            }
        } else if (counts.unk0[0] <= 0) {
            type = 1;
        }
        if (type != -1) {
            func_80108B04(this, type);
        }
    } else {
        if (counts.unk0[1] < func_80800114_chstoneballcontrol(mem->unk39, 1)) {
            type = 1;
        } else if (counts.unk0[2] < func_80800114_chstoneballcontrol(mem->unk39, 2)) {
            type = 2;
        } else if (counts.unk0[3] < func_80800114_chstoneballcontrol(mem->unk39, 3)) {
            type = 3;
        }
        if (type >= 0) {
            func_80108B04(this, type);
        } else if (counts.unk0[0] < func_80800114_chstoneballcontrol(mem->unk39, 0)) {
            chstoneballcontrol_setBallState(this);
        }
    }
}

s32 _subaddiefind_findActorsByPropIds(void *, Actor **, s32);

typedef struct {
    u8 pad0[0x6C];
    u32 pad6C_21 : 11;
    u32 unk6C_9 : 12;
    u32 pad6C_0 : 9;
} Struct_chstoneballcontrol_1638_a;

void chstoneballcontrol_countBalls(Actor *this, s32 *arg1) {
    Actor *list[20];
    Struct_chstoneballcontrol_1638 ids;
    s32 n;
    s32 i;

    ids = D_808050CC_chstoneballcontrol;
    n = _subaddiefind_findActorsByPropIds(&ids, list, 20);
    arg1[2] = 0;
    arg1[1] = 0;
    arg1[0] = 0;
    for (i = 0; i < n; i++) {
        switch (((Struct_chstoneballcontrol_1638_a *)list[i])->unk6C_9) {
            case 0x155:
                arg1[1]++;
                break;
            case 0x29E:
                arg1[2]++;
                break;
            case 0x1B8:
                arg1[3]++;
                break;
        }
    }
    arg1[0] = arg1[1] + arg1[2] + arg1[3];
}

void chstoneballcontrol_updatePlayers(Actor *arg0, s32 arg1) {
    Struct_chstoneballcontrol_mem *mem = actor_getAdditionalMem(arg0, 0);
    s32 i;

    for (i = 0; i < mem->unk3A; i++) {
        chstoneballcontrol_queueRandomEvent(arg0, i, arg1);
    }
}

void chstoneballcontrol_setPlayerState(ActorMarker *arg0, s32 arg1) {
    Actor *temp_a0;

    temp_a0 = actorList_getFromMarker(arg0);
    switch (arg1) {                                 /* irregular */
    case 0:
        chstoneballcontrol_setState(temp_a0, 2);
        return;
    case 1:
        chstoneballcontrol_setState(temp_a0, 0xB);
        return;
    }
}

void chstoneballcontrol_queueRandomEvent(Actor *arg0, s32 arg1, s32 arg2) {
    Struct_chstoneballcontrol_mem *mem = actor_getAdditionalMem(arg0, 0);

    switch (mem->state[arg1]) {
        case 0:
            break;
        case 2:
            chstoneballcontrol_setPlayerControl(arg1, arg2);
            break;
        case 1:
            chstoneballcontrol_setPlayerState(mem->balls[arg1], arg2);
            break;
    }
}

void chstoneballcontrol_setBallState(Actor *arg0) {
    Struct_chstoneballcontrol_mem *mem = actor_getAdditionalMem(arg0, 0);
    f32 value = rand_f();
    s32 type;

    if (map_getCurrent() == 0xBB && arg0->unk70_10 == 1) {
        return;
    }
    if (value < D_80805010_chstoneballcontrol[mem->unk39][0]) {
        type = 1;
    } else {
        if (value < D_80805010_chstoneballcontrol[mem->unk39][1]) {
            type = 2;
        } else {
            type = 3;
        }
    }
    func_80108B04(arg0, type);
}

ActorData* chstoneballcontrol_actor1B7_getActorData()
{
    return &D_808050D4_chstoneballcontrol;
}
void dustEmitter_spawnPuff(f32 *, s32, s32 *, s32, f32, f32, s32, s32, s32);
void _sukickball_clearPlayerReady(Actor *, s32);
void func_800F4F98(s32, ActorMarker *);
void chstoneballcontrol_spawnGoalParticles(Actor *, s32);
typedef struct {
    u8 pad0[0x14];
    f32 unk14;
    f32 unk18;
    u8 pad1C[4];
    u8 unk20;
} Struct_chstoneballcontrol_1944;

void _subaddiefade_startFadeOut(Actor*);

void chstoneballcontrol_resetBallTarget(Actor *actor, s32 arg1) {
    Struct_chstoneballcontrol_1944 *mem = actor_getAdditionalMem(actor, 0);

    if (actor->unk70_10 == 2 && arg1 != actor->unk70_10 && actor->unk3C != NULL) {
        if (_sukickball_isPlayerBallOwner(actorList_getFromMarker(actor->unk3C), mem->unk20)) {
            func_800F4F98(mem->unk20, actor->marker);
        }
        _sukickball_clearPlayerReady(actorList_getFromMarker(actor->unk3C), mem->unk20);
    }
    if (actor->unk70_10 == 3 && arg1 == 2 && actor->marker->unk24_22 == 0x253) {
        mem->unk14 = 20.0f;
        mem->unk18 = 2.0f;
        _subaddiefade_startFadeOut(actor);
        chstoneballcontrol_updateGoal(actor);
        arg1 = 4;
    }
    func_80101FDC(actor, arg1);
    if (actor->unk70_10 == 6) {
        chstoneballcontrol_updateGoal(actor);
        _subaddiefade_startFadeOut(actor);
        dustEmitter_spawnPuff(actor->position, 0, &D_8080511C_chstoneballcontrol, 1, 0.75f, 0.0f, 0x7D, 0xFA, 0);
        switch (actor->marker->unk24_22) {
            case 0x267:
                chstoneballcontrol_spawnGoalParticles(actor, 1);
                break;
            case 0x254:
                chstoneballcontrol_spawnGoalParticles(actor, 2);
                break;
        }
    }
}

void chstoneballcontrol_initBall(void *arg0)
{
  void *temp_v0;
  temp_v0 = (0, actor_getAdditionalMem(arg0, 0));
  *((s8 *) (((s8 *) temp_v0) + 0x20)) = 0x7F;
  *((f32 *) (((s8 *) temp_v0) + 4)) = 0.0f;
  *((f32 *) (((s8 *) temp_v0) + 0)) = .0f;
  *((f32 *) (((s8 *) arg0) + 0x24)) = 0.0f;
}

void chstoneballcontrol_initBallAtFloor(Actor *arg0) {
    arg0->unk74_17 = FALSE;
    actor_enableCollision(arg0);
    arg0->scale = 1.5f;
    arg0->rotation[0] = rand_fBounded(0.0f, 45.0f);
    arg0->rotation[2] = rand_fBounded(0.0f, 45.0f);
    chstoneballcontrol_initBall(arg0);
    if (map_getCurrent() != 0xBB) {
        arg0->position[1] = -75.0f;
    } else {
        arg0->position[1] = -425.0f;
    }
}

s32 activePlayer_includedInTransformMask(s32);
s32 activePlayer_pushOutOfSphere(f32[3], f32, f32);
f32 rand_f(void);
s32 _sukickball_isPlayerBallTarget(Actor *, s32);
void character_get_velocity_vec3f(s32, f32 *);
f32 character_getYaw(u32);
f32 time_getDelta(void);
f32 ml_cosf(f32);
f32 ml_sinf();
void ml_vec3f_add(f32[3], f32[3]);
void ml_translateAngleDist(f32 *, f32, f32);
f32 ml_approxHorizontalDistance(f32[3], f32[3]);
void ml_getHorizontalOffsetByYaw(f32[3], f32, f32);
s32 timer_reachedZero(f32 *);
void chstoneballcontrol_handleBoundary(Actor *);
void chstoneballcontrol_fadeBall(Actor *);
void chstoneballcontrol_spawnDust(f32 *);
void chstoneballcontrol_checkCollisions(Actor *);
void chstoneballcontrol_findNearestPlayer(Actor *);
void chstoneballcontrol_setKickTarget(Actor *);

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8[3];
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    u8 unk20;
} Struct_chstoneballcontrol_1BE0;

void chstoneballcontrol_updateBallMotion(Actor *this) {
    Struct_chstoneballcontrol_1BE0 *mem = actor_getAdditionalMem(this, 0);
    Actor *controller = actorList_getFromMarker(this->unk3C);
    f32 kickerPosition[3];
    f32 oldPosition[3];
    f32 velocity[3];
    Actor *kicker;
    Actor *ball;
    f32 cosine;
    f32 sine;

    if (!activePlayer_includedInTransformMask(0x80)) {
        activePlayer_pushOutOfSphere(&this->position[0], 0.0f, 25.0f);
    }
    switch ((s32)this->unk70_10) {
        case 5:
            if (map_getCurrent() != 0xBB) {
                if (this->position[1] < 25.0f) {
                    this->position[1] += 5.0f;
                }
                if (this->alpha < 240.0f) {
                    this->alpha += 15.0f;
                } else if (this->position[1] >= 25.0f) {
                    this->unk70_10 = 1;
                    this->alpha = 0xFF;
                }
            } else {
                if (this->position[1] < -325.0f) {
                    this->position[1] += 5.0f;
                }
                if (this->alpha < 240.0f) {
                    this->alpha += 15.0f;
                } else if (this->position[1] >= -325.0f) {
                    this->unk70_10 = 1;
                    this->alpha = 0xFF;
                }
            }
            break;
        case 1:
            chstoneballcontrol_findNearestPlayer(this);
            chstoneballcontrol_checkCollisions(this);
            chstoneballcontrol_handleBoundary(this);
            break;
        case 2:
            ml_vec3f_copy(oldPosition, this->position);
            chstoneballcontrol_checkCollisions(this);
            if (_sukickball_isPlayerBallOwner(controller, mem->unk20)) {
                character_getCoords(mem->unk20, kickerPosition);
                this->unk54 = character_getYaw(mem->unk20);
                this->position[1] = 0.0f;
                ml_getHorizontalOffsetByYaw(this->position, this->unk54, 60.0f);
                ml_vec3f_add(this->position, kickerPosition);
                character_get_velocity_vec3f(mem->unk20, velocity);
                this->unk50 = velocity[0] * velocity[0] + velocity[2] * velocity[2];
                ml_vec3f_copy(this->actorDataf, kickerPosition);
            } else {
                kicker = actorList_getFromMarker(_sukickball_getPlayerMarker(controller, mem->unk20));
                this->position[1] = 0.0f;
                ml_getHorizontalOffsetByYaw(this->position, kicker->rotation[1], 60.0f);
                ml_vec3f_add(this->position, kicker->position);
                this->unk54 = kicker->rotation[1];
                this->unk50 = kicker->actorDataf[3] * kicker->actorDataf[3];
                ml_vec3f_copy(this->actorDataf, kicker->position);
            }
            if (ml_approxHorizontalDistance(oldPosition, this->position) > 25.0f && rand_f() < 0.1f) {
                dustEmitter_spawnPuff(oldPosition, 0, D_80805120_chstoneballcontrol, 1, 0.75f, 0.0f, 0x4B, 0x96, 0);
            }
            timer_reachedZero(&mem->unk0);
            chstoneballcontrol_findNearestPlayer(this);
            if (_sukickball_isPlayerBallTarget(controller, mem->unk20)) {
                ball = actorList_getFromMarker(_sukickball_getPlayerMarker(controller, mem->unk20));
                if (ball->unk64_20 == TRUE) {
                    chstoneballcontrol_setKickTarget(this);
                    ball->unk58 = 0.0f;
                    ball->unk64_20 = FALSE;
                }
            }
            chstoneballcontrol_handleBoundary(this);
            break;
        case 3:
            chstoneballcontrol_checkCollisions(this);
            ml_translateAngleDist(this->position, this->rotation[1], this->actorDataf[3] * time_getDelta());
            this->actorDataf[3] -= 6.0f;
            if (this->marker->unk24_22 == 0x253 && this->actorDataf[3] < 600.0f) {
                mem->unk14 += mem->unk18;
                mem->unk18 += 0.5f;
            }
            if (this->actorDataf[3] <= 0.0f) {
                chstoneballcontrol_resetBallTarget(this, 1);
                chstoneballcontrol_updateGoal(this);
            }
            chstoneballcontrol_findNearestPlayer(this);
            if (rand_f() < 0.15f && this->actorDataf[3] > 120.0f) {
                dustEmitter_spawnPuff(this->position, 0, D_80805120_chstoneballcontrol, 1, 0.75f, 0.0f, 0x32, 0x64, 0);
            }
            chstoneballcontrol_handleBoundary(this);
            break;
        case 4:
            chstoneballcontrol_checkCollisions(this);
            chstoneballcontrol_fadeBall(this);
            break;
        case 6:
            this->actorDataf[3] -= 15.0f;
            chstoneballcontrol_fadeBall(this);
            break;
    }
    if (this->actorDataf[3] > 30.0f) {
        cosine = ml_cosf(this->rotation[1]);
        sine = ml_sinf();
        this->rotation[0] += 2.0f * (cosine * this->actorDataf[3]) / 30.0f;
        this->rotation[2] -= 2.0f * (sine * this->actorDataf[3]) / 30.0f;
    }
    if (this->marker->unk24_22 == 0x253 && this->unk70_10 != 4 && this->unk70_10 != 6 && this->unk7C_12 && rand_f() < 0.1f) {
        chstoneballcontrol_spawnDust(mem->unk8);
    }
    if (mem->unk1C > 0.0f) {
        mem->unk1C -= time_getDelta();
    }
}

void chstoneballcontrol_handleBoundary(Actor *arg0) {
    s32 side = chstoneballcontrol_getBoundarySide(arg0);

    if (map_getCurrent() != 0xBB) {
        arg0->position[1] = 30.0f;
    } else {
        arg0->position[1] = -320.0f;
    }
    if (side != -1) {
        chstoneballcontrol_resolveBoundary(arg0, side);
    }
}

void chstoneballcontrol_fadeBall(Actor *this) {
    this->position[1] -= 5.0f;
    this->alpha *= 0.7f;
    this->scale *= 0.95f;
}

void chstoneballcontrol_updateGoal(Actor *arg0) {
    Actor *controller = actorList_getFromMarker(arg0->unk3C);

    if (arg0->marker->unk24_22 == 0x253) {
        chstoneballcontrol_spawnGoalEffects(arg0->position);
        chstoneballcontrol_resetKicker(arg0);
        _subaddieaudioquick_playSound(arg0, arg0->position, D_80804FD4_chstoneballcontrol);
        _subaddiefade_startFadeOut(arg0);
        chstoneballcontrol_resetBallTarget(arg0, 4);
        chstoneballcontrol_checkNearbyPlayers(controller, arg0->position);
    }
}

s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);

void chstoneballcontrol_spawnGoalParticles(Actor *this, s32 arg1) {
    void *p;

    p = (void *)func_800BABB8(0, this->position, NULL, 1.0f, D_80805134_chstoneballcontrol);

    func_800BA670(p, (arg1 == 1) ? 0x679 : 0x67A);
    particleEmitter_emitN((s32)p, 0xA);
    _subaddieaudioquick_playSound(this, this->position, D_80804FE8_chstoneballcontrol);
}

void chstoneballcontrol_spawnDust(f32 *arg0) {
    particleEmitter_spawnFromCommands(arg0, NULL, 1.0f, 2, D_80805178_chstoneballcontrol);
}

void chstoneballcontrol_spawnGoalEffects(f32 *arg0) {
    particleEmitter_spawnFromCommands(arg0, NULL, 1.0f, 0xA, D_808051C0_chstoneballcontrol);
    particleEmitter_spawnFromCommands(arg0, NULL, 1.0f, 5, D_80805210_chstoneballcontrol);
}

int ml_vec3f_within_horizontal_distance(f32 *, f32, f32 *);

s32 chstoneballcontrol_getBoundarySide(Actor *this) {
    s32 i;

    if (map_getCurrent() == 0xBB) {
        if (this->position[0] < -3055.0f) {
            return 2;
        }
        if (this->position[0] > -1145.0f) {
            return 0;
        }
        if (this->position[2] < -1555.0f) {
            return 3;
        }
        if (this->position[2] > -445.0f) {
            return 1;
        }
        for (i = 0; i < 6; i++) {
            if (ml_vec3f_within_horizontal_distance(this->position, 100.0f, D_80805258_chstoneballcontrol[i])) {
                return 1;
            }
        }
        return -1;
    }
    if (this->position[0] < -675.0f) {
        return 2;
    }
    if (this->position[0] > 675.0f) {
        return 0;
    }
    if (this->position[2] < -675.0f) {
        return 3;
    }
    if (this->position[2] > 675.0f) {
        return 1;
    }
    return -1;
}

void chstoneballcontrol_scoreGoal(Actor *, s32);

void chstoneballcontrol_resolveBoundary(Actor *this, s32 side) {
    if (map_getCurrent() != 0xBB) {
        switch (side) {
            case 0:
                if (this->position[2] > -183.0f && this->position[2] < 183.0f) {
                    if (this->unk70_10 != 4 && this->position[0] > 720.0f) {
                        chstoneballcontrol_scoreGoal(this, 0);
                    }
                    if (this->position[0] > 801.0f) {
                        this->position[0] = 846.0f;
                        this->actorDataf[3] = 0.0f;
                    }
                } else {
                    this->position[0] = 720.0f;
                    this->actorDataf[3] = 0.0f;
                    chstoneballcontrol_resetBallTarget(this, 6);
                }
                break;
            case 1:
                if (this->position[0] < 183.0f && this->position[0] > -183.0f) {
                    if (this->unk70_10 != 4 && this->position[2] > 720.0f) {
                        chstoneballcontrol_scoreGoal(this, 1);
                    }
                    if (this->position[2] > 801.0f) {
                        this->position[2] = 846.0f;
                        this->actorDataf[3] = 0.0f;
                    }
                } else {
                    this->position[2] = 720.0f;
                    this->actorDataf[3] = 0.0f;
                    chstoneballcontrol_resetBallTarget(this, 6);
                }
                break;
            case 2:
                if (this->position[2] < 183.0f && this->position[2] > -183.0f) {
                    if (this->unk70_10 != 4 && this->position[0] < -720.0f) {
                        chstoneballcontrol_scoreGoal(this, 2);
                    }
                    if (this->position[0] < -801.0f) {
                        this->position[0] = -846.0f;
                        this->actorDataf[3] = 0.0f;
                    }
                } else {
                    this->position[0] = -720.0f;
                    this->actorDataf[3] = 0.0f;
                    chstoneballcontrol_resetBallTarget(this, 6);
                }
                break;
            case 3:
                if (this->position[0] > -183.0f && this->position[0] < 183.0f) {
                    if (this->unk70_10 != 4 && this->position[2] < -720.0f) {
                        chstoneballcontrol_scoreGoal(this, 3);
                    }
                    if (this->position[2] < -801.0f) {
                        this->position[2] = -846.0f;
                        this->actorDataf[3] = 0.0f;
                    }
                } else {
                    this->position[2] = -720.0f;
                    this->actorDataf[3] = 0.0f;
                    chstoneballcontrol_resetBallTarget(this, 6);
                }
                break;
        }
    } else if (this->position[0] > -1145.0f || this->position[0] < -3255.0f || this->position[2] > -745.0f || this->position[2] < -1255.0f) {
        this->actorDataf[3] = 0.0f;
        chstoneballcontrol_resetBallTarget(this, 6);
    }
}

typedef struct {
    ActorMarker *marker;
    s16 unk4[2];
    u32 pad8_1 : 31;
    u32 unk8_0 : 1;
} Struct_chstoneballcontrol_2C30;

s32 *cube_getNearbyCubeList(f32 *);
Struct_chstoneballcontrol_2C30 *cube_getProps(s32);
Struct_chstoneballcontrol_2C30 *cube_getPropsEnd(s32);

void chstoneballcontrol_playCollisionSound(Actor *, Actor *);
void chstoneballcontrol_separatePlayer(Actor *, s32);
void chstoneballcontrol_pushBall(Actor *, Actor *);

void chstoneballcontrol_checkCollisions(Actor *actor) {
    s32 *cube;
    Struct_chstoneballcontrol_2C30 *prop;
    Struct_chstoneballcontrol_2C30 *end;
    ActorMarker *marker;

    for (cube = cube_getNearbyCubeList(actor->position); *cube != 0; cube++) {
        prop = cube_getProps(*cube);
        end = cube_getPropsEnd(*cube);
        for (; prop < end; prop++) {
            if (prop->unk8_0) {
                marker = prop->marker;
                if (marker != actor->marker) {
                    if (marker->unk24_22 == 0x267 || marker->unk24_22 == 0x253 || marker->unk24_22 == 0x254) {
                        chstoneballcontrol_playCollisionSound(actor, actorList_getFromMarker(marker));
                    }
                    if (marker->unk24_22 == 0) {
                        chstoneballcontrol_separatePlayer(actor, marker->unk18_5);
                    }
                    if (marker->unk24_22 == 0x237) {
                        chstoneballcontrol_pushBall(actor, actorList_getFromMarker(marker));
                    }
                }
            }
        }
    }
}

void chstoneballcontrol_playCollisionSound(Actor *arg0, Actor *arg1) {
    Struct_chstoneballcontrol_ballMem *mem = actor_getAdditionalMem(arg0, 0);

    if (_sukickball_separatePlayers(arg0->position, arg1->position, 60.0f) && mem->unk1C <= 0.0f) {
        sfxsource_playPackedAtPosition(0x7FFF4482, arg0->position, 0x138801F4);
        mem->unk1C = 0.75f;
    }
}

void chstoneballcontrol_separatePlayer(Actor *arg0, s32 arg1) {
    Actor *controller = actorList_getFromMarker(arg0->unk3C);
    f32 position[3];

    if (arg0->unk70_10 != 2 && _sukickball_isPlayerReady(controller, arg1)) {
        character_getCoords(arg1, position);
        _sukickball_separatePlayers(position, arg0->position, 60.0f);
    }
}

void chstoneballcontrol_pushBall(Actor *arg0, Actor *arg1) {
    Actor *controller = actorList_getFromMarker(arg0->unk3C);

    if (arg0->unk70_10 != 2 && _sukickball_isPlayerReady(controller, chstoneballcontrol_getPlayerIndex(arg1))) {
        _sukickball_separatePlayers(arg1->position, arg0->position, 60.0f);
    }
}

void chstoneballcontrol_resetKicker(Actor *arg0) {
    Struct_chstoneballcontrol_ballMem *mem = actor_getAdditionalMem(arg0, 0);
    Actor *controller = actorList_getFromMarker(arg0->unk3C);

    if (mem->unk20 != 0x7F) {
        if (_sukickball_isPlayerBallOwner(controller, mem->unk20)) {
            func_800F4F98(mem->unk20, arg0->marker);
            _sukickball_clearPlayerReady(controller, mem->unk20);
        } else {
            _sukickball_clearPlayerReady(controller, mem->unk20);
        }
        mem->unk20 = 0x7F;
        mem->unk0 = 10000000.0f;
    }
}

void chstoneballcontrol_resetKicker(Actor *);

void chstoneballcontrol_scoreGoal(Actor *this, s32 player) {
    Actor *controller = actorList_getFromMarker(this->unk3C);

    chstoneballcontrol_resetKicker(this);
    switch (this->marker->unk24_22) {
        case 0x267:
            _sukickball_updatePlayerScore(controller, D_808052A0_chstoneballcontrol[player], 1);
            break;
        case 0x253:
            _sukickball_updatePlayerScore(controller, D_808052A0_chstoneballcontrol[player], 3);
            break;
        case 0x254:
            _sukickball_updatePlayerScore(controller, D_808052A0_chstoneballcontrol[player], 2);
            break;
    }
    this->unk70_10 = 4;
    _subaddiefade_startFadeOut(this);
}

void chstoneballcontrol_updateKickEvent(ActorMarker *arg0, s32 arg1, u32 arg2, s32 arg3) {
    Actor *actor = actorList_getFromMarker(arg0);
    Struct_chstoneballcontrol_ballMem *mem = actor_getAdditionalMem(actor, 0);

    switch (arg1) {
        case 3:
            chstoneballcontrol_resetBallTarget(actor, 1);
            break;
        case 1:
            mem->unk4 = time_getDelta() * arg2;
            chstoneballcontrol_setKickTarget(actor);
            break;
    }
}

typedef struct {
    f32 unk0;
    u8 pad4[0x1C];
    u8 unk20;
} Struct_chstoneballcontrol_3148;

s32 _sukickball_isPlayerBallTarget(Actor *, s32);
void _sukickball_setPlayerReady(Actor *, s32, s32);
void _sukickball_clearPlayerReady(Actor *, s32);
s32 _sukickball_isPlayerReady(Actor *, s32);
void _chstoneballcontrol_updateKickEvent();
s32 character_isStable(s32);
s32 character_getTransform(s32);
int position_isWithinRangeOf(f32 *, f32, f32 *);
f32 ml_vec3f_distance_sq(f32 *, f32 *);
void character_setAttachmentCallback(s32, ActorMarker *, void (*)());
void func_800F4F98(s32, ActorMarker *);

void chstoneballcontrol_findNearestPlayer(Actor *this) {
    Struct_chstoneballcontrol_3148 *mem = actor_getAdditionalMem(this, 0);
    Struct_chstoneballcontrol_808052B0 dist = D_808052B0_chstoneballcontrol;
    Actor *controller = actorList_getFromMarker(this->unk3C);
    Struct_chstoneballcontrol_BF0 *controllerMem = actor_getAdditionalMem(controller, 0);
    s32 i;
    s32 nearest;
    f32 nearestDist;

    if (controller->unk70_10 != 4 && controller->unk70_10 != 7) {
        return;
    }
    if (mem->unk0 != 0.0f && this->unk70_10 != 1) {
        return;
    }
    nearest = 0x7F;
    nearestDist = 10000000.0f;
    for (i = 0; i < controllerMem->unk3A; i++) {
        if (this->unk70_10 != 2 || i != mem->unk20) {
            if (_sukickball_isPlayerReady(controller, i) == 0) {
                Struct_chstoneballcontrol_808052C0 position = D_808052C0_chstoneballcontrol;
                Actor *ball;

                if (_sukickball_isPlayerBallOwner(controller, i)) {
                    if (character_isStable(i) && character_getTransform(i) == 8) {
                        character_getCoords(i, position.f);
                        if (position_isWithinRangeOf(this->position, 65.0f, position.f)) {
                            dist.f[i] = ml_vec3f_distance_sq(this->position, position.f);
                        }
                    }
                } else {
                    ball = actorList_getFromMarker(_sukickball_getPlayerMarker(controller, i));
                    ml_vec3f_copy(position.f, ball->position);
                    if (position_isWithinRangeOf(this->position, 65.0f, position.f)) {
                        dist.f[i] = ml_vec3f_distance_sq(this->position, position.f);
                    }
                }
            }
        }
    }
    for (i = 0; i < controllerMem->unk3A; i++) {
        if (this->unk70_10 == 2 && i == mem->unk20) {
            continue;
        }
        if (dist.f[i] < nearestDist) {
            nearestDist = dist.f[i];
            nearest = i;
        }
    }
    if (nearest != 0x7F) {
        if (mem->unk20 != 0x7F) {
            if (_sukickball_isPlayerBallTarget(controller, mem->unk20)) {
                _sukickball_clearPlayerReady(controller, mem->unk20);
            } else {
                func_800F4F98(mem->unk20, this->marker);
                _sukickball_clearPlayerReady(controller, mem->unk20);
            }
        }
        mem->unk20 = nearest;
        mem->unk0 = 1.5f;
        if (_sukickball_isPlayerBallOwner(controller, mem->unk20)) {
            character_setAttachmentCallback(mem->unk20, this->marker, _chstoneballcontrol_updateKickEvent);
        } else {
            ((Actor *)actorList_getFromMarker(_sukickball_getPlayerMarker(controller, mem->unk20)))->unk64_20 = FALSE;
        }
        switch (this->marker->unk24_22) {
            case 0x267:
                _sukickball_setPlayerReady(controller, mem->unk20, 1);
                break;
            case 0x253:
                _sukickball_setPlayerReady(controller, mem->unk20, 3);
                break;
            case 0x254:
                _sukickball_setPlayerReady(controller, mem->unk20, 2);
                break;
        }
        chstoneballcontrol_resetBallTarget(this, 2);
        this->actorDataf[3] = 0.0f;
    }
}

typedef struct {
    f32 unk0;
    f32 unk4;
    u8 pad8[0x18];
    u8 unk20;
} Struct_chstoneballcontrol_3538;

void _sukickball_clearPlayerReady(Actor *, s32);
void func_800F4F98(s32, ActorMarker *);
f32 character_getYaw(u32);
f32 ml_map_f(f32 value, f32 in_min, f32 in_max, f32 out_min, f32 out_max);
void sfxsource_playPackedAtPosition(u32, f32 *, u32);

void chstoneballcontrol_setKickTarget(Actor *this) {
    Actor *ball;
    Struct_chstoneballcontrol_3538 *mem;
    Actor *kicker;

    ball = actorList_getFromMarker(this->unk3C);
    mem = (Struct_chstoneballcontrol_3538 *)actor_getAdditionalMem(this, 0);
    if (_sukickball_isPlayerBallOwner(ball, mem->unk20)) {
        this->rotation[1] = character_getYaw(mem->unk20);
        this->actorDataf[3] = ml_map_f(mem->unk4, 0.0f, 1.0f, 450.0f, 900.0f);
        func_800F4F98(mem->unk20, this->marker);
        _sukickball_clearPlayerReady(ball, mem->unk20);
    } else {
        kicker = actorList_getFromMarker(_sukickball_getPlayerMarker(ball, mem->unk20));
        this->rotation[1] = kicker->rotation[1];
        this->actorDataf[3] = ml_map_f(kicker->unk58, 8.0f, 16.0f, 450.0f, 900.0f);
        kicker->unk58 = 0.0f;
        _sukickball_clearPlayerReady(ball, mem->unk20);
    }
    this->unk70_10 = 3;
    mem->unk20 = 0x7F;
    mem->unk0 = 0.0f;
    sfxsource_playPackedAtPosition(0x7FFF453C, this->position, 0x3E800640);
}

void chstoneballcontrol_updateKickState(s32 arg0)
{
    chstoneballcontrol_resetBallTarget(arg0,0);
}

ActorData* chstoneballcontrol_actor155_getActorData()
{
    return &D_808052CC_chstoneballcontrol;
}
ActorData* chstoneballcontrol_actor1B8_getActorData()
{
    return &D_80805314_chstoneballcontrol;
}
ActorData* chstoneballcontrol_actor29E_getActorData()
{
    return &D_8080535C_chstoneballcontrol;
}
s32 chstoneballcontrol_actor1B6_eventHandler(Actor *arg0, s32 arg1, s32 arg2) {
    Struct_chstoneballcontrol_kickerMem *mem = actor_getAdditionalMem(arg0, 0);

    switch (arg1) {
        case 1:
            inputHistory_setController(mem->inputHistory, ((Struct_chstoneballcontrol_kicker *)arg0)->unk64_27);
            break;
        default:
            return FALSE;
    }
    return TRUE;
}

void inputHistory_update(void *);
int inputHistory_justReleased(void *, s32);
int inputHistory_justPressed(void *, s32);
s32 inputHistory_getStateLengthChangesAgo(void *, s32, s32);
f32 _subaddiejoy_updateStickYaw(Actor *);
void _sukickball_updateKickAnimation(Actor *, f32, f32);
s32 _sukickball_updateBallPosition(Actor *, f32 *);
void _sukickball_updatePlayerYaw(Actor *);
f32 _sukickball_getPlayerYaw(s32);
void _sukickball_setPlayerStartPosition(s32, f32 *);
s32 actor_isAnimAt(Actor *, f32);
#include "core2/anctrl.h"
s32 actor_isNearIdealYaw(Actor *, f32);
void actor_turnToIdealYaw(Actor *, f32);
void ml_vec3f_add(f32[3], f32[3]);
void ml_vec3f_getVecFromYaw(f32 *, f32, f32);
int position_isWithinRangeOf(f32 *, f32, f32 *);
f32 time_getDelta(void);
f32 rand_f(void);
void chstoneballcontrol_updateTarget(Actor *);
void chstoneballcontrol_alignToTarget(Actor *);
void chstoneballcontrol_resolveCollisions(Actor *);
Actor *chstoneballcontrol_findTargetActor(Actor *);
void chstoneballcontrol_moveTowardTarget(Actor *);

typedef struct {
    void *inputHistory;
    f32 unk4;
    f32 unk8[3];
} Struct_chstoneballcontrol_3724;

void chstoneballcontrol_actor1B6_update(Actor *this) {
    Struct_chstoneballcontrol_3724 *mem = actor_getAdditionalMem(this, 0);
    Actor *controller;
    f32 delta;
    Struct_chstoneballcontrol_50B0 offset;
    s32 pad;

    delta = time_getDelta();
    controller = actorList_getFromMarker(this->unk3C);
    inputHistory_update(mem->inputHistory);
    mem->unk4 -= delta;
    switch (this->unk70_10) {
        case 10:
            this->actorDataf[5] = 0.0f;
            this->actorDataf[3] = _subaddiejoy_updateStickYaw(this);
            if (_sukickball_isPlayerReady(controller, this->unk6C_0)) {
                this->actorDataf[3] = ml_map_f(this->actorDataf[3], 0.0f, 1.0f, 0.0f, func_80800070_chstoneballcontrol(this));
            } else {
                this->actorDataf[3] = ml_map_f(this->actorDataf[3], 0.0f, 1.0f, 0, func_80800040_chstoneballcontrol(this));
            }
            if (_sukickball_isPlayerReady(controller, this->unk6C_0) && inputHistory_justReleased(mem->inputHistory, 1)) {
                this->unk58 = ml_map_f(inputHistory_getStateLengthChangesAgo(mem->inputHistory, 1, 1) * time_getDelta(), 0.0f, 1.0f, 450.0f, 900.0f);
                this->unk64_20 = TRUE;
            }
            chstoneballcontrol_moveTowardTarget(this);
            _sukickball_updateKickAnimation(this, func_8080009C_chstoneballcontrol(this), func_80800040_chstoneballcontrol(this));
            if (inputHistory_justPressed(mem->inputHistory, 9)) {
                chstoneballcontrol_setState(this, 8);
            }
            break;
        case 8:
            if (this->unk50 == 0) {
                if (actor_isAnimAt(this, 0.3077f)) {
                    anctrl_setPlaybackType(actor_getAnimCtrl(this), 3);
                    this->unk50 = 1.0f;
                    this->actorDataf[3] = 1050.0f;
                    dustEmitter_spawnPuff(this->position, 0, &D_80805418_chstoneballcontrol, 1, 0.75f, 0.0f, 0x7D, 0xFA, 0);
                }
            } else if (this->unk50 != 0) {
                this->unk50 += delta;
                if (this->unk50 > 2.5f || this->actorDataf[3] < 150.0f) {
                    chstoneballcontrol_setState(this, 2);
                    this->actorDataf[3] = func_8080009C_chstoneballcontrol(this);
                } else {
                    this->actorDataf[3] *= 0.9f;
                }
            }
            this->actorDataf[5] = 0;
            ml_vec3f_getVecFromYaw(&this->actorDataf[4], this->rotation[1], this->actorDataf[3] * delta);
            ml_vec3f_add(this->position, &this->actorDataf[4]);
            if (this->unk64_29) {
                _subaddiejoy_updateStickYaw(this);
                if (!actor_isNearIdealYaw(this, 8.0f)) {
                    actor_turnToIdealYaw(this, 8.0f);
                }
            }
            chstoneballcontrol_resolveCollisions(this);
            break;
        case 12:
            if (this->actorDataf[3] < 150.0f) {
                chstoneballcontrol_setState(this, 2);
                this->actorDataf[3] = func_8080009C_chstoneballcontrol(this);
            } else {
                this->actorDataf[3] *= 0.9f;
            }
            this->actorDataf[5] = 0.0f;
            ml_vec3f_getVecFromYaw(&this->actorDataf[4], this->unk54, this->actorDataf[3] * delta);
            ml_vec3f_add(this->position, &this->actorDataf[4]);
            break;
        case 2:
            if (this->unk64_29) {
                this->unk70_10 = 0xA;
                this->unk58 = 0.0f;
            }
            if (!chstoneballcontrol_findTargetActor(this)) {
                chstoneballcontrol_setState(this, 1);
            }
            if (_sukickball_isPlayerReady(controller, this->unk6C_0)) {
                if (rand_f() < 0.95f) {
                    chstoneballcontrol_setState(this, 5);
                } else {
                    this->actorDataf[7] = rand_fBounded(0.0f, 2.5f);
                    chstoneballcontrol_setState(this, 4);
                }
            }
            chstoneballcontrol_moveTowardTarget(this);
            _sukickball_updateKickAnimation(this, func_8080009C_chstoneballcontrol(this), func_80800040_chstoneballcontrol(this));
            break;
        case 1:
            _sukickball_setPlayerStartPosition(this->unk6C_0, this->actorDataf);
            chstoneballcontrol_moveTowardTarget(this);
            _sukickball_updateKickAnimation(this, func_8080009C_chstoneballcontrol(this), func_80800040_chstoneballcontrol(this));
            if (chstoneballcontrol_findTargetActor(this)) {
                chstoneballcontrol_setState(this, 2);
            }
            if (position_isWithinRangeOf(this->position, 50.0f, this->actorDataf)) {
                chstoneballcontrol_setState(this, 3);
            }
            break;
        case 3:
            if (chstoneballcontrol_findTargetActor(this)) {
                chstoneballcontrol_setState(this, 2);
            }
            _sukickball_updatePlayerYaw(this);
            _sukickball_updateKickAnimation(this, func_8080009C_chstoneballcontrol(this), func_80800040_chstoneballcontrol(this));
            break;
        case 4:
            offset = D_8080540C_chstoneballcontrol;
            if (this->actorDataf[7] > 0.0f) {
                this->actorDataf[7] -= delta;
            } else {
                chstoneballcontrol_setState(this, 5);
            }
            if (!_sukickball_isPlayerReady(controller, this->unk6C_0)) {
                chstoneballcontrol_setState(this, 1);
            }
            _sukickball_setPlayerStartPosition(this->unk6C_0, this->actorDataf);
            ml_getHorizontalOffsetByYaw(offset.v, _sukickball_getPlayerYaw(this->unk6C_0), 250.0f);
            ml_vec3f_add(this->actorDataf, offset.v);
            if (ml_vec3f_within_horizontal_distance(this->position, 100.0f, this->actorDataf) || _sukickball_isPlayerReady(controller, this->unk6C_0) == 3) {
                chstoneballcontrol_setState(this, 5);
            }
            chstoneballcontrol_moveTowardTarget(this);
            _sukickball_updateKickAnimation(this, func_8080009C_chstoneballcontrol(this), func_80800040_chstoneballcontrol(this));
            break;
        case 5:
            chstoneballcontrol_updateTarget(this);
            chstoneballcontrol_alignToTarget(this);
            chstoneballcontrol_setState(this, 6);
            break;
        case 6:
            if (_sukickball_isPlayerReady(controller, this->unk6C_0)) {
                chstoneballcontrol_alignToTarget(this);
            } else {
                chstoneballcontrol_setState(this, 2);
            }
            break;
        case 7:
            if (this->actorDataf[7] > 0.0f) {
                this->actorDataf[7] -= delta;
            } else {
                chstoneballcontrol_setState(this, 2);
            }
            chstoneballcontrol_moveTowardTarget(this);
            _sukickball_updateKickAnimation(this, func_8080009C_chstoneballcontrol(this), func_80800040_chstoneballcontrol(this));
            break;
        case 9:
            this->unk58 = 0.0f;
            this->rotation[1] += this->actorDataf[7];
            this->unk64_20 = FALSE;
            if (this->actorDataf[7] > 1.0f) {
                this->actorDataf[7] *= 0.95f;
            } else if (this->actorDataf[7] < -1.0f) {
                this->actorDataf[7] *= 0.95f;
            } else {
                chstoneballcontrol_setState(this, 2);
                this->actorDataf[7] = 0.0f;
            }
            break;
    }
    if (_sukickball_updateBallPosition(this, mem->unk8)) {
        if (this->unk70_10 == 8) {
            chstoneballcontrol_setState(this, 2);
        } else if (!this->unk64_29) {
            chstoneballcontrol_setRandomTarget(this, NULL);
        }
    } else {
        ml_vec3f_copy(mem->unk8, this->position);
    }
}

s32 rand_percentChance(f32);
s32 rand_iBounded(s32, s32);

s32 chstoneballcontrol_chooseTargetPlayer(s32 arg0, s32 arg1) {
    s32 ret = arg0;

    switch (arg1) {
        case 0:
            if (rand_percentChance(0.149993896484375f)) {
                return 0;
            }
            break;
        case 1:
            if (rand_percentChance(0.2249908447265625f)) {
                return 0;
            }
            break;
        case 2:
            if (rand_percentChance(0.29998779296875f)) {
                return 0;
            }
            break;
    }
    while (ret == arg0) {
        ret = rand_iBounded(1, 4);
    }
    return ret;
}

s32 _sukickball_isPlayerReady(Actor *, s32);
void _sukickball_setArenaEdgePosition(s32, f32[3]);
void chstoneballcontrol_getPlayerPosition(Actor *, s32);

void chstoneballcontrol_updateTarget(Actor *this) {
    Actor *controller = actorList_getFromMarker(this->unk3C);
    Struct_chstoneballcontrol_144 *local = actor_getAdditionalMem(controller, 0);

    switch (_sukickball_isPlayerReady(controller, this->unk6C_0)) {
        case 1:
            _sukickball_setArenaEdgePosition(this->unk6C_0, this->actorDataf);
            break;
        case 3:
            chstoneballcontrol_getPlayerPosition(this, chstoneballcontrol_chooseTargetPlayer(this->unk6C_0, local->unk39));
            break;
        case 2:
            _sukickball_setArenaEdgePosition(chstoneballcontrol_chooseTargetPlayer(this->unk6C_0, local->unk39), this->actorDataf);
            break;
        case 0:
            break;
    }
}

void chstoneballcontrol_getPlayerPosition(Actor *this, s32 player) {
    Actor *controller = actorList_getFromMarker(this->unk3C);
    Actor *ball;

    if (_sukickball_isPlayerBallOwner(controller, player)) {
        character_getCoords(player, this->actorDataf);
    } else {
        ball = actorList_getFromMarker(_sukickball_getPlayerMarker(controller, player));
        ml_vec3f_copy(this->actorDataf, ball->position);
    }
}

void actor_turnToIdealYaw(Actor *, f32);
s32 actor_isNearIdealYaw(Actor *, f32);
f32 func_80102D78(Actor *, f32 *);
f32 rand_fBounded(f32, f32);

void chstoneballcontrol_alignToTarget(Actor *this) {
    Actor *controller = actorList_getFromMarker(this->unk3C);

    if (_sukickball_isPlayerReady(controller, this->unk6C_0) == 1) {
        _sukickball_setArenaEdgePosition(this->unk6C_0, this->actorDataf);
    }
    this->unk54 = func_80102D78(this, this->actorDataf);
    if (!actor_isNearIdealYaw(this, 16.0f)) {
        actor_turnToIdealYaw(this, 16.0f);
        return;
    }
    if (!actor_isNearIdealYaw(this, 4.0f)) {
        actor_turnToIdealYaw(this, 4.0f);
        return;
    }
    this->unk58 = rand_fBounded(10.0f, 16.0f);
    this->unk64_20 = TRUE;
    chstoneballcontrol_setState(this, 2);
}

s32 _sukickball_isPlayerBallTarget(Actor *, s32);
int position_isWithinRangeOf(f32 *, f32, f32 *);
f32 ml_vec3f_magnitude(f32 *);
void character_get_velocity_vec3f(s32, f32 *);
void ml_translateAngleDist(f32 *, f32, f32);
f32 time_getDelta(void);
f32 rand_f(void);
f32 func_80102D78(Actor *, f32 *);
f32 ml_getYawBetween(f32 *, f32 *);
s32 character_getActionForTarget(s32, ActorMarker *);
s32 character_interruptWithPosition(u32, s32, f32 *);
void character_warpToPosition(s32, f32 *);

void chstoneballcontrol_resolveCollisions(Actor *this) {
    Actor *ball = NULL;
    Actor *controller;
    s32 i;
    Struct_chstoneballcontrol_BF0 *controllerMem = actor_getAdditionalMem(actorList_getFromMarker(this->unk3C), 0);
    s32 pad;
    f32 position[3];
    f32 speed;
    f32 mySpeed;
    f32 velocity[3];

    for (i = 0; i < controllerMem->unk3A; i++) {
        if (i != this->unk6C_0) {
            controller = actorList_getFromMarker(this->unk3C);
            if (_sukickball_isPlayerBallTarget(controller, i)) {
                ball = actorList_getFromMarker(_sukickball_getPlayerMarker(controller, i));
                position[0] = ball->position[0];
                position[1] = ball->position[1];
                position[2] = ball->position[2];
            } else {
                character_getCoords(i, position);
            }
            if (position_isWithinRangeOf(this->position, 90.0f, position)) {
                mySpeed = ml_vec3f_magnitude(&this->actorDataf[4]);
                if (_sukickball_isPlayerBallOwner(controller, i)) {
                    character_get_velocity_vec3f(i, velocity);
                    speed = ml_vec3f_magnitude(velocity) * time_getDelta();
                } else {
                    speed = ml_vec3f_magnitude(&ball->actorDataf[4]) * time_getDelta();
                }
                if (speed < mySpeed) {
                    if (_sukickball_isPlayerBallOwner(controller, i)) {
                        _sukickball_separatePlayers(this->position, position, 60.0f);
                        character_warpToPosition(i, position);
                        if (this->unk70_10 == 8) {
                            Struct_chstoneballcontrol_50B0 push = D_8080541C_chstoneballcontrol;
                            f32 coords[3];
                            f32 yaw;

                            character_getCoords(i, coords);
                            yaw = func_80102D78(this, coords);
                            ml_translateAngleDist(push.v, yaw, 150.0f);
                            character_interruptWithPosition(i, 3, this->position);
                        }
                    } else {
                        _sukickball_separatePlayers(this->position, ball->position, 60.0f);
                        if (this->unk70_10 == 8) {
                            ball->unk58 = 1.5f;
                            ball->unk64_20 = TRUE;
                            chstoneballcontrol_setState(ball, 0xC);
                            ball->actorDataf[3] = this->actorDataf[3] * 0.75f;
                            ball->unk54 = func_80102D78(this, ball->position);
                            this->actorDataf[3] *= 0.5f;
                        }
                    }
                } else {
                    _sukickball_separatePlayers(position, this->position, 60.0f);
                    if (rand_f() < 0.5f && _sukickball_isPlayerReady(controller, this->unk6C_0) == 0) {
                        chstoneballcontrol_setRandomTarget(this, position);
                    }
                    if (_sukickball_isPlayerBallOwner(controller, i) && character_getActionForTarget(i, this->marker) == 2) {
                        f32 kicker[3];

                        character_getCoords(i, kicker);
                        this->unk54 = ml_getYawBetween(kicker, this->position);
                        chstoneballcontrol_setState(this, 0xC);
                        this->actorDataf[3] = speed * 0.75f / time_getDelta();
                    }
                    this->unk58 = 1.5f;
                    this->unk64_20 = TRUE;
                }
            }
        }
    }
}

void *inputHistory_new(s32);
void inputHistory_setController(void *, s32);
void inputHistory_setMode(void *, s32);
s32 _gcstatusDll_getPlayerCount(void);

typedef struct {
    u8 pad0[0x64];
    u32 unk64_31 : 1;
    u32 unk64_30 : 1;
    u32 unk64_29 : 1;
    u32 unk64_28 : 2;
    u32 unk64_0 : 27;
} Struct_chstoneballcontrol_46C4_bits;

typedef struct {
    void *inputHistory;
    u8 pad4[0x10];
    u8 unk14;
} Struct_chstoneballcontrol_46C4;

void chstoneballcontrol_actor1B6_init(Actor *this) {
    Struct_chstoneballcontrol_46C4 *local = (Struct_chstoneballcontrol_46C4 *)actor_getAdditionalMem(this, 0);

    this->unk64_31 = TRUE;
    this->scale = 0.5f;
    actor_enableCollision(this);
    switch (map_getCurrent()) {
        case 0xC6:
            local->unk14 = 0;
            break;
        case 0xC8:
            local->unk14 = 1;
            break;
        case 0xC9:
            local->unk14 = 2;
            break;
        case 0xBB:
            local->unk14 = 3;
            break;
        case 0x17F:
            local->unk14 = 4;
            if (this->unk6C_0 < _gcstatusDll_getPlayerCount()) {
                ((Struct_chstoneballcontrol_46C4_bits *)this)->unk64_29 = TRUE;
                ((Struct_chstoneballcontrol_46C4_bits *)this)->unk64_28 = this->unk6C_0;
            }
            break;
    }
    local->inputHistory = inputHistory_new(2);
    inputHistory_setController(local->inputHistory, this->unk6C_0);
    inputHistory_setMode(local->inputHistory, 2);
}

void chstoneballcontrol_actor1B6_free(Actor *arg0) {
    Struct_chstoneballcontrol_kickerMem *mem = actor_getAdditionalMem(arg0, 0);

    inputHistory_free(mem->inputHistory);
}

void ml_vec3f_add(f32[3], f32[3]);
Actor *_subaddiefind_findNearestActor(f32 *, s32, s32, f32 *);
f32 func_80102D78(Actor *, f32 *);
s32 actor_isNearIdealYaw(Actor *, f32);
f32 ml_normalizeAngle_f(f32);
void ml_getHorizontalOffsetByYaw(f32[3], f32, f32);
int ml_vec3f_within_horizontal_distance(f32 *, f32, f32 *);
f32 rand_f(void);

Actor *chstoneballcontrol_findTargetActor(Actor *this) {
    Actor *target;
    f32 distance;
    Actor *other;
    f32 yaw;
    f32 speed;

    target = _subaddiefind_findNearestActor(this->position, 0x155, -1, &distance);
    if (target == NULL) {
        target = _subaddiefind_findNearestActor(this->position, 0x29E, -1, &distance);
        if (target == NULL) {
            target = _subaddiefind_findNearestActor(this->position, 0x1B8, -1, &distance);
            if (target == NULL) {
                return NULL;
            }
        }
    } else if ((target->unk70_10 == 2 && !ml_vec3f_within_horizontal_distance(this->position, 100.0f, target->position))
        || target->unk70_10 == 6 || target->unk70_10 == 4 || target->unk70_10 == 3) {
        switch (target->unk70_10) {
            case 2:
                other = _subaddiefind_findNearestActor(this->position, 0x155, 2, &distance);
                break;
            case 3:
                other = _subaddiefind_findNearestActor(this->position, 0x155, 3, &distance);
                break;
            case 6:
                other = _subaddiefind_findNearestActor(this->position, 0x155, 6, &distance);
                break;
            case 4:
                other = _subaddiefind_findNearestActor(this->position, 0x155, 4, &distance);
                break;
        }
        if (other != NULL && (other->unk70_10 == 1 || other->unk70_10 == 3)) {
            target = other;
        }
    }
    if (target->unk70_10 == 2) {
        yaw = target->unk54 - func_80102D78(this, target->actorDataf);
        speed = 0.0f;
        yaw = ml_normalizeAngle_f(yaw);
        if (yaw < 90.0f) {
            yaw = target->unk54 + 65.0f;
            speed = target->unk50 * (1.0f / 150.0f);
        } else if (yaw > 270.0f) {
            yaw = target->unk54 - 65.0f;
            speed = target->unk50 * (1.0f / 150.0f);
        } else if (target->unk50 > 10.0f) {
            speed = target->unk50 * (1.0f / 350.0f);
        }
        if (speed < 25.0f) {
            speed = 25.0f;
        }
        if (speed < 30.0f) {
            this->unk54 = func_80102D78(this, target->actorDataf);
            if (!actor_isNearIdealYaw(this, 45.0f) && actor_isNearIdealYaw(this, 90.0f) && rand_f() < 0.8f) {
                chstoneballcontrol_setState(this, 8);
            }
        }
        ml_getHorizontalOffsetByYaw(this->actorDataf, yaw, speed);
        ml_vec3f_add(this->actorDataf, target->position);
    } else {
        ml_vec3f_copy(this->actorDataf, target->position);
    }
    return target;
}

f32 func_80102D78(Actor *, f32 *);
s32 actor_isNearIdealYaw(Actor *, f32);
void actor_turnToIdealYaw(Actor *, f32);
f32 ml_normalizeAngle_f(f32);
f32 time_getDelta(void);
void ml_getHorizontalOffsetByYaw(f32[3], f32, f32);
void chstoneballcontrol_decreaseSpeed();
void chstoneballcontrol_increaseSpeed();

void chstoneballcontrol_moveTowardTarget(Actor *this) {
    Struct_chstoneballcontrol_50B0 unused = D_80805428_chstoneballcontrol;
    Actor *controller = actorList_getFromMarker(this->unk3C);

    if (this->unk70_10 != 0xA) {
        this->unk54 = func_80102D78(this, this->actorDataf);
        if (!actor_isNearIdealYaw(this, 240.0f)) {
            chstoneballcontrol_decreaseSpeed(this);
        } else {
            chstoneballcontrol_increaseSpeed(this);
        }
        if (!actor_isNearIdealYaw(this, 16.0f)) {
            actor_turnToIdealYaw(this, 16.0f);
        } else if (!actor_isNearIdealYaw(this, 4.0f)) {
            actor_turnToIdealYaw(this, 4.0f);
        }
    } else if (!actor_isNearIdealYaw(this, 32.0f)) {
        actor_turnToIdealYaw(this, 32.0f);
    } else if (!actor_isNearIdealYaw(this, 16.0f)) {
        actor_turnToIdealYaw(this, 16.0f);
    } else if (!actor_isNearIdealYaw(this, 4.0f)) {
        actor_turnToIdealYaw(this, 4.0f);
    }
    if (_sukickball_isPlayerReady(controller, this->unk6C_0) && func_80800070_chstoneballcontrol(this) < this->actorDataf[3]) {
        this->actorDataf[3] = func_80800070_chstoneballcontrol(this);
    }
    ml_getHorizontalOffsetByYaw(&this->actorDataf[4], this->rotation[1], this->actorDataf[3] * time_getDelta());
    ml_vec3f_sum(this->position, this->position, &this->actorDataf[4]);
    chstoneballcontrol_resolveCollisions(this);
    this->rotation[1] = ml_normalizeAngle_f(this->rotation[1]);
}

void chstoneballcontrol_increaseSpeed(Actor *arg0) {
    if (arg0->actorDataf[3] < func_80800040_chstoneballcontrol(arg0)) {
        arg0->actorDataf[3] += chstoneballcontrol_getSpeedIncrement(arg0);
    } else {
        arg0->actorDataf[3] = func_80800040_chstoneballcontrol(arg0);
    }
}

void chstoneballcontrol_decreaseSpeed(u8 *this) {
    if (func_8080009C_chstoneballcontrol(this) < *(f32 *)(this + 0x24)) {
        *(f32 *)(this + 0x24) -= chstoneballcontrol_getSpeedDecrement(this);
    }
}

ActorData* chstoneballcontrol_actor1B6_getActorData()
{
    return &D_80805434_chstoneballcontrol;
}
