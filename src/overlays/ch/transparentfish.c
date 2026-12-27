#include "ch/transparentfish.h"
#include "gameflags.h"

typedef struct {
    f32 unk0[3];
    f32 speed;
    f32 roll;
    f32 unk14;
    f32 unk18;
    f32 targetSpeed;
} Struct_chtransparentfish_Local;

typedef struct {
    s32 propId;
    s32 yOffset;
    s32 scalePercent;
} Struct_chtransparentfish_Kind;

typedef struct {
    s32 propIndex;
    s32 kind;
    s32 shuffledKind;
} Struct_chtransparentfish_Entry;

typedef struct {
    u8 pad0[0x4];
    f32 y;
    u8 pad8[0x6];
    s16 radius;
} Struct_chtransparentfish_Node;

typedef struct {
    u8 pad0[0x10];
    u32 unk10_21 : 11;
    u32 pad10_0 : 21;
} Struct_chtransparentfish_Prop;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chtransparentfish_arg2;

void func_80101870(Actor *, Gfx **);
void func_80102424(Actor *, s32);
void actor_setIdealYaw(Actor *, f32);
void actor_setIdealPitch(Actor *, f32);
void actor_turnToIdealYawWithEase(Actor *, f32, f32, f32);
void actor_turnToIdealPitchWithEase(Actor *, f32, f32, f32);
s32 actor_isAtIdealYaw(Actor *);
f32 func_80102D78(Actor *, f32 *);
f32 actor_getModelRadius(Actor *);
void *refPoints_getBuffer();
s32 actor_setStorageState(Actor *, s32);
Actor *actor_spawnWithYaw_f32(u32, f32 *, s32);
void func_80108B04(Actor *, u32);
s32 actor_updateMovementUnlessHit(Actor *, s32, s32);
s32 func_800B53A4(s32);
void particleEmitter_setSphericalVelocityRange(s32, s16, s16, s16, s16, s16, s16);
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
f32 *func_800CC63C(s32, s32);
ActorMarker *collectable_spawnUncollectedItem(s32, s32, f32 *, s32, s32);
void refPoints_getPosition(void *, s32, f32[3]);
f32 ml_moveTowards_f(f32, f32, f32);
f32 ml_easeAngle(f32, f32, f32, f32, f32);
s32 character_getActionForTarget(s32, ActorMarker *);
s32 character_isInFirstPersonView(s32);
s32 actor_isAnimAt(Actor *, f32);
void *actor_getAdditionalMem(Actor *, u32);
void actor_setAnimDuration(Actor *, f32);
Actor *actorList_getFromMarker(ActorMarker *);
s32 character_getActiveIndex(void);
s32 collectable_isCollected(s32, s32);
s32 flag_getMultipleValue(GameFlag, s32);
void flag_setMultipleValue(GameFlag, s32, s32);
f32 ml_balancedNormalizeAngle_diff_f(f32, f32);
f32 ml_clamp_abs_f(f32, f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
void ml_vec3f_assign_value(f32 *, f32, f32, f32);
void particleEmitter_emitN(s32, s32);
f32 rand_fBounded(f32, f32);
s32 rand_i(void);
s32 rand_iBounded(s32, s32);
void rand_setSeed(s32);
f32 time_getDelta(void);
s32 _gccubesearch_findPropsByActorId(s32, Prop **, s32);
s32 _gspropctrl_getPosition(Prop *);
s32 _subaddieDll_isPositionWithinBounds(Actor *, s32, s32);
f32 _subaddiejoy_updateStickYaw(void);
void _subaddielink_setMarker(s32 *, ActorMarker *);
s32 _subaddielink_findMarker(s32 *);
Actor *_subaddielink_getActor(s32 *);
s32 _subaddiesect_updateActorSection(Actor *, s32, u32);
s32 _subaddiesect_findSection(Actor *);
void _sudeflect_updateSphereCollisions(f32 *, f32, f32, s32);

void chtransparentfish_updateWander(Actor *actor);
void chtransparentfish_updateSpeed(Actor *actor);
void chtransparentfish_setLinkedPosition(Actor *actor, f32 *position, s32 arg2);
ActorData *chtransparentfish_getActorData(void);
void chtransparentfish_shuffleKinds(void);
s32 chtransparentfish_hasAllKinds(s32 count);
s32 chtransparentfish_getShuffledKind(s32 propIndex);

extern Struct_chtransparentfish_Entry B_808010E0_chtransparentfish[20];

/* The field of the fish's table entry, 0 when its kind is out of range */
#define KIND_FIELD(actor, field) \
    (((actor)->unk6C_0 != 0 && (actor)->unk6C_0 < 0xD) ? D_80800FB4_chtransparentfish[(actor)->unk6C_0].field : 0)

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chtransparentfish_Anim;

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
} Struct_chtransparentfish_ActorData;

