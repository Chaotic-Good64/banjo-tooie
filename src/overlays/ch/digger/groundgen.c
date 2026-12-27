#include "ch/digger/groundgen.h"

typedef struct {
    u8 pad0[0x72];
    u16 unk72;
} Struct_digger_groundgen_arg0;

typedef struct {
    u8 pad0[4];
    f32 position[3];
    u8 pad10[0x28];
    f32 unk38;
    u8 pad3C[0x28];
    u32 pad64_21 : 11;
    u32 unk64_20 : 1;
    u32 pad64_0 : 20;
} Struct_chdiggergroundgen_link;

typedef struct {
    s32 link;
    s32 unk4;
    f32 position[3];
} Struct_chdiggergroundgen_mem;

s32 _subaddielink_findMarker(s32 *);
void dustEmitter_spawnPuff(f32 *, s32, s32 *, s32, f32, f32, s32, s32, s32);

void chdiggergroundgen_findLandingPoint(Actor *actor);
void chdiggergroundgen_spawnChild(Actor *this);
void chdiggergroundgen_raiseGround(Actor *actor);

void chdiggergroundgen_update(Struct_digger_groundgen_arg0 *arg0);
void chdiggergroundgen_init(Actor *arg0);
s32 chdiggergroundgen_eventHandler(Actor *actor, s32 event, s16 arg2);

ActorData D_80800500_chdiggergroundgen = {
    /*0x0*/ 0x1A3,
    /*0x2*/ 0x132,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chdiggergroundgen_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x1,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0x14,
    /*0x32*/ 0,
    /*0x34*/ chdiggergroundgen_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ chdiggergroundgen_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80800548_chdiggergroundgen[3] = { 0x001304BE, 0x000D00F3, 0x010C0000 };
s32 D_80800554_chdiggergroundgen[2] = { 0x6E6450E0, 0x00000000 };

ActorData* chdiggergroundgen_getActorData()
{
    return &D_80800500_chdiggergroundgen;
}

void chdiggergroundgen_init(Actor *arg0) {
    _subaddielink_init(actor_getAdditionalMem(arg0, 0));
}

void chdiggergroundgen_update(Struct_digger_groundgen_arg0 *arg0) {
    s32 temp_a0;
    u32 temp_t6;

    temp_a0 = actor_getAdditionalMem(arg0, 0);
    temp_t6 = (u32) arg0->unk72 >> 0xA;
    switch (temp_t6) {                              /* irregular */
    case 1:
        if (_subaddielink_getActor(temp_a0) == 0) {
            chdiggergroundgen_findLandingPoint(arg0);
            return;
        }
        return;
    case 2:
        chdiggergroundgen_raiseGround(arg0);
        break;
    }
}

s32 chdiggergroundgen_eventHandler(Actor *actor, s32 event, s16 arg2) {
    switch (event) {
        case 0x3D:
            chdiggergroundgen_spawnChild(actor);
            break;
        case 0x95:
            _subaddielink_findMarker(actor_getAdditionalMem(actor, 0));
            break;
        default:
            return 0;
    }
    return 1;
}

void chdiggergroundgen_findLandingPoint(Actor *actor) {
    f32 sp94[3];
    f32 angle;
    f32 sp84[3];
    f32 sp78[3];
    f32 sp6C[3];
    f32 distance;
    f32 yaw;
    Struct_chdiggergroundgen_mem *mem = actor_getAdditionalMem(actor, 0);

    yaw = func_8010CD28(actor);
    for (;;) {
        angle = rand_f() * 360.0f;
        if (ml_absBalancedNormalizeAngle_diff_f(angle, yaw) < 30.0f) {
            continue;
        }
        distance = rand_fBounded(300.0f, 500.0f);
        ml_vec3f_copy(sp94, actor->position);
        ml_translateAngleDist(sp94, angle, distance);
        if (gcbound_findPointInRegion(sp94, actor->unk70_25 - 1, 0) != -1) {
            break;
        }
    }
    ml_vec3f_copy(sp84, sp94);
    ml_vec3f_copy(sp78, sp94);
    sp84[1] += 200.0f;
    sp78[1] -= 200.0f;
    mapModel_checkFloorCollision(sp84, sp78, sp6C, actor->unk14);
    sp94[1] = sp78[1];
    ml_vec3f_copy(mem->position, sp94);
    func_80108B04(actor, 0);
    func_80101FDC(actor, 2);
    actor->unk58 = 0.85f;
}

void chdiggergroundgen_spawnChild(Actor *this) {
    s32 *mem;
    Actor *other;

    mem = actor_getAdditionalMem(this, 0);
    other = actor_spawnChild(0x131, &this);
    actor_setScale(other, rand_fBounded(0.8f, 1.2f));
    other->rotation[1] = ml_getYawBetween(this->position, (f32 *)&mem[2]);
    _subaddielink_setMarker(mem, (s32)other->marker);
    _subaddieaudioquick_playSound(this, this->position, D_80800548_chdiggergroundgen);
}

void chdiggergroundgen_raiseGround(Actor *actor) {
    Struct_chdiggergroundgen_mem *mem;
    Struct_chdiggergroundgen_link *link;
    s32 done;
    f32 t;

    mem = actor_getAdditionalMem(actor, 0);
    link = (Struct_chdiggergroundgen_link *)_subaddielink_getActor(mem);
    done = timer_reachedZero(&actor->unk58);
    t = ml_map_f(actor->unk58, 0.0f, 0.85f, 1.0f, 0.0f);
    ml_vec3f_interpolate(link->position, actor->position, mem->position, t);
    link->position[1] += func_8001395C(t * 3.1415927f) * 250.0f;
    activePlayer_pushOutOfCylinder(link->position, 90.0f, actor->position[1] - link->position[1], link->unk38 * 100.0f);
    if (done) {
        dustEmitter_spawnPuff(link->position, 0, D_80800554_chdiggergroundgen, 1, 0.8f, 0.0f, 0x64, 0x96, 0);
        sfxsource_playAtPosition(0x419, 1.0f, 0x6D60, link->position, 1250.0f, 2500.0f);
        link->unk64_20 = TRUE;
        func_80101FDC(actor, 1);
    }
}
