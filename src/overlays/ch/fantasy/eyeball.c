#include "common.h"
#include "gameflags.h"
#include "ch/skeletonexplode.h"
#include "core1/1E2B200.h"
#include "core2/1E7E9A0.h"
#include "core2/1E8DFA0.h"
#include "core2/1E93440.h"
#include "core2/1E97EF0.h"
#include "core2/1E9A960.h"
#include "core2/1EA9160.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1EB5980.h"
#include "core2/1EB5E70.h"
#include "core2/1EBA250.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED4E30.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDFED0.h"
#include "core2/1EE1510.h"
#include "core2/1EE27C0.h"
#include "core2/1EE5DF0.h"
#include "su/baddieDll.h"
#include "su/baddieaudioloop.h"
#include "su/baddiedialog.h"
#include "su/baddiefade.h"
#include "su/baddielink.h"
#include "su/deflect.h"

void _chskeletonexplode_setSoundIndex(Actor *, s32);
s32 _subaddiefind_findActorsByPropId(s32, Actor **, s32);
s32 _subaddielink_findMarker(void *);
void _subaddieskeleton_getReferencePosition(Actor *, s32, f32 *);
s32 mapModel_moveToCollision(f32 *, f32 *, f32 *, s32, f32);
void coords_setCameraTransform(f32 *, f32 *);
s32 player_getDistanceFromActor(Actor *);
void player_pushOutOfActorSphere(Actor *);
void player_predictBodyPointPosition(s32, f32 *, f32, s32);

void chfantasyeyeball_findClearDirection(Actor *actor, f32 *dist, f32 *yaw);
void chfantasyeyeball_setState(Actor *actor, s32 arg1);
void chfantasyeyeball_aimAtPoint(Actor *actor, f32 arg1, f32 arg2, f32 arg3);
void chfantasyeyeball_releasePlayer(Actor *actor);
s32 chfantasyeyeball_isPlayerInRange(Actor *actor);
void chfantasyeyeball_getEyePosition(Actor *actor, f32 *arg1);
void chfantasyeyeball_updateGaze(Actor *actor);
void chfantasyeyeball_pushLinkedActor(Actor *actor);
void chfantasyeyeball_lockControls(Actor *actor, f32 arg1, s32 arg2);
f32 chfantasyeyeball_getActiveCount(Actor *actor);
s32 func_80800FEC_chfantasyeyeball(Actor *actor);
void chfantasyeyeball_linkActors(Actor *actor, Actor *arg1);
void chfantasyeyeball_spawnExplosion(Actor *actor, f32 *arg1);

extern s32 D_80801E98_chfantasyeyeball[];
extern s32 D_80801EEC_chfantasyeyeball[];
extern ActorData D_80801F28_chfantasyeyeball;
extern s32 D_80801F70_chfantasyeyeball[];
extern u32 D_80801FB0_chfantasyeyeball[];
extern s32 D_80801FC0_chfantasyeyeball[];
extern ActorData D_80802008_chfantasyeyeball;

void chfantasyeyeball_initState(Actor *actor) {
    if (collectable_isCollected(0x4C, 1)) {
        actor_mark_delete(actor);
        return;
    }
    if (!(actor->unk74_7 - 0x32) && !collectable_isCollected(0x4C, 1)) {
        actor->unk64_20 = TRUE;
    } else {
        actor->unk64_20 = FALSE;
    }
    chfantasyeyeball_findClearDirection(actor, &actor->actorDataf[2], &actor->actorDataf[4]);
    chfantasyeyeball_findClearDirection(actor, &actor->actorDataf[0], &actor->actorDataf[1]);
    actor->unk64_19 = FALSE;
    _subaddielink_init(actor_getAdditionalMem(actor, 0));
    actor->actorDataf[6] = 0.0f;
}

