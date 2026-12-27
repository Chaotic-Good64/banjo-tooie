#include "ch/usefeather.h"

extern s32 _chusefeather_spawn;

void func_800BABA0(s32, f32);
void particleEmitter_setPosition(s32, f32 *);
void ml_translateAngleDist(f32 *, f32, f32);
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
void particleEmitter_setAsset(s32, s32);
f32 time_getDelta(void);
void actor_mark_delete(Actor *);
f32 ml_map_f(f32, f32, f32, f32, f32);
void _subaddiefade_setAlpha(Actor *, s32);
f32 character_getYaw(u32);
f32 rand_f(void);
Actor *actor_spawnWithYaw_f32(u32, f32[3], s32);
void actor_setScale(Actor *, f32);

void chusefeather_update(Actor *actor);
void func_80105834(Actor *);
void _subaddiedraw25d_draw(Actor *, GraphicsBuffers *);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);

s32 D_80800340_chusefeather[9] = {
    0x01100022, 0x003D0033, 0x00020002, 0x002A0000, 0x00000040, 0x00400015, 0x0000004C, 0x00161000,
    0x00000000,
};

ActorData D_80800364_chusefeather = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x26A,
    /*0x4*/ 0x9BE,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chusefeather_update,
    /*0x10*/ func_80105834,
    /*0x14*/ _subaddiedraw25d_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x4,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_808003AC_chusefeather = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x26B,
    /*0x4*/ 0x9BF,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chusefeather_update,
    /*0x10*/ func_80105834,
    /*0x14*/ _subaddiedraw25d_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x4,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chusefeather_update(Actor *actor) {
    s32 emitter;
    s32 alpha;
    f32 position[3];
    s32 i;

    ml_translateAngleDist(actor->position, actor->rotation[1], actor->actorDataf[3]);
    if (actor->actorDataf[1] > -100.0f) {
        actor->actorDataf[1] -= 3.5f;
    }
    if (actor->position[1] > -16000.0f) {
        actor->position[1] += actor->actorDataf[1];
    }
    if (actor->unk58 > 0.5f) {
        for (i = 0; i < 3; i++) {
            position[i] = actor->position[i] + rand_f() * 2.0f * 25.0f - (i == 1 ? 0 : 25);
        }
        emitter = func_800BABB8(0, position, NULL, 1.0f, D_80800340_chusefeather);
        particleEmitter_setAsset(emitter, actor->unk6C_9 == 0x26A ? 0x9E4 : 0x9E2);
        particleEmitter_setPosition(emitter, position);
        func_800BABA0(emitter, 0.25f);
    }
    actor->unk58 -= time_getDelta();
    if (actor->unk58 < 0) {
        actor_mark_delete(actor);
        return;
    }
    alpha = ml_map_f(actor->unk58, 0.0f, 0.3f, 0.0f, 255.0f);
    _subaddiefade_setAlpha(actor, alpha);
    if (alpha == 0) {
        actor_mark_delete(actor);
    }
}

void chusefeather_spawn(s32 arg0, s32 arg1) {
    Actor *feather;
    f32 pos[3];

    character_getCoords(arg0, pos);
    feather = actor_spawnWithYaw_f32(arg1, pos, character_getYaw(arg0) + ((rand_f() > 0.5f) ? 30 : -30));
    actor_setScale(feather, 0.45f);
    feather->actorDataf[3] = 22.0f;
    feather->actorDataf[1] = 48.0f;
    feather->unk58 = 1.2f;
}

void chusefeather_queueSpawn(s32 arg0, s32 arg1) {
    s32 var_a2;

    if (game_isMultiplayer() == 0) {
        if (arg1 == 0) {
            var_a2 = 0x26A;
        } else {
            var_a2 = 0x26B;
        }
        _chbaddiesetup_addCallbackWithTwoArgs(&_chusefeather_spawn, arg0, var_a2);
    }
}

ActorData* chusefeather_actor26A_getActorData()
{
    return &D_80800364_chusefeather;
}

ActorData* chusefeather_actor26B_getActorData()
{
    return &D_808003AC_chusefeather;
}
