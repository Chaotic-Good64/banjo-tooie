#include "common.h"

void actor_getModelBoundingBox(Actor *, f32 *, f32 *);
void particleEmitter_setSizeRange(s32, f32, f32);
void particleEmitter_setVelocityRange(s32, s16, s16, s16, s16, s16, s16);
void _subaddieaudioloop_updateNear(Actor *, s32, s32, s32, s32 *);
s32 timer_reachedZero(f32 *);
s32 actor_enableCollision(Actor *);
int rand_percentChance(f32);
f32 actorMarker_getClosestPoint(s32, f32*);
s32 actor_disableCollision(Actor *);
u32 character_getActiveIndex(void);
s32 func_800F6438(u32);
s32 character_includedInTransformMask(s32, s32);
s32 actor_setCollision(Actor *, s32);
s32 particleEmitter_spawnFromCommands(f32 *, f32 *, f32, s32, s32 *);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
s32 light_createNew(void);
void light_setPosition(s32, f32[3]);
void light_setColors(s32, u32[3]);
void light_setNearFar(s32, f32, f32);
s32 _chlightfader_updateLight(s32, f32, s32);
f32 rand_fBounded(f32, f32);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void ml_vec3f_rotate_yaw(f32[3], f32[3], f32);
void ml_vec3f_add(f32[3], f32[3]);
void ml_getdiff_vec3f(f32[3], f32[3], f32[3]);
void ml_vec3f_set_length(f32 *, f32);
f32 ml_vec3f_distance(f32 *, f32 *);
s32 graphics_getWeatherEmitter(s32);
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
void particleEmitter_emitN(s32, s32);

void chelectricfence_spawnSpark(Actor *actor, f32 *position);
void chelectricfence_emitArc(Actor *actor, f32 *min, f32 *max);

void chelectricfence_update(Actor *actor);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void *func_80108ED0();
void chelectricfence_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chelectricfence_eventHandler(Actor *actor, s32 event, s32 arg2);

ActorData D_808004C0_chelectricfence = {
    /*0x0*/ 0x331,
    /*0x2*/ 0x3D3,
    /*0x4*/ 0x79D,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chelectricfence_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x1770,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0xC00,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chelectricfence_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2000,
    /*0x40*/ chelectricfence_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80800508_chelectricfence[5] = { 0x001305B7, 0x000E00F3, 0x010C0019, 0x00164650, 0x00000000 };

s32 D_8080051C_chelectricfence[15] = {
    0x001D09CD, 0x001BFC18, 0xFCE0002D, 0x012C0190, 0x000E0014, 0x00140016, 0x11000018, 0x00000001,
    0x0A000F00, 0x00220040, 0x00590019, 0x00330015, 0x000000CC, 0x002B0119, 0x014C0000,
};

s32 D_80800558_chelectricfence[13] = {
    0x001D09DD, 0x002D000A, 0x001E000E, 0x00140014, 0x0020C0C0, 0xC0C00016, 0x00080022, 0x00CC0100,
    0x01330166, 0x00150000, 0x0099002B, 0x0119014C, 0x00000000,
};

s32 D_8080058C_chelectricfence[3] = { 0x001304B0, 0x000A014C, 0x00180000 };
u32 D_80800598_chelectricfence[3] = { 224, 224, 255 };

s32 D_808005A4_chelectricfence[12] = {
    0x0034001D, 0x09CD0016, 0x12000018, 0x00000004, 0x1E002300, 0x00220040, 0x00590019, 0x00330015,
    0x001900E6, 0x00010000, 0x00000000, 0x00000000,
};

ActorData* chelectricfence_getActorData()
{
    return &D_808004C0_chelectricfence;
}

void chelectricfence_init(Actor *actor) {
    if (map_getCurrent() == 0x124) {
        actor_disableMarkerCollision(actor);
        actor_disableCollision(actor);
    }
    actor_getModelBoundingBox(actor, actor->actorDataf, &actor->actorDataf[4]);
}

void chelectricfence_update(Actor *actor) {
    if (timer_reachedZero(&actor->unk58)) {
        actor_enableCollision(actor);
    }
    _subaddieaudioloop_updateNear(actor, (s32)actor->position, actor->unk70_10 == 1, -1, D_80800508_chelectricfence);
    if (actor->unk70_10 == 1 && actor->unk7C_12 && rand_percentChance(0.2f)) {
        chelectricfence_emitArc(actor, actor->actorDataf, &actor->actorDataf[4]);
    }
}

s32 chelectricfence_eventHandler(Actor *actor, s32 event, s32 arg2) {
    switch (event) {
        case 0x3F: {
            f32 position[3];
            ActorMarker *marker = *(ActorMarker **)&arg2;

            actorMarker_getClosestPoint(marker, position);
            chelectricfence_spawnSpark(actor, position);
            actor->unk58 = 0.2f;
            actor_disableCollision(actor);
            if (!marker->unk24_22) {
                break;
            }
            break;
        }
        case 0x95:
            actor_setCollision(actor, func_800F6438(character_getActiveIndex()) && !character_includedInTransformMask(character_getActiveIndex(), 0x8000));
            break;
        default:
            return 0;
    }
    return 1;
}

void chelectricfence_spawnSpark(Actor *actor, f32 *position) {
    s32 light;

    particleEmitter_spawnFromCommands(position, position, 1.0f, 3, D_80800558_chelectricfence);
    particleEmitter_spawnFromCommands(position, position, 1.0f, 0xC, D_8080051C_chelectricfence);
    _subaddieaudioquick_playSound(actor, position, D_8080058C_chelectricfence);
    light = light_createNew();
    light_setPosition(light, position);
    light_setColors(light, D_80800598_chelectricfence);
    light_setNearFar(light, 300.0f, 600.0f);
    _chlightfader_updateLight(light, 0.8f, 5);
}

void chelectricfence_emitArc(Actor *actor, f32 *min, f32 *max) {
    f32 start[3];
    f32 end[3];
    f32 velocity[3];
    f32 z;
    s32 emitter;
    f32 scale;

    z = rand_percentChance(0.5f) ? min[2] : max[2];
    ml_vec3f_assign_value(start, rand_fBounded(min[0], max[0]), rand_fBounded(min[1], max[1]), z);
    ml_vec3f_assign_value(end, rand_fBounded(min[0], max[0]), rand_fBounded(min[1], max[1]), z);
    ml_vec3f_rotate_yaw(start, start, actor->rotation[1]);
    ml_vec3f_add(start, actor->position);
    ml_vec3f_rotate_yaw(end, end, actor->rotation[1]);
    ml_vec3f_add(end, actor->position);
    ml_getdiff_vec3f(velocity, end, start);
    ml_vec3f_set_length(velocity, 400.0f);
    scale = ml_vec3f_distance(end, start) / 500.0f;
    emitter = graphics_getWeatherEmitter(0x12);
    func_800BABB8(emitter, start, NULL, 1.8f, D_808005A4_chelectricfence);
    particleEmitter_setVelocityRange(emitter, velocity[0], velocity[1], velocity[2], velocity[0], velocity[1], velocity[2]);
    particleEmitter_setSizeRange(emitter, scale, scale);
    particleEmitter_emitN(emitter, 1);
}