void chfantasyeyeball_update(Actor *actor) {
    f32 position[3];
    s32 i;
    s32 emitter;
    Actor *child;
    Actor *other;
    f32 progress;

    _sudeflect_updateSphereCollisions(actor->position, actor->scale * 456.0f, actor->scale * 224.0f, 0xE);
    if (actor->unk7A_2) {
        return;
    }
    switch (actor->unk70_10) {
        case 1:
            if (func_8010C9B0(actor->position, 5000) && character_isFlying(character_getActiveIndex())) {
                chfantasyeyeball_setState(actor, 2);
            }
            break;
        case 2:
            if (actor_isAnimStopped(actor)) {
                chfantasyeyeball_setState(actor, 3);
            }
            if (!flag_getValue(FLAG2_6EC_UNK)) {
                timer_reachedZero_dupe(&actor->unk58);
                chfantasyeyeball_aimAtPoint(actor, actor->actorDataf[2], actor->actorDataf[4], ml_map_f(actor->unk58, 2.708f, 0.0f, 1.0f, 0.0f));
            }
            if (actor_isAnimAt(actor, 0.4f)) {
                sfxsource_playPackedAtPosition(0x8CBB5C1E, actor->position, 0x1B5801F4);
            } else if (actor_isAnimAt(actor, 0.0f)) {
                sfxsource_playPackedAtPosition(0x7FFB5C1D, actor->position, 0x1B5801F4);
            }
            break;
        case 3:
            if (!flag_getValue(FLAG2_6EC_UNK)) {
                if (!timer_reachedZero_dupe(&actor->unk58) || actor->unk64_19) {
                    chfantasyeyeball_aimAtPoint(actor, actor->actorDataf[2], actor->actorDataf[4], ml_map_f(actor->unk58, 2.708f, 0.0f, 1.0f, 0.0f));
                } else {
                    chfantasyeyeball_releasePlayer(actor);
                    flag_setValueTrue(FLAG2_6EC_UNK);
                }
            } else if (func_8010C9B0(actor->position, 5000)) {
                if (!character_isFlying(character_getActiveIndex())) {
                    chfantasyeyeball_setState(actor, 4);
                } else if (timer_reachedZero_dupe(&actor->actorDataf[3]) && chfantasyeyeball_isPlayerInRange(actor)) {
                    chfantasyeyeball_setState(actor, 5);
                }
            }
            break;
        case 4:
            if (actor_isAnimStopped(actor)) {
                chfantasyeyeball_setState(actor, 1);
            }
            break;
        case 5:
            if (actor_isAnimAt(actor, 0.55f)) {
                sfxsource_playPackedAtPosition((((u32)(rand_fBounded(1.15f, 1.25f) * 1023.0f) & 0x7FF) << 21) + 0x1B5E3D, actor->position, 0x1B5801F4);
                func_80108B04(actor, 1);
            } else if (actor_isAnimStopped(actor)) {
                chfantasyeyeball_setState(actor, 3);
            }
            break;
        case 7:
        case 0xA:
            if (actor_isAnimStopped(actor)) {
                if (actor->unk64_20) {
                    if (actor->actorData[7]) {
                        chfantasyeyeball_setState(actor, actor->unk70_10 == 7 ? 8 : 0xB);
                    } else {
                        actor_enableCollision((Actor *) _subaddielink_getActor(actor_getAdditionalMem(actor, 0)));
                        chfantasyeyeball_setState(actor, actor->unk70_10 == 7 ? 9 : 0xC);
                    }
                } else {
                    chfantasyeyeball_setState(actor, actor->unk70_10 == 7 ? 9 : 0xC);
                }
            }
            if (actor->unk64_20) {
                timer_reachedZero_dupe(&actor->unk58);
                chfantasyeyeball_aimAtPoint(actor, actor->actorDataf[2], actor->actorDataf[4], ml_map_f(actor->unk58, 2.708f, 0.0f, 1.0f, 0.0f));
            }
            if (actor_isAnimAt(actor, 0.35f)) {
                chfantasyeyeball_getEyePosition(actor, position);
                for (i = 0; i < 8; i++) {
                    emitter = func_800B53A4(3);
                    particleEmitter_setAsset(emitter, i + 0x9DF);
                    func_800BABB8(emitter, position, position, 3.0f, D_80801EEC_chfantasyeyeball);
                }
                sfxsource_playPackedAtPosition(0xBFDB5C13, actor->position, 0x1B5801F4);
                func_80108B04(actor, 2);
            }
            break;
        case 8:
        case 0xB:
            child = (Actor *) _subaddielink_getActor(actor_getAdditionalMem(actor, 0));
            if (timer_reachedZero_dupe(&actor->unk58)) {
                chfantasyeyeball_setState(actor, actor->unk70_10 == 8 ? 9 : 0xC);
            } else {
                chfantasyeyeball_aimAtPoint(actor, actor->actorDataf[2], actor->actorDataf[4], ml_map_f(actor->unk58, 2.708f, 0.0f, 1.0f, 0.0f));
            }
            _subaddiefade_setAlpha(child, ml_map_f(actor->unk58, 1.5f, 0.0f, 255.0f, 0.0f));
            break;
        case 6:
            other = (Actor *) _subaddielink_getActor(actor_getAdditionalMem(actor, 0));
            if (timer_reachedZero_dupe(&actor->unk58)) {
                chfantasyeyeball_releasePlayer(actor);
                chfantasyeyeball_setState(actor, 1);
            }
            progress = ml_map_f(actor->unk58, 1.5f, 0.0f, 0.0f, 1.0f);
            _subaddiefade_setAlpha(other, progress * 255.0f);
            chfantasyeyeball_aimAtPoint(actor, actor->actorDataf[0], actor->actorDataf[1], progress);
            break;
        case 9:
        case 0xC:
            if (actor->unk64_20) {
                timer_reachedZero_dupe(&actor->unk58);
                timer_reachedZero_dupe(&actor->actorDataf[5]);
                if (!actor->unk64_19) {
                    chfantasyeyeball_releasePlayer(actor);
                    func_800FC6B0(0x18);
                    actorMarker_mark_delete(actor->marker);
                    return;
                }
                chfantasyeyeball_aimAtPoint(actor, actor->actorDataf[2], actor->actorDataf[4], ml_map_f(actor->unk58, 2.708f, 0.0f, 1.0f, 0.0f));
            } else if (timer_reachedZero_dupe(&actor->actorDataf[5])) {
                actorMarker_mark_delete(actor->marker);
            }
            actor->alpha = ml_map_f(actor->actorDataf[5], 1.5f, 0.0f, 255.0f, 0.0f);
            break;
    }
    chfantasyeyeball_updateGaze(actor);
    player_setClimbParams(actor, actor->position, 0.75f);
    if (actor->unk70_10 != 9 && actor->unk70_10 != 0xC && actor->unk64_20) {
        chfantasyeyeball_pushLinkedActor(actor);
    }
}

