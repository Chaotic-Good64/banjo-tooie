#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    s16 unk2;
    s32 unk4;
} Struct_vpmodule_entry;

typedef struct {
    s32 unk0;
    s32 unk4;
    Struct_vpmodule_entry entries[];
} Struct_vpmodule;

typedef struct {
    s16 firstVertex;
    u8 vertexCount;
    u8 unk3;
    s16 min[3];
    s16 max[3];
    s32 unk10;
} Struct_vpmodule_group;
typedef struct {
    u16 offset;
    u16 size;
} Struct_vpmodule_range;
typedef struct {
    s32 id;
    u8 pad4[0x10];
    Struct_vpmodule_range ranges[1];
} Struct_vpmodule_params;
typedef struct {
    u8 pad0[0x14];
    s32 groupCount;
    u8 pad18[4];
    s32 groupOffset;
    s16 unk20;
    s16 unk22;
    u8 pad24[0x8];
    s32 count;
    s32 offsets[1];
} Struct_vpmodule_model;
typedef struct {
    s32 (*unk0)(Struct_vpmodule_model *, s32 *);
    void (*unk4)(s32, void *);
    void (*unk8)(s32);
    void (*unkC)(s32, s32, Vtx *, s32);
    void (*unk10)(Vtx *, s32);
} Struct_vpmodule_callbacks;

s32 coords_isShortBoxVisibleWithMirror(s16 *, s16 *);
void aligned8_memcpy(void* dst, void* src, int size);
void *heap_alloc(s32 size);
void _dbvpl_copyVertices(s32, void *, s32, s32 *);
s32 heap_free(s32);

s32 vpmodule_getType(s32 arg0);
void vpmodule_apply(Struct_vpmodule *module, Struct_vpmodule_model *model, s32 list);

void _vplight_createBlocks(Actor *);
void _vplight_updateAssignments(Actor *);
void _vplight_freeBlocks(Actor *);
void _vplight_applyBlockLights(Actor *);
void _vplight_applyAllLights(Actor *);
void _vpwibble_create(Actor *, GraphicsBuffers *);
void _vpwibble_markDirty(Actor *);
void _vpwibble_free(Actor *);
void _vpwibble_applyVertices(Actor *);
void _vpflicker_create(Actor *);
void *_vpflicker_update();
void _vpflicker_free(Actor *);
void _vpflicker_applyBrightness(Actor *);
void _vpglow_create(Actor *);
s32 _vpglow_update(Actor *, ActorEventId, s32);
void _vpglow_free(Actor *);
void _vpglow_applyBrightness(Actor *);
void _vpscroll_create(Actor *);
void _vpscroll_update(Actor *);
void _vpscroll_free(Actor *);
void _vpscroll_applyOffset(Actor *);

Struct_vpmodule_callbacks D_808008C0_vpmodule[5] = {
    { _vplight_createBlocks, _vplight_updateAssignments, _vplight_freeBlocks, _vplight_applyBlockLights, _vplight_applyAllLights },
    { _vpwibble_create, _vpwibble_markDirty, _vpwibble_free, _vpwibble_applyVertices, NULL },
    { _vpflicker_create, _vpflicker_update, _vpflicker_free, _vpflicker_applyBrightness, NULL },
    { _vpglow_create, _vpglow_update, _vpglow_free, _vpglow_applyBrightness, NULL },
    { _vpscroll_create, _vpscroll_update, _vpscroll_free, _vpscroll_applyOffset, NULL },
};

s32 vpmodule_getType(s32 arg0) {
    if (arg0 == 0) {
        return 0;
    }
    if (((arg0 >= 0x4B0) && (arg0 < 0x6A4)) || ((arg0 >= 0x834) && (arg0 < 0x898))) {
        return 1;
    }
    if ((arg0 >= 0xC8) && (arg0 < 0x12C)) {
        return 2;
    }
    if ((arg0 >= 0x1F4) && (arg0 < 0x258)) {
        return 3;
    }
    if ((arg0 >= 0x64) && (arg0 < 0xC8)) {
        return 4;
    }
    return -1;
}

