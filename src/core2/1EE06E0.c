#define MERGE_OWN__subaddiefade_entrypoint_5
#include "core2/1EE06E0.h"

extern f32 D_80136F10;

extern FreeList* D_80136F00;

// One 0x18-byte entry in the D_80136F00 free list (actor's slot index is Actor.unk94_20).
typedef struct {
    f32 unk0;
    s16 unk4[3];
    s16 unkA; // state
    u32 unkC_20 : 12;
    u32 unkC_8 : 12;
    u32 padC_0 : 8;
    u8 pad10[2];
    s16 unk12;
    s16 unk14;
    u8 pad16[2];
} Struct_80136F00;
typedef struct { s16 unk0; s16 unk2; } Struct_80107388;
Struct_80136F00 *actor_getStorageRecord(Actor *);
s32 actor_getStorageData(Actor *);
void func_80102424(Actor *, s32);
void _subaddiefade_startFadeOutAndHold();
s32 _subaddiefade_getAlpha(Actor *);
s32 actor_isStorageTimerDone(s32, f32 *);
void ml_vec3f_to_vec3s(s16 dst[3], f32 src[3]);
s32 player_isCachedWithinRange(f32 *, s32);
f32 actor_getStorageHideDuration(void);
void actor_hideForStorage(Actor *, Struct_80136F00 *);
void actor_restoreStoragePosition(Actor *, Struct_80136F00 *);
void actor_restoreStorageState(Actor *, Struct_80136F00 *);
void actor_startStorageFadeOut(Actor *, Struct_80136F00 *);
s32 actor_updateStoredEffects(Actor *, Struct_80136F00 *);
s32 actor_updateStoredFade(Actor *, Struct_80136F00 *);
int actor_spawnStorageParticles(Actor *, s16 *);
void actor_clearShadow(Actor *);
void actor_updateMarkerTransform(Actor *);

void actor_initStorage(void) {
	D_80136F00 = freelist_new(0x18, 0xC);
}

void actor_freeStorage(void) {
    if (D_80136F00 != NULL) {
        freelist_free(D_80136F00);
        D_80136F00 = NULL;
    }
}

void actor_defragStorage()
{
    if(D_80136F00)
    {
       D_80136F00 = freelist_defrag(D_80136F00);
    }
}
s32 actor_addStorageRecord(Actor *);

s32 actor_initStorageRecord(Actor *this) {
    s32 ret = 0;

    if ((*(s32 *)((u8 *)actor_getActorData(this) + 0x44) != 0) && ((*(u32 *)((u8 *)this + 0x6C) >> 21) != 0)) {
        ret = actor_addStorageRecord(this);
    }
    return ret;
}

void actor_freeStorageRecord(Actor *actor) {
    if (actor->unk94_20 != 0) {
        freelist_erase(D_80136F00, actor->unk94_20);
        actor->unk94_20 = 0;
    }
}

Struct_80136F00 *actor_getStorageRecord(Actor *actor) {
    if (actor->unk94_20 == 0) {
        return NULL;
    }
    return freelist_at(D_80136F00, actor->unk94_20);
}

void actor_updateStorageState(Actor *actor) {
    Struct_80136F00 *entry;
    f32 pos[3];

    entry = actor_getStorageRecord(actor);
    switch (entry->unkA) {
        case 1:
            if (actor_updateStoredFade(actor, entry)) {
                actor_setStorageState(actor, 4);
            }
            break;
        case 2:
            if (_subaddiefade_getAlpha(actor) == 0) {
                actor_setStorageState(actor, 3);
            }
            break;
        case 3:
            if (actor_isStorageTimerDone(actor, entry)) {
                ml_vec3s_to_vec3f(pos, entry->unk4);
                if (!player_isCachedWithinRange(pos, 200)) {
                    actor_setStorageState(actor, 4);
                }
            }
            break;
        case 4:
            if (actor_updateStoredEffects(actor, entry)) {
                actor_setStorageState(actor, 0);
            }
            break;
    }
}

extern s32 D_801244F0;
void func_80103110(Actor *, u32);
void _subaddieaudioquick_playSound(Actor *, f32[3], s32 *);
void actor_setStoredState(Actor *actor, s32 i);
s32 actor_hasStoredStateFlag(Actor *arg0, s32 arg1, s32 arg2);

