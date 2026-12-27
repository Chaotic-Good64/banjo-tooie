#include "common.h"
#include "core2/1EAD060.h"

extern s8 D_8012B3F3;
extern u8 D_8012B3F2;
extern s8 D_8012B3F1;
extern unkStruct8012B3F0 D_8012B3F0;
extern u8 D_8012762C;
extern s16 D_8012B3FC;
extern s8 D_8012B3F4;
extern s8 D_8012B3F5;
extern s16 D_8012B3FC;

s32 game_canSaveProgress() {
    s32 var_a0;
    s32 var_v0;
    s32 var_v1;
    s32 new_var;

    new_var = 0;
    var_a0 = D_8012762C < 0xF;

    do {} while (0);
    
    var_v1 = var_a0 ^ 1;
    if (var_v1 != new_var) {
        var_v1 = D_8012762C < 0x1C;
    }
    
    var_a0 = var_v1;
    if (D_8012762C == 0x11) {
        var_a0 = new_var;
    }
    
    var_v0 = (D_8012B3F1 + 1) != new_var;
    if (var_v0 != new_var) {
        new_var = var_a0 != new_var;
        return var_v0 = new_var;
    }
}

void game_setSaveSlotToLoad(s32 arg0) {
    D_8012B3F0.unk0 = arg0;
    D_8012B3F0.unk1 = arg0;
}

void game_clearSaveSlot(void) {
    D_8012B3F0.unk1 = -1;
    D_8012B3F0.unk0 = D_8012B3F0.unk1;
}

s8 func_800D37F0(void) {
    return D_8012B3F1;
}

void game_applyPendingLoad(void) {
    if (D_8012B3F0.unk9 == 3) {
        _glgamedata_read(heap_getHandlePointer(D_8012B3F0.unk6));
        heap_freeHandle(D_8012B3F0.unk6);
        D_8012B3F0.unk1 = D_8012B3F0.unk8;
        D_8012B3F0.unk3 = D_8012B3F0.unkB;
        D_8012B3F0.unk2 = D_8012B3F0.unkA;
        D_8012B3F0.unk9 = 0;
        D_8012B3F0.unk8 = -1;
        D_8012B3F0.unk6 = 0;
    }
    if (D_8012B3F0.unk0 != -1) {
        _glsavegame_load(D_8012B3F0.unk0);
        D_8012B3F0.unk0 = -1;
    }
    game_runStartActions();
}

void game_savePendingProgress(void) {
    s8 temp_t7;

    if (game_canSaveProgress() != 0) {
        _glsavegame_save(D_8012B3F0.unk1);
    }
    if (D_8012B3F0.unk9 == 1) {
        D_8012B3F0.unk6 = heap_allocHandle(0, 0x1C0);
        _glgamedata_write(heap_getHandlePointer(D_8012B3F0.unk6));
        D_8012B3F0.unk8 = D_8012B3F0.unk1;
        D_8012B3F0.unkB = D_8012B3F0.unk3;
        D_8012B3F0.unkA = D_8012B3F0.unk2;
        D_8012B3F0.unk1 = -1;
        D_8012B3F0.unk9 = 2U;
    }
}

s32 game_isBottlesRevenge(void) {
    return D_8012B3F2 == 1;
}

s32 game_isMultiplayer(void) {
    return D_8012B3F2 == 3;
}

s32 game_isReplayMinigame(void) {
    return D_8012B3F2 == 2;
}

void game_resetForNewGame(void) {
    game_clearSaveSlot();
    game_setStartingProgress(1);
    game_setStartingLevel(0);
    game_setStartingSpawn(1);
}

void game_initStartActions(void) {
    D_8012B3FC = vector_newByHandle(0x14, 1);
}


void game_setPlayVariant(s32 arg0) {
    D_8012B3F2 = arg0;
}

void game_queuePlayVariant(s32 arg0) {
    if (arg0 >= 0) {
        game_addStartAction(1, &game_setPlayVariant, arg0, 0, 0);
    }
}


void game_setStartingProgress(s32 arg0) {
    D_8012B3F3 = arg0;
}

void game_queueSetFlag(s32 arg0) {
    game_addStartAction(1, &flag_setValueTrue, arg0, 0, 0);
}

void game_queueSetAbility(s32 arg0, s32 arg1) {
    game_addStartAction(2, &ability_setValue, arg0, arg1, 0);
}

void game_queueLearnAllAbilities(void) {
    game_addStartAction(0, &ability_unlockAll, 0, 0, 0);
}

void func_800D3ABC(s32 arg0, s32 arg1) {
    game_addStartAction(3, &inventory_setValueById, arg0, arg1, 0);
}

void game_queueMaxInventory(s32 arg0) {
    game_addStartAction(3, &inventory_setValueById, arg0, 0x3E8, 0);
}

void game_queueRandomSeed(void) {
    game_addStartAction(1, &rand_setSeed, osGetCount(), 0, 0);
}

u8 game_getStartingProgress(void) {
    return D_8012B3F3;
}

void game_addStartAction(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    unkStruct800D3B6C* temp_v0;

    temp_v0 = vector_pushBackByHandle(D_8012B3FC);
    temp_v0->unk0 = arg0;
    temp_v0->unk4 = arg1;
    temp_v0->unk8 = arg2;
    temp_v0->unkC = arg3;
    temp_v0->unk10 = arg4;
}

void game_runStartAction(unkStruct800D3BC8* arg0) {
    switch (arg0->unk0) {
        case 0:
            arg0->unk4();
            return;
        case 1:
            arg0->unk4(arg0->unk8);
            return;
        case 2:
            arg0->unk4(arg0->unk8, arg0->unkC);
            return;
        case 3:
            arg0->unk4(arg0->unk8, arg0->unkC, arg0->unk10);
            return;
    }
}

void game_runStartActions(void) {
    s32 temp_v0;
    u32 temp_v0_2;
    u32 var_s0;

    if (D_8012B3FC != 0) {
        temp_v0 = vector_getByHandle(D_8012B3FC);
        var_s0 = vector_begin(temp_v0);
        temp_v0_2 = vector_end(temp_v0);
        if (var_s0 < temp_v0_2) {
            do {
                game_runStartAction(var_s0);
                var_s0 += 0x14;
            } while (var_s0 < temp_v0_2);
        }
        vector_freeByHandle(D_8012B3FC);
        D_8012B3FC = 0;
    }
}

void game_setStartingLevel(s32 arg0) {
    D_8012B3F4 = arg0;
}


u8 game_getStartingLevel(void) {
    return D_8012B3F4;
}

void game_setStartingSpawn(s32 arg0) {
    D_8012B3F5 = arg0;
}

u8 game_getStartingSpawn(void) {
    return D_8012B3F5;
}

s32 game_beginProgressSave(void) {
    if (D_8012B3F0.unk9 != 0) {
        return 0;
    }
    D_8012B3F0.unk9 = 1U;
    return 1;
}


s32 game_advanceProgressSave(void) {
    switch (D_8012B3F0.unk9) {
    case 1:
        D_8012B3F0.unk9 = 0U;
        return 1;
    case 2:
        D_8012B3F0.unk9 = 3U;
        return 1;
    default:
        return 0;
    }
}

s32 game_getControllerIndex(s32 charIndex) {
    return character_getControllerIndex(charIndex);
}
