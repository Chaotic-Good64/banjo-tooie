#include "common.h"
#include "gameflags.h"

s32 _chdoormake_openToOffset(void *, s32, s32, f32, s32, s32);
s32 _chdoormake_setMotionSpeed(void *, s32);
s32 _chdoormake_entrypoint_6(void *, s32);
s32 _chdoormake_setPreset(void *, s32);
s32 _chdoormake_entrypoint_9(void *, s32, s32, s32);
f32 actor_getModelHeight();

void chplatuegrill_initDoor(u8 *arg0)
{
  _chdoormake_openToOffset(arg0, *((s32 *) (((s8 *) arg0) + 0x48)), 0x42B40000, actor_getModelHeight() * 1.1f, 1, 0x3EA);
  _chdoormake_setMotionSpeed(arg0, 0x40000000);
  _chdoormake_entrypoint_6(arg0, 0x40800000);
  _chdoormake_setPreset(arg0, 2);
  _chdoormake_entrypoint_9(arg0, 0, 0x10, 0x10);
}

extern ActorData D_808001D0_chplatuegrill;
ActorData* chplatuegrill_actor518_getActorData()
{
    return &D_808001D0_chplatuegrill;
}

typedef struct {
    u8 pad0[0x58];
    f32 unk58;
} Struct_ch_platuegrill_arg0;

void chplatuegrill_init(Struct_ch_platuegrill_arg0 *arg0) {
    if (flag_getValue(FLAG_3EA_PHYSICAL_IoH_PineGroveDoorOpen) != 0) {
        arg0->unk58 = 0.0f;
        func_80102424(arg0, 2);
    }
}

typedef struct {
    u8 pad0[0x72];
    u16 unk72_10 : 6;
    u16 unk72_0 : 10;
} Struct_chplatuegrill_upd;

void chplatuegrill_update(Actor *this) {
    switch (((Struct_chplatuegrill_upd *)this)->unk72_10) {
        case 3:
            if (actor_isAnimStopped(this)) {
                func_80102424(this, 2);
                event_sendToActorsOfType(0x518, 7, 0);
            }
            break;
        case 2:
            func_80103110(this, 0);
            break;
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chplatuegrill_arg2;

typedef struct {
    u8 pad0[0x72];
    u16 unk72_10 : 6;
    u16 unk72_0 : 10;
} Struct_chplatuegrill;

s32 chplatuegrill_eventHandler(Actor *this, s32 arg1, Struct_chplatuegrill_arg2 arg2) {
    if (arg1 == 0x40) {
        if (((Struct_chplatuegrill *)this)->unk72_10 == 1) {
            func_80103110(this, 1);
            func_80102424(this, 3);
            soundEffect_play(0xE);
        }
        return 1;
    }
    return 0;
}

extern ActorData D_80800238_chplatuegrill;
ActorData* chplatuegrill_actor519_getActorData()
{
    return &D_80800238_chplatuegrill;
}
