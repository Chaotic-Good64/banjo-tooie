#include "common.h"

typedef struct {
    u32 unk0;
    s32 unk4;
    f32 unk8;
    f32 unkC;
    u8 unk10;
} Struct_glintrosyncDll_801275D0;

extern Struct_glintrosyncDll_801275D0 D_801275D0;

extern f32 D_80127194[];
extern s32 D_808004A0_glintrosyncDll;
extern s32 D_808004A8_glintrosyncDll;
extern s32 D_808004B0_glintrosyncDll;
extern s32 D_808004B8_glintrosyncDll[];

s32 glintrosyncDll_findId(s32 id) {
    s32 result;
    struct SyncIds { s32 id0; s32 pad0; s32 id1; s32 pad1; s32 id2; s32 pad2; s32 id3; s32 pad3; } *entry;

    if (id == D_808004A0_glintrosyncDll) return 0;
    if (id == D_808004A8_glintrosyncDll) return 1;
    entry = (struct SyncIds *)D_808004B8_glintrosyncDll;
    if (id == D_808004B0_glintrosyncDll) return 2;
    result = 3;
    while (result != 11) {
        if (id == entry->id0) return result;
        if (id == entry->id1) return result + 1;
        if (id == entry->id2) return result + 2;
        if (id == entry->id3) return result + 3;
        result += 4;
        entry++;
    }
    return -1;
}

u32 glintrosyncDll_getElapsedMicroseconds(s32 arg0) {
    u32 now;
    s32 diff;

    now = osGetCount();
    if (now >= *(u32 *)((s8 *)D_80127194 + 0x43C)) {
        diff = now - *(u32 *)((s8 *)D_80127194 + 0x43C);
    } else {
        diff = now - *(u32 *)((s8 *)D_80127194 + 0x43C);
    }
    return (f32) diff * 0.021333333f;
}


void glintrosyncDll_start(s32 arg0) {
    (*(u32 *)((s8 *)(D_80127194) + 0x43C)) = osGetCount();
    (*(s32 *)((s8 *)(D_80127194) + 0x440)) = glintrosyncDll_findId(arg0);
}

typedef struct {
    f32 unk0;
    s32 unk4;
} Struct_glintrosyncDll_4A4;
extern Struct_glintrosyncDll_4A4 D_808004A4_glintrosyncDll[];

void glintrosyncDll_update(void) {
    f32 diff;
    u32 target;

    if (D_801275D0.unk4 >= 0) {
        diff = D_808004A4_glintrosyncDll[D_801275D0.unk4].unk0 - D_801275D0.unk8;
        diff *= 1000000.0f;
        if (diff < 0.0f) {
            target = 0;
        } else {
            target = diff;
        }
        while (glintrosyncDll_getElapsedMicroseconds(D_801275D0.unk0) < target) {
        }
        D_801275D0.unk8 += glintrosyncDll_getElapsedMicroseconds(D_801275D0.unk0) / 1000000.0f;
    }
}

void glintrosyncDll_setTime(f32 arg0) {
    *(f32 *)((u8 *)D_80127194 + 0x444) = arg0;
}


f32 glintrosyncDll_getTime(void) {
    return D_80127194[273];
}

void glintrosyncDll_updateTime(f32 arg0) {
    if (D_801275D0.unk8 < 364.5f && 364.5f <= D_801275D0.unk8 + arg0) {
        D_801275D0.unkC = 0.86f;
    }
    D_801275D0.unk8 += arg0;
}

s32 gctransitionDll_isMapTransitionActive();
f32 time_getUnclampedDelta();
f32 time_getDelta();

f32 glintrosyncDll_getTimeDelta(void)
{
 do { if (gctransitionDll_isMapTransitionActive() != 0) { return (*((f32 *) (((s8 *) D_80127194) + 0x448))) * time_getDelta(); } return (*((f32 *) (((s8 *) D_80127194) + 0x448))) * time_getUnclampedDelta(); } while (0);
}

typedef struct {
    s32 unk0;
    f32 unk4;
} Struct_glintrosyncDll_4F8;

extern Struct_glintrosyncDll_4F8 D_808004F8_glintrosyncDll[27];

void glintrosyncDll_setMapSpeed(s32 arg0) {
    s32 i;

    if (_gcsectionDll_getMapLevel(arg0) == 0xD) {
        D_801275D0.unk10 = 1;
    } else {
        D_801275D0.unk10 = 0;
    }
    D_801275D0.unkC = 1.0f;
    if (D_801275D0.unk10) {
        for (i = 0; i < 27; i++) {
            if (arg0 == D_808004F8_glintrosyncDll[i].unk0) {
                D_801275D0.unkC = D_808004F8_glintrosyncDll[i].unk4;
                break;
            }
        }
    }
}
