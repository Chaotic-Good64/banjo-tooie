#include "common.h"

s32 _chlightfader_updateLight(s32, f32, s32);
void _chlavagargoyle_spawnParticle(s32, s32);
void _chskeletonexplode_setSoundIndex(Actor *, s32);
void _chskeletonexplode_spawnAtPosition(Actor *, f32 *, s32, s32);
void _subaddieaudioloop_setPitch(Actor *, f32);
void _subaddieaudioloop_freeActorSource(Actor *);
s32 _subaddieaudioloop_update(Actor *, f32 *, u32, s32 *);
void _subaddieaudioloop_updateNear(Actor *, f32 *, s32, s32, s32 *);
s32 _subaddiejoy_getButtonFrames(Actor *, s32);
Actor *actorList_getFromMarker(ActorMarker *);
void actorMarker_mark_delete(ActorMarker *);
f32 actor_getAnimTimer(Actor *);
s32 actor_isAnimAt(Actor *, f32);
s32 actor_isAnimStopped(Actor *);
u32 character_getActiveIndex(void);
void character_getCoords(s32, f32 *);
s32 main_getFrameCountBits(s32);
f32 func_80013970(f32);
s32 func_800B53A4(s32);
void particleEmitter_setPositionCallback(s32, void (*)(s32, s32));
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
s32 particleEmitter_spawnFromCommands(f32 *, f32 *, f32, s32, s32 *);
s32 mapModel_moveToCollision(f32 *, f32 *, f32 *, s32, f32);
void sfxsource_playPackedAtPosition(u32, f32 *, u32);
void light_setRange(s32, f32 *);
void light_setFlags(s32, s32);
void light_setEnabled(s32, s32);
void boneList_addRotation(s32, u8, f32, f32, f32, f32);
void ml_getOffsetFromRotation(f32 *, f32 *, f32);
void ml_vec3f_reflect(f32 *, f32 *, f32 *);
void ml_getAnglesBetween(f32 *, f32 *, f32 *);
f32 ml_getYawBetween(f32 *, f32 *);
f32 ml_easeAngle(f32, f32, f32, f32, f32);
s32 character_canReadInput(s32);
void event_setVector(f32 *);
void *event_getPointerArg(void);
void func_80102424(Actor *, s32);
s32 actor_getBoneOverrides(ActorMarker *, u32);
f32 actor_getModelRadius(Actor *);
void actor_updateShadowFromFloor(Actor *);
s32 actor_setStorageState(Actor *, s32);
Actor *func_80108528(s32, f32 *, s32, Actor **);
void func_80108B04(Actor *, u32);
s32 player_getDistanceSqFromActor(Actor *);
s32 player_getDistanceFromActor(Actor *);
void player_pushOutOfActorBody(Actor *, f32 *);
s32 player_isInActorViewAngle(Actor *, f32, f32);
void player_predictBodyPointPosition(s32, f32 *, f32, s32);
s32 light_createNew(void);
void light_setColors(s32, u32 *);
void light_setPosition(s32, f32 *);
f32 ml_balancedNormalizeAngle_f(f32);
f32 ml_clamp_f(f32, f32, f32);
void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
f32 ml_map_f(f32, f32, f32, f32, f32);
f32 ml_normalizeAngle_f(f32);
void ml_vec3f_add(f32 *, f32 *);
void ml_vec3f_assign_value(f32 *, f32, f32, f32);
void ml_vec3f_copy(f32 *, f32 *);
f32 ml_vec3f_distance(f32 *, f32 *);
void ml_vec3f_getVecFromYaw(f32 *, f32, f32);
void ml_vec3f_translate_scale(f32 *, f32 *, f32);
void particleEmitter_emitN(s32, s32);
f32 rand_fBounded(f32, f32);
s32 rand_iBounded(s32, s32);
f32 time_getDelta(void);
s32 timer_reachedValueInc(f32 *, f32);
s32 timer_reachedZero_dupe(f32 *);

typedef struct {
    u32 unk0[3];
} Struct_chlavagargoyle_color;

s32 chlavagargoyle_isVisibleAtRange(Actor *actor);
ActorData *chlavagargoyle_entrypoint_0(void);
void chlavagargoyle_updateLight(Actor *actor, f32 *position);
void chlavagargoyle_spawnParticles(Actor *actor, f32 *position, f32 *arg2);
void chlavagargoyle_spawnParticle(s32 arg0, s32 arg1);
ActorData *chlavagargoyle_getActorData(void);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chlavagargoyle_Anim;