s32 actor_setStorageState(Actor *actor, s32 arg1) {
    Struct_80136F00 *entry;

    entry = actor_getStorageRecord(actor);
    if (entry == NULL) {
        return 0;
    }
    if (arg1 == entry->unkA) {
        return 1;
    }
    switch (arg1) {
        case 0:
            func_80103110(actor, 1);
            break;
        case 1:
            _subaddieaudioquick_playSound(actor, actor->position, &D_801244F0);
            if (!actor_hasStoredStateFlag(actor, 1, 1)) {
                func_80103110(actor, 0);
            }
            actor_startStorageFadeOut(actor, entry);
            break;
        case 2:
            if (!actor_hasStoredStateFlag(actor, 2, 1)) {
                func_80103110(actor, 0);
            }
            actor_startStorageFadeOut(actor, entry);
            break;
        case 3:
            if (!actor_hasStoredStateFlag(actor, 3, 1)) {
                func_80103110(actor, 0);
            }
            actor_hideForStorage(actor, entry);
            break;
        case 4:
            if (!actor_hasStoredStateFlag(actor, 4, 1)) {
                func_80103110(actor, 0);
            }
            actor_restoreStoragePosition(actor, entry);
            actor_restoreStorageState(actor, entry);
            break;
    }
    actor_setStoredState(actor, arg1);
    entry->unkA = arg1;
    return 1;
}

void actor_saveStorageState(Actor *actor) {
    Struct_80136F00 *entry = actor_getStorageRecord(actor);

    if (entry != NULL) {
        ml_vec3f_to_vec3s(entry->unk4, actor->position);
        entry->unkC_8 = actor->unk70_4;
        entry->unkC_20 = actor->unk70_25;
        entry->unk12 = actor->rotation[1];
        entry->unkA = 0;
        entry->unk0 = 0.0f;
    }
}

s32 actor_hasStorageState(Actor *actor) {
    Struct_80136F00 *e = actor_getStorageRecord(actor);

    if (e == NULL) {
        return FALSE;
    }
    return e->unkA != 0;
}

s32 actor_isStorageStateFour(Actor *actor) {
    Struct_80136F00 *e = actor_getStorageRecord(actor);

    if (e == NULL) {
        return FALSE;
    }
    return e->unkA == 4;
}

s32 actor_addStorageRecord(Actor *arg0) {
    s32 index = 0;
    void *entry = freelist_next(&D_80136F00, &index);

    bzero(entry, 0x18);
    arg0->unk94_20 = index;
    actor_saveStorageState(arg0);
    return (s32)entry;
}

s32 actor_getStorageData(Actor *actor) {
    return ((s32 *)actor_getActorData(actor))[0x44 / 4];
}

void actor_setStoredState(Actor *actor, s32 i) {
    func_80102424(actor, ((Struct_80107388 *)actor_getStorageData(actor))[i].unk0);
    event_sendToActor(actor, 0x8F, i);
}

s32 actor_hasStoredStateFlag(Actor *arg0, s32 arg1, s32 arg2) {
    return (*(s16 *)((u8 *)actor_getStorageData(arg0) + arg1 * 4 + 2) & arg2) ? 1 : 0;
}

void actor_hideForStorage(Actor *actor, Struct_80136F00 *entry) {
    s32 i;

    if (!actor_hasStoredStateFlag(actor, 3, 4)) {
        actor->unk64_16 = actor->unk74_20 = FALSE;
        actor->unk7C_12 = FALSE;
    }
    actor->unk74_24 = FALSE;
    actor->unk64_24 = FALSE;
    actor->unk79_0 = 0;
    actor->unk64_31 = FALSE;
    actor->unk64_30 = FALSE;
    actor->unk70_16 = FALSE;
    actor_disableCollision(actor);
    actor_disableMarkerCollision(actor);
    actor_clearShadow(actor);
    actor_restoreStoragePosition(actor, entry);
    for (i = 0; i < 3; i++) {
        actor->unk5C[i] = 0x63;
    }
    entry->unk0 = actor_getStorageHideDuration();
}

void actor_restoreStoragePosition(Actor *actor, Struct_80136F00 *entry) {
    ml_vec3s_to_vec3f(actor->position, entry->unk4);
    actor->unk70_4 = entry->unkC_8;
    actor->unk70_25 = entry->unkC_20;
    actor->rotation[1] = entry->unk12;
    actor_updateMarkerTransform(actor);
}

extern s32 D_801244FC;

void _subaddiefade_startFadeIn(Actor *);
s32 actorData_hasFlags(ActorData *, s32);
void _subaddieaudioquick_playSound(Actor *, f32[3], s32 *);

void actor_restoreStorageState(Actor *actor, Struct_80136F00 *entry) {
    ActorData *data;

    data = actor_getActorData(actor);
    actor_restoreStoragePosition(actor, entry);
    if (!actor_hasStoredStateFlag(actor, 3, 4)) {
        _subaddiefade_startFadeIn(actor);
        actor->unk64_16 = TRUE;
        if (data->unk1C != 0.0f) {
            actor->unk74_20 = TRUE;
        } else {
            actor->unk74_20 = FALSE;
        }
        entry->unk0 = 0;
    } else {
        entry->unk0 = 1.8f;
    }
    actor->unk64_31 = actorData_hasFlags(data, 0x80000004);
    actor->unk64_30 = actorData_hasFlags(data, 0x80000008);
    actor->unk14 |= 0x80000;
    actor->unk70_16 = actorData_hasFlags(data, 0x80001000);
    entry->unk14 = 0;
    if (!actor_hasStoredStateFlag(actor, 4, 2)) {
        _subaddieaudioquick_playSound(actor, actor->position, &D_801244FC);
    }
}