void chfantasyeyeball_setState(Actor *actor, s32 arg1) {
    switch (arg1) {
        case 2:
            if (!flag_getValue(FLAG2_6EC_UNK)) {
                chfantasyeyeball_lockControls(actor, 4.0f, 0);
            }
            if (!flag_getValue(FLAG2_6D4_UNK)) {
                flag_setValueTrue(FLAG2_6D4_UNK);
                _subaddiedialog_show(actor->marker, 0x141A, 0xF, actor->position, 0x22);
            }
            break;
        case 3:
            actor->actorDataf[3] = chfantasyeyeball_getActiveCount(actor);
            break;
        case 7:
        case 0xA:
            if (actor->unk64_20 && !flag_getValue(FLAG2_6D5_UNK)) {
                flag_setValueTrue(FLAG2_6D5_UNK);
                _subaddiedialog_show(actor->marker, 0x141B, 0xF, actor->position, 0x22);
            }
            sfxsource_playPackedAtPosition(0xB31B5DB8, actor->position, 0x1B5801F4);
            if (actor->unk64_20) {
                func_80800FEC_chfantasyeyeball(actor);
                chfantasyeyeball_lockControls(actor, 2.708f, 0);
            }
            break;
        case 8:
        case 0xB:
            gcsfx_playPacked(0x4CBB5CEE);
            break;
        case 6:
            gcsfx_playPacked(0x4CBB5CED);
            _subaddieDll_entrypoint_4(actor, 1);
            chfantasyeyeball_lockControls(actor, 1.5f, 1);
            break;
        case 9:
        case 0xC:
            if (actor->unk64_20) {
                if (*(ActorMarker **)&actor->actorData[7]) {
                    chfantasyeyeball_linkActors(actor, actorList_getFromMarker(*(ActorMarker **)&actor->actorData[7]));
                } else if (!flag_getValue(FLAG2_6BD_UNK)) {
                    flag_setValueTrue(FLAG2_6BD_UNK);
                    _subaddiedialog_show(actor->marker, 0x141C, 0xF, actor->position, 0x22);
                }
            }
            actor->unk64_19 = FALSE;
            actor->actorDataf[5] = 1.5f;
            break;
    }
    func_80102424(actor, arg1);
}

