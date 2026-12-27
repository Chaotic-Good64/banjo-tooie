#include "common.h"

typedef struct {
    /* 0x00 */ u8 pad0[6];
    /* 0x06 */ u16 unk6;
    /* 0x08 */ u8 pad8[4];
    /* 0x0C */ s32 unkC;
} Struct_chflowerbaddie;

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
} Struct_chflowerbaddie_BCC;

Actor *actorList_getFromMarker(ActorMarker *);
ActorMarker *_suchase_getNearestActor(void);
f32 _subaddiejoy_updateStickMovement(Actor *, f32 *, s32);
f32 actor_getAnimTimer(Actor *);
f32 func_800F3780(f32, void *, s16);
f32 func_80102D78(Actor *, f32 *);
f32 time_getDelta(void);
s32 _subaddieDll_updateSurfaceRegion(Actor *);
s32 _subaddieaudioquick_playAtAnimTime(Actor *, f32 *, u32 *, f32);
s32 _subaddierouteDll_isUpdateFrame(Actor *);
s32 actor_isAnimStopped(Actor *);
s32 func_800B53A4(s32);
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
s32 sfxsource_play(u8);
s32 sfxsource_playSoundList(s32, void *, s32 *);
s32 actor_findReachedAnimTime(Actor *, f32 *);
s32 actor_setStorageState(Actor *, s32);
s32 actor_hasStorageState(Actor *);
s32 actor_isPositionWithinRegionHeightRange(Actor *, f32 *, f32, f32);
s32 player_isPointInTargetCylinder(f32 *, s32, s32, s32);
s32 timer_reachedZero(f32 *);
u8 _subaddieaudioquick_newSoundSource(Actor *, f32 *);
void *actor_getAdditionalMem(Actor *, u32);
void *event_getPointerArg(void);
void _chexploder_setActivePieces(Actor *, s16 *);
void _chexploder_queueAtMarkerPosition(Actor *, s16 *, s32);
void _chexploder_setVelocityRange(Actor *, f32, f32);
void _chexploder_setVerticalVelocityRange(Actor *, f32, f32);
void _chexploder_setBounceRange(Actor *, f32, f32);
void _chexploder_setAppendageVisibility(Actor *, s32, s32);
void _subaddieaudioloop_freeActorSource(Actor *);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
void _subaddierouteDll_cacheRouteNodes(Actor *);
void _subaddierouteDll_initSearchResult(Actor *, void *, f32 *);
void _subaddierouteDll_findOpenRouteDirection(Actor *, Struct_chflowerbaddie *, f32, f32, f32, s32);
void actor_mark_delete(Actor *);
void event_setVector(f32 *);
void event_setPointerArg(void *);
void func_80101870(Actor *, GraphicsBuffers *);
void func_80102424(Actor *, s32);
void actor_turnToIdealYaw(Actor *, f32);
void actor_getCenterPosition(Actor *, f32 *);
void actor_moveWithScale(Actor *, s32, f32);
void player_getCachedCoords(f32 *);
void ml_vec3f_assign_value(f32 *, f32, f32, f32);
void modelRender_setAppendageVisibility(s32, s32);
void particleEmitter_emitN(s32, s32);

void chflowerbaddie_spawnParticles(Actor *);
s32 chflowerbaddie_isReadyToChase(Actor *);
s32 chflowerbaddie_shouldStopChasing(Actor *);
void chflowerbaddie_playSound(Actor *, f32 *);
s32 chflowerbaddie_updateMovement(Actor *, Struct_chflowerbaddie *, f32);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chflowerbaddie_Anim;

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
} Struct_chflowerbaddie_ActorData;

void chflowerbaddie_update(Actor *actor);
void func_80105834(Actor *);
void chflowerbaddie_draw(Actor *actor, GraphicsBuffers *arg1);
void *func_80108ED0();
void chflowerbaddie_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chflowerbaddie_eventHandler(Actor *actor, s32 event, s32 arg2);

Struct_chflowerbaddie_Anim D_80800B70_chflowerbaddie[9] = {
    { 0.0f, 0, 0 },
    { 1.9f, 0x39D, 1 },
    { 1.9f, 0x39E, 2 },
    { 0.83f, 0x39F, 769 },
    { 0.75f, 0x3A0, 2 },
    { 0.96f, 0x3A1, 2 },
    { 1.9f, 0x39D, 1 },
    { 0.0f, 0, 0 },
    { 1.9f, 0x39D, 1 },
};