typedef struct {
    s16 unk0;
    s16 unk2;
    u16 Model;
    s16 unk6;
    void *unk8;
    void (*update_func)(Actor* actor);
    void (*unk10_func)(Actor* actor);
    void (*unk14_func)(Actor* arg0, GraphicsBuffers* arg1);
    u16 unk18;
    u16 unk1A;
    f32 unk1C;
    s16 unk20;
    u16 unk22;
 union {
  struct {
   s16 unk24;
   s16 unk26;
  };
  s32 unk24w;
 };
    void (*destroy_func)(Actor* actor);
    void* (*unk2C_func)();
    u16 unk30;
    u16 unk32;
    void (*init_func)(Actor* actor);
 Actor* (*unk38_func)(void* arg0, s32 arg1, void* arg2, s32 arg3, Prop* arg4);
 union {
  struct {
   s16 unk3C;
   s16 unk3E;
  };
  s32 unk3Cw;
 };
    s32 (*eventHandler)(Actor* actor, ActorEventId arg1, s32 arg2);
    void *unk44;
} Struct_chlavagargoyle_ActorData;

void func_80800054_chlavagargoyle(Actor *actor);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void *func_80108ED0();
void chlavagargoyle_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chlavagargoyle_updateEvent(Actor *arg0, s32 arg1, s32 arg2);
void chlavagargoyle_update(Actor *actor);
s32 chlavagargoyle_eventHandler(Actor *arg0, s32 arg1, s32 arg2);

Struct_chlavagargoyle_Anim D_80800CF0_chlavagargoyle[5] = {
    { 0.0f, 0, 0 },
    { 1.0f, 0x434, 68 },
    { 1.0f, 0x434, 10 },
    { 1.0f, 0x434, 68 },
    { 1.0f, 0x434, 68 },
};

s32 D_80800D18_chlavagargoyle[5] = { 0x00020000, 0x00030000, 0x00030003, 0x00040000, 0x00010000 };
s32 D_80800D2C_chlavagargoyle[4] = { 0x001303F1, 0x001661A8, 0x000A0100, 0x00000000 };

s32 D_80800D3C_chlavagargoyle[16] = {
    0x001D09DD, 0x002B0100, 0x02800016, 0x10000022, 0x01800200, 0x04800600, 0x00150000, 0x00260019,
    0x00000007, 0x002D0032, 0x00640020, 0x878787A0, 0x000AFF9C, 0x0019FF9C, 0x0064004B, 0x00640000,
};

Struct_chlavagargoyle_ActorData D_80800D7C_chlavagargoyle = {
    /*0x0*/ 0x10D,
    /*0x2*/ 0x401,
    /*0x4*/ 0x900,
    /*0x6*/ 1,
    /*0x8*/ D_80800CF0_chlavagargoyle,
    /*0xC*/ func_80800054_chlavagargoyle,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x1F40,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x80,
    /*0x26*/ 0x220,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chlavagargoyle_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8022,
    /*0x3E*/ 0x4411,
    /*0x40*/ chlavagargoyle_updateEvent,
    /*0x44*/ D_80800D18_chlavagargoyle,
};

s32 D_80800DC4_chlavagargoyle[3] = { 0x00130483, 0x000A0100, 0x00000000 };

s32 D_80800DD0_chlavagargoyle[14] = {
    0x001D09CE, 0x00161200, 0x00320002, 0x00150000, 0x00990022, 0x01990200, 0x01330199, 0x002B00A6,
    0x00A6001B, 0x012C012C, 0x00180000, 0x00001900, 0x19000017, 0x00800000,
};

s32 D_80800E08_chlavagargoyle[15] = {
    0x001D09CA, 0x00161000, 0x00320002, 0x00150019, 0x00F30022, 0x00800100, 0x00000000, 0x002B0100,
    0x0100001B, 0x01F401F4, 0x00180000, 0x000B0F00, 0x0F00001F, 0xA0A0A000, 0x00000000,
};

Struct_chlavagargoyle_color D_80800E44_chlavagargoyle = { { 255, 120, 50 } };

