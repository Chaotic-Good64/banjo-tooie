#include "common.h"
#include "gameflags.h"
#include "ch/baddiesetup.h"
#include "ch/door.h"
#include "ch/doormake.h"
#include "su/baddieDll.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/baddiefx.h"
#include "su/baddiejoy.h"
#include "su/baddierouteDll.h"
#include "su/baddieskeleton.h"
#include "su/baddietaxi.h"
#include "core1/1E2B200.h"
#include "core2/1EA1DA0.h"
#include "core2/1EA4CD0.h"
#include "core2/1EA5180.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1EB5980.h"
#include "core2/1EB5E70.h"
#include "core2/1EC8070.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECD070.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC070.h"
#include "core2/1EDC7B0.h"
#include "core2/1EE06E0.h"
#include "core2/1EE27C0.h"
#include "core2/1EE4270.h"
#include "core2/1EE5DF0.h"

typedef struct {
    u32 unk0[3];
} Struct_chfactorybattery_color;

// The actor, with the light it owns at 0x50 and a two bit field at 0x64.
typedef struct {
    /* 0x00 */ ActorMarker *marker;
    /* 0x04 */ u8 pad4[0x4C];
    /* 0x50 */ s32 light;
    /* 0x54 */ u8 pad54[0x10];
    /* 0x64 */ u32 pad64_29 : 3;
    /* 0x64 */ u32 unk64_27 : 2;
    /* 0x64 */ u32 pad64_0 : 27;
    /* 0x68 */ u8 pad68[8];
    /* 0x70 */ u32 pad70_16 : 16;
    /* 0x70 */ u32 unk70_10 : 6;
    /* 0x70 */ u32 pad70_0 : 10;
    /* 0x74 */ u8 pad74[5];
    /* 0x79 */ u8 unk79_4 : 4;
    /* 0x79 */ u8 pad79_0 : 4;
} Struct_chfactorybattery_actor;

typedef struct {
    u8 pad0[6];
    u16 unk6;
} Struct_chfactorybattery_route;

s32 _gccubesearch_findNearestPosition3D(f32 *, s32, f32 *, Actor *);
void _subaddiefx_updateParticles(Actor *, s32, s16 *);
f32 _subaddiejoy_updateStickYaw(Actor *);
s32 _subaddietaxi_updateTransition(Actor *, s32);
s32 _subaddietaxi_loadLocation(Actor *, s32);
void _subaddietaxi_saveLocation(Actor *, s32);
s32 _subaddietaxi_updateFall(Actor *, s32);
s32 _chdoormake_openAlongPitch(Actor *, f32, s32, s32);
void *_chfactorybattery_entrypoint_0(void);
void character_pushOutOfCylinder(u32, f32 *, f32, f32, f32);
f32 actor_getModelRadius(Actor *);
f32 actor_getModelHeight(Actor *);
s32 actor_isAtIdealYaw(Actor *);
s32 func_80103140(Actor *, u16, u16);
s32 actor_updateMovementUnlessHit(Actor *, s32, s32);
s32 actor_isWithinHorizontalRangeOfPlayer(f32 *, s32);
s32 chfactorybattery_snapToSpawnPosition(Actor *actor);
void chfactorybattery_handleTaxiEvent(Actor *actor, s32 arg1);
s32 chfactorybattery_initBattery(Actor *actor);
s32 chfactorybattery_isBatteryReturned(void);
s32 chfactorybattery_getMapFlag(void);
int chfactorybattery_isFactoryMap(void);
s32 chfactorybattery_isBatteryComplete(Actor *actor);
f32 chfactorybattery_getSpawnPosition(f32 *position);
s32 chfactorybattery_getRouteId(Actor *actor);
void chfactorybattery_initLight(Struct_chfactorybattery_actor *actor);
void chfactorybattery_updateLight(Struct_chfactorybattery_actor *actor);
void chfactorybattery_setLightMode(Actor *actor);
void chfactorybattery_updateSounds(Actor *actor);
void chfactorybattery_pushPlayerOut(Actor *actor);
void chfactorybattery_setState(Actor *actor, s32 state);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chfactorybattery_Anim;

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
} Struct_chfactorybattery_ActorData;

