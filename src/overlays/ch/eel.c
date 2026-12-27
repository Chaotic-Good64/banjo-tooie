#include "common.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"
#include "su/baddiejoy.h"
#include "core1/1E2B200.h"
#include "core2/1E8DFA0.h"
#include "core2/1EA1DA0.h"
#include "core2/1EA5180.h"
#include "core2/1EB2840.h"
#include "core2/1EB57A0.h"
#include "core2/1EB5980.h"
#include "core2/1EB5E70.h"
#include "core2/1EBA250.h"
#include "core2/1EC8070.h"
#include "core2/1EC9740.h"
#include "core2/1ECB0F0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC070.h"
#include "core2/1EE06E0.h"
#include "core2/1EE27C0.h"
#include "core2/1EE4270.h"
#include "core2/1EE5DF0.h"

// The eel's body bends through nine bones. Arrays with an index per bone, angles in degrees.
typedef struct {
    f32 blend;
    f32 yaw[9];
    f32 yawBend[9];
    f32 yawSmooth[9];
    f32 pitch[9];
    f32 pitchBend[9];
    f32 pitchSmooth[9];
    s32 light;
} Struct_cheel;

// A point of the path the eel swims along.
typedef struct {
    f32 position[3];
    s16 unkC;
    s16 unkE;
    f32 unk10;
} Struct_cheel_node;

void func_80090460(s32, ActorMarker *);
void player_getAnglesFromActor(Actor *, f32 *);
void cheel_resetBend(Actor *actor);
void cheel_updateTurning(Actor *actor);
s32 cheel_findNextNode(Actor *actor);
s32 cheel_isFacingTarget(Actor *actor);
void cheel_updateCollisionEffects(Actor *actor);
void cheel_updateNodeTarget(Actor *actor);
void cheel_setState(Actor *arg0, s32 arg1);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_cheel_Anim;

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
} Struct_cheel_ActorData;

void cheel_update(Actor *actor);
void cheel_freeLight(Actor *actor);
void cheel_init(Actor *actor);
s32 cheel_eventHandler(Actor *actor, s32 arg1, s32 arg2);

Struct_cheel_Anim D_80801560_cheel[13] = {
    { 0.0f, 0, 0 },
    { 0.65f, 0x17E, 0 },
    { 0.65f, 0x17E, 0 },
    { 0.65f, 0x17D, 0 },
    { 0.65f, 0x17D, 0 },
    { 0.65f, 0x17E, 0 },
    { 0.65f, 0x17E, 0 },
    { 0.65f, 0x17E, 0 },
    { 0.4f, 0x4AB, 2 },
    { 0.75f, 0x4AC, 2 },
    { 0.75f, 0x4AC, 132 },
    { 0.65f, 0x17E, 0 },
    { 0.65f, 0x17E, 0 },
};

s32 D_808015C8_cheel[5] = { 0x00010000, 0x000A0000, 0x000A0000, 0x000B0000, 0x000C0000 };
u32 D_808015DC_cheel[6] = { 0x0013052E, 0x000D0133, 0x01660001, 0x01F407D0, 0x00164650, 0x00000000 };
s32 D_808015F4_cheel[5] = { 0x001305E1, 0x000A0200, 0x0016FFFF, 0x000109C4, 0x13880000 };

s16 D_80801608_cheel[24] = {
    0x002B, 0x0026, 0x0033, 0x0022, 0x0080, 0x00B3, 0x0006, 0x0013,
    0x0026, 0xFF4C, 0xFF4C, 0xFF4C, 0x0884, 0x00B4, 0x00B4, 0x002C,
    0xFED4, 0xFED4, 0xFED4, 0x012C, 0x012C, 0x012C, 0x0000, 0x0000,
};

f32 D_80801638_cheel[3] = { 0.0f, 200.0f, 0.0f };

Struct_cheel_ActorData D_80801644_cheel = {
    /*0x0*/ 0x2E3,
    /*0x2*/ 0x31E,
    /*0x4*/ 0x6CB,
    /*0x6*/ 1,
    /*0x8*/ D_80801560_cheel,
    /*0xC*/ cheel_update,
    /*0x10*/ func_80105834,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0x1D4C,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x1,
    /*0x26*/ 0x69,
    /*0x28*/ cheel_freeLight,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0xE0,
    /*0x32*/ 0,
    /*0x34*/ cheel_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8060,
    /*0x3E*/ 0x3,
    /*0x40*/ cheel_eventHandler,
    /*0x44*/ D_808015C8_cheel,
};

