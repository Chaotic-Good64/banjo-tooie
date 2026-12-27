#include "common.h"
#include "core1/1E29B60.h"
#include "core2/1E8DFA0.h"
#include "core2/1E93440.h"
#include "core2/1E9A960.h"
#include "core2/1EA5180.h"
#include "core2/1EB2840.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ECD070.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC070.h"
#include "core2/1EDED00.h"
#include "core2/1EE06E0.h"
#include "core2/1EE1510.h"
#include "core2/1EE27C0.h"
#include "core2/1EE4270.h"
#include "core2/1EE5DF0.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"
#include "su/baddiejoy.h"
#include "su/baddierouteDll.h"

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chfactorydrums_Anim;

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
} Struct_chfactorydrums_ActorData;

typedef struct {
    f32 unk0[3];
} Struct_chfactorydrums_Vec3f;

typedef struct {
    u8 pad0[0x78];
    u32 pad78_3 : 29;
    u32 unk78_2 : 1;
    u32 pad78_0 : 2;
} Struct_chfactorydrums_actor;

typedef struct {
    u8 pad0[6];
    u16 pad6_9 : 7;
    u16 unk6_0 : 9;
} Struct_chfactorydrums_route;

f32 rand_fBounded(f32, f32);
f32 actor_getModelHeight(Actor *);
s32 actor_updateMovementUnlessHit(Actor *, s32, s32);
s32 _subaddiefind_findActorsByPropId(s32, Actor **, s32);
f32 _subaddiejoy_updateStickYaw(Actor *);

s32 chfactorydrums_isSpawnLimitOpen(Actor *actor);
void chfactorydrums_setState(Actor *actor, s32 arg1);
void chfactorydrums_init(Actor *arg0);
void chfactorydrums_update(Actor *actor);
void _chfactorydrums_spawnParticle(s32, f32 *);
void _chfactorydrums_spawnDust(s32, f32 *);
void chfactorydrums_spawnParticle(s32 arg0, f32 *arg1);
void chfactorydrums_spawnDust(s32 arg0, f32 *arg1);
s32 chfactorydrums_eventHandler(Actor *actor, s32 arg1, s32 arg2);

s32 D_80800FE0_chfactorydrums[5] = { 0x00010000, 0x00080000, 0x00080000, 0x00070000, 0x00090000 };

Struct_chfactorydrums_Anim D_80800FF4_chfactorydrums[10] = {
    { 0.0f, 0, 0 },
    { 0.467f, 0x2AC, 68 },
    { 0.467f, 0x2AC, 66 },
    { 0.287f, 0x2A7, 1 },
    { 0.467f, 0x2AC, 146 },
    { 0.66f, 0x2AB, 66 },
    { 0.66f, 0x2AB, 66 },
    { 0.66f, 0x2AB, 98 },
    { 0.467f, 0x2AC, 68 },
    { 0.467f, 0x2AC, 68 },
};

s32 D_80801044_chfactorydrums[15] = {
    0x00000003, 0x4019999A, 0x01010000, 0x00000001, 0x4019999A, 0x01120000, 0x0000000A, 0x3FC00000,
    0x02030000, 0x00000018, 0x3FC00000, 0x02030000, 0x0000002A, 0x3F99999A, 0x026C0000,
};

s32 D_80801080_chfactorydrums[3] = { 0x001304DC, 0x001636B0, 0x00000000 };
Struct_chfactorydrums_Vec3f D_8080108C_chfactorydrums = { { 0.0f, 0.5f, -1.0f } };
s32 D_80801098_chfactorydrums[6] = { 0x001304D5, 0x00163E80, 0x000D00CC, 0x00E60001, 0x00C81770, 0x00000000 };

Vec2f D_808010B0_chfactorydrums[6] = {
    { 0.0f, 0.2f }, { 0.15f, 1.0f }, { 0.35f, 0.8f },
    { 0.5f, 0.2f }, { 0.65f, 1.0f }, { 0.85f, 0.8f },
};

