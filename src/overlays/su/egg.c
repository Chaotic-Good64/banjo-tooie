#include "common.h"
#include "gameflags.h"

typedef struct {
    u8 pad0[0x4];
    f32 unk4;
} Struct_su_egg_temp_v0;

typedef struct {
    f32 unk0;
    u8 pad4[0x4];
    s32 unk8;
} Struct_su_egg_sp1C;

typedef struct {
    f32 unk0;
    f32 unk4;
    s32 unk8;
} Struct_suegg_64;

typedef struct {
    u8 pad[0xA];
    u8 unkA_3 : 5;
    u8 unkA_0 : 3;
} BF_suegg_propA;

typedef struct {
    u8 pad0[0x38];
    u32 unk38_24 : 8;
    u32 unk38_23 : 1;
    u32 unk38_22 : 1;
    u32 unk38_0 : 22;
} Struct_suegg_4;

typedef struct {
    u8 pad[0x2A];
    u8 hi : 5;
    u8 b : 1;
    u8 lo : 2;
} BF_b2A_2;

typedef struct {
    u8 pad[0x39];
    u8 hi : 1;
    u8 b : 1;
    u8 lo : 6;
} BF_b39_6;

typedef struct {
    u8 pad0[0x3A];
    s16 unk3A;
} Struct_suegg_390;

typedef struct {
    u8 pad0[0x39];
    u8 unk39_7 : 1;
    u8 pad39_0 : 7;
} Struct_suegg_9;

typedef struct {
    u8 pad[0x39];
    u8 b : 1;
    u8 lo : 7;
} BF_b39_7;

typedef struct {
    u8 pad0[0x14];
    s32 unk14[5];
    f32 unk28;
    u8 pad2C[0x4];
    f32 unk30;
    s32 unk34;
    u8 unk38;
    s16 unk3A;
} Struct_suegg_11;

typedef struct {
    u8 pad0[0x30];
    f32 unk30;
} Struct_suegg_12;

typedef struct {
    u8 pad0[0x39];
    u8 unk39_7 : 1;
    u8 unk39_6 : 1;
    u8 unk39_5 : 1;
    u8 pad39_0 : 5;
} Struct_suegg_17;

typedef struct {
    u8 pad0[0x3C];
    s32 marker;
    u8 pad40[4];
} Struct_suegg_entrypoint_21;

typedef struct {
    u8 pad0[0x38];
    u32 unk38_24 : 8;
    u32 unk38_23 : 1;
    u32 unk38_22 : 1;
    u32 unk38_21 : 1;
    u32 unk38_0 : 21;
    s32 light;
} Struct_suegg_light;

void *actor_getAdditionalMem(Actor *, u32);
void light_free(s32);
s32 _chlightfader_updateLight(s32, f32, s32);
s32 _sueggmove_isCollisionActive(Actor*);
s32 gcbound_getViewport(s32);
f32 camera_getZoomScale(s32);
void ml_getdiff_vec3f(f32[3], f32[3], f32[3]);
f32 ml_remainder_f(f32, f32);
f32 time_getDelta(void);
s32 _egg_getTypeFromPropId(u32);
void _fxegg_spawnConfigured(s32, f32 *, f32);
void actor_mark_delete(Actor*);
void sfxsource_playPooled(s32, s32, f32[3], s32*);
s32 map_hasSectionFlag(s32);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
s32 character_getMaxCharacters();
s32 func_800F6438(u32);
f32 ml_vec3f_distance_sq(f32 a[3], f32 b[3]);
void *character_getPlayerState(s32);
s32 ml_clipSegmentToCylinder(f32 *, f32 *, f32 *, f32, f32, f32 *, f32 *);
void _bsfirstp_entrypoint_7(void *, f32 *, f32 *);
void character_getCoords(s32, f32[3]);
void collision_setSource(s32, s32);
s32 actor_enableCollision(Actor*);
s32 character_checkInterruptWithMarker(s32, s32, ActorMarker*);
void collision_clearSource();
s32 actor_disableCollision(Actor*);
ActorMarker *actor_findNearestAlongPath(ActorMarker *, f32 *, f32 *, f32);
s32 cheat_isActive(u32);
s32 flag_getValue(s32 index);
s32 character_isInFirstPersonState(s32);
s32 character_isInFirstPersonView();
Actor *actor_spawnWithYaw_f32(s32, s32, s32);
void _sumissilehome_init(Actor *, s32 *);
void _sumissilehome_setTargetProp(Actor *, s32 *, s32);
void _sumissilehome_setTurnSpeed(Actor *, s32 *, f32);
void _sumissilehome_setExcludedPlayer(Actor *, s32 *, s32);
void _sueggmove_reset(Actor *);
void player_getCachedCoords(f32 *);
void light_setNearFar(s32, s32, s32);
void light_setPosition(s32, f32 *);
s32 coords_isSphereVisible(f32 *, f32);

