#include "su/baddiestore.h"

/* An actor as it is stored when its map unloads. Optional data follows it: 0x48 bytes (unk7C_0), 0x18 bytes (unk94_20), three sizes and that many bytes (unk82). */
typedef struct {
    Actor actor;
    u32 smoothTransition : 1;
    u32 unk9C_30 : 1;
    u32 unk9C_29 : 1;
    u32 unk9C_19 : 10;
    u32 playbackType : 3;
    u32 animIndex : 14;
    u32 unk9C_1 : 1;
    u32 pad9C_0 : 1;
    f32 animDuration;
    u16 animTimer;
    u16 unkA6;
    u16 animStart;
    u16 animEnd;
    u16 unkAC_31 : 1;
    u16 unkAC_16 : 15;
    u16 hasAnimCtrl : 1;
    u16 unkAC_9 : 6;
    u16 unkAC_8 : 1;
    u32 unkAC_7 : 1;
    u32 padAC_0 : 7;
} Struct_subaddiestore_Actor;

typedef struct {
    s16 actorCount;
    s16 idCount;
    Struct_subaddiestore_Actor actors[1];
} Struct_subaddiestore_Store;

typedef struct {
    u8 pad0[0x48];
} Struct_subaddiestore_48;

typedef struct {
    u8 pad0[0x18];
} Struct_subaddiestore_18;

void anctrl_getSubrange(AnimCtrl *, f32 *, f32 *);
s32 anctrl_getSmoothTransition(AnimCtrl *);
f32 anctrl_getDuration(AnimCtrl *);
f32 anctrl_getPreviousTimer(AnimCtrl *);
void anctrl_setPreviousTimer(AnimCtrl *, f32);
AnimCtrl *actor_newOwnAnimCtrl(Actor *);
void *actor_newPathState(Struct_subaddiestore_Actor *);
void *actor_getStorageRecord(Actor *);
Actor *actorList_getLast(s32 *);
Actor *actorList_getNext(s32 *);
s32 func_80800260_subaddiestore();
s32 subaddiestore_isActorMissing(Struct_subaddiestore_Actor *);
s32 subaddiestore_getStorageSize(s32 *, s32 *);
Struct_subaddiestore_Actor *subaddiestore_saveActor(Actor *, Struct_subaddiestore_Actor *);
u32 *subaddiestore_saveActorId(Actor *, u32 *);
void subaddiestore_restoreActor(Struct_subaddiestore_Actor *, Actor *);
s32 subaddiestore_hasActorHandles(Actor *);
Struct_subaddiestore_Actor *subaddiestore_getNextActor(Struct_subaddiestore_Actor *);
s32 subaddiestore_findActor(Struct_subaddiestore_Store *, Actor *, Struct_subaddiestore_Actor **);

void *subaddiestore_saveActors(u8 *arg0, u8 *arg1) {
    s32 size;
    s32 offset;
    Actor *actor;
    Struct_subaddiestore_Store *store;
    Struct_subaddiestore_Actor *entry;
    u32 *id;
    s32 actorCount;
    s32 idCount;
    s32 index;

    size = subaddiestore_getStorageSize(&actorCount, &idCount);
    offset = arg1 - arg0;
    arg0 = heap_realloc(arg0, offset + size);
    store = (Struct_subaddiestore_Store *)(arg0 + offset);
    store->actorCount = actorCount;
    store->idCount = idCount;
    entry = store->actors;
    for (actor = actorList_getLast(&index); actor != NULL; actor = actorList_getNext(&index)) {
        entry = subaddiestore_saveActor(actor, entry);
    }
    id = (u32 *)entry;
    for (actor = actorList_getLast(&index); actor != NULL; actor = actorList_getNext(&index)) {
        id = subaddiestore_saveActorId(actor, id);
    }
    return arg0;
}

