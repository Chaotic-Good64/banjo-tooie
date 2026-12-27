#include "common.h"
#include "gameflags.h"
#include "jiggies.h"
#include "ca/pod.h"
#include "ch/doormake.h"
#include "core1/1E2B200.h"
#include "core2/1E6B900.h"
#include "core2/1E8DFA0.h"
#include "core2/1E93440.h"
#include "core2/1E99980.h"
#include "core2/1E9A960.h"
#include "core2/1EA1DA0.h"
#include "core2/1EA5180.h"
#include "core2/1EA78C0.h"
#include "core2/1EA9160.h"
#include "core2/1EAB8B0.h"
#include "core2/1EABAC0.h"
#include "core2/1EAD060.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1EB45C0.h"
#include "core2/1EB5980.h"
#include "core2/1EC8070.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED4E30.h"
#include "core2/1ED68A0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDCA30.h"
#include "core2/1EDFED0.h"
#include "core2/1EE1510.h"
#include "gc/dialogcamera.h"
#include "gc/frontend.h"
#include "gc/statusDll.h"
#include "su/baddiedialog.h"
#include "su/deflect.h"

typedef struct {
    f32 unk0;
    u16 unk4;
    u16 unk6;
} Struct_chtrashcangame_2FF0;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s32 unk8;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    u8 unk18;
} Struct_chtrashcangame_3090;

typedef struct {
    f32 unk0[4];
} Struct_chtrashcangame_30BC;

typedef struct {
    f32 unk0[7];
} Struct_chtrashcangame_312C;

typedef struct {
    s32 unk0[4];
} Struct_chtrashcangame_3164;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chtrashcangame_20D8_arg2;

typedef struct {
    f32 unk0[3];
    s16 unkC;
    s32 unk10;
} Struct_chtrashcangame_1D54;

void _chscorepoints_queueSpawn(s32, s32, f32[3], s32);
s32 _subaddiefind_findActorByPropId(s32, s32);
s32 _subaddiefind_findActorsNearPosition(s32, s32*, s32, f32*, f32, void*);
void _subaddiemulti_setPlayerControlState(s32);
void _subaddiemulti_resetPlayerControlState();
void _subaddiemulti_warpPlayersToProps(s32);
void _subaddiemulti_restorePlayerPositions(s32);
s32 _subaddiemulti_getPlayerIndex(s32);
void _subaddiemulti_pushPlayersToRadius(Struct_chtrashcangame_1D54*, s32);
void jiggyscore_setPlayerScore(s32, s32);
f32 collision_getFloorHeight(f32*, f32, f32, s32);
s32 func_800D211C(s32);
s32 hud_triggerItemAnimation(s32);
s32 player_getDistanceFromActor(Actor*);
void player_easeActorYawToward(Actor*);
void chtrashcangame_updateState(Actor *actor, s32 arg1);
void chtrashcangame_startDialogCamera(Actor *actor, s32 arg1, s32 arg2);
void chtrashcangame_finishGame(Actor *actor);
void chtrashcangame_updateAnimationSounds(Actor *actor);
void chtrashcangame_spawnEffects(Actor *actor);
void chtrashcangame_stopCamera(Actor *actor);
void chtrashcangame_showDialog(Actor *actor, s32 arg1, s32 arg2);
void chtrashcangame_switchCamera(Actor *actor, ActorMarker *arg1, s32 arg2, s32 arg3);
void chtrashcangame_setMultiplayerState(Actor *actor, s32 arg1);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chtrashcangame_Anim;

void chtrashcangame_actor475_update(Actor *actor);
s32 chtrashcangame_actor475_eventHandler(Actor *actor, s32 arg1, s32 arg2);
void chtrashcangame_actor51C_update(Actor *actor);
void chtrashcangame_actor51C_init(s32 arg0);
s32 chtrashcangame_actor51C_eventHandler(Actor *actor, s32 arg1, Struct_chtrashcangame_20D8_arg2 arg2);
void chtrashcangame_actor476_update(Actor *actor);
void chtrashcangame_actor476_init(Actor *actor);
s32 chtrashcangame_actor476_eventHandler(Actor *actor, s32 arg1, s32 arg2);
void chtrashcangame_actor50E_update(Actor *actor);
void _chdoor_update(Actor *);
void chtrashcangame_actor533_init(Actor *actor);
s32 _chdoor_eventHandler(Actor *, ActorEventId, s32);
void chtrashcangame_updateDialog(Actor *actor, s32 arg1, s32 arg2);
s32 chtrashcangame_getScoreTarget(Actor *actor, s32 arg1, s32 arg2);
void chtrashcangame_spawnGameActor(Actor *actor, s32 arg1);

Struct_chtrashcangame_2FF0 D_80802FF0_chtrashcangame[20] = {
    { 0.0f, 0, 0 },
    { 7.21f, 873, 1 },
    { 7.21f, 873, 1 },
    { 7.21f, 873, 1 },
    { 7.21f, 873, 1 },
    { 7.21f, 873, 1 },
    { 7.21f, 873, 1 },
    { 7.21f, 873, 1 },
    { 7.21f, 873, 1 },
    { 6.67f, 874, 1 },
    { 6.67f, 874, 1 },
    { 4.95f, 875, 1 },
    { 4.95f, 875, 1 },
    { 4.95f, 875, 1 },
    { 4.95f, 875, 1 },
    { 4.95f, 875, 1 },
    { 4.95f, 873, 1 },
    { 4.95f, 873, 1 },
    { 4.95f, 875, 1 },
    { 4.95f, 875, 1 },
};

