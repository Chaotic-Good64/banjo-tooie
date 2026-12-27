#include "gc/introtext.h"

void gcintrotext_setPending()
{
    flag_setValueTrue(FLAG2_6CB_UNK);
}

s32 gcintrotext_takePending(void) {
    if (flag_getAndSetValue(FLAG2_6CB_UNK, 0) != 0) {
        return 1;
    }
    return 0;
}

typedef struct {
    u32 pad0_22 : 10;
    u32 unk0_6 : 16;
    u32 unk0_0 : 6;
} Struct_gcintrotext_C8;

Struct_gcintrotext_C8 *gcintrotext_findMapEntry(s32);
s32 gcintrotext_isMapIntro(s32);

s32 gcintrotext_getMapIntroData(s32 arg0, s32 *arg1, s32 *arg2) {
    Struct_gcintrotext_C8 *e;

    if (arg0 == -1) {
        arg0 = map_getCurrent();
    }
    e = gcintrotext_findMapEntry(arg0);
    if (e == NULL) {
        return -1;
    }
    *arg1 = e->unk0_6;
    *arg2 = e->unk0_0;
    return gcintrotext_isMapIntro(arg0);
}

extern Struct_gcintrotext_C8 D_80800250_gcintrotext[199];
Struct_gcintrotext_C8 *gcintrotext_findMapEntry(s32 arg0) {
    s32 i;

    for (i = 0; i < 199; i++) {
        if (arg0 == D_80800250_gcintrotext[i].pad0_22) {
            return &D_80800250_gcintrotext[i];
        }
    }
    return NULL;
}

extern u16 D_8080056C_gcintrotext;
extern u16 D_8080056E_gcintrotext;
extern u16 D_80800570_gcintrotext[24];

s32 gcintrotext_isMapIntro(s32 arg0) {
    s32 i;

    if (arg0 == D_8080056C_gcintrotext) {
        return 0;
    }
    if (arg0 == D_8080056E_gcintrotext) {
        return 0;
    }
    for (i = 0; i < 24; i++) {
        if (arg0 == D_80800570_gcintrotext[i]) {
            return 0;
        }
    }
    return 1;
}