s32 chfactorybattery_checkTaxiDestination(s32 arg0, f32 *arg1, f32 *arg2);
void chfactorybattery_queueTaxiSpawn(s32 arg0, s32 *arg1, u32 arg2, ActorMarker *arg3);
void chfactorybattery_updateState(Actor *actor);
void chfactorybattery_freeEffects(Actor *actor);
s32 chfactorybattery_handleEvent(Actor *actor, s32 arg1, s32 arg2);
void chfactorybattery_update(Actor *actor);
void chfactorybattery_init(Actor *actor);
void chfactorybattery_eventHandler(Actor *actor, s32 arg1, s32 arg2);

s32 D_80801AB0_chfactorybattery[5] = { 0x00060000, 0x000B0000, 0x00000000, 0x00000000, 0x000C0000 };

Struct_chfactorybattery_Anim D_80801AC4_chfactorybattery[14] = {
    { 0.0f, 0, 0 },
    { 0.467f, 0x2CC, 1 },
    { 0.467f, 0x2CC, 1 },
    { 0.467f, 0x2CC, 1 },
    { 0.467f, 0x2CC, 1 },
    { 0.467f, 0x2CC, 1 },
    { 0.467f, 0x2CB, 1 },
    { 0.467f, 0x2CC, 1 },
    { 0.467f, 0x2CB, 1 },
    { 0.467f, 0x2CC, 1 },
    { 0.467f, 0x2CB, 1 },
    { 0.467f, 0x2CB, 1 },
    { 0.467f, 0x2CB, 1 },
    { 0.467f, 0x2CC, 1 },
};

void *D_80801B34_chfactorybattery[2] = {
    chfactorybattery_checkTaxiDestination,
    chfactorybattery_queueTaxiSpawn,
};

Struct_chfactorybattery_color D_80801B3C_chfactorybattery = { { 200, 200, 200 } };
Struct_chfactorybattery_color D_80801B48_chfactorybattery = { { 0, 0, 0 } };
Struct_chfactorybattery_color D_80801B54_chfactorybattery = { { 40, 200, 255 } };
u32 D_80801B60_chfactorybattery[6] = { 0x001304D5, 0x00162710, 0x000D00CC, 0x00E60001, 0x00C81770, 0x00000000 };
u32 D_80801B78_chfactorybattery[4] = { 0x0013052E, 0x000D0133, 0x01660016, 0x36B00000 };

f32 D_80801B88_chfactorybattery[4][2] = {
    { 0.0f, 0.0f },
    { 0.4f, 0.0f },
    { 0.8f, 1.0f },
    { 1.0f, 0.0f },
};

Struct_chfactorybattery_ActorData D_80801BA8_chfactorybattery = {
    /*0x0*/ 0x124,
    /*0x2*/ 0x28C,
    /*0x4*/ 0x7E4,
    /*0x6*/ 6,
    /*0x8*/ D_80801AC4_chfactorybattery,
    /*0xC*/ chfactorybattery_updateState,
    /*0x10*/ func_80105834,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0x7D0,
    /*0x1A*/ 0,
    /*0x1C*/ 1.5f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x84,
    /*0x26*/ 0x165,
    /*0x28*/ chfactorybattery_freeEffects,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x5405,
    /*0x40*/ chfactorybattery_handleEvent,
    /*0x44*/ D_80801AB0_chfactorybattery,
};