void cheel_resetBend(Actor *actor) {
    Struct_cheel *mem = actor_getAdditionalMem(actor, 0);
    s32 i;

    for (i = 0; i < 9; i++) {
        mem->yawBend[i] = 0.0f;
        mem->yaw[i] = 0.0f;
        mem->pitchBend[i] = 0.0f;
        mem->pitch[i] = 0.0f;
        mem->yawSmooth[i] = 0.0f;
        mem->pitchSmooth[i] = 0.0f;
    }
}

void cheel_init(Actor *actor) {
    cheel_resetBend(actor);
    actor->actorDataf[7] = 0.0f;
    cheel_setState(actor, 1);
    ml_vec3f_copy(&actor->actorDataf[4], actor->position);
    actor->unk70_0 = TRUE;
    actor->unk64_25 = TRUE;
    actor->actorDataf[3] = actor->scale * 1000.0f;
}

void cheel_freeLight(Actor *actor) {
    Struct_cheel *mem;

    mem = actor_getAdditionalMem(actor, 0);
    if (mem->light != 0) {
        light_free(mem->light);
        mem->light = 0;
    }
}

void cheel_updateTurning(Actor *actor) {
    if (actor->unk64_29) {
        actor_turnToIdealPitch(actor, 8.0f);
        actor_turnToIdealYaw(actor, 4.0f);
    } else {
        actor_turnToIdealPitch(actor, 5.0f);
        actor_turnToIdealYaw(actor, 3.0f);
    }
    if ((actor_updateMovement(actor, 0x500006) & 0x24) && actor->unk70_10 != 2) {
        cheel_setState(actor, 2);
    }
}

s32 cheel_findNextNode(Actor *actor) {
    f32 target[3];
    s32 index;

    ml_getOffsetFromPitchYaw(target, actor->rotation[0], actor->rotation[1], 200.0f);
    ml_vec3f_add(target, actor->position);
    index = gcbound_findPointInRegion(target, actor->unk70_25 - 1, actor->unk70_4 - 1);
    if (index != -1) {
        actor->unk70_4 = index + 1;
        return TRUE;
    }
    return FALSE;
}

s32 cheel_isFacingTarget(Actor *actor) {
    f32 d = ml_balancedNormalizeAngle_diff_f(actor->rotation[1], actor->unk54);

    if (d < 0.0f) {
        d = -d;
    }
    if ((d < 30.0f) || position_isWithinRangeOf(&actor->actorDataf[0], 200.0f, actor->position)) {
        return 1;
    }
    return 0;
}

