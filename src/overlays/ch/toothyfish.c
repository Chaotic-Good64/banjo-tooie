#include "common.h"
#include "ca/pod.h"
#include "gc/goto.h"
#include "su/baddieaudioquick.h"
#include "su/baddiesect.h"
#include "su/baddieskeleton.h"
#include "su/deflect.h"
#include "core2/1EA5180.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1EB5980.h"
#include "core2/1EB5E70.h"
#include "core2/1EBA250.h"
#include "core2/1EBCFC0.h"
#include "core2/1EC8070.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED4E30.h"
#include "core2/1ED8C80.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC070.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDCA30.h"
#include "core2/1EDED00.h"
#include "core2/1EDFED0.h"
#include "core2/1EE1510.h"
#include "core2/1EE27C0.h"
#include "core2/1EE5DF0.h"

// The fish has five teeth; every tooth has a flag (0x4F6 + n) that is set once it is gone.
typedef struct {
    f32 unk0[3];
    f32 unkC[3];
    f32 toothShake[5];
    s32 unk2C;
    f32 unk30;
    u8 toothGone[5];
    u8 toothDamage[5];
    u8 teethLeft;
} Struct_chtoothyfish;

ActorMarker *_sueggmove_getOwner(ActorMarker *);
u32 _sueggmove_entrypoint_2(ActorMarker *);
void _gcgoto_movePlayerToYaw(s32, s32, f32);
void activePlayer_startTimedDrone(f32 *, f32, s32, s32);
void character_setDroneTargetPosition(s32, f32 *);
void func_800F49A8(s32, s32);
void func_800F4A00(s32, s32);
s32 _subaddie3d_findVerticalCollision(f32 *, f32, f32, f32 *);
void chtoothyfish_setState(Actor *actor, s32 arg1);
void chtoothyfish_spawnToothParticles(f32 *position, f32 yOffset, f32 scale, f32 yaw);
void chtoothyfish_playMouthSounds(Actor *actor);
void chtoothyfish_damageTooth(Actor *actor, Struct_chtoothyfish *mem, s32 tooth);
void chtoothyfish_updateToothCount(Actor *actor, Struct_chtoothyfish *mem);
s32 chtoothyfish_findToothIndex(s32 arg0);
void chtoothyfish_damageWithEgg(Actor *actor, ActorMarker *egg);
void chtoothyfish_setSwimState(Actor *actor, s32 arg1);
void func_80800F6C_chtoothyfish(f32 *position, f32 yOffset, f32 scale);
void chtoothyfish_spawnLostTooth(Actor *actor, s32 tooth);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chtoothyfish_Anim;

void chtoothyfish_actor30F_update(Actor *actor);
void chtoothyfish_actor30F_free(Actor *actor);
void chtoothyfish_actor30F_init(Actor *actor);
s32 chtoothyfish_actor30F_eventHandler(Actor *actor, s32 arg1, s32 arg2);
void chtoothyfish_actor310_update(Actor *actor);
void chtoothyfish_actor310_free(s32 arg0);
void chtoothyfish_actor310_init(Actor *actor);

s32 D_80801760_chtoothyfish[6] = { 0x00130544, 0x000D00CC, 0x01330016, 0x7FFF0001, 0x0FA01D4C, 0x00000000 };
s32 D_80801778_chtoothyfish[5] = { 0x001305CE, 0x000A0066, 0x00167FFF, 0x00010FA0, 0x1D4C0000 };
u32 D_8080178C_chtoothyfish[4] = { 0x001303ED, 0x000D0040, 0x004C0016, 0x46500000 };
u32 D_8080179C_chtoothyfish[4] = { 0x001303ED, 0x000D004C, 0x00590016, 0x46500000 };
s32 D_808017AC_chtoothyfish[6] = { 0x00130546, 0x000D00CC, 0x00E60016, 0x7D000001, 0x0FA01D4C, 0x00000000 };
s32 D_808017C4_chtoothyfish[6] = { 0x00130547, 0x000D00CC, 0x00E60016, 0x7D000001, 0x0FA01D4C, 0x00000000 };

Struct_chtoothyfish_Anim D_808017DC_chtoothyfish[7] = {
    { 0.0f, 0, 0 },
    { 2.0f, 0x119, 1 },
    { 1.2f, 0xFA, 66 },
    { 1.5f, 0xFA, 66 },
    { 2.0f, 0x11A, 1 },
    { 2.0f, 0x11A, 1 },
    { 2.0f, 0x11A, 1 },
};

