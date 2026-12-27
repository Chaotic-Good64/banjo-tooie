#include "core2/1EDED00.h"
#include "vector.h"
extern s32 D_80136ED8;
extern FreeList* D_80136EC0;

// Per-actor data returned by actor_getPathState (fields used so far).
typedef struct {
    u8 pad0[0xC];
    f32 unkC;
    u8 pad10[4];
    f32 unk14;
    u8 unk18_7 : 1;
    u8 unk18_0 : 7;
} Struct_80105494;
s32 actor_disableCollision(Actor *);
void actor_freeGlidRecord(s16);
void _glidmake_freeRecord(s32);
void *spline_get(s32);
void spline_getFacing(void *, f32, f32 *, f32 *);
typedef struct {
    s32 owner;
    Vector *entries;
} Struct_801063C0;
typedef struct {
    s32 owner;
    s16 type;
    s16 id;
    u8 data[0xA0];
} Struct_801063C0_Entry;
typedef struct {
    void (*init)(void *, s32, s32, s32, s32);
    void (*update)(void *, s32, s32);
    void (*destroy)(void *);
    void (*defrag)(void *);
} Struct_80124440;
extern Struct_80124440 D_80124440[];
typedef struct {
    FreeList *list;
    Vector *cached;
} Struct_80136ED0;
extern Struct_80136ED0 D_80136ED0;
extern Vector *D_80136ED4;
Struct_801063C0 *actor_getGlidRecord(Actor *);
void actor_setGlidRecordOwner(s16, s32);

void actor_initPathList(void) {
	D_80136EC0 = freelist_new(0x48, 8);
}

void actor_freePathList(void) {
    freelist_free(D_80136EC0);
}

void actor_defragPathList()
{
    if(D_80136EC0)
    {
       D_80136EC0 = freelist_defrag(D_80136EC0);
    }
}

UNK80105494* actor_getPathState(Actor* arg0) {
    if (arg0->unk7C_0 == 0) {
        return NULL;
    }
    return freelist_at(D_80136EC0, arg0->unk7C_0);
}

s32 spline_getFacingFlags(Actor *);
s32 spline_updatePath(Actor *, s32, s32, s32);
s32 actor_updateMovement(Actor *, s32);
s32 actor_advanceAlongPath(Actor *arg0) {
    UNK80105494 *sp24;
    s32 sp20;
    sp24 = actor_getPathState(arg0);
    sp20 = spline_updatePath(arg0, spline_getFacingFlags(arg0), 0x19, 0x19);
    if (sp24->unk18_31 != 0) {
        actor_updateMovement(arg0, 0x6000);
    }
    if (sp24->unk24_5 && actor_isAtPathEnd(arg0) != 0) {
        actor_mark_delete(arg0);
    }
    return sp20;
}

#include "memory.h"
s32 asset_isInflateEnabled(void);
UNK80105494 *actor_newPathState(Actor *arg0) {
    s32 sp1C;
    UNK80105494 *sp18;
    sp1C = 0;
    sp18 = freelist_next(&D_80136EC0, &sp1C);
    arg0->unk7C_0 = sp1C;
    rare_memset(sp18, 0, 0x48);
    sp18->track = -1;
    sp18->unk28_5 = 7;
    sp18->unk18_31 = 0;
    sp18->unk14 = 100.0f;
    sp18->unk18_30 = asset_isInflateEnabled();
    sp18->unk24_5 = 0;
    return sp18;
}

void actor_removePathState(Actor *arg0) {
    if (arg0->unk7C_0 != 0) {
        freelist_erase(D_80136EC0, arg0->unk7C_0);
        arg0->unk7C_0 = 0;
        arg0->unk74_4 = 0;
    }
}

s32 actor_hasValidPathState(Actor *arg0, s32 arg1) {
    s32 *temp_v0;

    temp_v0 = actor_getPathState(arg0);
    if ((temp_v0 == NULL) || (((s32) (*temp_v0 << 0x15) >> 0x16) == -1)) {
        if (arg1 != 0) {
            actor_mark_delete(arg0);
        }
        return 0;
    }
    return 1;
}

s32 spline_getPosition(s32, f32, f32 *);

void actor_setPathProgressPosition(Actor *arg0, f32 arg1)
{
  UNK80105494 *temp_v0;
  f32 temp_f4;
  temp_v0 = actor_getPathState(arg0);
  ;
  *((f32 *) (((s8 *) temp_v0) + 0x10)) = *((f32 *) (((s8 *) temp_v0) + 0xC));
  *((f32 *) (((s8 *) temp_v0) + 0xC)) = arg1;
  spline_getPosition(((s32) ((*((s32 *) (((s8 *) temp_v0) + 0))) << 0x15)) >> 0x16, arg1, arg0->position);
}

