#include "ch/crusher.h"
#include "gameflags.h"

typedef struct {
    u8 pad0[0x7C];
    u32 pad7C_13 : 19;
    u32 unk7C_12 : 1;
    u32 pad7C_0 : 12;
} Struct_chcrusher;

typedef struct {
    u8 pad0[0x6C];
    u32 pad6C_9 : 23;
    u32 unk6C_0 : 9;
    u8 pad70[6];
    u16 unk76_7 : 9;
    u16 pad76_0 : 7;
} Struct_chcrusher_5C8;

typedef struct {
    f32 v[3];
} Struct_chcrusher_734;

typedef struct {
    u8 pad0[0x76];
    u16 unk76_7 : 9;
    u16 pad76_0 : 7;
} Struct_chcrusher_838;

Actor *actor_spawnWithYaw_f32(u32, f32 *, s32);
void activePlayer_getBodyPointPosition(s32, f32 *);
s32 activePlayer_canReadInput(void);
void func_80090494(s32, f32 *);
void player_getCachedCoords(f32 *);
void func_80101FDC(Actor *, u32);
s32 actor_isAnimAt(Actor *, f32);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
s32 func_800E1610(s32, f32, f32, f32 *);
void rumble_playEven(s32, f32, f32);
s32 _subaddieaudioloop_update(Actor *, f32 *, u32, u32 *);
void activePlayer_checkInterrupt(s32);
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
void actor_setAnimTimer(Actor *, f32);
void activePlayer_pushOutOfBox(f32 *, f32 *);
f32 time_getDelta(void);
s32 activePlayer_isStable(void);
void activePlayer_setPendingCoords(f32[3]);
void actor_setAnimDuration(Actor*, f32);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);

void chcrusher_spawnSteam(Actor *actor);
void chcrusher_checkPlayerUnderCrusher(Actor *actor);
void chcrusher_pushPlayerOut(Actor *actor);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chcrusher_Anim;

void chcrusher_actor17A_update(Actor *actor);
void func_80105834(Actor *);
void chcrusher_actor17A_draw(Actor *this, s32 arg1);
void chcrusher_actor17A_free(s32 arg0);
void chcrusher_actor17A_init(Actor *this);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chcrusher_actor17A_eventHandler(Actor *actor, s32 arg1, s32 arg2);
void chcrusher_actor17C_update(Actor *this);
void func_80101870(Actor *, GraphicsBuffers *);
void *func_80108ED0();
void chcrusher_actor17C_init(Actor *this);
s32 chcrusher_actor17C_eventHandler(Actor *actor, s32 arg1, s32 arg2);
void chcrusher_actor17B_update(Actor *arg0);
void chcrusher_actor17B_free(s32 arg0);
void chcrusher_actor17B_init(s32 arg0);
void _chswitch_updateTimedState(Actor *);
void *_chswitch_getContactCallbacks();
void chcrusher_actor17D_init(s32 arg0);

s32 D_80800B30_chcrusher[6] = { 0x001304CE, 0x000D00E6, 0x01330016, 0x7D000001, 0x01F41388, 0x00000000 };

f32 D_80800B48_chcrusher[3][4] = {
    { 0.5f, 1.0f, 2.0f, 1.0f },
    { 2.0f, 2.0f, 2.0f, 2.0f },
    { 1.0f, 2.0f, 0.5f, 2.0f },
};

Struct_chcrusher_Anim D_80800B78_chcrusher[4] = {
    { 0.0f, 0, 0 },
    { 10000000.0f, 0x87, 0 },
    { 0.8f, 0x87, 0 },
    { 10000000.0f, 0x87, 0 },
};