Struct_chtrashcangame_3090 D_80803090_chtrashcangame = { 910, 350, 0x13EE, 0x13EF, 0x400, 0x1208, 0, 106, 0, 78, 0x263C, 3 };
f32 D_808030AC_chtrashcangame[4] = { 300.0f, 100.0f, 100.0f, 200.0f };
Struct_chtrashcangame_30BC D_808030BC_chtrashcangame = { { 0.191f, 0.765f, 0.845f, -1.0f } };
Struct_chtrashcangame_30BC D_808030CC_chtrashcangame = { { 0.22f, 0.801f, 0.886f, -1.0f } };
Struct_chtrashcangame_30BC D_808030DC_chtrashcangame = { { 0.125f, 0.757f, 0.841f, -1.0f } };
Struct_chtrashcangame_30BC D_808030EC_chtrashcangame = { { 0.191f, 0.765f, 0.845f, -1.0f } };
Struct_chtrashcangame_30BC D_808030FC_chtrashcangame = { { 0.22f, 0.801f, 0.886f, -1.0f } };
Struct_chtrashcangame_30BC D_8080310C_chtrashcangame = { { 0.125f, 0.757f, 0.841f, -1.0f } };
Struct_chtrashcangame_30BC D_8080311C_chtrashcangame = { { 0.145f, 0.229f, 0.321f, -1.0f } };
Struct_chtrashcangame_312C D_8080312C_chtrashcangame = { { 0.182f, 0.265f, 0.359f, 0.405f, 0.628f, 0.713f, -1.0f } };
Struct_chtrashcangame_312C D_80803148_chtrashcangame = { { 0.131f, 0.216f, 0.307f, 0.39f, 0.681f, 0.767f, -1.0f } };
Struct_chtrashcangame_3164 D_80803164_chtrashcangame = { { -0x699bb97e, -0x6969b97e, 0x64964682, 0x64644682 } };

s32 D_80803174_chtrashcangame[16] = {
    0x0110001D, 0x09DC0018, 0x00000002, 0x0C000F00, 0x001B0064, 0x00C80016, 0x0600002C, 0x00000032,
    0x00000000, 0x00640000, 0x00220033, 0x00330400, 0x05000015, 0x00660080, 0x002B0300, 0x04000000,
};

ActorData D_808031B4_chtrashcangame = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x475,
    /*0x4*/ 0x808,
    /*0x6*/ 3,
    /*0x8*/ D_80802FF0_chtrashcangame,
    /*0xC*/ chtrashcangame_actor475_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 1.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x109,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2402,
    /*0x40*/ chtrashcangame_actor475_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_808031FC_chtrashcangame = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x51C,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chtrashcangame_actor51C_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x1,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chtrashcangame_actor51C_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2602,
    /*0x40*/ chtrashcangame_actor51C_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

Struct_chtrashcangame_Anim D_80803244_chtrashcangame[5] = {
    { 0.0f, 0, 0 },
    { 0.5f, 0x361, 74 },
    { 1.0f, 0x361, 9 },
    { 3.0f, 0x362, 74 },
    { 0.5f, 0x361, 146 },
};

s32 D_8080326C_chtrashcangame[21] = {
    0x001D09C8, 0x00190000, 0x0003001B, 0xFE70FED4, 0x002D00C8, 0x0190000E, 0x00000032, 0x00161400,
    0x00270000, 0x00960000, 0x01C20023, 0x00260015, 0x000C00D9, 0x002B0100, 0x02000031, 0xFFF60000,
    0x002F0100, 0x01000000, 0x0033004C, 0x00000066, 0x00000000,
};

s32 D_808032C0_chtrashcangame[16] = {
    0x0110001D, 0x09DA001B, 0xFCE0FDA8, 0x000E0000, 0x003C0023, 0x00190015, 0x000C00E6, 0x001E0032,
    0x00320016, 0x1000002B, 0x00800100, 0x002F0019, 0x00330000, 0x00000000, 0x00000082, 0x00000000,
};

f32 D_80803300_chtrashcangame[9] = {
    0.025f, 0.05f, 0.075f, 0.1f, 0.15f, 0.2f, 0.25f, 0.3f,
    -1.0f,
};

s32 D_80803324_chtrashcangame[16] = {
    0x001D0920, 0x001BFC7C, 0xFDA8002D, 0x01F402BC, 0x000E0000, 0x00140027, 0x00000000, 0x01F401F4,
    0x00161402, 0x00230059, 0x002B0180, 0x02000004, 0x00660007, 0x00030031, 0xFFEC0014, 0x00000000,
};

s32 D_80803364_chtrashcangame[12] = {
    0x0610001D, 0x09DA001B, 0xFC18FC7C, 0x002D01F4, 0x0258000E, 0x00000014, 0x00161000, 0x00230019,
    0x002B0180, 0x02000031, 0xFFCE0032, 0x00000000,
};

s32 D_80803394_chtrashcangame = -0x4b9b9b01;
s32 D_80803398_chtrashcangame = 0x64B464FF;
s32 D_8080339C_chtrashcangame = 0x6464B4FF;

