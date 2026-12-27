#include "ch/digger/bossinterior.h"

typedef struct {
    f32 position[3];
    f32 unkC;
    f32 rotation;
    f32 scale;
} Struct_bossinterior_marker;

s32 _subaddiemarker_findPoints(Actor *, s32, s32, f32 *, s32);

Actor *chdiggerbossinterior_spawnChild(Actor *this, s32 arg1);

void chdiggerbossinterior_update(Actor* arg0);
void chdiggerbossinterior_init(Actor* arg0);
s32 chdiggerbossinterior_eventHandler(Actor* arg0, s32 arg1, s32 arg2);

ActorData D_80800230_chdiggerbossinterior = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x4F7,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chdiggerbossinterior_update,
    /*0x10*/ func_80102EC0,
    /*0x14*/ func_80101870,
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
    /*0x34*/ chdiggerbossinterior_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x402,
    /*0x40*/ chdiggerbossinterior_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

u32 D_80800278_chdiggerbossinterior[6] = { 0x001305F0, 0x000E00E6, 0x01000066, 0x00180014, 0x00020000, 0x00000000 };

ActorData* chdiggerbossinterior_getActorData()
{
    return &D_80800230_chdiggerbossinterior;
}

void chdiggerbossinterior_init(Actor* arg0) 
{
    func_800FE850();
}

void chdiggerbossinterior_update(Actor* arg0)
{
    Actor* var_a0;
    s32 sp30;

    hud_setItemValue(0x10BU, 2 - flag_countSet(FLAG3_A4F_UNK, 2), 0U);
    _subaddieaudioloop_update(arg0, NULL, 1U, D_80800278_chdiggerbossinterior);
    if ((arg0->unk70_10) == 2)
    {
        if (arg0->unk79_4-- == 0)
        {
            var_a0 = _subaddiefind_findActorByPropId(0x131, &sp30);
            while (var_a0 != NULL)
            {
                _sucoaster_setFlag(var_a0);
                var_a0 = _subaddiefind_findNextActorByPropId(0x131, &sp30);
            }
        }
    }
}

s32 chdiggerbossinterior_eventHandler(Actor* arg0, s32 arg1, s32 arg2)
{
    Actor* var_s0;

    switch (arg1)
    {
        case 0x49:
            var_s0 = chdiggerbossinterior_spawnChild(arg0, 0x32);
            if (flag_countSet(FLAG3_A4F_UNK, 2) > 0)
            {
                var_s0 = chdiggerbossinterior_spawnChild(var_s0, 0x33);
            }
            func_80101FDC(var_s0, 2U);
            var_s0->unk79_4 = 1;
            break;
        default:
            return 0;
    }
    return 1;
}

Actor *chdiggerbossinterior_spawnChild(Actor *this, s32 arg1) {
    Struct_bossinterior_marker spawn;
    Actor *actor;

    if (_subaddiemarker_findPoints(this, 0x154, arg1, &spawn, 1)) {
        actor = func_80108528(0x131, spawn.position, (s32)spawn.rotation, &this);
        actor->unk64_20 = TRUE;
        actor->unk74_17 = FALSE;
        actor->unk74_7 = 0x64;
        actor_setScale(actor, spawn.scale);
        func_80108658(actor, 0x20002000, 0, NULL);
    }
    return this;
}
