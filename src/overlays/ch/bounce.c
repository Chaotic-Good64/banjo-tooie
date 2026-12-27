#include "common.h"
#include "gameflags.h"
#include "props.h"

typedef struct {
    /* 0x00 */ u16 flags;
    /* 0x02 */ s16 propId;
    /* 0x04 */ s16 count;
    /* 0x06 */ s16 soundId;
    /* 0x08 */ f32 volume;
    /* 0x0C */ s16 sampleRate;
    /* 0x0E */ s16 speedX;
    /* 0x10 */ s16 rangeX;
    /* 0x12 */ s16 speedY;
    /* 0x14 */ s16 rangeY;
    /* 0x16 */ s16 speedZ;
    /* 0x18 */ s16 rangeZ;
    /* 0x1C */ f32 bounciness;
    /* 0x20 */ f32 yaw;
} Bundle_chbounce;

// actor memory 2
typedef struct {
    /* 0x00 */ f32 position[3];
    /* 0x0C */ f32 velocity[3];
    /* 0x18 */ f32 yaw;
    /* 0x1C */ f32 spin;
    /* 0x20 */ f32 age;
    /* 0x24 */ u32 unk24_31 : 1;
    /* 0x24 */ u32 bundleId : 7;
    /* 0x24 */ u32 unk24_23 : 1;
    /* 0x24 */ u32 unk24_16 : 7;
    /* 0x24 */ u32 state : 3;
    /* 0x24 */ u32 pad24_0 : 13;
    /* 0x28 */ s16 soundId;
    /* 0x2A */ s16 sampleRate;
    /* 0x2C */ f32 volume;
    /* 0x30 */ s16 bounceCount;
    /* 0x32 */ u16 flags;
} Mem_chbounce;

typedef struct {
    f32 angle;
    f32 speedScale;
    f32 yaw;
} Spawn_chbounce;

typedef struct {
    u8 pad0[0x1C];
    f32 unk1C;
} Struct_chbounce_105494;

extern Spawn_chbounce D_80127188;

