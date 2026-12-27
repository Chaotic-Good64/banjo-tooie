#include "common.h"
#include "core1/1E29B60.h"
#include "core2/1E93440.h"
#include "core2/1E97EF0.h"
#include "core2/1EA5180.h"
#include "core2/1EA78C0.h"
#include "core2/1EB2840.h"
#include "core2/1EB5980.h"
#include "core2/1EBB4F0.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ECB0F0.h"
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
#include "su/baddiefade.h"

// One puff of the cloud.
typedef struct {
    f32 lifetime;
    f32 timer;
    s32 frame;
    f32 minScale;
    f32 maxScale;
    u8 pad14[0x10];
} Struct_chfactorytoxiccloud_puff;

typedef struct {
    f32 unk0[9][2];
} Struct_chfactorytoxiccloud_offsets;

typedef struct {
    u8 pad0[0x78];
    u32 pad78_6 : 26;
    u32 unk78_5 : 1;
    u32 pad78_3 : 2;
    u32 unk78_2 : 1;
    u32 pad78_0 : 2;
} Struct_chfactorytoxiccloud_actor;

typedef struct {
    u8 pad0[4];
    f32 unk4;
    u8 pad8[6];
    s16 unkE;
} Struct_chfactorytoxiccloud_area;

f32 rand_fBounded(f32, f32);
s32 rand_iBounded(s32, s32);
void draw_setEnvironmentColor(s32, s32, s32);
void draw_setColorDither(s32);
void draw_setDrawCallback(void (*)(), void *);
void draw_drawScaledImageAtPosition(GraphicsBuffers *, ImageStruct *, s32, s32, f32 *, f32 *);
void character_getBodyPointPosition(s32, s32, f32[3]);
s32 actor_updateMovementUnlessHit(Actor *, s32, s32);
s32 _subaddieDll_isPositionWithinBounds(Actor *, s32, s32);
void _subaddiedraw25d_entrypoint_0();
s32 _subaddiefind_findActorsByPropId(s32, Actor **, s32);
f32 _subaddiejoy_updateStickYaw(void);
void _subaddieskeleton_getReferencePosition(Actor *, s32, f32 *);

s32 chfactorytoxiccloud_isNearTarget(Actor *actor, f32 *arg1);
void chfactorytoxiccloud_initPuff(Actor *, Struct_chfactorytoxiccloud_puff *);
void chfactorytoxiccloud_getTargetPosition(Actor *actor, f32 *pos);
void chfactorytoxiccloud_updateBounds(Actor *actor, s32 arg1);
void chfactorytoxiccloud_moveFromStick(Actor *actor);
s32 chfactorytoxiccloud_moveAlongIdealYaw(Actor *actor, s32 arg1, s32 arg2);
s32 chfactorytoxiccloud_isClosestToPlayer(Actor *actor);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chfactorytoxiccloud_Anim;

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
} Struct_chfactorytoxiccloud_ActorData;

void chfactorytoxiccloud_update(Actor *actor);
void chfactorytoxiccloud_drawPuffs(Actor *actor, GraphicsBuffers *gfx);
void chfactorytoxiccloud_init(Actor *actor);
s32 chfactorytoxiccloud_eventHandler(Actor *actor, unsigned int event, s32 arg2);

s32 D_80801420_chfactorytoxiccloud[5] = { 0x00020000, 0x00060000, 0x00060000, 0x00000000, 0x00070000 };
s32 D_80801434_chfactorytoxiccloud[6] = { 0x00000003, 0x3FC00000, 0x00010000, 0x00000001, 0x3F99999A, 0x02030000 };

Struct_chfactorytoxiccloud_Anim D_8080144C_chfactorytoxiccloud[8] = {
    { 0.0f, 0, 0 },
    { 1.0f, 0x269, 1 },
    { 2.0f, 0x269, 1 },
    { 1.0f, 0x269, 1 },
    { 1.0f, 0x269, 1 },
    { 1.0f, 0x269, 33 },
    { 1.0f, 0x269, 1 },
    { 1.0f, 0x269, 1 },
};

s32 D_8080148C_chfactorytoxiccloud[17] = {
    0x001D09D0, 0x00160008, 0x00180000, 0x000F0000, 0x0023000E, 0x00000032, 0x002B00C0, 0x01000022,
    0x00660080, 0x01800200, 0x00150073, 0x00990020, 0x0AFF033C, 0x002CFFCE, 0xFFCEFFCE, 0x00320000,
    0x00320000,
};

