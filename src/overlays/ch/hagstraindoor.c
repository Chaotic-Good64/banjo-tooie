#include "common.h"

s32 _chdoormake_openToOffset(Actor *, f32, f32, f32, s32, s32);
void _chdoormake_setMotionSpeed(Actor *, f32);
void _chdoormake_entrypoint_6(Actor *, f32);
void _chdoormake_setPreset(Actor *, u32);
void _chdoormake_entrypoint_9(Actor *, s32, s32, s32);

void _chdoor_update(Actor *);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chhagstraindoor_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chhagstraindoor_eventHandler(Actor *actor, ActorEventId event, s32 arg2);

ActorData D_80800150_chhagstraindoor = {
    /*0x0*/ 0x371,
    /*0x2*/ 0x38C,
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
    /*0x34*/ chhagstraindoor_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2C02,
    /*0x40*/ chhagstraindoor_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chhagstraindoor_init(Actor *actor) {
    f32 height;
    height = 0.0f;
    ml_vec3f_clear(actor->position);
    actor_updateMarkerTransform(actor);
    if (actor->unk74_7 == 0x32) {
        height = 180.0f;
    }
    if (_chdoormake_openToOffset(actor, height, 0.0f, 600.0f, 0x21, 0x403) != 0) {
        _chdoormake_entrypoint_6(actor, 4.4f);
        _chdoormake_setMotionSpeed(actor, 3.0f);
        if (actor->unk74_7 == 0x32) {
            _chdoormake_setPreset(actor, 0xD);
            _chdoormake_entrypoint_9(actor, 0, 1, 0x10);
        }
    }
}

s32 _chdoor_eventHandler(Actor *, ActorEventId, s32);
s32 func_80103140(Actor *, u32, u16);
s32 chhagstraindoor_eventHandler(Actor *actor, ActorEventId event, s32 arg2) {
    if (event == 0x95) {
        func_80103140(actor, (actor->unk74_7 == 0x32 ? 0x94F : 0x950) & 0xFFFF, 0);
    }
    return _chdoor_eventHandler(actor, event, arg2);
}

ActorData* chhagstraindoor_getActorData()
{
    return &D_80800150_chhagstraindoor;
}
