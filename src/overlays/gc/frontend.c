#include "common.h"

void game_setStartingLevel(s32);
s32 game_getStartingLevel(void);
void game_setStartingSpawn(s32);
s32 gcfrontend_findEntryCategory();

u8 gcfrontend_getEntryCount(s32);
u8 gcfrontend_getFirstEntry(s32);
void gcfrontend_markEntryComplete(s32);
void gcfrontend_completeCategoryEntries(void) {
    s32 i;
    s32 start;
    s32 count;
    game_resetForNewGame();
    start = gcfrontend_getFirstEntry(3);
    count = gcfrontend_getEntryCount(3);
    for (i = 0; i < count; i++) gcfrontend_markEntryComplete(start + i);
}

typedef struct {
    u8 b[2];
    s16 unk2;
    u8 (*unk4)[0x10];
    s16 *unk8;
} Struct_80800D80;

extern Struct_80800D80 D_80800D80_gcfrontend[];
extern Struct_80800D80 D_80800DA4_gcfrontend[];

s32 gcfrontend_hasAnyCategoryFlag(s32 arg0) {
    s32 i;
    s32 end;
    i = D_80800D80_gcfrontend[arg0].unk2;
    end = i + D_80800D80_gcfrontend[arg0].b[1];
    for (; i < end; i++) {
        if (flag_getValue(i) != 0) return 1;
    }
    return 0;
}


int gcfrontend_hasAnyStartupFlag(void) {
    s32 temp_t6;
    s32 temp_t7;
    s32 var_v0;

    return (gcfrontend_hasAnyCategoryFlag(0) != 0) || ((gcfrontend_hasAnyCategoryFlag(1) != 0) || (gcfrontend_hasAnyCategoryFlag(2) != 0));
}


s32 gcfrontend_isEntryFlagSet(s32 arg0) {
    Struct_80800D80 *e = &D_80800D80_gcfrontend[gcfrontend_findEntryCategory(arg0)];

    return flag_getValue(e->unk2 + arg0 - e->b[0]);
}


u8 gcfrontend_getEntryCount(s32 arg0) {
    return D_80800D80_gcfrontend[arg0].b[1];
}

u8 gcfrontend_getFirstEntry(s32 arg0) {
    return D_80800D80_gcfrontend[arg0].b[0];
}

u8 gcfrontend_getEntryType(s32 arg0) {
    Struct_80800D80 *e = &D_80800D80_gcfrontend[gcfrontend_findEntryCategory(arg0)];

    return e->unk4[arg0 - e->b[0]][0xC];
}

typedef struct { s16 unk0; s16 unk2; } Struct_gc_frontend_arg0;

void gcfrontend_startFromActionRecord(Struct_gc_frontend_arg0 *, s32, s32, s32);

void gcfrontend_startEntryAction(s32 arg0, s32 arg1) {
    s32 index = gcfrontend_findEntryCategory(arg0);
    s32 kind;
    s32 pad;
    s32 list;
    u8 (*records)[16];

    if (index < 4) {
        list = 0;
        game_setStartingLevel(arg0);
        kind = 2;
        arg0 -= D_80800D80_gcfrontend[index].b[0];
        records = D_80800D80_gcfrontend[index].unk4;
        if (index != 2) {
            list = (s32)(arg0 + records) + 4;
        }
        if (D_80800DA4_gcfrontend == &D_80800D80_gcfrontend[index]) {
            kind = 3;
        }
        game_setStartingSpawn(arg1);
        gcfrontend_startFromActionRecord((Struct_gc_frontend_arg0 *)(arg0 + records), list, 0, kind);
    }
}

extern u8 D_80800C9C_gcfrontend[];
void gcfrontend_applyActionRecord(s32 arg0, s32 arg1) {
    u8 *record = D_80800C9C_gcfrontend + arg0 * 0x10 - 0xA00;
    gcfrontend_startFromActionRecord((Struct_gc_frontend_arg0 *)record, (s32)(record + 4), record[0xD], arg1);
}


void gcfrontend_applyAction(s32 arg0, s32 arg1) {
    s32 var_a1;

    if (arg1 != 0) {
        var_a1 = 1;
    } else {
        var_a1 = 0;
    }
    gcfrontend_applyActionRecord(arg0, var_a1);
}


void gcfrontend_markEntryComplete(s32 arg0) {
    Struct_80800D80 *temp_v1;

    temp_v1 = &D_80800D80_gcfrontend[gcfrontend_findEntryCategory()];
    flag_setValueTrue(((*(s16 *)((s8 *)(temp_v1) + 2)) + arg0) - temp_v1->b[0]);
}