s32 chfantasyeyeball_handleEvent(Actor *actor, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x3F:
            switch (actor->unk70_10) {
                case 1:
                case 2:
                case 4:
                case 6:
                    chfantasyeyeball_setState(actor, 7);
                    break;
                case 3:
                case 5:
                    chfantasyeyeball_setState(actor, 0xA);
                    break;
            }
            if (!collectable_isCollected(0x4C, 1)) {
                func_800FC6B0(0xE);
            }
            return 1;
        case 0x40:
            if (actor->actorDataf[6] <= 0.0f && !actor->unk7A_2) {
                sfxsource_playPackedAtPosition(0x3FEFA49D, actor->position, 0x4B000FA);
            }
            actor->actorDataf[6] = 2.0f;
            return 1;
        case 0x38:
            event_setPointerArg(D_80801E98_chfantasyeyeball);
            return 7;
        case 0x3D:
            switch (arg2) {
                Actor *child;
                Actor *other;
                f32 angles[2];
                f32 position[3];
                f32 distance;
                f32 position2[3];

                case 0:
                    if (!collectable_isCollected(0x4C, 1) && !collectable_isSpawned(0x4C, 1)) {
                        child = actorList_getFromMarker(collectable_spawnUncollectedItem(0x4C, 1, actor->position, 3, 0));
                        _subaddielink_setMarker(actor_getAdditionalMem(actor, 0), (s32) child->marker);
                        child->unk74_5 = FALSE;
                        actor_disableCollision(child);
                    }
                    return 1;
                case 1:
                    chfantasyeyeball_getEyePosition(actor, position);
                    other = func_80108528(0x483, position, 0, &actor);
                    character_getCoords(character_getActiveIndex(), position);
                    position[1] += 40.0f;
                    other->unk58 = ml_vec3f_distance(other->position, position) / 1200.0f;
                    player_predictBodyPointPosition(character_getActiveIndex(), position, other->unk58, 0);
                    distance = ml_vec3f_distance(other->position, position);
                    other->unk58 = distance / 1200.0f;
                    other->actorDataf[7] = ml_map_f(distance, 500.0f, 5000.0f, 100.0f, 600.0f);
                    ml_getAnglesBetween(other->position, position, angles);
                    ml_getOffsetFromRotation(&other->actorDataf[4], angles, 1200.0f);
                    return 1;
                case 2:
                    chfantasyeyeball_getEyePosition(actor, position2);
                    other = func_80108528(0x483, position2, 0, &actor);
                    other->scale = 3.0f;
                    _chskeletonexplode_spawnAtActorPosition(other, other->position);
                    return 1;
            }
            return 0;
        case 0xF: {
            Actor *other = actorList_getFromMarker(event_getPointerArg());

            _chskeletonexplode_setAppendageCount(other, 3, 2);
            _chskeletonexplode_setSoundIndex(other, 6);
            return 1;
        }
        case 0x1F:
            actor_preDraw(actor);
            modelRender_setAppendageVisibility(3, 1);
            return 1;
        case 0x2E:
            switch (((s16 *)&arg2)[0]) {
                case 0x141A:
                case 0x141B:
                case 0x141C:
                    actor->unk64_19 = FALSE;
                    break;
            }
            return 1;
        case 0x95:
            if (!_subaddielink_findMarker(actor_getAdditionalMem(actor, 0)) && !collectable_isCollected(0x4C, 1) && actor->unk64_20) {
                func_80108B04(actor, 0);
            }
            return 1;
    }
    return 0;
}