f32 D_808010E0_chfactorydrums[3] = { 1.1f, -0.0014f, 0.35f };

s32 D_808010EC_chfactorydrums[18] = {
    0x001D09C9, 0x00161000, 0x002B0180, 0x03000022, 0x00800100, 0x05000A00, 0x00150033, 0x004C0019,
    0x00000007, 0x002CFFD8, 0x0032FFD8, 0x00280096, 0x00280020, 0xFFFFFF50, 0x000AFFD8, 0x0000FFD8,
    0x002800C8, 0x00280000,
};

s32 D_80801134_chfactorydrums[18] = {
    0x001D09D0, 0x00161000, 0x002B0180, 0x03000022, 0x00800100, 0x05000A00, 0x00150033, 0x004C0019,
    0x00000007, 0x002CFFD8, 0x0032FFD8, 0x00280096, 0x00280020, 0x00F00350, 0x000AFFD8, 0x0000FFD8,
    0x002800C8, 0x00280000,
};

s32 D_8080117C_chfactorydrums[15] = {
    0x00140016, 0x1406002B, 0x02000300, 0x002D0258, 0x0320001B, 0xF448F63C, 0x00230100, 0x0031FFEC,
    0xFFFB000B, 0x00190019, 0x00320000, 0x00150000, 0x00B30004, 0x008C0007, 0x00040000,
};

s32 D_808011B8_chfactorydrums[5] = { 0x001304C8, 0x00165DC0, 0x000100C8, 0x1770000A, 0x014C0000 };

s32 D_808011CC_chfactorydrums[15] = {
    0x001D09D0, 0x00161000, 0x002B0180, 0x02000022, 0x00800100, 0x05000A00, 0x00150000, 0x004C0019,
    0x00000007, 0x002CFFD8, 0x0032FFD8, 0x00280096, 0x00280020, 0x00F00350, 0x00000000,
};

s32 D_80801208_chfactorydrums[18] = {
    0x001D09C9, 0x00161000, 0x002B0180, 0x03000022, 0x00800100, 0x05000A00, 0x00150033, 0x004C0019,
    0x00000007, 0x002CFFD8, 0x0032FFD8, 0x00280096, 0x00280020, 0xFFFFFF50, 0x000AFFD8, 0x0000FFD8,
    0x002800C8, 0x00280000,
};

f32 D_80801250_chfactorydrums[3] = { 0.0f, 250.0f, 0.0f };

Struct_chfactorydrums_ActorData D_8080125C_chfactorydrums = {
    /*0x0*/ 0x115,
    /*0x2*/ 0x3F0,
    /*0x4*/ 0x7CF,
    /*0x6*/ 1,
    /*0x8*/ D_80800FF4_chfactorydrums,
    /*0xC*/ chfactorydrums_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0xBB8,
    /*0x1A*/ 0,
    /*0x1C*/ 1.5f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4385,
    /*0x26*/ 0x221,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0xC,
    /*0x32*/ 0,
    /*0x34*/ chfactorydrums_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8002,
    /*0x3E*/ 0x541D,
    /*0x40*/ chfactorydrums_eventHandler,
    /*0x44*/ D_80800FE0_chfactorydrums,
};

s32 chfactorydrums_isSpawnLimitOpen(Actor *actor) {
    Actor *list[10];
    s32 i;
    s32 n;
    s32 count = 0;

    n = _subaddiefind_findActorsByPropId(0x3FF, list, 10);
    for (i = 0; i < n; i++) {
        if (gcbound_findPointInRegion(list[i]->position, actor->unk70_25 - 1, actor->unk70_4 - 1)) {
            count++;
        }
    }
    n = _subaddiefind_findActorsByPropId(0x3F0, list, 10);
    for (i = 0; i < n; i++) {
        if (list[i]->unk70_10 == 5 && gcbound_findPointInRegion(list[i]->position, actor->unk70_25 - 1, actor->unk70_4 - 1)) {
            count++;
        }
    }
    return count < (s32)actor->unk74_7 - 0x32;
}