s32 D_80800E50_chlavagargoyle[18] = {
    0x001D0890, 0x00070002, 0x00040080, 0x00161586, 0x002B0200, 0x0280002D, 0x00FA01F4, 0x001BFC18,
    0xFCE00023, 0x00730027, 0xFE70FE70, 0x01900190, 0x00150000, 0x00CC000E, 0x0001000A, 0x0031FFF6,
    0x00000033, 0x00010000,
};

s32 D_80800E98_chlavagargoyle[16] = {
    0x001D09DD, 0x002B0200, 0x02800016, 0x10000022, 0x00800100, 0x04800600, 0x00150059, 0x00590019,
    0x00000007, 0x002CFF9C, 0x0064FF9C, 0x006400C8, 0x00640020, 0x917D64AA, 0x000E0001, 0x000A0000,
};

s32 D_80800ED8_chlavagargoyle[18] = {
    0x001D09CE, 0x00161200, 0x00320002, 0x0015004C, 0x00E60022, 0x00660066, 0x00190019, 0x002B00C0,
    0x00C0001B, 0x01900190, 0x00180000, 0x00000F00, 0x0F000017, 0x0080002C, 0x00000064, 0x00000000,
    0x00C80000, 0x00000000,
};

ActorData D_80800F20_chlavagargoyle = {
    /*0x0*/ 0x10A,
    /*0x2*/ 0x402,
    /*0x4*/ 0x890,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chlavagargoyle_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x4,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0,
    /*0x3E*/ 0,
    /*0x40*/ chlavagargoyle_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chlavagargoyle_init(Actor *actor) {
    actor->unk64_24 = 1;
    actor->unk58 = rand_fBounded(5.0f, 8.0f);
    actor_updateShadowFromFloor(actor);
    actor->unk54 = actor->rotation[1];
}

void func_80800054_chlavagargoyle(Actor *actor) {
    s32 model;
    f32 timer;
    f32 coords[3];

    player_pushOutOfActorBody(actor, actor->position);
    if (!actor->unk7A_2) {
        switch (actor->unk70_10) {
            case 1:
                if (actor->unk64_29) {
                    if (chlavagargoyle_isVisibleAtRange(actor) && _subaddiejoy_getButtonFrames(actor, 1)) {
                        func_80102424(actor, 2);
                    }
                } else if (timer_reachedZero_dupe(&actor->unk58) && chlavagargoyle_isVisibleAtRange(actor)) {
                    func_80102424(actor, 2);
                }
                break;
            case 2:
                timer = actor_getAnimTimer(actor);
                if (actor_isAnimStopped(actor)) {
                    if (actor->unk64_29) {
                        actor->unk58 = 4.0f;
                    } else {
                        actor->unk58 = rand_fBounded(5.0f, 8.0f);
                    }
                    func_80102424(actor, 1);
                    _subaddieaudioloop_freeActorSource(actor);
                } else if (timer <= 0.35f) {
                    _subaddieaudioloop_updateNear(actor, actor->position, 1, 0x9C4, D_80800D2C_chlavagargoyle);
                    _subaddieaudioloop_setPitch(actor, ml_map_f(timer, 0.0f, 0.35f, 0.8f, 0.9f));
                } else if (timer >= 0.65f) {
                    _subaddieaudioloop_updateNear(actor, actor->position, 1, 0x9C4, D_80800D2C_chlavagargoyle);
                    _subaddieaudioloop_setPitch(actor, ml_map_f(timer, 0.65f, 1.0f, 0.9f, 0.8f));
                } else {
                    _subaddieaudioloop_freeActorSource(actor);
                }
                if (actor_isAnimAt(actor, 0.18f) && chlavagargoyle_isVisibleAtRange(actor)) {
                    func_80108B04(actor, 0);
                    sfxsource_playPackedAtPosition(0xA63B5DD1, actor->position, 0x0FA000FA);
                }
                break;
            case 3:
                break;
        }
    }
    model = actor_getBoneOverrides(actor->marker, 2);
    if (model) {
        character_getCoords(character_getActiveIndex(), coords);
        actor->unk54 = ml_balancedNormalizeAngle_f(ml_getYawBetween(actor->position, coords) - actor->rotation[1]);
        actor->unk54 = ml_normalizeAngle_f(ml_clamp_f(actor->unk54, ml_balancedNormalizeAngle_f(-75.0f), ml_balancedNormalizeAngle_f(75.0f)));
        actor->unk50 = ml_easeAngle(actor->unk50, actor->unk54, 0.5f, 1.0f, 7.0f);
        boneList_addRotation(model, 0x12, -1.0f, 0, actor->unk50, 0.0f);
    }
}

s32 chlavagargoyle_updateEvent(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x3D: {
            Actor *other;
            f32 angle[2];
            f32 playerPos[3];
            f32 distance;

            other = func_80108528(0x402, arg0->position, 0, &arg0);
            character_getCoords(character_getActiveIndex(), playerPos);
            other->unk58 = ml_vec3f_distance(other->position, playerPos) / 1100.0f;
            player_predictBodyPointPosition(character_getActiveIndex(), playerPos, other->unk58, 0);
            distance = ml_vec3f_distance(other->position, playerPos);
            other->unk58 = distance / 1100.0f;
            other->actorDataf[7] = ml_map_f(distance, 300.0f, 3000.0f, 100.0f, 600.0f);
            ml_getAnglesBetween(other->position, playerPos, angle);
            ml_getOffsetFromRotation(&other->actorDataf[4], angle, 1100.0f);
            return 1;
        }
        case 0x40: {
            f32 offset[3];

            ml_vec3f_getVecFromYaw(offset, arg0->rotation[1] - 180.0f, 400.0f);
            ml_vec3f_add(offset, arg0->position);
            _chskeletonexplode_spawnAtPosition(arg0, offset, 0x902, arg0->marker->unk16);
            actor_setStorageState(arg0, 2);
            func_80102424(arg0, 3);
            return 1;
        }
        case 1:
            arg0->unk58 = 4.0f;
            func_80102424(arg0, 1);
            return 1;
        case 2:
            func_80102424(arg0, 1);
            return 1;
        case 0x97: {
            f32 offset[3];
            f32 radius;

            radius = actor_getModelRadius(arg0);
            ml_vec3f_getVecFromYaw(offset, arg0->rotation[1], radius);
            offset[1] += radius * 2.0f;
            event_setVector(offset);
            return 1;
        }
        case 0xF:
            _chskeletonexplode_setSoundIndex(actorList_getFromMarker(event_getPointerArg()), 2);
            particleEmitter_spawnFromCommands(arg0->position, arg0->actorDataf, 1.0f, 2, D_80800D3C_chlavagargoyle);
            sfxsource_playPackedAtPosition(0x7FFB5C13, arg0->position, 0x04B000FA);
            sfxsource_playPackedAtPosition(0x7FFB5C17, arg0->position, 0x04B000FA);
            return 1;
        default:
            return 0;
    }
}