void subaddiestore_restoreActors(s32 arg0, Struct_subaddiestore_Store *arg1) {
    Actor *actor;
    Struct_subaddiestore_Actor *entry;
    s32 pad;
    s32 index;
    s32 i;
    Struct_subaddiestore_Store *store = arg1;

    for (actor = actorList_getLast(&index); actor != NULL; actor = actorList_getNext(&index)) {
        if (actor->unk6C_21) {
            switch (subaddiestore_findActor(arg1, actor, &entry)) {
                case 1:
                    if (!entry->actor.unk70_17 || _glcutDll_isTransitionActive()) {
                        subaddiestore_restoreActor(entry, actor);
                    }
                    break;
                case 0:
                    if (!actor->unk70_17 && !actor_hasDataFlags(actor, 0x80000)) {
                        actor_mark_delete(actor);
                    }
                    break;
            }
        }
    }
    entry = arg1->actors;
    for (i = 0; i < store->actorCount; i++) {
        if (subaddiestore_isActorMissing(entry)) {
            subaddiestore_restoreActor(entry, actor_spawnWithYaw_f32(entry->actor.unk6C_9, entry->actor.position, entry->actor.rotation[1]));
        }
        entry = subaddiestore_getNextActor(entry);
    }
}

s32 func_80800260_subaddiestore(actor)
    Actor *actor;
{
    s32 pad;
    s32 result;
    s32 map;

    if (actor->marker == NULL) {
        return 0;
    }
    if (!actor->unk74_17 || actor->unk64_17) {
        return 0;
    }
    if (actor->unk70_17) {
        result = func_800DB9B0() && (map = _glcutDll_getTargetMap(), map_getCurrent()) != map;
        return result ? 1 : 0;
    }
    if (actor_hasDataFlags(actor, 0x80)) {
        return 2;
    }
    if (actor) {}
    return 1;
}

s32 subaddiestore_isActorMissing(Struct_subaddiestore_Actor *arg0) {
    Actor *actor;
    s32 index;
    u32 id = arg0->actor.unk6C_21;

    if (id == 0) {
        return 1;
    }
    for (actor = actorList_getLast(&index); actor != NULL; actor = actorList_getNext(&index)) {
        if (id == actor->unk6C_21) {
            return 0;
        }
    }
    return 1;
}

s32 subaddiestore_getStorageSize(s32 *arg0, s32 *arg1) {
    Actor *actor;
    s32 i;
    s32 size;
    s32 found;
    s32 count1;
    s32 sp58;
    s32 count2;

    count1 = 0;
    count2 = 0;
    size = 4;
    for (actor = actorList_getLast(&sp58); actor != NULL; actor = actorList_getNext(&sp58)) {
        found = 0;
        switch (func_80800260_subaddiestore(actor)) {
            case 0:
                break;
            case 1:
                size += 0xB0;
                if (actor->unk7C_0) {
                    size += 0x48;
                }
                if (actor->unk94_20) {
                    size += 0x18;
                }
                for (i = 0; i < 3; i++) {
                    if (actor->unk82[i]) {
                        found = 1;
                        size += heap_getHandleSize(actor->unk82[i]);
                    }
                }
                if (found) {
                    size += 0xC;
                }
                count1++;
                break;
            case 2:
                size += 4;
                count2++;
                break;
        }
    }
    *arg0 = count1;
    *arg1 = count2;
    return size;
}