void actor_startStorageFadeOut(Actor *actor, Struct_80136F00 *entry) {
    _subaddiefade_startFadeOutAndHold();
    actor_disableCollision(actor);
    actor_disableMarkerCollision(actor);
}

s32 actor_updateStoredEffects(Actor *actor, Struct_80136F00 *entry) {
    if (!actor_hasStoredStateFlag(actor, entry->unkA, 2)) {
        actor_spawnStorageParticles(actor, &entry->unk14);
    }
    if (_subaddiefade_getAlpha(actor) == 0xFF && timer_reachedZero_dupe(&entry->unk0)) {
        actor->unk64_24 = actor_hasDataFlags(actor, 0x80000001);
        if (!actor_hasDataFlags(actor, 0x80000002)) {
            actor_enableCollision(actor);
        }
        if (actor_hasDataFlags(actor, 0x800)) {
            actor_enableMarkerCollision(actor);
        }
        return 1;
    }
    return 0;
}

s32 actor_updateStoredFade(Actor *arg0, Struct_80136F00 *entry)
{
  if (actor_hasStoredStateFlag(arg0, entry->unkA, 2) == 0)
  {
    actor_spawnStorageParticles(arg0, &entry->unk14);
  }
  if (_subaddiefade_getAlpha(arg0) == 0)
  {
    return 1;
  }
  return 0;
}

s32 actor_isStorageTimerDone(s32 arg0, f32 *arg1) {
    if (timer_reachedZero_dupe(arg1) != 0) {
        return 1;
    }
    return 0;
}

extern s32 D_80124508;
extern s32 D_80124538;
void actor_getBoundingSphere(Actor *, f32 *);
s32 _subaddievolume_getRandomPositions(Actor *, f32 (*)[3], s32, s32, s32 *);

int actor_spawnStorageParticles(Actor *actor, s16 *arg1) {
    f32 points[20][3];
    f32 center[3];
    s32 count;
    s32 i;
    s32 emitter;
    s32 sp74;
    f32 diff[3];
    f32 sp5C[3];

    sp74 = *arg1;
    count = _subaddievolume_getRandomPositions(actor, points, 3, 20, &sp74);
    *arg1 = sp74;
    if (count > 0) {
        actor_getBoundingSphere(actor, center);
        emitter = graphics_getWeatherEmitter(0x11);
        func_800BABB8(emitter, NULL, NULL, 1.0f, &D_80124508);
    }
    for (i = 0; i < count; i++) {
        ml_getdiff_vec3f(diff, points[i], center);
        ml_vec3f_set_length(diff, 40.0f);
        ml_vec3f_add(points[i], diff);
        ml_getdiff_vec3f(diff, center, points[i]);
        ml_vec3f_apply_scale(diff, -1.0f);
        ml_vec3f_sum(sp5C, points[i], diff);
        func_800BABB8(emitter, points[i], sp5C, 1.0f, &D_80124538);
    }
    return count >= 0;
}

extern u8 D_8012762C;

f32 actor_getStorageHideDuration(void) {
    switch (D_8012762C) {
    case 19:
        return 40.0f;
    case 16:
        return 30.0f;
    case 15:
        return 28.0f;
    case 18:
        return 26.0f;
    case 20:
        return 24.0f;
    case 21:
        return 22.0f;
    case 22:
        return 20.0f;
    case 23:
        return 18.0f;
    case 24:
        return 16.5f;
    case 25:
        return 14.0f;
    case 26:
        return 30.0f;
    default:
        return 30.0f;
    }
}

s32 actor_getStoragePosition(Actor *actor, f32 *pos) {
    Struct_80136F00 *e = actor_getStorageRecord(actor);

    if (e == NULL) {
        return FALSE;
    }
    ml_vec3s_to_vec3f(pos, e->unk4);
    return TRUE;
}

void actor_initStorageSpeed(void) {
    s32 padA[3];
    Prop *prop;
    s32 padB[1];

    if (_gccubesearch_findPropsByActorId(0x4F0, &prop, 4) > 0) {
        D_80136F10 = _gspropmarker_getScale((s32 *)prop);
    } else {
        D_80136F10 = 1.0f;
    }
}

f32 actor_getStorageSpeed(void) {
    return D_80136F10;
}