Struct_chfactorytoxiccloud_offsets D_808014D0_chfactorytoxiccloud = { { { 0.0f, -90.0f }, { 0.0f, 0.0f }, { 0.0f, 90.0f }, { 45.0f, -45.0f }, { 90.0f, 0.0f }, { 45.0f, 45.0f }, { -45.0f, -45.0f }, { -90.0f, 0.0f }, { -45.0f, 45.0f } } };

s32 D_80801518_chfactorytoxiccloud[17] = {
    0x001D09D0, 0x00160008, 0x00180000, 0x000F0000, 0x0023000E, 0x00000032, 0x002B00F5, 0x018C0022,
    0x003300C0, 0x02330280, 0x00150059, 0x00990020, 0x0AFF0350, 0x002CFF9C, 0x0064FF9C, 0x006400C8,
    0x00640000,
};

f32 D_8080155C_chfactorytoxiccloud[3] = { 0.0f, 100.0f, 0.0f };

Struct_chfactorytoxiccloud_ActorData D_80801568_chfactorytoxiccloud = {
    /*0x0*/ 0x116,
    /*0x2*/ 0x3FF,
    /*0x4*/ 0x709,
    /*0x6*/ 2,
    /*0x8*/ D_8080144C_chfactorytoxiccloud,
    /*0xC*/ chfactorytoxiccloud_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chfactorytoxiccloud_drawPuffs,
    /*0x18*/ 0xFA0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0xA2,
    /*0x26*/ 0x261,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0x144,
    /*0x32*/ 0,
    /*0x34*/ chfactorytoxiccloud_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8020,
    /*0x3E*/ 0x540D,
    /*0x40*/ chfactorytoxiccloud_eventHandler,
    /*0x44*/ D_80801420_chfactorytoxiccloud,
};

void chfactorytoxiccloud_init(Actor *actor) {
    Struct_chfactorytoxiccloud_puff *mem = actor_getAdditionalMem(actor, 0);
    s32 i;

    if (((Struct_chfactorytoxiccloud_actor *)actor)->unk78_5) {
        actor->scale = 1.0f;
        _subaddiefade_setAlpha(actor, 0xFF);
        actor->actorDataf[3] = 600.0f;
    } else {
        func_80102424(actor, 1);
        actor->unk58 = 0.0f;
        _subaddiefade_setAlpha(actor, 0);
        actor->unk64_16 = 0;
        actor->scale = 0.0f;
        actor_disableCollision(actor);
    }
    actor->unk64_24 = 1;
    chfactorytoxiccloud_updateBounds(actor, 1);
    for (i = 0; i < 9; i++) {
        chfactorytoxiccloud_initPuff(actor, &mem[i]);
    }
}

s32 chfactorytoxiccloud_isPlayerTarget(Actor *actor, f32 *arg1) {
    if (gcbound_findPointInRegion(arg1, actor->unk70_25 - 1, actor->unk70_4 - 1) == -1) {
        return 0;
    }
    if (!chfactorytoxiccloud_isNearTarget(actor, arg1)) {
        return 0;
    }
    if (actor->unk70_10 == 5) {
        return 0;
    }
    if (actor->unk70_10 == 1) {
        return 0;
    }
    if (!character_includedInTransformMask(character_getActiveIndex(), 0x1601)) {
        return 0;
    }
    return 1;
}