Struct_subaddiestore_Actor *subaddiestore_saveActor(Actor *arg0, Struct_subaddiestore_Actor *arg1) {
    AnimCtrl *animCtrl;
    u8 *data;
    f32 start;
    f32 end;
    s32 *sizes;
    s32 i;
    s32 size;

    if (func_80800260_subaddiestore(arg0, arg1) != 1) {
        return arg1;
    }
    rare_memcpy(arg1, arg0, sizeof(Actor));
    arg1->actor.unk60 = 0;
    arg1->actor.unk74_18 = FALSE;
    arg1->actor.unk64_26 = FALSE;
    arg1->actor.unk5F = 0;
    arg1->actor.unk40 = NULL;
    arg1->actor.unk3C = NULL;
    arg1->actor.unk90 = 0;
    arg1->actor.pad80 = 0;
    arg1->actor.unk8E = 0;
    arg1->actor.unk70_3 = FALSE;
    arg1->actor.unk74_31 = FALSE;
    arg1->unk9C_19 = arg0->marker->unk24_22;
    arg1->unkAC_16 = arg0->marker->unk12_1;
    arg1->unk9C_30 = (s32)arg0->marker->unk28_10;
    arg1->unk9C_29 = (s32)arg0->marker->unk28_9;
    arg1->unk9C_1 = actor_hasMarkerCollision(arg0);
    arg1->unkAC_9 = arg0->marker->unk28_1;
    arg1->unkAC_8 = arg0->marker->unk12_0;
    arg1->unkAC_7 = arg0->marker->unk18_0;
    if (arg0->unk8C) {
        animCtrl = actor_getAnimCtrl(arg0);
        arg1->animIndex = anctrl_getIndex(animCtrl);
        arg1->playbackType = anctrl_getPlaybackType(animCtrl);
        arg1->unkAC_31 = anctrl_isPlayingForward(animCtrl);
        arg1->smoothTransition = anctrl_getSmoothTransition(animCtrl);
        arg1->animDuration = anctrl_getDuration(animCtrl);
        anctrl_getSubrange(animCtrl, &start, &end);
        arg1->animStart = start * 32768.0f;
        arg1->animEnd = end * 32768.0f;
        arg1->animTimer = anctrl_getAnimTimer(animCtrl) * 32768.0f;
        arg1->unkA6 = anctrl_getPreviousTimer(animCtrl) * 32768.0f;
    }
    if (arg0->unk8C) {
        arg1->hasAnimCtrl = TRUE;
    } else {
        arg1->hasAnimCtrl = FALSE;
    }
    arg1->actor.unk8C = 0;
    arg1->actor.marker = NULL;
    data = (u8 *)(arg1 + 1);
    if (arg0->unk7C_0) {
        Struct_subaddiestore_48 *dst = (Struct_subaddiestore_48 *)data;

        rare_memcpy(dst, actor_getPathState(arg0), sizeof(Struct_subaddiestore_48));
        data = (u8 *)(dst + 1);
    }
    if (arg0->unk94_20) {
        Struct_subaddiestore_18 *dst = (Struct_subaddiestore_18 *)data;

        rare_memcpy(dst, actor_getStorageRecord(arg0), sizeof(Struct_subaddiestore_18));
        data = (u8 *)(dst + 1);
    }
    if (subaddiestore_hasActorHandles(arg0)) {
        sizes = (s32 *)data;
        data += 3 * sizeof(s32);
        for (i = 0; i < 3; i++) {
            if (arg0->unk82[i]) {
                size = sizes[i] = heap_getHandleSize(arg0->unk82[i]);
                rare_memcpy(data, heap_getHandlePointer(arg0->unk82[i]), size);
                data += size;
            } else {
                sizes[i] = 0;
            }
        }
    }
    return (Struct_subaddiestore_Actor *)data;
}

u32 *subaddiestore_saveActorId(Actor *arg0, u32 *arg1) {
    if (func_80800260_subaddiestore(arg0, arg1) != 2) {
        return arg1;
    }
    *arg1 = arg0->unk6C_21;
    return arg1 + 1;
}