void gcfrontend_resetCurrentAction(void) {
    game_setStartingLevel(0);
    gcfrontend_applyActionRecord(0xA0, -1);
}


void gcfrontend_resetAction(void) {
    gcfrontend_startEntryAction(game_getStartingLevel(), 0);
}


void gcfrontend_resetCollectedJiggies(void) {
    jiggyscore_clearCollected();
    jiggyscore_resetSelection();
    gcfrontend_resetCurrentAction();
}


void gcfrontend_clearSaveSlot(void) {
    game_clearSaveSlot();
    gcfrontend_applyActionRecord(0xA6, -1);
}

s32 gcfrontend_findEntryCategory(s32 arg0) {
    s32 i;
    s32 start;
    s32 end;

    end = (u32)arg0 + D_80800D80_gcfrontend[0].b[1];
    for (i = 0; i < 4; i++) {
        start = D_80800D80_gcfrontend[i].b[0];
        end = start + D_80800D80_gcfrontend[i].b[1];
        if (arg0 >= start && arg0 < end) {
            return i;
        }
    }
    return i;
}

void game_queueSetAbility(s32, s32);
void game_queueLearnAllAbilities(void);
void game_queueMaxInventory(s32);
void game_setStartingProgress(s32);
void game_queueSetFlag(s32);
s32 rand_percentChance(f32);
typedef struct {
    u16 type;
    s16 value;
} Struct_gcfrontend_action;
typedef struct {
    s32 count;
    Struct_gcfrontend_action *actions;
} Struct_gcfrontend_actions;
extern Struct_gcfrontend_actions D_808008FC_gcfrontend[];
void gcfrontend_queueActions(Struct_gcfrontend_actions *list) {
    s32 i;
    s32 value;

    for (i = 0; i < list->count; i++) {
        value = list->actions[i].value;
        switch (list->actions[i].type) {
        case 0:
            game_queueSetAbility(value, 1);
            continue;
        case 1:
            game_queueLearnAllAbilities();
            continue;
        case 2:
            game_queueMaxInventory(value);
            continue;
        case 3:
            game_setStartingProgress(value);
            continue;
        case 4:
            game_queueSetFlag(value);
            continue;
        case 5:
            gcfrontend_queueActions(&D_808008FC_gcfrontend[value]);
            continue;
        case 6:
            game_queueSetAbility(value, 0);
            continue;
        case 7:
            if (rand_percentChance(0.5f)) {
                game_queueSetFlag(value);
            } else {
                game_queueSetFlag(value + 1);
            }
            continue;
        }
    }
}


typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Struct_gcfrontend_DB0;

extern Struct_gcfrontend_DB0 D_80800DB0_gcfrontend[16];
void game_queueSetFlag(s32);
s32 game_getStartingSpawn(void);

void gcfrontend_queueSavedSlotActions(s32 *arg0, s32 *arg1) {
    s32 id;
    s32 i;

    if (!game_getStartingSpawn()) {
        id = game_getStartingLevel();
        for (i = 0; i < 16; i++) {
            if (id == D_80800DB0_gcfrontend[i].unk0) {
                game_queueSetFlag(D_80800DB0_gcfrontend[i].unk2);
                if (D_80800DB0_gcfrontend[i].unk4) {
                    *arg0 = D_80800DB0_gcfrontend[i].unk4;
                }
                if (D_80800DB0_gcfrontend[i].unk6) {
                    *arg1 = D_80800DB0_gcfrontend[i].unk6;
                }
            }
        }
    }
}



void gcfrontend_startFromActionRecord(Struct_gc_frontend_arg0 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 sp1C;
    s32 sp18;

    sp1C = (s32) arg0->unk2;
    sp18 = (s32) arg0->unk0;
    game_initStartActions();
    game_queuePlayVariant(arg3);
    if (arg1 != 0) {
        game_queueRandomSeed();
        gcfrontend_queueActions(arg1);
        gcfrontend_queueSavedSlotActions(&sp18, &sp1C);
    }
    if (arg2 == 0) {
        map_setUpdateEnabled(0);
    }
    map_travelToTarget(sp18, sp1C, 1);
}

s16 gcfrontend_getEntryValue(s32 arg0) {
    Struct_80800D80 *e = &D_80800D80_gcfrontend[gcfrontend_findEntryCategory(arg0)];

    return e->unk8[arg0 - e->b[0]];
}