void chfactorytoxiccloud_update(Actor *actor) {
    f32 target[3];
    f32 progress;
    s32 i;
    f32 angle;
    f32 ratio;
    f32 step[3];
    Struct_chfactorytoxiccloud_puff *puffs;
    Struct_chfactorytoxiccloud_puff *puff;
    s32 j;
    f32 distance;

    chfactorytoxiccloud_getTargetPosition(actor, target);
    if (chfactorytoxiccloud_isPlayerTarget(actor, target)) {
        func_80102424(actor, 4);
    } else if (actor->unk64_19) {
        meter_stopAirDrain();
        actor->unk64_19 = FALSE;
    }
    if (((Struct_chfactorytoxiccloud_actor *)actor)->unk78_2) {
        return;
    }
    switch (actor->unk70_10) {
        case 1:
            if (timer_reachedValueInc(&actor->unk58, 0.3f)) {
                _subaddiefade_setAlpha(actor, 255);
                actor->scale = 1.0f;
                if (actor->unk64_29) {
                    func_80102424(actor, 3);
                } else {
                    func_80102424(actor, 2);
                }
            } else {
                progress = ml_map_f(actor->unk58, 0.0f, 0.3f, 0.0f, 1.0f);
                _subaddiefade_setAlpha(actor, (u16)(255.0f * progress));
                actor->scale = progress;
                actor->unk64_16 = TRUE;
                actor_enableCollision(actor);
                actor->position[1] += 10.0f;
            }
            break;
        case 2:
            if (actor->unk64_29) {
                chfactorytoxiccloud_moveFromStick(actor);
            } else {
                actor->actorDataf[3] = ml_moveTowards_f(actor->actorDataf[3], 150.0f, time_getDelta() * 200.0f);
                actor_turnToIdealYawWithEase(actor, 0.5f, 0.05f, 5.0f);
                if ((chfactorytoxiccloud_moveAlongIdealYaw(actor, 0x125, 4) & 4) || rand_f() < 0.004f) {
                    angle = rand_f() * 360.0f;
                    for (i = 0; i < 6; i++) {
                        if (_subaddieDll_isPositionWithinBounds(actor, angle, actor->actorDataf[3])) {
                            actor->unk54 = angle;
                            break;
                        }
                    }
                }
                if (gcbound_findPointInRegion(target, actor->unk70_25 - 1, actor->unk70_4 - 1) != -1 && chfactorytoxiccloud_isClosestToPlayer(actor)) {
                    func_80102424(actor, 3);
                }
            }
            chfactorytoxiccloud_updateBounds(actor, 0);
            actor->position[1] = ml_moveTowards_f(actor->position[1], actor->actorDataf[7] + 120.0f, time_getDelta() * 100.0f);
            if (actor->position[1] > actor->actorDataf[4]) {
                actor->position[1] = actor->actorDataf[4];
            }
            break;
        case 3:
            if (actor->unk64_29) {
                chfactorytoxiccloud_moveFromStick(actor);
            } else {
                actor->unk54 = ml_getYawBetween(actor->position, target);
                actor_turnToIdealYawWithEase(actor, 1.0f, 0.1f, 10.0f);
                actor->actorDataf[3] = ml_moveTowards_f(actor->actorDataf[3], 600.0f, time_getDelta() * 500.0f);
                if (chfactorytoxiccloud_moveAlongIdealYaw(actor, 0x125, 4) & 4) {
                    func_80102424(actor, 2);
                }
                if (gcbound_findPointInRegion(target, actor->unk70_25 - 1, actor->unk70_4 - 1) == -1 || !chfactorytoxiccloud_isClosestToPlayer(actor)) {
                    func_80102424(actor, 2);
                }
            }
            chfactorytoxiccloud_updateBounds(actor, 0);
            if (actor->actorDataf[7] < target[1] && target[1] < actor->actorDataf[4]) {
                actor->position[1] = ml_moveTowards_f(actor->position[1], target[1], time_getDelta() * 100.0f);
            } else {
                actor->position[1] = ml_moveTowards_f(actor->position[1], actor->actorDataf[7] + 120.0f, time_getDelta() * 100.0f);
                if (actor->position[1] > actor->actorDataf[4]) {
                    actor->position[1] = actor->actorDataf[4];
                }
            }
            break;
        case 4:
            if (actor->unk64_29) {
                chfactorytoxiccloud_moveFromStick(actor);
            } else {
                distance = ml_vec3f_distance(target, actor->position);
                ratio = distance / time_getDelta() / 600.0f;
                actor->actorDataf[3] = ml_get_dist_horiz_vec3f(actor->position, target) / time_getDelta();
                if (actor->actorDataf[3] > 600.0f) {
                    actor->actorDataf[3] = 600.0f;
                }
                if (ratio > 1.0f) {
                    ml_getdiff_vec3f(step, target, actor->position);
                    ml_vec3f_apply_scale(step, 1.0f / ratio);
                    ml_vec3f_add(actor->position, step);
                } else {
                    actor->position[0] = target[0];
                    actor->position[2] = target[2];
                }
                actor->unk54 = character_getYaw(character_getActiveIndex());
                actor_turnToIdealYawWithEase(actor, 1.0f, 0.1f, 10.0f);
            }
            func_80102424(actor, 3);
            if (!actor->unk64_19) {
                meter_startAirDrain(4);
                actor->unk64_19 = TRUE;
            }
            chfactorytoxiccloud_updateBounds(actor, 0);
            if (actor->actorDataf[7] < target[1] && target[1] < actor->actorDataf[4]) {
                actor->position[1] = ml_moveTowards_f(actor->position[1], target[1], time_getDelta() * 100.0f);
            } else {
                actor->position[1] = ml_moveTowards_f(actor->position[1], actor->actorDataf[7] + 120.0f, time_getDelta() * 100.0f);
                if (actor->position[1] > actor->actorDataf[4]) {
                    actor->position[1] = actor->actorDataf[4];
                }
            }
            break;
        case 5:
            if (!((Struct_chfactorytoxiccloud_actor *)actor)->unk78_2) {
                func_80102424(actor, 2);
            }
            break;
    }
    if (actor->unk70_10 != 5 && actor->unk7C_12) {
        puffs = actor_getAdditionalMem(actor, 0);
        for (j = 0; j < 9; j++) {
            puff = &puffs[j];
            if (timer_reachedValueInc(&puff->timer, puff->lifetime)) {
                if (rand_f() < 0.5f) {
                    particleEmitter_spawnFromCommands(actor->position, NULL, actor->scale, 1, D_8080148C_chfactorytoxiccloud);
                }
                chfactorytoxiccloud_initPuff(actor, puff);
            }
        }
    }
}