void actor_setPathProgressAndFacing(Actor *arg0, f32 arg1) {
    f32 position[3];
    f32 rotation[3];
    UNK80105494 *entry;
    s32 status;
    s32 pad;
    entry = actor_getPathState(arg0);
    status = spline_getFacingFlags(arg0);
    entry->unk10 = entry->unkC;
    entry->unkC = arg1;
    spline_getPosition(entry->track, arg1, arg0->position);
    spline_getFacing(spline_get(entry->track), entry->unkC, position, rotation);
    if (status & 0x100) {
        if (rotation[1] >= 180.0f) {
            arg0->unk54 = rotation[1] - 180.0f;
        } else {
            arg0->unk54 = rotation[1] + 180.0f;
        }
    }
    if (status & 0x200) {
        arg0->unk50 = 360.0f - rotation[0];
    }
    arg0->rotation[1] = arg0->unk54;
    arg0->rotation[0] = arg0->unk50;
}

void func_80105834(Actor* arg0)
{
    actor_advanceAlongPath(arg0);
}

void actor_followPathThenDelete(Actor *actor) {
    actor_advanceAlongPath(actor);
    if (actor_isAtPathEnd(actor)) {
        actor_mark_delete(actor);
    }
}

void actor_advancePathWithoutCollision(Actor *actor) {
    actor_disableCollision(actor);
    actor->marker->unk28_10 = TRUE;
    actor_advanceAlongPath(actor);
}

void spline_setOrigin(s32, f32 *);
void actor_startPath(Actor *arg0, s32 arg1, f32 arg2, u32 arg3) {
    UNK80105494 *var_v1;
    var_v1 = actor_getPathState(arg0);
    if (var_v1 == NULL) {
        var_v1 = actor_newPathState(arg0);
    }
    if (arg1 != -1) {
        var_v1->track = arg1;
    }
    if (arg3 != 0) {
        spline_setOrigin(var_v1->track, arg0->position);
    }
    var_v1->unkC = 0.0f;
    var_v1->unk10 = 0.0f;
    var_v1->unk14 = arg2;
    arg0->unk74_4 = 1;
    var_v1->active = 1;
    var_v1->unk28_5 = 0;
}

s32 actor_hasPassedPathProgress(Actor *actor, f32 threshold)
{
  union 
  {
    Actor *actor;
    s32 result;
  } value;
  UNK80105494 *track;
  f32 current;
  f32 previous;
  value.actor = actor;
  track = actor_getPathState(value.actor);
  current = track->unkC;
  previous = track->unk10;
  if (previous == current)
  {
    return 0;
  }
  if (previous < current)
  {
    value.result = (previous <= threshold) && (threshold < current);
  }
  else
  {
    value.result = ((previous <= threshold) || (threshold < current)) & 0xFFFFFFFF;
  }
  return value.result;
}

s32 actor_isAtPathEnd(Actor *arg0) {
    return actor_getPathState(arg0)->unkC == 1.0f;
}

void actor_setPathSpeed(Actor *actor, f32 arg1) {
    ((Struct_80105494 *)actor_getPathState(actor))->unk14 = arg1;
}

f32 actor_getPathSpeed(Actor *actor) {
    return ((Struct_80105494 *)actor_getPathState(actor))->unk14;
}

f32 actor_getPathProgress(Actor *actor) {
    return ((Struct_80105494 *)actor_getPathState(actor))->unkC;
}

void *spline_get(s32);
void spline_getFacing(void *, f32, f32 *, f32 *);
f32 actor_getPathYaw(Actor *arg0, s32 arg1) {
    f32 position[3];
    f32 rotation[3];
    UNK80105494 *sp24;
    s32 sp20;
    f32 var_f0;
    sp24 = actor_getPathState(arg0);
    sp20 = spline_getFacingFlags(arg0);
    spline_getFacing(spline_get(sp24->track), sp24->unkC, position, rotation);
    if (sp20 & 0x100) {
        if (rotation[1] >= 180.0f) {
            var_f0 = rotation[1] - 180.0f;
        } else {
            var_f0 = rotation[1] + 180.0f;
        }
        return var_f0;
    }
    return rotation[1];
}

void func_80105BAC(Actor *actor) {
    Struct_80105494 *d = actor_getPathState(actor);

    if (d != NULL) {
        d->unk18_7 = TRUE;
    }
}

typedef struct {
    u8 pad0[0x27];
    u8 unk27_7 : 2;
    u8 unk27_5 : 1;
    u8 unk27_4 : 5;
} Struct_1EDED00_5BE0;

void func_80105BE0(Actor *arg0, s32 arg1) {
    Struct_1EDED00_5BE0 *p = (Struct_1EDED00_5BE0 *)actor_getPathState(arg0);

    if (p != NULL) {
        p->unk27_5 = arg1;
    }
}