ActorData D_80801BF0_chfactorybattery = {
    /*0x0*/ 0x11A,
    /*0x2*/ 0x3FB,
    /*0x4*/ 0x87B,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chfactorybattery_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x7D0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4000,
    /*0x26*/ 0xC00,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfactorybattery_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x6412,
    /*0x40*/ chfactorybattery_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void *chfactorybattery_entrypoint_0(void) {
    return D_80801B34_chfactorybattery;
}

s32 chfactorybattery_snapToSpawnPosition(Actor *actor) {
    f32 sp24[3];
    s32 sp20;

    sp20 = _gccubesearch_findNearestPosition3D(sp24, 0x28C, actor->position, actor);
    ml_vec3f_copy(actor->position, sp24);
    return sp20;
}

void chfactorybattery_handleTaxiEvent(Actor *actor, s32 arg1) {
    f32 pos[3];

    switch (taxi_getState(arg1)) {
        case 1:
            actor->unk6C_0 = arg1;
            actor_setScale(actor, 0.45f);
            chfactorybattery_setState(actor, 6);
            actor->unk64_24 = TRUE;
            break;
        case 3:
            actor->unk6C_0 = arg1;
            actor_setScale(actor, 0.45f);
            _subaddietaxi_startFall(actor, arg1, 4);
            break;
        case 4:
            actor->rotation[1] = chfactorybattery_getSpawnPosition(pos);
            actor->unk6C_0 = arg1;
            actor_setScale(actor, 0.45f);
            _subaddietaxi_startTransition(actor, arg1, pos, 3);
            break;
        case 6:
            break;
    }
    if (actor != NULL && actor->unk6C_21 == 0) {
        actor->unk6C_0 = arg1;
    }
}

void chfactorybattery_queueTaxiSpawn(s32 arg0, s32 *arg1, u32 arg2, ActorMarker *arg3) {
    void *unused = &arg0;

    _chbaddiesetup_addCallbackWithSixArgs((s32 *)&_subaddietaxi_spawn, arg0, arg1[0], arg1[1], arg1[2], arg2, arg3);
}

s32 chfactorybattery_initBattery(Actor *actor) {
    actor_setScale(actor, 0.45f);
    actor_setCollisionScale(actor, 0.6f);
    if (actor->unk7A_5) {
        if (chfactorybattery_getRouteId(actor)) {
            if (!chfactorybattery_isBatteryComplete(actor)) {
                if (_subaddietaxi_claimRouteAndSaveDestination(actor, chfactorybattery_getRouteId(actor), (s32 *)&_chfactorybattery_entrypoint_0, 3)) {
                    actor->unk64_24 = TRUE;
                } else {
                    actor_mark_delete(actor);
                    return FALSE;
                }
            } else {
                actor_mark_delete(actor);
                return FALSE;
            }
        } else {
            actor->unk64_24 = FALSE;
            ((Struct_chfactorybattery_actor *)actor)->unk64_27 = 0;
            if (chfactorybattery_isBatteryReturned()) {
                chfactorybattery_setState(actor, 0xD);
            } else {
                actor_mark_delete(actor);
                return FALSE;
            }
        }
    } else {
        if (chfactorybattery_getRouteId(actor)) {
            if (chfactorybattery_isBatteryComplete(actor)) {
                actor_mark_delete(actor);
                return FALSE;
            }
        } else {
            actor_mark_delete(actor);
            return FALSE;
        }
    }
    chfactorybattery_initLight(actor);
    chfactorybattery_setState(actor, actor->unk70_10);
    if (actor->unk70_10 != 3 && actor->unk70_10 != 4 && actor->unk70_10 != 5 && actor->unk70_10 != 0xD) {
        if (actor->unk70_25 == 0 || actor->unk70_4 == 0) {
            chfactorybattery_snapToSpawnPosition(actor);
            _subaddieDll_updateActorSurface(actor);
        }
        _subaddierouteDll_cacheRouteNodes(actor);
    }
    return TRUE;
}

s32 chfactorybattery_checkTaxiDestination(s32 arg0, f32 *arg1, f32 *arg2) {
    if (!chfactorybattery_isBatteryReturned() && chfactorybattery_isFactoryMap()) {
        chfactorybattery_getSpawnPosition(arg2);
        if (ml_vec3f_distance(arg2, arg1) < 1000.0f) {
            return 2;
        }
        return 1;
    }
    return 1;
}

s32 chfactorybattery_isBatteryReturned(void) {
    s32 temp_v0;

    temp_v0 = chfactorybattery_getMapFlag();
    if (temp_v0 != 0) {
        return flag_getValue(temp_v0);
    }
    return 0;
}

s32 chfactorybattery_getMapFlag(void) {
    switch (map_getCurrent()) {
    case 0x101: return 0x1B0;
    case 0x106: return 0x1B1;
    case 0x109: return 0x1B2;
    case 0x10B: return 0x1B3;
    default: return 0;
    }
}

int chfactorybattery_isFactoryMap(void) {
    s32 var_v0;

    return (map_getCurrent() == 0x101) || ((map_getCurrent() == 0x106) || ((map_getCurrent() == 0x109) || (map_getCurrent() == 0x10B)));
}

s32 chfactorybattery_isBatteryComplete(Actor *actor) {
    return flag_getValue(chfactorybattery_getRouteId(actor) + 0x1B1);
}

f32 chfactorybattery_getSpawnPosition(f32 *position) {
    switch (map_getCurrent()) {
        case 0x101:
            ml_vec3f_assign_value(position, 2521.0f, 750.0f, -2529.0f);
            return 310.0f;
        case 0x106:
            ml_vec3f_assign_value(position, 6303.0f, 1550.0f, -986.0f);
            return 180.0f;
        case 0x109:
            ml_vec3f_assign_value(position, -293.0f, 50.0f, 2634.0f);
            return 180.0f;
        case 0x10B:
            ml_vec3f_assign_value(position, 3678.0f, 350.0f, -1994.0f);
            return 90.0f;
        default:
            return 0.0f;
    }
}

s32 chfactorybattery_getRouteId(Actor *actor) {
    switch (actor->unk6C_21) {
        case 0x51:
            return 3;
        case 0x5C:
            return 4;
        case 0x63:
            return 5;
        case 0x65:
            return 6;
        case 0:
            return actor->unk6C_0;
        default:
            return 0;
    }
}

void chfactorybattery_initLight(Struct_chfactorybattery_actor *actor) {
    f32 range[2];
    s32 light;

    range[0] = actor_getModelRadius((Actor *)actor) * 2.0f;
    range[1] = actor_getModelRadius((Actor *)actor) * 4.0f;
    light = light_createNew();
    actor->light = light;
    if (light) {
        light_setFlags(actor->light, 3);
        light_setRange(actor->light, range);
        light_setEnabled(actor->light, 0);
    }
}

void chfactorybattery_updateLight(Struct_chfactorybattery_actor *actor) {
    f32 sp5C[3];

    if (_subaddieskeleton_tryGetReferencePosition(actor->marker, 4, sp5C) && actor->light) {
        if (actor->unk70_10 == 1 || actor->unk70_10 == 9) {
            Struct_chfactorybattery_color sp50 = D_80801B3C_chfactorybattery;

            light_setPosition(actor->light, sp5C);
            light_setColors(actor->light, sp50.unk0);
            light_setEnabled(actor->light, 1);
        } else if (actor->unk79_4) {
            u32 sp44[3];
            Struct_chfactorybattery_color sp38 = D_80801B48_chfactorybattery;
            Struct_chfactorybattery_color sp2C = D_80801B54_chfactorybattery;

            ml_lerpColor(sp44, (s32 *)sp38.unk0, (s32 *)sp2C.unk0, rand_fBounded(0.7f, 1.0f));
            light_setPosition(actor->light, sp5C);
            light_setColors(actor->light, sp44);
            light_setEnabled(actor->light, 1);
        } else {
            light_setEnabled(actor->light, 0);
        }
    }
}

void chfactorybattery_setLightMode(Actor *actor) {
    switch (actor->unk70_10) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 6:
        case 9:
            actor->unk79_4 = 0;
            break;
        case 5:
        case 7:
        case 10:
        case 13:
            actor->unk79_4 = rand_iBounded(1, 4);
            break;
    }
}

