#include "common.h"

typedef struct {
    u8 pad0[0x28];
    s32 light;
    f32 unk2C;
    f32 unk30;
} Struct_chlavahand_Light;

Actor *actorList_getFromMarker(ActorMarker *);
void actorMarker_mark_delete(ActorMarker *);
s32 actor_disableCollision(Actor *);
s32 actor_enableCollision(Actor *);
f32 actor_getAnimTimer(Actor *);
s32 actor_isAnimAt(Actor *, f32);
s32 actor_isAnimStopped(Actor *);
void *asset_load(s32);
s32 character_getActiveIndex(void);
void character_getCoords(s32, f32[3]);
f32 func_80013970(f32);
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
void sfxsource_playPackedAtPosition(u32, f32 *, u32);
void light_free(s32);
void light_setNearFar(s32, f32, f32);
void light_setFlags(s32, s32);
void light_setEnabled(s32, s32);
void *modelRender_drawModelToBuffer(GraphicsBuffers *, f32 *, f32 *, f32, f32 *, s32);
void modelRender_setEnvAlpha(s32);
void func_800DF830(s32);
f32 ml_moveTowards_f(f32, f32, f32);
f32 ml_getYawErrorToPosition(f32 *, f32 *, f32);
void event_setVector(f32 *);
s32 actor_preDraw(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void func_80102424(Actor *, s32);
s32 func_80103140(Actor *, u32, u16);
s32 actor_setStorageState(Actor *, s32);
Actor *func_80108528(s32, f32 *, s32, Actor **);
void func_80108B04(Actor *, u32);
void actor_setDrawListBit(Actor *, s32);
s32 player_getDistanceFromActor(Actor *);
s32 player_isPointInTargetCylinder(f32 *, s32, s32, s32);
s32 light_createNew(void);
void light_setPosition(s32, f32[3]);
f32 ml_mapNormal_f(f32, f32, f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
void ml_vec3f_getVecFromYaw(f32 *, f32, f32);
f32 rand_f(void);
f32 rand_fBounded(f32, f32);
s32 rand_iBounded(s32, s32);
void spawnQueue_bundle_s32_2(s32, u32, u32, u32);
s32 timer_reachedZero_dupe(f32 *);
void _subaddieaudioloop_setPitch(Actor *, f32);
void _subaddieaudioloop_setVolume(Actor *, s32);
void _subaddieaudioloop_freeActorSource(Actor *);
s32 _subaddieaudioloop_update(Actor *, f32 *, u32, u32 *);
s32 _subaddiejoy_getButtonFrames(Actor *, s32);
s32 _subaddieskeleton_getBonePosition(Actor *, s32, f32[3]);

void chlavahand_setFacingModel(Actor *actor);
void chlavahand_updateLight(Actor *actor);
void chlavahand_spawnParticles(Actor *actor);
ActorData *chlavahand_entrypoint_0(void);
void chlavahand_drawAttachments(Actor *actor, GraphicsBuffers *arg1);
void chlavahand_drawJoint(Actor *actor, GraphicsBuffers *arg1, void *model, s32 joint, f32 scale, s32 alpha, s32 arg6);
ActorData *chlavahand_getActorData(void);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chlavahand_Anim;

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
} Struct_chlavahand_ActorData;

void chlavahand_update(Actor *actor);
void func_80105834(Actor *);
void chlavahand_draw(Actor *actor, GraphicsBuffers *arg1);
void *func_80108ED0();
void chlavahand_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chlavahand_eventHandler(Actor *actor, ActorEventId arg1, s32 arg2);
void chlavahand_updateAttachment(Actor *actor);
void func_8010A730(Actor *, GraphicsBuffers *);

Struct_chlavahand_Anim D_808012C0_chlavahand[10] = {
    { 0.0f, 0, 0 },
    { 2.2f, 0x423, 68 },
    { 2.2f, 0x423, 66 },
    { 2.2f, 0x4B4, 66 },
    { 1.2f, 0x424, 66 },
    { 1.2f, 0x4B5, 66 },
    { 1.2f, 0x424, 132 },
    { 1.2f, 0x4B5, 132 },
    { 1.2f, 0x424, 132 },
    { 2.2f, 0x423, 68 },
};

s16 D_80801310_chlavahand[5][2] = {
    { 1, 0 },
    { 6, 0 },
    { 6, 3 },
    { 8, 0 },
    { 9, 0 },
};

u32 D_80801324_chlavahand[3] = { 0x00130483, 0x000A0100, 0x00000000 };

s32 D_80801330_chlavahand[28] = {
    0x0110001D, 0x09DC0018, 0x00000013, 0x06000A00, 0x001B01C2, 0x02580020, 0x966E5AC8, 0x00220033,
    0x00330200, 0x03000015, 0x00660073, 0x002A0100, 0x01000200, 0x02800016, 0x1010011A, 0x0110001D,
    0x0927001B, 0x01C20258, 0x0020966E, 0x5AFF0022, 0x01000200, 0x00000000, 0x00150019, 0x0019002B,
    0x01000180, 0x00070001, 0x00161010, 0x011A0000,
};

s32 D_808013A0_chlavahand[12] = {
    42, 43, 44, 45, 46, 47, 48, 49,
    50, 51, 52, 53,
};

Struct_chlavahand_ActorData D_808013D0_chlavahand = {
    /*0x0*/ 0x109,
    /*0x2*/ 0x3E9,
    /*0x4*/ 0x925,
    /*0x6*/ 1,
    /*0x8*/ D_808012C0_chlavahand,
    /*0xC*/ chlavahand_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chlavahand_draw,
    /*0x18*/ 0x5DC,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2,
    /*0x26*/ 0x68,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chlavahand_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8020,
    /*0x3E*/ 0x401,
    /*0x40*/ chlavahand_eventHandler,
    /*0x44*/ D_80801310_chlavahand,
};

ActorData D_80801418_chlavahand = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x400,
    /*0x4*/ 0x927,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chlavahand_updateAttachment,
    /*0x10*/ func_80105834,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0x5DC,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2,
    /*0x26*/ 0x1004,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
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

void chlavahand_init(Actor *actor) {
    actor->unk64_24 = 1;
    actor->unk64_16 = 0;
    actor->unk54 = actor->scale;
}

void chlavahand_setFacingModel(Actor *actor) {
    f32 sp2C[3];
    f32 d;

    actor->unk7A_14 = 1;
    character_getCoords(character_getActiveIndex(), sp2C);
    d = ml_getYawErrorToPosition(actor->position, sp2C, actor->rotation[1]);
    if ((-90.0f <= d) && (d <= 0.0f)) {
        func_80103140(actor, 0x925, actor->marker->unk16);
        func_80102424(actor, 2);
    } else if ((d <= 90.0f) && (0.0f < d)) {
        func_80103140(actor, 0x92C, actor->marker->unk16);
        func_80102424(actor, 3);
    }
    actor_enableCollision(actor);
}

void chlavahand_update(Actor *actor) {
    f32 time;
    s32 distance;
    f32 progress;
    s32 state;
    f32 fade;

    switch (actor->unk70_10) {
        case 1:
            if (actor->unk64_29) {
                if (_subaddiejoy_getButtonFrames(actor, 1)) {
                    chlavahand_setFacingModel(actor);
                }
            } else if (timer_reachedZero_dupe(&actor->unk58) && player_isPointInTargetCylinder(actor->position, actor->unk74_7 * 10.0f, 200, -200)) {
                chlavahand_setFacingModel(actor);
            }
            actor->scale = 0.1f;
            break;
        case 2:
        case 3:
            time = actor_getAnimTimer(actor);
            distance = player_getDistanceFromActor(actor);
            if (time <= 0.09f) {
                actor->scale = ml_map_f(time, 0.0f, 0.09f, 0.1f, actor->unk54);
            } else if (0.80f <= time) {
                actor->scale = ml_map_f(time, 0.80f, 1.0f, actor->unk54, 0.1f);
            } else {
                actor->scale = actor->unk54;
            }
            _subaddieaudioloop_update(actor, actor->position, distance < 1000, D_80801324_chlavahand);
            _subaddieaudioloop_setPitch(actor, ml_map_f(distance, 1000.0f, 0.0f, 0.8f, 1.2f));
            _subaddieaudioloop_setVolume(actor, func_80013970(actor_getAnimTimer(actor) * 180.0f) * 16000.0f);
            if (actor_isAnimAt(actor, 0.2f)) {
                sfxsource_playPackedAtPosition((((u32)(rand_fBounded(0.95f, 1.05f) * 1023.0f) & 0x7FF) << 21) + 0x1B5E01, actor->position, 0x4B000FA);
            } else if (actor_isAnimAt(actor, 0.52f)) {
                sfxsource_playPackedAtPosition((((u32)(rand_fBounded(1.15f, 1.25f) * 1023.0f) & 0x7FF) << 21) + 0x1B5E01, actor->position, 0x4B000FA);
            } else if (actor_isAnimStopped(actor)) {
                if (actor->unk64_29) {
                    actor->unk58 = 1.0f;
                } else {
                    actor->unk58 = 2.0f;
                }
                func_80102424(actor, 1);
                _subaddieaudioloop_freeActorSource(actor);
            }
            actor->actorDataf[5] = actor->scale * 150.0f;
            actor->actorDataf[6] = actor->scale * 300.0f;
            break;
        case 4:
        case 5:
            progress = actor_getAnimTimer(actor);
            if (rand_f() < 0.1f) {
                chlavahand_spawnParticles(actor);
            }
            _subaddieaudioloop_update(actor, actor->position, 1, D_80801324_chlavahand);
            _subaddieaudioloop_setPitch(actor, ml_mapNormal_f(progress, 0.8f, 1.2f));
            _subaddieaudioloop_setVolume(actor, progress * 16000.0f);
            actor->scale = ml_moveTowards_f(actor->scale, actor->unk54, 0.1f);
            if (actor_isAnimAt(actor, 0.02f)) {
                sfxsource_playPackedAtPosition((((u32)(rand_fBounded(1.4f, 1.5f) * 1023.0f) & 0x7FF) << 21) + 0x1D4E05, actor->position, 0x4B000FA);
            } else if (actor_isAnimAt(actor, 0.7f)) {
                sfxsource_playPackedAtPosition(0x665F4601, actor->position, 0x4B000FA);
            }
            if (actor_isAnimStopped(actor)) {
                state = actor->unk70_10;
                actor_setDrawListBit(actor, 2);
                actor_setStorageState(actor, 2);
                func_80102424(actor, (state == 4) ? 6 : 7);
            } else {
                actor->actorDataf[5] = actor->unk54 * 150.0f * (1.0f + progress);
                actor->actorDataf[6] = actor->unk54 * 300.0f * (1.0f + progress);
            }
            break;
        case 6:
        case 7:
            fade = actor->alpha / 255.0f;
            _subaddieaudioloop_update(actor, actor->position, 1, D_80801324_chlavahand);
            _subaddieaudioloop_setPitch(actor, ml_mapNormal_f(fade, 0.8f, 1.2f));
            _subaddieaudioloop_setVolume(actor, fade * 16000.0f);
            if (rand_f() < fade) {
                chlavahand_spawnParticles(actor);
            }
            actor->actorDataf[5] = actor->unk54 * 150.0f * 2.0f * fade;
            actor->actorDataf[6] = actor->unk54 * 300.0f * 2.0f * fade;
            break;
        case 8:
            if (actor->unk5F) {
                _subaddieaudioloop_freeActorSource(actor);
            }
            break;
        case 9:
            break;
    }
    chlavahand_updateLight(actor);
}

void chlavahand_updateLight(Actor *actor) {
    f32 pos[3];
    Struct_chlavahand_Light *local = (Struct_chlavahand_Light *)actor;

    actor->unk64_16 = ((s32)actor->unk70_10 >= 2) && ((s32)actor->unk70_10 < 8);
    if (local->light != 0 && !actor->unk64_16) {
        light_free(local->light);
        local->light = 0;
    } else if (local->light == 0 && actor->unk64_16) {
        local->light = light_createNew();
        light_setPosition(local->light, actor->position);
        spawnQueue_bundle_s32_2(local->light, 0xFF, 0xE1, 0xF);
        light_setFlags(local->light, 1);
        light_setNearFar(local->light, local->unk2C, local->unk30);
        light_setEnabled(local->light, 1);
    }
    if (local->light != 0) {
        _subaddieskeleton_getBonePosition(actor, 0x2D, pos);
        light_setPosition(local->light, pos);
        light_setNearFar(local->light, local->unk2C, local->unk30);
    }
}

void chlavahand_spawnParticles(Actor *actor) {
    f32 sp24[3];

    if (actor->unk7C_12) {
        if (_subaddieskeleton_getBonePosition(actor, D_808013A0_chlavahand[rand_iBounded(0, 13)], sp24)) {
            func_800BABB8(0, sp24, NULL, actor->scale, D_80801330_chlavahand);
        }
    }
}

s32 chlavahand_eventHandler(Actor *actor, ActorEventId arg1, s32 arg2) {
    Actor *hand;
    f32 sp28[3];
    f32 distance;

    switch (arg1) {
        case 0x3D:
            hand = func_80108528(0x400, actor->position, 0, &actor);
            func_80103140(hand, 0x927, 0);
            hand->unk3C = actor->marker;
            actor->unk3C = hand->marker;
            *(s32 *)&hand->unk50 = actor->marker->unk12_1;
            hand = func_80108528(0x400, actor->position, 0, &actor);
            func_80103140(hand, 0x926, 0);
            hand->unk3C = actor->marker;
            *(s32 *)&hand->unk50 = actor->marker->unk12_1;
            hand->unk7C = actor->unk7C;
            return 1;
        case 0x40:
            if ((s32)actor->unk70_10 == 2) {
                func_80102424(actor, 4);
            } else if ((s32)actor->unk70_10 == 3) {
                func_80102424(actor, 5);
            }
            actor->unk7A_14 = 2;
            actor_disableCollision(actor);
            return 1;
        case 1:
            func_80102424(actor, 1);
            return 1;
        case 2:
            actor->unk58 = 2.0f;
            func_80102424(actor, 1);
            return 1;
        case EVENT_95_ACTOR_SPAWNED:
            func_80108B04(actor, 0);
            actor->unk7C = actor->unk74_7 * 10.0f * 1.2f;
            return 1;
        case 0x97:
            distance = 1.0f / actor->scale * 200.0f;
            ml_vec3f_getVecFromYaw(sp28, actor->rotation[1], distance);
            sp28[1] += distance;
            event_setVector(sp28);
            return 1;
        default:
            return 0;
    }
}

void chlavahand_draw(Actor *actor, GraphicsBuffers *arg1) {
    ActorMarker *marker;

    func_80101870(actor, arg1);
    marker = actor->unk3C;
    if ((marker != NULL) && actor->unk7C_12 && ((s32)actor->unk70_10 >= 2) && ((s32)actor->unk70_10 < 8)) {
        chlavahand_drawAttachments(actorList_getFromMarker(marker), arg1);
    }
}

ActorData *chlavahand_entrypoint_0(void) {
    return &D_808013D0_chlavahand;
}

void chlavahand_updateAttachment(Actor *actor) {
    ActorMarker *marker = actor->unk3C;
    Actor *hand;
    f32 time;

    if (marker->unk12_1 == *(s32 *)&actor->unk50) {
        hand = actorList_getFromMarker(marker);
        if (!hand->unk7A_2 && (0.2f < hand->scale)) {
            switch (hand->unk70_10) {
                case 2:
                case 3:
                    actor->scale = func_80013970(actor_getAnimTimer(actor) * 180.0f) * hand->scale + hand->scale;
                    actor->alpha = 0xFF;
                    break;
                case 4:
                case 5:
                    time = actor_getAnimTimer(hand);
                    if (time < 0.99f) {
                        actor->scale = ml_map_f(time, 0.0f, 1.0f, 1.0f, 2.0f) * hand->scale;
                    }
                    actor->alpha = 0xFF;
                    break;
                case 6:
                case 7:
                    actor->scale = ml_map_f(hand->alpha, 255.0f, 0.0f, 2.0f, 0.0f) * hand->scale;
                    actor->alpha = hand->alpha;
                    break;
                default:
                    return;
            }
            actor->unk64_16 = 1;
        }
    } else {
        actorMarker_mark_delete(actor->marker);
    }
}

void chlavahand_drawAttachments(Actor *actor, GraphicsBuffers *arg1) {
    void *model = asset_load(actor->marker->unk14);
    Actor *hand = actorList_getFromMarker(actor->unk3C);

    actor_preDraw(actor);
    if (actor->marker->unk14 == 0x927) {
        chlavahand_drawJoint(hand, arg1, model, 0x2A, actor->scale, actor->alpha, actor->unk7A_14);
        chlavahand_drawJoint(hand, arg1, model, 0x2C, actor->scale, actor->alpha, actor->unk7A_14);
        chlavahand_drawJoint(hand, arg1, model, 0x2D, actor->scale, actor->alpha, actor->unk7A_14);
        chlavahand_drawJoint(hand, arg1, model, 0x2F, actor->scale, actor->alpha, actor->unk7A_14);
        chlavahand_drawJoint(hand, arg1, model, 0x30, actor->scale, actor->alpha, actor->unk7A_14);
        chlavahand_drawJoint(hand, arg1, model, 0x32, actor->scale, actor->alpha, actor->unk7A_14);
    } else {
        chlavahand_drawJoint(hand, arg1, model, 0x33, actor->scale, actor->alpha, actor->unk7A_14);
        chlavahand_drawJoint(hand, arg1, model, 0x35, actor->scale, actor->alpha, actor->unk7A_14);
    }
    actor->unk7C_12 = 1;
}

void chlavahand_drawJoint(Actor *actor, GraphicsBuffers *arg1, void *model, s32 joint, f32 scale, s32 alpha, s32 arg6) {
    f32 sp24[3];

    _subaddieskeleton_getBonePosition(actor, joint, sp24);
    modelRender_setEnvAlpha(alpha);
    func_800DF830(2);
    modelRender_drawModelToBuffer(arg1, sp24, NULL, scale, NULL, model);
}

ActorData *chlavahand_getActorData(void) {
    return &D_80801418_chlavahand;
}
