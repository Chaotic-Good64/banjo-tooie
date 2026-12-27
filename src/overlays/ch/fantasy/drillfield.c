#include "common.h"
#include "gameflags.h"

typedef struct {
    f32 position[3];
    f32 yaw;
} Struct_chfantasydrillfield_Spot;
typedef struct {
    s32 propId;
    s32 spot;
} Struct_chfantasydrillfield_Entry;
typedef struct {
    u8 pad0[0x10];
    u32 unk10_21 : 11;
    u32 unk10_0 : 21;
} Struct_chfantasydrillfield_Prop;

extern Struct_chfantasydrillfield_Entry B_80800A10_chfantasydrillfield[];

s32 _subaddiefind_findActorsByPropId(s32, Actor **, s32);
void ml_vec3f_assign_value(f32 *, f32, f32, f32);
void actor_updateMarkerTransform(Actor *);
s32 _gccubesearch_findPropsByActorId(s32, void **, s32);
s32 rand_iBounded(s32, s32);
void flag_setValue(s32, s32);
s32 rand_i(void);
void rand_setSeed(s32);
s32 _subaddieDll_isPlayerTargetingActor(Actor *, s32);
void func_80101FDC(Actor *, u32);
void ml_vec3f_copy(f32 *, f32 *);
s32 mapModel_checkFloorCollision(f32 *, f32 *, f32 *, s32);
void actorMarker_mark_delete(ActorMarker *);
ActorMarker *collectable_spawnUncollectedItem(s32, s32, f32 *, s32, s32);
Actor *actorList_getFromMarker(ActorMarker *);
Actor *func_80108528(s32, f32 *, s32, Actor **);
void _chskeletonexplode_spawnAtActorPosition(Actor *, f32 *);
s32 actor_disableCollision(Actor *);
void actor_disableMarkerCollision(Actor *);
void sfxsource_playPackedAtPosition(u32, f32 *, u32);
s32 particleEmitter_spawnFromCommands(f32 *, f32 *, f32, s32, s32 *);
s32 collectable_isCollected(s32, s32);
f32 actor_getModelRadius(Actor *);
f32 ml_vec3f_distance_sq(f32 *, f32 *);
s32 _subaddiefind_findActorsNearPosition(s32, Actor **, s32, f32 *, f32, f32 (*)(f32 *, f32 *));
void func_80103110(Actor*, u32);
s32 _subaddieDll_offsetBoundsIfNotTargeted(Actor*, s32);
void func_80108B04(Actor*, u32);

void chfantasydrillfield_setSpot(Actor *actor);
void chfantasydrillfield_assignSpots(Actor *actor);
s32 chfantasydrillfield_hasAllSpots(void);
s32 chfantasydrillfield_getSpot(s32 propId);

void chfantasydrillfield_update(Actor *actor);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void *func_80108ED0();
void chfantasydrillfield_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chfantasydrillfield_eventHandler(Actor *actor, s32 event, s32 arg2);

s32 D_808008B0_chfantasydrillfield[8] = { 0x40D, 0x40D, 553, 987, 503, 489, 0x4A6, 0 };

Struct_chfantasydrillfield_Spot D_808008D0_chfantasydrillfield[8] = {
    { { 4845.53f, 2540.0f, -5329.37f }, 0.0f },
    { { 3727.57f, 2540.0f, -5898.67f }, 45.0f },
    { { 3982.39f, 2540.0f, -6356.72f }, 335.0f },
    { { 4253.13f, 2540.0f, -5679.16f }, 345.0f },
    { { 4760.04f, 2540.0f, -5970.08f }, 0.0f },
    { { 5161.16f, 2540.0f, -5691.5f }, 25.0f },
    { { 4477.09f, 2540.0f, -6476.48f }, 60.0f },
    { { 5202.73f, 2540.0f, -6440.36f }, -20.0f },
};

s32 D_80800950_chfantasydrillfield[14] = {
    0x001D0929, 0x00140016, 0x1006002D, 0x02580320, 0x002B0100, 0x0200001B, 0xFC18FCE0, 0x00220100,
    0x00CC00C0, 0x00C00007, 0x0002000D, 0x00640031, 0xFFCEFFE7, 0x00000000,
};

