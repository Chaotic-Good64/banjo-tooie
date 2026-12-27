#include "common.h"

typedef struct {
    Actor **unk0;
} Struct_chnewshovel_arg2;

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chnewshovel_Anim;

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
} Struct_chnewshovel_ActorData;

typedef struct {
    u8 pad0[0x10];
    s16 unk10;
} Struct_chnewshovel_6B0;

typedef struct {
    u8 pad0[0xC];
    s16 unkC;
} Struct_chnewshovel_7F8;

typedef struct {
    u8 pad0[0xC];
    s16 state;
} Struct_chnewshovel_930;

typedef struct {
    u8 pad[0x64];
    u32 hi : 2;
    u32 b : 1;
    u32 lo : 29;
} BF_w64_29;

typedef struct {
    u8 pad0[0x10];
    s16 unk10;
} Struct_ch_newshovel_sp24;

typedef struct {
    u8 pad0[0xC];
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Struct_chnewshovel_mem;


s32 actor_moveWithScale(Actor *, u32, f32);
s32 actor_getStoragePosition(Actor *, f32 *);
void particleEmitter_setColorRgb(s32, u8 *);
s32 _suchase_isNearestActor(Actor *);
void _suexpression_update(void *, ActorMarker *, u32);
void *_suexpression_get(Actor *);
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
void *actor_getAdditionalMem(Actor *, u32);
s32 character_canReadInput(s32);
f32 _subaddiejoy_updateStickMovement(Actor *, f32 *, s32);
void func_80102BF8(Actor *, f32, f32, f32);
s32 actor_updateMovement(Actor *, s32);
f32 func_80102D78(Actor *, f32 *);
s32 _subaddierouteDll_findOpenRouteDirection(Actor *, void *, f32, f32, f32, s32);
f32 ml_vec3f_distance_sq(f32 *, f32 *);
void ml_vec3u8_copy(u8 *, u8 *);
void ml_vec3f_copy(f32 *, f32 *);
s32 func_800B53A4(s32);
void particleEmitter_emitN(s32, s32);
int rand_percentChance(f32);
void func_80102EC0(Actor *);
void actor_drawWithOnscreenEvent(Actor *, GraphicsBuffers *);
void *func_80108ED0();
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
void _suexpression_setGazeAngleLimits(s32, f32, f32);
void _suexpression_setGazeJointWeights(s32, f32, f32);
void _subaddiejoy_playRumble(Actor *, s32, s32);
s32 player_findCharacterNotInMask(s32);
void character_getCoords(s32, f32[3]);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
f32 actor_getAnimTimer(Actor *);
s32 actor_isAnimStopped(Actor *);
f32 func_800F3780(f32, void *, s16);

void chnewshovel_init(s32 arg0);
void chnewshovel_update(Actor *actor);
void chnewshovel_freeExpression(Actor* arg0);
s32 chnewshovel_eventHandler(Actor *actor, s32 arg1, Struct_chnewshovel_arg2 arg2);
void chnewshovel_playDigSounds(s32 arg0);
s32 chnewshovel_isReadyToChase(Actor *actor);
s32 chnewshovel_setState(Actor *arg0, s32 arg1);
int chnewshovel_setDigMotionPhase(Actor *arg0, s32 arg1);
s32 chnewshovel_updateDigMotion(Actor *this);
s32 chnewshovel_checkDigCollision(Actor *actor);
int chnewshovel_isNearTarget(Actor *actor);
s16 chnewshovel_isBeingHit(void *arg0);
s32 chnewshovel_isTargetClose(Actor *actor);
void chnewshovel_playDigSound(s32 arg0);
void chnewshovel_spawnDirtParticles(Actor *actor);
s32 func_80800DC8_chnewshovel(s32 arg0);

Struct_chnewshovel_Anim D_80800F50_chnewshovel[10] = {
    { 0.0f, 0, 0 },
    { 0.94f, 0x1B8, 68 },
    { 0.94f, 0x1B8, 66 },
    { 0.6f, 0x1B9, 66 },
    { 0.9f, 0x1BA, 2 },
    { 3.0f, 0x1BB, 2 },
    { 0.6f, 0x1B9, 66 },
    { 0.94f, 0x1B8, 68 },
    { 0.0f, 0, 0 },
    { 0.94f, 0x1B8, 68 },
};

s32 D_80800FA0_chnewshovel[5] = { 0x00010000, 0x00070000, 0x00070000, 0x00080000, 0x00090000 };

Struct_chnewshovel_ActorData D_80800FB4_chnewshovel = {
    /*0x0*/ 0xA,
    /*0x2*/ 0x11A,
    /*0x4*/ 0x66F,
    /*0x6*/ 1,
    /*0x8*/ D_80800F50_chnewshovel,
    /*0xC*/ chnewshovel_update,
    /*0x10*/ func_80102EC0,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0x7D0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.6f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4305,
    /*0x26*/ 0x321,
    /*0x28*/ chnewshovel_freeExpression,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0x14,
    /*0x32*/ 0,
    /*0x34*/ chnewshovel_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8020,
    /*0x3E*/ 0x141D,
    /*0x40*/ chnewshovel_eventHandler,
    /*0x44*/ D_80800FA0_chnewshovel,
};

s32 D_80800FFC_chnewshovel[3] = { 0x00130407, 0x000D00F3, 0x010C0000 };
s32 D_80801008_chnewshovel[4] = { 0x0013041D, 0x000D014C, 0x01660016, 0x3A980000 };
s32 D_80801018_chnewshovel[3] = { 0x3E19999A, 0x3ECCCCCD, 0xBF800000 };
s32 D_80801024_chnewshovel[4] = { 0x001303FF, 0x000D00B3, 0x00CC0016, 0x3E800000 };
s32 D_80801034_chnewshovel[6] = { 0x00000000, 0x3E19999A, 0x3F000000, 0x3F800000, 0x3F800000, 0x3E19999A };
s32 D_8080104C_chnewshovel[6] = { 0x00000000, 0x00000000, 0x3F000000, 0x3F800000, 0x3F59999A, 0x00000000 };
s32 D_80801064_chnewshovel[4] = { 0x0021000D, 0x00F3010C, 0x00164650, 0x00000000 };

s32 D_80801074_chnewshovel[15] = {
    0x001D06A4, 0x00161000, 0x001BFDA8, 0xFDA80027, 0xFDA8FDA8, 0x02580258, 0x002D0096, 0x00C80022,
    0x000C0019, 0x00000000, 0x002B0099, 0x00CC0015, 0x000000B3, 0x000E000A, 0x000F0000,
};

s32 D_808010B0_chnewshovel[7] = { 0x00000003, 0x3F800000, 0x00010000, 0x0000006B, 0x3FB33333, 0x02120000, 0x00000000 };

ActorData* chnewshovel_getActorData()
{
    return &D_80800FB4_chnewshovel;
}

void chnewshovel_init(s32 arg0) {
    _subaddierouteDll_initSearchResult(arg0, actor_getAdditionalMem(arg0, 0), arg0 + 4);
    chnewshovel_setDigMotionPhase(arg0, 0);
}

void chnewshovel_update(Actor *actor) {
    s32 collision;
    Struct_chnewshovel_mem *mem;

    mem = actor_getAdditionalMem(actor, 0);
    if (actor->unk7A_2) {
        return;
    }
    _suexpression_update(_suexpression_get(actor), actor->marker, 0);
    collision = chnewshovel_updateDigMotion(actor);
    chnewshovel_playDigSounds(actor);
    switch (actor->unk70_10) {
        case 1:
            if (chnewshovel_isReadyToChase(actor)) {
                chnewshovel_setState(actor, 2);
            }
            break;
        case 2:
            if (actor_isAnimStopped(actor)) {
                chnewshovel_setState(actor, chnewshovel_isReadyToChase(actor) ? 3 : 1);
            }
            break;
        case 3:
            chnewshovel_isBeingHit(actor);
            if (chnewshovel_isReadyToChase(actor)) {
                character_getCoords(player_findCharacterNotInMask(0x10000), actor->actorDataf);
                if (mem->unkC == 2) {
                    chnewshovel_setState(actor, chnewshovel_isTargetClose(actor) ? 4 : 3);
                }
            } else if (mem->unkC == 2) {
                chnewshovel_setState(actor, 6);
            }
            break;
        case 4:
            if (chnewshovel_isReadyToChase(actor)) {
                character_getCoords(player_findCharacterNotInMask(0x10000), actor->actorDataf);
            }
            if (collision & 8) {
                actor->actorDataf[3] = 0.0f;
            }
            if (mem->unkC == 2) {
                chnewshovel_setState(actor, 5);
            }
            break;
        case 5:
            if (actor_isAnimStopped(actor)) {
                chnewshovel_setState(actor, chnewshovel_isReadyToChase(actor) ? 3 : (chnewshovel_isNearTarget(actor) ? 1 : 6));
            }
            break;
        case 6:
            if (chnewshovel_isReadyToChase(actor)) {
                if (mem->unkC == 2) {
                    chnewshovel_setState(actor, 3);
                }
            } else {
                if (chnewshovel_isNearTarget(actor)) {
                    actor->actorDataf[3] *= 0.9f;
                }
                if (mem->unkC == 2) {
                    chnewshovel_setState(actor, chnewshovel_isNearTarget(actor) ? 1 : 6);
                }
            }
            break;
    }
}

void chnewshovel_freeExpression(Actor* arg0) 
{
    _suexpression_free(arg0, 1);
}

s32 chnewshovel_eventHandler(Actor *actor, s32 arg1, Struct_chnewshovel_arg2 arg2) {
    s32 expression;
    Actor **target;
    s32 pad;
    f32 offset[3];

    switch (arg1) {
        case 0x1F:
            actor_preDraw(actor);
            modelRender_setAppendageVisibility(3, 1);
            break;
        case 0x95:
            expression = _suexpression_initActorData(actor, 1, 0x5A);
            _suexpression_setGazeAngleLimits(expression, 70.0f, 10.0f);
            _suexpression_setGazeJointWeights(expression, 1.0f, 1.0f);
            _subaddierouteDll_cacheRouteNodes(actor);
            break;
        case 0x40:
            target = *(Actor ***) &arg2;
            _chskeletonexplode_spawnAtCoordinates(actor, (*target)->position);
            actor_disableCollision(actor);
            _subaddieaudioquick_playSound(actor, actor->position, D_80800FFC_chnewshovel);
            _subaddiejoy_playRumble(actor, 0x3F800000, 0x3E800000);
            actor->unk64_24 = 0;
            break;
        case 0xF:
            _chskeletonexplode_setAppendageCount(actorList_getFromMarker(event_getPointerArg()), 3, 2);
            if (!actor_setStorageState(actor, 3)) {
                actor_mark_delete(actor);
            }
            break;
        case 0x8F:
            if (!arg2.unk0) {
                chnewshovel_setState(actor, 1);
            }
            break;
        case 2:
            if (!_subaddieDll_updateSurfaceRegion(actor)) {
                if (!actor_setStorageState(actor, 1)) {
                    _subaddiefade_startFadeOut(actor);
                }
            } else {
                chnewshovel_setState(actor, 6);
            }
            break;
        case 0x38:
            return func_80800DC8_chnewshovel(actor);
        case 0x94:
            actor = _suexpression_get(actor);
            if (!actor) {
                return 0;
            }
            ml_vec3f_clear(offset);
            _suexpression_getGazeAngles(actor, &offset[1], offset);
            event_setVector(offset);
            break;
        case 1:
            break;
        default:
            return 0;
    }
    return 1;
}

void chnewshovel_playDigSounds(s32 arg0) {
    s32 temp_v0;

    temp_v0 = actor_getAnimIndex();
    if (temp_v0 != 0x1BA) {
        if (temp_v0 == 0x1BB) {
            _subaddieaudioquick_playAtAnimTimes(arg0, arg0 + 4, D_80801008_chnewshovel, D_80801018_chnewshovel);
            if (actor_isAnimAt(arg0, 0x3F333333) != 0) {
                chnewshovel_playDigSound(arg0);
                chnewshovel_spawnDirtParticles(arg0);
            }
        }
    } else {
        _subaddieaudioquick_playAtAnimTime(arg0, arg0 + 4, D_80801024_chnewshovel, 0x3ECCCCCD);
    }
}

s32 chnewshovel_isReadyToChase(Actor *actor) {
    s32 character;

    if (actor->unk64_29) {
        return 1;
    }
    character = player_findCharacterNotInMask(0x10000);
    if (character == -1) {
        return 0;
    }
    if (!character_canReadInput(character)) {
        return 0;
    }
    if (!actor_isCharacterWithinRegion(actor, character)) {
        return 0;
    }
    if (!_suchase_isNearestActor(actor)) {
        return 0;
    }
    return 1;
}

s32 chnewshovel_setState(Actor *arg0, s32 arg1) {
    Struct_chnewshovel_6B0 *mem = actor_getAdditionalMem(arg0, 0);

    mem->unk10 = 0;
    switch (arg1) {
        case 1:
            func_80102424(arg0, arg1);
            chnewshovel_setDigMotionPhase(arg0, 0);
            break;
        case 2:
            func_80102424(arg0, arg1);
            break;
        case 3:
            func_80102424(arg0, arg1);
            chnewshovel_setDigMotionPhase(arg0, 1);
            break;
        case 4:
            character_getCoords(player_findCharacterNotInMask(0x10000), arg0->actorDataf);
            func_80102424(arg0, arg1);
            chnewshovel_setDigMotionPhase(arg0, 3);
            break;
        case 5:
            func_80102424(arg0, arg1);
            chnewshovel_setDigMotionPhase(arg0, 0);
            break;
        case 6:
            actor_getStoragePosition(arg0, arg0->actorDataf);
            func_80102424(arg0, arg1);
            chnewshovel_setDigMotionPhase(arg0, 1);
            break;
        default:
            func_80102424(arg0, arg1);
            break;
    }
    return 1;
}

int chnewshovel_setDigMotionPhase(Actor *arg0, s32 arg1) {
    Struct_chnewshovel_7F8 *local;
    f32 sp20;

    local = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    case 0:
        arg0->actorDataf[3] = 0;
        arg0->actorDataf[5] = 0;
        break;
    case 1:
        sp20 = arg0->scale * 450.0f;
        ml_vec3f_assign_value(&arg0->actorDataf[4], 0.0f, sp20, 0.0f);
        arg0->actorDataf[7] = (-sp20 - sp20) / 0.6f;
        break;
    case 2:
        chnewshovel_spawnDirtParticles(arg0);
        chnewshovel_playDigSound(arg0);
        arg0->actorDataf[3] = 0;
        arg0->actorDataf[5] = 0;
        break;
    case 3:
        sp20 = arg0->scale * 550.0f;
        ml_vec3f_assign_value(&arg0->actorDataf[4], 0.0f, sp20, 0.0f);
        arg0->actorDataf[7] = (-sp20 - sp20) / 0.765f;
        break;
    }
    local->unkC = arg1;
    return 1;
}