void chfactorybattery_updateSounds(Actor *actor) {
    switch (actor->unk70_10) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 7:
        case 9:
            break;
        case 6:
        case 8:
        case 10:
            _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80801B60_chfactorybattery, 0.5f);
            break;
    }
    if (actor->unk79_4) {
        _subaddieaudioloop_update(actor, actor->position, 1, D_80801B78_chfactorybattery);
    }
}

void chfactorybattery_pushPlayerOut(Actor *actor) {
    switch (actor->unk70_10) {
    case 1:
    case 4:
    case 5:
    case 9:
    case 13:
        character_pushOutOfCylinder(character_getActiveIndex(), actor->position, actor_getModelHeight(actor), 0.0f, actor_getModelRadius(actor) * 0.25f);
        break;
    case 8:
    case 10:
        if (actor->unk79_4 == 0) {
            character_pushOutOfCylinder(character_getActiveIndex(), actor->position, actor_getModelHeight(actor), 0.0f, actor_getModelRadius(actor) * 0.25f);
        }
        break;
    }
}

void chfactorybattery_updateState(Actor *actor) {
    f32 animSpeed;
    Struct_chfactorybattery_route *route;
    UNKfunc_800CC63C *node;
    f32 yaw;
    f32 speed;
    f32 phase;
    f32 height;
    f32 radius;

    switch (actor->unk70_10) {
        case 1:
            _subaddiefx_updateParticles(actor, 4, actor_getAdditionalMem(actor, 0));
            if (timer_reachedZero_dupe(&actor->unk58)) {
                chfactorybattery_setState(actor, 6);
            }
            break;
        case 3:
            if (_subaddietaxi_updateTransition(actor, chfactorybattery_getRouteId(actor))) {
                chfactorybattery_setState(actor, 5);
            }
            break;
        case 4:
            if (_subaddietaxi_updateFall(actor, chfactorybattery_getRouteId(actor)) && _subaddietaxi_loadLocation(actor, chfactorybattery_getRouteId(actor))) {
                chfactorybattery_setState(actor, 6);
            }
            break;
        case 6:
            animSpeed = func_800F3780(actor_getAnimTimer(actor), (Vec2f *)D_80801B88_chfactorybattery, 4);
            route = actor_getAdditionalMem(actor, 1);
            if (_subaddierouteDll_isUpdateFrame(actor)) {
                if (actor_isWithinActiveRegion(actor)) {
                    node = func_800CC63C(actor->unk70_25 - 1, actor->unk70_4 - 1);
                    yaw = ml_getYawBetween(node->unk0, actor->position);
                    actor->unk54 = player_getCharacterYawFromActor(actor, character_getActiveIndex()) - 180.0f;
                    if (yaw + 90.0f < actor->unk54) {
                        actor->unk54 = yaw + 90.0f;
                    } else if (actor->unk54 < yaw - 90.0f) {
                        actor->unk54 = yaw - 90.0f;
                    }
                } else {
                    _subaddierouteDll_updateRandomYaw(actor, route, actor->unk74_7, 0x3F, 0.4f, 0x14, 0x28);
                }
                _subaddierouteDll_findOpenRouteDirection(actor, route, actor->rotation[1], actor->unk54, 200.0f, 0x4803);
                actor->unk74_7 = route->unk6;
            }
            _subaddierouteDll_updateIdealYaw(actor, route, actor->unk74_7, 0.3f, 1.0f, 300.0f * animSpeed);
            actor_moveWithScale(actor, 0x305425, animSpeed);
            break;
        case 7:
            if (timer_reachedZero_dupe(&actor->unk58)) {
                chfactorybattery_setState(actor, 6);
            }
            break;
        case 10:
            if (timer_reachedZero_dupe(&actor->unk58)) {
                chfactorybattery_setState(actor, 8);
            }
            /* fallthrough */
        case 8:
            if (actor->unk64_20) {
                if (_subaddiejoy_getButtonFrames(actor, 1)) {
                    if (timer_reachedZero_dupe(&actor->unk58)) {
                        actor->unk64_20 = FALSE;
                        actor->unk79_4 = 0;
                        actor->unk58 = 1.0f;
                    } else {
                        actor->unk79_4 = rand_iBounded(1, 4);
                    }
                } else {
                    actor->unk79_4 = 0;
                }
            } else if (timer_reachedZero_dupe(&actor->unk58) && _subaddiejoy_getButtonFrames(actor, 1)) {
                actor->unk64_20 = TRUE;
                actor->unk58 = 2.0f;
                actor->unk79_4 = rand_iBounded(1, 4);
            }
            speed = _subaddiejoy_updateStickYaw(actor);
            speed = 600.0f * speed;
            if (actor_getAnimTimer(actor) > 0.5f) {
                if (!actor_isAtIdealYaw(actor)) {
                    actor_turnToIdealYawWithEase(actor, 1.5f, 1.0f, 20.0f);
                } else {
                    phase = actor_getAnimTimer(actor) > 0.5f ? (actor_getAnimTimer(actor) - 0.5f) * 2.0f : 0.0f;
                    actor->actorDataf[3] = func_80013970(phase * 180.0f) * speed;
                    actor_updateMovementUnlessHit(actor, 0x201005, 0x20);
                }
            }
            break;
        case 9:
            _subaddiefx_updateParticles(actor, 4, actor_getAdditionalMem(actor, 0));
            if (timer_reachedZero_dupe(&actor->unk58)) {
                chfactorybattery_setState(actor, 8);
            }
            break;
        case 5:
        case 13:
            radius = actor_getModelRadius(actor);
            height = actor_getModelHeight(actor);
            if (player_isPointInTargetCylinder((s32)actor->position, radius, height, 0)) {
                event_sendToActor(actor, 0x3E, 0);
            }
            break;
    }
    chfactorybattery_pushPlayerOut(actor);
    chfactorybattery_updateSounds(actor);
    chfactorybattery_setLightMode(actor);
    chfactorybattery_updateLight((Struct_chfactorybattery_actor *)actor);
    _subaddietaxi_saveLocation(actor, chfactorybattery_getRouteId(actor));
}

