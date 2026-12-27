#include "ch/digger/bossshell.h"

void chdiggerbossshell_actor4F3_update(Actor *);
void chdiggerbossshell_spawnImpact(Actor *);
void chdiggerbossshell_spawnLight(s32);
s32 _fxgenlist_getExplosionCommands(void);
void chdiggerbossshell_actor4F3_init(Actor *);
f32 ml_get_dist_horiz_vec3f(f32 *, f32 *);
f32 func_80102D78(Actor *, f32 *);
void ml_getOffsetFromPitchYaw(f32 *, f32, f32, f32);
Actor *chdiggerbossshell_spawnPieces(Actor *);
s32 chdiggerbossshell_actor4F3_eventHandler(Actor *, ActorEventId, s32);
void chdiggerbossshell_actor4F4_update(Actor *arg0);
void chdiggerbossshell_actor4F4_init(u8 *arg0);
s32 chdiggerbossshell_actor4F4_eventHandler(s32 arg0, s32 arg1, s32 arg2);

ActorData D_80800560_chdiggerbossshell = {
    /*0x0*/ 0x1BD,
    /*0x2*/ 0x4F3,
    /*0x4*/ 0x904,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chdiggerbossshell_actor4F3_update,
    /*0x10*/ func_80102EC0,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 8.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x4,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chdiggerbossshell_actor4F3_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8080,
    /*0x3E*/ 0,
    /*0x40*/ chdiggerbossshell_actor4F3_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_808005A8_chdiggerbossshell = {
    /*0x0*/ 0x2AC,
    /*0x2*/ 0x4F4,
    /*0x4*/ 0xFFFF,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chdiggerbossshell_actor4F4_update,
    /*0x10*/ func_80102EC0,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 3.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x4,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chdiggerbossshell_actor4F4_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0,
    /*0x3E*/ 0,
    /*0x40*/ chdiggerbossshell_actor4F4_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_808005F0_chdiggerbossshell[4] = { 0x00130413, 0x000D00F3, 0x010C0018, 0x00000000 };
s32 D_80800600_chdiggerbossshell[3] = { 255, 192, 96 };

s32 D_8080060C_chdiggerbossshell[13] = {
    0x00160004, 0x001D09C9, 0x0020DCDC, 0xDCA00022, 0x00330066, 0x009900CC, 0x002B004C, 0x00800015,
    0x00190099, 0x002D003C, 0x0050000E, 0x000F0014, 0x00000000,
};

ActorData* chdiggerbossshell_actor4F3_getActorData()
{
    return &D_80800560_chdiggerbossshell;
}
ActorData* chdiggerbossshell_actor4F4_getActorData()
{
    return &D_808005A8_chdiggerbossshell;
}
void chdiggerbossshell_actor4F3_init(Actor *actor) {
    f32 distance;
    f32 deltaHeight;
    f32 angle;
    f32 *data;

    data = actor->actorDataf;
    distance = ml_get_dist_horiz_vec3f(actor->position, data);
    deltaHeight = actor->position[1] - actor->actorDataf[1];
    actor->actorDataf[11] = 45.0f;
    angle = func_80102D78(actor, data);
    actor->actorDataf[12] = angle;
    ml_getOffsetFromPitchYaw(&actor->actorDataf[4], actor->actorDataf[11], actor->actorDataf[12], sqrtf((distance * distance * 9800.0f) / (distance + deltaHeight)));
}

void chdiggerbossshell_actor4F3_update(Actor *actor) {
    f32 gravityDelta;
    f32 moveDelta;

    if (actor->unk70_10 != 1) {
        return;
    }
    gravityDelta = time_getDelta();
    _fxegg_spawnSmoke(actor->position, &actor->actorDataf[4], 1.0f);
    moveDelta = time_getDelta();
    ml_vec3f_translate_scale(actor->position, &actor->actorDataf[4], moveDelta);
    if (actor->position[1] < actor->actorDataf[1]) {
        actor->position[1] = actor->actorDataf[1];
        chdiggerbossshell_spawnImpact(actor);
    }
    actor->actorDataf[5] += -9800.0f * gravityDelta;
    ml_getPitchYawFromVector(&actor->actorDataf[4], &actor->rotation[0]);
    actor->rotation[0] += 90.0f;
}

s32 chdiggerbossshell_actor4F3_eventHandler(Actor *actor, ActorEventId event, s32 arg2) {
    switch (event) {
    case 0x40:
        chdiggerbossshell_spawnImpact(actor);
        break;
    case 0x3D:
        actor_mark_delete(chdiggerbossshell_spawnPieces(actor));
        break;
    default:
        return 0;
    }
    return 1;
}

void chdiggerbossshell_spawnImpact(Actor *actor) {
    f32 position[3];
    s32 effect;

    ml_vec3f_copy(position, actor->position);
    position[1] += 50.0f;
    effect = _fxgenlist_getExplosionCommands();
    particleEmitter_spawnFromCommands(position, NULL, 1.4f, 1, (s32 *)effect);
    _subaddieaudioquick_playSound(actor, position, D_808005F0_chdiggerbossshell);
    func_800E1610(0, 20.0f, 0.9f, actor->position);
    rumble_playEven(0, 2.0f, 0.25f);
    position[1] += 50.0f;
    chdiggerbossshell_spawnLight((s32)position);
    actor_disableCollision(actor);
    func_80101FDC(actor, 2);
    func_80108B04(actor, 0);
}

void chdiggerbossshell_spawnLight(s32 arg0) {
    s32 sp1C;
    s32 temp_v0;

    temp_v0 = light_createNew();
    sp1C = temp_v0;
    light_setPosition(temp_v0, arg0);
    light_setColors(sp1C, D_80800600_chdiggerbossshell);
    light_setNearFar(sp1C, 600.0f, 1000.0f);
    _chlightfader_updateLight(sp1C, 1.4f, 5);
}

f32 ml_normalizeAngle_f(f32);
void actor_setScale(Actor *, f32);
f32 func_8010CD28(Actor *);
Actor *func_80108528(s32 id, f32 *pos, s32 arg2, Actor **ref);
s32 func_80103140(Actor *, u16, u16);

Actor *chdiggerbossshell_spawnPieces(Actor *this) {
    Actor *piece;
    s32 i;
    f32 yaw;
    f32 pos[3];

    yaw = func_8010CD28(this) + this->unk54;
    ml_vec3f_copy(pos, this->position);
    if (pos[1] < 7500.0f) {
        pos[1] = 7500.0f;
    }
    pos[1] += 60.0f;
    for (i = 0; i < 4; i++) {
        piece = func_80108528(0x4F4, pos, (s32)yaw, &this);
        actor_setScale(piece, this->scale);
        func_80103140(piece, (u16)(i + 0x905), 0);
        piece->actorDataf[3] = this->actorDataf[3];
        yaw = ml_normalizeAngle_f(yaw + 90.0f);
    }
    return this;
}

void chdiggerbossshell_actor4F4_init(u8 *arg0) {
    *(f32 *)(arg0 + 0x58) = 1.75f;
}

void chdiggerbossshell_freePiece(s32);

void chdiggerbossshell_actor4F4_update(Actor *arg0) {
    if (arg0->unk70_10 == 1) {
        if (actor_updateMovement(arg0, 0x400005) & 0x20) {
            chdiggerbossshell_freePiece((s32) arg0);
        }
        if (timer_reachedZero(&arg0->unk58) != 0) {
            _subaddiefade_startFadeOut(arg0);
        }
    }
}

s32 chdiggerbossshell_actor4F4_eventHandler(s32 arg0, s32 arg1, s32 arg2) {
    if (arg1 == 0x40) {
        chdiggerbossshell_freePiece(arg0);
        goto block_5;
    }
    return 0;
block_5:
    return 1;
}

void chdiggerbossshell_freePiece(s32 arg0) {
    s32 temp_a0;

    temp_a0 = arg0 + 4;
    particleEmitter_spawnFromCommands(temp_a0, temp_a0, 1.0f, 3, D_8080060C_chdiggerbossshell);
    actor_disableCollision(arg0);
    actor_mark_delete(arg0);
}
