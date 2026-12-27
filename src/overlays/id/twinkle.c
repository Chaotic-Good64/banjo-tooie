#include "common.h"

typedef struct {
    u8 pad0[0x8];
    s16 unk8[3];
    u8 padE[0x2];
} Struct_idtwinkle_2C;

typedef struct {
    u8 pad0[0xE];
    s16 unkE[3];
    s32 unk14;
    u8 pad18[0x10];
    s16 unk28;
    Struct_idtwinkle_2C *unk2C;
} Struct_idtwinkle;

typedef struct {
    f32 unk0;
    f32 unk4;
    s16 unk8[3];
    u8 unkE;
    u8 unkF;
} Struct_idtwinkle_478_sparkle;

typedef struct {
    u8 pad0[0xC];
    s16 unkC;
    u8 padE[6];
    s32 unk14;
    s16 unk18;
    s16 unk1A;
    u8 pad1C[8];
    s16 unk24;
    s16 unk26;
    s16 unk28;
    u8 pad2A[2];
    Struct_idtwinkle_478_sparkle *unk2C;
} Struct_idtwinkle_478;

typedef struct {
    u8 pad0[0xC];
    s16 unkC;
    u8 padE[0xA];
    s16 unk18;
    s16 unk1A;
    f32 unk1C;
    f32 unk20;
    u8 pad24[4];
    s16 unk28;
    void *unk2C;
} Struct_idtwinkle_4;

typedef struct {
    f32 unk0;
    f32 unk4;
    u8 pad8[6];
    u8 unkE;
    s8 unkF;
} Struct_idtwinkle_5_sparkle;

typedef struct {
    u8 pad0[0x1C];
    f32 unk1C;
    f32 unk20;
    u8 pad24[4];
    s16 unk28;
    Struct_idtwinkle_5_sparkle *unk2C;
} Struct_idtwinkle_5;


void _idtwinkle_addPoint();
void _idtwinkle_setCenter();
void _glid_applyVertexCallbacks(s32, s32, void (*)(), void *);
s32 rand2_iBounded(s32, s32);
f32 rand2_fBounded(f32, f32);
void heap_free();
f32 sqrtf(f32);
f32 time_getDelta(void);
void _glid_applyRangeCallbacks(s32, s32, void (*)(), void *);
void _idtwinkle_applyBrightness();

void idtwinkle_findPoints(Struct_idtwinkle_478 *arg0, s32 arg1, s32 arg2);

void idtwinkle_addPoint(s32 arg0, s16 *arg1, s32 arg2, Struct_idtwinkle *arg3) {
    s32 i;
    s32 dist;
    s32 spC[3];

    for (i = 0; i < 3; i++) {
        spC[i] = arg1[i] - arg3->unkE[i];
    }
    dist = spC[0] * spC[0] + spC[1] * spC[1] + spC[2] * spC[2];
    if (dist <= arg3->unk14) {
        for (i = 0; i < arg3->unk28; i++) {
            if (arg3->unk2C[i].unk8[0] == arg1[0] && arg3->unk2C[i].unk8[1] == arg1[1] && arg3->unk2C[i].unk8[2] == arg1[2]) {
                break;
            }
        }
        if (i == arg3->unk28 && arg3->unk28 < 10) {
            arg3->unk2C[arg3->unk28].unk8[0] = arg1[0];
            arg3->unk2C[arg3->unk28].unk8[1] = arg1[1];
            arg3->unk2C[arg3->unk28].unk8[2] = arg1[2];
            arg3->unk28++;
        }
    }
}

void idtwinkle_setCenter(s32 arg0, void *arg1, s32 arg2, void *arg3) {
    if ((*(s16 *)((s8 *)(arg3) + 0x26)) == (*(s16 *)((s8 *)(arg3) + 0x24))) {
        (*(s16 *)((s8 *)(arg3) + 0xE)) = (s16) (*(s16 *)((s8 *)(arg1) + 0));
        (*(s16 *)((s8 *)(arg3) + 0x10)) = (s16) (*(s16 *)((s8 *)(arg1) + 2));
        (*(s16 *)((s8 *)(arg3) + 0x12)) = (s16) (*(s16 *)((s8 *)(arg1) + 4));
    }
    (*(s16 *)((s8 *)(arg3) + 0x24)) = (s16) ((*(s16 *)((s8 *)(arg3) + 0x24)) + 1);
}