s32 chlavagargoyle_isVisibleAtRange(Actor *actor) {
    f32 d = player_getDistanceSqFromActor(actor);

    if (!player_isInActorViewAngle(actor, 45.0f, 75.0f)) {
        return 0;
    }
    if ((d >= 9000000.0f) || (d < 90000.0f)) {
        return 0;
    }
    return character_canReadInput(character_getActiveIndex());
}

ActorData *chlavagargoyle_entrypoint_0(void) {
    return &D_80800D7C_chlavagargoyle;
}

void chlavagargoyle_update(Actor *actor) {
    s32 distance;
    f32 previous[3];
    f32 normal[3];

    distance = player_getDistanceFromActor(actor);
    if (timer_reachedValueInc(&actor->actorDataf[3], 3.0f)) {
        chlavagargoyle_spawnParticles(actor, actor->position, actor->position);
        return;
    }
    ml_vec3f_copy(previous, actor->position);
    if (actor->unk58 >= actor->actorDataf[3]) {
        ml_vec3f_translate_scale(actor->actorDataf, &actor->actorDataf[4], time_getDelta());
        ml_vec3f_assign_value(actor->position, actor->actorDataf[0], actor->actorDataf[1] + actor->actorDataf[7] * func_80013970(ml_map_f(actor->actorDataf[3], 0.0f, actor->unk58, 0.0f, 180.0f)), actor->actorDataf[2]);
    } else {
        actor->actorDataf[5] += -2000.0f * time_getDelta();
        ml_vec3f_translate_scale(actor->position, &actor->actorDataf[4], time_getDelta());
    }
    chlavagargoyle_updateLight(actor, actor->position);
    _subaddieaudioloop_update(actor, actor->position, distance < 1000, D_80800DC4_chlavagargoyle);
    _subaddieaudioloop_setPitch(actor, ml_map_f(distance, 1000.0f, 0, 0.8f, 1.1f));
    if (main_getFrameCountBits(1)) {
        particleEmitter_spawnFromCommands(actor->position, NULL, actor->scale, 1, D_80800DD0_chlavagargoyle);
        particleEmitter_spawnFromCommands(actor->position, NULL, actor->scale, 1, D_80800E08_chlavagargoyle);
    }
    if (mapModel_moveToCollision(previous, actor->position, normal, 0x20020, actor_getModelRadius(actor))) {
        ml_vec3f_assign_value(actor->actorDataf, actor->position[0], actor->position[1] + 50.0f, actor->position[2]);
        light_setPosition(actor->unk14, actor->actorDataf);
        ml_getdiff_vec3f(actor->actorDataf, actor->position, previous);
        ml_vec3f_reflect(actor->actorDataf, actor->actorDataf, normal);
        ml_getdiff_vec3f(actor->actorDataf, actor->position, actor->actorDataf);
        chlavagargoyle_spawnParticles(actor, actor->position, actor->actorDataf);
    }
    actor->rotation[1] += actor->unk54 * time_getDelta();
    actor->rotation[0] += actor->unk50 * time_getDelta();
}