s16 D_80800BB8_chflowerbaddie[5][2] = {
    { 1, 0 },
    { 6, 0 },
    { 6, 0 },
    { 7, 0 },
    { 8, 0 },
};

Struct_chflowerbaddie_BCC D_80800BCC_chflowerbaddie[6] = {
    { 18, 1.5f, 253, 0 },
    { 1, 1.4f, 515, 0 },
    { 69, 1.8f, 70, 0 },
    { 81, 1.8f, 82, 0 },
    { 77, 1.8f, 78, 0 },
    { 73, 1.8f, 74, 0 },
};

Struct_chflowerbaddie_ActorData D_80800C14_chflowerbaddie = {
    /*0x0*/ 0x1A9,
    /*0x2*/ 0x46B,
    /*0x4*/ 0x895,
    /*0x6*/ 1,
    /*0x8*/ D_80800B70_chflowerbaddie,
    /*0xC*/ chflowerbaddie_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chflowerbaddie_draw,
    /*0x18*/ 0x7D0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.6f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x305,
    /*0x26*/ 0x221,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0x10,
    /*0x32*/ 0,
    /*0x34*/ chflowerbaddie_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8022,
    /*0x3E*/ 0x541D,
    /*0x40*/ chflowerbaddie_eventHandler,
    /*0x44*/ D_80800BB8_chflowerbaddie,
};

u32 D_80800C5C_chflowerbaddie[3] = { 0x001304D5, 0x000D00F3, 0x010C0000 };

f32 D_80800C68_chflowerbaddie[3][2] = {
    { 0.5f, 1.0f },
    { 0.75f, 0.2f },
    { 1.0f, 1.0f },
};

f32 D_80800C80_chflowerbaddie[5] = { 0.56f, 0.68f, 0.79f, 0.89f, -1.0f };
f32 D_80800C94_chflowerbaddie[5] = { 0.0f, 0.25f, 0.5f, 0.75f, -1.0f };

f32 D_80800CA8_chflowerbaddie[3][2] = {
    { 0.0f, 1.0f },
    { 0.5f, 0.2f },
    { 1.0f, 1.0f },
};

s32 D_80800CC0_chflowerbaddie[3] = { 0x00130484, 0x000D00F3, 0x010C0000 };

s32 D_80800CCC_chflowerbaddie[9] = {
    0x001D09DD, 0x00220180, 0x02000200, 0x02800015, 0x00000099, 0x00190000, 0x0007002D, 0x00320064,
    0x00000000,
};

s32 D_80800CF0_chflowerbaddie[5] = { 0x002B0166, 0x0199000E, 0x001E003C, 0x0020FF80, 0xFFBE0000 };
s32 D_80800D04_chflowerbaddie[5] = { 0x002B0199, 0x01CC000E, 0x003C0064, 0x002080C0, 0xFFBE0000 };
s32 D_80800D18_chflowerbaddie[4] = { 0x002B0133, 0x01660020, 0xFFFF40E0, 0x00000000 };
s32 D_80800D28_chflowerbaddie[6] = { 0x03060013, 0x03FF000D, 0x01260140, 0x00163A98, 0x00030000, 0x00000000 };

ActorData* chflowerbaddie_getActorData()
{
    return &D_80800C14_chflowerbaddie;
}

void chflowerbaddie_init(Actor *actor) {
    _subaddierouteDll_initSearchResult(actor, actor_getAdditionalMem(actor, 0), actor->position);
    actor->actorDataf[3] = 600.0f;
    actor->unk64_20 = FALSE;
}