void suegg_initAnimation(s32 *arg0);
void suegg_updateAnimation(Actor *arg0);
void suegg_removeActor(Actor *arg0, s32 arg1);
s32 suegg_findTargetPlayer(Actor *arg0);
int suegg_updateCollision(Actor *arg0, s32 arg1);
void suegg_entrypoint_15(s32 arg0);
void suegg_getPreviousPosition(s32 arg0, s32 arg1);
void suegg_updateLight(Actor *arg0);
s32 suegg_destroyForPlayer(Actor *arg0, s32 arg1);

s32 _suegg_entrypoint_10(s32, s32, s32);

void *D_80800E40_suegg[5] = {
    NULL,
    NULL,
    NULL,
    _suegg_entrypoint_10,
    NULL,
};

s32 D_80800E54_suegg[4] = { 0x00130407, 0x000D0199, 0x01B30016, 0x32C80000 };
s32 D_80800E64_suegg[5] = { 0x00130418, 0x000D00F3, 0x010C0016, 0x2EE00000, 0x00000000 };

void *suegg_getActorData(void) {
    return D_80800E40_suegg;
}

void suegg_initAnimation(s32 *arg0) {
    Struct_su_egg_sp1C *sp1C;
    Struct_su_egg_temp_v0 *temp_v0;

    temp_v0 = actor_getAdditionalMem(arg0, 0);
    sp1C = temp_v0;
    temp_v0->unk4 = 0.0f;
    sp1C->unk8 = image_getFrameCount(actorMarker_getImage(*arg0));
    sp1C->unk0 = 1.0f;
}

void suegg_updateAnimation(Actor *arg0) {
    Struct_suegg_64 *mem = actor_getAdditionalMem(arg0, 0);
    f32 x = time_getDelta() * mem->unk0;

    x += mem->unk4;
    mem->unk4 = ml_remainder_f(x, mem->unk8);
    ((BF_suegg_propA *)arg0->marker->unk0)->unkA_3 = (s32)mem->unk4 % mem->unk8;
}

void suegg_setAnimationSpeed(Actor *arg0, f32 arg1) {
    *(f32 *)actor_getAdditionalMem(arg0, 0) = arg1;
}

void suegg_free(Actor *arg0) {
    Struct_suegg_light *mem = actor_getAdditionalMem(arg0, 0);

    if (mem->light != 0) {
        if (mem->unk38_21) {
            light_free(mem->light);
        } else {
            light_setPosition(mem->light, arg0->position);
            mem->light = _chlightfader_updateLight(mem->light, 1.0f, 2);
        }
        mem->light = 0;
    }
    suegg_entrypoint_15(arg0);
}

void suegg_destroy(s32 arg0)
{
    suegg_removeActor(arg0,1);
}

void suegg_removeActor(Actor *arg0, s32 arg1) {
    Struct_suegg_4 *mem = actor_getAdditionalMem(arg0, 0);

    if (!arg0->unk64_17) {
        if (!mem->unk38_22) {
            mem->unk38_23 = FALSE;
            sfxsource_playPooled(0, arg0->unk70_0, arg0->position, D_80800E54_suegg);
            if (arg1 != 0) {
                _fxegg_spawnConfigured(_egg_getTypeFromPropId(arg0->unk6C_9), arg0->position, arg0->scale);
            }
        }
        actor_mark_delete(arg0);
    }
}

void suegg_init(void **arg0) {
    void *temp_v0;

    if (suegg_destroyForPlayer(arg0, (*(s16 *)((s8 *)(actor_getAdditionalMem(arg0, 0)) + 0x3A))) == 0) {
        temp_v0 = *arg0;
        ((BF_b2A_2 *)(temp_v0))->b = 1;
    }
}

s32 suegg_getOwnerInfo(ActorMarker *marker, f32 *arg1, s32 *arg2) {
    Actor *actor = actorList_getFromMarker(marker);
    u8 *mem = actor_getAdditionalMem(actor, 0);
    ml_getdiff_vec3f(arg1, (f32 *)((u8 *)actor + 4), (f32 *)((u8 *)actor + 0x18));
    *arg2 = _gcegg_getTypeFromPropId(*(u32 *)((u8 *)marker + 0x24) >> 22);
    return *(s16 *)(mem + 0x3A);
}

s16 suegg_getOwnerIndex(void) {
    return *(s16 *)((u8 *) actor_getAdditionalMem(actorList_getFromMarker(), 0) + 0x3A);
}