void chtransparentfish_update(Actor *actor);
void func_80105834(Actor *);
void chtransparentfish_drawLinkedProp(Actor *actor, Gfx **gfx);
void func_80800B30_chtransparentfish(s32 arg0);
void *func_80108ED0();
void chtransparentfish_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chtransparentfish_eventHandler(Actor *actor, s32 arg1, Struct_chtransparentfish_arg2 arg2);

s32 D_80800F80_chtransparentfish[5] = { 0x00010000, 0x00020000, 0x00020000, 0x00000000, 0x00030000 };

Struct_chtransparentfish_Anim D_80800F94_chtransparentfish[4] = {
    { 0.0f, 0, 0 },
    { 2.5f, 0x158, 1 },
    { 2.5f, 0x158, 1 },
    { 2.5f, 0x158, 1 },
};

Struct_chtransparentfish_Kind D_80800FB4_chtransparentfish[13] = {
    { 0, 0, 100 },
    { 0x21F, -30, 100 },
    { 0x136, -50, 100 },
    { 0x1C8, -50, 100 },
    { 0x1C9, -50, 100 },
    { 0x1CA, -50, 100 },
    { 0x1CB, -50, 100 },
    { 0x1CC, -70, 90 },
    { 0x1CE, -70, 100 },
    { 0x1CF, -70, 100 },
    { 0x1D7, -50, 100 },
    { 0x1D8, -70, 70 },
    { 0x220, -50, 90 },
};

s32 D_80801050_chtransparentfish[18] = {
    0x001D09D9, 0x00161004, 0x001B0096, 0x00960007, 0x0001000E, 0x000A000A, 0x00150000, 0x00CC002B,
    0x03000300, 0x0020FFFF, 0xFEFF0022, 0x000C0017, 0x000C0017, 0x002F0040, 0x00400000, 0x00000019,
    0x00000033, 0x00000000,
};

Struct_chtransparentfish_ActorData D_80801098_chtransparentfish = {
    /*0x0*/ 0x12D,
    /*0x2*/ 0x295,
    /*0x4*/ 0x6D9,
    /*0x6*/ 1,
    /*0x8*/ D_80800F94_chtransparentfish,
    /*0xC*/ chtransparentfish_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chtransparentfish_drawLinkedProp,
    /*0x18*/ 0x1388,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x22,
    /*0x26*/ 0x123,
    /*0x28*/ func_80800B30_chtransparentfish,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0x8,
    /*0x32*/ 0,
    /*0x34*/ chtransparentfish_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8040,
    /*0x3E*/ 0x500F,
    /*0x40*/ chtransparentfish_eventHandler,
    /*0x44*/ D_80800F80_chtransparentfish,
};

void chtransparentfish_updateWander(Actor *actor) {
    f32 angle;
    s32 turning;
    Struct_chtransparentfish_Node *node;

    node = (Struct_chtransparentfish_Node *)func_800CC63C(actor->unk70_25 - 1, actor->unk70_4 - 1);
    if (actor->position[1] >= node->y + node->radius) {
        turning = TRUE;
        actor_setIdealPitch(actor, 355.0f);
    } else if (actor->position[1] <= node->y - node->radius) {
        turning = TRUE;
        actor_setIdealPitch(actor, 5.0f);
    } else {
        turning = FALSE;
    }
    if (!_subaddieDll_isPositionWithinBounds(actor, actor->unk54, actor->scale * 3.0f * ((Struct_chtransparentfish_Local *)actor->actorData)->speed)) {
        actor_setIdealYaw(actor, func_80102D78(actor, (f32 *)node));
        actor->unk58 = rand_fBounded(1.0f, 3.0f);
    } else {
        actor->unk58 -= time_getDelta();
        if (actor->unk58 <= 0.0f) {
            actor->unk58 = rand_fBounded(1.0f, 3.0f);
            ((Struct_chtransparentfish_Local *)actor->actorData)->targetSpeed = rand_fBounded(105.0f, 150.0f);
            if (!turning) {
                actor_setIdealPitch(actor, rand_fBounded(-8.333333f, 8.333333f));
            }
            angle = rand_fBounded(-35.0f, 35.0f);
            if (actor_isAtIdealYaw(actor)) {
                actor_setIdealYaw(actor, actor->rotation[1] + angle);
            }
        }
    }
}

void chtransparentfish_updateSpeed(Actor *actor) {
    f32 t = _subaddiejoy_updateStickYaw() * 300.0f;

    actor_turnToIdealYawWithEase(actor, 0.50f, 0.5f, 5.0f);
    if (actor->actorDataf[3] <= t) {
        actor->actorDataf[3] = t;
    } else {
        actor->actorDataf[3] -= actor->actorDataf[3] * 0.02f;
        if (actor->actorDataf[3] < 30.0f) {
            actor->actorDataf[3] = 0.0f;
        }
    }
    actor_updateMovementUnlessHit(actor, 0x200006, 0x20);
}