s32 D_80800988_chfantasydrillfield[15] = {
    0x001D09DD, 0x002B0400, 0x05000016, 0x10000022, 0x01800200, 0x04800600, 0x00150000, 0x00260019,
    0x00000007, 0x002D0032, 0x00640020, 0xDEA771C0, 0x000D0064, 0x0031FFCE, 0xFFE70000,
};

ActorData D_808009C4_chfantasydrillfield = {
    /*0x0*/ 0x354,
    /*0x2*/ 0x40A,
    /*0x4*/ 0x82C,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chfantasydrillfield_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x7D0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x800,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfantasydrillfield_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2400,
    /*0x40*/ chfantasydrillfield_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chfantasydrillfield_setSpot(Actor *actor) {
    Actor *found[8];
    s32 i;
    s32 spot;

    for (i = _subaddiefind_findActorsByPropId(0x40A, found, 8) - 1, spot = 0; i >= 0; i--) {
        if (found[i]->unk6C_21 < actor->unk6C_21) {
            spot++;
        }
    }
    ml_vec3f_assign_value(actor->position, D_808008D0_chfantasydrillfield[spot].position[0], D_808008D0_chfantasydrillfield[spot].position[1], D_808008D0_chfantasydrillfield[spot].position[2]);
    actor->rotation[1] = D_808008D0_chfantasydrillfield[spot].yaw;
    actor_updateMarkerTransform(actor);
}

void chfantasydrillfield_assignSpots(Actor *actor) {
    void *props[8];
    s32 count;
    s32 i;
    s32 j;
    s32 oldSeed;
    s32 seed;
    s32 temp;
    s32 k;

    if (&actor) {}
    count = _gccubesearch_findPropsByActorId(0x40A, props, 8);
    for (i = 0; i < count; i++) {
        B_80800A10_chfantasydrillfield[i].propId = ((Struct_chfantasydrillfield_Prop *)props[i])->unk10_21;
        B_80800A10_chfantasydrillfield[i].spot = -1;
    }
    for (i = 0; i < count; i++) {
        for (j = 0; j < count; j++) {
            if (B_80800A10_chfantasydrillfield[i].propId < B_80800A10_chfantasydrillfield[j].propId) {
                temp = B_80800A10_chfantasydrillfield[j].propId;
                B_80800A10_chfantasydrillfield[j].propId = B_80800A10_chfantasydrillfield[i].propId;
                B_80800A10_chfantasydrillfield[i].propId = temp;
            }
        }
    }
    i = 0;
    if (flag_getValue(FLAG_1DC_RANDOMISER_DIRT_PILES_SET)) {
        s32 bits = 4;

        seed = 0;
        for (k = 0; k < bits; k++) {
            seed <<= 1;
            seed = flag_getValue(0x1DD + k) | seed;
        }
    } else {
        s32 value;
        s32 bits = 4;

        seed = rand_iBounded(0, 16);
        for (k = 0; k < bits; k++) {
            value = (seed >> (bits - 1 - k)) & 1;
            flag_setValue(0x1DD + k, value);
        }
        flag_setValueTrue(FLAG_1DC_RANDOMISER_DIRT_PILES_SET);
    }
    oldSeed = rand_i();
    rand_setSeed(seed);
    while (!chfantasydrillfield_hasAllSpots()) {
        s32 index = rand_iBounded(0, 8);

        if (B_80800A10_chfantasydrillfield[index].spot == -1) {
            B_80800A10_chfantasydrillfield[index].spot = i++;
        }
    }
    rand_setSeed(oldSeed);
}

s32 chfantasydrillfield_hasAllSpots(void) {
    s32 i;
    s32 allSet = TRUE;

    for (i = 0; i < 8; i++) {
        allSet &= B_80800A10_chfantasydrillfield[i].spot != -1;
    }
    return allSet;
}

s32 chfantasydrillfield_getSpot(s32 propId) {
    s32 i;
    s32 spot = 0;
    s32 allUsed;

    for (i = 0; i < 8; i++) {
        if (propId == B_80800A10_chfantasydrillfield[i].propId) {
            spot = B_80800A10_chfantasydrillfield[i].spot;
            B_80800A10_chfantasydrillfield[i].propId = 0;
            break;
        }
    }
    allUsed = TRUE;
    for (i = 0; i < 9; i++) {
        allUsed &= B_80800A10_chfantasydrillfield[i].propId == 0;
    }
    if (allUsed) {
        flag_setValueFalse(FLAG3_A0F_CCL_DIRT_PILE_PATTERN_APPLIED);
    }
    return spot;
}

void chfantasydrillfield_init(Actor *actor) {
    chfantasydrillfield_setSpot(actor);
    if (flag_getValue(FLAG3_A0F_CCL_DIRT_PILE_PATTERN_APPLIED) == 0) {
        flag_setValueTrue(FLAG3_A0F_CCL_DIRT_PILE_PATTERN_APPLIED);
        chfantasydrillfield_assignSpots(actor);
    }
    actor->actorData[7] = chfantasydrillfield_getSpot(actor->unk6C_21);
}

void chfantasydrillfield_update(Actor *actor) {
    switch (actor->unk70_10) {
        case 1:
            func_80103110(actor, 0);
            break;
        case 2:
            if (_subaddieDll_offsetBoundsIfNotTargeted(actor, 0xB)) {
                func_80108B04(actor, 1);
            }
            break;
    }
}

s32 chfantasydrillfield_eventHandler(Actor *actor, s32 event, s32 arg2) {
    f32 top[3];
    f32 bottom[3];
    f32 normal[3];
    Actor *spawned;
    Actor *found[1];

    switch (event) {
        case 0x40:
            if (_subaddieDll_isPlayerTargetingActor(actor, arg2)) {
                func_80103110(actor, 1);
                func_80101FDC(actor, 2);
            }
            return 1;
        case 0x3D:
            ml_vec3f_copy(bottom, actor->position);
            ml_vec3f_copy(top, actor->position);
            top[1] += 200.0f;
            bottom[1] -= 200.0f;
            mapModel_checkFloorCollision(top, bottom, normal, 0);
            switch (D_808008B0_chfantasydrillfield[actor->actorData[7]]) {
                case 0:
                    actorMarker_mark_delete(actor->marker);
                    break;
                case 0x1F7:
                    actorList_getFromMarker(collectable_spawnUncollectedItem(0x16, 2, bottom, 3, 0));
                    break;
                default:
                    spawned = func_80108528(D_808008B0_chfantasydrillfield[actor->actorData[7]], bottom, 0, &actor);
                    if (spawned->unk6C_9 == 0x3DB) {
                        spawned->rotation[1] = 20.0f;
                    } else if (spawned->unk6C_9 == 0x40D) {
                        spawned->unk74_7 = actor->actorData[7];
                    }
                    break;
            }
            if (arg2) {
                flag_setValueTrue(0x335 + actor->actorData[7]);
                _chskeletonexplode_spawnAtActorPosition(actor, actor->position);
                actor_disableCollision(actor);
                actor_disableMarkerCollision(actor);
                actorMarker_mark_delete(actor->marker);
            }
            return 1;
        case 0xF:
            sfxsource_playPackedAtPosition(0x59919413, actor->position, 0x04B000FA);
            particleEmitter_spawnFromCommands(actor->position, actor->position, 1.0f, 6, D_80800950_chfantasydrillfield);
            particleEmitter_spawnFromCommands(actor->position, actor->position, 1.0f, 3, D_80800988_chfantasydrillfield);
            return 1;
        case 0x95:
            if (flag_getValue(0x335 + actor->actorData[7])) {
                actor->unk64_16 = FALSE;
                actor_disableCollision(actor);
                actor_disableMarkerCollision(actor);
                switch (D_808008B0_chfantasydrillfield[actor->actorData[7]]) {
                    case 0:
                        actorMarker_mark_delete(actor->marker);
                        break;
                    case 0x1F7:
                        if (collectable_isCollected(0x16, 2)) {
                            actorMarker_mark_delete(actor->marker);
                        } else {
                            func_80108B04(actor, 0);
                        }
                        break;
                    default:
                        if (!_subaddiefind_findActorsNearPosition(D_808008B0_chfantasydrillfield[actor->actorData[7]], found, 1, actor->position, actor_getModelRadius(actor), ml_vec3f_distance_sq)) {
                            func_80108B04(actor, 0);
                        }
                        break;
                }
            }
            flag_setValueFalse(FLAG3_A0F_CCL_DIRT_PILE_PATTERN_APPLIED);
            return 1;
        default:
            return 0;
    }
}

ActorData* chfantasydrillfield_getActorData()
{
    return &D_808009C4_chfantasydrillfield;
}
