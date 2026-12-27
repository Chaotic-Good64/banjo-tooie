#include "common.h"

f32 func_80013970(f32);
void camera_addViewOffset(s32, f32, f32);
f32 time_getDelta(void);

void chcamerawibble_updateOffset(Actor *this);

void chcamerawibble_update(Actor *this);
void func_80105834(Actor *);
void func_8010A730(Actor *, GraphicsBuffers *);
void chcamerawibble_init(Actor *this);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);

ActorData D_808000E0_chcamerawibble = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x148,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chcamerawibble_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_8010A730,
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
    /*0x34*/ chcamerawibble_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x602,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData* chcamerawibble_getActorData()
{
    return &D_808000E0_chcamerawibble;
}

void chcamerawibble_init(Actor *this) {
    this->actorDataf[3] = this->unk74_7 * 10.0f;
    this->unk54 = this->scale;
}

void chcamerawibble_update(Actor *this)
{
    chcamerawibble_updateOffset(this);
}

void chcamerawibble_updateOffset(Actor *this) {
    f32 offset;

    offset = this->unk54 * func_80013970(this->unk58);
    camera_addViewOffset(0, offset, -offset);
    this->unk58 += time_getDelta() * this->actorDataf[3];
}
