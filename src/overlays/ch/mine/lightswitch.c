#include "ch/minelightswitch.h"
#include "gameflags.h"

s32 _glcutDll_startCutscene(s32, s32);
s32 _chswitch_actor33F_eventHandler(Actor *, ActorEventId, s32);

extern u8 D_8011A248[];
void _chswitch_update(Actor *);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chminelightswitch_init(s32 arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chminelightswitch_eventHandler(Actor *arg0, ActorEventId arg1, s32 arg2);

ActorData D_808000C0_chminelightswitch = {
    /*0x0*/ 0x2C7,
    /*0x2*/ 0x302,
    /*0x4*/ 0x6A7,
    /*0x6*/ 1,
    /*0x8*/ D_8011A248,
    /*0xC*/ _chswitch_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x808,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chminelightswitch_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2C02,
    /*0x40*/ chminelightswitch_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 chminelightswitch_eventHandler(Actor *arg0, ActorEventId arg1, s32 arg2) {
    switch (arg1) {
        case 7:
            if (flag_getValue(FLAG2_673_UNK) == 0) {
                _glcutDll_startCutscene(0xCF, 0x15);
            }
            break;
        case 8:
            if (flag_getValue(FLAG2_673_UNK) != 0) {
                break;
            }
            flag_setValueTrue(FLAG2_673_UNK);
            _glcutDll_startCutscene(0xCF, 0x15);
            break;
        default:
            return _chswitch_actor33F_eventHandler(arg0, arg1, arg2);
    }
    return 1;
}

void chminelightswitch_init(s32 arg0)
{
    _chswitch_initWithAnimation(arg0,FLAG3_9E0_UNK);
}

ActorData* chminelightswitch_getActorData()
{
    return &D_808000C0_chminelightswitch;
}