void subaddiestore_restoreActor(Struct_subaddiestore_Actor *arg0, Actor *arg1) {
    u8 *data = (u8 *)(arg0 + 1);
    s32 *sizes;
    s32 i;
    AnimCtrl *animCtrl;
    s32 pad[5];
    f32 timer;
    f32 unkA6;
    f32 start;
    f32 end;
    s32 pad2;

    arg0->actor.marker = arg1->marker;
    arg0->actor.unk8C = arg1->unk8C;
    if (arg1->unk7C_0) {
        actor_removePathState(arg1);
    }
    if (arg1->unk94_20) {
        actor_freeStorageRecord(arg1);
    }
    if (arg0->actor.unk7C_0) {
        Struct_subaddiestore_48 *src = (Struct_subaddiestore_48 *)data;

        arg0->actor.unk7C_0 = 0;
        rare_memcpy(actor_newPathState(arg0), src, sizeof(Struct_subaddiestore_48));
        data = (u8 *)(src + 1);
    }
    if (arg0->actor.unk94_20) {
        Struct_subaddiestore_18 *src = (Struct_subaddiestore_18 *)data;

        arg0->actor.unk94_20 = 0;
        rare_memcpy((void *)actor_initStorageRecord(&arg0->actor), src, sizeof(Struct_subaddiestore_18));
        data = (u8 *)(src + 1);
    }
    if (subaddiestore_hasActorHandles(&arg0->actor)) {
        sizes = (s32 *)data;
        data += 3 * sizeof(s32);
        for (i = 0; i < 3; i++) {
            if (arg1->unk82[i]) {
                heap_freeHandle(arg1->unk82[i]);
                arg1->unk82[i] = 0;
            }
            if (sizes[i] > 0) {
                arg0->actor.unk82[i] = heap_allocHandle(0, sizes[i]);
                rare_memcpy(heap_getHandlePointer(arg0->actor.unk82[i]), data, sizes[i]);
                data = sizes[i] + data;
            }
        }
    }
    rare_memcpy(arg1, arg0, sizeof(Actor));
    if (arg1->unk8C || arg0->hasAnimCtrl) {
        animCtrl = actor_getAnimCtrl(arg1);
        if (arg0->hasAnimCtrl) {
            if (animCtrl == NULL) {
                animCtrl = actor_newOwnAnimCtrl(arg1);
            }
            if (arg0->playbackType) {
                anctrl_setPlaybackType(animCtrl, arg0->playbackType);
            }
            anctrl_setIndex(animCtrl, arg0->animIndex);
            anctrl_setDirection(animCtrl, arg0->unkAC_31);
            anctrl_setSmoothTransition(animCtrl, arg0->smoothTransition);
            anctrl_setDuration(animCtrl, arg0->animDuration);
            start = arg0->animStart * (1.0f / 32768.0f);
            end = arg0->animEnd * (1.0f / 32768.0f);
            timer = ml_clamp_f(arg0->animTimer * (1.0f / 32768.0f), start, end);
            unkA6 = ml_clamp_f(arg0->unkA6 * (1.0f / 32768.0f), start, end);
            anctrl_setAnimTimer(animCtrl, timer);
            anctrl_setSubrange(animCtrl, start, end);
            anctrl_start(animCtrl);
            anctrl_setPreviousTimer(animCtrl, unkA6);
            anctrl_setAnimTimer(animCtrl, timer);
        } else {
            actor_freeAnimCtrl(arg1);
        }
    }
    arg1->marker->unk12_1 = arg0->unkAC_16;
    actor_setMarkerCollision(arg1, arg0->unk9C_1);
    arg1->marker->unk28_10 = arg0->unk9C_30;
    arg1->marker->unk28_9 = arg0->unk9C_29;
    arg1->unk7C_15 = FALSE;
    arg1->unk7C_12 = FALSE;
    arg1->marker->unk28_1 = arg0->unkAC_9;
    arg1->marker->unk12_0 = arg0->unkAC_8;
    arg1->marker->unk18_0 = arg0->unkAC_7;
    actor_updateMarkerTransform(arg1);
}

s32 subaddiestore_hasActorHandles(Actor *arg0) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (arg0->unk82[i]) {
            return 1;
        }
    }
    return 0;
}

Struct_subaddiestore_Actor *subaddiestore_getNextActor(Struct_subaddiestore_Actor *arg0) {
    u8 *data = (u8 *)(arg0 + 1);
    s32 *sizes;
    s32 i;

    if (arg0->actor.unk7C_0) {
        data += sizeof(Struct_subaddiestore_48);
    }
    if (arg0->actor.unk94_20) {
        data += sizeof(Struct_subaddiestore_18);
    }
    if (subaddiestore_hasActorHandles(&arg0->actor)) {
        sizes = (s32 *)data;
        data += 3 * sizeof(s32);
        for (i = 0; i < 3; i++) {
            data = sizes[i] + data;
        }
    }
    return (Struct_subaddiestore_Actor *)data;
}

s32 subaddiestore_findActor(Struct_subaddiestore_Store *arg0, Actor *arg1, Struct_subaddiestore_Actor **arg2) {
    u32 id = arg1->unk6C_21;
    Struct_subaddiestore_Actor *p = arg0->actors;
    s32 i;
    u32 *q;

    for (i = 0; i < arg0->actorCount; i++) {
        if (id == p->actor.unk6C_21) {
            *arg2 = p;
            return 1;
        }
        p = subaddiestore_getNextActor(p);
    }
    q = (u32 *)p;
    for (i = 0; i < arg0->idCount; i++, q++) {
        if (id == *q) {
            *arg2 = NULL;
            return 2;
        }
    }
    return 0;
}