ActorData D_808033A0_chtrashcangame = {
    /*0x0*/ 0x122,
    /*0x2*/ 0x476,
    /*0x4*/ 0x806,
    /*0x6*/ 1,
    /*0x8*/ D_80803244_chtrashcangame,
    /*0xC*/ chtrashcangame_actor476_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0xD,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chtrashcangame_actor476_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8020,
    /*0x3E*/ 0x1000,
    /*0x40*/ chtrashcangame_actor476_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_808033E8_chtrashcangame = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x50E,
    /*0x4*/ 0x8D2,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chtrashcangame_actor50E_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2,
    /*0x26*/ 0xC00,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2400,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80803430_chtrashcangame = {
    /*0x0*/ 0xAC,
    /*0x2*/ 0x533,
    /*0x4*/ 0x8CC,
    /*0x6*/ 4,
    /*0x8*/ NULL,
    /*0xC*/ _chdoor_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x800,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chtrashcangame_actor533_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2402,
    /*0x40*/ _chdoor_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chtrashcangame_resetScores(Actor *arg0) {
    arg0->actorData[0] = 0;
    arg0->actorData[6] = 0;
    arg0->actorData[5] = 0;
    arg0->actorData[4] = 0;
}

s32 func_80800014_chtrashcangame(arg0, arg1)
    Actor *arg0;
    s32 arg1;
{
    if (game_isMultiplayer()) {
        switch (arg1) {
            case 0:
                return arg0->actorData[4];
            case 1:
                return arg0->actorData[5];
            case 2:
                return arg0->actorData[6];
            case 3:
                return arg0->actorData[0];
        }
        return 0;
    }
    return arg0->actorData[4];
}

void chtrashcangame_setScore(Actor *arg0, s32 arg1, s32 arg2) {
    if (game_isMultiplayer()) {
        if ((s32) arg0->unk70_10 == 3) {
            switch (arg1) {
                case 0:
                    arg0->actorData[4] = arg2;
                    break;
                case 1:
                    arg0->actorData[5] = arg2;
                    break;
                case 2:
                    arg0->actorData[6] = arg2;
                    break;
                case 3:
                    arg0->actorData[0] = arg2;
                    break;
            }
        }
    } else if (arg0->unk70_10 == 8) {
        arg0->actorData[4] = arg2;
    }
}

void chtrashcangame_addScore(Actor *arg0, s32 arg1, s32 arg2) {
    chtrashcangame_setScore(arg0, arg1, func_80800014_chtrashcangame() + arg2);
}

void chtrashcangame_actor475_update(Actor *actor) {
    _sudeflect_updateCylinderCollisions(actor->position, actor_getModelHeight(actor), 0, actor_getModelRadius(actor), 0x1E);
    switch (actor->unk70_10) {
        case 1:
            if (timer_reachedZero_dupe(&actor->unk58)) {
                chtrashcangame_updateState(actor, 2);
            }
            break;
        case 3:
            if (collectable_isSpawned(CCL_TRASH_CAN, TYPE_1_JIGGY)) {
                D_80803090_chtrashcangame.unk6 = 0x13F0;
            }
            if (_subaddiedialog_tryStartConfiguredDialog(actor, (s32) actor->position, (s32 *)&D_80803090_chtrashcangame)) {
                chtrashcangame_startDialogCamera(actor, 2, 0);
            }
            break;
        case 8:
            if (timer_reachedZero_dupe(&actor->unk58)) {
                actor->unk58 = 0.299987793f;
                func_80108B04(actor, 0);
            }
            if (_subaddiedialog_isPlayerPressingButton(actor->position, 0x190, 0)) {
                if (collectable_isSpawned(CCL_TRASH_CAN, TYPE_1_JIGGY)) {
                    _subaddiedialog_show(actor->marker, rand_iBounded(0x1403, 0x1405), 7, actor->position, 0x6A);
                } else {
                    _subaddiedialog_show(actor->marker, rand_iBounded(0x1401, 0x1405), 7, actor->position, 0x6A);
                }
            }
            if (meter_isEmpty(0)) {
                chtrashcangame_finishGame(actor);
            }
            hud_setItemValue(0xF8, func_80800014_chtrashcangame(actor, 0), 0);
            break;
        case 9:
        case 11:
            player_easeActorYawToward(actor);
            hud_setItemValue(0xF8, func_80800014_chtrashcangame(actor, 0), 0);
            break;
        case 13:
            if (!_subaddiefind_findActorByPropId(0x21F, 0)) {
                chtrashcangame_updateState(actor, 14);
            }
            break;
        case 14:
            if (timer_reachedZero_dupe(&actor->unk58)) {
                chtrashcangame_updateState(actor, 15);
            }
            break;
        case 15:
            player_easeActorYawToward(actor);
            break;
    }
    chtrashcangame_updateAnimationSounds(actor);
    chtrashcangame_spawnEffects(actor);
}

void chtrashcangame_updateState(Actor *actor, s32 arg1) {
    s32 sp2C;

    switch (arg1) {
        case 1:
            actor->unk58 = rand_fBounded(15.0f, 25.0f);
            break;
        case 2:
            _subaddiedialog_show(actor->marker, rand_iBounded(0x13FE, 0x1401), 4, actor->position, 0x6A);
            break;
        case 3:
            *(s32 *)&actor->unk50 = 0;
            actor->actorData[7] = 10;
            chtrashcangame_stopCamera(actor);
            break;
        case 4:
            actor->unk79_4 = rand_iBounded(1, 4);
            chtrashcangame_showDialog(actor, 0x13F1, 0x4E);
            break;
        case 5:
            chtrashcangame_showDialog(actor, 0x13F2, 0x4E);
            break;
        case 6:
            chtrashcangame_showDialog(actor, collectable_isSpawned(CCL_TRASH_CAN, TYPE_1_JIGGY) ? 0x13FD : 0x13F3, 0xF);
            break;
        case 7:
            *(s32 *)&actor->unk50 = 0;
            if (game_isReplayMinigame()) {
                sp2C = 0x1444;
                player_setModelFlags(character_getPlayerState(character_getActiveIndex()), 1);
            } else if (collectable_isSpawned(CCL_TRASH_CAN, TYPE_1_JIGGY)) {
                sp2C = 0x13F5;
            } else {
                sp2C = 0x13F4;
            }
            chtrashcangame_showDialog(actor, sp2C, 0xF);
            chtrashcangame_resetScores(actor);
            _gcfrontend_markEntryComplete(0x72);
            event_sendToActorsOfType(0x533, 8, 0);
            break;
        case 8:
            chtrashcangame_stopCamera(actor);
            func_800CE8D8(0, 60.0f, 0x3C);
            func_800CE88C(0, 1);
            actor->unk58 = 0.299987793f;
            chtrashcangame_setScore(actor, 0, 0);
            *(s32 *)&actor->unk50 = 0;
            func_800FDC28(0xC);
            break;
        case 9:
            func_800FC6B0(0x17);
            break;
        case 10:
            chtrashcangame_showDialog(actor, collectable_isSpawned(CCL_TRASH_CAN, TYPE_1_JIGGY) ? 0x13FC : 0x13FB, 0x4E);
            func_800D2054(0, 0x86, func_80800014_chtrashcangame(actor, 0));
            break;
        case 11:
            func_800FC6B0(0x16);
            break;
        case 12:
            collectable_spawnItem(CCL_TRASH_CAN, TYPE_1_JIGGY, actor->position, 6, NULL);
            chtrashcangame_switchCamera(actor, actor->marker, 6, 0x10);
            break;
        case 13:
            chtrashcangame_stopCamera(actor);
            break;
        case 14:
            actor->unk58 = 0.5f;
            break;
        case 15:
            chtrashcangame_showDialog(actor, 0x13FC, 0x4E);
            func_800D2054(0, 0x86, func_80800014_chtrashcangame(actor, 0));
            break;
        case 16:
            *(s32 *)&actor->unk50 = 0;
            actor->actorData[7] = 10;
            chtrashcangame_stopCamera(actor);
            chtrashcangame_showDialog(actor, 0x1443, 0x4E);
            break;
        case 17:
            chtrashcangame_showDialog(actor, 0x1451, 0xF);
            break;
    }
    func_80102424(actor, arg1);
}

void chtrashcangame_finishGame(Actor *actor) {
    func_800FDC28(0);
    event_sendToActorsOfType(0x533, 7, 0);
    if (game_isReplayMinigame()) {
        if (func_80800014_chtrashcangame(actor, 0) == func_800D211C(0x86)) {
            soundEffect_play(0x17);
            chtrashcangame_showDialog(actor, 0x1446, 0xF);
        } else if (func_80800014_chtrashcangame(actor, 0) < func_800D211C(0x86)) {
            soundEffect_play(0x17);
            chtrashcangame_showDialog(actor, 0x1445, 0xF);
        } else {
            soundEffect_play(0x16);
            chtrashcangame_showDialog(actor, 0x1447, 0xF);
        }
        chtrashcangame_updateState(actor, 0x12);
    } else if (collectable_isSpawned(CCL_TRASH_CAN, TYPE_1_JIGGY)) {
        if (func_80800014_chtrashcangame(actor, 0) == func_800D211C(0x86)) {
            chtrashcangame_showDialog(actor, 0x13F9, 0xF);
            chtrashcangame_updateState(actor, 9);
        } else if (func_80800014_chtrashcangame(actor, 0) < func_800D211C(0x86)) {
            chtrashcangame_showDialog(actor, 0x13F8, 0xF);
            chtrashcangame_updateState(actor, 9);
        } else {
            chtrashcangame_showDialog(actor, 0x13FA, 0xF);
            chtrashcangame_updateState(actor, 11);
        }
    } else if (func_80800014_chtrashcangame(actor, 0) < 50) {
        chtrashcangame_showDialog(actor, 0x13F6, 0xF);
        chtrashcangame_updateState(actor, 9);
    } else {
        chtrashcangame_showDialog(actor, 0x13F7, 0xF);
        chtrashcangame_updateState(actor, 11);
    }
}

s32 chtrashcangame_actor475_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    s32 lo;
    u32 hi;

    switch (arg1) {
        case 0x2E:
            chtrashcangame_updateDialog(actor, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
            return 1;
        case 0x2F:
            func_80108B04(actor, ((s16 *)&arg2)[1]);
            return 1;
        case 0x30:
            return chtrashcangame_getScoreTarget(actor, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
        case 0x3D:
            chtrashcangame_spawnGameActor(actor, arg2);
            return 1;
        case 0xB:
            if (arg2 == 6) {
                chtrashcangame_updateState(actor, 0xD);
            }
            return 4;
        case 0x52:
            _gcdialogcamera_setFocusPosition(actor->position);
            _gcdialogcamera_setScaledView(D_808030AC_chtrashcangame, actor->scale);
            return 3;
        case 0x57:
            lo = arg2 & 0xFFFF;
            hi = (arg2 & 0xFFFF0000) >> 0x10;
            if (_gcdialogcamera_isDialogStateDifferent(lo, hi)) {
                chtrashcangame_startDialogCamera(actor, lo, hi);
                return 2;
            }
            return 1;
        case 0x95:
            actor->unk74_7 = 0;
            actor->actorDataf[3] = 0.0f;
            if (_glcutDll_isSpecialCutsceneActive()) {
                chtrashcangame_updateState(actor, 0x13);
            } else if (game_isReplayMinigame()) {
                chtrashcangame_updateState(actor, 0x10);
            } else if (!character_includedInTransformMask(character_getActiveIndex(), 0x400)) {
                chtrashcangame_updateState(actor, 1);
            } else {
                chtrashcangame_updateState(actor, 3);
            }
            mapModel_setAppendageVisibility(1, 1);
            return 1;
        default:
            return 0;
    }
}

s32 chtrashcangame_findNearbyTarget(f32 *arg0) {
    s32 sp28[50];
    s32 pad[2];

    return _subaddiefind_findActorsNearPosition(0x476, sp28, 50, arg0, 300.0f, ml_get_dist_sq_horiz_vec3f);
}

void chtrashcangame_updateAnimationSounds(Actor *actor) {
    switch (D_80802FF0_chtrashcangame[actor->unk70_10].unk4) {
        case 0x369: {
            Struct_chtrashcangame_30BC spD0 = D_808030BC_chtrashcangame;
            Struct_chtrashcangame_30BC spC0 = D_808030CC_chtrashcangame;
            Struct_chtrashcangame_30BC spB0 = D_808030DC_chtrashcangame;
            s32 volume = 0;

            if (actor_isAnimAt(actor, 0.157f)) {
                volume = 22000;
            } else if (actor_findReachedAnimTime(actor, spD0.unk0)) {
                volume = 10000;
            } else if (actor_findReachedAnimTime(actor, spC0.unk0)) {
                volume = 5000;
            }
            if (actor_findReachedAnimTime(actor, spB0.unk0)) {
                sfxsource_playPackedAtPosition((((u32)(rand_fBounded(0.95f, 1.05f) * 1023.0f) & 0x7FF) << 21) + 0x157C04, actor->position, 0x4B000FA);
            }
            if (volume) {
                sfxsource_playPackedAtPosition((((u32)(rand_fBounded(1.05f, 1.15f) * 1023.0f) & 0x7FF) << 21) + (((volume >> 5) & 0x3FF) << 11) + 0x4C1, actor->position, 0x4B000FA);
            }
            break;
        }
        case 0x36A: {
            Struct_chtrashcangame_30BC sp9C = D_808030EC_chtrashcangame;
            Struct_chtrashcangame_30BC sp8C = D_808030FC_chtrashcangame;
            Struct_chtrashcangame_30BC sp7C = D_8080310C_chtrashcangame;
            s32 volume = 0;

            if (actor_isAnimAt(actor, 0.126f)) {
                volume = 22000;
            } else if (actor_isAnimAt(actor, 0.156f) || actor_isAnimAt(actor, 0.888f)) {
                volume = 10000;
            } else if (actor_isAnimAt(actor, 0.918f)) {
                volume = 5000;
            }
            if (volume) {
                sfxsource_playPackedAtPosition((((u32)(rand_fBounded(1.05f, 1.15f) * 1023.0f) & 0x7FF) << 21) + (((volume >> 5) & 0x3FF) << 11) + 0x4C1, actor->position, 0x4B000FA);
            }
            break;
        }
        case 0x36B: {
            Struct_chtrashcangame_30BC sp68 = D_8080311C_chtrashcangame;
            Struct_chtrashcangame_312C sp4C = D_8080312C_chtrashcangame;
            Struct_chtrashcangame_312C sp30 = D_80803148_chtrashcangame;
            s32 volume = 0;

            if (actor_findReachedAnimTime(actor, sp68.unk0)) {
                volume = 22000;
            } else if (actor_findReachedAnimTime(actor, sp4C.unk0)) {
                volume = 10000;
            } else if (actor_isAnimAt(actor, 0.44f) || actor_isAnimAt(actor, 0.994f)) {
                volume = 5000;
            }
            if (actor_findReachedAnimTime(actor, sp30.unk0)) {
                sfxsource_playPackedAtPosition((((u32)(rand_fBounded(0.95f, 1.05f) * 1023.0f) & 0x7FF) << 21) + 0x157C04, actor->position, 0x4B000FA);
            }
            if (volume) {
                sfxsource_playPackedAtPosition((((u32)(rand_fBounded(1.05f, 1.15f) * 1023.0f) & 0x7FF) << 21) + (((volume >> 5) & 0x3FF) << 11) + 0x4C1, actor->position, 0x4B000FA);
            }
            break;
        }
    }
}

void chtrashcangame_updateDialog(Actor *actor, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x13EE:
            if (arg2) {
                chtrashcangame_updateState(actor, 4);
            } else {
                chtrashcangame_updateState(actor, 5);
            }
            break;
        case 0x13EF:
        case 0x13F0:
        case 0x13F1:
        case 0x13F2:
            if (arg2) {
                chtrashcangame_updateState(actor, 7);
            } else {
                chtrashcangame_updateState(actor, 6);
            }
            break;
        case 0x13F3:
            chtrashcangame_updateState(actor, 3);
            break;
        case 0x13F4:
        case 0x13F5:
        case 0x1444:
            chtrashcangame_updateState(actor, 8);
            break;
        case 0x13F6:
        case 0x13F8:
        case 0x13F9:
            chtrashcangame_updateState(actor, 10);
            break;
        case 0x13FA:
            chtrashcangame_updateState(actor, 15);
            break;
        case 0x13F7:
            chtrashcangame_updateState(actor, 12);
            break;
        case 0x13FD:
            chtrashcangame_updateState(actor, 3);
            break;
        case 0x13FC:
            if (arg2) {
                chtrashcangame_updateState(actor, 7);
            } else {
                chtrashcangame_updateState(actor, 6);
            }
            break;
        case 0x13FB:
            if (arg2) {
                chtrashcangame_updateState(actor, 7);
            } else {
                chtrashcangame_updateState(actor, 6);
            }
            break;
        case 0x13FE:
        case 0x13FF:
        case 0x1400:
            chtrashcangame_updateState(actor, 1);
            break;
        case 0x1443:
            if (arg2) {
                chtrashcangame_updateState(actor, 17);
            } else {
                chtrashcangame_updateState(actor, 7);
            }
            break;
        case 0x1451:
            chtrashcangame_updateState(actor, 7);
            break;
        case 0x1445:
        case 0x1446:
        case 0x1447:
            chtrashcangame_showDialog(actor, 0x1448, 0x4E);
            func_800D2054(0, 0x86, func_80800014_chtrashcangame(actor, 0));
            break;
        case 0x1448:
            if (arg2) {
                chtrashcangame_updateState(actor, 7);
            } else {
                func_800C0850();
                _gcfrontend_resetCurrentAction();
            }
            break;
    }
}

s32 chtrashcangame_getScoreTarget(Actor *actor, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x13EF:
        case 0x13F1:
        case 0x13F2:
            return 50;
        case 0x13F0:
            return func_800D211C(0x86);
        case 0x13F4:
            if (arg2) {
                return 50;
            }
            return 60;
        case 0x13F5:
            if (arg2) {
                return func_800D211C(0x86);
            }
            return 60;
        case 0x13F8:
            if (arg2) {
                return func_800D211C(0x86);
            }
            return func_80800014_chtrashcangame(actor, 0);
        case 0x13FA:
            return func_80800014_chtrashcangame(actor, 0);
        case 0x13F6:
        case 0x13F7:
        case 0x13F9:
            return func_80800014_chtrashcangame(actor, 0);
        case 0x1443:
            return 60;
        case 0x1444:
            if (arg2) {
                return func_800D211C(0x86);
            }
            return 60;
        case 0x1445:
        case 0x1446:
        case 0x1447:
            if (arg2) {
                return func_800D211C(0x86);
            }
            return func_80800014_chtrashcangame(actor, 0);
        case 0x1451:
            return 60;
    }
    return 0;
}

void chtrashcangame_switchCamera(Actor *actor, ActorMarker *arg1, s32 arg2, s32 arg3) {
    switch (actor->unk74_7) {
        case 0:
            _capod_entrypoint_2(actor->marker, 0x2A, 0x10);
        case 1:
            actor->unk74_7 = 2;
        case 2:
            _capod_entrypoint_6(arg1, arg2, arg3);
            break;
    }
}

void chtrashcangame_startDialogCamera(Actor *actor, s32 arg1, s32 arg2) {
    switch (actor->unk74_7) {
        case 0:
            _capod_entrypoint_2(actor->marker, 0x2A, 0x10);
            /* fallthrough */
        case 2:
            _capod_entrypoint_8(1);
            actor->unk74_7 = 1;
            arg1 = 2;
            arg2 = 1;
            _gcdialogcamera_updateActorFocus(actor->marker);
            _gcdialogcamera_updatePlayerCamera();
            /* fallthrough */
        case 1:
            _capod_entrypoint_7(arg1, arg2);
            break;
    }
}

void chtrashcangame_showDialog(Actor *actor, s32 arg1, s32 arg2) {
    switch (actor->unk74_7) {
        case 0:
            _capod_entrypoint_2(actor->marker, 0x2A, 0x10);
            /* fallthrough */
        case 2:
            _capod_entrypoint_8(1);
            actor->unk74_7 = 1;
            _gcdialogcamera_updateActorFocus(actor->marker);
            _gcdialogcamera_updatePlayerCamera();
            _capod_entrypoint_7(2, 1);
            break;
    }
    _subaddiedialog_show(actor->marker, arg1, arg2, actor->position, 0x6A);
}

void chtrashcangame_stopCamera(Actor *actor) {
    if (actor->unk74_7 != 0) {
        _capod_entrypoint_3(0);
        actor->unk74_7 = 0;
    }
}

void chtrashcangame_spawnEffects(Actor *actor) {
    f32 sp3C[3];
    s32 sp38;

    if (actor->unk70_10 != 8 && timer_reachedZero_dupe(&actor->actorDataf[3])) {
        Struct_chtrashcangame_3164 sp28 = D_80803164_chtrashcangame;

        gcbound_getRandomPoint(actor->unk70_25 - 1, sp3C);
        sp3C[1] = collision_getFloorHeight(sp3C, 1000.0f, -1000.0f, 0);
        sp38 = func_800BABB8(0, sp3C, sp3C, 1.0f, D_80803174_chtrashcangame);
        particleEmitter_setColorRgba(sp38, &sp28.unk0[rand_iBounded(0, 4)]);
        particleEmitter_emitN(sp38, 1);
        actor->actorDataf[3] = rand_fBounded(1.0f, 2.0f);
    }
}

void chtrashcangame_spawnGameActor(Actor *actor, s32 arg1) {
    f32 sp3C[3];
    Actor *sp38;
    s32 sp34;
    s32 sp30 = -1;
    f32 sp2C;

    if (*(s32 *)&actor->unk50 < (s32) actor->actorData[7]) {
        *(s32 *)&actor->unk50 += 1;
        switch (arg1) {
            case 0:
                sp2C = rand_f();
                gcbound_getRandomPoint(actor->unk70_25 - 1, sp3C);
                while (chtrashcangame_findNearbyTarget(sp3C)) {
                    gcbound_getRandomPoint(actor->unk70_25 - 1, sp3C);
                }
                if (sp2C < 0.5f) {
                    if (game_isMultiplayer()) {
                        sp34 = 0x99D;
                    } else {
                        sp34 = 0x805;
                    }
                } else if (sp2C < 0.799987793f) {
                    if (game_isMultiplayer()) {
                        sp34 = 0x99E;
                    } else {
                        sp34 = 0x804;
                    }
                } else if (game_isMultiplayer()) {
                    sp34 = 0x99F;
                } else {
                    sp34 = 0x806;
                }
                break;
            case 1:
                sp34 = 0x805;
                ml_vec3f_assign_value(sp3C, -716.0f, 0, -1173.0f);
                sp30 = 0;
                break;
            case 2:
                sp34 = 0x804;
                ml_vec3f_assign_value(sp3C, 1203.0f, 0, -810.0f);
                sp30 = 2;
                break;
            case 3:
                sp34 = 0x806;
                ml_vec3f_assign_value(sp3C, 1050.0f, 0, 500.0f);
                sp30 = 4;
                break;
        }
        sp38 = func_80108528(0x476, sp3C, 0, &actor);
        sp38->scale = 0.5f;
        func_80103140(sp38, (u16) sp34, sp38->marker->unk16);
        func_80102424(sp38, sp38->unk70_10);
        sp38->unk3C = actor->marker;
        if (sp30 != -1) {
            chtrashcangame_switchCamera(actor, actor->marker, sp30, 0x10);
        }
        if (arg1) {
            sp38->unk64_20 = arg1 == actor->unk79_4;
        } else {
            sp38->unk64_20 = rand_f() < 0.3f;
        }
    }
}

ActorData* chtrashcangame_actor475_getActorData()
{
    return &D_808031B4_chtrashcangame;
}

void chtrashcangame_actor51C_init(s32 arg0) {
    s32 var_s0;

    _subaddiemulti_warpPlayersToProps(1);
    var_s0 = 0;
    if (_gcstatusDll_getPlayerCount() > 0) {
        do {
            player_setModelFlags(character_getPlayerState(var_s0), 1);
            var_s0 += 1;
        } while (var_s0 < _gcstatusDll_getPlayerCount());
    }
}

void chtrashcangame_actor51C_update(Actor *actor) {
    Struct_chtrashcangame_1D54 *temp;
    s32 i;

    switch (actor->unk70_10) {
        case 1:
            if (!gctransitionDll_isMapTransitionActive() && !flag_getValue(FLAG2_6AD_CURRENTLY_SHOWING_INTROTEXT)) {
                chtrashcangame_setMultiplayerState(actor, 2);
            }
            break;
        case 2:
            break;
        case 3:
            temp = (Struct_chtrashcangame_1D54 *) func_800CC63C(actor->unk70_25 - 1, actor->unk70_4 - 1);
            _subaddiemulti_pushPlayersToRadius(temp, temp->unk10);
            for (i = 0; i < _gcstatusDll_getPlayerCount(); i++) {
                hud_setItemValue(i + 0xC3, func_80800014_chtrashcangame(actor, i), 0);
            }
            if (timer_reachedZero_dupe(&actor->unk58)) {
                actor->unk58 = 0.299987793f;
                func_80108B04(actor, 0);
            }
            if (meter_isEmpty(0)) {
                chtrashcangame_setMultiplayerState(actor, 4);
            }
            break;
        case 4:
            for (i = 0; i < _gcstatusDll_getPlayerCount(); i++) {
                if (i == actor->actorData[2]) {
                    hud_triggerItemAnimation(i + 0xC3);
                }
                hud_setItemValue(i + 0xC3, func_80800014_chtrashcangame(actor, i), 0);
            }
            break;
    }
}

void chtrashcangame_setMultiplayerState(Actor *actor, s32 arg1) {
    s32 i;
    s32 tie;
    s32 score;

    switch (arg1) {
        case 2:
            _subaddiedialog_show(actor->marker, 0x13ED, 0xF, NULL, 0x6A);
            chtrashcangame_resetScores(actor);
            break;
        case 3:
            actor->unk58 = 0.299987793f;
            *(s32 *)&actor->unk50 = 0;
            actor->actorData[7] = 10;
            for (i = 0; i < _gcstatusDll_getPlayerCount(); i++) {
                chtrashcangame_setScore(actor, i, 0);
                hud_setItemIcon(i + 0xC3, i + 0x5F);
            }
            func_800CE8D8(0, 60.0f, 0x3C);
            func_800CE88C(0, 1);
            _subaddiemulti_resetPlayerControlState();
            func_800FDC28(0xC);
            break;
        case 4:
            tie = FALSE;
            actor->actorData[1] = func_80800014_chtrashcangame(actor, 0);
            actor->actorData[2] = 0;
            jiggyscore_setPlayerScore(0, actor->actorData[1]);
            soundEffect_play(0x10);
            for (i = 1; i < _gcstatusDll_getPlayerCount(); i++) {
                score = func_80800014_chtrashcangame(actor, i);
                if ((s32) actor->actorData[1] < score) {
                    actor->actorData[1] = score;
                    actor->actorData[2] = i;
                } else if (score == actor->actorData[1]) {
                    tie = TRUE;
                }
                jiggyscore_setPlayerScore(i, score);
            }
            if (tie) {
                _subaddiedialog_show(actor->marker, 0x13DF, 7, NULL, 0x6A);
            } else {
                _subaddiedialog_show(actor->marker, 0x13DE, 7, NULL, 0x6A);
            }
            _subaddiemulti_setPlayerControlState(1);
            break;
    }
    func_80101FDC(actor, arg1);
}

s32 chtrashcangame_actor51C_eventHandler(Actor *actor, s32 arg1, Struct_chtrashcangame_20D8_arg2 arg2) {
    switch (arg1) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            switch (arg2.unk0) {
                case 0x13ED:
                    chtrashcangame_setMultiplayerState(actor, 3);
                    return 1;
                case 0x13DE:
                case 0x13DF:
                    _gcfrontend_resetCurrentAction();
                    return 1;
            }
            return 1;
        case 0x30:
            if (arg2.unk2) {
                return actor->actorData[1];
            }
            return actor->actorData[2] + 1;
        case EVENT_95_ACTOR_SPAWNED:
            _subaddiemulti_setPlayerControlState(0);
            _subaddiemulti_restorePlayerPositions(0);
            return 1;
        case 0x3D:
            chtrashcangame_spawnGameActor(actor, *(s32 *)&arg2);
            return 1;
    }
    return 0;
}

