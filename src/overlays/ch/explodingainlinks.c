#include "common.h"

void chexplodingchainlinks_update(s32 arg0);
void func_80105834(Actor *);
void chexplodingchainlinks_draw(Actor *actor, GraphicsBuffers *buffers);
void chexplodingchainlinks_init(s32 arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chexplodingchainlinks_eventHandler(Actor *actor, ActorEventId event, volatile s32 arg2);

ActorData D_80800170_chexplodingchainlinks = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x473,
    /*0x4*/ 0x7BC,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chexplodingchainlinks_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chexplodingchainlinks_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x4,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chexplodingchainlinks_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ chexplodingchainlinks_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_808001B8_chexplodingchainlinks[14] = {
    0x001D09E2, 0x00220026, 0x00260019, 0x00190027, 0x000000C8, 0x000000F0, 0x00150000, 0x00CC002B,
    0x014C01B3, 0x002D00FA, 0x0190000E, 0x000A0014, 0x001BFC18, 0xFCE00000,
};

ActorData* chexplodingchainlinks_getActorData()
{
    return &D_80800170_chexplodingchainlinks;
}
void chexplodingchainlinks_init(s32 arg0) 
{
}
void chexplodingchainlinks_update(s32 arg0)
{
    _subaddieDll_offsetActorVerticalBounds(arg0,0xB);
}

void chexplodingchainlinks_draw(Actor *actor, GraphicsBuffers *buffers) {
    f32 rotation[3];

    coords_setTargetRotation(rotation);
    actor->rotation[1] = rotation[1];
    func_80101870(actor, buffers);
}

void event_getVector(f32 *);
void chexplodingchainlinks_spawnParticles(Actor *, f32 *);
void _chexploder_setVelocityRange(Actor *, f32, f32);
s32 chexplodingchainlinks_eventHandler(Actor *actor, ActorEventId event, volatile s32 arg2) {
    f32 position[3];
    switch (event) {
    case 5:
        event_getVector(position);
        chexplodingchainlinks_spawnParticles(actor, position);
        _chexploder_queueAtPosition(actor, position, 8);
        break;
    case 0x90:
        _chexploder_setVelocityRange(actorList_getFromMarker(event_getPointerArg()), 300.0f, 400.0f);
        break;
    default:
        return 0;
    }
    return 1;
}

void particleEmitter_spawnFromCommands(f32 *, f32 *, f32, s32, s32 *);

void chexplodingchainlinks_spawnParticles(Actor *actor, f32 *src) {
    f32 position[3];

    ml_vec3f_copy(position, actor->position);
    position[1] = src[1];
    particleEmitter_spawnFromCommands(position, position, 0.8f, 4, D_808001B8_chexplodingchainlinks);
}