f32 rand_f(void);
f32 rand_fBounded(f32, f32);
f32 time_getDelta(void);
f32 mlAbsF(f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
void ml_getdiff_vec3f(f32[3], f32[3], f32[3]);
void ml_getScaledVec3f(f32[3], f32[3], f32);
void ml_vec3f_add(f32[3], f32[3]);
void ml_vec3f_apply_scale(f32[3], f32);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void ml_vec3f_copy(f32[3], f32[3]);
f32 ml_vec3f_dot_product(f32[3], f32[3]);
void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
f32 ml_vec3f_magnitude(f32[3]);
void ml_vec3f_normalizeMagnitude(f32[3]);
void ml_vec3f_set_length(f32[3], f32);
Actor *actorList_getFromMarker(ActorMarker *);
void *actor_getAdditionalMem(Actor *, s32);
void actor_mark_delete(Actor *);
s32 event_sendToActor(Actor *, s32, s32);
f32 mapModel_getBottomY(void);
s32 mapModel_checkFloorCollision(f32[3], f32[3], f32[3], s32);
s32 mapModel_checkWallCollision(f32[3], f32[3], f32, f32[3], s32, s32);
void sfxsource_setSoundListPitch(f32);
void sfxsource_setSoundListVolume(s32);
void sfxsource_setSoundId(s32);
s32 collision_findLineHit(f32[3], f32[3], f32[3], s32);
s32 collision_findProviderSweepHit(f32[3], f32[3], f32, f32[3], s32, s32);
s32 gcbound_findPointInRegion(f32[3], s32, s32);
s32 map_hasSectionFlag(s32);
f32 actorMarker_getCollisionRadius(ActorMarker *);
void ml_vec3f_rotate_yaw(f32[3], f32[3], f32);
void *actor_resizeAdditionalMem(Actor *, s32, s32);
void actor_clearShadow(Actor *);
Struct_chbounce_105494 *actor_getPathState(Actor *);
Actor *actor_spawnWithYaw_f32(s32, f32[3], s32);
void actor_enableMarkerCollision(Actor *);
u32 actor_setMarkerCollision(Actor *, s32);
u32 actor_hasMarkerCollision(Actor *);
void sfxsource_playPooled(s32, s32, f32[3], s32 *);
s32 _gclevel_isLevelComplete(s32);
void chbounce_spawnBundleAtCoords(s32, f32[3]);
Actor *chbounce_spawnBundle(s32, f32[3], Actor *);
void chbounce_free(Actor *);

Bundle_chbounce D_80800FE0_chbounce[34] = {
    { 33, 500, 1, 0x404, 1.8f, 0x4E20, 100, 50, 500, 250, 100, 50, 0.6f, 0.0f },
    { 45, 528, 1, 0, 1.25f, 0x3E80, 0, 0, 200, 0, 0, 0, 0.2f, 315.0f },
    { 1, 553, 1, 1001, 1.25f, 0x4650, 50, 150, 500, 250, 50, 150, 0.6f, 0.0f },
    { 33, 553, 1, 1001, 1.25f, 0x4650, 0, 0, 750, 250, 0, 0, 0.6f, 0.0f },
    { 33, 553, 2, 1001, 1.25f, 0x4650, 50, 150, 500, 250, 50, 150, 0.6f, 0.0f },
    { 33, 553, 3, 1001, 1.25f, 0x4650, 50, 150, 500, 250, 50, 150, 0.6f, 0.0f },
    { 0x481, 553, 1, 0x404, 1.2f, 0x4E20, 250, 0, 200, 0, 0, 0, 0.6f, 0.0f },
    { 0x481, 553, 1, 0x404, 1.2f, 0x4E20, 350, 0, 350, 0, 0, 0, 0.6f, 0.0f },
    { 0x481, 553, 1, 0x404, 1.2f, 0x4E20, 450, 0, 400, 0, 0, 0, 0.6f, 0.0f },
    { 0x481, 553, 1, 0x404, 1.2f, 0x4E20, 550, 0, 450, 0, 0, 0, 0.6f, 0.0f },
    { 0x481, 553, 1, 0x404, 1.2f, 0x4E20, 650, 0, 500, 0, 0, 0, 0.6f, 0.0f },
    { 0x681, 553, 1, 0x404, 1.2f, 0x4E20, 250, 0, 200, 0, 0, 0, 0.0f, 0.0f },
    { 0x681, 553, 1, 0x404, 1.2f, 0x4E20, 350, 0, 350, 0, 0, 0, 0.0f, 0.0f },
    { 0x681, 553, 1, 0x404, 1.2f, 0x4E20, 450, 0, 400, 0, 0, 0, 0.0f, 0.0f },
    { 0x681, 553, 1, 0x404, 1.2f, 0x4E20, 550, 0, 450, 0, 0, 0, 0.0f, 0.0f },
    { 0x681, 553, 1, 0x404, 1.2f, 0x4E20, 650, 0, 500, 0, 0, 0, 0.0f, 0.0f },
    { 0x480, 553, 1, 0x404, 1.2f, 0x4E20, 250, 0, 200, 0, 0, 0, 0.5f, 0.0f },
    { 0x480, 553, 1, 0x404, 1.2f, 0x4E20, 300, 0, 250, 0, 0, 0, 0.5f, 0.0f },
    { 0x480, 553, 1, 0x404, 1.2f, 0x4E20, 400, 0, 325, 0, 0, 0, 0.5f, 0.0f },
    { 0x480, 553, 1, 0x404, 1.2f, 0x4E20, 650, 0, 450, 0, 0, 0, 0.5f, 0.0f },
    { 0x480, 553, 1, 0x404, 1.2f, 0x4E20, 950, 0, 500, 0, 0, 0, 0.5f, 0.0f },
    { 0, 457, 1, 0x418, 1.25f, 0x3E80, 20, 30, 500, 500, 20, 30, 0.6f, 0.0f },
    { 0, 459, 1, 0x418, 1.25f, 0x3E80, 20, 30, 500, 500, 20, 30, 0.6f, 0.0f },
    { 0, 460, 1, 0x418, 1.25f, 0x3E80, 20, 30, 500, 500, 20, 30, 0.6f, 0.0f },
    { 33, 407, 1, 1001, 1.25f, 0x4650, 0, 0, 750, 250, 0, 0, 0.6f, 0.0f },
    { 33, 406, 1, 1001, 1.25f, 0x4650, 0, 0, 750, 250, 0, 0, 0.6f, 0.0f },
    { 0xC80, 0, 1, 0x404, 1.2f, 0x4E20, 250, 0, 1000, 0, 0, 0, 0.5f, 0.0f },
    { 0x2400, 0, 1, 0x629, 1.0f, 0x36B0, 50, 30, 1000, 50, 50, 30, 0.5f, 0.0f },
    { 0x1021, 543, 1, 1001, 1.25f, 0x3E80, 0, 0, 500, 250, 100, 50, 0.6f, 0.0f },
    { 0x1024, 543, 1, 1001, 1.25f, 0x3E80, 0, 0, 500, 250, 0, 0, 0.6f, 0.0f },
    { 0x1024, 543, 1, 1001, 1.25f, 0x3E80, 0, 0, 0, 0, 0, 0, 0.6f, 0.0f },
    { 41, 543, 1, 1001, 1.25f, 0x3E80, 300, 0, 500, 250, -300, -100, 0.6f, 180.0f },
    { 41, 543, 1, 1001, 1.25f, 0x3E80, -100, -100, 750, 250, -300, -100, 0.6f, 0.0f },
    { 0x401, 553, 1, 1001, 1.25f, 0x4650, 300, 100, 600, 250, 300, 100, 0.6f, 0.0f },
};

f32 D_808014A8_chbounce = 400.0f;
s32 D_808014AC_chbounce[4] = { 0x0021001D, 0x001E0001, 0x00C80BB8, 0x00000000 };

void chbounce_resetSpawnDefaults(void) {
    Spawn_chbounce *spawn = &D_80127188;

    spawn->angle = 0.0f;
    spawn->speedScale = 1.0f;
    spawn->yaw = 0;
}

void chbounce_entrypoint_1(void) {
}

void chbounce_setSpawnAngle(f32 arg0) {
    D_80127188.angle = arg0;
}

void chbounce_setSpawnYaw(f32 arg0) {
    D_80127188.yaw = arg0;
}

void chbounce_spawnFromIntegerPosition(s32 arg0, s32 *arg1) {
    f32 sp1C[3];

    ml_vec3i_to_vec3f(sp1C, arg1);
    chbounce_spawnBundleAtCoords(arg0, sp1C);
}

s32 chbounce_chooseBundleProp(void) {
    f32 roll;
    s32 hasLevel10;
    s32 hasLevel12;

    roll = rand_f();
    hasLevel10 = _gclevel_isLevelComplete(0x10);
    hasLevel12 = _gclevel_isLevelComplete(0x12);
    if (cheat_isActive(9)) {
        return 0x229;
    }
    if (map_hasSectionFlag(0x8000)) {
        return 0x229;
    }
    if (!hasLevel10 && !hasLevel12) {
        return 0x229;
    }
    if (hasLevel10) {
        if (!flag_getAndSetValue(FLAG_031_FTT_ITEM_HONEYCOMB_SKILL_STOP, 1)) {
            return 0x197;
        }
        if (roll < 0.04998779297f) {
            return 0x197;
        }
    }
    if (hasLevel12) {
        if (!flag_getAndSetValue(FLAG_030_FTT_ITEM_HONEYCOMB_RANDOM_STOP, 1)) {
            return 0x196;
        }
        if (roll < 0.04998779297f) {
            return 0x196;
        }
    }
    return 0x229;
}

Actor *chbounce_spawnBundle(s32 bundleId, f32 position[3], Actor *parent) {
    Bundle_chbounce *bundle = &D_80800FE0_chbounce[bundleId];
    Actor *actor = NULL;
    ActorMarker *marker = (parent != NULL) ? parent->marker : NULL;
    Mem_chbounce *mem;
    Struct_chbounce_105494 *temp;
    f32 yaw;
    f32 x;
    f32 spin;
    f32 speed;
    s32 i;

    for (i = 0; i < bundle->count; i++) {
        D_80127188.angle += 360.0f / bundle->count;
        if (marker && position) {}
        while (D_80127188.angle >= 360.0f) {
            D_80127188.angle -= 360.0f;
        }
        if (i == 0 && marker != NULL) {
            actor = actorList_getFromMarker(marker);
        } else if (bundle->propId != 0x229) {
            actor = actor_spawnWithYaw_f32(bundle->propId, position, 0);
        } else {
            actor = actor_spawnWithYaw_f32(chbounce_chooseBundleProp(), position, 0);
        }
        if (actor != NULL) {
            actor_resizeAdditionalMem(actor, 2, sizeof(Mem_chbounce));
            mem = actor_getAdditionalMem(actor, 2);
            actor->unk7A_3 = TRUE;
            mem->bundleId = bundleId;
            mem->state = 1;
            mem->unk24_16 = 1;
            mem->soundId = bundle->soundId;
            mem->volume = bundle->volume;
            mem->sampleRate = bundle->sampleRate;
            ml_vec3f_copy(mem->position, actor->position);
            ml_vec3f_copy(actor->position, mem->position);
            if (D_80127188.speedScale != 1.0f) {
                ml_vec3f_assign_value(mem->velocity, bundle->speedX * D_80127188.speedScale, rand_fBounded(0.0f, bundle->rangeY) + bundle->speedY, bundle->speedZ * D_80127188.speedScale);
                D_80127188.speedScale = 1.0f;
            } else {
                x = rand_fBounded(0.0f, bundle->rangeX);
                yaw = rand_fBounded(0.0f, bundle->rangeY);
                ml_vec3f_assign_value(mem->velocity, (f32)x + bundle->speedX, (f32)yaw + bundle->speedY, rand_fBounded(0.0f, bundle->rangeZ) + bundle->speedZ);
            }
            if (bundle->flags & 0x400) {
                speed = rand_fBounded(0.0f, bundle->rangeX) + bundle->speedX;
                ml_vec3f_getVecFromYaw(mem->velocity, D_80127188.yaw, speed);
                mem->velocity[1] = rand_fBounded(0.0f, bundle->rangeY) + bundle->speedY;
            } else {
                spin = D_808014A8_chbounce;
                spin *= -1.0f;
                mem->spin = spin;
                D_808014A8_chbounce = spin;
                if (bundle->flags & 0x20) {
                    yaw = bundle->yaw;
                } else {
                    yaw = rand_fBounded(0.0f, 360.0f);
                }
                actor->rotation[1] = mem->yaw = yaw;
                ml_vec3f_rotate_yaw(mem->velocity, mem->velocity, yaw + D_80127188.angle);
            }
            mem->age = 0.0f;
            mem->unk24_31 = FALSE;
            mem->unk24_23 = TRUE;
            mem->flags = bundle->flags;
            if (bundle->flags & 0x200) {
                temp = actor_getPathState(actor);
                if (temp != NULL) {
                    temp->unk1C = mem->position[1];
                }
            }
        }
    }
    return actor;
}

void chbounce_spawnFromActor(s32 bundle_id, Actor *actor) {
    D_80800FE0_chbounce[bundle_id].yaw = actor->rotation[1];
    chbounce_spawnBundle(bundle_id, actor->position, actor);
}

void chbounce_spawnBundleAtCoords(s32 arg0, f32 position[3]) {
    chbounce_spawnBundle(arg0, position, NULL);
}

Actor *chbounce_spawnItemBundle(s32 bundleId, f32 position[3], s32 propId) {
    Actor *actor;
    Mem_chbounce *mem;

    D_80800FE0_chbounce[bundleId].propId = propId;
    actor = chbounce_spawnBundle(bundleId, position, NULL);
    mem = actor_getAdditionalMem(actor, 2);
    switch (propId) {
    case PROP_1C9_NEST_FIRE_EGGS:
    case PROP_1CA_NEST_ICE_EGGS:
    case PROP_1CB_NEST_GRENADE_EGGS:
    case PROP_1CC_NEST_CLOCKWORK_EGGS:
    case PROP_1F4_JINJO_REAL:
        mem->soundId = 0x404;
        mem->volume = 1.8f;
        mem->sampleRate = 20000;
        break;
    case PROP_136_CHEATOPAGE_REAL:
    case PROP_3C6_TICKET_REAL:
        mem->soundId = 0x404;
        mem->volume = 1.8f;
        mem->sampleRate = 20000;
        break;
    case 0x513:
        mem->soundId = 0x3E9;
        mem->volume = 1.0f;
        mem->sampleRate = 16000;
        break;
    case 0x517:
        mem->soundId = 0x53D;
        mem->volume = 1.6f;
        mem->sampleRate = 16000;
        break;
    case PROP_21F_JIGGY_REAL:
        break;
    }
    return actor;
}

s32 chbounce_findCollision(Actor *actor, f32 from[3], f32 to[3], f32 normal[3], s32 arg4) {
    s32 hit;
    f32 height;
    Mem_chbounce *mem;
    s32 index;
    s32 temp;

    mem = actor_getAdditionalMem(actor, 2);
    if ((mem->flags & 0x80) && actor->unk70_25 != 0) {
        index = gcbound_findPointInRegion(to, actor->unk70_25 - 1, actor->unk70_4 - 1);
        if (index == -1) {
            ml_getdiff_vec3f(normal, to, from);
            ml_vec3f_normalizeMagnitude(normal);
            ml_vec3f_copy(to, from);
            return 1;
        }
        actor->unk70_4 = index + 1;
    }
    height = actorMarker_getCollisionRadius(actor->marker) * 0.6666667f;
    from[1] += height;
    to[1] += height;
    if (arg4) {
        hit = mapModel_checkWallCollision(from, to, height, normal, 3, actor->unk14);
        if (hit == 0) {
            hit = mapModel_checkFloorCollision(from, to, normal, actor->unk14);
            if (hit != 0) {
                ml_vec3f_add(to, normal);
            }
        }
    } else {
        temp = actor_hasMarkerCollision(actor);
        actor_setMarkerCollision(actor, 0);
        hit = collision_findProviderSweepHit(from, to, height, normal, 3, actor->unk14);
        actor_setMarkerCollision(actor, temp);
        if (hit == 0) {
            hit = collision_findLineHit(from, to, normal, actor->unk14);
            if (hit != 0) {
                ml_vec3f_add(to, normal);
            }
        }
    }
    from[1] -= height;
    to[1] -= height;
    return hit;
}

void chbounce_updateMotion(Actor *actor) {
    f32 dt;
    Mem_chbounce *mem;
    Bundle_chbounce *bundle;
    f32 previous[3];
    f32 step[3];
    f32 normal[3];
    Struct_chbounce_105494 *temp;
    f32 speed;
    f32 scale;

    actor_clearShadow(actor);
    dt = time_getDelta();
    mem = actor_getAdditionalMem(actor, 2);
    bundle = &D_80800FE0_chbounce[mem->bundleId];
    switch (mem->state) {
    case 1:
        mem->age += dt;
        ml_vec3f_copy(previous, mem->position);
        ml_getScaledVec3f(step, mem->velocity, dt);
        ml_vec3f_add(mem->position, step);
        if (mem->age > 1.2f) {
            mem->unk24_31 = TRUE;
        }
        if (!((bundle->flags & 0x40) && mem->age < 1.2f) && (chbounce_findCollision(actor, previous, mem->position, normal, bundle->flags & 8) || ((bundle->flags & 0x200) && mem->velocity[1] < -(bundle->rangeY / 2 + bundle->speedY)))) {
            if (bundle->flags & 0x204) {
                ml_vec3f_assign_value(normal, 0.0f, 1.0f, 0.0f);
            }
            ml_vec3f_apply_scale(mem->velocity, -1.0f);
            ml_vec3f_apply_scale(normal, ml_vec3f_dot_product(mem->velocity, normal) * 2.0f);
            ml_getdiff_vec3f(mem->velocity, normal, mem->velocity);
            mem->bounceCount++;
            if (mem->soundId != 0) {
                scale = (mem->flags & 0x2000) ? ml_map_f(mem->bounceCount, 1.0f, 4.0f, 1, 0.65f) : 1.0f;
                sfxsource_setSoundListPitch(mem->volume * scale);
                sfxsource_setSoundListVolume(mem->sampleRate * scale);
                sfxsource_setSoundId(mem->soundId);
                sfxsource_playPooled(3, actor->unk70_0, mem->position, D_808014AC_chbounce);
            }
            ml_vec3f_apply_scale(mem->velocity, bundle->bounciness);
            speed = ml_vec3f_magnitude(mem->velocity);
            if (speed > 800.0f) {
                speed = 800.0f;
                ml_vec3f_set_length(mem->velocity, speed);
            }
            if ((speed < 200.0f && normal[1] > 0.75f) || speed < 10.0f) {
                mem->state = 2;
                mem->unk24_31 = TRUE;
                if (bundle->flags & 0x10) {
                    actor_enableMarkerCollision(actor);
                }
            }
            if (bundle->flags & 0x200) {
                temp = actor_getPathState(actor);
                if (temp != NULL) {
                    mem->position[1] = temp->unk1C;
                }
            }
        } else if (bundle->flags & 0x100) {
            mem->velocity[1] -= 4000.0f * dt;
        } else if (bundle->flags & 0x800) {
            mem->velocity[1] -= 750.0f * dt;
        } else {
            mem->velocity[1] -= 1500.0f * dt;
        }
        ml_vec3f_copy(actor->position, mem->position);
        break;
    case 2:
        if (bundle->flags & 2) {
            mem->yaw += mem->spin * dt;
            while (mem->yaw >= 360.0f) {
                mem->yaw -= 360.0f;
            }
            while (mem->yaw < 0.0f) {
                mem->yaw += 360.0f;
            }
            actor->rotation[1] = mem->yaw;
        }
        if (mlAbsF(mem->spin) < 0.1f || !(bundle->flags & 2)) {
            chbounce_free(actor);
        }
        break;
    }
    if (actor->position[1] < mapModel_getBottomY() - 1000.0f) {
        if (event_sendToActor(actor, 0x4D, 0) > 0) {
            chbounce_free(actor);
        } else {
            actor_mark_delete(actor);
        }
    }
}

f32 *chbounce_getVelocity(Actor *actor) {
    return ((Mem_chbounce *)actor_getAdditionalMem(actor, 2))->velocity;
}

s32 chbounce_entrypoint_10(Actor *actor) {
    return ((Mem_chbounce *)actor_getAdditionalMem(actor, 2))->unk24_31 == FALSE;
}

void chbounce_free(Actor *actor) {
    actor->unk7A_3 = FALSE;
    actor_resizeAdditionalMem(actor, 2, 0);
}