void chfactorytoxiccloud_initPuff(Actor *arg0, Struct_chfactorytoxiccloud_puff *arg1) {
    arg1->lifetime = rand_fBounded(0.5f, 1.0f);
    arg1->timer = 0.0f;
    arg1->minScale = rand_fBounded(0.4f, 0.5f) + 0.2f;
    arg1->maxScale = rand_fBounded(0.7f, 0.9f) + 0.2f;
    arg1->frame = rand_iBounded(0, 0x10);
}

void chfactorytoxiccloud_getTargetPosition(Actor *actor, f32 *pos) {
    f32 head[3];
    f32 feet[3];

    switch (character_getTransform(character_getActiveIndex())) {
        case 1:
        case 0xA:
        case 0xB:
            character_getBodyPointPosition(character_getActiveIndex(), 5, head);
            character_getBodyPointPosition(character_getActiveIndex(), 2, feet);
            ml_vec3f_interpolate(pos, head, feet, 0.5f);
            ml_vec3f_getVecFromYaw(head, character_getYaw(character_getActiveIndex()), 20.0f);
            head[1] += 20.0f;
            ml_vec3f_add(pos, head);
            break;
        default:
            character_getCoords(character_getActiveIndex(), pos);
            ml_translateAngleDist(pos, character_getYaw(character_getActiveIndex()), 30.0f);
            pos[1] += 140.0f;
            break;
    }
}

s32 chfactorytoxiccloud_isNearTarget(Actor *actor, f32 *arg1) {
    f32 range;
    f32 radius = actor->unk64_29 ? 6.0f : 2.0f;

    return ml_vec3f_distance_sq(arg1, actor->actorDataf) < (range = radius * 25.0f) * range;
}

void chfactorytoxiccloud_drawPuffs(Actor *actor, GraphicsBuffers *gfx) {
    f32 sp11C[3];
    f32 position[3];
    f32 rotation[2];
    Struct_chfactorytoxiccloud_puff *puffs;
    ImageStruct *image;
    s32 i;
    s32 alpha;
    f32 scale[3];
    f32 progress;
    s32 pad;
    Struct_chfactorytoxiccloud_offsets offsets;
    s32 pad2;

    func_80101870(actor, gfx);
    if (actor->unk7C_12) {
        image = asset_load(0x9D0);
        puffs = actor_getAdditionalMem(actor, 0);
        _subaddieskeleton_getReferencePosition(actor, 4, actor->actorDataf);
        camera_getCoords(sp11C);
        ml_getAnglesBetween(actor->actorDataf, sp11C, rotation);
        for (i = 0; i < 9; i++) {
            if (puffs[i].lifetime != 0.0f) {
                progress = ml_map_f(puffs[i].timer, 0.0f, puffs[i].lifetime, 0.0f, 1.0f);
                offsets = D_808014D0_chfactorytoxiccloud;
                ml_getOffsetFromPitchYaw(sp11C, rotation[0] + offsets.unk0[i][0], rotation[1] + offsets.unk0[i][1], actor->unk64_29 ? 75.0f : 25.0f);
                ml_vec3f_sum(position, actor->actorDataf, sp11C);
                scale[0] = scale[1] = scale[2] = (actor->unk64_29 ? actor->scale * 3.0f : actor->scale) * ml_mapNormal_f(progress, puffs[i].minScale, puffs[i].maxScale);
                if (progress < 0.2f) {
                    alpha = ml_map_f(progress, 0.0f, 0.2f, 0.0f, 140.0f);
                } else if (progress < 0.9f) {
                    alpha = 140;
                } else {
                    alpha = ml_map_f(progress, 0.9f, 1.0f, 140.0f, 0.0f);
                }
                if (((Struct_chfactorytoxiccloud_actor *)actor)->unk78_2) {
                    alpha >>= 1;
                }
                draw_setDrawCallback(_subaddiedraw25d_entrypoint_0, actor);
                draw_setPrimitiveColor(10, 255, 4);
                draw_setEnvironmentColor(4, 140, 2);
                draw_setAlpha(alpha);
                draw_setColorDither(0);
                draw_setRenderMode(1);
                draw_drawScaledImageAtPosition(gfx, image, puffs[i].frame, 0, position, scale);
            }
        }
    }
}

