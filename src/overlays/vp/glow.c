#include "common.h"

typedef struct {
    f32 brightness;
    f32 speed;
    s32 count;
    s16 indices[1];
} Struct_vpglow;

typedef struct {
    u16 unk0;
    u16 unk2;
} Struct_vpglow_entry;

typedef struct {
    s32 unk0;
    u8 pad4[0x10];
    Struct_vpglow_entry entries[1];
} Struct_vpglow_list;

typedef struct {
    u8 pad0[0x14];
    s32 count;
} Struct_vpglow_model;

typedef struct {
    u8 pad0[3];
    u8 unk3;
    u8 pad4[0x10];
} Struct_vpglow_part;

typedef struct {
    u8 pad0[0x1C];
    s32 unk1C;
} Struct_vpglow_model2;

void *heap_alloc(s32);
f32 time_getDelta(void);

Struct_vpglow *vpglow_create(Struct_vpglow_model *model, Struct_vpglow_list *list) {
    Struct_vpglow *glow;
    Struct_vpglow_entry *entry;
    Struct_vpglow_entry *entries;
    Struct_vpglow_entry *end;
    s32 count;

    glow = heap_alloc(model->count * 2 + 0xC);
    entries = list->entries;
    end = &entries[model->count];
    glow->brightness = 0.5f;
    glow->count = 0;
    glow->speed = (list->unk0 % 100 + 1.0f) * 0.01f;
    for (entry = entries; entry < end; entry++) {
        if (entry->unk2) {
            glow->indices[glow->count] = entry - entries;
            glow->count++;
        }
    }
    return glow;
}

void vpglow_free(void* arg0) 
{
    heap_free(arg0);
}

void vpglow_update(Struct_vpglow *glow, Struct_vpglow_model2 *arg1) {
    f32 delta = time_getDelta();
    Struct_vpglow_part *parts;
    s16 *indices;
    s32 i;

    glow->brightness += glow->speed * delta;
    if (glow->brightness >= 1.0f) {
        glow->brightness = 1.0f;
        glow->speed = -glow->speed;
    } else if (glow->brightness < 0.3f) {
        glow->brightness = 0.3f;
        glow->speed = -glow->speed;
    }
    parts = (Struct_vpglow_part *)((u8 *)arg1 + arg1->unk1C);
    indices = glow->indices;
    for (i = 0; i < glow->count; i++) {
        parts[indices[i]].unk3 = 1;
    }
}

void vpglow_applyBrightness(Struct_vpglow *glow, s16 arg1, Vtx *vtx, s32 count) {
    f32 brightness = glow->brightness;
    Vtx *end = vtx + count;

    for (; vtx < end; vtx++) {
        vtx->v.cn[0] = vtx->v.cn[0] * brightness;
        vtx->v.cn[1] = vtx->v.cn[1] * brightness;
        vtx->v.cn[2] = vtx->v.cn[2] * brightness;
    }
}
