#include "common.h"

typedef struct {
    s16 map;
    s16 unk2;
    f32 scale;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u8 unkE;
    u8 unkF;
} Struct_chklungodoors_490;

typedef struct {
    s32 unk0;
} Struct_chklungodoors_arg2;

s32 map_getCurrent(void);
void actor_setScale(Actor *, f32);
void actor_setDrawListBit(Actor *, s32);
void func_80103110(Actor *, u32);
s32 chdoormake_openByFlag(Actor *this, s32 arg1, s32 arg2);
s32 _chdoormake_openToOffset(Actor*, f32, f32, f32, s32, s32);
void _chdoormake_setMotionSpeed(Actor *, f32);
void _chdoormake_entrypoint_6(Actor *, f32);
void _chdoormake_setPreset(Actor *, u32);
s32 actor_setCollision(Actor *, s32);
void _chdoor_update(Actor *);
s32 _subaddiefade_getAlpha(Actor *);
s32 _subaddieaudioloop_update(Actor *, f32 *, u32, u32 *);
f32 ml_map_f(f32, f32, f32, f32, f32);
void _subaddieaudioloop_setPitch(Actor *, f32);
s32 timer_reachedZero(f32 *);
s32 actor_enableCollision(Actor *);
s32 func_80103140(Actor*, u32, u16);
s32 actor_disableCollision(Actor*);
f32 actorMarker_getClosestPoint(s32, f32*);
void _chelectricfence_spawnSpark(Actor*, f32*);
s32 _chdoor_eventHandler(Actor*, s32, s32);

void chklungodoors_update(Actor *actor);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void *func_80108ED0();
void chklungodoors_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chklungodoors_eventHandler(Actor *arg0, s32 arg1, Struct_chklungodoors_arg2 arg2);

Struct_chklungodoors_490 D_80800490_chklungodoors[3] = {
    { 321, 500, 1.5f, 0x7AE, 0x7AE, 792, 0, 2 },
    { 347, 500, 1.25f, 0x7AE, 0x7AE, 793, 0, 2 },
    { 350, 350, 1.0f, 0x94D, 0x94C, 794, 1, 11 },
};

ActorData D_808004C0_chklungodoors = {
    /*0x0*/ 0xAC,
    /*0x2*/ 0x41F,
    /*0x4*/ 0x7AE,
    /*0x6*/ 4,
    /*0x8*/ NULL,
    /*0xC*/ chklungodoors_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0xC00,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chklungodoors_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x2C02,
    /*0x40*/ chklungodoors_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800508_chklungodoors = {
    /*0x0*/ 0xAC,
    /*0x2*/ 0x420,
    /*0x4*/ 0x7AE,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chklungodoors_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0xC00,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chklungodoors_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x2C02,
    /*0x40*/ chklungodoors_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

u32 D_80800550_chklungodoors[6] = { 0x001305B7, 0x000100C8, 0x07D0000A, 0x01660016, 0x7D000000, 0x00000000 };

ActorData* chklungodoors_actor41F_getActorData()
{
    return &D_808004C0_chklungodoors;
}

ActorData* chklungodoors_actor420_getActorData()
{
    return &D_80800508_chklungodoors;
}

void chklungodoors_init(Actor *actor) {
    Struct_chklungodoors_490 *entry;
    Struct_chklungodoors_490 *door = NULL;
    s32 i;
    s32 open;

    for (i = 0, entry = D_80800490_chklungodoors; i != 3; i++, entry++) {
        if (map_getCurrent() == entry->map) {
            door = entry;
            actor->actorData[4] = i;
            break;
        }
    }
    actor_setScale(actor, door->scale);
    actor_setDrawListBit(actor, 0);
    if (actor->unk6C_9 == 0x420) {
        if (door->unkE) {
            func_80103110(actor, 1);
            open = _chdoormake_openByFlag(actor, 0xA82A, door->unkC);
        } else {
            open = _chdoormake_openToOffset(actor, 0.0f, 90.0f, door->unk2, 0x122, door->unkC);
        }
        if (open) {
            _chdoormake_setMotionSpeed(actor, 0.7f);
            _chdoormake_entrypoint_6(actor, 2.0f);
            _chdoormake_setPreset(actor, door->unkF);
        }
    } else {
        if (door->unkE) {
            func_80103110(actor, 1);
            open = _chdoormake_openByFlag(actor, 0xA82A, -1);
        } else {
            open = _chdoormake_openToOffset(actor, 0.0f, 90.0f, door->unk2, 0x122, -1);
        }
        if (open) {
            _chdoormake_setMotionSpeed(actor, 0.7f);
            _chdoormake_entrypoint_6(actor, 0.25f);
            _chdoormake_setPreset(actor, door->unkF);
        }
    }
    if (door->unkE) {
        actor->marker->unk24_22 = 0x331;
        func_80103110(actor, 1);
        actor_setCollision(actor, open == 1);
    }
}

void chklungodoors_update(Actor *actor) {
    s32 alpha;

    _chdoor_update(actor);
    if (D_80800490_chklungodoors[actor->actorData[4]].unkE) {
        alpha = _subaddiefade_getAlpha(actor);
        _subaddieaudioloop_update(actor, actor->position, alpha > 0, D_80800550_chklungodoors);
        _subaddieaudioloop_setPitch(actor, ml_map_f(alpha, 0.0f, 255.0f, 0.7f, 1.4f));
        if (actor->unk70_10 == 1 && timer_reachedZero(&actor->actorDataf[5])) {
            actor_enableCollision(actor);
        }
    }
}

s32 chklungodoors_eventHandler(Actor *arg0, s32 arg1, Struct_chklungodoors_arg2 arg2) {
    f32 position[3];
    Struct_chklungodoors_arg2 sp28;

    switch (arg1) {
        case 0x95:
            switch (arg0->unk6C_9) {
                case 0x41F:
                    func_80103140(arg0, D_80800490_chklungodoors[arg0->actorData[4]].unk8, arg0->marker->unk16);
                    break;
                case 0x420:
                    func_80103140(arg0, D_80800490_chklungodoors[arg0->actorData[4]].unkA, arg0->marker->unk16);
                    break;
            }
            break;
        case 7:
            if (D_80800490_chklungodoors[arg0->actorData[4]].unkE) {
                actor_disableCollision(arg0);
            }
            break;
        case 8:
            if (D_80800490_chklungodoors[arg0->actorData[4]].unkE) {
                actor_disableCollision(arg0);
            }
            break;
        case 0x3F:
            sp28 = arg2;
            actorMarker_getClosestPoint(sp28.unk0, position);
            _chelectricfence_spawnSpark(arg0, position);
            arg0->actorDataf[5] = 0.2f;
            actor_disableCollision(arg0);
            return 1;
    }
    return _chdoor_eventHandler(arg0, arg1, arg2.unk0);
}
