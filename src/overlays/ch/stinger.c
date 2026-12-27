#include "ch/stinger.h"

typedef struct {
    s8 unk0;
    u8 pad1[0x13];
    f32 unk14;
    f32 unk18[3];
    f32 unk24;
    u8 unk28;
    u8 pad29[3];
} Struct_chstinger;

s32 func_80109BEC(f32 *, f32, s32, s32 (*)(Actor *, s32), s32, ActorMarker *);
void _sumissilehome_update(Actor *, Struct_chstinger *);
void *actor_getAdditionalMem(Actor *, u32);
void func_80101FDC(Actor *, u32);
void collision_setSource(s32, s32);
void collision_clearSource();
f32 time_getDelta(void);
s32 actor_updateMovement(Actor *, s32);
void actor_getVectorB(f32[3]);
f32 ml_normalizeAngle_f(f32);
void actor_updateMarkerTransform(Actor *);
s32 actor_enableCollision(Actor *);
ActorMarker *actor_findNearestAlongPath(ActorMarker *, f32 *, f32 *, f32);
void actor_mark_delete(Actor *);
f32 ml_vec3f_distance(f32 *, f32 *);
void ml_vec3f_copy(f32 *, f32 *);
f32 rand_fBounded(f32, f32);
s32 graphics_getWeatherEmitter(s32);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
s32 particleEmitter_spawnFromCommands(f32[3], f32[3], f32, s32, s32 *);
void particleEmitter_setVelocityRange(s32, s16, s16, s16, s16, s16, s16);
void particleEmitter_emitN(s32, s32);
void ml_vec3f_getVectorOfMagnitude(f32[3], f32[3], f32);
f32 ml_vec3f_distance_sq(f32 a[3], f32 b[3]);
s32 ml_clipSegmentToCylinder(f32 *, f32 *, f32 *, f32, f32, f32 *, f32 *);
s32 map_hasSectionFlag(s32);
s32 collision_findLineHit(f32[3], f32[3], f32[3], s32);
void ml_getdiff_vec3f(f32[3], f32[3], f32[3]);
void ml_vec3f_set_length(f32 vec[3], f32 target_length);
Actor* actor_spawnWithYaw_f32(u32, f32[3], s32);
s32 actor_disableCollision(Actor*);
void _sumissilehome_init(Actor *, Struct_chstinger *);
void _sumissilehome_setTargetProp(Actor *, Struct_chstinger *, s32);
void _sumissilehome_setExcludedPlayer(Actor *, Struct_chstinger *, s32);
void _sumissilehome_setPlayerHomingEnabled(Actor *, Struct_chstinger *, s32);
void _sumissilehome_findTarget(Actor *, Struct_chstinger *, f32, f32);
void actor_setFlags(Actor*, s32);

void chstinger_spawnParticles(Actor *arg0);
void chstinger_setState(Actor *actor, s32 state);
void chstinger_updateRotation(Actor *actor);
s32 func_80800264_chstinger(Actor *arg0, f32 arg1[3]);
s32 chstinger_hitPlayer(Actor *actor);

void chstinger_update(Actor *actor);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chstinger_free(s32 arg0);
void *func_80108ED0();
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chstinger_eventHandler(Actor *actor, s32 arg1, s32 arg2);

s32 D_808007D0_chstinger[11] = {
    0x001D09E4, 0x0022004C, 0x004C0005, 0x00050027, 0x00000000, 0x03200320, 0x002B004C, 0x004C000E,
    0x000F0028, 0x001BFCE0, 0xFCE00000,
};

s32 D_808007FC_chstinger[18] = {
    0x001D09DC, 0x002CFFD8, 0x0032FFD8, 0x00280064, 0x00280015, 0x00140066, 0x0020F0F0, 0xF0500022,
    0x00800099, 0x014C0199, 0x00161000, 0x00180000, 0x00030000, 0x0000002B, 0x00E60100, 0x00210000,
    0x00000000, 0x011A0000,
};