void chfactorytoxiccloud_updateBounds(Actor *actor, s32 arg1) {
    Struct_chfactorytoxiccloud_area *area;
    f32 top[3];
    f32 bottom[3];
    f32 normal[3];

    if (!main_getFrameCountBits(3) || arg1) {
        ml_vec3f_copy(top, actor->position);
        top[1] += 400.0f;
        ml_vec3f_copy(bottom, actor->position);
        bottom[1] -= 1000.0f;
        if (mapModel_checkFloorCollision(top, bottom, normal, 0)) {
            actor->actorDataf[7] = bottom[1];
        } else {
            actor->actorDataf[7] = actor->position[1];
        }
        area = (Struct_chfactorytoxiccloud_area *)func_800CC63C(actor->unk70_25 - 1, actor->unk70_4 - 1);
        actor->actorDataf[4] = area->unk4 + area->unkE - 25.0f;
    }
}

void chfactorytoxiccloud_moveFromStick(Actor *arg0) {
    f32 sp24 = _subaddiejoy_updateStickYaw() * 650.0f;
    actor_turnToIdealYawWithEase(arg0, 1.5f, 1.0f, 25.0f);
    if (mlAbsF(ml_balancedNormalizeAngle_f(arg0->unk54 - arg0->rotation[1])) < 90.0f) {
        arg0->actorDataf[3] = sp24;
    } else {
        arg0->actorDataf[3] = sp24 / 10.0f;
    }
    actor_updateMovementUnlessHit(arg0, 0x200026, 0x20);
}

s32 chfactorytoxiccloud_moveAlongIdealYaw(Actor *actor, s32 arg1, s32 arg2) {
    f32 yaw = actor->rotation[1];
    s32 ret;

    actor->rotation[1] = actor->unk54;
    ret = actor_updateMovementUnlessHit(actor, arg1, arg2);
    actor->rotation[1] = yaw;
    return ret;
}

s32 chfactorytoxiccloud_eventHandler(Actor *actor, unsigned int event, s32 arg2) {
    switch (event) {
    case 0x40:
        particleEmitter_spawnFromCommands(actor->actorDataf, NULL, actor->scale, 4, D_80801518_chfactorytoxiccloud);
        actor_mark_delete(actor);
        if (actor->unk64_19) {
            meter_stopAirDrain();
            actor->unk64_19 = 0;
        }
        return 1;

    case 1:
        if (actor->unk70_10 != 1) {
            func_80102424(actor, 3);
        }
        return 1;

    case 2:
        if (!actor_setStorageState(actor, 1)) {
            func_80102424(actor, 6);
            _subaddiefade_startFadeOut(actor);
        }
        return 1;

    case 0x38:
        event_setPointerArg(D_80801434_chfactorytoxiccloud);
        return 2;

    case 0x97:
        event_setVector(D_8080155C_chfactorytoxiccloud);
        return 1;
    }

    return 0;
}

s32 chfactorytoxiccloud_isClosestToPlayer(Actor *actor) {
    Actor *list[10];
    s32 n;
    s32 ret;
    s32 i;
    s32 pad;
    f32 sp4C[3];
    f32 dist;

    n = _subaddiefind_findActorsByPropId(0x3FF, list, 10);
    if (n >= 2) {
        ret = TRUE;
        character_getCoords(character_getActiveIndex(), sp4C);
        dist = ml_vec3f_distance_sq(actor->position, sp4C);
        for (i = 0; i < n; i++) {
            if (((Struct_chfactorytoxiccloud_actor *)list[i])->unk78_2) {
                continue;
            }
            if (actor == list[i]) {
                continue;
            }
            if (sp4C) {
            }
            ret &= dist < ml_vec3f_distance_sq(list[i]->position, sp4C);
            if (!ret) {
                return FALSE;
            }
        }
        return ret;
    }
    return TRUE;
}

ActorData* chfactorytoxiccloud_getActorData()
{
    return &D_80801568_chfactorytoxiccloud;
}