void idtwinkle_applyBrightness(s32 arg0, Vtx *src, Vtx *dst, s32 count, Struct_idtwinkle_478 *arg4) {
    Vtx *end = src + count;
    s32 i;
    f32 brightness;

    for (; src < end; src++, dst++) {
        for (i = 0; i < arg4->unk28; i++) {
            if (src->v.ob[0] == arg4->unk2C[i].unk8[0] && src->v.ob[1] == arg4->unk2C[i].unk8[1] && src->v.ob[2] == arg4->unk2C[i].unk8[2]) {
                break;
            }
        }
        if (i != arg4->unk28) {
            brightness = arg4->unk2C[i].unk0;
            dst->v.cn[0] = src->v.cn[0] + (0xFF - src->v.cn[0]) * brightness;
            dst->v.cn[1] = src->v.cn[1] + (0xFF - src->v.cn[1]) * brightness;
            dst->v.cn[2] = src->v.cn[2] + (0xFF - src->v.cn[2]) * brightness;
        }
    }
}

void idtwinkle_findPoints(Struct_idtwinkle_478 *arg0, s32 arg1, s32 arg2) {
    s32 r;
    s32 i;

    arg0->unk26 = rand2_iBounded(0, arg0->unkC);
    arg0->unk24 = 0;
    _glid_applyVertexCallbacks(arg1, arg2, _idtwinkle_setCenter, arg0);
    r = rand2_iBounded(arg0->unk18, arg0->unk1A);
    arg0->unk28 = 0;
    arg0->unk14 = r * r;
    _glid_applyVertexCallbacks(arg1, arg2, _idtwinkle_addPoint, arg0);
    for (i = 0; i < arg0->unk28; i++) {
        arg0->unk2C[i].unk0 = 0.0f;
        arg0->unk2C[i].unkF = 10;
        arg0->unk2C[i].unkE = 0;
        arg0->unk2C[i].unk4 = rand2_fBounded(0.0f, 1.0f);
    }
}

void idtwinkle_free(u8 *arg0) {
    heap_free(*(void **)(arg0 + 0x2C));
}

void idtwinkle_init(Struct_idtwinkle_4 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s16 sp48[3];
    s16 sp40[3];
    s16 sp38[3];
    s32 i;
    s32 distance;

    distance = 0;
    _glidmake_getMeshBounds(arg2, arg3, sp48, sp40);
    arg0->unkC = _glidmake_getMeshVertexCount(arg2, arg3);
    for (i = 0; i < 3; i++) {
        sp38[i] = sp40[i] - sp48[i];
        distance += sp38[i] * sp38[i];
    }
    distance = sqrtf(distance);
    arg0->unk1A = distance * 0.25f;
    arg0->unk18 = arg0->unk1A * 0.5f;
    arg0->unk20 = arg1 * 0.1f + 1.0f;
    arg0->unk1C = rand2_fBounded(0.0f, arg0->unk20);
    arg0->unk2C = heap_alloc(0xA0);
    arg0->unk28 = 0;
}

void idtwinkle_update(Struct_idtwinkle_5 *arg0, s32 arg1, s32 arg2) {
    s32 i;
    f32 delta;
    s32 count;

    delta = time_getDelta();
    count = 0;
    if (arg0->unk1C > 0.0f) {
        arg0->unk1C -= delta;
        if (arg0->unk1C <= 0.0f) {
            idtwinkle_findPoints((Struct_idtwinkle_478 *)arg0, arg1, arg2);
        }
    } else {
        for (i = 0; i < arg0->unk28; i++) {
            if (arg0->unk2C[i].unk4 > 0.0f) {
                arg0->unk2C[i].unk4 -= delta;
            } else if (arg0->unk2C[i].unkE == 0) {
                arg0->unk2C[i].unk0 += arg0->unk2C[i].unkF * delta;
                if (arg0->unk2C[i].unk0 >= 1.0f) {
                    arg0->unk2C[i].unk0 = 1.0f;
                    arg0->unk2C[i].unkF = -arg0->unk2C[i].unkF;
                } else if (arg0->unk2C[i].unk0 < 0.0f) {
                    arg0->unk2C[i].unk0 = 0.0f;
                    arg0->unk2C[i].unkE = 1;
                }
            } else {
                count++;
            }
        }
        _glid_applyRangeCallbacks(arg1, arg2, _idtwinkle_applyBrightness, arg0);
        if (count == arg0->unk28) {
            arg0->unk1C = rand2_fBounded(0.0f, arg0->unk20);
        }
    }
}

void idtwinkle_getEntries(Struct_idtwinkle *arg0, Struct_idtwinkle_2C **start, Struct_idtwinkle_2C **end) {
    *start = arg0->unk2C;
    *end = arg0->unk2C + arg0->unk28;
}