void actor_initGlidList(void) {
    D_80136ED0.list = freelist_new(8, 0);
}

void actor_freeGlidList(void) {
    s32 cap;
    s32 i;

    cap = freelist_capacity(D_80136ED0.list);
    for (i = 1; i < cap; i++) {
        if (freelist_is_element_alive(D_80136ED0.list, i) != 0) {
            actor_freeGlidRecord((s16) i);
        }
    }
    freelist_free(D_80136ED0.list);
    D_80136ED0.list = NULL;
}

void actor_defragGlidList(void) {
    s32 capacity;
    s32 i;
    Struct_801063C0 *record;
    Struct_801063C0_Entry *entry;
    Struct_801063C0_Entry *end;
    void (*callback)(void *);
    if (D_80136ED0.list != NULL) {
        capacity = freelist_capacity(D_80136ED0.list);
        for (i = 1; i < capacity; i++) {
            if (freelist_is_element_alive(D_80136ED0.list, i) != 0) {
                record = freelist_at(D_80136ED0.list, i);
                actor_setGlidRecordOwner((s16)i, (s32)defrag((void *)record->owner));
                record->entries = vector_defrag(record->entries);
                end = vector_end(record->entries);
                entry = vector_begin(record->entries);
                while (entry < end) {
                    callback = D_80124440[entry->type].defrag;
                    if (callback != NULL) {
                        callback(entry->data);
                    }
                    entry++;
                }
            }
        }
        D_80136ED0.list = freelist_defrag(D_80136ED0.list);
        D_80136ED0.cached = NULL;
    }
}

// One entry of a model's id table, followed by `count` s16 values.
typedef struct {
    s16 id;
    s16 count;
} GlidIdRange;

typedef struct {
    s32 unk0;
    void *unk4;
} Struct_80105DFC;

s32 _glidmake_createModelMeshData(s32, s32);
s16 *_glidmake_getMeshCount(s32);
void *actor_addGlidEntry(Actor *, s32, s32, s32, s32);

// Creates the actor's list of id ranges from its model's id table.
void actor_newGlid(Actor *actor) {
    s16 *count;
    GlidIdRange *entry;
    s32 i;
    s32 index = 0;
    s32 id;
    Struct_80105DFC *mem;

    if (actor->unk90 != 0) {
        return;
    }
    mem = freelist_next(&D_80136ED0.list, &index);
    actor->unk90 = index;
    mem->unk0 = _glidmake_createModelMeshData(actor->marker->unk14, 0);
    if (mem->unk0 == 0) {
        freelist_erase(D_80136ED0.list, index);
        actor->unk90 = 0;
        return;
    }
    mem->unk4 = vector_new(0xA8, 0);
    count = _glidmake_getMeshCount(mem->unk0);
    entry = (GlidIdRange *)(count + 1);
    for (i = 0; i < *count; i++) {
        id = entry->id;
        if (id >= 0x65 && id < 0xC8) {
            actor_addGlidEntry(actor, id, 0x1, id - 0x64, 0);
        } else if (id >= 0xC8 && id < 0x12C) {
            actor_addGlidEntry(actor, id, 0, id - 0xC8, 0);
        } else if (id >= 0x12C && id < 0x190) {
            actor_addGlidEntry(actor, id, 0x3, id - 0x12C, 0);
        } else if (id >= 0x190 && id < 0x1F4) {
            actor_addGlidEntry(actor, id, 0x2, id - 0x190, 0);
        } else if (id >= 0x1F4 && id < 0x258) {
            actor_addGlidEntry(actor, id, 0x4, id - 0x1F4, 0);
        } else if (id >= 0x258 && id < 0x2BC) {
            actor_addGlidEntry(actor, id, 0x2, id - 0x258, 0);
        } else if (id >= 0x2BC && id < 0x320) {
            actor_addGlidEntry(actor, id, 0x5, id - 0x2BC, 0);
        } else if (id >= 0x320 && id < 0x384) {
            actor_addGlidEntry(actor, id, 0x6, id - 0x320, 0);
        } else if (id >= 0x384 && id < 0x3E8) {
            actor_addGlidEntry(actor, id, 0x7, id - 0x384, 0);
        } else if (id >= 0x4B0 && id < 0x6A4) {
            actor_addGlidEntry(actor, id, 0x8, id - 0x4B0, 0);
        } else if (id >= 0x6A4 && id < 0x708) {
            actor_addGlidEntry(actor, id, 0xA, id - 0x6A4, 0);
        } else if (id >= 0x76C && id < 0x7D0) {
            actor_addGlidEntry(actor, id, 0x9, id - 0x76C, 0);
        }
        entry = (GlidIdRange *)((s16 *)entry + entry->count) + 1;
    }
}

