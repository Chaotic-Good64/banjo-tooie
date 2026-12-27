#include "common.h"
#include "gameflags.h"

#include "core1/1E29B60.h"
#include "core2/1E691A0.h"
#include "core2/1E93440.h"
#include "core2/1E97EF0.h"
#include "core2/1E9A960.h"
#include "core2/1EAF950.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1EB45C0.h"
#include "core2/1EB5980.h"
#include "core2/1EB5E70.h"
#include "core2/1EC8070.h"
#include "core2/1ECB0F0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDCA30.h"
#include "core2/1EDFED0.h"
#include "core2/1EE5DF0.h"

typedef struct {
    f32 unk0[3];
    f32 unkC[3];
    f32 unk18[3];
    f32 unk24[3];
} Struct_chpiranha_fish;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    f32 unk4[3];
    f32 unk10;
    s32 unk14;
    s32 unk18;
    Struct_chpiranha_fish unk1C[1];
} Struct_chpiranha_mem;

extern s32 D_80801B10_chpiranha[];

Actor *_subaddiefind_findNearestActor(f32 *, s32, s32, f32 *);
void func_80090434(s32);
s32 mapModel_checkWallCollision(f32 *, f32 *, f32, f32 *, s32, s32);
s32 modelRender_wasLastDrawVisible(void);
s32 player_getCachedMoveCategory(void);
void chpiranha_moveTowardTarget(f32 *arg0, f32 *arg1, f32 *arg2, f32 arg3, f32 arg4, f32 *arg5, f32 *arg6);
void chpiranha_chooseActorTarget(Actor *actor, f32 *arg1, f32 arg2);
s32 chpiranha_hasLinkedStateChanged(Actor *actor);
void chpiranha_enterPlayerZone(Actor *actor);
f32 chpiranha_getPlayerSpeedSquared(void);
void chpiranha_leavePlayerZone(Actor *actor);
void chpiranha_spawnParticle(Actor *actor, f32 *position);
void chpiranha_updateFish(Actor *actor);

void chpiranha_free(Actor *arg0) {
    actor_resizeAdditionalMem(arg0, 0, 0);
    arg0->unk3C = NULL;
    flag_setValue(FLAG2_6A8_UNK, 0);
}

void chpiranha_drawFish(Actor *actor, GraphicsBuffers *arg1) {
    Struct_chpiranha_mem *mem = actor_getAdditionalMem(actor, 0);
    s32 model = marker_loadModel(actor->marker);
    Struct_chpiranha_fish *fish;
    f32 sp98[3];
    f32 sp8C[3];
    s32 i;
    void *shadow;

    for (i = 0, fish = mem->unk1C; i < actor->unk6C_0; i++, fish++) {
        ml_vec3f_assign_value(sp8C, 0.0f, fish->unk24[1] - 90.0f, 0);
        ml_vec3f_sum(sp98, actor->position, fish->unk0);
        func_800DF830(2);
        modelRender_setEnvAlpha(0xFF);
        modelRender_drawModel(sp98, sp8C, 0.075f, NULL, model);
        mem->unk1 |= modelRender_wasLastDrawVisible();
        if (i < 10) {
            shadow = asset_load(0x637);
            if (shadow != NULL) {
                sp98[1] = mem->unk10 + 6.0f;
                modelRender_setEnvAlpha(0xC0);
                func_800DF830(2);
                modelRender_drawModel(sp98, sp8C, 0.1f, NULL, (s32)shadow);
                mem->unk1 |= modelRender_wasLastDrawVisible();
            }
        }
    }
}

void chpiranha_setState(Actor *actor, s32 arg1) {
    if (actor->unk70_10 == 7) {
        actor->unk64_16 = TRUE;
    }
    func_80101FDC(actor, arg1);
    if (arg1 == 7) {
        actor->unk64_16 = FALSE;
    }
}

void chpiranha_init(Actor *actor) {
    actor->unk6C_0 = actor->unk74_7;
}