s32 suegg_findTargetPlayer(Actor *arg0) {
    Struct_suegg_390 *mem = (Struct_suegg_390 *)actor_getAdditionalMem(arg0, 0);
    s32 best = -1;
    f32 bestDistance;
    s32 firstPerson;
    f32 sp9C[3];
    f32 sp90[3];
    f32 sp84[3];
    s32 i;
    f32 sp7C;
    f32 distance;
    f32 sp6C[3];
    f32 sp68;
    f32 sp64;

    if (map_hasSectionFlag(0x4000)) {
        suegg_getPreviousPosition(arg0, sp9C);
        ml_vec3f_copy(sp90, arg0->position);
        bestDistance = 0.0f;
        firstPerson = map_hasSectionFlag(8);
        for (i = 0; i < character_getMaxCharacters(); i++) {
            if (func_800F6438(i) && i != mem->unk3A) {
                character_getCoords(i, sp6C);
                distance = ml_vec3f_distance_sq(sp6C, sp9C);
                if (best < 0 || distance < bestDistance) {
                    if (firstPerson) {
                        _bsfirstp_entrypoint_7(character_getPlayerState(i), &sp68, &sp64);
                    } else {
                        character_getCylinderSize(i, &sp68, &sp7C, &sp64);
                    }
                    if (ml_clipSegmentToCylinder(sp9C, sp90, sp6C, sp68, sp64, sp84, sp84)) {
                        best = i;
                        bestDistance = distance;
                    }
                }
            }
        }
    }
    return best;
}

void suegg_updateCollisionWithHits(s32 arg0)
{
    suegg_updateCollision(arg0,1);
}

int suegg_updateCollision(Actor *arg0, s32 arg1) {
    Struct_suegg_9 *mem = actor_getAdditionalMem(arg0, 0);
    ActorMarker *sp48;
    ActorMarker *sp44 = arg0->marker;
    f32 sp38[3];
    s32 sp34 = suegg_findTargetPlayer(arg0);
    Actor *temp_v0;
    f32 sp2C;
    f32 sp20[3];

    collision_setSource(3, arg0);
    sp44->unk1E[1] = 0;
    suegg_getPreviousPosition(arg0, sp38);
    actor_enableCollision(arg0);
    sp48 = actor_findNearestAlongPath(sp44, sp38, arg0->position, 38.0f);
    if (sp48 != NULL && sp34 >= 0) {
        temp_v0 = actorList_getFromMarker(sp48);
        sp2C = ml_vec3f_distance_sq(sp38, temp_v0->position);
        character_getCoords(sp34, sp20);
        if (ml_vec3f_distance_sq(sp38, sp20) < sp2C) {
            sp48 = NULL;
        } else {
            sp34 = -1;
        }
    }
    if (sp48 != NULL) {
        if (arg1 != 0) {
            _glhittableDll_dispatchHit(sp44, sp48);
        } else {
            mem->unk39_7 = 1;
        }
    }
    if (sp34 >= 0) {
        character_checkInterruptWithMarker(sp34, 0x47, sp44);
        mem->unk39_7 = 1;
    }
    collision_clearSource();
    actor_disableCollision(arg0);
    return mem->unk39_7;
}

void suegg_entrypoint_10(s32 arg0, s32 arg1, s32 arg2) {
    void *temp_v0;

    if ((_glhittableDll_getHitType(arg2) != 0) && (_glhittableDll_getDamage(arg2) != 0)) {
        temp_v0 = actor_getAdditionalMem(actorList_getFromMarker(arg0), 0);
        ((BF_b39_7 *)(temp_v0))->b = 1;
    }
}

Actor *suegg_spawn(s32 arg0, s32 arg1, s32 arg2) {
    Actor *actor = actor_spawnWithYaw_f32(arg0, arg1, 0);
    Struct_suegg_11 *mem = actor_getAdditionalMem(actor, 0);
    s32 *home;

    suegg_initAnimation(actor);
    mem->unk3A = arg2;
    mem->unk28 = 0.0f;
    mem->unk30 = 0.0f;
    home = mem->unk14;
    mem->unk34 = 0;
    mem->unk38 = 1;
    if (cheat_isActive(0xC) && !flag_getValue(FLAG3_A31_UNK)) {
        _sumissilehome_init(actor, home);
        _sumissilehome_setExcludedPlayer(actor, home, mem->unk3A);
        _sumissilehome_setTargetProp(actor, home, -1);
        _sumissilehome_setTurnSpeed(actor, home, 6000.0f);
        mem->unk38 = 2;
    if (actor) {
    }
    }
    _sueggmove_reset(actor);
    actor_disableCollision(actor);
    if (character_isInFirstPersonState(arg2)) {
        actor->unk74_20 = FALSE;
    } else if (character_isInFirstPersonView(arg2)) {
        actor->unk74_20 = FALSE;
    }
    return actor;
}

