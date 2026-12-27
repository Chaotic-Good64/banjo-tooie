#include "common.h"

s32 actor_disableCollision(Actor *);
f32 rand_fBounded(f32, f32);
s32 actor_enableCollision(Actor *);
void _subaddiefade_startFadeIn(Actor *);
void func_80101FDC(Actor *, u32);
void _fxsparkle_spawnAtPosition(f32*, u32);
void func_800C4AF0(f32 *, void*);
s32 character_checkInterruptWithFloat(s32, s32, f32);

void chtransparencypot_setState(Actor *this, s32 state);
void chtransparencypot_hideFromPlayer(Actor *actor, s32 arg1);

void chtransparencypot_update(Actor *actor);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void *func_80108ED0();
void chtransparencypot_init(u8 *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chtransparencypot_eventHandler(Actor *this, s32 arg1, s32 arg2);

ActorData D_808001B0_chtransparencypot = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x2BB,
    /*0x4*/ 0x6A6,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chtransparencypot_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x100,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chtransparencypot_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x6400,
    /*0x40*/ chtransparencypot_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_808001F8_chtransparencypot[3] = { 0x0013065F, 0x00166D60, 0x00000000 };

ActorData* chtransparencypot_getActorData()
{
    return &D_808001B0_chtransparencypot;
}

void chtransparencypot_init(u8 *arg0) {
    *(f32 *)(arg0 + 0x38) = 0.5f;
}

void chtransparencypot_setState(Actor *this, s32 state) {
    f32 delay;

    switch (state) {
        case 2:
            this->unk64_16 = FALSE;
            actor_disableCollision(this);
            delay = rand_fBounded(0.5f, 1.0f);
            delay *= this->rotation[1];
            this->unk58 = delay;
            break;
        case 1:
            this->unk64_16 = TRUE;
            actor_enableCollision(this);
            _subaddiefade_startFadeIn(this);
            break;
    }
    func_80101FDC(this, state);
}

void chtransparencypot_update(Actor *actor) {
    if (actor->unk70_10 == 2 && timer_reachedZero(&actor->unk58)) {
        chtransparencypot_setState(actor, 1);
    }
}

s32 chtransparencypot_eventHandler(Actor *this, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x3E:
            chtransparencypot_hideFromPlayer(this, (*(ActorMarker **)&arg2)->unk18_5);
            break;
        default:
            return 0;
    }
    return 1;
}

void chtransparencypot_hideFromPlayer(Actor *actor, s32 arg1) {
    f32 yaw = actor->rotation[1];

    character_checkInterruptWithFloat(arg1, 0x67, yaw);
    _fxsparkle_spawnAtPosition(actor->position, 2);
    func_800C4AF0(actor->position, D_808001F8_chtransparencypot);
    chtransparencypot_setState(actor, 2);
}