s32 D_80800844_chstinger[11] = {
    0x001D09E4, 0x00150019, 0x004C0016, 0x10000022, 0x00CC00CC, 0x00070007, 0x00270000, 0x03200000,
    0x0320002B, 0x00260026, 0x00000000,
};

ActorData D_80800870_chstinger = {
    /*0x0*/ 0x27F,
    /*0x2*/ 0x16F,
    /*0x4*/ 0x837,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chstinger_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x4,
    /*0x28*/ chstinger_free,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0x2C,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2000,
    /*0x40*/ chstinger_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chstinger_spawnParticles(Actor *arg0) {
    s32 emitter;
    f32 velocity[3];
    f32 position[3];

    if (arg0->unk7C_12) {
        emitter = graphics_getWeatherEmitter(0x1B);
        emitter = func_800BABB8(emitter, arg0->position, arg0->position, 1.0f, D_808007D0_chstinger);
        ml_vec3f_getVectorOfMagnitude(velocity, (f32 *)((u8 *)arg0 + 0x28), rand_fBounded(-200.0f, -400.0f));
        particleEmitter_setVelocityRange(emitter, velocity[0], velocity[1], velocity[2], velocity[0], velocity[1], velocity[2]);
        particleEmitter_emitN(emitter, 3);
        ml_vec3f_getVectorOfMagnitude(velocity, (f32 *)((u8 *)arg0 + 0x28), -25.0f);
        ml_vec3f_sum(position, arg0->position, velocity);
        particleEmitter_spawnFromCommands(position, NULL, 1.0f, 1, D_80800844_chstinger);
        ml_vec3f_add(position, velocity);
        emitter = graphics_getWeatherEmitter(8);
        func_800BABB8(emitter, position, NULL, 1.0f, D_808007FC_chstinger);
    }
}

void chstinger_setState(Actor *actor, s32 state) {
    Struct_chstinger *mem = actor_getAdditionalMem(actor, 0);

    if (state == actor->unk70_10) {
        return;
    }
    func_80101FDC(actor, state);
    switch (actor->unk70_10) {
        case 2:
            mem->unk28 = 1;
            break;
        case 3:
            collision_setSource(4, actor);
            func_80109BEC(actor->position, 120.0f, 2, NULL, 0, actor->marker);
            collision_clearSource();
            chstinger_spawnParticles(actor);
            break;
    }
}

void chstinger_updateRotation(Actor *actor) {
    f32 result[2];

    ml_getPitchYawFromVector((f32 *)((u8 *)actor + 0x28), result);
    *(f32 *)((u8 *)actor + 0x44) = -result[0];
    *(f32 *)((u8 *)actor + 0x48) = result[1];
}

void chstinger_free(s32 arg0) {}

s32 func_80800264_chstinger(Actor *arg0, f32 arg1[3]) {
    Struct_chstinger *mem;
    f32 *pos;
    s32 best;
    f32 best_dist;
    f32 sp84[3];
    s32 i;
    f32 dist;
    s32 skip;
    s32 pad;
    f32 sp68[3];

    mem = actor_getAdditionalMem(arg0, 0);
    pos = mem->unk18;
    best = -1;
    best_dist = 0.0f;
    skip = mem->unk0;
    for (i = 0; i < character_getMaxCharacters(); i++) {
        if (func_800F6438(i) && i != skip) {
            character_getCoords(i, sp68);
            dist = ml_vec3f_distance_sq(sp68, pos);
            if (best < 0 || dist < best_dist) {
                if (ml_clipSegmentToCylinder(pos, arg0->position, sp68, 55.0f, 120.0f, sp84, sp84)) {
                    best = i;
                    best_dist = dist;
                    ml_vec3f_copy(arg1, sp84);
                }
            }
        }
    }
    return best;
}

s32 chstinger_hitPlayer(Actor *actor) {
    s32 position[3];
    s32 value;
    s8 *mem;

    if (map_hasSectionFlag(0x4000) != 0) {
        value = func_80800264_chstinger(actor, position);
        if (value >= 0) {
            mem = actor_getAdditionalMem(actor, 0);
            character_tryPositionalDamageInterrupt(value, mem[0], 1, 3, position);
            return 1;
        }
    }
    return 0;
}

void chstinger_update(Actor *actor) {
    f32 time;
    f32 delta;
    ActorMarker *hit;
    s32 collision;
    s32 died;
    Struct_chstinger *mem = actor_getAdditionalMem(actor, 0);

    time = mem->unk14;
    delta = time_getDelta();
    switch (actor->unk70_10) {
        case 2:
            if (mem->unk28) {
                mem->unk28 = 0;
                collision = 0;
            } else {
                _sumissilehome_update(actor, mem);
                collision = actor_updateMovement(actor, 0x100004);
            }
            if (collision == 0x20) {
                actor_getVectorB(actor->position);
            }
            chstinger_updateRotation(actor);
            actor->rotation[2] = ml_normalizeAngle_f(actor->rotation[2] + delta * 1200.0f);
            actor_updateMarkerTransform(actor);
            actor_enableCollision(actor);
            collision_setSource(4, actor);
            hit = actor_findNearestAlongPath(actor->marker, mem->unk18, actor->position, 80.0f);
            collision_clearSource();
            actor_disableCollision(actor);
            died = hit != NULL;
            if (collision == 0x20 || died || mem->unk24 > 5000.0f) {
                chstinger_setState(actor, 3);
            }
            if (chstinger_hitPlayer(actor)) {
                chstinger_setState(actor, 3);
            }
            break;
        case 3:
            actor_mark_delete(actor);
            break;
    }
    mem->unk14 = time + delta;
    mem->unk24 += ml_vec3f_distance(actor->position, mem->unk18);
    ml_vec3f_copy(mem->unk18, actor->position);
}

ActorMarker *chstinger_spawn(f32 *arg0, f32 *arg1, f32 *arg2, s32 arg3, s32 arg4) {
    Actor *actor;
    f32 sp40[3];
    f32 sp34[3];
    Struct_chstinger *mem;
    f32 sp24[3];

    ml_vec3f_getVectorOfMagnitude(sp40, arg2, 30.0f);
    ml_vec3f_add(arg0, sp40);
    if (collision_findLineHit(arg1, arg0, sp34, 0x20020)) {
        ml_getdiff_vec3f(sp24, arg1, arg0);
        ml_vec3f_set_length(sp24, 1.0f);
        ml_vec3f_add(arg0, sp24);
    }
    actor = actor_spawnWithYaw_f32(0x16F, arg0, 0);
    mem = actor_getAdditionalMem(actor, 0);
    actor->actorDataf[7] = 0.0f;
    ml_vec3f_copy(&actor->actorDataf[4], arg2);
    chstinger_updateRotation(actor);
    mem->unk24 = 0.0f;
    ml_vec3f_copy(mem->unk18, arg0);
    mem->unk14 = 0.0f;
    actor_disableCollision(actor);
    _sumissilehome_init(actor, mem);
    _sumissilehome_setExcludedPlayer(actor, mem, arg4);
    if (map_hasSectionFlag(0x20)) {
        _sumissilehome_setPlayerHomingEnabled(actor, mem, 1);
    } else {
        _sumissilehome_setTargetProp(actor, mem, -1);
    }
    _sumissilehome_findTarget(actor, mem, 4500.0f, 1200.0f);
    chstinger_setState(actor, 2);
    return actor->marker;
}

s32 chstinger_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x95:
            actor_setFlags(actor, 0x10);
            break;
        default:
            return 0;
    }
    return 1;
}

ActorData* chstinger_getActorData()
{
    return &D_80800870_chstinger;
}