Struct_vpmodule *vpmodule_create(Struct_vpmodule_model *arg0, s32 arg1, s32 *arg2) {
    Struct_vpmodule *module;
    Struct_vpmodule_entry *entry;
    s32 *params;
    s32 count;
    s32 size;
    s32 i;
    u8 *end;
    s32 type;

    count = arg0->count;
    if (count == 0) {
        return NULL;
    }
    size = count * sizeof(Struct_vpmodule_entry) + sizeof(Struct_vpmodule);
    while (size & 0xF) {
        size++;
    }
    size = size + arg0->unk20 * sizeof(Vtx) + arg0->unk22 * sizeof(Vtx);
    module = heap_alloc(size);
    entry = module->entries;
    for (i = 0; i < count; i++, entry++) {
        params = (s32 *) (arg0->offsets[i] + (s32) arg0);
        type = vpmodule_getType(*params);
        entry->unk0 = type;
        entry->unk1 = 1;
        entry->unk2 = i;
        entry->unk4 = D_808008C0_vpmodule[type].unk0(arg0, params);
    }
    end = (u8 *) entry;
    while ((s32) end & 0xF) {
        end++;
    }
    module->unk0 = end - (u8 *) module;
    _dbvpl_copyVertices((s32) arg0, end, arg1, arg2);
    module->unk4 = module->unk0 + arg0->unk20 * sizeof(Vtx);
    vpmodule_apply(module, arg0, arg1);
    return module;
}

void vpmodule_free(s32 arg0, u8 *arg1)
{
  u32 temp_s1;
  u32 var_s0;
  var_s0 = arg0 + 8;
  temp_s1 = (((*((s32 *) (((s8 *) arg1) + 0x2C))) * 8) + arg0) + 8;
  if (var_s0 < temp_s1)
  {
    do
    {
      D_808008C0_vpmodule[*((u8 *) (((s8 *) var_s0) + 0))].unk8(*((s32 *) (((s8 *) var_s0) + 4)));
      var_s0 += 8;
    }
    while (var_s0 < temp_s1);
  }
  heap_free(arg0);
}

void vpmodule_update(s32 arg0, u8 *arg1)
{
  u32 temp_s3;
  u32 var_s0;
  var_s0 = arg0 + 8;
  temp_s3 = (((*((s32 *) (((s8 *) arg1) + 0x2C))) * 8) + arg0) + 8;
  if (var_s0 < temp_s3)
  {
    do
    {
      if ((*((u8 *) (((s8 *) var_s0) + 1))) != 0)
      {
        D_808008C0_vpmodule[*((u8 *) (((s8 *) var_s0) + 0))].unk4(*((s32 *) (((s8 *) var_s0) + 4)), arg1);
      }
      var_s0 += 8;
    }
    while (var_s0 < temp_s3);
  }
}