void cheel_update(Actor *actor) {
    Unkfunc_800E0960_1 *bones;
    Struct_cheel *mem = actor_getAdditionalMem(actor, 0);
    s32 i;
    f32 dt;

    dt = time_getDelta();
    bones = (Unkfunc_800E0960_1 *)actor_getBoneOverrides(actor->marker, 0xA);
    if (bones != NULL) {
        if (actor->unk64_20) {
            if (mem->blend < 1.0f) {
                mem->blend += dt;
                if (mem->blend > 1.0f) {
                    mem->blend = 1.0f;
                }
            }
        } else {
            if (mem->blend > 0.0f) {
                mem->blend -= dt;
                if (mem->blend < 0.0f) {
                    mem->blend = 0.0f;
                }
            }
        }
        boneList_setBlend(bones, mem->blend);
        for (i = 8; i >= 0; i--) {
            mem->yaw[i + 1] += ml_balancedNormalizeAngle_diff_f(mem->yaw[i], mem->yaw[i + 1]) * 0.25f;
            mem->pitch[i + 1] += ml_balancedNormalizeAngle_diff_f(mem->pitch[i], mem->pitch[i + 1]) * 0.25f;
        }
        mem->yaw[0] = ml_normalizeAngle_f(mem->yaw[0]);
        mem->yaw[0] += ml_balancedNormalizeAngle_diff_f(actor->rotation[1], mem->yaw[0]) * 0.25f;
        mem->yawBend[0] = ml_balancedNormalizeAngle_diff_f(mem->yaw[0], actor->rotation[1]);
        mem->pitch[0] = ml_normalizeAngle_f(mem->pitch[0]);
        mem->pitch[0] += ml_balancedNormalizeAngle_diff_f(actor->rotation[0], mem->pitch[0]) * 0.25f;
        mem->pitchBend[0] = -ml_balancedNormalizeAngle_diff_f(mem->pitch[0], actor->rotation[0]);
        for (i = 1; i < 9; i++) {
            mem->yawBend[i] = ml_balancedNormalizeAngle_diff_f(mem->yaw[i], mem->yaw[i - 1]);
            mem->pitchBend[i] = -ml_balancedNormalizeAngle_diff_f(mem->pitch[i], mem->pitch[i - 1]);
        }
        for (i = 0; i < 9; i++) {
            mem->yawSmooth[i] += ml_balancedNormalizeAngle_diff_f(mem->yawBend[i], mem->yawSmooth[i]) * 0.25f;
            mem->pitchSmooth[i] += ml_balancedNormalizeAngle_diff_f(mem->pitchBend[i], mem->pitchSmooth[i]) * 0.25f;
        }
        boneList_addRotation(bones, 3, -1.0f, 0.0f, 0.0f, 0.0f);
        boneList_addRotation(bones, 0x2A, 1.0f, mem->pitchSmooth[0], mem->yawSmooth[0], 0.0f);
        boneList_addRotation(bones, 0x2B, 1.0f, mem->pitchSmooth[1], mem->yawSmooth[1], 0.0f);
        boneList_addRotation(bones, 0x2C, 1.0f, mem->pitchSmooth[2], mem->yawSmooth[2], 0.0f);
        boneList_addRotation(bones, 0x2D, 1.0f, mem->pitchSmooth[3], mem->yawSmooth[3], 0.0f);
        boneList_addRotation(bones, 0x2E, 1.0f, mem->pitchSmooth[4], mem->yawSmooth[4], 0.0f);
        boneList_addRotation(bones, 0x2F, 1.0f, mem->pitchSmooth[5], mem->yawSmooth[5], 0.0f);
        boneList_addRotation(bones, 0x30, 1.0f, mem->pitchSmooth[6], mem->yawSmooth[6], 0.0f);
        boneList_addRotation(bones, 0x31, 1.0f, mem->pitchSmooth[7], mem->yawSmooth[7], 0.0f);
        boneList_addRotation(bones, 0x32, 1.0f, mem->pitchSmooth[8], mem->yawSmooth[8], 0.0f);
    }
    switch (actor->unk70_10) {
        case 1:
            cheel_updateTurning(actor);
            if (!cheel_findNextNode(actor)) {
                cheel_setState(actor, 2);
            } else if (actor_isWithinActiveRegion(actor)) {
                cheel_setState(actor, 3);
            } else if (actor->actorDataf[3] > 1000.0f * actor->scale) {
                actor->actorDataf[3] -= 10.0f * actor->scale;
            }
            cheel_updateCollisionEffects(actor);
            if (actor->unk64_29) {
                actor->actorDataf[3] = _subaddiejoy_updateStickMovement(actor, &actor->unk54, 3) * 1000.0f * actor->scale;
                if (actor->actorDataf[3] < 250.0f * actor->scale) {
                    actor->actorDataf[3] = 250.0f * actor->scale;
                }
            }
            break;
        case 2:
            cheel_updateNodeTarget(actor);
            actor->unk54 = ml_getYawBetween(actor->position, &actor->actorDataf[0]);
            actor->unk50 = ml_getPitchBetween(actor->position, &actor->actorDataf[0]);
            cheel_updateTurning(actor);
            if (cheel_isFacingTarget(actor)) {
                if (cheel_findNextNode(actor)) {
                    cheel_setState(actor, 1);
                }
            } else if (actor->actorDataf[3] > 800.0f * actor->scale) {
                actor->actorDataf[3] -= 30.0f * actor->scale;
            }
            cheel_updateCollisionEffects(actor);
            break;
        case 3: {
            f32 angles[2];

            player_getAnglesFromActor(actor, angles);
            actor->unk50 = -angles[0];
            if (actor->unk64_29) {
                actor->actorDataf[3] = _subaddiejoy_updateStickMovement(actor, &actor->unk54, 3) * 1000.0f * actor->scale;
                if (actor->actorDataf[3] < 250.0f * actor->scale) {
                    actor->actorDataf[3] = 250.0f * actor->scale;
                }
            } else {
                actor->unk54 = angles[1];
                if (rand_percentChance(0.05f)) {
                    actor->unk54 += rand_fBounded(-90.0f, 90.0f);
                }
            }
            cheel_updateTurning(actor);
            if (!actor_isWithinActiveRegion(actor)) {
                cheel_setState(actor, 1);
            } else if (!cheel_findNextNode(actor)) {
                cheel_setState(actor, 4);
            } else if (actor->actorDataf[3] < 1600.0f * actor->scale) {
                actor->actorDataf[3] += 10.0f * actor->scale;
            }
            cheel_updateCollisionEffects(actor);
            break;
        }
        case 4:
            cheel_updateNodeTarget(actor);
            actor->unk54 = ml_getYawBetween(actor->position, &actor->actorDataf[0]);
            actor->unk50 = ml_getPitchBetween(actor->position, &actor->actorDataf[0]);
            cheel_updateTurning(actor);
            if (cheel_isFacingTarget(actor)) {
                if (cheel_findNextNode(actor)) {
                    cheel_setState(actor, 1);
                }
            } else if (actor->actorDataf[3] > 800.0f * actor->scale) {
                actor->actorDataf[3] -= 30.0f * actor->scale;
            }
            cheel_updateCollisionEffects(actor);
            break;
        case 5: {
            f32 angles[2];

            player_getAnglesFromActor(actor, angles);
            actor->unk50 = angles[0];
            actor->unk54 = -angles[1];
            cheel_updateTurning(actor);
            if (!actor_isWithinActiveRegion(actor)) {
                cheel_setState(actor, 1);
            } else if (!cheel_findNextNode(actor)) {
                cheel_setState(actor, 2);
            } else if (actor->actorDataf[3] < 1600.0f * actor->scale) {
                actor->actorDataf[3] += 10.0f * actor->scale;
            }
            cheel_updateCollisionEffects(actor);
            break;
        }
        case 6: {
            f32 angles[2];

            player_getAnglesFromActor(actor, angles);
            actor->unk50 = angles[0];
            actor->unk54 = -angles[1];
            cheel_updateTurning(actor);
            if (actor->unk58 > 0) {
                actor->unk58 -= time_getDelta();
                if (!cheel_findNextNode(actor)) {
                    cheel_setState(actor, 7);
                } else if (actor->actorDataf[3] < 1600.0f * actor->scale) {
                    actor->actorDataf[3] += 10.0f * actor->scale;
                }
            } else {
                cheel_setState(actor, 1);
            }
            break;
        }
        case 7:
            cheel_updateNodeTarget(actor);
            actor->unk54 = ml_getYawBetween(actor->position, &actor->actorDataf[0]);
            actor->unk50 = ml_getPitchBetween(actor->position, &actor->actorDataf[0]);
            cheel_updateTurning(actor);
            if (actor->unk58 > 0) {
                actor->unk58 -= time_getDelta();
            } else {
                cheel_setState(actor, 1);
            }
            if (actor->actorDataf[3] > 800.0f * actor->scale) {
                actor->actorDataf[3] -= 30.0f * actor->scale;
            }
            if (cheel_isFacingTarget(actor) && cheel_findNextNode(actor)) {
                cheel_setState(actor, 6);
            }
            break;
        case 8:
            if (actor_isAnimStopped(actor)) {
                cheel_setState(actor, 2);
            }
            break;
        case 9:
            if (actor_isAnimStopped(actor) && !actor_setStorageState(actor, 2)) {
                actor_mark_delete(actor);
            }
            break;
    }
}