s32 chfactorydrums_isPlayerUnflanked(Actor *arg0) {
    Actor *sp88[10];
    s32 i;
    s32 count;
    s32 result = TRUE;
    f32 sp70[3];
    f32 sp64[3];
    f32 sp58[3];

    count = _subaddiefind_findActorsByPropId(0x3F0, sp88, 10);
    for (i = 0; i < count; i++) {
        if ((sp88[i]->unk70_10 == 3 || sp88[i]->unk70_10 == 5) && arg0 != sp88[i]) {
            character_getCoords(character_getActiveIndex(), sp70);
            ml_vec3f_copy(sp58, sp88[i]->position);
            ml_vec3f_copy(sp64, arg0->position);
            ml_vec3f_subtract(sp58, sp70);
            ml_vec3f_subtract(sp64, sp70);
            ml_vec3f_normalizeMagnitude(sp58);
            ml_vec3f_normalizeMagnitude(sp64);
            result &= (sp58[0] * sp64[0] + sp58[1] * sp64[1] + sp58[2] * sp64[2]) <= 0.0f;
            if (!result) {
                return FALSE;
            }
        }
    }
    return result;
}

void chfactorydrums_updateSpawnState(Actor *actor) {
    if (actor->unk64_29) {
        if (main_getFrameCountBits(7) && actor->unk74_7 != 0x32 && chfactorydrums_isSpawnLimitOpen(actor) && _subaddiejoy_getButtonFrames(actor, 1)) {
            func_80102424(actor, 5);
        }
    } else if (timer_reachedZero_dupe(&actor->unk58) && main_getFrameCountBits(7)) {
        if (actor->unk74_7 != 0x32 && chfactorydrums_isSpawnLimitOpen(actor)) {
            func_80102424(actor, 5);
        }
        actor->unk58 = rand_fBounded(3.0f, 5.0f);
    }
}

void chfactorydrums_init(Actor *arg0) {
    _subaddierouteDll_initSearchResult(arg0, actor_getAdditionalMem(arg0, 0), arg0->position);
}