void chfantasyeyeball_linkActors(Actor *actor, Actor *arg1) {
    s32 pad;
    s32 link;

    actor->unk64_20 = FALSE;
    arg1->unk64_20 = TRUE;
    chfantasyeyeball_setState(arg1, 6);
    link = (s32) actor_getAdditionalMem(actor, 0);
    _subaddielink_copy(link, actor_getAdditionalMem(arg1, 0));
}

s32 func_80800FEC_chfantasyeyeball(Actor *actor) {
    Actor *others[15];
    s32 count = _subaddiefind_findActorsByPropId(0x482, others, 15);
    s32 index = -1;
    s32 lowest = 0xFF;
    s32 i;

    for (i = 0; i < count; i++) {
        if ((s32) others[i]->unk70_10 < 7 && actor != others[i] && (s32) others[i]->unk74_7 < lowest) {
            index = i;
            lowest = others[i]->unk74_7;
        }
    }
    if (index == -1) {
        actor->actorData[7] = 0;
        return FALSE;
    }
    actor->actorData[7] = (u32) others[index]->marker;
    return TRUE;
}

void chfantasyeyeball_findClearDirection(Actor *actor, f32 *dist, f32 *yaw) {
    f32 hit[3];
    f32 start;
    f32 offset[3];
    f32 end;

    start = rand_f() * 360.0f;
    *dist = (rand_f() * 20) + 20.0f;
    end = start + 360.0f;
    for (*yaw = start; (*yaw) < end; *yaw += 30.0f) {
        ml_getOffsetFromPitchYaw(offset, *dist, *yaw, 2500.0f);
        ml_vec3f_add(offset, actor->position);
        if (mapModel_checkFloorCollision(actor->position, offset, hit, 0) == 0) {
            return;
        }
    }
}

void chfantasyeyeball_aimAtPoint(Actor *actor, f32 arg1, f32 arg2, f32 arg3) {
    f32 direction[3];
    f32 end[3];
    f32 start[3];

    ml_getOffsetFromPitchYaw(end, arg1, arg2, 500.0f * arg3 + 2000.0f);
    ml_vec3f_add(end, actor->position);
    ml_vec3f_assign_value(start, actor->position[0], actor->position[1] + actor->scale * 224.0f, actor->position[2]);
    camera_getLookRotation(direction, start, end);
    coords_setCameraTransform(end, direction);
}

void chfantasyeyeball_lockControls(Actor *actor, f32 arg1, s32 arg2) {
    _subaddieDll_entrypoint_4(actor, 1);
    actor->unk58 = 2.708f;
    actor->unk64_19 = TRUE;
    if (arg2 == 0) {
        character_checkInterrupt(character_getActiveIndex(), 0x6B);
        camera_setActivePlayerMode(1);
        character_setControlState(character_getActiveIndex(), 2);
    }
}

void chfantasyeyeball_releasePlayer(Actor *actor) {
    character_setControlState(character_getActiveIndex(), 0);
    _subaddieDll_entrypoint_4(actor, 0);
    character_checkInterrupt(character_getActiveIndex(), 0x6C);
    camera_setActivePlayerMode(2);
    actor->unk64_19 = FALSE;
}