void chtransparentfish_init(Actor *actor) {
    if (!flag_getValue(FLAG3_9F4_UNK)) {
        flag_setValueTrue(FLAG3_9F4_UNK);
        chtransparentfish_shuffleKinds();
    }
    actor->unk6C_0 = chtransparentfish_getShuffledKind(actor->unk6C_21);
    actor->actorDataf[3] = 150.0f;
    actor->actorDataf[7] = 150.0f;
    actor->actorDataf[5] = _subaddiesect_findSection(actor);
}

void chtransparentfish_update(Actor *actor) {
    s32 isLarge;
    f32 position[3];
    f32 height;
    f32 offset;
    s32 emitter;

    _subaddiesect_updateActorSection(actor, actor->actorDataf[5], 0xB);
    chtransparentfish_setLinkedPosition(actor, NULL, actor->unk7C_12);
    if (character_getActionForTarget(character_getActiveIndex(), actor->marker) != 0x14) {
        isLarge = character_isInFirstPersonView(character_getActiveIndex());
        height = actor_getModelRadius(actor);
        offset = (isLarge ? 0.5f : 0.25f) * height;
        ml_vec3f_assign_value(position, actor->position[0], actor->position[1] + offset, actor->position[2]);
        _sudeflect_updateSphereCollisions(position, 0.0f, (isLarge ? 0.75f : 0.5f) * height, 30);
    }
    if (actor_isAnimAt(actor, 0.01f) && actor_isAtIdealYaw(actor)) {
        emitter = func_800B53A4(10);
        func_800BABB8(emitter, actor->actorDataf, NULL, actor->scale, D_80801050_chtransparentfish);
        particleEmitter_setSphericalVelocityRange(emitter, actor->rotation[0], actor->rotation[1] - 35.0f, actor->actorDataf[3] * 1.1f,
                      actor->rotation[0], actor->rotation[1] + 35.0f, actor->actorDataf[3] * 2.0f);
        particleEmitter_emitN(emitter, 10);
    }
    if (actor->unk70_10 == 1) {
        if (actor->unk64_29) {
            chtransparentfish_updateSpeed(actor);
            actor_setAnimDuration(actor, ml_map_f(actor->actorDataf[3], 0.0f, 300.0f, 3.0f, 1.5f));
        } else {
            chtransparentfish_updateWander(actor);
            actor_turnToIdealYawWithEase(actor, 0.05f, 0.05f, 4.0f);
            actor_turnToIdealPitchWithEase(actor, 0.050f, 0.01f, 0.5f);
            actor->actorDataf[3] = ml_moveTowards_f(actor->actorDataf[3], actor->actorDataf[7], 2.0f);
            if (actor_updateMovementUnlessHit(actor, 0x26, 0x10)) {
                actor->unk54 += 10.0f;
            }
        }
        actor->actorDataf[4] = ml_clamp_abs_f(ml_balancedNormalizeAngle_diff_f(actor->rotation[1], actor->unk54) * 0.5f, 15.0f);
        actor->rotation[2] = ml_easeAngle(actor->rotation[2], actor->actorDataf[4], 0.01f, 0.005f, 0.1f);
    }
}

void chtransparentfish_drawLinkedProp(Actor *actor, Gfx **gfx) {
    f32 position[3];
    s32 v;

    func_80101870(actor, gfx);
    if (actor->unk7C_12) {
        refPoints_getPosition(refPoints_getBuffer(), 5, actor->actorDataf);
        v = KIND_FIELD(actor, propId);
        if (v != 0) {
            refPoints_getPosition(refPoints_getBuffer(), 4, position);
            v = KIND_FIELD(actor, yOffset);
            position[1] += (f32)v;
            chtransparentfish_setLinkedPosition(actor, position, 1);
        }
    }
}