s32 chnewshovel_updateDigMotion(Actor *this) {
    Struct_chnewshovel_930 *local = (Struct_chnewshovel_930 *)actor_getAdditionalMem(this, 0);
    s32 flags = 0;

    switch (local->state) {
        case 0:
            break;
        case 1:
            this->actorDataf[3] = func_800F3780(actor_getAnimTimer(this), D_80801034_chnewshovel, 3) * 550.0f;
            flags = chnewshovel_checkDigCollision(this);
            if (actor_isAnimStopped(this) && (flags & 8)) {
                chnewshovel_setDigMotionPhase(this, 2);
            }
            break;
        case 2:
            break;
        case 3:
            this->actorDataf[3] = func_800F3780(actor_getAnimTimer(this), D_8080104C_chnewshovel, 3) * 600.0f;
            flags = chnewshovel_checkDigCollision(this);
            if (actor_isAnimStopped(this) && (flags & 8)) {
                chnewshovel_setDigMotionPhase(this, 2);
            }
            break;
    }
    return flags;
}

s32 chnewshovel_checkDigCollision(Actor *actor) {
    s32 collision;
    Struct_chnewshovel_mem *mem;
    f32 speed;

    mem = actor_getAdditionalMem(actor, 0);
    if (actor->unk64_29) {
        speed = _subaddiejoy_updateStickMovement(actor, &actor->unk54, 3);
        func_80102BF8(actor, 0.12f, 5.0f, 180.0f);
        collision = actor_moveWithScale(actor, 0x200025, speed);
        collision |= actor_updateMovement(actor, 0x4004);
    } else {
        actor->unk54 = func_80102D78(actor, actor->actorDataf);
        _subaddierouteDll_findOpenRouteDirection(actor, mem, actor->rotation[1], actor->unk54, 200.0f, 0x5000);
        func_80102BF8(actor, 0.12f, 5.0f, 180.0f);
        collision = actor_updateMovement(actor, 0x325);
        collision |= actor_updateMovement(actor, 0x4004);
    }
    return collision;
}

