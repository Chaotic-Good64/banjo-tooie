#include "ch/factory/linkgrill.h"

s32 _gccubesearch_countPropsBeforeIndex(s32, s32);

void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void *func_80108ED0();
void chfactorylinkgrill_actor3E8_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
void _bsbtrot_ttrotWalk_end(Actor *);
s32 chfactorylinkgrill_actor3E8_eventHandler(Actor *actor, ActorEventId event, volatile s32 arg2);
void _chswitch_update(Actor *);
void chfactorylinkgrill_actor3F1_init(s32 arg0);
void chfactorylinkgrill_actor3F1_eventHandler(s32 actor, s32 event, s32 arg2);
void _chdoor_update(Actor *);
void chfactorylinkgrill_actor3FA_init(s32 arg0);
s32 _chdoor_eventHandler(Actor *, ActorEventId, s32);

s32 D_80800200_chfactorylinkgrill[17] = {
    0x001D09DD, 0x002B0600, 0x08000022, 0x02000280, 0x06000800, 0x00150000, 0x00260019, 0x00000007,
    0x002CFFEC, 0x0014FFEC, 0x00140028, 0x00140020, 0x60606080, 0x000AFFEC, 0xFFCEFFEC, 0x00140032,
    0x00140000,
};

s32 D_80800244_chfactorylinkgrill[3] = { 0x001304A0, 0x00166D60, 0x00000000 };

ActorData D_80800250_chfactorylinkgrill = {
    /*0x0*/ 0x11C,
    /*0x2*/ 0x3E8,
    /*0x4*/ 0x881,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ NULL,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4000,
    /*0x26*/ 0xC00,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfactorylinkgrill_actor3E8_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x2C10,
    /*0x40*/ chfactorylinkgrill_actor3E8_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800298_chfactorylinkgrill = {
    /*0x0*/ 0x343,
    /*0x2*/ 0x3F1,
    /*0x4*/ 0x889,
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
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfactorylinkgrill_actor3F1_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x2C12,
    /*0x40*/ chfactorylinkgrill_actor3F1_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_808002E0_chfactorylinkgrill = {
    /*0x0*/ 0xAC,
    /*0x2*/ 0x3FA,
    /*0x4*/ 0x887,
    /*0x6*/ 1,
    /*0x8*/ (void *)0x8011A220,
    /*0xC*/ _chdoor_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x9C4,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4000,
    /*0x26*/ 0xC00,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfactorylinkgrill_actor3FA_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x2412,
    /*0x40*/ _chdoor_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chfactorylinkgrill_actor3E8_init(Actor *actor) {
    s32 index = _gccubesearch_countPropsBeforeIndex(1000, actor->unk6C_21);
    actor->unk79_4 = index;
    if (flag_getValue(0x1C0 + actor->unk79_4)) {
        actor_mark_delete(actor);
    }
}

void _chskeletonexplode_spawnAtActorPosition(Actor *, f32 *);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
void particleEmitter_spawnFromCommands(f32 *, f32 *, f32, s32, s32 *);

s32 chfactorylinkgrill_actor3E8_eventHandler(Actor *actor, ActorEventId event, volatile s32 arg2) {
    if (event == 0xF) {
        goto delete_actor;
    }
    if (event != 0x40) {
        goto done;
    }
    flag_setValueTrue(0x1C0 + actor->unk79_4);
    _chskeletonexplode_spawnAtActorPosition(actor, actor->position);
    _subaddieaudioquick_playSound(actor, actor->position, D_80800244_chfactorylinkgrill);
    particleEmitter_spawnFromCommands(actor->position, actor->position, 1.0f, 5, D_80800200_chfactorylinkgrill);
    goto handled;
delete_actor:
    actor_mark_delete(actor);
handled:
    return 1;
done:
    return 0;
}

ActorData* chfactorylinkgrill_actor3E8_getActorData()
{
    return &D_80800250_chfactorylinkgrill;
}
void chfactorylinkgrill_actor3F1_init(s32 arg0)
{
    _chswitch_initWithAnimation(arg0,FLAG_1D9_UNK);
    _chswitch_entrypoint_9(arg0);
}

void chfactorylinkgrill_actor3F1_eventHandler(s32 actor, s32 event, s32 arg2) {
    if (event == 7) {
        event_sendToActorsOfType(0x3FA, 7, 0, event);
    }
    _chswitch_actor33F_eventHandler(actor, event, arg2);
}

ActorData* chfactorylinkgrill_actor3F1_getActorData()
{
    return &D_80800298_chfactorylinkgrill;
}
void _chdoormake_openAlongYaw(s32, f32, u32, s32);
void _chdoormake_setMotionSpeed(s32, f32);
void _chdoormake_setPreset(s32, u32);

void chfactorylinkgrill_actor3FA_init(s32 arg0) {
    _chdoormake_openAlongYaw(arg0, -90.0f, 0, 0x1D9);
    _chdoormake_setMotionSpeed(arg0, 1.5f);
    _chdoormake_setPreset(arg0, 2);
}

ActorData* chfactorylinkgrill_actor3FA_getActorData()
{
    return &D_808002E0_chfactorylinkgrill;
}