void chfactorydrums_update(Actor *actor) {
    Struct_chfactorydrums_Vec3f sp54;
    f32 speed;
    Struct_chfactorydrums_route *route;
    s32 lidEmitter;
    s32 baseEmitter;
    s32 sideEmitter;

    if (actor->unk70_10 != 7) {
        player_setClimbParams(actor, actor->position, 0.5f);
    }
    if (((Struct_chfactorydrums_actor *)actor)->unk78_2) {
        return;
    }
    switch (actor->unk70_10) {
        case 1:
            if (actor->unk64_29) {
                if (_subaddiejoy_updateStickYaw(actor) >= 0.1f) {
                    chfactorydrums_setState(actor, 2);
                }
                chfactorydrums_updateSpawnState(actor);
            } else if (timer_reachedZero_dupe(&actor->unk58) && actor_isWithinActiveRegion(actor) && chfactorydrums_isPlayerUnflanked(actor)) {
                chfactorydrums_setState(actor, 2);
            }
            break;
        case 2:
            _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80801098_chfactorydrums, 0.5f);
            if (actor_isAnimStopped(actor)) {
                chfactorydrums_setState(actor, 3);
                actor->unk58 = rand_fBounded(3.0f, 5.0f);
            }
            if (actor->unk64_29) {
                _subaddiejoy_updateStickYaw(actor);
                actor_turnToIdealYawWithEase(actor, 1.5f, 1.0f, 20.0f);
            }
            break;
        case 3:
            sp54 = D_8080108C_chfactorydrums;
            if (actor_findReachedAnimTime(actor, sp54.unk0)) {
                sfxsource_playPackedAtPosition((((u32)(rand_fBounded(1.0f, 1.1f) * 1023.0f) & 0x7FF) << 21) + 0xFA45A, actor->position, 0x04B000FA);
            }
            if (actor->unk64_29) {
                speed = _subaddiejoy_updateStickYaw(actor);
                actor_turnToIdealYawWithEase(actor, 1.5f, 1.0f, 20.0f);
                actor->actorDataf[3] = speed * 600.0f;
                actor_updateMovementUnlessHit(actor, 0x201015, 0x20);
                actor_setAnimDuration(actor, ml_mapRange_f(actor->actorDataf[3], 500.0f, 600.0f, 0.467f, 0.35025f));
                chfactorydrums_updateSpawnState(actor);
            } else {
                route = actor_getAdditionalMem(actor, 0);
                if (_subaddierouteDll_isUpdateFrame(actor)) {
                    if (actor_isWithinActiveRegion(actor) && chfactorydrums_isPlayerUnflanked(actor)) {
                        actor->unk54 = player_getCharacterYawFromActor(actor, character_getActiveIndex());
                    } else {
                        chfactorydrums_setState(actor, 4);
                    }
                    _subaddierouteDll_findOpenRouteDirection(actor, route, actor->rotation[1], actor->unk54, 200.0f, 0x4802);
                    actor->unk6C_0 = route->unk6_0;
                }
                actor->actorDataf[3] = ml_moveTowards_f(actor->actorDataf[3], actor->unk50, time_getDelta() * 500.0f);
                _subaddierouteDll_updateIdealYaw(actor, route, actor->unk6C_0, 0.3f, 1.0f, 200.0f);
                actor_moveWithScale(actor, 0x305425, func_800F3780(actor_getAnimTimer(actor), D_808010B0_chfactorydrums, 6));
                actor_setAnimDurationByDistance(actor, *(Struct_801026CC *)D_808010E0_chfactorydrums, actor->actorDataf[3]);
                chfactorydrums_updateSpawnState(actor);
            }
            break;
        case 4:
            _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80801098_chfactorydrums, 0.5f);
            if (actor_isAnimStopped(actor) && !((Struct_chfactorydrums_actor *)actor)->unk78_2) {
                actor->unk58 = 1.5f;
                chfactorydrums_setState(actor, 1);
            }
            break;
        case 5:
            _subaddieaudioloop_update(actor, actor->position, actor_getAnimTimer(actor) > 0.3f && actor_getAnimTimer(actor) < 1.0f, D_80801080_chfactorydrums);
            _subaddieaudioloop_setPitch(actor, ml_mapNormal_f(ml_map_f(actor_getAnimTimer(actor), 0.3f, 1.0f, 0.0f, 1.0f), 1.2f, 0.9f));
            if (actor_isAnimAt(actor, 0.5f)) {
                func_80108B04(actor, 0);
            } else if (actor_isAnimStopped(actor)) {
                _subaddieaudioloop_freeActorSource(actor);
                if (actor->unk64_29) {
                    chfactorydrums_setState(actor, 3);
                } else if (actor_isWithinActiveRegion(actor)) {
                    chfactorydrums_setState(actor, 3);
                } else {
                    chfactorydrums_setState(actor, 4);
                }
            }
            break;
        case 6:
            lidEmitter = func_800B53A4(2);
            baseEmitter = func_800B53A4(2);
            sideEmitter = func_800B53A4(6);
            func_800BABB8(lidEmitter, actor->position, actor->position, 1.0f, D_8080117C_chfactorydrums);
            func_800BA670((unkStruct800BA198 *)lidEmitter, 0x88C);
            particleEmitter_setMinHeight((unkStruct800BA198 *)lidEmitter, (s16)(actor->position[1] + 35.0f));
            particleEmitter_emitN(lidEmitter, 2);
            func_800BABB8(baseEmitter, actor->position, actor->position, 1.0f, D_8080117C_chfactorydrums);
            func_800BA670((unkStruct800BA198 *)baseEmitter, 0x88D);
            particleEmitter_setMinHeight((unkStruct800BA198 *)baseEmitter, (s16)(actor->position[1] + 35.0f));
            particleEmitter_emitN(baseEmitter, 2);
            func_800BABB8(sideEmitter, actor->position, actor->position, 1.0f, D_8080117C_chfactorydrums);
            func_800BA670((unkStruct800BA198 *)sideEmitter, 0x88B);
            particleEmitter_setPositionCallback((unkStruct800BA198 *)sideEmitter, (s32)(actor->unk74_7 != 0x32 ? _chfactorydrums_spawnParticle : _chfactorydrums_spawnDust));
            particleEmitter_setMinHeight((unkStruct800BA198 *)sideEmitter, (s16)(actor->position[1] + 35.0f));
            particleEmitter_emitN(sideEmitter, 6);
            _subaddieaudioquick_playSound(actor, actor->position, D_808011B8_chfactorydrums);
            if (actor->unk74_7 != 0x32) {
                if (chfactorydrums_isSpawnLimitOpen(actor)) {
                    func_80108B04(actor, 0);
                }
                particleEmitter_spawnFromCommands(actor->position, NULL, actor->scale, 3, D_80801134_chfactorydrums);
            } else {
                particleEmitter_spawnFromCommands(actor->position, NULL, actor->scale, 3, D_808010EC_chfactorydrums);
            }
            chfactorydrums_setState(actor, 7);
            break;
        case 7:
        case 8:
        case 9:
            break;
    }
}