int suegg_isNearPlayerAbove(Actor *actor) {
    Struct_suegg_12 *mem = actor_getAdditionalMem(actor, 0);
    f32 sp28[3];
    f32 sp1C[3];

    if (game_isMultiplayer()) {
        return FALSE;
    }
    if (mem->unk30 < 0.6f) {
        return FALSE;
    }
    player_getCachedCoords(sp28);
    ml_getdiff_vec3f(sp1C, sp28, actor->position);
    return sp28[1] < actor->position[1] && actor->position[1] < sp28[1] + 100.0f && sp1C[0] * sp1C[0] + sp1C[2] * sp1C[2] < 4900.0f;
}

int suegg_isFuseExpired(Actor *arg0) {
    Struct_suegg_12 *mem = actor_getAdditionalMem(arg0, 0);

    return mem->unk30 > 2.8f && (_sueggmove_isCollisionActive(arg0) || mem->unk30 > 3.5f);
}

int suegg_isEggTimedOut(Actor *arg0) {
    Struct_suegg_11 *mem = actor_getAdditionalMem(arg0, 0);
    f32 time = camera_getZoomScale(gcbound_getViewport(mem->unk3A));

    if (time > 2.0f) {
        time = 2.0f;
    }
    return mem->unk30 > time * 2.0f || !flag_getValue(FLAG2_662_UNK);
}

void suegg_entrypoint_15(s32 arg0) 
{
}

void suegg_update(Actor *actor) {
    u8 *mem = actor_getAdditionalMem(actor, 0);
    if (mem[0x38] != 1) {
        if (mem[0x38] == 2) {
            mem[0x38] = 3;
            _sumissilehome_findTarget(actor, mem + 0x14, 0x458CA000, 0x44AF0000);
        }
        _sumissilehome_update(actor, mem + 0x14);
    }
    _sueggmove_update(actor);
    suegg_updateAnimation(actor);
    suegg_updateLight(actor);
    *(f32 *)(mem + 0x30) += time_getDelta();
}

s32 suegg_eventHandler(Actor *this, s32 arg1, s32 arg2) {
    Struct_suegg_17 *mem = actor_getAdditionalMem(this, 0);

    switch (arg1) {
        case 5:
            mem->unk39_7 = 1;
            actor_disableCollision(this);
            return 1;
        case 0x2C:
            mem->unk39_6 = 1;
            actor_disableCollision(this);
            actor_mark_delete(this);
            return 1;
        case 0x92:
            mem->unk39_5 = 1;
            break;
        case 0x98:
            mem->unk39_6 = 1;
            break;
        case 0x9F:
            suegg_destroyForPlayer(this, arg2);
            return 1;
        default:
            return 0;
    }
    return 1;
}

void suegg_getPreviousPosition(s32 arg0, s32 arg1) {
    ml_getdiff_vec3f((f32 *)arg1, (f32 *)(arg0 + 4), (f32 *)(arg0 + 0x18));
}

void suegg_getVelocity(u8 *arg0, f32 *arg1) {
    ml_vec3f_copy(arg1, (f32 *)(arg0 + 0x18));
}

void suegg_getPosition(u8 *arg0, f32 *arg1) {
    ml_vec3f_copy(arg1, (f32 *)(arg0 + 0x28));
}

void suegg_createLight(Actor *arg0, s32 *arg1) {
    Struct_suegg_entrypoint_21 *mem;
    mem = actor_getAdditionalMem(arg0, 0);
    if (mapModel_getLightingType() > 0) {
        mem->marker = light_createNew();
        light_setPosition(mem->marker, arg0->position);
        light_setColors(mem->marker, arg1);
        light_setNearFar(mem->marker, 0x42A00000, 0x43E10000);
        ml_vec3f_copy((f32 *)((u8 *)mem + 0x40), arg0->position);
    }
}

void suegg_updateLight(Actor *arg0) {
    void *mem = actor_getAdditionalMem(arg0, 0);
    if (*(s32 *)((u8 *)mem + 0x3C) != 0) {
        if (coords_isSphereVisible((f32 *)((u8 *)arg0 + 4), 450.0f) != 0 || coords_isSphereVisible((f32 *)((u8 *)mem + 0x40), 450.0f) != 0) {
            light_setPosition(*(s32 *)((u8 *)mem + 0x3C), (f32 *)((u8 *)arg0 + 4));
            ml_vec3f_copy((f32 *)((u8 *)mem + 0x40), (f32 *)((u8 *)arg0 + 4));
        }
    }
}

void suegg_playSound(s32 arg0) {
    sfxsource_playPooled(8, 0, arg0 + 4, D_80800E64_suegg);
}

s32 suegg_destroyForPlayer(Actor *arg0, s32 arg1) {
    if (!game_isMultiplayer() && character_isUninterruptible(arg1)) {
        ((BF_b39_6 *)actor_getAdditionalMem(arg0, 0))->b = 1;
        suegg_destroy(arg0);
        return 1;
    }
    return 0;
}
