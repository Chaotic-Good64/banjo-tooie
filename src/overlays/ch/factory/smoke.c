#include "common.h"

s32 timer_reachedZero(f32 *);
f32 rand_fBounded(f32, f32);

void chfactorysmoke_spawnParticles(s32 arg0);

void chfactorysmoke_update(Actor *this);
void func_80105834(Actor *);
void func_8010A730(Actor *, GraphicsBuffers *);
void chfactorysmoke_init(u8 *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);

ActorData D_80800100_chfactorysmoke = {
    /*0x0*/ 0x9D,
    /*0x2*/ 0x3D5,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chfactorysmoke_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfactorysmoke_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x602,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80800148_chfactorysmoke[26] = {
    0x001D09DD, 0x00180000, 0x00000F66, 0x10D40001, 0x00000000, 0x00FA0000, 0x0000015E, 0x002CFFCD,
    0x01C2FFBF, 0x003C0226, 0x0046000B, 0x006D00C4, 0x00000000, 0x001F80C4, 0x94000016, 0x02000027,
    0x000D001A, 0x0031002A, 0x00220240, 0x02B0053A, 0x06750015, 0x000000CC, 0x002A0000, 0x00260180,
    0x01C00000, 0x00000000,
};

ActorData* chfactorysmoke_getActorData()
{
    return &D_80800100_chfactorysmoke;
}

void chfactorysmoke_init(u8 *arg0) {
    *(f32 *)(arg0 + 0x58) = rand_fBounded(0.55f, 0.65f);
}

void chfactorysmoke_update(Actor *this) {
    if (this->unk70_10 == 1 && timer_reachedZero(&this->unk58)) {
        chfactorysmoke_spawnParticles(this);
        this->unk58 = rand_fBounded(0.55f, 0.65f);
    }
}

void chfactorysmoke_spawnParticles(s32 arg0) {
    particleEmitter_spawnFromCommands(arg0 + 4, 0, 0x3F800000, 4, D_80800148_chfactorysmoke);
}