void chfantasyeyeball_pushLinkedActor(Actor *actor) {
    Actor *child;

    if (!collectable_isCollected(0x4C, 1) && actor->unk7C_12) {
        child = (Actor *) _subaddielink_getActor(actor_getAdditionalMem(actor, 0));
        if (child) {
            chfantasyeyeball_getEyePosition(actor, child->position);
            child->position[1] -= 48.0f;
            player_pushOutOfActorSphere(child);
        }
    }
}

void chfantasyeyeball_updateGaze(Actor *actor) {
    Unkfunc_800E0960_1 *bones = (Unkfunc_800E0960_1 *) actor_getBoneOverrides(actor->marker, 3);
    f32 position[3];
    f32 target[3];
    f32 angles[2];
    f32 delta;
    f32 time;

    if (bones) {
        delta = time_getDelta();
        if ((s32) actor->unk70_10 < 7) {
            character_getCoords(character_getActiveIndex(), target);
            chfantasyeyeball_getEyePosition(actor, position);
            ml_getAnglesBetween(position, target, angles);
            if (angles[0] < 310.0f && angles[0] > 180.0f) {
                angles[0] = 320.0f;
            }
            if (actor->unk70_10 == 1 || actor->unk70_10 == 4) {
                angles[0] = ml_normalizeAngle_f(80.0f - angles[0]);
            } else {
                angles[0] = ml_normalizeAngle_f(45.0f - angles[0]);
            }
            angles[1] = ml_normalizeAngle_f(angles[1] - actor->rotation[1]);
            actor->unk54 = ml_easeAngle(actor->unk54, angles[1], 0.75f, delta * 2.0f, 90.0f * delta);
            actor->unk50 = ml_easeAngle(actor->unk50, angles[0], 0.75f, delta * 2.0f, 90.0f * delta);
            boneList_reset(bones);
            boneList_setBlend(bones, 1.0f);
            boneList_addRotation(bones, 0x2C, -1.0f, actor->unk50, 0.0f, 0.0f);
            boneList_addRotation(bones, 1, -1.0f, 0.0f, actor->unk54, 0.0f);
            if (!timer_reachedZero_dupe(&actor->actorDataf[6])) {
                time = ml_map_f(actor->actorDataf[6], 2.0f, 0.0f, 1.0f, 0.0f);
                boneList_addScale(bones, 1, -1.0f, func_80013970(1800.0f * time) * 0.25f * time + 1.0f, func_80013970(2520.0f * time) * 0.25f * time + 1.0f, func_80013970(1080.0f * time) * 0.25f * time + 1.0f);
            }
        }
    }
}

f32 chfantasyeyeball_getActiveCount(Actor *actor) {
    Actor *others[10];
    s32 count = 0;
    s32 i;

    for (i = _subaddiefind_findActorsByPropId(0x482, others, 10) - 1; i >= 0; i--) {
        if ((s32) others[i]->unk70_10 < 7) {
            count++;
        }
    }
    return count * 0.5f;
}

void chfantasyeyeball_getEyePosition(Actor *actor, f32 *arg1) {
    if (actor->unk7C_12) {
        _subaddieskeleton_getReferencePosition(actor, 4, arg1);
    } else {
        ml_vec3f_copy(arg1, actor->position);
        arg1[1] += actor->scale * 224.0f;
    }
}

s32 chfantasyeyeball_isPlayerInRange(Actor *actor) {
    f32 distance = player_getDistanceFromActor(actor);

    if (distance > 5000.0f || distance < 500.0f) {
        return 0;
    }
    return player_canCachedPlayerReadInput();
}

ActorData* chfantasyeyeball_getActorData()
{
    return &D_80801F28_chfantasyeyeball;
}

