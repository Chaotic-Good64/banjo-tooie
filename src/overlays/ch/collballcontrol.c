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
} Struct_chcollballcontrol_mem;

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8[3];
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    u8 unk20;
} Struct_chcollballcontrol_ballMem;

typedef struct {
    s32 inputHistory;
    f32 unk4;
    f32 unk8[3];
    u8 unk14;
} Struct_chcollballcontrol_kickerMem;

typedef struct {
    u8 pad0[0x64];
    u32 unk64_29 : 3;
    u32 unk64_27 : 2;
    u32 unk64_0 : 27;
} Struct_chcollballcontrol_kicker;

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
void inputHistory_setController(s32, s32);
f32 rand_f(void);
f32 rand_fBounded(f32, f32);
f32 time_getDelta(void);
void chcollballcontrol_finishMatch(Actor *this);
void chcollballcontrol_positionParticipant(Actor *arg0, s32 arg1);
void chcollballcontrol_checkArenaProgress(Actor *arg0);
void chcollballcontrol_updateParticipants(Actor *arg0, s32 arg1);
void chcollballcontrol_updateParticipant(Actor *arg0, s32 arg1, s32 arg2);
void chcollballcontrol_queueRandomEvent(Actor *arg0);
void chcollballcontrol_checkArenaBoundary(Actor *arg0);
void chcollballcontrol_shrinkBall(Actor *arg0);
void chcollballcontrol_handleGoldenBall(Actor *arg0);
void chcollballcontrol_spawnGoalParticles(Actor *this, s32 arg1);
void chcollballcontrol_spawnBallParticles(f32 *arg0);
void chcollballcontrol_spawnImpactParticles(f32 *arg0);
s32 chcollballcontrol_findArenaSide(Actor *arg0);
void chcollballcontrol_resolveArenaSide(Actor *this, s32 side);
void chcollballcontrol_checkNearbyActors(Actor *arg0);
void chcollballcontrol_playCollisionSound(Actor *arg0, Actor *arg1);
void chcollballcontrol_pushPlayerAway(Actor *arg0, s32 arg1);
void chcollballcontrol_pushBallAway(Actor *arg0, Actor *arg1);
void chcollballcontrol_releaseBallOwner(Actor *arg0);
void chcollballcontrol_scoreGoal(Actor *arg0, s32 arg1);
void chcollballcontrol_findNearestOwner(Actor *this);
void chcollballcontrol_launchBall(Actor *this);
void chcollballcontrol_setState(Actor *this, s32 arg1);
void chcollballcontrol_updateKicker(Actor *arg0);
void chcollballcontrol_getOwnerPosition(Actor *this, s32 player);
void chcollballcontrol_turnTowardTarget(Actor *this);
void chcollballcontrol_avoidNearbyActors(Actor *this);
Actor *chcollballcontrol_findBallTarget(Actor *this);
void chcollballcontrol_moveTowardTarget(Actor *this);
void chcollballcontrol_increaseSpeed(Actor *arg0);
void chcollballcontrol_decreaseSpeed(u8 *this);

void chcollballcontrol_setState(Actor *this, s32 arg1);

typedef struct {
    s32 unk0[6];
} Struct_chcollballcontrol_80804D90;

typedef struct {
    f32 f[4];
} Struct_chcollballcontrol_80804F3C;

typedef struct {
    f32 f[3];
} Struct_chcollballcontrol_80804F4C;

typedef struct {
    f32 f[3];
} Struct_chcollballcontrol_32CC;

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chcollballcontrol_Anim;

void chcollballcontrol_actor19E_update(Actor *this);
void func_80105834(Actor *);
void func_8010A730(Actor *, GraphicsBuffers *);
void chcollballcontrol_actor19E_free(Actor *arg0);
void chcollballcontrol_actor19E_init(Actor *this);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chcollballcontrol_actor19E_eventHandler(Actor *this, s32 msg, s32 arg2);
void chcollballcontrol_updateBall(Actor *this);
void _sukickball_drawBall(Actor *, GraphicsBuffers *);
void chcollballcontrol_resetActorState(s32 arg0);
void chcollballcontrol_initBall(Actor *arg0);
void chcollballcontrol_actor19F_update(Actor *this);
void _sukickball_drawController(Actor *, GraphicsBuffers *);
void chcollballcontrol_actor19F_free(Actor *arg0);
void chcollballcontrol_actor19F_init(Actor *arg0);
s32 chcollballcontrol_actor19F_eventHandler(Actor *arg0, s32 arg1, s32 arg2);

s32 D_80804C50_chcollballcontrol[5] = { 0x001304B1, 0x000A00A6, 0x00164E20, 0x000101F4, 0x13880000 };
s32 D_80804C64_chcollballcontrol[4] = { 0x00130413, 0x00180001, 0x01F41388, 0x00000000 };
s32 D_80804C74_chcollballcontrol[4] = { 0x001304F4, 0x00164E20, 0x000101F4, 0x13880000 };
s32 D_80804C84_chcollballcontrol[5] = { 0x00130482, 0x000A0100, 0x00167D00, 0x000101F4, 0x13880000 };
s32 D_80804C98_chcollballcontrol[7] = { 0x0013053C, 0x000A0100, 0x00167D00, 0x00010000, 0x00020001, 0x01F41388, 0x00000000 };
f32 D_80804CB4_chcollballcontrol[5] = { 150.0f, 225.0f, 300.0f, 0.0f, 400.0f };

f32 D_80804CC8_chcollballcontrol[5][2] = {
    { 1.0f, 0.0f },
    { 0.75f, 1.0f },
    { 0.75f, 0.75f },
    { 0.3333f, 0.6666f },
    { 0.3333f, 0.6666f },
};

s32 D_80804CF0_chcollballcontrol[5][6] = {
    { 3, 0, 0, 0, 0, 0 },
    { 4, 0, 1, 0, 1, 0 },
    { 5, 1, 1, 0, 1, 1 },
    { 4, 0, 0, 2, 0, 0 },
    { 5, 1, 0, 1, 0, 1 },
};

s32 D_80804D68_chcollballcontrol[5] = { 45, 45, 45, 0, 60 };
s32 D_80804D7C_chcollballcontrol[5] = { 4, 4, 4, 1, 4 };
Struct_chcollballcontrol_80804D90 D_80804D90_chcollballcontrol = { { 0, 0, 0, 0, 0, 0 } };