s32 chfactorybattery_handleEvent(Actor *actor, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x3E:
            switch (actor->unk70_10) {
                case 1:
                case 4:
                case 9:
                    if (_subaddietaxi_isInteractionAllowed(actor, chfactorybattery_getRouteId(actor))) {
                        chfactorybattery_setState(actor, 2);
                    }
                    return 1;
                case 6:
                case 7:
                    chfactorybattery_setState(actor, 7);
                    return 1;
                case 8:
                case 10:
                    if (actor->unk79_4) {
                        chfactorybattery_setState(actor, 0xA);
                    }
                    return 1;
                case 5:
                case 13:
                    func_800F7A2C(character_getActiveIndex(), 5, actor->position);
                    return 1;
            }
            return 1;
        case 0x40:
            switch (actor->unk70_10) {
                case 1:
                case 6:
                    chfactorybattery_setState(actor, 1);
                    return 1;
                case 8:
                case 9:
                case 10:
                    chfactorybattery_setState(actor, 9);
                    return 1;
            }
            return 1;
        case 1:
            switch ((s32)actor->unk70_10) {
                case 1:
                case 6:
                case 7:
                    chfactorybattery_setState(actor, 8);
                    return 1;
            }
            return 1;
        case 2:
            actor_setStorageState(actor, 1);
            return 1;
        case 0x1F:
            actor_preDraw(actor);
            modelRender_setAppendageVisibility(3, actor->unk79_4);
            return 1;
        case 0x44:
            chfactorybattery_handleTaxiEvent(actor, arg2);
            return 1;
        case 0x29:
            actor->marker->unk1E[1] = actor_getCollisionScale(actor) * 120.0f;
            return 1;
        case 0x95:
            chfactorybattery_initBattery(actor);
            return 1;
        case 0x4D:
            chfactorybattery_snapToSpawnPosition(actor);
            if (actor->unk70_10 != 3 && actor->unk70_10 != 4 && actor->unk70_10 != 5 && actor->unk70_10 != 0xD) {
                _subaddieDll_updateActorSurface(actor);
                _subaddierouteDll_cacheRouteNodes(actor);
            }
            return 1;
        default:
            return 0;
    }
}

