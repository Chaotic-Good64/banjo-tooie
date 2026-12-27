#include "common.h"

typedef struct {
    s16 position[3];
    u16 fallenFlag;
    u16 dialogId;
} Struct_chiciclebits_icicle;

void ml_vec3f_apply_scale(f32 *, f32);
void ml_vec3s_to_vec3f(f32 *, s16 *);
s32 flag_getValue(s32);
s32 actor_disableCollision(Actor *);
void func_80101FDC(Actor *, u32);
f32 time_getDelta(void);
void particleEmitter_spawnFromCommands(f32 *, f32 *, f32, s32, s32 *);
void _subaddieaudioquick_playSound(Actor *, f32[3], s32 *);
void rumble_playEven(s32, f32, f32);
void _capod_entrypoint_13(ActorMarker *, ActorMarker *, u32, u32);
s32 func_80103140(Actor *, u32, u16);

void chiciclebits_update(Actor *actor);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void *func_80108ED0();
void chiciclebits_init(Actor *this);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chiciclebits_eventHandler(Actor *arg0, s32 arg1, s32 arg2);

ActorData D_808003A0_chiciclebits = {
    /*0x0*/ 0xAF,
    /*0x2*/ 0x41C,
    /*0x4*/ 0x7B1,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chiciclebits_update,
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
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chiciclebits_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0xC00,
    /*0x40*/ chiciclebits_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

Struct_chiciclebits_icicle D_808003E8_chiciclebits[7] = {
    { { 53, 20, -18 }, 493, 0x7B1 },
    { { 53, 21, -14 }, 494, 0x7B2 },
    { { 53, 22, -9 }, 495, 0x7B3 },
    { { 53, 23, -5 }, 496, 0x7B4 },
    { { 53, 24, -1 }, 497, 0x7B5 },
    { { 53, 25, 2 }, 498, 0x7B6 },
    { { 53, 26, 8 }, 499, 0x7B7 },
};

s32 D_80800430_chiciclebits[14] = {
    0x001D09DD, 0x002080FF, 0xC0800016, 0x02080022, 0x019901CC, 0x02800300, 0x00150033, 0x0099002B,
    0x01330166, 0x000B003C, 0x00500014, 0x0000002D, 0x00640096, 0x00000000,
};

s32 D_80800468_chiciclebits[16] = {
    0x001D075E, 0x00160200, 0x002B0133, 0x01660027, 0x00C800C8, 0x01900190, 0x002D015E, 0x01C2001B,
    0xFC18FCE0, 0x00220180, 0x020000C0, 0x01000015, 0x000000CC, 0x000B003C, 0x00500014, 0x00000000,
};

s32 D_808004A8_chiciclebits[4] = { 0x001305B8, 0x000D00F3, 0x010C0018, 0x00020000 };
s32 D_808004B8_chiciclebits[4] = { 0x0013052B, 0x00180002, 0x000D00E6, 0x01190000 };
s32 D_808004C8_chiciclebits[4] = { 0x00130407, 0x0002000D, 0x014C0166, 0x00000000 };

ActorData* chiciclebits_getActorData()
{
    return &D_808003A0_chiciclebits;
}

void chiciclebits_init(Actor *this) {
    s32 index = this->unk74_7 - 0x32;

    ml_vec3s_to_vec3f(this->position, D_808003E8_chiciclebits[index].position);
    ml_vec3f_apply_scale(this->position, 100.0f);
    this->actorData[4] = index;
    this->actorDataf[5] = this->position[1];
    this->actorDataf[7] = 600.0f;
    this->position[1] += 2500.0f;
    if (flag_getValue(D_808003E8_chiciclebits[index].fallenFlag)) {
        this->position[1] = this->actorDataf[5];
        actor_disableCollision(this);
        func_80101FDC(this, 4);
    }
}

void chiciclebits_update(Actor *actor) {
    f32 dt;

    switch (actor->unk70_10) {
        case 1:
            break;
        case 2:
            _subaddieDll_offsetActorVerticalBounds(actor, 8);
            if (timer_reachedZero(&actor->unk58)) {
                particleEmitter_spawnFromCommands(actor->position, actor->position, 1.0f, 6, D_80800430_chiciclebits);
                particleEmitter_spawnFromCommands(actor->position, actor->position, 1.0f, 8, D_80800468_chiciclebits);
                func_80101FDC(actor, 3);
            }
            break;
        case 3:
            dt = time_getDelta();
            actor->position[1] -= actor->actorDataf[7] * dt;
            actor->actorDataf[7] += 2500.0f * dt;
            if (actor->position[1] < actor->actorDataf[5]) {
                actor->position[1] = actor->actorDataf[5];
                actor->actorDataf[7] = 600.0f;
                _subaddieaudioquick_playSound(actor, actor->position, D_808004A8_chiciclebits);
                func_80101FDC(actor, 4);
                func_80103110(actor, 0);
                flag_setValueTrue(D_808003E8_chiciclebits[actor->actorData[4]].fallenFlag);
                rumble_playEven(0, 5.0f, 0.4f);
            }
            break;
    }
}

s32 chiciclebits_eventHandler(Actor *arg0, s32 arg1, s32 arg2) {
    s32 last;

    switch (arg1) {
        case 0x40:
            last = event_sendToActorsOfType(0x41C, 0x43, 0) == 0;
            _subaddieaudioquick_playSound(arg0, NULL, D_808004B8_chiciclebits);
            _subaddieaudioquick_playSound(arg0, NULL, D_808004C8_chiciclebits);
            actor_disableCollision(arg0);
            func_80101FDC(arg0, 2);
            func_80103110(arg0, 1);
            rumble_playEven(0, 3.0f, 0.5f);
            arg0->unk58 = 1.4f;
            if (last) {
                _capod_entrypoint_13(arg0->marker, NULL, 0, 0x11);
            }
            break;
        case 0x43:
            if (arg0->unk70_10 == 1) {
                return 0;
            }
            break;
        case 0x95:
            func_80103140(arg0, D_808003E8_chiciclebits[arg0->actorData[4]].dialogId, arg0->marker->unk16);
            break;
        default:
            return 0;
    }
    return 1;
}