void chfactorydrums_spawnParticle(s32 arg0, f32 *arg1) {
    particleEmitter_spawnFromCommands(arg1, NULL, 1.0f, 1, D_808011CC_chfactorydrums);
}

void chfactorydrums_spawnDust(s32 arg0, f32 *arg1) {
    particleEmitter_spawnFromCommands(arg1, NULL, 1.0f, 1, D_80801208_chfactorydrums);
}

void chfactorydrums_setState(Actor *arg0, s32 arg1) {
    switch (arg1) {
    case 1:
        actor_enableCollision(arg0);
        arg0->unk64_16 = TRUE;
        arg0->unk58 = rand_fBounded(0.5f, 2.0f);
        arg0->actorDataf[3] = 0.0f;
        break;
    case 3:
        actor_setAnimDuration(arg0, 0.467f);
        arg0->actorDataf[3] = 0.0f;
        arg0->unk50 = 500.0f;
        break;
    case 7:
        actor_setStorageState(arg0, 3);
        break;
    }
    func_80102424(arg0, arg1);
}

typedef struct {
    u8 pad0[0x16];
    u16 unk16;
} Struct_chfactorydrums_marker;

s32 chfactorydrums_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    Actor *child;

    switch (arg1) {
        case 0x3E:
        case 0x3F:
            if (!actor->unk64_29 && !actor->unk7A_2) {
                chfactorydrums_setState(actor, 4);
            }
            if (actor->unk70_10 != 4) {
                sfxsource_playPackedAtPosition(0x7FEFA417, actor->position, 0x04B000FA);
            }
            return 1;
        case 0x40:
            chfactorydrums_setState(actor, 6);
            return 1;
        case 1:
            chfactorydrums_setState(actor, 2);
            return 1;
        case 2:
            chfactorydrums_setState(actor, 8);
            return 1;
        case 0x3D:
            child = func_80108528(0x3FF, actor->position, 0, &actor);
            child->position[1] += actor_getModelHeight(actor);
            return 1;
        case 0x38:
            event_setPointerArg(D_80801044_chfactorydrums);
            return 5;
        case 0x95:
            _subaddierouteDll_cacheRouteNodes(actor);
            if (actor->unk74_7 == 0x32) {
                func_80103140(actor, 0x7D0, ((Struct_chfactorydrums_marker *) actor->marker)->unk16);
            }
            chfactorydrums_setState(actor, 1);
            return 1;
        case 0x97:
            event_setVector(D_80801250_chfactorydrums);
            return 1;
    }
    return 0;
}

ActorData* chfactorydrums_getActorData()
{
    return &D_8080125C_chfactorydrums;
}
