#include "common.h"
#include "gameflags.h"

typedef struct {
    s32 unk0;
    u8 pad4[0x6E];
    u8 unk72_7 : 6;
    u8 unk72_1 : 2;
    u8 pad73;
    u8 unk74_7 : 1;
    u8 unk74_6 : 1;
} Struct_chstoneballcoach_90;

s32 activePlayer_isBButtonPressed(void);
s32 _subaddiedialog_isPlayerPressingChoiceButton(f32 *, s32, u32, u32, s32);
void _gcdialogcamera_setScaledView(f32 *, f32);
s32 actor_preDraw(Actor *);
void modelRender_setAppendageVisibility(s32, s32);
s32 func_80090128();
void func_8010C820(Actor *, s32, s32);
s32 activePlayer_includedInTransformMask(s32);
s32 player_isCachedWithinRange(f32 *, s32);
s32 flag_getAndSetValue(s32, s32);
s32 activePlayer_canStartAction(s32, s32);
s32 flag_getValue(s32);
s32 controller_getButtonFrames(u8, s32);
f32 func_8010CD28(Actor *);
s32 actor_isNearIdealYaw(Actor *, f32);
void actor_turnToIdealYaw(Actor *, f32);
s32 actor_setAnimTimer(s32, f32);
f32 rand_f();

void chstoneballcoach_showDialog(Struct_chstoneballcoach_90 *this, s32 arg1, s32 arg2);
void chstoneballcoach_facePlayer(Actor *this);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chstoneballcoach_Anim;

void chstoneballcoach_update(Actor *actor);
void func_80105834(Actor *);
void actor_drawWithOnscreenEvent(Actor *, GraphicsBuffers *);
void chstoneballcoach_init(s32 arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chstoneballcoach_eventHandler(Actor *actor, s32 event, s32 arg2);

Struct_chstoneballcoach_Anim D_808003A0_chstoneballcoach[3] = {
    { 0.0f, 0, 0 },
    { 4.0f, 0x7B, 0 },
    { 4.0f, 0x7B, 0 },
};

f32 D_808003B8_chstoneballcoach[4] = { 160.0f, 100.0f, 100.0f, 40.0f };
f32 D_808003C8_chstoneballcoach[3] = { -1200.0f, -350.0f, -350.0f };

ActorData D_808003D4_chstoneballcoach = {
    /*0x0*/ 0x257,
    /*0x2*/ 0x173,
    /*0x4*/ 0x676,
    /*0x6*/ 1,
    /*0x8*/ D_808003A0_chstoneballcoach,
    /*0xC*/ chstoneballcoach_update,
    /*0x10*/ func_80105834,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x8,
    /*0x26*/ 0x4,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chstoneballcoach_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ chstoneballcoach_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 chstoneballcoach_eventHandler(Actor *actor, s32 event, s32 arg2) {
    switch (event) {
        case 0x52:
            _gcdialogcamera_setScaledView(D_808003B8_chstoneballcoach, actor->scale);
            return 1;
        case 0x2E:
            ((Struct_chstoneballcoach_90 *)actor)->unk72_7 = 1;
            break;
        case 0x1F:
            actor_preDraw(actor);
            modelRender_setAppendageVisibility(3, 1);
            break;
        default:
            return 0;
    }
    return 1;
}

void chstoneballcoach_showDialog(Struct_chstoneballcoach_90 *this, s32 arg1, s32 arg2) {
    void *unused1 = &arg1;
    void *unused2 = &arg2;

    if (arg1 != 0) {
        func_800C05B8(arg1, arg2, (u8 *)this + 4, this->unk0, 0, 0, 0x34);
        this->unk72_7 = 2;
        this->unk74_6 = 1;
    }
}

void chstoneballcoach_facePlayer(Actor *this) {
    this->unk54 = func_8010CD28(this);
    if (!actor_isNearIdealYaw(this, 1.0f)) {
        actor_turnToIdealYaw(this, 1.0f);
    }
}

void chstoneballcoach_update(Actor *actor) {
    s32 textId;
    s32 flags;

    if (func_80090128()) {
        func_8010C820(actor, 0x8C, 0x1E);
        chstoneballcoach_facePlayer(actor);
    }
    if (actor->unk70_10 != 1) {
        return;
    }
    if (activePlayer_includedInTransformMask(0x80)) {
        if (player_isCachedWithinRange(D_808003C8_chstoneballcoach, 0x96)) {
            if (!flag_getAndSetValue(FLAG_428_UNK, 1)) {
                chstoneballcoach_showDialog(actor, 0xF23, 6);
            }
        } else if (player_isCachedWithinRange(actor->position, 0xC8) && activePlayer_canStartAction(0x80, 0)) {
            textId = 0;
            flags = 6;
            if (!flag_getAndSetValue(actor->unk74_7 + 0x3F3, 1)) {
                if (flag_getValue(FLAG_05F_UNK)) {
                    textId = actor->unk74_7 + 0xEF8;
                } else if (flag_getValue(FLAG_05E_UNK)) {
                    textId = actor->unk74_7 + 0xEF5;
                } else {
                    textId = actor->unk74_7 + 0xEF2;
                }
                flags = 0xE;
            } else if (activePlayer_isBButtonPressed() && controller_getButtonFrames(0, 1)) {
                if (flag_getValue(FLAG_05F_UNK)) {
                    textId = actor->unk74_7 + 0xF18;
                } else if (flag_getValue(FLAG_05E_UNK)) {
                    textId = actor->unk74_7 + 0xF15;
                } else {
                    textId = actor->unk74_7 + 0xF12;
                }
                flags = 0xE;
            }
            chstoneballcoach_showDialog(actor, textId, flags);
        }
    } else if (_subaddiedialog_isPlayerPressingChoiceButton(actor->position, actor->rotation[1], 0x96, 0x46, 6)) {
        chstoneballcoach_showDialog(actor, actor->unk74_7 + 0xF21, 0xE);
    }
}

void chstoneballcoach_init(s32 arg0) {
    actor_setAnimTimer(arg0, rand_f());
}

ActorData* chstoneballcoach_getActorData()
{
    return &D_808003D4_chstoneballcoach;
}