void chpiranha_update(Actor *actor) {
    f32 spA4[3];
    f32 sp98[3];
    f32 sp8C[3];
    f32 sp80[3];
    Struct_chpiranha_mem *mem = actor_getAdditionalMem(actor, 0);
    f32 sp70[3];
    f32 dt = time_getDelta();
    f32 distance;
    s32 pad[2];
    Actor *other;
    f32 sp50[3];
    f32 sp44[3];

    if (func_8010C9B0(actor->position, 0x5DC) == 0 && actor->unk5F != 0) {
        sfxsource_freeSfxsourceByIndex(actor->unk5F);
        actor->unk5F = 0;
        flag_setValue(FLAG2_6A8_UNK, FALSE);
    }
    if (actor->unk3C != NULL && actor->unk3C->unk24_22 == 0x22F) {
        ml_vec3f_copy(mem->unk4, actorList_getFromMarker(actor->unk3C)->position);
        mem->unk4[1] += 250.0f;
    }
    ml_vec3f_copy(sp98, actor->position);
    ml_getScaledVec3f(sp8C, &actor->actorDataf[4], dt);
    ml_vec3f_add(sp8C, actor->position);
    if (mapModel_checkWallCollision(sp98, sp8C, 75.0f, sp80, 3, 0)) {
        ml_vec3f_normalizeMagnitude(sp80);
        ml_getScaledVec3f(&actor->actorDataf[4], sp80, ml_vec3f_dot_product(&actor->actorDataf[4], sp80) * -1.5f);
        ml_getScaledVec3f(actor->actorDataf, sp80, 37.5f);
        ml_vec3f_add(actor->actorDataf, actor->position);
        if (actor->unk70_10 != 6) {
            mem->unk2 = actor->unk70_10;
            chpiranha_setState(actor, 6);
        }
    }
    chpiranha_moveTowardTarget(actor->actorDataf, actor->position, &actor->actorDataf[4], actor->actorDataf[3], 100.0f, NULL, spA4);
    activePlayer_getBodyPointPosition(5, sp70);
    distance = ml_get_dist_sq_horiz_vec3f(actor->position, actor->actorDataf);
    switch (actor->unk70_10) {
        case 7:
            if (actor->unk3C != NULL) {
                other = actorList_getFromMarker(actor->unk3C);
                if (actor->unk3C->unk24_22 == 0x22F) {
                    ml_vec3f_copy(actor->actorDataf, mem->unk4);
                    ml_vec3f_copy(actor->position, mem->unk4);
                }
                if (other->unk70_10 == 2) {
                    mem->unk4[1] += 150.0f;
                    chpiranha_chooseActorTarget(actor, mem->unk4, 100.0f);
                    chpiranha_setState(actor, 2);
                    actor->unk3C = NULL;
                    actor->unk58 = 0.0f;
                }
            } else {
                mem->unk4[1] += 150.0f;
                chpiranha_setState(actor, 3);
            }
            break;
        case 1:
            if (chpiranha_hasLinkedStateChanged(actor)) {
                chpiranha_setState(actor, 2);
            }
            if (actor->unk3C != NULL && actor->unk3C->unk24_22 == 0x22F) {
                ml_vec3f_copy(actor->actorDataf, mem->unk4);
                ml_vec3f_copy(actor->position, mem->unk4);
            }
            if (distance < 2500.0f) {
                chpiranha_chooseActorTarget(actor, mem->unk4, 100.0f);
            }
            break;
        case 2:
            if (distance < 2500.0f) {
                chpiranha_chooseActorTarget(actor, mem->unk4, 100.0f);
            }
            chpiranha_enterPlayerZone(actor);
            break;
        case 3:
            ml_vec3f_copy(actor->actorDataf, sp70);
            actor->actorDataf[1] += 50.0f;
            if (actor->marker->unk24_22 == 0x2C2) {
                actor->unk58 += dt;
                if (distance < 2500.0f && actor->unk58 > 0.5f && actor->unk6C_0 > 0.0f && player_getCachedMoveCategory() != 3 && chpiranha_getPlayerSpeedSquared() > 5000.0f) {
                    func_80090434(0xD);
                    actor->unk58 -= 0.5f;
                }
                if (distance > 2500.0f) {
                    sp50[1] = 0.0f;
                    ml_getHorizontalOffsetByYaw(sp50, activePlayer_getYaw(), 100.0f);
                    ml_vec3f_add(actor->actorDataf, sp50);
                    if (actor->actorDataf[3] < 250.0f) {
                        actor->actorDataf[3] *= 1.1f;
                    }
                }
                if (distance > 7500.0f) {
                    if (actor->actorDataf[3] < 250.0f) {
                        actor->actorDataf[3] *= 1.1f;
                    } else if (actor->actorDataf[3] > 100.0f) {
                        actor->actorDataf[3] *= 0.9f;
                    }
                }
                if (distance < 2750.0f) {
                    chpiranha_chooseActorTarget(actor, sp70, 50.0f);
                    chpiranha_setState(actor, 4);
                }
            } else {
                if (actor->actorDataf[3] < 100.0f) {
                    actor->actorDataf[3] += 5.0f;
                } else if (actor->actorDataf[3] > 100.0f) {
                    actor->actorDataf[3] -= 5.0f;
                }
                if (distance < 2500.0f) {
                    chpiranha_chooseActorTarget(actor, sp70, 50.0f);
                    chpiranha_setState(actor, 4);
                }
            }
            chpiranha_leavePlayerZone(actor);
            break;
        case 4:
            sp70[1] += 50.0f;
            actor->unk58 += dt;
            if (actor->marker->unk24_22 == 0x2C2) {
                if (actor->unk58 > 0.5f && actor->unk6C_0 > 0.0f && player_getCachedMoveCategory() != 3 && chpiranha_getPlayerSpeedSquared() > 5000.0f) {
                    func_80090434(0xD);
                    actor->unk58 -= 0.5f;
                }
            } else {
                if (actor->unk58 > 0.5f && actor->unk6C_0 > 0.0f && player_getCachedMoveCategory() != 3) {
                    func_80090434(0xD);
                    actor->unk58 -= 0.5f;
                }
            }
            if (actor->unk58 > 0.2f && player_getCachedMoveCategory() == 3) {
                if (actor->unk6C_0-- >= 1) {
                    ml_vec3f_sum(sp44, mem->unk1C[actor->unk6C_0].unk0, actor->position);
                    chpiranha_spawnParticle(actor, sp44);
                    actor->unk58 -= 0.2f;
                }
            }
            if (actor->unk6C_0 == 0) {
                actorMarker_mark_delete(actor->marker);
            }
            if (distance < 2500.0f) {
                chpiranha_chooseActorTarget(actor, sp70, 50.0f);
            }
            if (distance > 2500.0f || chpiranha_getPlayerSpeedSquared() > 0.0f) {
                chpiranha_setState(actor, 3);
            } else {
                chpiranha_leavePlayerZone(actor);
            }
            break;
        case 5:
            ml_vec3f_copy(actor->actorDataf, mem->unk4);
            if (actor->marker->unk24_22 != 0x2C2) {
                if (distance < 2500.0f) {
                    chpiranha_setState(actor, 2);
                }
                chpiranha_enterPlayerZone(actor);
            } else {
                if (chpiranha_getPlayerSpeedSquared() > 7500.0f && distance < 2500.0f) {
                    chpiranha_setState(actor, 2);
                }
            }
            break;
        case 6:
            if (distance < 2500.0f) {
                chpiranha_setState(actor, mem->unk2);
            }
            break;
    }
    if (mem->unk1 != 0 && actor->unk70_10 != 7) {
        chpiranha_updateFish(actor);
    }
    mem->unk1 = 0;
}

