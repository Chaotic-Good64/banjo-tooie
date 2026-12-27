#include "common.h"

typedef struct {
    u8 pad[0x14];
    s32 count;
} Struct_vpflicker_input;
typedef struct {
    f32 value;
    s32 count;
    s16 indices[1];
} Struct_vpflicker_result;
void *heap_alloc(s32);

Struct_vpflicker_result *vpflicker_create(Struct_vpflicker_input *input, void *model) {
    Struct_vpflicker_result *result = heap_alloc(input->count * 2 + 8);
    u8 *entries = (u8 *)model + 0x14;
    u8 *entry;
    u8 *end = entries + input->count * 4;

    result->value = 1.0f;
    result->count = 0;
    for (entry = entries; entry < end; entry += 4) {
        if (*(u16 *)(entry + 2) != 0) {
            result->indices[result->count] = (s32)(entry - entries) >> 2;
            result->count++;
        }
    }
    return result;
}

void vpflicker_free(void* arg0) 
{
    heap_free(arg0);
}
typedef struct {
    f32 unk0;
    s32 unk4;
} Struct_vpflicker_2;

typedef struct {
    u8 pad0[0x3];
    u8 unk3;
    u8 pad4[0x10];
} Struct_vpflicker_2_entry;

typedef struct {
    u8 pad0[0x1C];
    s32 unk1C;
} Struct_vpflicker_2_model;

f32 rand2_fBounded(f32, f32);

void vpflicker_update(Struct_vpflicker_2 *arg0, Struct_vpflicker_2_model *arg1) {
    s32 i;
    s16 *indices = (s16 *)(arg0 + 1);
    Struct_vpflicker_2_entry *entries;

    arg0->unk0 += rand2_fBounded(-0.04f, 0.04f);
    arg0->unk0 = (arg0->unk0 > 1.0f) ? 1.0f : arg0->unk0;
    arg0->unk0 = (arg0->unk0 < 0.8f) ? 0.8f : arg0->unk0;
    entries = (Struct_vpflicker_2_entry *)((s32)arg1 + arg1->unk1C);
    for (i = 0; i < arg0->unk4; i++) {
        entries[indices[i]].unk3 = 1;
    }
}

void vpflicker_applyBrightness(f32 *arg0, s16 arg1, Vtx *arg2, s32 arg3) {
    f32 scale = *arg0;
    Vtx *end = arg3 + arg2;

    for (; arg2 < end; arg2++) {
        arg2->v.cn[0] = (u32)arg2->v.cn[0] * scale;
        arg2->v.cn[1] = (u32)arg2->v.cn[1] * scale;
        arg2->v.cn[2] = (u32)arg2->v.cn[2] * scale;
    }
}
