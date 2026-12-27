#include "common.h"
#include "gameflags.h"

extern u8 D_8011A270[];
void _chswitch_update(Actor *);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chwitchyshockpadswitch_init(Actor *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chwitchyshockpadswitch_eventHandler(Actor *this, s32 arg1, s32 arg2);

ActorData D_80800170_chwitchyshockpadswitch = {
    /*0x0*/ 0x343,
    /*0x2*/ 0x4E7,
    /*0x4*/ 0x752,
    /*0x6*/ 1,
    /*0x8*/ D_8011A270,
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
    /*0x34*/ chwitchyshockpadswitch_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2C02,
    /*0x40*/ chwitchyshockpadswitch_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData* chwitchyshockpadswitch_getActorData()
{
    return &D_80800170_chwitchyshockpadswitch;
}
s32 _subaddiemarker_findPoints(Actor *, s32, s32, f32 *, s32);
void actor_mark_delete(Actor *);
void ml_vec3f_copy(f32 *, f32 *);
s32 _chswitch_initWithAnimation(Actor *, enum flag_e);
void _chswitch_entrypoint_9(Actor *);
s32 func_80108B04(Actor *, s32);

typedef struct { f32 position[3]; u32 pad; f32 value; } Struct_chwitchyshockpadswitch_point;

void chwitchyshockpadswitch_init(Actor *arg0) {
    s32 pad27;
    Struct_chwitchyshockpadswitch_point position;

    if (_subaddiemarker_findPoints(arg0, 0x4E8, 0x32, position.position, 1) == 0) {
        actor_mark_delete(arg0);
        return;
    }
    ml_vec3f_copy(arg0->actorDataf, position.position);
    arg0->actorDataf[3] = position.value;
    if (_chswitch_initWithAnimation(arg0, FLAG_365_UNK)) {
        func_80108B04(arg0, 0);
    }
    _chswitch_entrypoint_9(arg0);
}

void _chappearfx_queueSpawn(Actor *, u32, u32, f32);
Actor *func_80108528(s32, f32 *, s32, Actor **);
void _subaddiefade_startFadeIn(Actor *);
s32 _chswitch_actor33F_eventHandler(Actor *, s32, s32);

s32 chwitchyshockpadswitch_eventHandler(Actor *this, s32 arg1, s32 arg2) {
    Actor *v;

    switch (arg1) {
        case 7:
            func_80108B04(this, 1);
            _capod_entrypoint_13(this->marker, NULL, 0x8B, 0x10);
            break;
        case 0x3D:
            v = func_80108528(0x210, (f32 *)((u8 *)this + 0x18), (s32)*(f32 *)((u8 *)this + 0x24), &this);
            if (arg2) {
                _subaddiefade_startFadeIn(v);
                _chappearfx_queueSpawn(v, 0x22, 1, 1.0f);
            }
            break;
        default:
            return _chswitch_actor33F_eventHandler(this, arg1, arg2);
    }
    return 1;
}
