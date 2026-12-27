#include "common.h"

typedef struct {
    s16 unk0;
    u8 unk2;
    u8 unk3;
    s16 unk4[4];
    s16 unkC[4];
} Struct_80127780;

Struct_80127780 D_80127780;

extern s32 D_80127770;

void _gcfrontend_startEntryAction(s32, s32);

typedef struct {
    s16 map;
    s16 limit;
} Struct_8011A480;

extern Struct_8011A480 D_8011A480[];

void game_setMapMemoryLimit(s32 map) {
    s32 i;

    D_80127770 = 256000;
    for (i = 0; i < 6; i++) {
        if (map == D_8011A480[i].map) {
            D_80127770 = D_8011A480[i].limit << 10;
            break;
        }
    }
}

s32 func_800A9F14(s32 arg0) {
    if (arg0 == 2) {
        return 3;
    }
    return 0x12;
}

s32 jiggyscore_isMemoryLow(void) {
    s32 sp1C;

    heap_getFreeBlock(&sp1C, 1);
    return D_80127770 < sp1C;
}

void jiggyscore_setFlag(s32 i, s32 value) {
    flag_setValue(i + 0xD1B, value);
}


s32 jiggyscore_isFlagSet(s32 arg0) {
    return flag_getValue(arg0 + 0xD1B);
}

s32 jiggyscore_getFlagIndex(s32 index) {
    s32 count = 0;
    s32 i;

    for (i = 0x40; i < 0x4E; i++) {
        if (jiggyscore_isFlagSet(i) && count++ == index) {
            break;
        }
    }
    return i;
}

void jiggyscore_resetSelection(void) {
    s32 i;

    D_80127780.unk0 = -1;
    D_80127780.unk3 = 0;
    D_80127780.unk2 = 0;
    for (i = 0; i < 4; i++) {
        D_80127780.unk4[i] = D_80127780.unkC[i] = 0;
    }
}

void jiggyscore_setCollected(s32 arg0)
{
    jiggyscore_setFlag(arg0,1);
}

void jiggyscore_clearCollected(void) {
    s32 var_s0;

    var_s0 = 0x40;
    do {
        jiggyscore_setFlag(var_s0, 0);
        var_s0 += 1;
    } while (var_s0 != 0x4E);
}

u8 jiggyscore_isSelectionFinished(void) {
    return D_80127780.unk3;
}

s16 jiggyscore_getCurrentIndex(void) {
    return D_80127780.unk0;
}

s32 jiggyscore_total(void) {
    s32 cnt = 0;
    s32 i;
    for (i = 0x40; i < 0x4E; i++) {
        cnt += jiggyscore_isFlagSet(i);
    }
    return cnt;
}


void jiggyscore_getNextFlag(void) {
    jiggyscore_getFlagIndex(D_80127780.unk0 + 1);
}


s32 jiggyscore_getCurrentFlag(void) {
    return jiggyscore_getFlagIndex(D_80127780.unk0);
}

s16 jiggyscore_getPlayerTotalScore(s32 i) {
    return D_80127780.unk4[i];
}

s16 jiggyscore_getPlayerScore(s32 i) {
    return D_80127780.unkC[i];
}

u8 jiggyscore_getSelectionState(void) {
    return D_80127780.unk2;
}

void jiggyscore_finishSelection(void) {
    s32 i;

    D_80127780.unk3 = 1;
    D_80127780.unk0++;
    D_80127780.unk2 = 0;
    for (i = 0; i < 4; i++) {
        D_80127780.unkC[i] = 0;
    }
    _gcfrontend_startEntryAction(jiggyscore_getCurrentFlag(), 1);
}

void jiggyscore_setSelectionState(s32 arg0) {
    D_80127780.unk2 = arg0;
}

void jiggyscore_setPlayerScore(s32 i, s32 value) {
    D_80127780.unkC[i] = value;
}

void jiggyscore_addPlayerScore(s32 i, s32 amount) {
    D_80127780.unk4[i] += amount;
}


s32 jiggyscore_hasAlmostAllJiggies(void) {
    s32 sp1C;

    sp1C = jiggyscore_getCurrentIndex();
    return sp1C >= (jiggyscore_total() - 1);
}

void func_800AA274(s32 arg0) {
    jiggyscore_isFlagSet(arg0);
}