void vpmodule_draw(Struct_vpmodule *module, Struct_vpmodule_model *model, s32 list) {
    Struct_vpmodule_entry *entry;
    Struct_vpmodule_entry *entryEnd;
    Struct_vpmodule_group *groups;
    Struct_vpmodule_group *group;
    Struct_vpmodule_group *groupEnd;
    Struct_vpmodule_params *params;
    Struct_vpmodule_range *range;
    s32 index;
    Vtx *vertices;
    Vtx *vertexEnd;
    u8 *pair;
    u8 *pairEnd;

    groups = (Struct_vpmodule_group *)((s32)model + model->groupOffset);
    groupEnd = groups + model->groupCount;
    entryEnd = model->count + module->entries;
    for (group = groups; group < groupEnd; group++) {
        if (!group->unk3) {
            continue;
        }
        if (!coords_isShortBoxVisibleWithMirror(group->min, group->max)) {
            continue;
        }
        vertices = (Vtx *)((s32)module + module->unk4);
        aligned8_memcpy(vertices, (Vtx *)((s32)module + module->unk0) + group->firstVertex, group->vertexCount * sizeof(Vtx));
        index = group - groups;
        for (entry = module->entries; entry < entryEnd; entry++) {
            params = (Struct_vpmodule_params *)(model->offsets[entry->unk2] + (s32)model);
            range = &params->ranges[index];
            if (!range->size) {
                continue;
            }
            pair = (u8 *)&params->ranges[model->groupCount] + range->offset;
            pairEnd = range->size + pair;
            for (; pair < pairEnd; pair += 2) {
                D_808008C0_vpmodule[entry->unk0].unkC(entry->unk4, index, &vertices[pair[1]], pair[0]);
            }
        }
        vertexEnd = vertices + group->vertexCount;
        if (vertices < vertexEnd) {
            Vtx *output = (Vtx *)(list + 0x18);

            do {
                aligned8_memcpy(output + (vertices->v.flag & 0x7FFF), vertices, sizeof(Vtx));
                vertices++;
            } while (vertices < vertexEnd);
        }
        group->unk3 = FALSE;
    }
}

void vpmodule_apply(Struct_vpmodule *module, Struct_vpmodule_model *model, s32 list) {
    Struct_vpmodule_entry *entry;
    Struct_vpmodule_entry *entryEnd;
    Struct_vpmodule_group *groups;
    Struct_vpmodule_group *group;
    Struct_vpmodule_group *groupEnd;
    Struct_vpmodule_params *params;
    Struct_vpmodule_range *range;
    Vtx *vertices;
    Vtx *vertexEnd;
    u8 *pair;
    u8 *pairEnd;
    s32 vertex;
    s32 value;
    s32 pad;

    groups = (Struct_vpmodule_group *)((s32)model + model->groupOffset);
    groupEnd = groups + model->groupCount;
    entryEnd = model->count + module->entries;
    for (group = groups; group < groupEnd; group++) {
        vertices = (Vtx *)((s32)module + module->unk4);
        aligned8_memcpy(vertices, (Vtx *)((s32)module + module->unk0) + group->firstVertex, group->vertexCount * sizeof(Vtx));
        for (entry = module->entries; entry < entryEnd; entry++) {
            if (D_808008C0_vpmodule[entry->unk0].unk10) {
                params = (Struct_vpmodule_params *)(model->offsets[entry->unk2] + (s32)model);
                range = &params->ranges[group - groups];
                if (range->size) {
                    pair = (u8 *)&params->ranges[model->groupCount] + range->offset;
                    pairEnd = range->size + pair;
                    for (; pair < pairEnd; pair++) {
                        vertex = pair[1];
                        D_808008C0_vpmodule[entry->unk0].unk10(&vertices[vertex], *pair++);
                    }
                }
            }
        }
        aligned8_memcpy((Vtx *)((s32)module + module->unk0) + group->firstVertex, vertices, group->vertexCount * sizeof(Vtx));
        vertexEnd = vertices + group->vertexCount;
        if (vertices < vertexEnd) {
            Vtx *output = (Vtx *)(list + 0x18);

            do {
                aligned8_memcpy(output + (vertices->v.flag & 0x7FFF), vertices, sizeof(Vtx));
                vertices++;
            } while (vertices < vertexEnd);
        }
    }
}

s32 vpmodule_setEnabled(Struct_vpmodule *module, Struct_vpmodule_model *model, s32 id, s32 enabled) {
    Struct_vpmodule_entry *entry;
    Struct_vpmodule_entry *end;
    Struct_vpmodule_params *params;

    entry = module->entries;
    for (end = entry + model->count; entry < end; entry++) {
        params = (Struct_vpmodule_params *)(model->offsets[entry->unk2] + (s32)model);
        if (params->id == id) {
            entry->unk1 = enabled;
            return TRUE;
        }
    }
    return FALSE;
}