f32 chpiranha_getPlayerSpeedSquared(void) {
    f32 velocity[3];
    f32 length;

    activePlayer_get_velocity_vec3f(velocity);
    length = velocity[1];
    length = velocity[0] * velocity[0] + length * length + velocity[2] * velocity[2];
    return length;
}

void chpiranha_randomizeTarget(f32 *arg0, f32 *arg1, f32 arg2, f32 *arg3, f32 arg4, f32 arg5) {
    f32 temp_f22;
    f32 temp_f24;
    f32 temp_f26;
    s32 var_s0;

    var_s0 = 0;
    temp_f22 = -arg2;
loop_1:
    temp_f24 = rand_fBounded(temp_f22, arg2);
    temp_f26 = rand_fBounded(temp_f22, arg2);
    ml_vec3f_assign_value(arg1, temp_f24, temp_f26, rand_fBounded(temp_f22, arg2));
    var_s0 += 1;
    if (var_s0 < 0xA) {
        if (ml_get_dist_sq_horiz_vec3f(arg0, arg1) < (arg2 * arg2)) {
            goto loop_1;
        }
    }
    *arg3 = rand_fBounded(arg4, arg5);
}

void chpiranha_chooseFishTarget(Actor *actor, Struct_chpiranha_fish *fish) {
    if (actor->unk70_10 != 7) {
        chpiranha_randomizeTarget(fish->unk0, fish->unk18,
            (actor->unk70_10 == 4) ? ((actor->marker->unk24_22 == 0x2C2) ? 150.0f : 50.0f) : ((actor->unk70_10 == 3) ? 100.0f : 150.0f),
            &fish->unk24[2], (actor->unk70_10 == 1) ? 20.0f : 40.0f, (actor->unk70_10 == 1) ? 40.0f : 80.0f);
    } else {
        chpiranha_randomizeTarget(fish->unk0, fish->unk18, 5.0f, &fish->unk24[2], 5.0f, 5.0f);
    }
}