ActorData D_80800B98_chcrusher = {
    /*0x0*/ 0x25E,
    /*0x2*/ 0x17A,
    /*0x4*/ 0x683,
    /*0x6*/ 1,
    /*0x8*/ D_80800B78_chcrusher,
    /*0xC*/ chcrusher_actor17A_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chcrusher_actor17A_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x1008,
    /*0x26*/ 0xE,
    /*0x28*/ chcrusher_actor17A_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chcrusher_actor17A_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8001,
    /*0x3E*/ 0x2,
    /*0x40*/ chcrusher_actor17A_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

u32 D_80800BE0_chcrusher[4] = { 0x001304DC, 0x00164E20, 0x000101F4, 0x13880000 };

s32 D_80800BF0_chcrusher[20] = {
    0x0A10001D, 0x09DD0019, 0x00000007, 0x000AFFFB, 0xFFFB0050, 0x00050005, 0x0000002C, 0xFFE2FFFB,
    0x00C8001E, 0x00050190, 0x001B0005, 0x000A0022, 0x00000033, 0x00B30180, 0x002A000C, 0x00190040,
    0x00800015, 0x000000D9, 0x64020028, 0x00730000,
};

ActorData D_80800C40_chcrusher = {
    /*0x0*/ 0x260,
    /*0x2*/ 0x17C,
    /*0x4*/ 0x686,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chcrusher_actor17C_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x88,
    /*0x26*/ 0x404,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chcrusher_actor17C_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0,
    /*0x3E*/ 0,
    /*0x40*/ chcrusher_actor17C_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

Struct_chcrusher_734 D_80800C88_chcrusher = { { -2300.0f, -50.0f, -675.0f } };
Struct_chcrusher_734 D_80800C94_chcrusher = { { -2245.0f, 720.0f, -50.0f } };
u32 D_80800CA0_chcrusher[4] = { 0x001304CB, 0x00167D00, 0x000101F4, 0x13880000 };

Struct_chcrusher_Anim D_80800CB0_chcrusher[3] = {
    { 0.0f, 0, 0 },
    { 10000000.0f, 0x8D, 0 },
    { 9.428572f, 0x8D, 0 },
};

ActorData D_80800CC8_chcrusher = {
    /*0x0*/ 0x25F,
    /*0x2*/ 0x17B,
    /*0x4*/ 0x684,
    /*0x6*/ 1,
    /*0x8*/ D_80800CB0_chcrusher,
    /*0xC*/ chcrusher_actor17B_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x8,
    /*0x26*/ 0x404,
    /*0x28*/ chcrusher_actor17B_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chcrusher_actor17B_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8080,
    /*0x3E*/ 0x2,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

u32 D_80800D10_chcrusher[4] = { 0x001304CD, 0x00164650, 0x000101F4, 0x13880000 };

ActorData D_80800D20_chcrusher = {
    /*0x0*/ 0x8,
    /*0x2*/ 0x17D,
    /*0x4*/ 0x685,
    /*0x6*/ 1,
    /*0x8*/ (void *)0x8011A298,
    /*0xC*/ _chswitch_updateTimedState,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x1008,
    /*0x26*/ 0x80C,
    /*0x28*/ NULL,
    /*0x2C*/ _chswitch_getContactCallbacks,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chcrusher_actor17D_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8001,
    /*0x3E*/ 0x800,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800D68_chcrusher = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x386,
    /*0x4*/ 0x6AC,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ NULL,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2,
    /*0x26*/ 0x4,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x802,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 chcrusher_actor17A_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    f32 position[3];

    switch (arg1) {
        case 0x49:
            position[0] = actor->position[0];
            position[2] = actor->position[2];
            position[1] = 0.0f;
            actor_spawnWithYaw_f32(0x386, position, -0x5A);
            break;
        default:
            return 0;
    }
    return 1;
}

ActorData* chcrusher_actor17A_getActorData()
{
    return &D_80800B98_chcrusher;
}

void chcrusher_actor17A_draw(Actor *this, s32 arg1) {
    func_80101870(this, arg1);
    if (((Struct_chcrusher *)this)->unk7C_12) {
        refPoints_getPosition(refPoints_getBuffer(), 6, (u8 *)this + 0x18);
        refPoints_getPosition(refPoints_getBuffer(), 4, (u8 *)this + 0x28);
    }
}

void chcrusher_actor17A_update(Actor *actor) {
    switch (actor->unk70_10) {
        case 1:
            if (!flag_getValue(FLAG_4FB_UNK)) {
                func_80101FDC(actor, 3);
            }
            break;
        case 2:
            if (actor->unk7C_12 && actor_isAnimAt(actor, 0.75f)) {
                chcrusher_spawnSteam(actor);
            }
            if (actor_isAnimAt(actor, 0.9f)) {
                _subaddieaudioquick_playSound(actor, actor->position, D_80800B30_chcrusher);
                func_800E1610(2, 80.0f, 0.85f, actor->position);
                rumble_playEven(0, 2.5f, 0.25f);
            }
            if (actor_isAnimAt(actor, 0.48f)) {
                if (flag_getValue(FLAG_4FB_UNK)) {
                    func_80101FDC(actor, 1);
                } else {
                    func_80101FDC(actor, 3);
                    actor->unk58 = 0.0f;
                }
            }
            break;
        case 3:
            actor->unk64_20 = FALSE;
            actor->unk58 += time_getDelta();
            if (D_80800B48_chcrusher[actor->unk6C_0][(s32)actor->actorDataf[7]] <= actor->unk58) {
                if ((s32)actor->actorDataf[7] < 3) {
                    actor->actorDataf[7] += 1.0f;
                } else {
                    actor->actorDataf[7] = 0.0f;
                }
                if (flag_getValue(FLAG_4FB_UNK)) {
                    func_80101FDC(actor, 1);
                } else {
                    func_80101FDC(actor, 2);
                }
            }
            break;
    }
    if (actor->unk7C_12 && !actor->unk64_20 && actor->unk70_10 == 2) {
        chcrusher_checkPlayerUnderCrusher(actor);
    }
    if (actor->unk7C_12) {
        chcrusher_pushPlayerOut(actor);
    }
    _subaddieaudioloop_update(actor, actor->position, actor->actorDataf[3] > 0.0f, D_80800BE0_chcrusher);
    if (actor->actorDataf[3] > 0.0f) {
        actor->actorDataf[3] -= time_getDelta();
    }
}

void chcrusher_spawnSteam(Actor *actor) {
    func_800BABB8(0, &actor->actorDataf[4], NULL, 1.0f, D_80800BF0_chcrusher);
    actor->actorDataf[3] = 0.3f;
}

void chcrusher_checkPlayerUnderCrusher(Actor *actor) {
    f32 max[3];
    f32 min[3];
    f32 width;
    f32 depth;
    f32 position[3];

    width = actor->position[0] - actor->actorDataf[0];
    depth = actor->actorDataf[2] - actor->position[2];
    width += 25.0f;
    depth += 25.0f;
    activePlayer_getBodyPointPosition(5, position);
    max[0] = actor->position[0] + width;
    min[0] = actor->position[0] - width;
    max[1] = actor->actorDataf[1];
    min[1] = actor->actorDataf[1] + 100.0f;
    max[2] = actor->position[2] + depth;
    min[2] = actor->position[2] - depth;
    if (position[2] < max[2] && actor->actorDataf[1] < position[1] && position[0] < max[0] && min[0] < position[0]) {
        actor->unk64_20 = TRUE;
        if (activePlayer_canReadInput()) {
            activePlayer_checkInterrupt(0x59);
        }
    }
}

void chcrusher_pushPlayerOut(Actor *actor) {
    f32 min[3];
    f32 max[3];
    f32 width;
    f32 depth;
    f32 position[3];

    width = actor->position[0] - actor->actorDataf[0];
    depth = actor->actorDataf[2] - actor->position[2];
    depth += 25.0f;
    player_getCachedCoords(position);
    min[0] = actor->position[0] - width;
    max[0] = actor->position[0] + width;
    min[1] = actor->actorDataf[1];
    max[1] = actor->actorDataf[1] + 1000.0f;
    min[2] = actor->position[2] - depth;
    max[2] = actor->position[2] + depth;
    activePlayer_pushOutOfBox(min, max);
}

void chcrusher_actor17A_free(s32 arg0) 
{
}

void chcrusher_actor17A_init(Actor *this) {
    switch (((Struct_chcrusher_5C8 *)this)->unk76_7) {
        case 0x32:
            ((Struct_chcrusher_5C8 *)this)->unk6C_0 = 0;
            break;
        case 0x33:
            ((Struct_chcrusher_5C8 *)this)->unk6C_0 = 1;
            break;
        case 0x34:
            ((Struct_chcrusher_5C8 *)this)->unk6C_0 = 2;
            break;
        default:
            ((Struct_chcrusher_5C8 *)this)->unk6C_0 = 0;
            break;
    }
    *(f32 *)((u8 *)this + 0x34) = 0.0f;
    this->position[2] = -365.0f;
    this->position[1] = 10.0f;
    func_80101FDC(this, 1);
    actor_setAnimTimer(this, 0.48f);
}

s32 chcrusher_actor17C_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    if (arg1 == 0x3E) {
        if (actor->unk70_10 == 2) {
            player_getCachedCoords(actor->actorDataf);
            if (actor->actorDataf[2] < -50.0f) {
                actor->actorDataf[0] -= 50.0f;
                func_80090494(6, actor->actorDataf);
            }
        }
    } else {
        return 0;
    }
    return 1;
}

ActorData* chcrusher_actor17C_getActorData()
{
    return &D_80800C40_chcrusher;
}

void chcrusher_actor17C_update(Actor *this) {
    s32 v = flag_getValue(FLAG_4FB_UNK);
    Struct_chcrusher_734 sp30;
    Struct_chcrusher_734 sp24;

    if (this->unk74_7 == 0x32) {
        _subaddieaudioloop_update(this, this->position, v, D_80800CA0_chcrusher);
        sp30 = D_80800C88_chcrusher;
        sp24 = D_80800C94_chcrusher;
        activePlayer_pushOutOfBox(sp30.v, sp24.v);
    }
    switch (this->unk70_10) {
        case 1:
            if (v) {
                func_80101FDC(this, 2);
            }
            break;
        case 2:
            if (!v) {
                func_80101FDC(this, 1);
            }
            *(f32 *)((u8 *)this + 0x4C) += *(f32 *)((u8 *)this + 0x54);
            break;
    }
}

void chcrusher_actor17C_init(Actor *this) {
    if (((Struct_chcrusher_838 *)this)->unk76_7 != 0x32) {
        *(f32 *)((u8 *)this + 0x54) = time_getDelta() * -240.0f;
        this->position[1] = 350.0f;
        *(f32 *)((u8 *)this + 0x4C) += 22.5f;
        this->position[2] = -635.0f;
    } else {
        *(f32 *)((u8 *)this + 0x54) = time_getDelta() * 240.0f;
        this->position[1] = 100.0f;
        this->position[2] = -660.0f;
    }
    this->position[0] = -2350.0f;
}

ActorData* chcrusher_actor17B_getActorData()
{
    return &D_80800CC8_chcrusher;
}

void chcrusher_actor17B_update(Actor *arg0) {
    s32 sp34;
    f32 sp28[3];

    sp34 = flag_getValue(FLAG_4FB_UNK);
    _subaddieaudioloop_update(arg0, arg0->position, sp34, D_80800D10_chcrusher);
    switch (arg0->unk70_10) {
        case 1:
            if (sp34) {
                func_80101FDC(arg0, 2);
                arg0->unk74_27 = TRUE;
            }
            break;
        case 2:
            if (!sp34) {
                func_80101FDC(arg0, 1);
                arg0->unk74_27 = FALSE;
            }
            player_getCachedCoords(sp28);
            if (activePlayer_isStable() && sp28[0] < 2000.0f && sp28[0] > -2300.0f && sp28[2] < 0.0f) {
                if (flag_getValue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG)) {
                    sp28[0] -= 144.0f * time_getDelta();
                } else {
                    sp28[0] -= 504.0f * time_getDelta();
                }
                activePlayer_setPendingCoords(sp28);
            }
            if (flag_getValue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG)) {
                actor_setAnimDuration(arg0, 33.0f);
            } else {
                actor_setAnimDuration(arg0, 9.428572f);
            }
            break;
    }
}

void chcrusher_actor17B_init(s32 arg0) {
    ml_vec3f_assign_value(arg0 + 4, 0.0f, -10.0f, 0.0f);
}

void chcrusher_actor17B_free(s32 arg0) 
{
}

void chcrusher_actor17D_init(s32 arg0)
{
    _chswitch_initStateFromFlag(arg0,FLAG_4FB_UNK);
}

ActorData* chcrusher_actor17D_getActorData()
{
    return &D_80800D20_chcrusher;
}

ActorData* chcrusher_actor386_getActorData()
{
    return &D_80800D68_chcrusher;
}