ActorData* chtrashcangame_actor51C_getActorData()
{
    return &D_808031FC_chtrashcangame;
}

void chtrashcangame_actor476_init(Actor *actor) {
    f32 sp2C[3];

    actor->position[1] = collision_getFloorHeight(actor->position, 1000.0f, -1000.0f, 0);
    ml_vec3f_copy(&actor->actorDataf[0], actor->position);
    func_80102424(actor, 1);
    actor->unk58 = 0.0f;
    character_getCoords(character_getActiveIndex(), sp2C);
    actor->rotation[1] = ml_getYawBetween(actor->position, sp2C);
}

void chtrashcangame_actor476_update(Actor *actor) {
    s32 sp44;

    switch (actor->unk70_10) {
        case 1:
            if (actor_isAnimAt(actor, 0.01f) && (player_getDistanceFromActor(actor) < 1500 || func_800DB9B0())) {
                if (!game_isMultiplayer()) {
                    particleEmitter_spawnFromCommands(actor->position, actor->position, 1.0f, 5, D_8080326C_chtrashcangame);
                }
                sfxsource_playPackedAtPosition((((u32)(rand_fBounded(0.45f, 0.65f) * 1023.0f) & 0x7FF) << 21) + 0x1FFCB7, actor->position, 0x5DC0190);
            }
            actor->position[1] = actor->actorDataf[1] + (func_80013970(actor_getAnimTimer(actor) * 135.0f) - 0.707f) * (actor_getModelHeight(actor) * 1.25f);
            actor->scale = actor_getAnimTimer(actor) * 0.8f + 0.2f;
            if (actor_isAnimStopped(actor)) {
                if (actor->unk64_20) {
                    func_80102424(actor, 3);
                } else {
                    actor->unk58 = rand_fBounded(2.0f, 3.0f);
                    func_80102424(actor, 2);
                }
            }
            break;
        case 3:
            if (actor_isAnimAt(actor, 0.1f) && player_getDistanceFromActor(actor) < 1500) {
                sfxsource_playPackedAtPosition((((u32)(rand_fBounded(0.75f, 0.85f) * 1023.0f) & 0x7FF) << 21) + 0x157C9D, actor->position, 0x5DC0190);
            }
            if (!game_isMultiplayer() && actor_findReachedAnimTime(actor, D_80803300_chtrashcangame)) {
                sp44 = func_800BABB8(0, actor->position, actor->position, 1.0f, D_808032C0_chtrashcangame);
                if (rand_f() < 0.5f) {
                    particleEmitter_setSphericalVelocityRange((unkStruct800BA198 *) sp44, -20, (s16) actor->rotation[1] - 75, 300, -45, (s16) actor->rotation[1] - 75, 500);
                } else {
                    particleEmitter_setSphericalVelocityRange((unkStruct800BA198 *) sp44, -20, (s16) actor->rotation[1] + 75, 300, -45, (s16) actor->rotation[1] + 75, 500);
                }
                particleEmitter_emitN(sp44, 1);
            }
            if (actor_isAnimStopped(actor)) {
                func_80102424(actor, 4);
            }
            break;
        case 2:
            if (timer_reachedZero_dupe(&actor->unk58)) {
                func_80102424(actor, 4);
            }
            break;
        case 4:
            if (actor_isAnimAt(actor, 0.05f) && player_getDistanceFromActor(actor) < 1500) {
                if (!game_isMultiplayer()) {
                    particleEmitter_spawnFromCommands(actor->position, actor->position, 1.0f, 5, D_8080326C_chtrashcangame);
                }
                sfxsource_playPackedAtPosition((((u32)(rand_fBounded(0.45f, 0.65f) * 1023.0f) & 0x7FF) << 21) + 0x1FFC01, actor->position, 0x5DC0190);
            }
            if (actor_isAnimStopped(actor)) {
                *(s32 *)&actorList_getFromMarker(actor->unk3C)->unk50 -= 1;
                actorMarker_mark_delete(actor->marker);
            }
            actor->position[1] = actor->actorDataf[1] + (func_80013970(actor_getAnimTimer(actor) * 135.0f) - 0.707f) * (actor_getModelHeight(actor) * 1.25f);
            actor->scale = actor_getAnimTimer(actor) * 0.8f + 0.2f;
            break;
    }
    if (actor->scale > 0.5f) {
        actor->scale = 0.5f;
    }
    character_pushOutOfSphere(character_getActiveIndex(), actor->position, actor_getModelRadius(actor) * 2.0f, actor_getModelRadius(actor) * 0.4f);
}