void chpiranha_chooseActorTarget(Actor *actor, f32 *arg1, f32 arg2)
{
  f32 sp3C[3];
  f32 *new_var;
  f32 *new_var2;
  ml_getdiff_vec3f(sp3C, actor->position, arg1);
  if ((!actor) && (!actor))
  {
  }
  new_var = sp3C;
  if (actor->unk70_10 != 7)
  {
    new_var2 = &actor->actorDataf[3];
    if (actor->marker->unk24_22 != 0x2C2)
    {
      chpiranha_randomizeTarget(new_var, actor->actorDataf, arg2, new_var2, (actor->unk70_10 == 5) ? (20.0f) : (25.0f), (actor->unk70_10 == 5) ? (20.0f) : (30.0f));
    }
    else
    {
      chpiranha_randomizeTarget(new_var, actor->actorDataf, arg2, &actor->actorDataf[3], (actor->unk70_10 == 5) ? (20.0f) : (25.0f), (actor->unk70_10 == 5) ? (20.0f) : (30.0f));
    }
  }
  else
  {
    chpiranha_randomizeTarget(new_var, actor->actorDataf, 5.0f, &actor->actorDataf[3], 5.0f, 5.0f);
  }
  ml_vec3f_add(actor->actorDataf, arg1);
}

void chpiranha_initFish(Actor *actor) {
    Struct_chpiranha_fish *fish;
    Struct_chpiranha_mem *mem;
    s32 i;

    actor_resizeAdditionalMem(actor, 0, actor->unk6C_0 * sizeof(Struct_chpiranha_fish) + 0x1C);
    mem = actor_getAdditionalMem(actor, 0);
    for (i = 0, fish = mem->unk1C; i < actor->unk6C_0; i++, fish++) {
        if (actor->marker->unk24_22 == 0x2C1) {
            ml_vec3f_assign_value(fish->unk0, rand_fBounded(-150.0f, 150.0f), rand_fBounded(-150.0f, 150.0f), rand_fBounded(-150.0f, 150.0f));
        } else {
            ml_vec3f_assign_value(fish->unk0, 0.0f, -50.0f, 0.0f);
        }
        ml_vec3f_clear(fish->unkC);
        ml_vec3f_clear(fish->unk24);
        chpiranha_chooseFishTarget(actor, fish);
    }
    ml_vec3f_assign_value(&actor->actorDataf[4], 0.0f, 1.0f, 0.0f);
    chpiranha_chooseActorTarget(actor, mem->unk4, 100.0f);
}

