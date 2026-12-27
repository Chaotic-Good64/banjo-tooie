#include "ch/lagoonentrygate.h"
#include "gameflags.h"

s32 _chdoormake_openAlongYaw(s32, f32, u32, s32);
void _chdoormake_setMotionSpeed(s32, f32);

void gcsfx_playPacked(u32);
s32 timer_reachedZero_dupe(f32 *);
void _chdoor_update(Actor *);
void chlagoonentrygate_update(Actor *);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chlagoonentrygate_init(s32 arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 _chdoor_eventHandler(Actor *, ActorEventId, s32);

ActorData D_80800150_chlagoonentrygate = {
    /*0x0*/ 0xAC,
    /*0x2*/ 0x392,
    /*0x4*/ 0x96E,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chlagoonentrygate_update,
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
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chlagoonentrygate_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2402,
    /*0x40*/ _chdoor_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chlagoonentrygate_init(s32 arg0) {
    s32 flag;

    if (_sujiggy_isWorldDoorAvailable(3)) {
        flag_setValueTrue(FLAG_395_PROGRESS_OPENED_WORLD_JRL);
    }
    if (cheat_isActive(0xB) && !_glcutDll_isCutsceneActive(0x7D)) {
        flag = -1;
        func_80101FDC(arg0, 4);
    } else {
        flag = 0x395;
    }
    _chdoormake_openAlongYaw(arg0, -150.0f, 0, flag);
    _chdoormake_setMotionSpeed(arg0, 0.0f);
}

typedef struct {
    u8 pad0[0x65];
    u8 pad65_7 : 3;
    u8 unk65_4 : 1;
    u8 pad65_0 : 4;
} Struct_chlagoonentrygate_update;

void chlagoonentrygate_update(Actor *actor) {
    if (((u32)*(u16 *)((u8 *)actor + 0x72) >> 10) == 3) {
        if (!actor->unk64_20) {
            gcsfx_playPacked(0x66509D6D);
            *(f32 *)((u8 *)actor + 0x34) = 1.5f;
            ((Struct_chlagoonentrygate_update *)actor)->unk65_4 = 1;
        } else if (timer_reachedZero_dupe((f32 *)((u8 *)actor + 0x34))) {
            gcsfx_playPacked(0x66509CA1);
            *(f32 *)((u8 *)actor + 0x34) = 1.0f;
        }
    }
    _chdoor_update(actor);
}

ActorData* chlagoonentrygate_getActorData()
{
    return &D_80800150_chlagoonentrygate;
}