void chflowerbaddie_update(Actor *actor) {
    Struct_chflowerbaddie *mem = actor_getAdditionalMem(actor, 0);

    if (actor->unk7A_2) {
        return;
    }
    player_getCachedCoords(actor->actorDataf);
    timer_reachedZero(&actor->unk58);
    switch (actor->unk70_10) {
        case 1:
            if (chflowerbaddie_isReadyToChase(actor)) {
                func_80102424(actor, 2);
            }
            break;
        case 2:
            if (actor_getAnimTimer(actor) > 0.1f) {
                actor->unk64_20 = TRUE;
            } else {
                actor->unk64_20 = FALSE;
            }
            chflowerbaddie_playSound(actor, D_80800C80_chflowerbaddie);
            _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80800C5C_chflowerbaddie, 0.15f);
            if (actor_getAnimTimer(actor) > 0.5f) {
                if (!chflowerbaddie_updateMovement(actor, mem, func_800F3780(actor_getAnimTimer(actor), D_80800C68_chflowerbaddie, 3))) {
                    break;
                }
            } else {
                if (actor->unk64_29) {
                    _subaddiejoy_updateStickMovement(actor, &actor->unk54, 3);
                } else {
                    actor->unk54 = func_80102D78(actor, actor->actorDataf);
                }
                actor_turnToIdealYaw(actor, time_getDelta() * 120.0f);
            }
            if (actor_isAnimStopped(actor)) {
                func_80102424(actor, 3);
            }
            break;
        case 3:
            chflowerbaddie_playSound(actor, D_80800C94_chflowerbaddie);
            if (actor->unk58 > 0.0f) {
                break;
            }
            chflowerbaddie_updateMovement(actor, mem, func_800F3780(actor_getAnimTimer(actor), D_80800CA8_chflowerbaddie, 3));
            break;
        case 4:
            _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80800C5C_chflowerbaddie, 0.08f);
            if (actor_getAnimTimer(actor) > 0.7f) {
                actor->unk64_20 = FALSE;
            } else {
                actor->unk64_20 = TRUE;
            }
            if (actor_isAnimStopped(actor)) {
                func_80102424(actor, 1);
            }
            break;
        case 5:
            if (actor_isAnimStopped(actor)) {
                if (!chflowerbaddie_isReadyToChase(actor)) {
                    func_80102424(actor, actor->unk64_20 ? 4 : 1);
                } else {
                    func_80102424(actor, actor->unk64_20 ? 3 : 2);
                }
            }
            break;
    }
}

s32 chflowerbaddie_eventHandler(Actor *actor, s32 event, s32 arg2) {
    s32 i;
    s16 assets[18];
    Actor *exploder;
    ActorMarker *marker;
    f32 offset[3];

    switch (event) {
        case 0x3E:
            actor->unk58 = 1.0f;
            break;
        case 0x3F:
            if (actor->unk70_10 == 5 || actor->unk7A_2) {
                break;
            }
            _subaddieaudioloop_freeActorSource(actor);
            func_80102424(actor, 5);
            actor->unk58 = 1.0f;
            break;
        case 0x40:
            marker = *(ActorMarker **)&arg2;
            _chexploder_queueAtMarkerPosition(actor, &marker->unk0->unk4, 4);
            _subaddieaudioloop_freeActorSource(actor);
            _subaddieaudioquick_playSound(actor, actor->position, D_80800CC0_chflowerbaddie);
            break;
        case 0x90:
            exploder = actorList_getFromMarker(event_getPointerArg());
            for (i = 0x44; i < 0x53; i++) {
                assets[i - 0x44] = i;
            }
            assets[i++ - 0x44] = 0x5B;
            assets[i++ - 0x44] = 0x5C;
            assets[i - 0x44] = -1;
            _chexploder_setAppendageVisibility(exploder, 2, 0);
            _chexploder_setAppendageVisibility(exploder, 3, 0);
            _chexploder_setAppendageVisibility(exploder, 4, 1);
            _chexploder_setAppendageVisibility(exploder, 5, 2);
            _chexploder_setAppendageVisibility(exploder, 6, 1);
            _chexploder_setActivePieces(exploder, assets);
            _chexploder_setVelocityRange(exploder, 600.0f, 800.0f);
            _chexploder_setVerticalVelocityRange(exploder, -800.0f, -600.0f);
            _chexploder_setBounceRange(exploder, 80.0f, 160.0f);
            chflowerbaddie_spawnParticles(actor);
            if (!actor_setStorageState(actor, 3)) {
                actor_mark_delete(actor);
            }
            break;
        case 0x95:
            _subaddierouteDll_cacheRouteNodes(actor);
            break;
        case 0x38:
            event_setPointerArg(D_80800BCC_chflowerbaddie);
            return 6;
        case 0x97:
            ml_vec3f_assign_value(offset, 0.0f, 300.0f, 0.0f);
            event_setVector(offset);
            break;
        case 2:
            if (!_subaddieDll_updateSurfaceRegion(actor)) {
                actor_setStorageState(actor, 1);
                actor->unk64_20 = FALSE;
            }
            break;
        default:
            return 0;
    }
    return 1;
}

