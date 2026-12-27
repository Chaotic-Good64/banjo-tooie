#include "common.h"
#include "gameflags.h"

void player_predictPosition(s32, f32 *, f32);
f32 rand_fBounded(f32, f32);
int rand_percentChance(f32);

void chballoonbomb_update(Actor *arg0);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void *func_80108ED0();
void chballoonbomb_init(Actor *);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chballoonbomb_eventHandler(s32 arg0, s32 arg1, s32 arg2);

ActorData D_808004B0_chballoonbomb = {
    /*0x0*/ 0x18F,
    /*0x2*/ 0x13D,
    /*0x4*/ 0x93E,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chballoonbomb_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0x752F,
    /*0x1C*/ 0.8f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x406,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0x4,
    /*0x32*/ 0,
    /*0x34*/ chballoonbomb_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0,
    /*0x3E*/ 0,
    /*0x40*/ chballoonbomb_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_808004F8_chballoonbomb[5] = { 0x00130413, 0x000A00E6, 0x00180001, 0x1F404E20, 0x00000000 };

s32 D_8080050C_chballoonbomb[13] = {
    0x0113001D, 0x09E20016, 0x10000015, 0x000000B3, 0x002B0133, 0x01990022, 0x004C0059, 0x00260033,
    0x000E000A, 0x0014002D, 0x04B005DC, 0x001BFF9C, 0xFF380000,
};

s32 D_80800540_chballoonbomb[15] = {
    0x01130016, 0x10000015, 0x000000CC, 0x002B0133, 0x01990022, 0x01000100, 0x00660099, 0x000E000A,
    0x0014002D, 0x04B005DC, 0x001BFF9C, 0xFF380027, 0x00C800C8, 0x01900190, 0x00000000,
};

s32 D_8080057C_chballoonbomb[9] = {
    0x001D09DD, 0x002B0200, 0x02800022, 0x03000380, 0x08000A00, 0x00150000, 0x00260019, 0x00000007,
    0x00000000,
};

ActorData* chballoonbomb_getActorData()
{
    return &D_808004B0_chballoonbomb;
}
void chballoonbomb_init(Actor *actor) {
    f32 target[4];
    f32 *velocity = actor_getAdditionalMem(actor, 0);
    s32 i;
    f32 scale;

    player_predictPosition(character_getActiveIndex(), target, actor->unk58);
    for (i = 0; i < 3; i++) {
        actor->actorDataf[i + 4] = (target[i] - actor->position[i]) / actor->unk58;
    }
    actor->actorDataf[5] += 250.0f * actor->unk58;
    scale = rand_percentChance(0.5f) ? 1.0f : -1.0f;
    *velocity = rand_fBounded(300.0f, 400.0f) * scale;
}

void chballoonbomb_updateFuse(Actor *, f32, s32);
void chballoonbomb_explode(Actor *);
f32 ml_moveTowards_f(f32, f32, f32);
s32 activePlayer_getControlState(void);
f32 ml_normalizeAngle_f(f32);
f32 time_getDelta(void);

void chballoonbomb_update(Actor *arg0) {
    f32 *sp24;
    f32 sp20;

    sp24 = actor_getAdditionalMem(arg0, 0);
    sp20 = time_getDelta();
    if (arg0->unk64_17) {
        return;
    }
    if (flag_getValue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG)) {
        chballoonbomb_explode(arg0);
        return;
    }
    if (!flag_getValue(FLAG2_641_CUTSCENE_STORAGE_ACTIVE) && !activePlayer_getControlState()) {
        arg0->rotation[1] = ml_normalizeAngle_f(*sp24 * sp20 + arg0->rotation[1]);
        chballoonbomb_updateFuse(arg0, sp20, 1);
        arg0->scale = ml_moveTowards_f(arg0->scale, 1.4f, sp20 * 1.5f);
    }
}

s32 chballoonbomb_eventHandler(s32 arg0, s32 arg1, s32 arg2) {
    if (arg1 == 0x40) {
        chballoonbomb_explode(arg0);
        return 1;
    }
    return 0;
}

s32 particleEmitter_spawnFromCommands(f32 *, f32 *, f32, s32, s32 *);

void chballoonbomb_updateFuse(Actor *actor, f32 arg1, s32 arg2) {
    actor->actorDataf[5] -= 500.0f * time_getDelta();
    if (actor_updateMovement(actor, 0x500007) & 0x20) {
        chballoonbomb_explode(actor);
    }
}

s32 *_fxgenlist_getExplosionCommands(void);
s32 func_800E1610(s32, f32, f32, f32 *);
void rumble_playEven(s32, f32, f32);
void chballoonbomb_spawnExplosionEffects(s32);
void chballoonbomb_explode(Actor *actor) {
    if (actor->unk64_20) return;
    chballoonbomb_spawnExplosionEffects((s32)actor);
    particleEmitter_spawnFromCommands(actor->position, NULL, 1.0f, 1, _fxgenlist_getExplosionCommands());
    func_800C4AF0(actor->position, D_808004F8_chballoonbomb);
    if (actor->unk6C_0 >= 4) {
        func_800E1610(0, 30.0f, 0.9f, actor->position);
        rumble_playEven(0, 2.0f, 0.15f);
    }
    actor->unk64_20 = 1;
    actor_mark_delete(actor);
}

s32 chballoonbomb_spawnBurstParticles(Actor *actor) {
    return particleEmitter_spawnFromCommands(actor->position, actor->position, actor->scale, 8, D_8080050C_chballoonbomb);
}

s32 func_800B53A4(s32);
void func_800BA670(s32, s32);
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
void particleEmitter_emitN(s32, s32);
void chballoonbomb_spawnFragmentParticles(Actor *actor, s32 arg1, s32 count) {
    s32 emitter = func_800B53A4(count);
    func_800BA670(emitter, arg1);
    func_800BABB8(emitter, actor->position, actor->position, actor->scale, D_80800540_chballoonbomb);
    particleEmitter_emitN(emitter, count);
}

s32 chballoonbomb_spawnSmokeParticles(Actor *actor) {
    return particleEmitter_spawnFromCommands(actor->position, NULL, actor->scale, 1, D_8080057C_chballoonbomb);
}

void chballoonbomb_spawnExplosionEffects(s32 arg0) {
    chballoonbomb_spawnFragmentParticles(arg0, 0x93F, 2);
    chballoonbomb_spawnFragmentParticles(arg0, 0x940, 3);
    chballoonbomb_spawnFragmentParticles(arg0, 0x941, 4);
    chballoonbomb_spawnSmokeParticles(arg0);
    chballoonbomb_spawnBurstParticles(arg0);
}