ActorData D_80804DA8_chcollballcontrol = {
    /*0x0*/ 0x3F,
    /*0x2*/ 0x19E,
    /*0x4*/ 0x637,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chcollballcontrol_actor19E_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x8,
    /*0x26*/ 0x4,
    /*0x28*/ chcollballcontrol_actor19E_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0x40,
    /*0x32*/ 0,
    /*0x34*/ chcollballcontrol_actor19E_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x202,
    /*0x40*/ chcollballcontrol_actor19E_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80804DF0_chcollballcontrol = -56;
s32 D_80804DF4_chcollballcontrol[5] = { -56, 255, 255, 255, 200 };

s32 D_80804E08_chcollballcontrol[17] = {
    0x0A10000A, 0xFFCE0000, 0xFFCE0032, 0x00320032, 0x002CFF83, 0x004BFF83, 0x007D0096, 0x007D001B,
    0xFF06FEA2, 0x0027FD30, 0xFD3002D0, 0x02D00022, 0x01000180, 0x00800100, 0x002A0080, 0x01000300,
    0x04000000,
};

s32 D_80804E4C_chcollballcontrol[18] = {
    0x001D09E2, 0x001BFF06, 0xFF060015, 0x006600CC, 0x00220040, 0x004C0007, 0x00070027, 0x000000C8,
    0x000000F0, 0x00161000, 0x000C000F, 0x002C0000, 0x00640000, 0x000000FA, 0x0000002A, 0x00800100,
    0x03000400, 0x00000000,
};

s32 D_80804E94_chcollballcontrol[20] = {
    0x001D0678, 0x00150066, 0x00CC000A, 0xFFFB0000, 0xFFFB0005, 0x00000005, 0x002CFF06, 0x0064FF06,
    0x012C00FA, 0x012C001B, 0xFF6AFED4, 0x00220080, 0x00800100, 0x03000027, 0xFD30FD30, 0x02D002D0,
    0x00161000, 0x002A0080, 0x01000300, 0x04000000,
};

s32 D_80804EE4_chcollballcontrol[18] = {
    0x001D09DC, 0x00190001, 0x00062302, 0x000AFFFB, 0x0019FFF1, 0x00050032, 0x000F002C, 0x00000060,
    0x00000000, 0x00D80000, 0x0022010A, 0x03000200, 0x0500002A, 0x00000002, 0x04000700, 0x0015004C,
    0x00B30016, 0x00040000,
};

s32 D_80804F2C_chcollballcontrol[4] = { 0, 2, 1, 3 };
Struct_chcollballcontrol_80804F3C D_80804F3C_chcollballcontrol = { { 10000000.0f, 10000000.0f, 10000000.0f, 10000000.0f } };
Struct_chcollballcontrol_80804F4C D_80804F4C_chcollballcontrol = { { 0.0f, 0.0f, 0.0f } };

ActorData D_80804F58_chcollballcontrol = {
    /*0x0*/ 0x44,
    /*0x2*/ 0x1A1,
    /*0x4*/ 0x670,
    /*0x6*/ 5,
    /*0x8*/ NULL,
    /*0xC*/ chcollballcontrol_updateBall,
    /*0x10*/ func_80105834,
    /*0x14*/ _sukickball_drawBall,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x4,
    /*0x28*/ chcollballcontrol_resetActorState,
    /*0x2C*/ NULL,
    /*0x30*/ 0x24,
    /*0x32*/ 0,
    /*0x34*/ chcollballcontrol_initBall,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80804FA0_chcollballcontrol = {
    /*0x0*/ 0x42,
    /*0x2*/ 0x1A3,
    /*0x4*/ 0x677,
    /*0x6*/ 5,
    /*0x8*/ NULL,
    /*0xC*/ chcollballcontrol_updateBall,
    /*0x10*/ func_80105834,
    /*0x14*/ _sukickball_drawBall,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x6,
    /*0x28*/ chcollballcontrol_resetActorState,
    /*0x2C*/ NULL,
    /*0x30*/ 0x24,
    /*0x32*/ 0,
    /*0x34*/ chcollballcontrol_initBall,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80804FE8_chcollballcontrol = {
    /*0x0*/ 0x43,
    /*0x2*/ 0x1A2,
    /*0x4*/ 0x672,
    /*0x6*/ 5,
    /*0x8*/ NULL,
    /*0xC*/ chcollballcontrol_updateBall,
    /*0x10*/ func_80105834,
    /*0x14*/ _sukickball_drawBall,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x4,
    /*0x28*/ chcollballcontrol_resetActorState,
    /*0x2C*/ NULL,
    /*0x30*/ 0x24,
    /*0x32*/ 0,
    /*0x34*/ chcollballcontrol_initBall,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

Struct_chcollballcontrol_Anim D_80805030_chcollballcontrol[13] = {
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

Struct_chcollballcontrol_32CC D_80805098_chcollballcontrol = { { 0.0f, 0.0f, 0.0f } };
Struct_chcollballcontrol_32CC D_808050A4_chcollballcontrol = { { 0.0f, 0.0f, 0.0f } };
s32 D_808050B0_chcollballcontrol = -56;
Struct_chcollballcontrol_32CC D_808050B4_chcollballcontrol = { { 0.0f, 0.0f, 0.0f } };
Struct_chcollballcontrol_32CC D_808050C0_chcollballcontrol = { { 0.0f, 0.0f, 0.0f } };

ActorData D_808050CC_chcollballcontrol = {
    /*0x0*/ 0x40,
    /*0x2*/ 0x19F,
    /*0x4*/ 0x66A,
    /*0x6*/ 11,
    /*0x8*/ D_80805030_chcollballcontrol,
    /*0xC*/ chcollballcontrol_actor19F_update,
    /*0x10*/ func_80105834,
    /*0x14*/ _sukickball_drawController,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x4,
    /*0x28*/ chcollballcontrol_actor19F_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0x18,
    /*0x32*/ 0,
    /*0x34*/ chcollballcontrol_actor19F_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x3,
    /*0x40*/ chcollballcontrol_actor19F_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chcollballcontrol_startDialogue(ActorMarker **arg0, s32 arg1, s32 arg2) {
    _subaddiedialog_show(*arg0, arg1, arg2 | 0xE, (f32 *)(arg0 + 1), 0x33);
}

f32 func_80800040_chcollballcontrol(this)
    Actor *this;
{
    return D_80804CB4_chcollballcontrol[((u8 *)actor_getAdditionalMem(this, 0))[0x14]];
}

f32 func_80800040_chcollballcontrol();              /* extern */

f32 func_80800070_chcollballcontrol() {
    return func_80800040_chcollballcontrol() * 0.75f;
}

f32 func_8080009C_chcollballcontrol() {
    return func_80800040_chcollballcontrol() * 0.33f;
}

f32 func_808000C8_chcollballcontrol() {
    return func_80800040_chcollballcontrol() * 0.05f;
}

f32 func_808000F4_chcollballcontrol() {
    return func_808000C8_chcollballcontrol();
}

s32 func_80800114_chcollballcontrol(s32 arg0, s32 arg1) {
    return D_80804CF0_chcollballcontrol[arg0][arg1];
}

s32 func_80800138_chcollballcontrol(s32 arg0) {
    return D_80804D68_chcollballcontrol[arg0];
}

void func_8080014C_chcollballcontrol(Actor *arg0) {
    Struct_chcollballcontrol_mem *mem = actor_getAdditionalMem(arg0, 0);
    s32 i;

    for (i = 0; i < mem->unk3A; i++) {
        if (mem->unk39 == 1) {
            mem->unk20[i] = 0x32;
        } else {
            mem->unk20[i] = 0;
        }
    }
}

Actor *actor_spawnChild(s32, Actor **);
f32 rand_fBounded(f32, f32);

void chcollballcontrol_spawnParticipant(Actor *arg0, s32 arg1) {
    Actor *sp1C;

    switch (arg1) {
    case 1:
    case 6:
        sp1C = actor_spawnChild(0x1A1, &arg0);
        break;
    case 5:
        sp1C = actor_spawnChild(0x1A1, &arg0);
        sp1C->unk64_19 = 1;
        break;
    case 3:
        sp1C = actor_spawnChild(0x1A3, &arg0);
        break;
    case 2:
        sp1C = actor_spawnChild(0x1A2, &arg0);
        break;
    case 4:
        sp1C = actor_spawnChild(0x1A2, &arg0);
        sp1C->unk64_19 = 1;
        break;
    }
    sp1C->position[0] = rand_fBounded(-470.0f, 470.0f);
    sp1C->position[2] = rand_fBounded(-470.0f, 470.0f);
    sp1C->unk3C = arg0->marker;
}

typedef struct {
    s16 textId;
    s16 choice;
} Struct_chcollballcontrol_2B8_message;

typedef struct {
    u8 pad0[0x10];
    ActorMarker *balls[4];
    s32 unk20[4];
    u8 pad30[9];
    u8 unk39;
    u8 unk3A;
    u8 unk3B;
} Struct_chcollballcontrol_2B8;

s32 _capod_hasUcamPassedTime(f32);
s32 _capod_entrypoint_13(ActorMarker *, ActorMarker *, u32, u32);
s32 func_800D2054(s32, s32, s32);
s32 func_800D211C(s32);
void func_800FDC28();
void func_800CE8D8(s32, f32, s32);
void func_800CE88C(s32, s32);
void camera_setFixedPosition(s32);
s32 flag_getAndSetValue(s32, s32);
s32 game_isReplayMinigame(void);
void _gcfrontend_resetCurrentAction();
void _gcfrontend_resetAction();
u32 _gcgoto_warpToMap(u32, u32);
void func_8080014C_chcollballcontrol(Actor *);
void chcollballcontrol_updateParticipants();

s32 chcollballcontrol_actor19E_eventHandler(Actor *this, s32 msg, s32 arg2) {
    Struct_chcollballcontrol_2B8 *mem = actor_getAdditionalMem(this, 0);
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
                _subaddiedialog_show(this->marker, mem->unk39 + 0x12C7, 6, ((Actor *)actorList_getFromMarker(mem->balls[mem->unk39 + 1]))->position, 0);
                this->unk64_20 = TRUE;
            }
            return 3;
        case 0x2E: switch (((Struct_chcollballcontrol_2B8_message *)&arg2)->textId) {
                case 0x12CC:
                case 0x12CD:
                    if (func_800D2054(1, mem->unk39 + 0x91, mem->unk20[0] + 0x3E80) == 1) {
                        chcollballcontrol_startDialogue((ActorMarker **)this, 0x12D4, 0x200);
                        break;
                    }
                    /* fallthrough */
                case 0x127F:
                case 0x1280:
                case 0x12D4:
                    chcollballcontrol_startDialogue((ActorMarker **)this, 0xCEB, 0x240);
                    break;
                case 0xCEB:
                    if (game_isReplayMinigame()) {
                        if (((Struct_chcollballcontrol_2B8_message *)&arg2)->choice == 1) {
                            _gcfrontend_resetAction();
                        } else {
                            _gcfrontend_resetCurrentAction();
                        }
                    } else if (((Struct_chcollballcontrol_2B8_message *)&arg2)->choice == 1) {
                        _gcgoto_warpToMap(map_getCurrent(), 1);
                    } else {
                        _gcgoto_warpToMap(0x12D, 5);
                    }
                    break;
                case 0x127A:
                    func_800FDC28(0xF);
                    func_8080014C_chcollballcontrol(this);
                    func_800CE8D8(0, func_80800138_chcollballcontrol(mem->unk39), func_80800138_chcollballcontrol(mem->unk39));
                    func_800CE88C(0, 1);
                    chcollballcontrol_updateParticipants(this, 0);
                    this->unk70_10 = 4;
                    break;
                case 0x12D1:
                case 0x12D2:
                    _gcfrontend_resetCurrentAction();
                    break;
                case 0x12C7:
                case 0x12C8:
                case 0x12C9:
                    this->unk64_20 = FALSE;
                    break;
            }
            break;
        case 0x30:
            switch (((Struct_chcollballcontrol_2B8_message *)&arg2)->textId) {
                case 0x12D1:
                    return mem->unk3B;
                case 0x12D4:
                    return func_800D211C(mem->unk39 + 0x91) - 0x3E80;
            }
            break;
        case 0x3D:
            chcollballcontrol_spawnParticipant(this, arg2);
            break;
        case 0x49:
            switch (mem->unk39) {
                case 0:
                case 1:
                case 2:
                    if (!game_isReplayMinigame() && !flag_getAndSetValue(mem->unk39 + 0x41F, TRUE)) {
                        _capod_entrypoint_13(this->marker, NULL, 1, 0x2020);
                        this->unk79_4 = 1;
                    } else {
                        camera_setFixedPosition(0);
                    }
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

s32 flag_getValue(s32 index);
void _capod_entrypoint_14(void);
void camera_setFixedPosition(s32);

typedef struct {
    f32 unk0;
    f32 unk4;
    u8 pad8[0x31];
    u8 unk39;
    u8 unk3A;
} Struct_chcollballcontrol_6FC;

f32 time_getDelta(void);
s32 meter_isEmpty(s32);
s32 meter_hasDroppedBelow(s32, f32);
void func_800FDC28();
u32 _gcgoto_warpToMap(u32, u32);
void _sukickball_updateScoreHud(Actor *, s32, s32);
void chcollballcontrol_finishMatch(Actor *);
void chcollballcontrol_checkArenaProgress(Actor *);

void chcollballcontrol_actor19E_update(Actor *this) {
    Struct_chcollballcontrol_6FC *mem;
    f32 delta;

    mem = actor_getAdditionalMem(this, 0);
    delta = time_getDelta();
    mem->unk0 -= delta;
    mem->unk4 -= delta;
    switch (this->unk70_10) {
        case 1:
            _sukickball_warpPlayersToStart(this);
            if (flag_getValue(FLAG2_6AD_CURRENTLY_SHOWING_INTROTEXT)) {
                break;
            }
            if (this->unk79_4 == 1) {
                break;
            }
            if (this->unk64_20) {
                break;
            }
            if (this->unk79_4 == 2) {
                _capod_entrypoint_14();
            }
            switch (mem->unk39) {
                case 0:
                case 1:
                case 2:
                    camera_setFixedPosition(0);
                    break;
            }
            chcollballcontrol_startDialogue((ActorMarker **)this, 0x127A, 0);
            this->unk70_10 = 3;
            break;
        case 3:
            _sukickball_warpPlayersToStart(this);
            break;
        case 6:
            _sukickball_updateScoreHud(this, 1, mem->unk3A);
            break;
        case 4:
            _sukickball_updateScoreHud(this, 0, mem->unk3A);
            chcollballcontrol_checkArenaProgress(this);
            if (meter_hasDroppedBelow(0, 6.0f)) {
                func_800FDC28(0x10);
            } else if (meter_isEmpty(0)) {
                chcollballcontrol_finishMatch(this);
            }
            break;
        case 7:
            chcollballcontrol_checkArenaProgress(this);
            break;
        case 8:
            _sukickball_updateScoreHud(this, 1, mem->unk3A);
            if (this->unk58 > 0.0f) {
                this->unk58 -= time_getDelta();
            } else {
                _gcgoto_warpToMap(0x12D, 5);
            }
            break;
    }
}

void flag_setValueTrue(s32);

typedef struct {
    u8 pad0[0x20];
    s32 unk20[4];
    u8 unk30[4];
    u8 pad34[0x5];
    u8 unk39;
    u8 unk3A;
    u8 unk3B;
} Struct_chcollballcontrol_8FC;

void func_800FC6B0(s32);
void func_800FDC28();
void jiggyscore_setSelectionState(s32);
s32 func_800D2054(s32, s32, s32);
void func_80101FDC(Actor *, u32);
void chcollballcontrol_updateParticipants();
s32 _sumultiscore_rankPlayers(s32 *, s32 *, s32 *, s32, s32);

void chcollballcontrol_finishMatch(Actor *this) {
    Struct_chcollballcontrol_8FC *mem;
    s32 ranks[4];
    s32 won;
    s32 tied[4];
    s32 text;
    s32 i;

    mem = actor_getAdditionalMem(this, 0);
    this->unk70_10 = 6;
    chcollballcontrol_updateParticipants(this, 1);
    func_800FDC28(0);
    won = _sumultiscore_rankPlayers(mem->unk20, ranks, tied, 1, mem->unk3A);
    if (mem->unk39 < 4) {
        if (this->unk64_19) {
            switch (ranks[0]) {
                case 1:
                    if (tied[0] == 0) {
                        func_800FC6B0(0x16);
                        chcollballcontrol_startDialogue((ActorMarker **)this, 0x12CC, 0x200);
                        break;
                    }
                    /* fallthrough */
                case 2:
                case 3:
                case 4:
                    chcollballcontrol_startDialogue((ActorMarker **)this, 0x12CD, 0x200);
                    func_800FC6B0(0x17);
                    break;
            }
        } else {
            switch (ranks[0]) {
                case 1:
                    if (tied[0] == 0) {
                        func_800D2054(1, mem->unk39 + 0x91, mem->unk20[0] + 0x3E80);
                        flag_setValueTrue(FLAG3_A17_UNK);
                        func_800FC6B0(0x16);
                        func_80101FDC(this, 8);
                        this->unk58 = 2.5f;
                        break;
                    }
                    /* fallthrough */
                case 2:
                case 3:
                    chcollballcontrol_startDialogue((ActorMarker **)this, 0x127F, 0x200);
                    func_800FC6B0(0x17);
                    break;
                case 4:
                    chcollballcontrol_startDialogue((ActorMarker **)this, 0x1280, 0x200);
                    func_800FC6B0(0x17);
                    break;
            }
        }
    } else {
        jiggyscore_setSelectionState(1);
        for (i = 0; i < mem->unk3A; i++) {
            mem->unk30[i] = (ranks[i] == 1) ? 1 : 0;
        }
        if (won) {
            text = 0x12D1;
            mem->unk3B = won;
        } else {
            text = 0x12D2;
        }
        func_800FC6B0(0x10);
        chcollballcontrol_startDialogue((ActorMarker **)this, text, 0);
    }
}

void chcollballcontrol_prepareBall(Actor *arg0) {
    arg0->actorDataf[3] = func_8080009C_chcollballcontrol(arg0);
    arg0->actorDataf[7] = rand_fBounded(0.9f, 1.1f) * 45.0f;
    if (rand_f() < 0.5f) {
        arg0->actorDataf[7] = -arg0->actorDataf[7];
    }
    chcollballcontrol_setState(arg0, 9);
    arg0->unk64_20 = TRUE;
}

s32 _sukickball_isPlayerBallOwner(Actor *, s32);
ActorMarker *_sukickball_getPlayerMarker(Actor *, s32);
int ml_vec3f_within_horizontal_distance(f32 *, f32, f32 *);

typedef struct {
    u8 pad0[0x3A];
    u8 unk3A;
} Struct_chcollballcontrol_BF0;

void chcollballcontrol_interruptNearbyPlayers(Actor *this, f32 *arg1) {
    s32 pad;
    Struct_chcollballcontrol_BF0 *mem = actor_getAdditionalMem(this, 0);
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
                chcollballcontrol_prepareBall(a);
            }
        }
    }
}

void chcollballcontrol_setPlayerControl(s32 arg0, s32 arg1) {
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

typedef struct {
    u8 pad0[0x8];
    f32 unk8;
    u8 padC[0x59];
    u8 unk65;
} Struct_ch_collballcontrol_arg0;

typedef struct {
    u8 pad0[0x3A];
    u8 unk3A;
} Struct_ch_collballcontrol_temp_v0;

void chcollballcontrol_updateIntroText(Struct_ch_collballcontrol_arg0 *arg0, s32 arg1, s32 arg2) {
    if ((arg1 != 0) || (game_isReplayMinigame() != 0)) {
        ((Actor *)(arg0))->unk64_19 = 1;
        _chintrotext_queueText(0x18B5, arg2 + 0xE, 0, 0);
        return;
    }
    arg0->unk65 = (u8) (arg0->unk65 & 0xFFF7);
    _chintrotext_showPending(1);
}

s32 activePlayer_includedInTransformMask(s32); 
void actor_mark_delete(Actor*);
void flag_setValue(s32 index, s32 set);
s32 flag_getValue(s32 index);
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
} Struct_chcollballcontrol_DD8;

s32 _gcstatusDll_getPlayerCount(void);
u8 _sukickball_getArenaIndex(void);
void chcollballcontrol_positionParticipant(Actor *, s32);

void chcollballcontrol_actor19E_init(Actor *this) {
    Struct_chcollballcontrol_DD8 *mem = actor_getAdditionalMem(this, 0);
    Struct_chcollballcontrol_DD8 *other;
    Actor *ball;
    s32 i;
    s32 j;

    mem->unk3C = FALSE;
    if (!activePlayer_includedInTransformMask(0x80)) {
        actor_mark_delete(this);
        return;
    }
    flag_setValue(FLAG2_65A_UNK, TRUE);
    mem->unk39 = _sukickball_getArenaIndex();
    mem->unk3A = D_80804D7C_chcollballcontrol[mem->unk39];
    switch (mem->unk39) {
        case 0:
            chcollballcontrol_updateIntroText((Struct_ch_collballcontrol_arg0 *)this, flag_getValue(FLAG_368_UNK), mem->unk39);
            break;
        case 1:
            chcollballcontrol_updateIntroText((Struct_ch_collballcontrol_arg0 *)this, flag_getValue(FLAG_369_UNK), mem->unk39);
            break;
        case 2:
            chcollballcontrol_updateIntroText((Struct_ch_collballcontrol_arg0 *)this, collectable_isSpawned(0x44, 1), mem->unk39);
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
    for (j = 0; j < mem->unk3A; j++) {
        other = actor_getAdditionalMem(this, 0);
        other->unk34[j] = 0;
        other->balls[j] = NULL;
    }
    if (mem->unk39 == 4) {
        mem->state[0] = 1;
    } else {
        mem->state[0] = 2;
    }
    mem->state[1] = 1;
    mem->state[2] = 1;
    mem->state[3] = 1;
    for (j = 0; j < mem->unk3A; j++) {
        switch (mem->state[j]) {
            case 1:
                ball = actor_spawnChild(0x19F, &this);
                mem->balls[j] = ball->marker;
                ball->unk3C = this->marker;
                break;
            case 2:
                break;
        }
        chcollballcontrol_positionParticipant(this, j);
    }
    _sukickball_setHudItems(this);
    mem->unk3C = TRUE;
}

void chcollballcontrol_actor19E_free(Actor *arg0) {
    Struct_chcollballcontrol_mem *mem = actor_getAdditionalMem(arg0, 0);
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

void chcollballcontrol_setBallOwner(Actor *arg0, s32 arg1) {
    arg0->unk6C_0 = arg1;
    if (arg1 == 2) {
        arg0->unk64_24 = TRUE;
    } else {
        arg0->unk64_24 = FALSE;
    }
}

s32 chcollballcontrol_getPlayerIndex(Actor *arg0) {
    return arg0->unk6C_0;
}

void chcollballcontrol_positionParticipant(Actor *arg0, s32 arg1) {
    Struct_chcollballcontrol_mem *mem = actor_getAdditionalMem(arg0, 0);
    Actor *ball;
    f32 rotation[3];

    switch (mem->state[arg1]) {
        case 1:
            ball = actorList_getFromMarker(mem->balls[arg1]);
            _sukickball_setPlayerStartPosition(arg1, ball->position);
            ball->rotation[1] = _sukickball_getPlayerYaw(arg1);
            ball->unk54 = ball->rotation[1];
            chcollballcontrol_setBallOwner(ball, arg1);
            break;
        case 2:
            character_setControlState(arg1, 2);
            rotation[0] = 0.0f;
            rotation[1] = _sukickball_getPlayerYaw(arg1);
            rotation[2] = 0.0f;
            character_setRotation(arg1, rotation);
            _sukickball_setPlayerStartPosition(arg1, rotation);
            character_warpToPosition(arg1, rotation);
            break;
    }
}

typedef struct {
    u8 pad0[0x39];
    u8 unk39;
} Struct_chcollballcontrol_11E8;

void chcollballcontrol_countArenaObjects(Actor *, Struct_chcollballcontrol_80804D90 *);
void chcollballcontrol_queueRandomEvent(Actor *);
void func_80108B04(Actor *, u32);

void chcollballcontrol_checkArenaProgress(Actor *arg0) {
    Struct_chcollballcontrol_11E8 *mem = actor_getAdditionalMem(arg0, 0);
    Struct_chcollballcontrol_80804D90 sp24 = D_80804D90_chcollballcontrol;
    s32 var_s0 = -1;

    chcollballcontrol_countArenaObjects(arg0, &sp24);
    if (sp24.unk0[1] < func_80800114_chcollballcontrol(mem->unk39, 1)) {
        var_s0 = 1;
    } else if (sp24.unk0[2] < func_80800114_chcollballcontrol(mem->unk39, 2)) {
        var_s0 = 2;
    } else if (sp24.unk0[3] < func_80800114_chcollballcontrol(mem->unk39, 3)) {
        var_s0 = 3;
    } else if (sp24.unk0[4] < func_80800114_chcollballcontrol(mem->unk39, 4)) {
        var_s0 = 4;
    } else if (sp24.unk0[5] < func_80800114_chcollballcontrol(mem->unk39, 5)) {
        var_s0 = 5;
    }
    if (var_s0 >= 0) {
        func_80108B04(arg0, var_s0);
    } else if (sp24.unk0[0] < func_80800114_chcollballcontrol(mem->unk39, 0)) {
        chcollballcontrol_queueRandomEvent(arg0);
    }
}

typedef struct {
    ActorMarker *unk0;
    s32 unk4;
    s32 unk8;
} Struct_chcollballcontrol_2764;

Struct_chcollballcontrol_2764 *cube_getProps(s32);
Struct_chcollballcontrol_2764 *cube_getPropsEnd(s32);

s32 *cube_getNearbyCubesWithBoundary(f32 *);

void chcollballcontrol_countArenaObjects(Actor *arg0, Struct_chcollballcontrol_80804D90 *arg1) {
    s32 i;
    s32 *list;
    Struct_chcollballcontrol_2764 *prop;
    Struct_chcollballcontrol_2764 *end;

    for (i = 0; i < 6; i++) {
        arg1->unk0[i] = 0;
    }
    for (list = cube_getNearbyCubesWithBoundary(arg0->position); *list != 0; list++) {
        prop = cube_getProps(*list);
        end = cube_getPropsEnd(*list);
        for (; prop < end; prop++) {
            if (prop->unk8 & 1) {
                switch (prop->unk0->unk24_22) {
                    case 0x44:
                        if (((Actor *)actorList_getFromMarker(prop->unk0))->unk64_19) {
                            arg1->unk0[5]++;
                        } else {
                            arg1->unk0[1]++;
                        }
                        break;
                    case 0x43:
                        if (((Actor *)actorList_getFromMarker(prop->unk0))->unk64_19) {
                            arg1->unk0[4]++;
                        } else {
                            arg1->unk0[2]++;
                        }
                        break;
                    case 0x42:
                        arg1->unk0[3]++;
                        break;
                }
            }
        }
    }
    arg1->unk0[0] = arg1->unk0[1] + arg1->unk0[2] + arg1->unk0[3] + arg1->unk0[4] + arg1->unk0[5];
}

void chcollballcontrol_updateParticipants(Actor *arg0, s32 arg1) {
    s32 var_s0;
    Struct_ch_collballcontrol_temp_v0 *temp_v0;

    temp_v0 = actor_getAdditionalMem(arg0, 0);
    var_s0 = 0;
    if ((s32) temp_v0->unk3A > 0) {
        do {
            chcollballcontrol_updateParticipant(arg0, var_s0, arg1);
            var_s0 += 1;
        } while (var_s0 < (s32) temp_v0->unk3A);
    }
}

void chcollballcontrol_setBallState(ActorMarker *arg0, s32 arg1) {
    Actor *temp_a0;

    temp_a0 = actorList_getFromMarker(arg0);
    switch (arg1) {                                 /* irregular */
    case 0:
        chcollballcontrol_setState(temp_a0, 2);
        return;
    case 1:
        chcollballcontrol_setState(temp_a0, 0xB);
        return;
    }
}

void chcollballcontrol_updateParticipant(Actor *arg0, s32 arg1, s32 arg2) {
    Struct_chcollballcontrol_mem *mem = actor_getAdditionalMem(arg0, 0);

    switch (mem->state[arg1]) {
        case 0:
            break;
        case 2:
            chcollballcontrol_setPlayerControl(arg1, arg2);
            break;
        case 1:
            chcollballcontrol_setBallState(mem->balls[arg1], arg2);
            break;
    }
}

typedef struct {
    u8 pad0[0x39];
    u8 unk39;
} Struct_chcollballcontrol_1650;

void func_80108B04(Actor *, u32);
f32 rand_f(void);
int rand_percentChance(f32);

void chcollballcontrol_queueRandomEvent(Actor *arg0) {
    Struct_chcollballcontrol_1650 *sp1C;
    f32 sp18;
    s32 var_a1;

    sp1C = actor_getAdditionalMem(arg0, 0);
    sp18 = rand_f();
    if (map_getCurrent() == 0x12D && arg0->unk70_10 == 1) {
        return;
    }
    if (sp18 < D_80804CC8_chcollballcontrol[sp1C->unk39][0] && sp1C->unk39 != 1) {
        if (rand_percentChance(0.5f) || sp1C->unk39 == 0) {
            var_a1 = 1;
        } else {
            var_a1 = 5;
        }
    } else {
        if (sp18 < D_80804CC8_chcollballcontrol[sp1C->unk39][1]) {
            if (rand_percentChance(0.5f)) {
                var_a1 = 2;
            } else {
                var_a1 = 4;
            }
        } else {
            var_a1 = 3;
        }
    }
    func_80108B04(arg0, var_a1);
}

ActorData* chcollballcontrol_actor19E_getActorData()
{
    return &D_80804DA8_chcollballcontrol;
}
void func_80101FDC(Actor*, u32);

typedef struct {
    u8 pad0[0x14];
    f32 unk14;
    f32 unk18;
    u8 pad1C[4];
    u8 unk20;
} Struct_chcollballcontrol_1764;

void dustEmitter_spawnPuff(f32 *, s32, s32 *, s32, f32, f32, s32, s32, s32);
void func_800F4F98(s32, ActorMarker *);
void _sukickball_clearPlayerReady(Actor *, s32);
void _subaddiefade_startFadeOut(Actor *);
void chcollballcontrol_handleGoldenBall(Actor *);
void chcollballcontrol_spawnGoalParticles(Actor *, s32);

void chcollballcontrol_setActorState(Actor *actor, s32 arg1) {
    Struct_chcollballcontrol_1764 *mem = actor_getAdditionalMem(actor, 0);

    if (actor->unk70_10 == 2 && arg1 != actor->unk70_10 && actor->unk3C != NULL) {
        if (_sukickball_isPlayerBallOwner(actorList_getFromMarker(actor->unk3C), mem->unk20)) {
            func_800F4F98(mem->unk20, actor->marker);
        }
        _sukickball_clearPlayerReady(actorList_getFromMarker(actor->unk3C), mem->unk20);
    }
    if (actor->unk70_10 == 3 && arg1 == 2 && actor->marker->unk24_22 == 0x42) {
        mem->unk14 = 20.0f;
        mem->unk18 = 2.0f;
        _subaddiefade_startFadeOut(actor);
        chcollballcontrol_handleGoldenBall(actor);
        arg1 = 4;
    }
    func_80101FDC(actor, arg1);
    if (actor->unk70_10 == 6) {
        chcollballcontrol_handleGoldenBall(actor);
        _subaddiefade_startFadeOut(actor);
        dustEmitter_spawnPuff(actor->position, 0, &D_80804DF0_chcollballcontrol, 1, 0.75f, 0.0f, 0x7D, 0xFA, 0);
        switch (actor->marker->unk24_22) {
            case 0x44:
                chcollballcontrol_spawnGoalParticles(actor, 1);
                break;
            case 0x43:
                chcollballcontrol_spawnGoalParticles(actor, 2);
                break;
        }
    }
}

void chcollballcontrol_resetBall(void *arg0)
{
  void *temp_v0;
  temp_v0 = (0, actor_getAdditionalMem(arg0, 0));
  *((s8 *) (((s8 *) temp_v0) + 0x20)) = 0x7F;
  *((f32 *) (((s8 *) temp_v0) + 4)) = 0.0f;
  *((f32 *) (((s8 *) temp_v0) + 0)) = .0f;
  *((f32 *) (((s8 *) arg0) + 0x24)) = 0.0f;
}

void chcollballcontrol_initBall(Actor *arg0) {
    Struct_chcollballcontrol_ballMem *mem = actor_getAdditionalMem(arg0, 0);

    arg0->unk74_17 = FALSE;
    actor_enableCollision(arg0);
    arg0->scale = 1.5f;
    arg0->rotation[0] = rand_fBounded(0.0f, 45.0f);
    arg0->rotation[2] = rand_fBounded(0.0f, 45.0f);
    chcollballcontrol_resetBall(arg0);
    if (arg0->unk64_19) {
        mem->unk14 = 20.0f;
        mem->unk18 = 8.0f;
    }
    arg0->position[1] = -75.0f;
    arg0->alpha = 0;
}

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
void chcollballcontrol_checkArenaBoundary(Actor *);
void chcollballcontrol_shrinkBall(Actor *);
void chcollballcontrol_spawnBallParticles(f32 *);
void chcollballcontrol_checkNearbyActors(Actor *);
void chcollballcontrol_findNearestOwner(Actor *);
void chcollballcontrol_launchBall(Actor *);

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8[3];
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    u8 unk20;
} Struct_chcollballcontrol_1A20;

void chcollballcontrol_updateBall(Actor *this) {
    Struct_chcollballcontrol_1A20 *mem = actor_getAdditionalMem(this, 0);
    Actor *controller = actorList_getFromMarker(this->unk3C);
    f32 kickerPosition[3];
    f32 oldPosition[3];
    f32 velocity[3];
    Actor *kicker;
    Actor *ball;
    f32 cosine;
    f32 sine;

    switch (this->unk70_10) {
        case 5:
            if (this->position[1] < 25.0f) {
                this->position[1] += 5.0f;
            }
            if (this->alpha < 240.0f) {
                this->alpha += 15.0f;
            } else if (this->position[1] >= 25.0f) {
                this->unk70_10 = 1;
                this->alpha = 0xFF;
            }
            break;
        case 1:
            chcollballcontrol_findNearestOwner(this);
            chcollballcontrol_checkNearbyActors(this);
            chcollballcontrol_checkArenaBoundary(this);
            break;
        case 2:
            ml_vec3f_copy(oldPosition, this->position);
            chcollballcontrol_checkNearbyActors(this);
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
                dustEmitter_spawnPuff(oldPosition, 0, D_80804DF4_chcollballcontrol, 1, 0.75f, 0.0f, 0x4B, 0x96, 0);
            }
            timer_reachedZero(&mem->unk0);
            chcollballcontrol_findNearestOwner(this);
            if (_sukickball_isPlayerBallTarget(controller, mem->unk20)) {
                ball = actorList_getFromMarker(_sukickball_getPlayerMarker(controller, mem->unk20));
                if (ball->unk64_20 == TRUE) {
                    chcollballcontrol_launchBall(this);
                    ball->unk58 = 0.0f;
                    ball->unk64_20 = FALSE;
                }
            }
            chcollballcontrol_checkArenaBoundary(this);
            break;
        case 3:
            chcollballcontrol_checkNearbyActors(this);
            ml_translateAngleDist(this->position, this->rotation[1], this->actorDataf[3] * time_getDelta());
            this->actorDataf[3] -= 6.0f;
            if (this->marker->unk24_22 == 0x42 && this->actorDataf[3] < 600.0f) {
                mem->unk14 += mem->unk18;
                mem->unk18 += 0.5f;
            }
            if (this->actorDataf[3] <= 0.0f) {
                chcollballcontrol_setActorState(this, 1);
                chcollballcontrol_handleGoldenBall(this);
            }
            chcollballcontrol_findNearestOwner(this);
            if (rand_f() < 0.15f && this->actorDataf[3] > 120.0f) {
                dustEmitter_spawnPuff(this->position, 0, D_80804DF4_chcollballcontrol, 1, 0.75f, 0.0f, 0x32, 0x64, 0);
            }
            chcollballcontrol_checkArenaBoundary(this);
            break;
        case 4:
            chcollballcontrol_checkNearbyActors(this);
            chcollballcontrol_shrinkBall(this);
            break;
        case 6:
            this->actorDataf[3] -= 15.0f;
            chcollballcontrol_shrinkBall(this);
            break;
    }
    if (this->actorDataf[3] > 30.0f) {
        cosine = ml_cosf(this->rotation[1]);
        sine = ml_sinf();
        this->rotation[0] += 2.0f * (cosine * this->actorDataf[3]) / 30.0f;
        this->rotation[2] -= 2.0f * (sine * this->actorDataf[3]) / 30.0f;
    }
    if (this->marker->unk24_22 == 0x42 && this->unk70_10 != 4 && this->unk70_10 != 6 && this->unk7C_12 && rand_f() < 0.1f) {
        chcollballcontrol_spawnBallParticles(mem->unk8);
    }
    if (this->unk64_19) {
        mem->unk14 += mem->unk18;
    }
    if (mem->unk1C > 0.0f) {
        mem->unk1C -= time_getDelta();
    }
}

void chcollballcontrol_resolveArenaSide(Actor *, s32);

void chcollballcontrol_checkArenaBoundary(Actor *arg0) {
    s32 temp_a1;
    s32 temp_v0;

    temp_v0 = chcollballcontrol_findArenaSide(arg0);
    temp_a1 = temp_v0;
    arg0->position[1] = 30.0f;
    if (temp_v0 != -1) {
        chcollballcontrol_resolveArenaSide(arg0, temp_a1);
    }
}

void chcollballcontrol_shrinkBall(Actor *arg0) {
    arg0->position[1] -= 5.0f;
    arg0->alpha = (u32)arg0->alpha * 0.7f;
    arg0->scale *= 0.95f;
}

void chcollballcontrol_handleGoldenBall(Actor *arg0) {
    Actor *controller = actorList_getFromMarker(arg0->unk3C);

    if (arg0->marker->unk24_22 == 0x42) {
        chcollballcontrol_spawnImpactParticles(arg0->position);
        chcollballcontrol_releaseBallOwner(arg0);
        _subaddieaudioquick_playSound(arg0, arg0->position, D_80804C64_chcollballcontrol);
        _subaddiefade_startFadeOut(arg0);
        chcollballcontrol_setActorState(arg0, 4);
        chcollballcontrol_interruptNearbyPlayers(controller, arg0->position);
    }
}

s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);

void chcollballcontrol_spawnGoalParticles(Actor *this, s32 arg1) {
    void *p;

    p = (void *)func_800BABB8(0, this->position, NULL, 1.0f, D_80804E08_chcollballcontrol);

    func_800BA670(p, (arg1 == 1) ? 0x679 : 0x67A);
    particleEmitter_emitN((s32)p, 0xA);
    _subaddieaudioquick_playSound(this, this->position, D_80804C74_chcollballcontrol);
}

void chcollballcontrol_spawnBallParticles(f32 *arg0) {
    particleEmitter_spawnFromCommands(arg0, NULL, 1.0f, 2, D_80804E4C_chcollballcontrol);
}

void chcollballcontrol_spawnImpactParticles(f32 *arg0) {
    particleEmitter_spawnFromCommands(arg0, NULL, 1.0f, 0xA, D_80804E94_chcollballcontrol);
    particleEmitter_spawnFromCommands(arg0, NULL, 1.0f, 5, D_80804EE4_chcollballcontrol);
}

s32 chcollballcontrol_findArenaSide(Actor *arg0) {
    if (arg0->position[0] < -675.0f) {
        return 2;
    }
    if (arg0->position[0] > 675.0f) {
        return 0;
    }
    if (arg0->position[2] < -675.0f) {
        return 3;
    }
    if (arg0->position[2] > 675.0f) {
        return 1;
    }
    return -1;
}

void chcollballcontrol_scoreGoal(Actor *, s32);

void chcollballcontrol_resolveArenaSide(Actor *this, s32 side) {
    switch (side) {
        case 0:
            if (this->position[2] > -183.0f && this->position[2] < 183.0f) {
                if (this->unk70_10 != 4 && this->position[0] > 720.0f) {
                    chcollballcontrol_scoreGoal(this, 0);
                }
                if (this->position[0] > 801.0f) {
                    this->position[0] = 846.0f;
                    this->actorDataf[3] = 0.0f;
                }
            } else {
                this->position[0] = 720.0f;
                this->actorDataf[3] = 0.0f;
                chcollballcontrol_setActorState(this, 6);
            }
            break;
        case 1:
            if (this->position[0] < 183.0f && this->position[0] > -183.0f) {
                if (this->unk70_10 != 4 && this->position[2] > 720.0f) {
                    chcollballcontrol_scoreGoal(this, 1);
                }
                if (this->position[2] > 801.0f) {
                    this->position[2] = 846.0f;
                    this->actorDataf[3] = 0.0f;
                }
            } else {
                this->position[2] = 720.0f;
                this->actorDataf[3] = 0.0f;
                chcollballcontrol_setActorState(this, 6);
            }
            break;
        case 2:
            if (this->position[2] < 183.0f && this->position[2] > -183.0f) {
                if (this->unk70_10 != 4 && this->position[0] < -720.0f) {
                    chcollballcontrol_scoreGoal(this, 2);
                }
                if (this->position[0] < -801.0f) {
                    this->position[0] = -846.0f;
                    this->actorDataf[3] = 0.0f;
                }
            } else {
                this->position[0] = -720.0f;
                this->actorDataf[3] = 0.0f;
                chcollballcontrol_setActorState(this, 6);
            }
            break;
        case 3:
            if (this->position[0] > -183.0f && this->position[0] < 183.0f) {
                if (this->unk70_10 != 4 && this->position[2] < -720.0f) {
                    chcollballcontrol_scoreGoal(this, 3);
                }
                if (this->position[2] < -801.0f) {
                    this->position[2] = -846.0f;
                    this->actorDataf[3] = 0.0f;
                }
            } else {
                this->position[2] = -720.0f;
                this->actorDataf[3] = 0.0f;
                chcollballcontrol_setActorState(this, 6);
            }
            break;
    }
}

void chcollballcontrol_playCollisionSound(Actor *, Actor *);
void chcollballcontrol_pushPlayerAway(Actor *, s32);
void chcollballcontrol_pushBallAway(Actor *, Actor *);
s32 *cube_getNearbyCubeList(f32 *);

void chcollballcontrol_checkNearbyActors(Actor *arg0) {
    s32 *cube;
    Struct_chcollballcontrol_2764 *prop;
    Struct_chcollballcontrol_2764 *end;
    ActorMarker *marker;

    for (cube = cube_getNearbyCubeList(arg0->position); *cube != 0; cube++) {
        prop = cube_getProps(*cube);
        end = cube_getPropsEnd(*cube);
        for (; prop < end; prop++) {
            if (prop->unk8 & 1) {
                marker = prop->unk0;
                if (marker != arg0->marker) {
                    if (marker->unk24_22 == 0x44 || marker->unk24_22 == 0x42 || marker->unk24_22 == 0x43) {
                        chcollballcontrol_playCollisionSound(arg0, actorList_getFromMarker(marker));
                    }
                    if (marker->unk24_22 == 0) {
                        chcollballcontrol_pushPlayerAway(arg0, marker->unk18_5);
                    }
                    if (marker->unk24_22 == 0x40) {
                        chcollballcontrol_pushBallAway(arg0, actorList_getFromMarker(marker));
                    }
                }
            }
        }
    }
}

void chcollballcontrol_playCollisionSound(Actor *arg0, Actor *arg1) {
    Struct_chcollballcontrol_ballMem *mem = actor_getAdditionalMem(arg0, 0);

    if (_sukickball_separatePlayers(arg0->position, arg1->position, 60.0f) && mem->unk1C <= 0.0f) {
        _subaddieaudioquick_playSound(arg0, arg0->position, D_80804C84_chcollballcontrol);
        mem->unk1C = 0.75f;
    }
}

void chcollballcontrol_pushPlayerAway(Actor *arg0, s32 arg1) {
    Actor *controller = actorList_getFromMarker(arg0->unk3C);
    f32 position[3];

    if (arg0->unk70_10 != 2 && _sukickball_isPlayerReady(controller, arg1)) {
        character_getCoords(arg1, position);
        _sukickball_separatePlayers(position, arg0->position, 60.0f * 1.05f);
    }
}

void chcollballcontrol_pushBallAway(Actor *arg0, Actor *arg1) {
    Actor *controller = actorList_getFromMarker(arg0->unk3C);

    if (arg0->unk70_10 != 2 && _sukickball_isPlayerReady(controller, chcollballcontrol_getPlayerIndex(arg1))) {
        _sukickball_separatePlayers(arg1->position, arg0->position, 60.0f * 1.05f);
    }
}

void chcollballcontrol_releaseBallOwner(Actor *arg0) {
    Struct_chcollballcontrol_ballMem *mem = actor_getAdditionalMem(arg0, 0);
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

void chcollballcontrol_releaseBallOwner(Actor *arg0);
void _sukickball_updatePlayerScore(Actor *, s32, s32);
void _subaddiefade_startFadeOut(Actor *);

void chcollballcontrol_scoreGoal(Actor *arg0, s32 arg1) {
    Actor *sp24;

    sp24 = actorList_getFromMarker(arg0->unk3C);
    chcollballcontrol_releaseBallOwner(arg0);
    switch (arg0->marker->unk24_22) {
    case 0x44:
        if (arg0->unk64_19) {
            _sukickball_updatePlayerScore(sp24, D_80804F2C_chcollballcontrol[arg1], 5);
        } else {
            _sukickball_updatePlayerScore(sp24, D_80804F2C_chcollballcontrol[arg1], 1);
        }
        break;
    case 0x42:
        _sukickball_updatePlayerScore(sp24, D_80804F2C_chcollballcontrol[arg1], 3);
        break;
    case 0x43:
        if (arg0->unk64_19) {
            _sukickball_updatePlayerScore(sp24, D_80804F2C_chcollballcontrol[arg1], 4);
        } else {
            _sukickball_updatePlayerScore(sp24, D_80804F2C_chcollballcontrol[arg1], 2);
        }
        break;
    }
    arg0->unk70_10 = 4;
    _subaddiefade_startFadeOut(arg0);
}

void chcollballcontrol_handleBallEvent(ActorMarker *arg0, s32 arg1, u32 arg2, s32 arg3) {
    Actor *actor = actorList_getFromMarker(arg0);
    Struct_chcollballcontrol_ballMem *mem = actor_getAdditionalMem(actor, 0);

    switch (arg1) {
        case 3:
            chcollballcontrol_setActorState(actor, 1);
            break;
        case 1:
            mem->unk4 = time_getDelta() * arg2;
            chcollballcontrol_launchBall(actor);
            break;
    }
}

typedef struct {
    f32 unk0;
    u8 pad4[0x1C];
    u8 unk20;
} Struct_chcollballcontrol_2CE0;

s32 _sukickball_isPlayerBallTarget(Actor *, s32);
void _sukickball_setPlayerReady(Actor *, s32, s32);
void _sukickball_clearPlayerReady(Actor *, s32);
s32 _sukickball_isPlayerReady(Actor *, s32);
void _chcollballcontrol_handleBallEvent();
s32 character_isStable(s32);
s32 character_getTransform(s32);
int position_isWithinRangeOf(f32 *, f32, f32 *);
f32 ml_vec3f_distance_sq(f32 *, f32 *);
void character_setAttachmentCallback(s32, ActorMarker *, void (*)());
void func_800F4F98(s32, ActorMarker *);

void chcollballcontrol_findNearestOwner(Actor *this) {
    Struct_chcollballcontrol_2CE0 *mem = actor_getAdditionalMem(this, 0);
    Struct_chcollballcontrol_80804F3C dist = D_80804F3C_chcollballcontrol;
    Actor *controller = actorList_getFromMarker(this->unk3C);
    Struct_chcollballcontrol_BF0 *controllerMem = actor_getAdditionalMem(controller, 0);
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
                Struct_chcollballcontrol_80804F4C position = D_80804F4C_chcollballcontrol;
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
            character_setAttachmentCallback(mem->unk20, this->marker, _chcollballcontrol_handleBallEvent);
        } else {
            ((Actor *)actorList_getFromMarker(_sukickball_getPlayerMarker(controller, mem->unk20)))->unk64_20 = FALSE;
        }
        switch (this->marker->unk24_22) {
            case 0x44:
                _sukickball_setPlayerReady(controller, mem->unk20, 1);
                break;
            case 0x42:
                _sukickball_setPlayerReady(controller, mem->unk20, 3);
                break;
            case 0x43:
                _sukickball_setPlayerReady(controller, mem->unk20, 2);
                break;
        }
        chcollballcontrol_setActorState(this, 2);
        this->actorDataf[3] = 0.0f;
    }
}

typedef struct {
    f32 unk0;
    f32 unk4;
    u8 pad8[0x18];
    u8 unk20;
} Struct_chcollballcontrol_30D0;

void _sukickball_clearPlayerReady(Actor *, s32);
void func_800F4F98(s32, ActorMarker *);
f32 character_getYaw(u32);
f32 ml_map_f(f32 value, f32 in_min, f32 in_max, f32 out_min, f32 out_max);

void chcollballcontrol_launchBall(Actor *this) {
    Struct_chcollballcontrol_30D0 *mem;
    Actor *ball;
    Actor *kicker;

    mem = (Struct_chcollballcontrol_30D0 *)actor_getAdditionalMem(this, 0);
    ball = actorList_getFromMarker(this->unk3C);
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
    _subaddieaudioquick_playSound(this, this->position, D_80804C98_chcollballcontrol);
}

void chcollballcontrol_resetActorState(s32 arg0)
{
    chcollballcontrol_setActorState(arg0,0);
}

ActorData* chcollballcontrol_actor1A1_getActorData()
{
    return &D_80804F58_chcollballcontrol;
}
ActorData* chcollballcontrol_actor1A3_getActorData()
{
    return &D_80804FA0_chcollballcontrol;
}
ActorData* chcollballcontrol_actor1A2_getActorData()
{
    return &D_80804FE8_chcollballcontrol;
}
typedef struct {
    u8 pad0[0x64];
    u32 pad64_30 : 2;
    u32 unk64_29 : 1;
    u32 pad64_0 : 29;
    u8 pad68[0xA];
    u16 unk72_10 : 6;
    u16 unk72_0 : 10;
} Struct_chcollballcontrol_B4C;

void chcollballcontrol_setState(Actor *this, s32 arg1) {
    Struct_chcollballcontrol_B4C *a = (Struct_chcollballcontrol_B4C *)this;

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

f32 rand_fBounded(f32, f32);
f32 func_80102D78(Actor *, f32 *);
void ml_getHorizontalOffsetByYaw(f32[3], f32, f32);
void ml_vec3f_sum(f32[3], f32[3], f32[3]);
void chcollballcontrol_setState(Actor *, s32);

void chcollballcontrol_chooseRoamTarget(Actor *arg0, f32 *arg1) {
    Struct_chcollballcontrol_32CC offset = D_80805098_chcollballcontrol;
    f32 yaw;

    if (arg1 == NULL) {
        yaw = arg0->rotation[1] + rand_fBounded(110.0f, 250.0f);
    } else {
        yaw = func_80102D78(arg0, arg1) + rand_fBounded(110.0f, 250.0f);
    }
    ml_getHorizontalOffsetByYaw(offset.f, yaw, 500.0f);
    ml_vec3f_sum(&arg0->actorDataf[0], arg0->position, offset.f);
    arg0->actorDataf[3] = func_8080009C_chcollballcontrol(arg0);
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
    chcollballcontrol_setState(arg0, 7);
}

s32 chcollballcontrol_actor19F_eventHandler(Actor *arg0, s32 arg1, s32 arg2) {
    Struct_chcollballcontrol_kickerMem *mem = actor_getAdditionalMem(arg0, 0);

    switch (arg1) {
        case 1:
            inputHistory_setController(mem->inputHistory, ((Struct_chcollballcontrol_kicker *)arg0)->unk64_27);
            break;
        default:
            return FALSE;
    }
    return TRUE;
}

s32 inputHistory_update(s32);
int inputHistory_justReleased(s32, s32);
int inputHistory_justPressed(s32, s32);
s32 inputHistory_getStateLengthChangesAgo(s32, s32, s32);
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
void chcollballcontrol_updateKicker(Actor *);
void chcollballcontrol_turnTowardTarget(Actor *);
void chcollballcontrol_avoidNearbyActors(Actor *);
Actor *chcollballcontrol_findBallTarget(Actor *);
void chcollballcontrol_moveTowardTarget(Actor *);

typedef struct {
    s32 inputHistory;
    f32 unk4;
    f32 unk8[3];
} Struct_chcollballcontrol_3484;

void chcollballcontrol_actor19F_update(Actor *this) {
    Struct_chcollballcontrol_3484 *mem = actor_getAdditionalMem(this, 0);
    Actor *controller;
    f32 delta;
    Struct_chcollballcontrol_32CC offset;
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
                this->actorDataf[3] = ml_map_f(this->actorDataf[3], 0.0f, 1.0f, 0.0f, func_80800070_chcollballcontrol(this));
            } else {
                this->actorDataf[3] = ml_map_f(this->actorDataf[3], 0.0f, 1.0f, 0, func_80800040_chcollballcontrol(this));
            }
            if (_sukickball_isPlayerReady(controller, this->unk6C_0) && inputHistory_justReleased(mem->inputHistory, 1)) {
                this->unk58 = ml_map_f(inputHistory_getStateLengthChangesAgo(mem->inputHistory, 1, 1) * time_getDelta(), 0.0f, 1.0f, 450.0f, 900.0f);
                this->unk64_20 = TRUE;
            }
            chcollballcontrol_moveTowardTarget(this);
            _sukickball_updateKickAnimation(this, func_8080009C_chcollballcontrol(this), func_80800040_chcollballcontrol(this));
            if (inputHistory_justPressed(mem->inputHistory, 9)) {
                chcollballcontrol_setState(this, 8);
            }
            break;
        case 8:
            if (this->unk50 == 0) {
                if (actor_isAnimAt(this, 0.3077f)) {
                    anctrl_setPlaybackType(actor_getAnimCtrl(this), 3);
                    this->unk50 = 1.0f;
                    this->actorDataf[3] = 1050.0f;
                    dustEmitter_spawnPuff(this->position, 0, &D_808050B0_chcollballcontrol, 1, 0.75f, 0.0f, 0x7D, 0xFA, 0);
                }
            } else if (this->unk50 != 0) {
                this->unk50 += delta;
                if (this->unk50 > 2.5f || this->actorDataf[3] < 150.0f) {
                    chcollballcontrol_setState(this, 2);
                    this->actorDataf[3] = func_8080009C_chcollballcontrol(this);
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
            chcollballcontrol_avoidNearbyActors(this);
            break;
        case 12:
            if (this->actorDataf[3] < 150.0f) {
                chcollballcontrol_setState(this, 2);
                this->actorDataf[3] = func_8080009C_chcollballcontrol(this);
            } else {
                this->actorDataf[3] *= 0.9f;
            }
            this->actorDataf[5] = 0.0f;
            ml_vec3f_getVecFromYaw(&this->actorDataf[4], this->unk54, this->actorDataf[3] * delta);
            ml_vec3f_add(this->position, &this->actorDataf[4]);
            break;
        case 2:
            if (this->unk64_29) {
                chcollballcontrol_setState(this, 0xA);
                this->unk58 = 0.0f;
            }
            if (!chcollballcontrol_findBallTarget(this)) {
                chcollballcontrol_setState(this, 1);
            }
            if (_sukickball_isPlayerReady(controller, this->unk6C_0)) {
                if (rand_f() < 0.95f) {
                    chcollballcontrol_setState(this, 5);
                } else {
                    this->actorDataf[7] = rand_fBounded(0.0f, 2.5f);
                    chcollballcontrol_setState(this, 4);
                }
            }
            chcollballcontrol_moveTowardTarget(this);
            _sukickball_updateKickAnimation(this, func_8080009C_chcollballcontrol(this), func_80800040_chcollballcontrol(this));
            break;
        case 1:
            _sukickball_setPlayerStartPosition(this->unk6C_0, this->actorDataf);
            chcollballcontrol_moveTowardTarget(this);
            _sukickball_updateKickAnimation(this, func_8080009C_chcollballcontrol(this), func_80800040_chcollballcontrol(this));
            if (chcollballcontrol_findBallTarget(this)) {
                chcollballcontrol_setState(this, 2);
            }
            if (position_isWithinRangeOf(this->position, 50.0f, this->actorDataf)) {
                chcollballcontrol_setState(this, 3);
            }
            break;
        case 3:
            if (chcollballcontrol_findBallTarget(this)) {
                chcollballcontrol_setState(this, 2);
            }
            _sukickball_updatePlayerYaw(this);
            _sukickball_updateKickAnimation(this, func_8080009C_chcollballcontrol(this), func_80800040_chcollballcontrol(this));
            break;
        case 4:
            offset = D_808050A4_chcollballcontrol;
            if (this->actorDataf[7] > 0.0f) {
                this->actorDataf[7] -= delta;
            } else {
                chcollballcontrol_setState(this, 5);
            }
            if (!_sukickball_isPlayerReady(controller, this->unk6C_0)) {
                chcollballcontrol_setState(this, 1);
            }
            _sukickball_setPlayerStartPosition(this->unk6C_0, this->actorDataf);
            ml_getHorizontalOffsetByYaw(offset.f, _sukickball_getPlayerYaw(this->unk6C_0), 250.0f);
            ml_vec3f_add(this->actorDataf, offset.f);
            if (ml_vec3f_within_horizontal_distance(this->position, 100.0f, this->actorDataf) || _sukickball_isPlayerReady(controller, this->unk6C_0) == 3) {
                chcollballcontrol_setState(this, 5);
            }
            chcollballcontrol_moveTowardTarget(this);
            _sukickball_updateKickAnimation(this, func_8080009C_chcollballcontrol(this), func_80800040_chcollballcontrol(this));
            break;
        case 5:
            chcollballcontrol_updateKicker(this);
            chcollballcontrol_turnTowardTarget(this);
            chcollballcontrol_setState(this, 6);
            break;
        case 6:
            if (_sukickball_isPlayerReady(controller, this->unk6C_0)) {
                chcollballcontrol_turnTowardTarget(this);
            } else {
                chcollballcontrol_setState(this, 2);
            }
            break;
        case 7:
            if (this->actorDataf[7] > 0.0f) {
                this->actorDataf[7] -= delta;
            } else {
                chcollballcontrol_setState(this, 2);
            }
            chcollballcontrol_moveTowardTarget(this);
            _sukickball_updateKickAnimation(this, func_8080009C_chcollballcontrol(this), func_80800040_chcollballcontrol(this));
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
                chcollballcontrol_setState(this, 2);
                this->actorDataf[7] = 0.0f;
            }
            break;
    }
    if (_sukickball_updateBallPosition(this, mem->unk8)) {
        if (this->unk70_10 == 8) {
            chcollballcontrol_setState(this, 2);
        } else if (!this->unk64_29) {
            chcollballcontrol_chooseRoamTarget(this, NULL);
        }
    } else {
        ml_vec3f_copy(mem->unk8, this->position);
    }
}

int rand_percentChance(f32);
s32 rand_iBounded(s32, s32);

s32 chcollballcontrol_chooseRandomPlayer(s32 arg0, s32 arg1) {
    s32 var_v1 = arg0;

    switch (arg1) {
        case 0:
            if (rand_percentChance(0.19999695f)) {
                return 0;
            }
            break;
        case 1:
            if (rand_percentChance(0.22499084f)) {
                return 0;
            }
            break;
        case 2:
            if (rand_percentChance(0.32998657f)) {
                return 0;
            }
            break;
    }
    while (var_v1 == arg0) {
        var_v1 = rand_iBounded(1, 4);
    }
    return var_v1;
}

void chcollballcontrol_updateKicker(Actor *arg0) {
    Struct_chcollballcontrol_kickerMem *mem = actor_getAdditionalMem(arg0, 0);
    Actor *controller = actorList_getFromMarker(arg0->unk3C);

    switch (_sukickball_isPlayerReady(controller, arg0->unk6C_0)) {
        case 2:
            _sukickball_setArenaEdgePosition(arg0->unk6C_0, arg0->actorDataf);
            break;
        case 3:
            chcollballcontrol_getOwnerPosition(arg0, chcollballcontrol_chooseRandomPlayer(arg0->unk6C_0, mem->unk14));
            break;
        case 1:
            _sukickball_setArenaEdgePosition(chcollballcontrol_chooseRandomPlayer(arg0->unk6C_0, mem->unk14), arg0->actorDataf);
            break;
        case 0:
            break;
    }
}

void chcollballcontrol_getOwnerPosition(Actor *this, s32 player) {
    Actor *controller = actorList_getFromMarker(this->unk3C);
    Actor *ball;

    if (_sukickball_isPlayerBallOwner(controller, player)) {
        character_getCoords(player, this->actorDataf);
    } else {
        ball = actorList_getFromMarker(_sukickball_getPlayerMarker(controller, player));
        ml_vec3f_copy(this->actorDataf, ball->position);
    }
}

s32 actor_isNearIdealYaw(Actor*, f32);
void actor_turnToIdealYaw(Actor*, f32);

void chcollballcontrol_turnTowardTarget(Actor *this) {
    Actor *controller = actorList_getFromMarker(this->unk3C);

    if (_sukickball_isPlayerReady(controller, this->unk6C_0) == 0x2) {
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
    chcollballcontrol_setState(this, 2);
}

void ml_vec3f_add(f32[3], f32[3]);

s32 _sukickball_isPlayerBallTarget(Actor *, s32);
int position_isWithinRangeOf(f32 *, f32, f32 *);
f32 ml_vec3f_magnitude(f32 *);
void character_get_velocity_vec3f(s32, f32 *);
void ml_vec3f_getVecFromYaw(f32 *, f32, f32);
f32 time_getDelta(void);
f32 rand_f(void);
f32 func_80102D78(Actor *, f32 *);
f32 ml_getYawBetween(f32 *, f32 *);
s32 character_getActionForTarget(s32, ActorMarker *);
s32 character_interruptWithPosition(u32, s32, f32 *);
void character_warpToPosition(s32, f32 *);

void chcollballcontrol_avoidNearbyActors(Actor *this) {
    Actor *ball = NULL;
    Actor *controller = actorList_getFromMarker(this->unk3C);
    s32 i;
    Struct_chcollballcontrol_BF0 *controllerMem = actor_getAdditionalMem(controller, 0);
    f32 position[3];
    f32 speed;
    f32 mySpeed;
    f32 velocity[3];

    for (i = 0; i < controllerMem->unk3A; i++) {
        if (i != this->unk6C_0) {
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
                if (speed <= mySpeed) {
                    if (_sukickball_isPlayerBallOwner(controller, i)) {
                        _sukickball_separatePlayers(this->position, position, 60.0f);
                        character_warpToPosition(i, position);
                        if (this->unk70_10 == 8) {
                            Struct_chcollballcontrol_32CC push = D_808050B4_chcollballcontrol;
                            f32 coords[3];
                            f32 yaw;

                            character_getCoords(i, coords);
                            yaw = func_80102D78(this, coords);
                            ml_vec3f_getVecFromYaw(push.f, yaw, 150.0f);
                            ml_vec3f_add(push.f, coords);
                            character_interruptWithPosition(i, 3, this->position);
                        }
                    } else {
                        _sukickball_separatePlayers(this->position, ball->position, 60.0f);
                        if (this->unk70_10 == 8) {
                            ball->unk58 = 1.5f;
                            ball->unk64_20 = TRUE;
                            chcollballcontrol_setState(ball, 0xC);
                            ball->actorDataf[3] = this->actorDataf[3] * 0.75f;
                            ball->unk54 = func_80102D78(this, ball->position);
                            this->actorDataf[3] *= 0.5f;
                        }
                    }
                } else {
                    _sukickball_separatePlayers(position, this->position, 60.0f);
                    if (rand_f() < 0.5f && _sukickball_isPlayerReady(controller, this->unk6C_0) == 0) {
                        chcollballcontrol_chooseRoamTarget(this, position);
                    }
                    if (_sukickball_isPlayerBallOwner(controller, i) && character_getActionForTarget(i, this->marker) == 2) {
                        f32 kicker[3];

                        character_getCoords(i, kicker);
                        this->unk54 = ml_getYawBetween(kicker, this->position);
                        chcollballcontrol_setState(this, 0xC);
                        this->actorDataf[3] = speed * 0.75f / time_getDelta();
                    }
                    this->unk58 = 1.5f;
                    this->unk64_20 = TRUE;
                }
            }
        }
    }
}

typedef struct {
    s32 unk0;
    u8 pad4[0x10];
    u8 unk14;
} Struct_chcollballcontrol_4420;

typedef struct {
    u8 pad0[0x64];
    u32 unk64_31 : 1;
    u32 unk64_30 : 1;
    u32 unk64_29 : 1;
    u32 unk64_27 : 2;
    u32 unk64_0 : 27;
} Struct_chcollballcontrol_4420_arg0;

u8 _sukickball_getArenaIndex(void);
s32 _gcstatusDll_getPlayerCount(void);
s32 actor_enableCollision(Actor *);
s32 inputHistory_new(s32 arg0);
void inputHistory_setController(s32 arg0, s32 arg1);
void inputHistory_setMode(s32 arg0, s32 arg1);

void chcollballcontrol_actor19F_init(Actor *arg0) {
    Struct_chcollballcontrol_4420 *temp_s1;

    temp_s1 = actor_getAdditionalMem(arg0, 0);
    arg0->unk64_31 = 1;
    arg0->scale = 0.5f;
    actor_enableCollision(arg0);
    temp_s1->unk14 = _sukickball_getArenaIndex();
    if (temp_s1->unk14 == 4) {
        if (arg0->unk6C_0 < _gcstatusDll_getPlayerCount()) {
            arg0->unk64_29 = 1;
            ((Struct_chcollballcontrol_4420_arg0 *)arg0)->unk64_27 = arg0->unk6C_0;
        }
    }
    temp_s1->unk0 = inputHistory_new(2);
    inputHistory_setController(temp_s1->unk0, arg0->unk6C_0);
    inputHistory_setMode(temp_s1->unk0, 2);
}

s32 inputHistory_free(s32);                           /* extern */

void chcollballcontrol_actor19F_free(Actor *arg0) {
    inputHistory_free(*(s32 *)actor_getAdditionalMem(arg0, 0));
}

void ml_vec3f_add(f32[3], f32[3]);
Actor *_subaddiefind_findNearestActor(f32 *, s32, s32, f32 *);
f32 func_80102D78(Actor *, f32 *);
s32 actor_isNearIdealYaw(Actor *, f32);
f32 ml_normalizeAngle_f(f32);
void ml_getHorizontalOffsetByYaw(f32[3], f32, f32);
int ml_vec3f_within_horizontal_distance(f32 *, f32, f32 *);
f32 rand_f(void);

Actor *chcollballcontrol_findBallTarget(Actor *this) {
    Actor *target;
    f32 distance;
    Actor *other;
    f32 yaw;
    f32 speed;

    target = _subaddiefind_findNearestActor(this->position, 0x1A1, -1, &distance);
    if (target == NULL) {
        target = _subaddiefind_findNearestActor(this->position, 0x1A2, -1, &distance);
        if (target == NULL) {
            target = _subaddiefind_findNearestActor(this->position, 0x1A3, -1, &distance);
            if (target == NULL) {
                return NULL;
            }
        }
    } else if ((target->unk70_10 == 2 && !ml_vec3f_within_horizontal_distance(this->position, 100.0f, target->position))
        || target->unk70_10 == 6 || target->unk70_10 == 4 || target->unk70_10 == 3) {
        switch (target->unk70_10) {
            case 2:
                other = _subaddiefind_findNearestActor(this->position, 0x1A1, 2, &distance);
                break;
            case 3:
                other = _subaddiefind_findNearestActor(this->position, 0x1A1, 3, &distance);
                break;
            case 6:
                other = _subaddiefind_findNearestActor(this->position, 0x1A1, 6, &distance);
                break;
            case 4:
                other = _subaddiefind_findNearestActor(this->position, 0x1A1, 4, &distance);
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
                chcollballcontrol_setState(this, 8);
            }
        }
        ml_getHorizontalOffsetByYaw(this->actorDataf, yaw, speed);
        ml_vec3f_add(this->actorDataf, target->position);
    } else {
        ml_vec3f_copy(this->actorDataf, target->position);
    }
    return target;
}

void ml_vec3f_add(f32[3], f32[3]);

f32 func_80102D78(Actor *, f32 *);
s32 actor_isNearIdealYaw(Actor *, f32);
void actor_turnToIdealYaw(Actor *, f32);
f32 ml_normalizeAngle_f(f32);
f32 time_getDelta(void);
void ml_getHorizontalOffsetByYaw(f32[3], f32, f32);
void chcollballcontrol_decreaseSpeed();
void chcollballcontrol_increaseSpeed();

void chcollballcontrol_moveTowardTarget(Actor *this) {
    Struct_chcollballcontrol_32CC unused = D_808050C0_chcollballcontrol;
    Actor *controller = actorList_getFromMarker(this->unk3C);

    if (this->unk70_10 != 0xA) {
        this->unk54 = func_80102D78(this, this->actorDataf);
        if (!actor_isNearIdealYaw(this, 240.0f)) {
            chcollballcontrol_decreaseSpeed(this);
        } else {
            chcollballcontrol_increaseSpeed(this);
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
    if (_sukickball_isPlayerReady(controller, this->unk6C_0) && func_80800070_chcollballcontrol(this) < this->actorDataf[3]) {
        this->actorDataf[3] = func_80800070_chcollballcontrol(this);
    }
    ml_getHorizontalOffsetByYaw(&this->actorDataf[4], this->rotation[1], this->actorDataf[3] * time_getDelta());
    ml_vec3f_add(this->position, &this->actorDataf[4]);
    chcollballcontrol_avoidNearbyActors(this);
    this->rotation[1] = ml_normalizeAngle_f(this->rotation[1]);
}

void chcollballcontrol_increaseSpeed(Actor *arg0) {
    if (arg0->actorDataf[3] < func_80800040_chcollballcontrol(arg0)) {
        arg0->actorDataf[3] += func_808000C8_chcollballcontrol(arg0);
    } else {
        arg0->actorDataf[3] = func_80800040_chcollballcontrol(arg0);
    }
}

void chcollballcontrol_decreaseSpeed(u8 *this) {
    if (func_8080009C_chcollballcontrol(this) < *(f32 *)(this + 0x24)) {
        *(f32 *)(this + 0x24) -= func_808000F4_chcollballcontrol(this);
    }
}

ActorData* chcollballcontrol_actor19F_getActorData()
{
    return &D_808050CC_chcollballcontrol;
}
