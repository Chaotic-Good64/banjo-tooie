#include "common.h"

void _subaddieaudioloop_updateNear(Actor *, f32 *, s32, s32, s32 *);

void chsounder_update(Actor *arg0);
void func_80105834(Actor *);
void func_8010A730(Actor *, GraphicsBuffers *);
void chsounder_free(s32 arg0);
void chsounder_init(s32 arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);

s32 D_808000A0_chsounder[3] = { 0x0013062C, 0x00164650, 0x00000000 };
s32 D_808000AC_chsounder[4] = { 0x0013062C, 0x00162328, 0x00010096, 0x05DC0000 };

ActorData D_808000BC_chsounder = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x175,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chsounder_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0xBB8,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x8,
    /*0x26*/ 0x4,
    /*0x28*/ chsounder_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chsounder_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x202,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chsounder_update(Actor *arg0) {
    switch (arg0->unk74_7) {
        case 0x32:
            _subaddieaudioloop_updateNear(arg0, arg0->position, 1, -1, D_808000A0_chsounder);
            break;
        case 0x33:
            _subaddieaudioloop_updateNear(arg0, arg0->position, 1, -1, D_808000AC_chsounder);
            break;
    }
}

void chsounder_free(s32 arg0) 
{
}
void chsounder_init(s32 arg0) 
{
}
ActorData* chsounder_getActorData()
{
    return &D_808000BC_chsounder;
}
