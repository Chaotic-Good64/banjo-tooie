#include "common.h"

s32 activePlayer_getAnimCtrl(void);
s32 actor_getAnimCtrl(Actor *);
void anctrl_setSmoothTransition(s32, s32);
s32 anctrl_getIndex(s32);
void anctrl_setIndex(s32, s32);
void anctrl_start(s32);
void light_setPosition(s32, f32 *);
void light_free(s32);
void activePlayer_getBodyPointPosition(s32, f32 *);
f32 actor_getAnimTimer(Actor *);
s32 collectable_getSpecialColorIdx_DUPE(s32, s32);
s32 collectable_setLightParams(s32, s32, s32);
s32 light_createNew();
void actorMarker_mark_delete(ActorMarker *);
void func_80101FDC(Actor *, u32);
void player_getCachedCoords(f32 *);
f32 activePlayer_getYaw(void);
f32 anctrl_getAnimTimer(s32);
void anctrl_setDuration(s32, f32);
void anctrl_setStart(s32, f32);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chjigsawdance_Anim;

void chjigsawdance_update(Actor *actor);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chjigsawdance_free(Actor *actor);
void chjigsawdance_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);

Struct_chjigsawdance_Anim D_80800460_chjigsawdance[5] = {
    { 0.0f, 0, 0 },
    { 2.0f, 0, 0 },
    { 1.5f, 0x76, 0 },
    { 1.5f, 0x76, 0 },
    { 5.0f, 0x30, 0 },
};

ActorData D_80800488_chjigsawdance = {
    /*0x0*/ 0x68,
    /*0x2*/ 0x22C,
    /*0x4*/ 0x60F,
    /*0x6*/ 1,
    /*0x8*/ D_80800460_chjigsawdance,
    /*0xC*/ chjigsawdance_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x4,
    /*0x28*/ chjigsawdance_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chjigsawdance_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chjigsawdance_init(Actor *actor) {
    if (collectable_getSpecialColorIdx_DUPE(actor->unk50, 1) != -1) {
        actor->unk6C_0 = light_createNew();
        collectable_setLightParams(actor->unk50, 1, actor->unk6C_0);
        light_setPosition(actor->unk6C_0, actor->position);
        return;
    }
    actor->unk6C_0 = 0;
}

void chjigsawdance_free(Actor *actor) {
    if (actor->unk6C_0) {
        light_free(actor->unk6C_0);
        actor->unk6C_0 = 0;
    }
}

void chjigsawdance_update(Actor *actor) {
    s32 playerAnimCtrl;
    s32 animCtrl;
    f32 position[3];

    if (actor->unk6C_0) {
        if (actor_getAnimTimer(actor) > 0.85f) {
            light_free(actor->unk6C_0);
            actor->unk6C_0 = 0;
        } else {
            activePlayer_getBodyPointPosition(7, position);
            light_setPosition(actor->unk6C_0, position);
        }
    }
    switch (actor->unk70_10) {
        case 1:
            break;
        case 2:
            player_getCachedCoords(actor->position);
            actor->rotation[1] = activePlayer_getYaw();
            playerAnimCtrl = activePlayer_getAnimCtrl();
            animCtrl = actor_getAnimCtrl(actor);
            anctrl_setSmoothTransition(animCtrl, 0);
            anctrl_setIndex(animCtrl, anctrl_getIndex(playerAnimCtrl));
            anctrl_setStart(animCtrl, anctrl_getAnimTimer(playerAnimCtrl));
            anctrl_setDuration(animCtrl, 1000.0f);
            anctrl_start(animCtrl);
            break;
        case 3:
            playerAnimCtrl = activePlayer_getAnimCtrl();
            animCtrl = actor_getAnimCtrl(actor);
            anctrl_setSmoothTransition(animCtrl, 0);
            anctrl_setStart(animCtrl, anctrl_getAnimTimer(playerAnimCtrl));
            anctrl_setDuration(animCtrl, 1000.0f);
            anctrl_start(animCtrl);
            break;
        case 4:
            player_getCachedCoords(actor->position);
            actor->rotation[1] = activePlayer_getYaw();
            playerAnimCtrl = activePlayer_getAnimCtrl();
            animCtrl = actor_getAnimCtrl(actor);
            anctrl_setSmoothTransition(animCtrl, 0);
            anctrl_setStart(animCtrl, anctrl_getAnimTimer(playerAnimCtrl));
            anctrl_setDuration(animCtrl, 1000.0f);
            anctrl_start(animCtrl);
            break;
    }
}

void chjigsawdance_setDuration(u8 *arg0, s32 arg1) {
    *(f32 *)(arg0 + 0x50) = arg1;
}

void chjigsawdance_setState(Actor *actor, s32 arg1) {
    s32 animCtrl;

    switch (arg1) {
        case 3:
            if (actor->unk70_10 == 1) {
                func_80101FDC(actor, 2);
                anctrl_setPlaybackType(actor_getAnimCtrl(actor), 1);
            }
            break;
        case 2:
            func_80101FDC(actor, 3);
            break;
        case 1:
            func_80101FDC(actor, 4);
            break;
        case 4:
            player_getCachedCoords(actor->position);
            actor->rotation[1] = activePlayer_getYaw();
            animCtrl = actor_getAnimCtrl(actor);
            anctrl_setSmoothTransition(animCtrl, 0);
            anctrl_setStart(animCtrl, anctrl_getAnimTimer(activePlayer_getAnimCtrl()));
            anctrl_setDuration(animCtrl, 1000.0f);
            anctrl_start(animCtrl);
            break;
        case 5:
            if (actor->unk6C_0 != 0) {
                light_free((s32)actor->unk6C_0);
                actor->unk6C_0 = 0;
            }
            actorMarker_mark_delete(actor->marker);
            break;
    }
}

ActorData* chjigsawdance_getActorData()
{
    return &D_80800488_chjigsawdance;
}
