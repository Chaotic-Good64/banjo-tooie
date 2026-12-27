#include "common.h"

typedef struct {
    u8 pad0[0x7A];
    u8 unk7A;
} Struct_lava_fall_arg0;

int character_isUsingWonderwing(s32);
s32 character_tryActorDamageInterrupt(s32, s32, ActorMarker*);

void func_80102EC0(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void *func_80108ED0();
void chlavafall_init(Struct_lava_fall_arg0 *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chlavafall_eventHandler(Actor *this, s32 arg1, s32 arg2);

ActorData D_808000B0_chlavafall = {
    /*0x0*/ 0x309,
    /*0x2*/ 0x502,
    /*0x4*/ 0x946,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ func_80102EC0,
    /*0x10*/ func_80102EC0,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0x1B58,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2,
    /*0x26*/ 0x1400,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chlavafall_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0xC00,
    /*0x40*/ chlavafall_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData* chlavafall_getActorData()
{
    return &D_808000B0_chlavafall;
}

void chlavafall_init(Struct_lava_fall_arg0 *arg0) {
    arg0->unk7A = (u8) ((arg0->unk7A & 0xFF3F) | 0x80);
}

s32 chlavafall_eventHandler(Actor *this, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x3E: {
            ActorMarker *marker = *(ActorMarker **)&arg2;

            if (marker->unk24_22 == 0 && !character_isUsingWonderwing(marker->unk18_5)) {
                character_tryActorDamageInterrupt(marker->unk18_5, 4, this->marker);
                return 1;
            }
            break;
        }
        default:
            return 0;
    }
    return 1;
}