void chfactorybattery_setState(Actor *actor, s32 state) {
    s32 flag;

    switch (state) {
        case 1:
        case 9:
            actor->unk79_4 = 0;
            actor->unk58 = 6.0f;
            break;
        case 6:
            actor->actorDataf[3] = 800.0f;
            if (!actor_getAdditionalMem(actor, 0)) {
                actor_resizeAdditionalMem(actor, 0, 8);
            }
            if (!actor_getAdditionalMem(actor, 1)) {
                actor_resizeAdditionalMem(actor, 1, 0xC);
                _subaddierouteDll_initSearchResult(actor, actor_getAdditionalMem(actor, 1), actor->position);
            }
            if (actor_getAdditionalMem(actor, 0)) {
                _subaddiefx_stopSound(actor, (s32)actor_getAdditionalMem(actor, 0));
            }
            break;
        case 7:
        case 10:
            func_800F7A2C(character_getActiveIndex(), 5, actor->position);
            actor->unk58 = 1.0f;
            break;
        case 8:
            actor->unk64_20 = FALSE;
            actor->unk79_4 = 0;
            actor->unk58 = 0.0f;
            if (actor_getAdditionalMem(actor, 0)) {
                _subaddiefx_stopSound(actor, (s32)actor_getAdditionalMem(actor, 0));
            }
            break;
        case 5:
            flag = chfactorybattery_getMapFlag();
            if (flag) {
                flag_setValueTrue(flag);
                flag_setValueTrue(chfactorybattery_getRouteId(actor) + 0x1B1);
            }
            /* fallthrough */
        case 13:
            actor_disableCollision(actor);
            break;
    }
    func_80102424(actor, state);
}