void cheel_updateCollisionEffects(Actor *actor) {
    Struct_cheel *mem = actor_getAdditionalMem(actor, 0);
    f32 position[3];
    s32 emitter;
    s32 emitter2;

    if (actor_getCollision(actor)) {
        _subaddieaudioloop_update(actor, actor->position, 1, D_808015DC_cheel);
        if (!actor->unk64_29) {
            if (rand_f() < 0.5f && actor->unk70_10 != 3) {
                actor_disableCollision(actor);
                actor->unk64_19 = FALSE;
            }
        } else if (!_subaddiejoy_getButtonFrames(actor, 1)) {
            actor_disableCollision(actor);
            actor->unk64_19 = FALSE;
        }
        if (!actor_getCollision(actor)) {
            if (mem->light != 0) {
                light_free(mem->light);
                mem->light = 0;
            }
        } else {
            if (rand_f() < 0.5f) {
                actor->unk64_19 = (s32)actor->unk64_19 ^ 1;
            }
            if (actor->unk58 > -0.15f) {
                actor->unk58 -= time_getDelta();
            } else {
                actor->unk58 = rand_fBounded(0.15f, 0.5f);
                if (actor->unk7C_12) {
                    emitter = func_800B53A4(4);
                    emitter2 = func_800B53A4(4);
                    refPoints_getPosition((UNKfunc_800DBEB0_ARG0 *)actor->marker->unk4, 4, position);
                    refPoints_getPosition((UNKfunc_800DBEB0_ARG0 *)actor->marker->unk4, 5, &actor->actorDataf[4]);
                    func_800BABB8(emitter, actor->position, NULL, 1.0f, (s32 *)D_80801608_cheel);
                    particleEmitter_setAsset(emitter, 0x9E7);
                    particleEmitter_emitAlongLine(emitter, actor->position, &actor->actorDataf[4], 4);
                    func_800BABB8(emitter2, &actor->actorDataf[4], NULL, 1.0f, (s32 *)D_80801608_cheel);
                    particleEmitter_setAsset(emitter2, 0x9E7);
                    particleEmitter_emitAlongLine(emitter2, &actor->actorDataf[4], position, 4);
                }
            }
            if (mem->light != 0) {
                if (actor->unk64_19) {
                    spawnQueue_bundle_s32_2(mem->light, 0x60, 0x60, 0x80);
                } else {
                    spawnQueue_bundle_s32_2(mem->light, 0x40, 0x40, 0x60);
                }
                light_setPosition(mem->light, &actor->actorDataf[4]);
            }
        }
    } else {
        if (actor->unk64_29) {
            if (_subaddiejoy_getButtonFrames(actor, 1)) {
                actor_enableCollision(actor);
            }
        } else if (rand_f() < 0.5f || (actor->unk70_10 == 3 && rand_f() < 0.2f)) {
            actor_enableCollision(actor);
        }
        if (actor_getCollision(actor)) {
            if (mem->light == 0) {
                mem->light = light_createNew();
                light_setNearFar(mem->light, 200.0f, 500.0f);
                light_setPosition(mem->light, &actor->actorDataf[4]);
            }
        }
    }
}