void chpiranha_setVectorMagnitude(f32 *arg0, f32 arg1, f32 arg2) {
    if (arg1 != 0.0f) {
        ml_vec3f_apply_scale(arg0, arg2 / arg1);
    }
}

void chpiranha_moveTowardTarget(f32 *arg0, f32 *arg1, f32 *arg2, f32 arg3, f32 arg4, f32 *arg5, f32 *arg6) {
    f32 dt = time_getDelta();
    f32 length;
    f32 sp3C[3];

    ml_getdiff_vec3f(arg6, arg0, arg1);
    length = ml_vec3f_magnitude(arg6);
    if (length < arg4 * 2.0f) {
        chpiranha_setVectorMagnitude(arg6, length, 8.0f * arg3);
    } else {
        chpiranha_setVectorMagnitude(arg6, length, arg3 * 2.0f);
    }
    arg1[0] += arg2[0] * dt + arg6[0] * dt * dt;
    arg1[1] += arg2[1] * dt + arg6[1] * dt * dt;
    arg1[2] += arg2[2] * dt + arg6[2] * dt * dt;
    arg2[0] += arg6[0] * dt;
    arg2[1] += arg6[1] * dt;
    arg2[2] += arg6[2] * dt;
    length = ml_vec3f_magnitude(arg2);
    if (arg3 < length) {
        chpiranha_setVectorMagnitude(arg2, length, arg3);
    }
    if (arg5 != NULL) {
        ml_vec3f_clear(sp3C);
        ml_getAnglesBetween(arg2, sp3C, arg5);
    }
}

void chpiranha_updateFish(Actor *actor) {
    Struct_chpiranha_mem *mem = actor_getAdditionalMem(actor, 0);
    Struct_chpiranha_fish *fish;
    s32 i;
    f32 sp58[3];

    for (i = 0, fish = mem->unk1C; i < actor->unk6C_0; i++, fish++) {
        chpiranha_moveTowardTarget(fish->unk18, fish->unk0, fish->unkC, fish->unk24[2], 150.0f, fish->unk24, sp58);
        if (ml_get_dist_sq_horiz_vec3f(fish->unk0, fish->unk18) < 2500.0f) {
            chpiranha_chooseFishTarget(actor, fish);
        }
    }
}

void chpiranha_enterPlayerZone(Actor *actor) {
    if (actor_isWithinActiveRegion(actor) != 0 && func_8010C9B0(actor->position, 0x384) != 0) {
        chpiranha_setState(actor, 3);
    }
}

void chpiranha_leavePlayerZone(Actor *actor) {
    s32 done = FALSE;

    if (actor_isWithinActiveRegion(actor) == 0) {
        done = TRUE;
    }
    if (actor->marker->unk24_22 != 0x2C2) {
        if (func_8010C9B0(actor->position, 0x384) == 0) {
            done = TRUE;
        }
    } else if (chpiranha_getPlayerSpeedSquared() < 2500.0f && rand_iBounded(0x19, 0x4B) < actor->unk58) {
        actor->unk58 = 0.0f;
        done = TRUE;
    }
    if (done) {
        chpiranha_setState(actor, 5);
        chpiranha_chooseActorTarget(actor, ((Struct_chpiranha_mem *)actor_getAdditionalMem(actor, 0))->unk4, 100.0f);
    }
}