void chfactorybattery_freeEffects(Actor *actor) {
    if (actor_getAdditionalMem(actor, 0) != NULL) {
        _subaddiefx_stopSound(actor, (s32)actor_getAdditionalMem(actor, 0));
    }
}

ActorData* chfactorybattery_entrypoint_1()
{
    return &D_80801BA8_chfactorybattery;
}
void chfactorybattery_init(Actor *actor) {
    switch (map_getCurrent()) {
        case 0x101:
            func_80103140(actor, 0x87F, 0);
            _chdoormake_openAlongPitch(actor, -90.0f, 0x4C, chfactorybattery_getMapFlag());
            _chdoormake_entrypoint_9(actor, 0, 6, 0x10);
            break;
        case 0x106:
            _chdoormake_openToOffset(actor, 0, 90.0f, actor_getModelHeight(actor) * 0.75f, 0x44, chfactorybattery_getMapFlag());
            _chdoormake_entrypoint_9(actor, 0, 3, 0x10);
            break;
        case 0x109:
            _chdoormake_openToOffset(actor, 0, 90.0f, actor_getModelHeight(actor) * 0.75f, 0x44, chfactorybattery_getMapFlag());
            _chdoormake_entrypoint_9(actor, 0, 1, 0x10);
            break;
        case 0x10B:
            _chdoormake_openToOffset(actor, 0, 90.0f, actor_getModelHeight(actor) * 0.75f, 0x44, chfactorybattery_getMapFlag());
            _chdoormake_entrypoint_9(actor, 0, 1, 0x10);
            break;
    }
    _chdoormake_setPreset(actor, 4);
    _chdoormake_setMotionSpeed(actor, 3.0f);
    _chdoormake_entrypoint_6(actor, 1.0f);
    if (flag_getValue(chfactorybattery_getMapFlag())) {
        actor->unk74_29 = actor->unk74_30 = TRUE;
    }
}

void chfactorybattery_update(Actor *actor) {
    if (!flag_getValue(FLAG_343_UNK) && actor_isWithinHorizontalRangeOfPlayer(actor->position, 0x2EE) && !flag_getValue(chfactorybattery_getMapFlag())) {
        flag_setValueTrue(FLAG_343_UNK);
        _subaddiedialog_show(actor->marker, 0x1352, 6, actor->position, 0);
        actor->unk74_30 = TRUE;
    }
    if (!actor->unk74_29 && flag_getValue(chfactorybattery_getMapFlag())) {
        _subaddiedialog_show(actor->marker, 0x1353, 6, actor->position, 0);
        actor->unk74_29 = TRUE;
    }
    _chdoor_update(actor);
}

void chfactorybattery_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    if (arg1 == 0x95) {
        if (map_getCurrent() == 0x101) {
            func_80103140(actor, 0x87F, 0);
        }
        _chdoor_eventHandler(actor, arg1, arg2);
    } else {
        _chdoor_eventHandler(actor, arg1, arg2);
    }
}

ActorData* chfactorybattery_getActorData()
{
    return &D_80801BF0_chfactorybattery;
}
