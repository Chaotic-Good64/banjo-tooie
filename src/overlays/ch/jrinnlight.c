#include "common.h"
#include "gameflags.h"

typedef struct {
    u8 pad0[0x58];
    void *tmem_raw_ptr;
} Struct_jrinn;

s32 flag_getValue(s32);
s32 light_createNew(void);
void light_setPosition(s32, f32[3]);
void light_setNearFar(s32, f32, f32);
void spawnQueue_bundle_s32_2(s32, u32, u32, u32);
void light_setFlags(s32, s32);

void func_80102EC0(Actor *);
void func_80105834(Actor *);
void func_8010A730(Actor *, GraphicsBuffers *);
void chjrinnlight_free(Struct_jrinn *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chjrinnlight_eventHandler(Actor *this, s32 arg1, s16 arg2);

ActorData D_808000F0_chjrinnlight = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x4BD,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ func_80102EC0,
    /*0x10*/ func_80105834,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x4,
    /*0x28*/ chjrinnlight_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2602,
    /*0x40*/ chjrinnlight_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chjrinnlight_free(Struct_jrinn *arg0) {
    if (arg0->tmem_raw_ptr != NULL) {
        light_free(arg0->tmem_raw_ptr);
        arg0->tmem_raw_ptr = NULL;
    }
}

s32 chjrinnlight_eventHandler(Actor *this, s32 arg1, s16 arg2) {
    switch (arg1) {
        case 0x95:
            if (flag_getValue(FLAG_3A9_PHYSICAL_JRL_SecretWallDestroyed)) {
                *(s32 *)&this->unk58 = light_createNew();
                light_setPosition(*(s32 *)&this->unk58, this->position);
                light_setNearFar(*(s32 *)&this->unk58, 500.0f, 700.0f);
                spawnQueue_bundle_s32_2(*(s32 *)&this->unk58, 0xFF, 0xFF, 0xFF);
                light_setFlags(*(s32 *)&this->unk58, 0xB);
                return 1;
            }
            *(s32 *)&this->unk58 = 0;
            break;
        default:
            return 0;
    }
    return 1;
}

ActorData* chjrinnlight_getActorData()
{
    return &D_808000F0_chjrinnlight;
}
