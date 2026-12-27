#include "common.h"

s32 _chdoormake_openToOffset(Actor *, f32, f32, f32, s32, s32);
void _chdoormake_setMotionSpeed(Actor *, f32);
void _chdoormake_setPreset(Actor *, u32);
void actor_setDrawListBit(Actor *, s32);

extern ActorData D_80800140_chfactoryliftdoor;
ActorData* chfactoryliftdoor_actor3B8_getActorData()
{
    return &D_80800140_chfactoryliftdoor;
}
extern ActorData D_80800188_chfactoryliftdoor;
ActorData* chfactoryliftdoor_actor3B9_getActorData()
{
    return &D_80800188_chfactoryliftdoor;
}
void chfactoryliftdoor_init(Actor *actor) {
    s32 index = (actor->unk74_7 + 0xC);

    if (_chdoormake_openToOffset(actor, 0, 90.0f, 300.0f, 1, index)) {
        _chdoormake_setMotionSpeed(actor, 1.5f);
        _chdoormake_setPreset(actor, 4);
    }
    actor_setDrawListBit(actor, 0);
}

void actor_setFlags(Actor*, s32);
void actor_updateShadowFromFloor(Actor*);
s32 actor_disableCollision(Actor*);

typedef struct {
    u8 pad0[0x76];
    u16 unk76;
} Struct_factory_liftdoor_arg0;

void chfactoryliftdoor_initSwitch(Struct_factory_liftdoor_arg0 *arg0) {
    s32 temp_a1;
    s32 sp24;

    temp_a1 = ((u32) arg0->unk76 >> 7) + 0xC;
    sp24 = temp_a1;
    _chswitch_initStateFromFlag(arg0, temp_a1);
    actor_setFlags(arg0, 0x40);
    actor_updateShadowFromFloor(arg0);
    if (flag_getValue(sp24) != 0) {
        actor_disableCollision(arg0);
    }
}

s32 chfactoryliftdoor_updateSwitchEvent(Actor *arg0, s32 arg1, s32 arg2) {
    if (arg1 != 7) {
        goto block_5;
    }
    event_sendToActorsOfType(0x3B8, arg1, 0);
    actor_disableCollision(arg0);
    goto block_6;
block_5:
    return 0;
block_6:
    return 1;
}