s32 chpiranha_hasLinkedStateChanged(Actor *actor) {
    return (actor->unk3C != NULL) ? (actor->unk3C->unk12_1 != ((Struct_chpiranha_mem *)actor_getAdditionalMem(actor, 0))->unk18) : 1;
}

void chpiranha_spawnParticle(Actor *actor, f32 *position) {
    particleEmitter_spawnFromCommands(position, NULL, 1.0f, 1, D_80801B10_chpiranha);
}

Actor *chpiranha_findNearestTarget(Actor *arg0) {
    Actor *other;
    Actor *nearest;
    f32 sp24;
    f32 sp20;
    s32 pad;

    nearest = _subaddiefind_findNearestActor(arg0->position, 0x211, -1, &sp24);
    other = _subaddiefind_findNearestActor(arg0->position, 0x199, -1, &sp20);
    if (other && !nearest) {
        nearest = other;
    }
    if (other && nearest && ((sp20 < sp24) || (sp24 > 500.0f))) {
        nearest = other;
        sp24 = sp20;
    }
    other = _subaddiefind_findNearestActor(arg0->position, 0x19A, -1, &sp20);
    if (other && !nearest) {
        nearest = other;
    }
    if (other && nearest && ((sp20 < sp24) || (sp24 > 500.0f))) {
        nearest = other;
        sp24 = sp20;
    }
    if (nearest) {
        arg0->unk3C = nearest->marker;
    } else {
        arg0->unk3C = NULL;
    }
    if (sp24 > 500.0f) {
        arg0->unk3C = NULL;
    }
    return nearest;
}

s32 chpiranha_initFromEvent(Actor *actor, s32 arg1, s32 arg2) {
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    Struct_chpiranha_mem *mem;
    Actor *nearest;

    switch (arg1) {
        case 0x95:
            chpiranha_initFish(actor);
            mem = actor_getAdditionalMem(actor, 0);
            nearest = chpiranha_findNearestTarget(actor);
            mem->unk10 = actor->position[1];
            ml_vec3f_copy(mem->unk4, (actor->unk3C != NULL) ? nearest->position : actor->position);
            if (actor->marker->unk24_22 == 0x2C1) {
                mem->unk4[1] += 250.0f;
            } else {
                mem->unk4[1] += 100.0f;
            }
            ml_vec3f_copy(actor->position, mem->unk4);
            ml_vec3f_copy(actor->actorDataf, actor->position);
            ml_vec3f_copy(sp4C, actor->position);
            ml_vec3f_copy(sp40, actor->position);
            sp4C[1] += 50.0f;
            sp40[1] -= 500.0f;
            if (mapModel_checkFloorCollision(sp4C, sp40, sp34, actor->unk14)) {
                mem->unk10 = sp40[1];
            }
            mem->unk18 = (actor->unk3C != NULL) ? actor->unk3C->unk12_1 : 0;
            mem->unk1 = TRUE;
            if (actor->unk3C != NULL) {
                flag_setValue(FLAG_034_UNK, TRUE);
            }
            if (actor->marker->unk24_22 == 0x2C1) {
                chpiranha_setState(actor, (actor->unk3C != NULL) ? 1 : 2);
            } else {
                chpiranha_setState(actor, (actor->unk3C != NULL) ? 7 : 2);
            }
            actor->unk58 = 0.0f;
            actor->unk64_20 = func_800DB9B0() | flag_getValue(FLAG2_650_UNK);
            break;
        default:
            return FALSE;
    }
    return TRUE;
}

extern ActorData D_80801B60_chpiranha;
ActorData* chpiranha_actor2FC_getActorData()
{
    return &D_80801B60_chpiranha;
}
extern ActorData D_80801BA8_chpiranha;
ActorData* chpiranha_actor2FD_getActorData()
{
    return &D_80801BA8_chpiranha;
}
extern ActorData D_80801BF0_chpiranha;
ActorData* chpiranha_getActorData3()
{
    return &D_80801BF0_chpiranha;
}