void cheel_updateNodeTarget(Actor *actor) {
    Struct_cheel_node *node = (Struct_cheel_node *)func_800CC63C(actor->unk70_25 - 1, actor->unk70_4 - 1);

    if (node->position[1] + node->unkE <= actor->position[1] || actor->position[1] <= node->position[1] - node->unkE) {
        actor->actorDataf[1] = node->position[1];
    }
    if (!ml_vec3f_distance_sq(actor->position, node->position) < node->unk10) {
        actor->actorDataf[0] = node->position[0];
        actor->actorDataf[2] = node->position[2];
    }
}

void cheel_setState(Actor *arg0, s32 arg1) {
    arg0->unk64_20 = 1;
    func_80102424(arg0, arg1);
    switch (arg1) {
        case 1:
            arg0->unk54 = arg0->rotation[1] + rand_fBounded(-90.0f, 90.0f);
            arg0->unk50 = arg0->rotation[0] + rand_fBounded(-90.0f, 90.0f);
            break;
        case 2:
            cheel_updateNodeTarget(arg0);
            break;
        case 3:
            if (activePlayer_getTransformation() == 0xC) {
                arg0->unk70_10 = 5;
            }
            break;
        case 4:
            cheel_updateNodeTarget(arg0);
            break;
        case 8:
            actor_disableCollision(arg0);
            break;
        case 6:
            actor_disableCollision(arg0);
            arg0->unk64_19 = 0;
            break;
        case 9:
        case 10:
        case 11:
        case 12:
            actor_disableCollision(arg0);
            arg0->unk64_20 = 0;
            break;
    }
}

s32 cheel_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x97:
            event_setVector(D_80801638_cheel);
            break;
        case 0x1F:
            modelRender_setAppendageVisibility(3, actor->unk64_19);
            if (actor->unk64_19) {
                modelRender_setEnvColorAndAlpha(0xFF, 0xFF, 0xFF, 0xFF);
            } else {
                modelRender_setEnvColorAndAlpha(0x60, 0x60, 0x60, 0xFF);
            }
            actor_preDraw(actor);
            break;
        case 0x3F:
            if (((ActorMarker *)arg2)->unk24_22 == 0x26E) {
                cheel_setState(actor, 6);
                actor->unk58 = 10.0f;
            } else {
                do { } while (0);
                cheel_setState(actor, 8);
            }
            break;
        case 0x3E:
            if (((ActorMarker *)arg2)->unk24_22 == 0) {
                if (activePlayer_getTransformation() == 0xC) {
                    activePlayer_checkInterrupt(0x54);
                } else {
                    func_80090460(0xF, actor->marker);
                }
            }
            break;
        case 0x40:
            _subaddieaudioquick_playSound(actor, actor->position, D_808015F4_cheel);
            cheel_setState(actor, 9);
            break;
        case 0x8F:
            if (arg2 == 4) {
                cheel_resetBend(actor);
            }
            break;
        default:
            return 0;
    }
    return 1;
}

ActorData* cheel_getActorData()
{
    return &D_80801644_cheel;
}
