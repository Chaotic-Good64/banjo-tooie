#include "common.h"

extern u8 D_8012762C;
extern u8 D_8012B3FC[];

s32 game_isMultiplayer(void);
void gcstatusDll_setPlayerStatus(s32 arg0, s32 arg1);
void gcstatusDll_setPlayerTeam(s32 arg0, s32 arg1);

typedef struct {
    s32 unk0;
    u8 unk4;
    u8 pad5[4];
    u8 unk9;
    u8 padA[5];
    u8 unkF;
    u8 unk10;
    u8 unk11;
} Struct_gcstatusDll_8012B400;

typedef struct {
    u8 unk0;
    u8 unk1;
} Struct_gcstatusDll_230;

extern Struct_gcstatusDll_8012B400 D_8012B400;
extern Struct_gcstatusDll_230 D_80800230_gcstatusDll[4];

void gcstatusDll_init(void) {
    s32 i;

    D_8012B400.unk4 = 2;
    for (i = 0; i < 4; i++) {
        gcstatusDll_setPlayerStatus(i, D_80800230_gcstatusDll[i].unk0);
        gcstatusDll_setPlayerTeam(i, D_80800230_gcstatusDll[i].unk1);
    }
    D_8012B400.unk9 = 1;
    D_8012B400.unkF = 0;
    D_8012B400.unk10 = 0;
    D_8012B400.unk11 = 2;
    D_8012B400.unk0 = 0x173;
}

void gcstatusDll_setPlayerCount(s32 arg0) {
    *(s32 *)((u8 *)D_8012B3FC + 0x4) = arg0;
}

void gcstatusDll_setConfiguredPlayerCount(s32 arg0) {
    *(u8 *)((u8 *)D_8012B3FC + 0x8) = arg0;
}

void gcstatusDll_setPlayerStatus(s32 arg0, s32 arg1) {
    D_8012B3FC[arg0 + 9] = arg1;
}

void gcstatusDll_entrypoint_4(s32 arg0) {
    *(u8 *)((u8 *)D_8012B3FC + 0xD) = arg0;
}

void gcstatusDll_setWinner(s32 arg0) {
    *(u8 *)((u8 *)D_8012B3FC + 0x12) = arg0;
}

void gcstatusDll_setPlayerTeam(s32 arg0, s32 arg1) {
    D_8012B3FC[arg0 + 0xE] = arg1;
}

void gcstatusDll_setTimeLimitMinutes(s32 arg0) {
    *(u8 *)((u8 *)D_8012B3FC + 0x13) = arg0;
}

void gcstatusDll_setTargetScore(s32 arg0) {
    *(u8 *)((u8 *)D_8012B3FC + 0x14) = arg0;
}

void gcstatusDll_entrypoint_9(s32 arg0) {
    *(u8 *)((u8 *)D_8012B3FC + 0x15) = arg0;
}

u8 gcstatusDll_getConfiguredPlayerCount(void) {
    return D_8012B3FC[8];
}

s32 gcstatusDll_getPlayerCount(void) {
    u8 status = D_8012B3FC[8];

    if (D_8012762C != 0x1B) {
        return 1;
    }
    return status;
}

s32 gcstatusDll_entrypoint_12(void) {
    return ((s32 *) D_8012B3FC)[1];
}

u8 gcstatusDll_getPlayerCharacter(s32 arg0) {
    return D_8012B3FC[arg0 + 9];
}

u8 gcstatusDll_getGameStatus(void) {
    u8 status = D_8012B3FC[13];
    return status;
}

u8 gcstatusDll_getWinner(void) {
    return D_8012B3FC[18];
}

u8 gcstatusDll_getPlayerTeam(s32 arg0) {
    return D_8012B3FC[arg0 + 0xE];
}

u8 gcstatusDll_getTimeLimitMinutes(void) {
    u8 status = D_8012B3FC[19];
    return status;
}

u8 gcstatusDll_getTargetScore(void) {
    u8 status = D_8012B3FC[20];
    return status;
}

u8 gcstatusDll_entrypoint_19(void) {
    u8 status = D_8012B3FC[21];
    return status;
}

s32 gcstatusDll_isPlayerInDamageMatch(void) {
    if (game_isMultiplayer()) {
        switch (gcstatusDll_getGameStatus()) {
            case 3:
            case 5:
                return 1;
            case 0:
            case 1:
            case 2:
            case 4:
            case 6:
            default:
                break;
        }
    }
    return 0;
}
