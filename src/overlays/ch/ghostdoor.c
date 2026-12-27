#include "ch/ghostdoor.h"
#include "gameflags.h"

void _chdoor_update(Actor *);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chghostdoor_actor344_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chghostdoor_actor344_eventHandler(Actor *this, s32 arg1, s32 arg2);
extern u8 D_8011A248[];
void _chswitch_update(Actor *);
void chghostdoor_actor348_init(s32 arg0);
s32 chghostdoor_actor348_eventHandler(Actor *actor, s32 arg1, s32 arg2);

ActorData D_80800220_chghostdoor = {
    /*0x0*/ 0xAC,
    /*0x2*/ 0x344,
    /*0x4*/ 0xFFFF,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ _chdoor_update,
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
    /*0x34*/ chghostdoor_actor344_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x2C02,
    /*0x40*/ chghostdoor_actor344_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800268_chghostdoor = {
    /*0x0*/ 0x343,
    /*0x2*/ 0x348,
    /*0x4*/ 0x86D,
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
    /*0x24*/ 0x4000,
    /*0x26*/ 0x80C,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chghostdoor_actor348_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x2C12,
    /*0x40*/ chghostdoor_actor348_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData* chghostdoor_actor344_getActorData()
{
    return &D_80800220_chghostdoor;
}
ActorData* chghostdoor_actor348_getActorData()
{
    return &D_80800268_chghostdoor;
}
typedef struct {
    u8 pad0[0x76];
    u16 unk76_7 : 9;
    u16 unk76_0 : 7;
} Struct_chghostdoor_F4;

s32 _chdoormake_openToOffset(Actor *, f32, f32, f32, s32, s32);
void _chdoormake_setMotionSpeed(Actor *, f32);
void _chdoormake_entrypoint_6(Actor *, f32);
void _chdoormake_setPreset(Actor *, u32);
void ml_vec3f_clear(f32 *);
void actor_updateMarkerTransform(Actor *);
s32 flag_getValue(GameFlag);
void actor_mark_delete(Actor *);

void chghostdoor_actor344_init(Actor *actor) {
    f32 rotation = actor->rotation[1];
    s32 offsetDoor = 0;

    if (((Struct_chghostdoor_F4 *)actor)->unk76_7 == 0x32) {
        offsetDoor = 1;
        rotation += 180.0f;
    }
    ml_vec3f_clear(actor->position);
    actor_updateMarkerTransform(actor);
    if (_chdoormake_openToOffset(actor, rotation, 0.0f, 650.0f, 0x20, 0x96)) {
        _chdoormake_setMotionSpeed(actor, 3.5f);
        _chdoormake_entrypoint_6(actor, 2.0f);
        if (offsetDoor != 0) {
            _chdoormake_setPreset(actor, 0xF);
        }
    }
    if (flag_getValue(FLAG_096_STATION_UNLOCKED_WW) != 0) {
        actor_mark_delete(actor);
    }
}

s32 func_80103140(Actor *, u16, u16);

s32 chghostdoor_actor344_eventHandler(Actor *this, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x95:
            func_80103140(this, (((Struct_chghostdoor_F4 *)this)->unk76_7 == 0x32) ? 0x782 : 0x783, *(u16 *)((u8 *)this->marker + 0x16));
            break;
        case 0x9D:
            actor_mark_delete(this);
            return 1;
    }
    return _chdoor_eventHandler(this, arg1, arg2);
}

void chghostdoor_actor348_init(s32 arg0)
{
    _chswitch_initWithAnimation(arg0,FLAG_096_STATION_UNLOCKED_WW);
    _chswitch_entrypoint_9(arg0);
}

void _capod_entrypoint_13(ActorMarker*, ActorMarker*, u32, u32);
s32 _chswitch_actor33F_eventHandler(Actor*, s32, s32);
s32 event_sendToActorsOfType(s32 propId, ActorEventId eventId, s32);

s32 chghostdoor_actor348_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 7:
            _capod_entrypoint_13(actor->marker, NULL, 5, 0x10);
            event_sendToActorsOfType(0x344, 7, 0);
            break;
        default:
            return _chswitch_actor33F_eventHandler(actor, arg1, arg2);
    }
    return 1;
}