s16 D_80801814_chtoothyfish[34] = {
    0x001D, 0x09D9, 0x0016, 0x1004, 0x0001, 0x0000, 0x0023, 0x0000,
    0x0000, 0x0032, 0x0000, 0x001B, 0x0096, 0x00C8, 0x0007, 0x0001,
    0x0015, 0x0000, 0x00CC, 0x002B, 0x0180, 0x0480, 0x0020, 0xFFFF,
    0xFEFF, 0x002F, 0x0040, 0x0040, 0x0000, 0x0000, 0x0019, 0x0000,
    0x0033, 0x0000,
};

f32 D_80801858_chtoothyfish[3] = { 0.17f, 0.68f, -1.0f };
f32 D_80801864_chtoothyfish[3] = { 0.43f, 0.91f, -1.0f };

ActorData D_80801870_chtoothyfish = {
    /*0x0*/ 0x2D4,
    /*0x2*/ 0x30F,
    /*0x4*/ 0x6C5,
    /*0x6*/ 1,
    /*0x8*/ D_808017DC_chtoothyfish,
    /*0xC*/ chtoothyfish_actor30F_update,
    /*0x10*/ chtoothyfish_actor30F_update,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0x2EE0,
    /*0x1A*/ 0x2AF8,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0xC68,
    /*0x28*/ chtoothyfish_actor30F_free,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0x40,
    /*0x32*/ 0,
    /*0x34*/ chtoothyfish_actor30F_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0,
    /*0x3E*/ 0,
    /*0x40*/ chtoothyfish_actor30F_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s16 D_808018B8_chtoothyfish[46] = {
    0x001D, 0x09D9, 0x0016, 0x1004, 0x002C, 0x0000, 0x0064, 0x0000,
    0x0000, 0x00C8, 0x0000, 0x000B, 0x000F, 0x001E, 0x000F, 0x0000,
    0x0001, 0x0000, 0x0023, 0x0000, 0x0000, 0x0032, 0x0000, 0x001B,
    0x0096, 0x00C8, 0x0007, 0x0001, 0x0015, 0x0000, 0x00CC, 0x002B,
    0x0180, 0x0280, 0x0020, 0xFFFF, 0xFEFF, 0x002F, 0x0040, 0x0040,
    0x0000, 0x0000, 0x0019, 0x0000, 0x0033, 0x0000,
};

ActorData D_80801914_chtoothyfish = {
    /*0x0*/ 0x2D5,
    /*0x2*/ 0x310,
    /*0x4*/ 0x73A,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chtoothyfish_actor310_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x800,
    /*0x28*/ chtoothyfish_actor310_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chtoothyfish_actor310_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chtoothyfish_actor30F_init(Actor *actor) {
    Struct_chtoothyfish *mem = actor_getAdditionalMem(actor, 0);
    s32 i;
    s32 count = 0;

    for (i = 0; i < 5; i++) {
        mem->toothGone[i] = flag_getValue(0x4F6 + i);
        if (!mem->toothGone[i]) {
            count++;
        }
        mem->toothDamage[i] = 0;
        mem->toothShake[i] = 0.0f;
    }
    if (count == 0) {
        chtoothyfish_setState(actor, 4);
    }
    mem->unk30 = 1.0f;
    mem->unk2C = 0;
    actor->unk6C_0 = _subaddiesect_findSection(actor);
}

void chtoothyfish_setState(Actor *actor, s32 arg1) {
    if (arg1 == actor->unk70_10) {
        return;
    }
    func_80102424(actor, arg1);
    switch (arg1) {
        case 1:
            break;
        case 2:
            _subaddieaudioquick_playSound(actor, actor->position, D_80801760_chtoothyfish);
            soundEffect_play(0xE);
            break;
        case 3:
            _subaddieaudioquick_playSound(actor, actor->position, D_80801778_chtoothyfish);
            soundEffect_play(0x10);
            break;
        case 4:
            break;
    }
}

void chtoothyfish_spawnToothParticles(f32 *position, f32 yOffset, f32 scale, f32 yaw) {
    s32 n = rand_iBounded(0, 5);
    s32 e = func_800B53A4(n);

    func_800BABB8(e, position, NULL, 1.0f, (s32 *)D_80801814_chtoothyfish);
    particleEmitter_setMaxHeight((unkStruct800BA198 *)e, position[1] + yOffset);
    particleEmitter_setStartSizeRange((unkStruct800BA198 *)e, 0.16f * scale, 0.3f * scale);
    particleEmitter_setAlphaRange((unkStruct800BA198 *)e, 0.45f * scale, 0.6f * scale);
    particleEmitter_setSphericalVelocityRange((unkStruct800BA198 *)e, -0x4B, yaw - 75.0f, 0x4B0, -0xF, yaw + 75.0f, 0x5DC);
    particleEmitter_emitN(e, n);
}

void chtoothyfish_playMouthSounds(Actor *actor) {
    f32 position[3];

    if (actor->unk7C_12) {
        _subaddieskeleton_tryGetReferencePosition(actor->marker, 0xA, position);
        _subaddieaudioquick_playAtAnimTimes(actor, position, D_8080178C_chtoothyfish, (u32 *)D_80801858_chtoothyfish);
        _subaddieaudioquick_playAtAnimTimes(actor, position, D_8080179C_chtoothyfish, (u32 *)D_80801864_chtoothyfish);
    }
}

void chtoothyfish_damageTooth(Actor *actor, Struct_chtoothyfish *mem, s32 tooth) {
    if (mem->toothDamage[tooth] >= 0x1E) {
        func_80108B04(actor, tooth);
        actor->unk74_29 = TRUE;
    } else {
        _subaddieaudioquick_playSound(actor, actor->position, D_808017AC_chtoothyfish);
        mem->toothShake[tooth] = 1.0f;
    }
}

void chtoothyfish_updateToothCount(Actor *actor, Struct_chtoothyfish *mem) {
    s32 i;
    s32 count = 0;

    for (i = 0; i < 5; i++) {
        if (mem->toothGone[i] == 0) {
            count++;
        }
    }
    if (count != mem->teethLeft) {
        if (count != 0) {
            chtoothyfish_setState(actor, 2);
        } else {
            chtoothyfish_setState(actor, 3);
        }
        mem->teethLeft = count;
    }
}

void chtoothyfish_actor30F_free(Actor *actor) {
    if (actor->unk70_10 == 6) {
        chtoothyfish_setState(actor, 5);
    }
}

void chtoothyfish_actor30F_update(Actor *actor) {
    Struct_chtoothyfish *mem = actor_getAdditionalMem(actor, 0);
    s32 i;
    Unkfunc_800E0960_1 *bones;

    if (actor->unk64_19) {
        actor_disableMarkerCollision(actor);
    } else {
        actor_enableMarkerCollision(actor);
        if (mem->unk30 < 1.0f) {
            mem->unk30 += 0.3f * time_getDelta();
        }
    }
    actor->actorDataf[3] = mem->unk30 * 200.0f;
    actor_setPathSpeed(actor, actor->actorDataf[3]);
    func_80105834(actor);
    actor->rotation[0] = 0.0f;
    actor->rotation[1] += ml_balancedNormalizeAngle_diff_f(actor->unk54, actor->rotation[1]) * 0.1f;
    bones = (Unkfunc_800E0960_1 *)actor_getBoneOverrides(actor->marker, 5);
    if (bones != NULL) {
        for (i = 0; i < 5; i++) {
            if (mem->toothShake[i] > 0.005f || mem->toothShake[i] < -0.005f) {
                mem->toothShake[i] *= -0.9f;
            }
            boneList_addRotation(bones, 0x5A - i, 1.0f, mem->toothShake[i] * 15.0f, mem->toothShake[i] * 15.0f, mem->toothShake[i] * 0);
        }
    }
    if (actor->unk74_29) {
        chtoothyfish_updateToothCount(actor, mem);
    }
    switch (actor->unk70_10) {
        case 1:
            break;
        case 2:
            if (actor_isAnimAt(actor, 0.999f)) {
                chtoothyfish_setState(actor, 1);
            }
            break;
        case 3:
            if (actor_isAnimAt(actor, 0.25f)) {
                chtoothyfish_setState(actor, 4);
            }
            break;
        case 4: {
            f32 mouth[3];

            ml_getOffsetFromPitchYaw(mouth, -actor->rotation[0] - 30.0f, actor->rotation[1], actor->scale * 80.0f);
            ml_vec3f_add(mouth, actor->position);
            _sudeflect_updateSphereCollisions(mouth, actor->scale * 70.0f, actor->scale * 80.0f, 4);
            if (player_isCachedWithinRange(mouth, actor->scale * 70.0f) && bs_getSplitStatus() != 3) {
                coords_setView((s32)mem->unk0, (s32)mem->unkC);
                _gcgoto_movePlayerToYaw(0xF8, 1, actor->rotation[1] + 180.0f);
                actor->unk64_20 = TRUE;
                activePlayer_startTimedDrone(actor->position, 4.0f, 0, 0);
                chtoothyfish_setState(actor, 5);
            }
            break;
        }
        case 6:
            mem->unk30 = 0.0f;
            break;
        case 5: {
            f32 mouth[3];

            ml_getOffsetFromPitchYaw(mouth, -actor->rotation[0] - 20.0f, actor->rotation[1], actor->scale * 80.0f);
            ml_vec3f_add(mouth, actor->position);
            if (!player_isCachedWithinRange(mouth, actor->scale * 150.0f)) {
                chtoothyfish_setState(actor, 4);
            }
            break;
        }
    }
    chtoothyfish_playMouthSounds(actor);
    if (actor->unk7C_12) {
        if (rand_percentChance(0.03f) || (actor->unk70_10 == 2 && rand_percentChance(0.1f))) {
            f32 position[3];

            _subaddieskeleton_tryGetReferencePosition(actor->marker, 6, position);
            chtoothyfish_spawnToothParticles(position, 1000.0f, actor->scale, actor->rotation[1]);
        }
    }
}

s32 chtoothyfish_findToothIndex(s32 arg0) {
    arg0 &= 0x78000000;
    switch (arg0) {
        case 0x28000000: return 0;
        case 0x08000000: return 1;
        case 0x10000000: return 2;
        case 0x18000000: return 3;
        case 0x20000000: return 4;
    }
    return -1;
}

void chtoothyfish_damageWithEgg(Actor *actor, ActorMarker *egg) {
    Struct_chtoothyfish *mem = actor_getAdditionalMem(actor, 0);
    s32 isEgg = TRUE;
    s32 damage = 0;
    s32 tooth;
    s32 i;

    if (actor->unk7C_12 && egg != NULL) {
        switch (egg->unk24_22) {
            default:
                isEgg = FALSE;
                break;
            case 0x26C:
                damage = 0xA;
                break;
            case 0x26D:
                damage = 0x14;
                break;
            case 0x26F:
                damage = 0x1E;
                break;
            case 0x26E:
                damage = 0x14;
                break;
        }
        if (damage != 0 && isEgg) {
            if (_sueggmove_getOwner(egg) == actor->marker) {
                tooth = chtoothyfish_findToothIndex(_sueggmove_entrypoint_2(egg));
                if (tooth >= 0) {
                    mem->toothDamage[tooth] += damage;
                    if (damage == 0x1E) {
                        if (tooth > 0) {
                            i = tooth - 1;
                            if (!mem->toothGone[tooth - 1]) {
                                mem->toothDamage[i] += 0xA;
                                mem->toothShake[i] = 0.5f;
                                if (mem->toothDamage[i] >= 0x1E) {
                                    func_80108B04(actor, tooth - 1);
                                }
                            }
                        }
                        if (tooth < 4) {
                            i = tooth + 1;
                            if (!mem->toothGone[tooth + 1]) {
                                mem->toothDamage[i] += 0xA;
                                mem->toothShake[i] = 0.5f;
                                if (mem->toothDamage[i] >= 0x1E) {
                                    func_80108B04(actor, tooth + 1);
                                }
                            }
                        }
                    }
                    if (!mem->toothGone[tooth]) {
                        chtoothyfish_damageTooth(actor, mem, tooth);
                    }
                }
            }
        }
    }
}

s32 chtoothyfish_actor30F_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    Struct_chtoothyfish *mem = actor_getAdditionalMem(actor, 0);
    f32 target[3];
    f32 rotation[3];
    s32 player;
    s32 i;

    switch (arg1) {
        case 0x49:
            if (actor->unk64_20) {
                player = character_getActiveIndex();
                actor_setPathProgressAndFacing(actor, 0.73f);
                actor_updateMarkerTransform(actor);
                ml_getOffsetFromPitchYaw(target, -actor->rotation[0], actor->rotation[1], actor->scale * 150.0f);
                ml_vec3f_add(target, actor->position);
                ml_vec3f_assign_value(rotation, 0.0f, actor->rotation[1], 0.0f);
                character_warpToPosition(player, target);
                character_setRotation(player, rotation);
                character_applySwapControlState(player, 5);
                character_resetDrone(player);
                character_setDroneTargetPosition(player, target);
                func_800F49A8(player, 1);
                func_800F4A00(player, 1);
                character_setDroneCallback(player, func_8010D5DC, actor->marker);
                ml_getOffsetFromPitchYaw(target, -actor->rotation[0], actor->rotation[1], actor->scale * 350.0f);
                ml_vec3f_add(target, actor->position);
                character_droneToPositionInTime(player, target, 2.0f);
                mem->unk30 = 0.0f;
                actor->unk79_4 = 0xF;
                actor->unk64_20 = FALSE;
                actor->unk64_19 = TRUE;
                actor->unk58 = 5.0f;
                _capod_entrypoint_13(actor->marker, NULL, 0x2E, 0xA4C);
            }
            break;
        case 0x32:
            actor->unk64_19 = FALSE;
            break;
        case 0x3E:
            chtoothyfish_damageWithEgg(actor, (ActorMarker *)arg2);
            break;
        case 0x3D:
            chtoothyfish_spawnLostTooth(actor, arg2);
            break;
        case 0x1F:
            actor_preDraw(actor);
            for (i = 0; i < 5; i++) {
                if (mem->toothGone[i]) {
                    modelRender_setAppendageVisibility(i + 3, 0);
                } else {
                    modelRender_setAppendageVisibility(i + 3, 1);
                }
            }
            break;
        default:
            return 0;
    }
    return 1;
}

ActorData* chtoothyfish_actor30F_getActorData()
{
    return &D_80801870_chtoothyfish;
}
void chtoothyfish_actor310_init(Actor *actor) {
    Actor *fish = actorList_getFromMarker(actor->unk3C);

    _subaddieskeleton_tryGetReferencePosition(actor->unk3C, actor->unk6C_0 + 4, actor->position);
    _subaddieaudioquick_playSound(actor, actor->position, D_808017C4_chtoothyfish);
    actor->scale = fish->scale;
    actor->rotation[2] = fish->rotation[2];
    actor->rotation[0] = fish->rotation[0];
    ml_getHorizontalOffsetByYaw(&actor->actorDataf[4], ml_getYawBetween(fish->position, actor->position), 3000.0f);
    actor->actorDataf[5] = 200.0f;
    actor->actorDataf[7] = -1000.0f;
    func_80103140(actor, (u16)(actor->unk6C_0 + 0x73A), actor->marker->unk16);
}

void chtoothyfish_actor310_free(s32 arg0) 
{
}

void chtoothyfish_setSwimState(Actor *actor, s32 arg1) {
    func_80101FDC(actor, arg1);
    switch (arg1) {
        case 2:
            actor->unk50 = rand_fBounded(165.0f, 195.0f);
            break;
        case 4:
            actor->unk50 = rand_fBounded(45.0f, 135.0f);
            break;
    }
}

void func_80800F6C_chtoothyfish(f32 *position, f32 yOffset, f32 scale) {
    s32 n = rand_iBounded(0, 5);
    s32 e = func_800B53A4(n);

    func_800BABB8(e, position, NULL, 1.0f, (s32 *)D_808018B8_chtoothyfish);
    particleEmitter_setMaxHeight((unkStruct800BA198 *)e, position[1] + yOffset);
    particleEmitter_setStartSizeRange((unkStruct800BA198 *)e, 0.08f * scale, 0.15f * scale);
    particleEmitter_setAlphaRange((unkStruct800BA198 *)e, 0.09f * scale, 0.18f * scale);
    particleEmitter_emitN(e, n);
}

void chtoothyfish_actor310_update(Actor *actor) {
    f32 step[3];
    f32 dt;

    dt = time_getDelta();
    ml_getScaledVec3f(step, &actor->actorDataf[4], dt);
    switch (actor->unk70_10) {
        case 1:
            ml_vec3f_add(actor->position, step);
            actor->actorDataf[4] *= 0.7f;
            actor->actorDataf[6] *= 0.7f;
            actor->actorDataf[5] += actor->actorDataf[7] * dt;
            if (actor->actorDataf[5] < -50.0f) {
                chtoothyfish_setSwimState(actor, 2);
            }
            actor->rotation[0] += 400.0f * dt;
            actor->rotation[1] += 200.0f * dt;
            if (rand_percentChance(0.2f)) {
                func_80800F6C_chtoothyfish(actor->position, 200.0f, actor->scale);
            }
            break;
        case 2:
            ml_vec3f_add(actor->position, step);
            actor->actorDataf[4] *= 0.7f;
            actor->actorDataf[6] *= 0.7f;
            actor->actorDataf[5] += actor->actorDataf[7] * dt;
            if (_subaddie3d_findVerticalCollision(actor->position, 0, actor->scale * -200.0f, &actor->actorDataf[1])) {
                if (actor->position[1] + step[1] > actor->actorDataf[1] + 20.0f * actor->scale) {
                    actor->position[1] += step[1];
                } else {
                    chtoothyfish_setSwimState(actor, 4);
                }
            } else if (actor_isNearIdealPitch(actor, 4.0f)) {
                chtoothyfish_setSwimState(actor, 3);
            } else {
                actor_turnToIdealPitch(actor, 4.0f);
            }
            if (rand_percentChance(0.2f)) {
                func_80800F6C_chtoothyfish(actor->position, 200.0f, actor->scale);
            }
            break;
        case 3:
            actor->actorDataf[4] *= 0.7f;
            actor->actorDataf[6] *= 0.7f;
            actor->actorDataf[5] += actor->actorDataf[7] * dt;
            actor->position[0] += actor->actorDataf[4];
            actor->position[2] += actor->actorDataf[6];
            if (_subaddie3d_findVerticalCollision(actor->position, 0, actor->scale * -200.0f, &actor->actorDataf[1])) {
                if (actor->position[1] + step[1] > actor->actorDataf[1] + 50.0f * actor->scale) {
                    actor->position[1] += step[1];
                } else {
                    chtoothyfish_setSwimState(actor, 4);
                }
            } else {
                actor->position[1] += step[1];
            }
            if (!actor_isNearIdealPitch(actor, 3.0f)) {
                actor_turnToIdealPitch(actor, 3.0f);
            }
            if (!actor_isNearIdealYaw(actor, 3.0f)) {
                actor_turnToIdealYaw(actor, 3.0f);
            }
            if (rand_percentChance(0.1f)) {
                actor->unk50 = rand_fBounded(140.0f, 220.0f);
            }
            if (rand_percentChance(0.1f)) {
                actor->unk54 = actor->rotation[1] + rand_fBounded(-90.0f, 90.0f);
            }
            if (rand_percentChance(0.2f)) {
                func_80800F6C_chtoothyfish(actor->position, 200.0f, actor->scale);
            }
            break;
        case 4:
            if (actor->position[1] > actor->actorDataf[1] + 10.0f * actor->scale) {
                actor->position[1] += actor->actorDataf[5] * dt;
            } else if (actor->position[1] < actor->actorDataf[1]) {
                actor->position[1] += 4.0f;
            }
            if (!actor_isNearIdealPitch(actor, 8.0f)) {
                actor_turnToIdealPitch(actor, 8.0f);
            } else {
                chtoothyfish_setSwimState(actor, 5);
            }
            break;
        case 5:
            if (actor->position[1] > actor->actorDataf[1] + 10.0f * actor->scale) {
                actor->position[1] += actor->actorDataf[5] * dt;
            } else if (actor->position[1] < actor->actorDataf[1] + 5.0f * actor->scale) {
                actor->position[1] += 4.0f;
            } else {
                actor->unk7C_14 = FALSE;
            }
            break;
    }
}

void chtoothyfish_spawnLostTooth(Actor *actor, s32 tooth) {
    Actor *spawned;
    Struct_chtoothyfish *mem = actor_getAdditionalMem(actor, 0);

    spawned = actor_spawnChild(0x310, &actor);
    flag_setValueTrue(0x4F6 + tooth);
    mem->toothGone[tooth] = TRUE;
    spawned->unk3C = actor->marker;
    spawned->unk6C_0 = tooth;
}

ActorData* chtoothyfish_actor310_getActorData()
{
    return &D_80801914_chtoothyfish;
}