s32 chtransparentfish_eventHandler(Actor *actor, s32 arg1, Struct_chtransparentfish_arg2 arg2) {
    Actor *other;
    ActorMarker *marker;

    switch (arg1) {
        case 0x3D:
            marker = actor->marker;
            if (KIND_FIELD(actor, propId) == 0x21F) {
                if (!collectable_isCollected(0x26, 1)) {
                    other = actorList_getFromMarker(collectable_spawnUncollectedItem(0x26, 1, actor->position, 3, (s32)actor->marker));
                } else {
                    return 0;
                }
            } else if (KIND_FIELD(actor, propId) == 0x136) {
                if (!collectable_isCollected(0xB, 4)) {
                    other = actorList_getFromMarker(collectable_spawnUncollectedItem(0xB, 4, actor->position, 3, (s32)actor->marker));
                } else {
                    return 0;
                }
            } else if (KIND_FIELD(actor, propId) == 0x220) {
                if (!collectable_isCollected(0xA, 2)) {
                    other = actorList_getFromMarker(collectable_spawnUncollectedItem(0xA, 2, actor->position, 3, (s32)actor->marker));
                } else {
                    return 0;
                }
            } else {
                other = actor_spawnWithYaw_f32(KIND_FIELD(actor, propId), actor->position, 0);
            }
            other->unk74_5 = FALSE;
            other->unk74_20 = FALSE;
            other->unk70_16 = FALSE;
            other->unk64_31 = FALSE;
            actor = actorList_getFromMarker(marker);
            _subaddielink_setMarker(actor_getAdditionalMem(actor, 0), other->marker);
            chtransparentfish_setLinkedPosition(actor, actor->position, 0);
            other->scale = (actor->unk6C_0 != 0 && actor->unk6C_0 < 0xD) ? D_80800FB4_chtransparentfish[actor->unk6C_0].scalePercent / 100.0f * actor->scale : 0.0f;
            return 1;
        case 1:
            func_80102424(actor, 1);
            return 1;
        case 2:
            actor_setStorageState(actor, 1);
            return 1;
        case 0x95:
            if (!_subaddielink_findMarker(actor_getAdditionalMem(actor, 0))) {
                func_80108B04(actor, 0);
            }
            return 1;
        default:
            return 0;
    }
}

void chtransparentfish_setLinkedPosition(Actor *actor, f32 *position, s32 arg2) {
    Actor *other;

    other = _subaddielink_getActor(actor_getAdditionalMem(actor, 0));
    if (other != NULL) {
        if (position != NULL) {
            ml_vec3f_copy(other->position, position);
        }
        other->unk64_16 = arg2;
    }
}

void func_80800B30_chtransparentfish(s32 arg0) {
    flag_setValueFalse(FLAG3_9F4_UNK);
}

ActorData *chtransparentfish_getActorData(void) {
    return &D_80801098_chtransparentfish;
}

void chtransparentfish_shuffleKinds(void) {
    s32 i;
    s32 j;
    s32 count;
    s32 seed;
    s32 savedSeed;
    Prop *props[20];
    s32 temp;
    s32 next;

    for (count = 0; count < 20; count++) {
        B_808010E0_chtransparentfish[count].propIndex = 0;
        B_808010E0_chtransparentfish[count].kind = -1;
        B_808010E0_chtransparentfish[count].shuffledKind = -1;
    }
    count = _gccubesearch_findPropsByActorId(0x295, props, 20);
    for (i = 0; i < count; i++) {
        B_808010E0_chtransparentfish[i].propIndex = ((Struct_chtransparentfish_Prop *)props[i])->unk10_21;
        B_808010E0_chtransparentfish[i].kind = _gspropctrl_getPosition(props[i]) - 0x32;
    }
    for (i = 0; i < count; i++) {
        for (j = 0; j < count; j++) {
            if (B_808010E0_chtransparentfish[i].propIndex < B_808010E0_chtransparentfish[j].propIndex) {
                temp = B_808010E0_chtransparentfish[j].propIndex;
                B_808010E0_chtransparentfish[j].propIndex = B_808010E0_chtransparentfish[i].propIndex;
                B_808010E0_chtransparentfish[i].propIndex = temp;
            }
        }
    }
    if (flag_getValue(FLAG2_6C0_UNK)) {
        seed = flag_getMultipleValue(FLAG2_6C1_UNK, 8);
    } else {
        seed = rand_iBounded(0, 0x100);
        flag_setMultipleValue(FLAG2_6C1_UNK, seed, 8);
        flag_setValueTrue(FLAG2_6C0_UNK);
    }
    next = 0;
    savedSeed = rand_i();
    rand_setSeed(seed);
    while (!chtransparentfish_hasAllKinds(count)) {
        j = rand_iBounded(0, count);
        if (B_808010E0_chtransparentfish[j].shuffledKind == -1) {
            B_808010E0_chtransparentfish[j].shuffledKind = B_808010E0_chtransparentfish[next].kind;
            next++;
        }
    }
    rand_setSeed(savedSeed);
}

s32 chtransparentfish_hasAllKinds(s32 count) {
    s32 result = TRUE;
    s32 i;

    for (i = 0; i < count; i++) {
        result &= B_808010E0_chtransparentfish[i].shuffledKind != -1;
    }
    return result;
}

s32 chtransparentfish_getShuffledKind(s32 propIndex) {
    s32 i;

    for (i = 0; i < 20; i++) {
        if (B_808010E0_chtransparentfish[i].propIndex == propIndex) {
            return B_808010E0_chtransparentfish[i].shuffledKind;
        }
    }
    return 0;
}
