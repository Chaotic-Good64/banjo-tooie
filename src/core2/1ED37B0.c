#include "common.h"

typedef struct { s16 unk0; s16 unk2; } Struct_80135530;
extern Struct_80135530 D_80135530[];

s32 player_getCharacterHealth(s32);
void player_setCharacterHealth(s32, s32);

void player_adjustHealth(s32 index, s32 delta) {
    if (delta < 0) {
        soundEffect_play(0x74);
    }
    player_setCharacterHealth(index, player_getCharacterHealth(index) + delta);
}

s32 player_getCharacterHealth(s32 i) {
    return D_80135530[i].unk0;
}

s32 player_getCharacterMaxHealth(s32 i) {
    return D_80135530[i].unk2;
}

void player_setCharacterHealth(s32 index, s32 value) {
    if (value < 0) {
        value = 0;
    } else if (value > D_80135530[index].unk2) {
        value = D_80135530[index].unk2;
    }
    D_80135530[index].unk0 = value;
}

void player_setMaxHealth(s32 i, s32 value) {
    D_80135530[i].unk2 = value;
}