s32 chtrashcangame_actor476_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    s32 sp3C;
    s32 sp38;
    Actor *sp34;
    s32 sp30;
    s32 sp2C;

    switch (arg1) {
        case 0x40:
            sp3C = func_800B53A4(game_isMultiplayer() ? 2 : 6);
            sp34 = actorList_getFromMarker(actor->unk3C);
            sp2C = 0;
            func_800BABB8(sp3C, actor->position, actor->position, 1.0f, D_80803324_chtrashcangame);
            if (!game_isMultiplayer()) {
                sp38 = func_800BABB8(0, actor->position, actor->position, 1.0f, D_80803364_chtrashcangame);
            } else {
                sp2C = _subaddiemulti_getPlayerIndex(arg2);
            }
            switch (actor->marker->unk14) {
                case 0x805:
                case 0x99D:
                    if (!game_isMultiplayer()) {
                        particleEmitter_setColorRgba(sp38, &D_80803394_chtrashcangame);
                    }
                    func_800BA670((unkStruct800BA198 *) sp3C, 0x920);
                    sp30 = 1;
                    break;
                case 0x804:
                case 0x99E:
                    if (!game_isMultiplayer()) {
                        particleEmitter_setColorRgba(sp38, &D_80803398_chtrashcangame);
                    }
                    func_800BA670((unkStruct800BA198 *) sp3C, 0x921);
                    sp30 = 2;
                    break;
                case 0x806:
                case 0x99F:
                    if (!game_isMultiplayer()) {
                        particleEmitter_setColorRgba(sp38, &D_8080339C_chtrashcangame);
                    }
                    func_800BA670((unkStruct800BA198 *) sp3C, 0x922);
                    sp30 = 3;
                    break;
            }
            chtrashcangame_addScore(actorList_getFromMarker(actor->unk3C), sp2C, sp30);
            particleEmitter_emitN(sp3C, game_isMultiplayer() ? 2 : 6);
            if (!game_isMultiplayer()) {
                particleEmitter_emitN(sp38, 6);
            }
            *(s32 *)&sp34->unk50 -= 1;
            _chscorepoints_queueSpawn(sp30, sp2C, actor->position, 1);
            actorMarker_mark_delete(actor->marker);
            sfxsource_playPackedAtPosition((((u32)(rand_fBounded(0.45f, 0.65f) * 1023.0f) & 0x7FF) << 21) + 0x1FFC1F, actor->position, 0x5DC0190);
            return 1;
    }
    return 0;
}

ActorData* chtrashcangame_actor476_getActorData()
{
    return &D_808033A0_chtrashcangame;
}

void chtrashcangame_actor50E_update(Actor *actor) {
    f32 sp1C[3];

    if (character_includedInTransformMask(character_getActiveIndex(), 0x400)) {
        ml_vec3f_assign_value(sp1C, actor->position[0], 1300.0f, actor->position[2]);
        sp1C[1] += 150.0f;
        _sudeflect_updateSphereCollisions(sp1C, 0, 200.0f, 2);
    }
}

ActorData* chtrashcangame_actor50E_getActorData()
{
    return &D_808033E8_chtrashcangame;
}

void chtrashcangame_actor533_init(Actor *actor) {
    _chdoormake_openToOffset(actor, actor->rotation[1], 90.0f, actor_getModelHeight(actor), 0x802, 0);
    _chdoormake_setPreset(actor, 2);
    _chdoormake_setMotionSpeed(actor, 2.0f);
}

ActorData* chtrashcangame_actor533_getActorData()
{
    return &D_80803430_chtrashcangame;
}
