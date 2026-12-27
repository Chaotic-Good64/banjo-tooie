#include "co/sectionstor.h"

typedef struct
{
    void* unk0[0x10B];
    u8 unk42C;
} UNKD_80127194;

extern UNKD_80127194 D_80127194;

void cosectionstor_clear(void)
{
    s32 i;
    for (i = 1; i < 0x10B; i += 1)
    {
        D_80127194.unk0[i] = 0;
    }
}

void cosectionstor_free(void) {
    s32 i;

    for (i = 1; i < 0x10B; i++) 
    {
        if (D_80127194.unk0[i] != NULL) 
        {
            heap_free(D_80127194.unk0[i]);
            D_80127194.unk0[i] = NULL;
        }
    }
}

void cosectionstor_defragment(void) {
    s32 i;

    for (i = 1; i < 0x10B; i++) {
        if (D_80127194.unk0[i] != NULL) {
            D_80127194.unk0[i] = defrag(D_80127194.unk0[i]);
        }
    }
}

typedef struct
{
    s32 unk0;
    s32 unk4[1];
} SectionStore;

extern void *D_80127198[]; // D_80127194.unk0[1] onwards
extern void flag_setLevelIndex(s32);
extern void *_gccollectDll_saveSectionJiggies(void *, s32 *);
extern void *_gccollectDll_loadSection(void *, s32 *);
extern void *_subaddiestore_saveActors(void *, void *);
extern void _subaddiestore_restoreActors(void *, void *);

// The first 0xA0 maps have no store
#define SECTION_SLOT(index) (&D_80127198[index])
// The baddie store sits behind the collected bits, rounded up to 16 bytes
#define SECTION_BADDIES(store, words) ((s32 *)(store) + ((((words) << 5) + 127) >> 7) * 4)

void cosectionstor_save(s32 arg0)
{
    s32 i;
    s32 bits;
    SectionStore *store;
    s32 words;

    if (arg0 >= 0xA0)
    {
        arg0 -= 0xA0;
        actor_destroyAll();
        if (*SECTION_SLOT(arg0))
        {
            heap_free(*SECTION_SLOT(arg0));
        }
        *SECTION_SLOT(arg0) = heap_alloc(16);
        if (bits)
        {
        }
        store = *SECTION_SLOT(arg0);
        store->unk0 = flag_getLevelIndex();
        for (bits = 0; bits < 32; bits += 8, i++)
        {
        }
        words = bits >> 5;
        *SECTION_SLOT(arg0) = _gccollectDll_saveSectionJiggies(*SECTION_SLOT(arg0), &words);
        *SECTION_SLOT(arg0) = _subaddiestore_saveActors(*SECTION_SLOT(arg0), SECTION_BADDIES(*SECTION_SLOT(arg0), words));
    }
}

void cosectionstor_load(s32 arg0)
{
    SectionStore *store;
    s32 bits;
    s32 words;

    if (arg0 >= 0xA0)
    {
        arg0 -= 0xA0;
        if (*(s32 *)SECTION_SLOT(arg0) != 0)
        {
            store = *SECTION_SLOT(arg0);
            flag_setLevelIndex(store->unk0);
            for (store = NULL, bits = 0; bits < 32; bits += 8, store++)
            {
            }
            words = bits >> 5;
            *SECTION_SLOT(arg0) = _gccollectDll_loadSection(*SECTION_SLOT(arg0), &words);
            _subaddiestore_restoreActors(*SECTION_SLOT(arg0), SECTION_BADDIES(*SECTION_SLOT(arg0), words));
            heap_free(*SECTION_SLOT(arg0));
            *SECTION_SLOT(arg0) = NULL;
        }
    }
}