void actor_freeGlidRecord(s16 arg0) {
    Struct_801063C0 *sp1C;
    sp1C = freelist_at(D_80136ED0.list, arg0);
    vector_free(sp1C->entries);
    _glidmake_freeRecord(sp1C->owner);
    freelist_erase(D_80136ED0.list, arg0);
}

void actor_freeGlid(Actor *arg0) {
    Struct_801063C0 *record;
    Struct_801063C0_Entry *entry;
    Struct_801063C0_Entry *end;
    record = actor_getGlidRecord(arg0);
    end = vector_end(record->entries);
    entry = vector_begin(record->entries);
    while (entry < end) {
        D_80124440[entry->type].destroy(entry->data);
        entry++;
    }
    actor_freeGlidRecord(arg0->unk90);
    arg0->unk90 = 0;
}

s32 func_80103AA0(ActorMarker *);
s32 actor_getModelVtxList(Actor *, s32);
s32 actor_getSecondaryVtxList(Actor *, s32);
void actor_freeModelResources(Actor *);
void func_800D62E4(s32);
void _glid_setVertexList(s32, s32);
void _glid_setSecondaryVertexList(s32, s32);
void actor_updateGlid(Actor *arg0) {
    s32 temp_v0;
    Struct_801063C0 *record;
    Struct_801063C0_Entry *entry;
    Struct_801063C0_Entry *end;
    record = actor_getGlidRecord(arg0);
    temp_v0 = func_80103AA0(arg0->marker);
    if (temp_v0 != 0) {
        func_800D62E4(arg0->marker->unk14);
        _glid_setVertexList(record->owner, actor_getModelVtxList(arg0, temp_v0));
        if (arg0->unk70_24) {
            _glid_setSecondaryVertexList(record->owner, actor_getSecondaryVtxList(arg0, temp_v0));
        }
        if (arg0->unk7C_12 && !arg0->unk74_22) {
            end = vector_end(record->entries);
            D_80136ED4 = record->entries;
            entry = vector_begin(record->entries);
            while (entry < end) {
                D_80124440[entry->type].update(entry->data, entry->owner, entry->id);
                entry++;
            }
        }
    } else if (arg0->unk70_3) {
        actor_freeModelResources(arg0);
    }
}

s32 actor_getCurrentMeshOwnerMarker()
{
    return D_80136ED8;
}

void *actor_addGlidEntry(Actor *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    Struct_801063C0 *record;
    Struct_801063C0_Entry *entry;
    record = actor_getGlidRecord(arg0);
    entry = vector_push_back(&record->entries);
    entry->type = arg2;
    entry->owner = record->owner;
    entry->id = arg1;
    D_80136ED8 = (s32)arg0->marker;
    D_80124440[entry->type].init(entry->data, arg3, entry->owner, entry->id, 4);
    return entry;
}

Struct_801063C0 *actor_getGlidRecord(Actor *actor) {
    return freelist_at(D_80136ED0.list, actor->unk90);
}

void actor_setGlidRecordOwner(s16 arg0, s32 arg1) {
    Struct_801063C0 *sp24;
    s32 pad;
    Struct_801063C0_Entry *sp1C;
    Struct_801063C0_Entry *var_v1;
    sp24 = freelist_at(D_80136ED0.list, arg0);
    if (arg1 != sp24->owner) {
        sp1C = vector_end(sp24->entries);
        var_v1 = vector_begin(sp24->entries);
        while (var_v1 < sp1C) {
            var_v1->owner = arg1;
            var_v1++;
        }
        sp24->owner = arg1;
    }
}

void actor_setGlidOwner(Actor *actor, s32 arg1) {
    actor_setGlidRecordOwner(actor->unk90, arg1);
}

void *actor_findGlidEntryData(Actor *arg0, s32 arg1) {
    s32 pad;
    Struct_801063C0_Entry *end;
    Struct_801063C0 *record;
    Struct_801063C0_Entry *entry;
    record = actor_getGlidRecord(arg0);
    end = vector_end(record->entries);
    entry = vector_begin(record->entries);
    while (entry < end) {
        if (entry->type == 2 && entry->id == arg1) {
            return entry->data;
        }
        entry++;
    }
    return NULL;
}

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    u8 unk8[0xA0];
} Struct_80106520;
extern Vector *D_80136ED4;

void *func_80106520(s32 arg0) {
    Struct_80106520 *iPtr;
    Struct_80106520 *endPtr = vector_end(D_80136ED4);

    for (iPtr = vector_begin(D_80136ED4); iPtr < endPtr; iPtr++) {
        if (iPtr->unk4 == 7 && iPtr->unk6 == arg0) {
            return &iPtr->unk8;
        }
    }
    return NULL;
}

s32 actor_getGlidOwner(Actor *arg0) {
    if (arg0->unk90 != 0) {
        return actor_getGlidRecord(arg0)->owner;
    }
    return 0;
}
