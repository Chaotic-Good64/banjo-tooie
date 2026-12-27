#include "ch/factory/maindoor.h"
#include "gameflags.h"

void func_80101FDC(Actor *, u32);
f32 actor_getModelHeight(Actor *);

typedef struct {
    u8 pad0[0x76];
    u16 unk76;
} Struct_factory_maindoor_arg0;

void chfactorymaindoor_update(Actor *arg0);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chfactorymaindoor_init(Actor *);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chfactorymaindoor_eventHandler(Actor *arg0, s32 arg1, s32 arg2);
void _chswitch_update(Actor *);
void chfactorymaindoor_actor3F9_init(Struct_factory_maindoor_arg0 *arg0);
s32 chfactorymaindoor_actor3F9_eventHandler(Actor *this, s32 arg1, s32 arg2);
void _chswitch_actor4DA_update(Actor *);
void chfactorymaindoor_actor4DA_init(s32 arg0);
s32 chfactorymaindoor_actor4DA_eventHandler(Actor *self, s32 event, s32 arg2);

s32 D_808004C0_chfactorymaindoor[3] = { 0x001305B0, 0x0018000A, 0x01330000 };
s32 D_808004CC_chfactorymaindoor[2] = { 0x001304C7, 0x00180000 };

ActorData D_808004D4_chfactorymaindoor = {
    /*0x0*/ 0x11D,
    /*0x2*/ 0x3F8,
    /*0x4*/ 0x87C,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chfactorymaindoor_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x1388,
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
    /*0x34*/ chfactorymaindoor_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x2402,
    /*0x40*/ chfactorymaindoor_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_8080051C_chfactorymaindoor = {
    /*0x0*/ 0x11B,
    /*0x2*/ 0x3F9,
    /*0x4*/ 0x7B9,
    /*0x6*/ 1,
    /*0x8*/ (void *)0x8011A220,
    /*0xC*/ _chswitch_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4000,
    /*0x26*/ 0x808,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfactorymaindoor_actor3F9_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x2C12,
    /*0x40*/ chfactorymaindoor_actor3F9_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800564_chfactorymaindoor = {
    /*0x0*/ 0x343,
    /*0x2*/ 0x4DA,
    /*0x4*/ 0x889,
    /*0x6*/ 1,
    /*0x8*/ (void *)0x8011A220,
    /*0xC*/ _chswitch_actor4DA_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4000,
    /*0x26*/ 0x808,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfactorymaindoor_actor4DA_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x2C12,
    /*0x40*/ chfactorymaindoor_actor4DA_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chfactorymaindoor_init(Actor *actor) {
    if (flag_getValue(0x1AB) != 0) {
        func_80101FDC(actor, 3);
        actor->position[1] += actor_getModelHeight(actor) * 0.8f;
    } else {
        actor->unk58 = 8.0f;
    }
    actor->actorDataf[7] = actor->position[1];
}

s32 bs_replaceReturnLocation(s32, s32, s32, s32);
void _capod_entrypoint_13(ActorMarker*, ActorMarker*, u32, u32); 
s32 timer_reachedZero_dupe(f32*);
void _subaddieaudioquick_playSound(Actor*, f32[3], s32*);
void _subaddieaudioloop_freeActorSource(Actor*);
s32 _subaddieaudioloop_update(Actor*, f32*, u32, u32*);
f32 ml_map_f(f32 value, f32 in_min, f32 in_max, f32 out_min, f32 out_max);
void func_80103110(Actor*, u32);


void chfactorymaindoor_update(Actor *arg0) {
    s32 pad;
    f32 sp28;

    switch (arg0->unk70_10) {
        case 1:
            if (flag_getValue(FLAG3_A00_UNK) && flag_getValue(FLAG3_A01_UNK)) {
                bs_replaceReturnLocation(0x102, 2, 0x100, 9);
                func_80101FDC(arg0, 2);
                _capod_entrypoint_13(arg0->marker, arg0->marker, 4, 0x830);
            }
            break;
        case 2:
            if (timer_reachedZero_dupe(&arg0->unk58)) {
                func_80101FDC(arg0, 3);
                _subaddieaudioquick_playSound(arg0, arg0->position, D_808004CC_chfactorymaindoor);
                _subaddieaudioloop_freeActorSource(arg0);
                arg0->position[1] = arg0->actorDataf[7] + actor_getModelHeight(arg0) * 0.8f;
            } else {
                _subaddieaudioloop_update(arg0, arg0->position, 1, D_808004C0_chfactorymaindoor);
                sp28 = actor_getModelHeight(arg0);
                arg0->position[1] = arg0->actorDataf[7] + sp28 * ml_map_f(arg0->unk58, 8.0f, 0.0f, 0.0f, 0.8f);
            }
            break;
        case 3:
            flag_setValueTrue(FLAG_1AB_PHYSICAL_GI_MainEntranceOpen);
            func_80103110(arg0, 0);
            break;
    }
}

f32 ml_map_f(f32, f32, f32, f32, f32);

s32 chfactorymaindoor_eventHandler(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x49:
            if (arg2 == 0x43) {
                func_80101FDC(arg0, 2);
                arg0->unk58 = ml_map_f(0.4f, 0.0f, 1.0f, 8.0f, 0.0f);
                _capod_entrypoint_13(arg0->marker, arg0->marker, 3, 0x2910);
                return 1;
            }
            return 0;
        case 0x95:
            if (map_getCurrent() == 0x101 && arg0->unk70_10 == 2) {
                func_80101FDC(arg0, 2);
                arg0->unk58 = ml_map_f(0.66f, 0.0f, 1.0f, 8.0f, 0.0f);
                _capod_entrypoint_13(arg0->marker, arg0->marker, 0x1D, 0x2810);
            }
            return 1;
        case 0xB:
            if (arg2 == 4 && map_getCurrent() == 0x101) {
                _glcutDll_startCutscene(0x100, 0x43);
                return 3;
            }
            return 3;
    }
    return 0;
}

ActorData* chfactorymaindoor_actor3F8_getActorData()
{
    return &D_808004D4_chfactorymaindoor;
}
void _chswitch_setFlags(Actor*, s32);

void chfactorymaindoor_actor3F9_init(Struct_factory_maindoor_arg0 *arg0) {
    if (((u32) arg0->unk76 >> 7) == 0x32) {
        _chswitch_initWithAnimation(arg0, FLAG3_A01_UNK);
        _chswitch_setFlags(arg0, 0x200);
        return;
    }
    _chswitch_initWithAnimation(arg0, FLAG3_A00_UNK);
    _chswitch_setFlags(arg0, 0x400);
}

typedef struct {
    u8 pad0[0x76];
    u16 unk76_7 : 9;
    u16 unk76_0 : 7;
} Struct_chfactorymaindoor;

s32 chfactorymaindoor_actor3F9_eventHandler(Actor *this, s32 arg1, s32 arg2) {
    if ((arg1 == 0x95) && (((Struct_chfactorymaindoor *)this)->unk76_7 == 0x32)) {
        func_80103140(this, 0x7B8, *(u16 *)((u8 *)this->marker + 0x16));
    }
    return _chswitch_actor33F_eventHandler(this, arg1, arg2);
}

ActorData* chfactorymaindoor_actor3F9_getActorData()
{
    return &D_8080051C_chfactorymaindoor;
}
void chfactorymaindoor_actor4DA_init(s32 arg0)
{
    _chswitch_initFromFlag(arg0,FLAG_188_UNK);
}

s32 chfactorymaindoor_actor4DA_eventHandler(Actor *self, s32 event, s32 arg2) {
    if (event == 7) {
        _glcutDll_startCutscene(0x100, 0x86);
    }
    return _chswitch_handleEvent(self, event, arg2);
}

ActorData* chfactorymaindoor_actor4DA_getActorData()
{
    return &D_80800564_chfactorymaindoor;
}
