#include "core2/1EE7080.h"

typedef struct {
    u8 unk0;
    s32 unk4;
} Struct_8010DA30;

void sfxsource_freePoolSlot(Struct_8010DA30 *);
Struct_8010DA30 *sfxsource_getOldestPoolSlot(s32);
extern u8 D_80124730[13];
extern Struct_8010DA30 D_80136F90[13][2];

void sfxsource_initPools(void)
{
    s32 i;
    s32 j;

    for (i = 0; i < 13; i++) {
        for (j = 0; j < D_80124730[i]; j++) {
            D_80136F90[i][j].unk0 = 0;
            D_80136F90[i][j].unk4 = -1;
        }
    }
}

void sfxsource_updatePools(void)
{
    s32 i;
    s32 j;

    for (i = 0; i < 13; i++) {
        for (j = 0; j < D_80124730[i]; j++) {
            if (D_80136F90[i][j].unk0 != 0 && sfxsource_isPlaying(D_80136F90[i][j].unk0) == 0) {
                sfxsource_freePoolSlot(&D_80136F90[i][j]);
            }
        }
    }
}

void sfxsource_freeAllPools(void)
{
    s32 i;
    s32 j;

    for (i = 0; i < 13; i++) {
        for (j = 0; j < D_80124730[i]; j++) {
            sfxsource_freePoolSlot(&D_80136F90[i][j]);
        }
    }
}

s32 sfxsource_playPooled(s32 arg0, s32 arg1, f32 *arg2, s32 *arg3) {
    Struct_8010DA30 *entry = sfxsource_getOldestPoolSlot(arg0);

    if (entry->unk0 == 0) {
        entry->unk0 = sfxsource_new();
    } else {
        sfxsource_reset(entry->unk0);
    }
    if (arg2 != NULL) {
        sfxsource_set_fade_distances(entry->unk0, 200.0f, 3000.0f);
    }
    sfxSource_setunk43_7ByIndex(entry->unk0, 3);
    if (arg1 >= 0) {
        if (arg1 != 0) {
            sfxsource_setDistanceMode(entry->unk0, 1);
            sfxsource_setFxMix(entry->unk0, 0x40);
        } else {
            sfxsource_setDistanceMode(entry->unk0, 2);
        }
    } else {
        sfxsource_setDistanceMode(entry->unk0, 0);
    }
    sfxsource_playSoundList(entry->unk0, arg2, (s16 *) arg3);
    sfxsource_setFreeAfterEnvelope(entry->unk0, 0);
    sfxsource_play(entry->unk0);
    entry->unk4 = func_8001211C();
    return 1;
}

void sfxsource_freePoolSlot(Struct_8010DA30 *arg0) {
    if (arg0->unk0 != 0) {
        sfxsource_freeSfxsourceByIndex(arg0->unk0);
        arg0->unk0 = 0;
    }
    arg0->unk4 = -1;
}

Struct_8010DA30 *sfxsource_getOldestPoolSlot(s32 arg0) {
    s32 i;
    Struct_8010DA30 *oldest;

    oldest = &D_80136F90[arg0][0];
    for (i = 1; i < D_80124730[arg0]; i++) {
        if (D_80136F90[arg0][i].unk4 < oldest->unk4) {
            oldest = &D_80136F90[arg0][i];
        }
    }
    return oldest;
}
