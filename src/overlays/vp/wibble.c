#include "common.h"

f32 time_getDelta(void);
typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    u8 unkC;
    u8 unkD;
    s16 key;
} Struct_vpwibble_Params;

extern Struct_vpwibble_Params D_80800700_vpwibble[];
extern Struct_vpwibble_Params D_80800710_vpwibble[];
extern s16 D_8080070E_vpwibble;
extern s16 D_8080071E_vpwibble;

typedef struct {
    u8 pad0[4];
    f32 unk4;
    u8 pad8[8];
    f32 unk10;
    u8 pad14[4];
    s16 unk18;
    s16 unk1A;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    f32 unk28;
    f32 unk2C;
    u8 unk30;
    u8 unk31;
    u8 unk32;
    u8 unk33;
    s32 count;
    s16 indices[1];
} Struct_vpwibble_B0;

void vpwibble_configure(Struct_vpwibble_B0 *, s32);

Struct_vpwibble_Params *vpwibble_findParams(s32 arg0) {
    s32 i;

    arg0 -= arg0 % 100;
    for (i = 0; i < 6; i++) {
        if (arg0 == D_80800700_vpwibble[i].key) {
            return &D_80800700_vpwibble[i];
        }
    }
    return D_80800700_vpwibble;
}


Struct_vpwibble_Params *vpwibble_findParams(s32);

void vpwibble_configure(Struct_vpwibble_B0 *arg0, s32 arg1) {
    Struct_vpwibble_Params *params;
    f32 max;
    f32 min;
    f32 value;

    params = vpwibble_findParams(arg1);
    arg1 %= 100;
    arg0->unk1C = params->unkD << 6;
    if (params->unkD) {
        arg0->unk33 = TRUE;
    } else {
        arg0->unk33 = FALSE;
    }
    max = arg0->unk10;
    min = arg0->unk4;
    arg0->unk18 = (max + min) / 2;
    value = params->unk4;
    if (value < 0.0f) {
        arg0->unk1A = -value;
        arg0->unk31 = 2;
    } else if (value > 0.0f) {
        arg0->unk31 = 0;
        arg0->unk1A = value;
    } else {
        arg0->unk31 = 1;
        arg0->unk1A = (max - min) * 0.5f;
    }
    arg0->unk20 = (f32) (u32) params->unkC / arg0->unk1A;
    arg0->unk30 = 0xFF - params->unkC;
    if (params->unkC) {
        arg0->unk32 = TRUE;
    } else {
        arg0->unk32 = FALSE;
    }
    arg0->unk24 = 0.0f;
    arg0->unk28 = 6.2831855f / params->unk0;
    value = params->unk8;
    if (value < 0.0f) {
        arg0->unk2C = -value;
    } else {
        arg0->unk2C = arg1 * value;
    }
}

Struct_vpwibble_B0 *vpwibble_create(Actor *actor, s16 *config) {
    Struct_vpwibble_B0 *wibble;
    u8 *start;
    u8 *cursor;
    u8 *end;

    wibble = heap_alloc(actor->unk14 * 2 + 0x38);
    end = (u8 *)(actor->unk14 * 4 + (s32)config) + 0x14;
    wibble->count = 0;
    start = (u8 *)config + 0x14;
    cursor = start;
    for (; cursor < end; cursor += 4) {
        if (*(u16 *)(cursor + 2) != 0) {
            wibble->indices[wibble->count] = (cursor - start) >> 2;
            wibble->count++;
        }
    }
    ml_vec3s_to_vec3f((f32 *)wibble, (s16 *)((u8 *)config + 8));
    ml_vec3s_to_vec3f((f32 *)((u8 *)wibble + 0xC), (s16 *)((u8 *)config + 0xE));
    vpwibble_configure(wibble, *(s32 *)config);
    return wibble;
}

void vpwibble_free(void* arg0) 
{
    heap_free(arg0);
}
void vpwibble_markDirty(Struct_vpwibble_B0 *wibble, u8 *base) {
    f32 delta;
    s32 i;
    u8 *entries;
    s16 *indices;

    delta = time_getDelta();
    wibble->unk24 += delta * wibble->unk2C;
    entries = base;
    entries += *(s32 *)(base + 0x1C);
    indices = (s16 *)((u8 *)wibble + 0x38);
    for (i = 0; i < *(s32 *)((u8 *)wibble + 0x34); i++) {
        entries[indices[i] * 0x14 + 3] = 1;
    }
}

typedef struct {
    u8 pad0[0x1A];
    s16 unk1A;
    u8 pad1C[8];
    f32 unk24;
    f32 unk28;
    u8 pad2C[7];
    u8 unk33;
} Struct_vpwibble_3F0;

f32 ml_vec3f_magnitude(f32 *);
f32 func_800136D0(f32);
f32 func_800137D4(f32);
f32 ml_cos2f(f32);

f32 vpwibble_getOffset(Struct_vpwibble_3F0 *arg0, s16 *arg1, f32 *arg2) {
    f32 dist;
    f32 offset;
    f32 scale;
    f32 vec[3];

    vec[0] = arg1[0];
    vec[1] = arg1[1];
    vec[2] = arg1[2];
    dist = ml_vec3f_magnitude(vec);
    offset = func_800137D4(func_800136D0(arg0->unk28 * (dist - arg0->unk24))) * arg0->unk1A;
    if (arg0->unk33) {
        scale = ml_cos2f(offset) * arg0->unk1A * arg0->unk28;
        if (dist > 0.0001f) {
            arg2[0] = vec[0] * (scale / dist);
            arg2[1] = vec[2] * (scale / dist);
        } else {
            arg2[0] = vec[0] * scale;
            arg2[1] = vec[2] * scale;
        }
    }
    return offset;
}

typedef struct {
    u8 pad0[0x18];
    s16 unk18;
    s16 unk1A;
    f32 unk1C;
    f32 unk20;
    u8 pad24[0xC];
    u8 unk30;
    u8 unk31;
    u8 unk32;
    u8 unk33;
} Struct_vpwibble_E3;

void vpwibble_applyVertices(Struct_vpwibble_E3 *arg0, s32 arg1, Vtx *arg2, s32 arg3) {
    Vtx *end;
    f32 offset;
    f32 sp38[2];
    s32 temp;

    end = arg3 + arg2;
    for (; arg2 < end; arg2++) {
        offset = vpwibble_getOffset(arg0, arg2, sp38);
        if (arg0->unk31 == 1) {
            arg2->v.ob[1] = arg0->unk18 + offset;
        } else if (arg0->unk31 == 2) {
            arg2->v.ob[1] = arg2->v.ob[1] + offset;
        }
        if (arg0->unk32) {
            temp = (u32) arg0->unk30 + offset * arg0->unk20;
            arg2->v.cn[0] = (arg2->v.cn[0] * temp) >> 8;
            arg2->v.cn[1] = (arg2->v.cn[1] * temp) >> 8;
            arg2->v.cn[2] = (arg2->v.cn[2] * temp) >> 8;
        }
        if (arg0->unk33) {
            arg2->v.tc[0] = arg2->v.tc[0] + sp38[0] * arg0->unk1C;
            arg2->v.tc[1] = arg2->v.tc[1] + sp38[1] * arg0->unk1C;
        }
    }
}