void chflowerbaddie_draw(Actor *actor, GraphicsBuffers *arg1) {
    modelRender_setAppendageVisibility(3, actor->unk64_20 ? 1 : 0);
    modelRender_setAppendageVisibility(4, actor->unk64_20 ? 2 : 1);
    modelRender_setAppendageVisibility(5, 1);
    modelRender_setAppendageVisibility(6, 0);
    func_80101870(actor, arg1);
}

void chflowerbaddie_spawnParticles(Actor *actor) {
    f32 pos[3];
    s32 emitter;

    actor_getCenterPosition(actor, pos);
    emitter = func_800B53A4(1);
    func_800BABB8(emitter, pos, pos, actor->scale, D_80800CCC_chflowerbaddie);
    func_800BABB8(emitter, pos, pos, actor->scale, D_80800D18_chflowerbaddie);
    particleEmitter_emitN(emitter, 1);
    emitter = func_800B53A4(2);
    func_800BABB8(emitter, pos, pos, actor->scale, D_80800CCC_chflowerbaddie);
    func_800BABB8(emitter, pos, pos, actor->scale, D_80800CF0_chflowerbaddie);
    particleEmitter_emitN(emitter, 2);
    emitter = func_800B53A4(4);
    func_800BABB8(emitter, pos, pos, actor->scale, D_80800CCC_chflowerbaddie);
    func_800BABB8(emitter, pos, pos, actor->scale, D_80800D04_chflowerbaddie);
    particleEmitter_emitN(emitter, 4);
    actor->unk64_20 = FALSE;
}

s32 chflowerbaddie_isReadyToChase(Actor *actor) {
    if (actor->unk58 > 0.0f) {
        return FALSE;
    }
    if (actor->unk64_29) {
        return TRUE;
    }
    if (actor_hasStorageState(actor)) {
        return FALSE;
    }
    if (!_subaddierouteDll_isUpdateFrame(actor)) {
        return FALSE;
    }
    if (!player_isPointInTargetCylinder(actor->position, 1000, 500, -50)) {
        return FALSE;
    }
    if (!actor_isPositionWithinRegionHeightRange(actor, actor->position, 1000.0f, -200.0f)) {
        return FALSE;
    }
    return _suchase_getNearestActor() == actor->marker;
}

s32 chflowerbaddie_shouldStopChasing(Actor *actor) {
    if (actor->unk64_29) {
        return FALSE;
    }
    if (!_subaddierouteDll_isUpdateFrame(actor)) {
        return FALSE;
    }
    if (!player_isPointInTargetCylinder(actor->position, 1000, 500, -50)) {
        return TRUE;
    }
    if (!actor_isPositionWithinRegionHeightRange(actor, actor->position, 1000.0f, -200.0f)) {
        return TRUE;
    }
    return _suchase_getNearestActor() != actor->marker;
}

void chflowerbaddie_playSound(Actor *actor, f32 *arg1) {
    if (actor_findReachedAnimTime(actor, arg1)) {
        if (actor->unk5F == 0) {
            actor->unk5F = _subaddieaudioquick_newSoundSource(actor, actor->position);
            sfxsource_playSoundList(actor->unk5F, actor->position, D_80800D28_chflowerbaddie);
        }
        sfxsource_play(actor->unk5F);
    }
}

s32 chflowerbaddie_updateMovement(Actor *actor, Struct_chflowerbaddie *mem, f32 arg2) {
    f32 dt;
    f32 speed;

    dt = time_getDelta();
    if (actor->unk64_29) {
        speed = _subaddiejoy_updateStickMovement(actor, &actor->unk54, 3);
        actor_turnToIdealYaw(actor, dt * 120.0f);
        actor_moveWithScale(actor, 0x205025, speed * arg2);
    } else {
        if (_subaddierouteDll_isUpdateFrame(actor)) {
            actor->unk54 = func_80102D78(actor, actor->actorDataf);
            _subaddierouteDll_findOpenRouteDirection(actor, mem, actor->rotation[1], actor->unk54, 350.0f, 0x5000);
            mem->unkC = mem->unk6;
        }
        actor_turnToIdealYaw(actor, dt * 120.0f);
        actor_moveWithScale(actor, 0x5325, arg2);
    }
    if (chflowerbaddie_shouldStopChasing(actor)) {
        _subaddieaudioloop_freeActorSource(actor);
        func_80102424(actor, 4);
        return 0;
    }
    return 1;
}