int chnewshovel_isNearTarget(Actor *actor) {
    f32 position[3];

    if (actor_getStoragePosition(actor, position)) {
        return ml_vec3f_distance_sq(actor->position, position) < 10000.0f;
    }
    return FALSE;
}

s16 chnewshovel_isBeingHit(void *arg0) {
    Struct_ch_newshovel_sp24 *sp24;

    sp24 = actor_getAdditionalMem(arg0, 0);
    if (!(((BF_w64_29 *)(arg0))->b)) {
        return 0;
    }
    if ((_subaddiejoy_getButtonFrames(arg0, 0) == 1) || (_subaddiejoy_getButtonFrames(arg0, 1) == 1) || (_subaddiejoy_getSideButtonFrames(arg0, 0) == 1)) {
        sp24->unk10 = 1;
    }
    return sp24->unk10;
}

s32 chnewshovel_isTargetClose(Actor *actor) {
    if (actor->unk64_29) {
        return chnewshovel_isBeingHit(actor);
    }
    if (ml_vec3f_distance_sq(actor->position, actor->actorDataf) > 40000.0f) {
        return 0;
    }
    return 1;
}

void chnewshovel_playDigSound(s32 arg0) {
    sfxsource_setSoundId(rand_percentChance(0.5f) != 0 ? 0x517 : 0x518);
    _subaddieaudioquick_playSound((Actor *)arg0, ((Actor *)arg0)->position, D_80801064_chnewshovel);
}

void chnewshovel_spawnDirtParticles(Actor *actor) {
    f32 position[3];
    u8 color[4];
    s32 emitter;

    if (actor->unk7C_12) {
        ml_vec3u8_copy(color, &actor->unk98);
        color[3] = 0xFF;
        ml_vec3f_copy(position, actor->position);
        position[1] -= 20.0f;
        emitter = func_800B53A4(3);
        func_800BABB8(emitter, actor->position, position, 0.8f, D_80801074_chnewshovel);
        particleEmitter_setColorRgb(emitter, color);
        particleEmitter_emitN(emitter, 3);
    }
}

s32 func_80800DC8_chnewshovel(s32 arg0) {
    event_setPointerArg(D_808010B0_chnewshovel);
    return 2;
}