void chlavagargoyle_updateLight(Actor *actor, f32 *position) {
    s32 flicker;
    Struct_chlavagargoyle_color color = D_80800E44_chlavagargoyle;

    flicker = rand_iBounded(0, 10);
    light_setPosition(actor->unk14, position);
    color.unk0[0] -= flicker;
    color.unk0[1] -= flicker;
    light_setColors(actor->unk14, color.unk0);
}

s32 chlavagargoyle_eventHandler(Actor *arg0, s32 arg1, s32 arg2) {
    f32 sp30[2];

    switch (arg1) {
        case 0x3E:
            character_getCoords(character_getActiveIndex(), arg0->actorDataf);
            chlavagargoyle_spawnParticles(arg0, arg0->position, arg0->actorDataf);
            return 1;
        case 0x40:
            chlavagargoyle_spawnParticles(arg0, arg0->position, arg0->actorDataf);
            return 1;
        case 0x95:
            arg0->scale = 0.5f;
            arg0->unk54 = rand_fBounded(180.0f, 360.0f);
            arg0->unk50 = rand_fBounded(180.0f, 360.0f);
            ml_vec3f_copy(arg0->actorDataf, arg0->position);
            arg0->actorDataf[3] = 0.0f;
            sp30[0] = actor_getModelRadius(arg0) * 10.0f;
            sp30[1] = actor_getModelRadius(arg0) * 15.0f;
            arg0->unk14 = light_createNew();
            light_setFlags(arg0->unk14, 3);
            light_setRange(arg0->unk14, sp30);
            light_setEnabled(arg0->unk14, 1);
            light_setPosition(arg0->unk14, arg0->position);
            return 1;
        default:
            return 0;
    }
}

void chlavagargoyle_spawnParticles(Actor *actor, f32 *position, f32 *arg2) {
    s32 emitter;

    emitter = func_800B53A4(6);
    particleEmitter_setPositionCallback(emitter, _chlavagargoyle_spawnParticle);
    func_800BABB8(emitter, position, position, actor->scale, D_80800E50_chlavagargoyle);
    particleEmitter_emitN(emitter, 6);
    particleEmitter_spawnFromCommands(position, position, actor->scale, 2, D_80800E98_chlavagargoyle);
    sfxsource_playPackedAtPosition(0x7FFB5C13, actor->position, 0x04B000FA);
    sfxsource_playPackedAtPosition(0x7FFB5C17, actor->position, 0x04B000FA);
    _subaddieaudioloop_freeActorSource(actor);
    _chlightfader_updateLight(actor->unk14, 1.5f, 5);
    actorMarker_mark_delete(actor->marker);
}

void chlavagargoyle_spawnParticle(s32 arg0, s32 arg1) {
    particleEmitter_spawnFromCommands((f32 *)arg1, NULL, 1.0f, 1, D_80800ED8_chlavagargoyle);
}

ActorData *chlavagargoyle_getActorData(void) {
    return &D_80800F20_chlavagargoyle;
}