void chfantasyeyeball_updateProjectile(Actor *actor) {
    f32 previous[3];
    f32 normal[3];
    s32 emitter;

    if (timer_reachedValueInc(&actor->actorDataf[3], 5.0f)) {
        chfantasyeyeball_spawnExplosion(actor, NULL);
        return;
    }
    ml_vec3f_copy(previous, actor->position);
    if (actor->actorDataf[3] <= actor->unk58) {
        ml_vec3f_translate_scale(actor->actorDataf, &actor->actorDataf[4], time_getDelta());
        ml_vec3f_assign_value(actor->position, actor->actorDataf[0], actor->actorDataf[1] + actor->actorDataf[7] * func_80013970(ml_map_f(actor->actorDataf[3], 0.0f, actor->unk58, 0.0f, 180.0f)), actor->actorDataf[2]);
    } else {
        actor->actorDataf[5] += -2000.0f * time_getDelta();
        ml_vec3f_translate_scale(actor->position, &actor->actorDataf[4], time_getDelta());
    }
    if (mapModel_moveToCollision(previous, actor->position, normal, 0x20020, actor->scale * 33.0f)) {
        ml_getdiff_vec3f(actor->actorDataf, actor->position, previous);
        ml_vec3f_reflect(actor->actorDataf, actor->actorDataf, normal);
        ml_getdiff_vec3f(actor->actorDataf, actor->position, actor->actorDataf);
        chfantasyeyeball_spawnExplosion(actor, actor->actorDataf);
        return;
    }
    _subaddieaudioloop_update(actor, actor->position, 1, D_80801FB0_chfantasyeyeball);
    emitter = func_800B53A4(1);
    particleEmitter_setAsset(emitter, rand_iBounded(0, 9) + 0x9DF);
    func_800BABB8(emitter, actor->position, NULL, 1.0f, D_80801F70_chfantasyeyeball);
    actor->rotation[0] += actor->unk50 * time_getDelta();
    actor->rotation[1] += actor->unk54 * time_getDelta();
}

s32 chfantasyeyeball_handleProjectileEvent(Actor *actor, s32 arg1, s32 arg2) {
    f32 position[3];
    Actor *other;

    switch (arg1) {
        case 0x3E:
            character_getCoords(character_getActiveIndex(), position);
            chfantasyeyeball_spawnExplosion(actor, position);
            return 1;
        case 0x3F:
            if ((*(ActorMarker **)&arg2)->unk18_16) {
                chfantasyeyeball_spawnExplosion(actor, actorList_getFromMarker((*(ActorMarker **)&arg2))->position);
            } else {
                chfantasyeyeball_spawnExplosion(actor, NULL);
            }
            return 1;
        case 0xF:
            other = actorList_getFromMarker(event_getPointerArg());
            _chskeletonexplode_setAppendageCount(other, 3, 2);
            _chskeletonexplode_setSoundIndex(other, 6);
            actorMarker_mark_delete(actor->marker);
            return 1;
        case 0x1F:
            actor_preDraw(actor);
            modelRender_setAppendageVisibility(3, 1);
            return 1;
        case 0x95:
            actor->unk54 = rand_fBounded(180.0f, 360.0f);
            actor->unk50 = rand_fBounded(180.0f, 360.0f);
            ml_vec3f_copy(actor->actorDataf, actor->position);
            actor->actorDataf[3] = 0.0f;
            return 1;
    }
    return 0;
}

void chfantasyeyeball_spawnExplosion(Actor *actor, f32 *arg1) {
    s32 i;
    s32 p;

    for (i = 0; i < 8; i++) {
        p = func_800BABB8(0, actor->position, arg1 ? arg1 : actor->position, 1.0f, D_80801FC0_chfantasyeyeball);
        particleEmitter_setAsset(p, i + 0x9DF);
        particleEmitter_emitN(p, 3);
    }
    _chskeletonexplode_spawnAtActorPosition(actor, arg1 ? arg1 : actor->position);
    sfxsource_playPackedAtPosition(0x7FFF441F, actor->position, 0x4B000FA);
}

ActorData* chfantasyeyeball_getProjectileData()
{
    return &D_80802008_chfantasyeyeball;
}
