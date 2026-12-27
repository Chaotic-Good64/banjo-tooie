#include "common.h"

typedef struct {
    u16 x;
    u16 y;
} Struct_sumultiscore_Position;

typedef struct {
    u8 type;
    u8 position; // index into Struct_sumultiscore_Player.position
    u16 spriteId;
    u8 unk4;
    u8 alpha;
    u8 visible;
    u8 unk7;
    s16 value;
    s8 textX;
    s8 textY;
    s8 spriteX;
    s8 spriteY;
    u8 padE[2];
    f32 scale;
    f32 unk14; // timer
    f32 unk18; // timer
    s32 unk1C; // index into D_808014B0
} Struct_sumultiscore_Entry;

typedef struct {
    Struct_sumultiscore_Position position[6];
    Struct_sumultiscore_Entry entry[9];
    s32 currentType;
} Struct_sumultiscore_Player;

typedef struct {
    s32 entryCount;
    s32 entryIndex[9]; // by entry type
    Struct_sumultiscore_Player player[4];
    s32 playerCount;
} Struct_sumultiscore;

void *character_getPlayerState(s32);
s32 character_getCurrentHealth(s32);
s32 _badeathmatch_getEggType(void *);
s16 _badeathmatch_getCount(void *, s32);
s32 _gcstatusDll_getPlayerCount(void);
s32 _gcstatusDll_getPlayerCharacter(s32);
s32 game_isMultiplayer(void);
void _fxdialog_setPosition(s32, s32);
void _fxdialog_setScale(f32);
void _fxdialog_drawIcon(s32, s32, s32, f32, f32, s32, s32);
s32 main_getFrameCountBits(s32);
f32 time_getDelta(void);
f32 mlAbsF(f32);
f32 func_80013970(f32);
f32 func_800138D0(f32);
int ml_timer_update(f32 *timer, f32 delta);
u8 ml_min_i(s32, s32);
s32 gcbound_getViewport(s32);
void map_getViewportRect(s32, s32 *, s32 *, s32 *, s32 *);
void jiggyscore_setSelectionState(s32);
void jiggyscore_setPlayerScore(s32, s32);
void graphics_startTextDraw(s32);
void graphics_setTextPrimColor(s32);
void graphics_stopTextDraw(s32);
void graphics_drawString(s32, s32, s32, char *);
void graphics_resetTextParams(void);
void graphics_setTextAlpha(s32);
void graphics_setTextColors(s32, s32, s32);
void graphics_setTextFont();
void sumultiscore_addEntryType(Struct_sumultiscore *, s32, s32, s32);
void sumultiscore_setValue(Struct_sumultiscore *, s32, s32, s32);
void sumultiscore_setPlayerSprite(Struct_sumultiscore_Entry *, s32);
void sumultiscore_drawSprite(Struct_sumultiscore_Position *, Struct_sumultiscore_Entry *, s32);
void sumultiscore_drawValue(Struct_sumultiscore_Position *, Struct_sumultiscore_Entry *, s32, s32);

// Sorts arg0 (and arg1 along with it) from high to low.

s32 D_808014B0_sumultiscore[8] = { 0, 0xB81, 0xB83, 0xB82, 0xB84, 0xB85, 0x9C5, 0x9C3 };

void sumultiscore_sortDescending(s32 *arg0, s32 *arg1, s32 arg2) {
    s32 i;
    s32 j;
    s32 temp;

    for (i = 1; i < arg2; i++) {
        for (j = i; j > 0 && arg0[j - 1] < arg0[j]; j--) {
            temp = arg0[j];
            arg0[j] = arg0[j - 1];
            arg0[j - 1] = temp;
            temp = arg1[j];
            arg1[j] = arg1[j - 1];
            arg1[j - 1] = temp;
        }
    }
}

// Sorts arg0 (and arg1 along with it) from low to high.
void sumultiscore_sortAscending(s32 *arg0, s32 *arg1, s32 arg2) {
    s32 i;
    s32 j;
    s32 temp;

    for (i = 1; i < arg2; i++) {
        for (j = i; j > 0 && arg0[j] < arg0[j - 1]; j--) {
            temp = arg0[j];
            arg0[j] = arg0[j - 1];
            arg0[j - 1] = temp;
            temp = arg1[j];
            arg1[j] = arg1[j - 1];
            arg1[j - 1] = temp;
        }
    }
}

// Gives each sorted score its place; equal scores share a place and are marked in arg1.
void sumultiscore_assignPlaces(s32 *arg0, s32 *arg1, s32 *arg2, s32 arg3) {
    s32 i;
    s32 place = 1;

    for (i = 0; i < arg3; place++, i++) {
        if (place > 1 && arg0[i] == arg0[i - 1]) {
            arg2[i] = arg2[i - 1];
            arg1[i] = 1;
            arg1[i - 1] = 1;
        } else {
            arg2[i] = place;
        }
    }
}

// Ranks the players by score. Returns the number of the winner, 0 for a tie.
s32 sumultiscore_rankPlayers(s32 *scores, s32 *places, s32 *ties, s32 lowestWins, s32 count) {
    s32 players[4];
    s32 sortedPlaces[4];
    s32 sortedScores[4];
    s32 sortedTies[4];
    s32 i;
    s32 playerCount;

    for (i = 0; i < count; i++) {
        players[i] = i;
        sortedScores[i] = scores[i];
        sortedTies[i] = 0;
    }
    if (!lowestWins) {
        sumultiscore_sortDescending(sortedScores, players, count);
        jiggyscore_setSelectionState(0);
    } else {
        sumultiscore_sortAscending(sortedScores, players, count);
        jiggyscore_setSelectionState(1);
    }
    sumultiscore_assignPlaces(sortedScores, sortedTies, sortedPlaces, count);
    for (i = 0; i < count; i++) {
        places[players[i]] = sortedPlaces[i];
        ties[players[i]] = sortedTies[i];
    }
    if (game_isMultiplayer()) {
        playerCount = _gcstatusDll_getPlayerCount();
        for (i = 0; i < playerCount; i++) {
            jiggyscore_setPlayerScore(i, scores[i]);
        }
    }
    if (sortedPlaces[0] == sortedPlaces[1]) {
        return 0;
    }
    return players[0] + 1;
}

void sumultiscore_init(Struct_sumultiscore *arg0) {
    s32 i;
    Struct_sumultiscore_Player *player;
    s32 x;
    s32 y;
    s32 width;
    s32 height;

    arg0->playerCount = _gcstatusDll_getPlayerCount();
    for (i = 0; i < arg0->playerCount; i++) {
        player = &arg0->player[i];
        map_getViewportRect(gcbound_getViewport(i), &x, &y, &width, &height);
        player->position[0].x = x + 0x1C;
        player->position[0].y = y + 0xE;
        player->position[1].x = width / 2 + x;
        player->position[1].y = y + 0xE;
        player->position[2].x = width + x - 0x1C;
        player->position[2].y = y + 0xE;
        player->position[3].x = x + 0x1C;
        player->position[3].y = height + y - 0xE;
        player->position[4].x = width + x - 0x1C;
        player->position[4].y = height + y - 0xE;
        player->position[5].x = width / 2 + x;
        player->position[5].y = height / 2 + y;
    }
    arg0->entryCount = 0;
    sumultiscore_addEntryType(arg0, 0, 5, 0);
}

void sumultiscore_addEntryType(Struct_sumultiscore *arg0, s32 type, s32 position, s32 visible) {
    s32 i;
    Struct_sumultiscore_Entry *entry;

    for (i = 0; i < arg0->playerCount; i++) {
        entry = arg0->player[i].entry + arg0->entryCount;
        entry->type = type;
        entry->position = position;
        entry->visible = visible;
        entry->unk4 = 0;
        entry->alpha = 0xFF;
        entry->value = 0;
        entry->textX = 5;
        entry->textY = 0;
        entry->spriteX = -5;
        entry->spriteY = 0;
        switch (type) {
        case 0:
            entry->alpha = 0;
            break;
        case 1:
            entry->spriteId = 0xB4D;
            entry->scale = 0.4f;
            break;
        case 2:
        case 5:
            sumultiscore_setPlayerSprite(entry, i);
            break;
        case 3:
            entry->spriteId = 0xB81;
            entry->scale = 0.5f;
            break;
        case 4:
            entry->spriteId = 0xC14;
            entry->scale = 0.5f;
            break;
        case 6:
            entry->spriteId = 0xB89;
            entry->scale = 0.75f;
            entry->textX = 0xA;
            entry->spriteX -= 5;
            break;
        case 7:
            entry->spriteId = 0xB8B;
            entry->scale = 0.75f;
            entry->spriteX -= 5;
            break;
        case 8:
            sumultiscore_setPlayerSprite(entry, i);
            break;
        }
    }
    arg0->entryIndex[type] = arg0->entryCount;
    arg0->entryCount++;
}

void sumultiscore_showPlayerEntry(Struct_sumultiscore *arg0, s32 playerIndex, s32 type, s32 arg3) {
    Struct_sumultiscore_Player *player = &arg0->player[playerIndex];
    Struct_sumultiscore_Entry *source = player->entry + arg0->entryIndex[type];
    Struct_sumultiscore_Entry *entry = player->entry + arg0->entryIndex[0];
    Struct_sumultiscore_Entry *previous;

    if (player->currentType != 0) {
        previous = player->entry + arg0->entryIndex[player->currentType];
        previous->visible = entry->visible;
    }
    player->currentType = type;
    entry->position = source->position;
    entry->scale = source->scale;
    entry->unk1C = arg3;
    entry->visible = source->visible;
    source->visible = 0;
    if (type == 3) {
        entry->spriteId = D_808014B0_sumultiscore[arg3];
        entry->unk4 = 0;
        entry->value = _badeathmatch_getCount(character_getPlayerState(playerIndex), arg3);
        entry->alpha = 0;
        entry->unk14 = 1.0f;
    }
}

void sumultiscore_updateBlinkEntry(Struct_sumultiscore *, s32, Struct_sumultiscore_Entry *);
void sumultiscore_updateHealth(Struct_sumultiscore *, s32, Struct_sumultiscore_Entry *);
void func_80800D54_sumultiscore(Struct_sumultiscore *, s32, Struct_sumultiscore_Entry *);
void sumultiscore_updateEggCount(Struct_sumultiscore *, s32, Struct_sumultiscore_Entry *);
void sumultiscore_updateVisibility(Struct_sumultiscore *, s32, Struct_sumultiscore_Entry *);
void func_80800E84_sumultiscore(Struct_sumultiscore *, s32, Struct_sumultiscore_Entry *);

void sumultiscore_update(Struct_sumultiscore *arg0) {
    s32 i;
    s32 j;
    f32 t;
    Struct_sumultiscore_Player *player;
    Struct_sumultiscore_Entry *entry;

    for (i = 0; i < arg0->playerCount; i++) {
        player = &arg0->player[i];
        for (j = 0; j < arg0->entryCount; j++) {
            entry = player->entry + j;
            if (0.0f != entry->unk18) {
                ml_timer_update(&entry->unk18, time_getDelta());
                t = entry->unk18;
                t = t - (s32)t;
                entry->alpha = (s32)(mlAbsF(func_800138D0(t * 720.0f)) * 255.99f);
            }
            switch (entry->type) {
            case 0:
                sumultiscore_updateBlinkEntry(arg0, i, entry);
                break;
            case 1:
                sumultiscore_updateHealth(arg0, i, entry);
                break;
            case 2:
                func_80800D54_sumultiscore(arg0, i, entry);
                break;
            case 3:
                sumultiscore_updateEggCount(arg0, i, entry);
                break;
            case 4:
                sumultiscore_updateVisibility(arg0, i, entry);
                break;
            case 5:
                func_80800E84_sumultiscore(arg0, i, entry);
                break;
            }
        }
    }
}

void sumultiscore_updateBlinkEntry(Struct_sumultiscore *arg0, s32 playerIndex, Struct_sumultiscore_Entry *entry) {
    s32 pad;
    s32 arg;
    s32 pad2;
    Struct_sumultiscore_Entry *source;
    f32 t;

    if (entry->visible != 0) {
        if (arg0->player[playerIndex].currentType == 3) {
            arg = entry->unk1C;
            entry->value = _badeathmatch_getCount(character_getPlayerState(playerIndex), arg);
        }
        if (ml_timer_update(&entry->unk14, time_getDelta())) {
            source = arg0->player[playerIndex].entry + arg0->entryIndex[arg0->player[playerIndex].currentType];
            source->visible = entry->visible;
            arg0->player[playerIndex].currentType = 0;
            entry->visible = 0;
        } else {
            t = entry->unk14;
            t = t - (s32)t;
            entry->alpha = (s32)(mlAbsF(func_80013970(t * 720.0f)) * 255.99f);
        }
    }
}

void sumultiscore_updateHealth(Struct_sumultiscore *arg0, s32 playerIndex, Struct_sumultiscore_Entry *entry) {
    entry->value = character_getCurrentHealth(playerIndex);
}

void func_80800D54_sumultiscore(Struct_sumultiscore *arg0, s32 playerIndex, Struct_sumultiscore_Entry *entry) {
}

void sumultiscore_updateEggCount(Struct_sumultiscore *arg0, s32 playerIndex, Struct_sumultiscore_Entry *entry) {
    s32 temp_v0 = _badeathmatch_getEggType(character_getPlayerState(playerIndex));

    entry->spriteId = D_808014B0_sumultiscore[temp_v0];
    entry->value = _badeathmatch_getCount(character_getPlayerState(playerIndex), temp_v0);
}

void sumultiscore_updateVisibility(Struct_sumultiscore *arg0, s32 playerIndex, Struct_sumultiscore_Entry *entry) {
    u8 alpha;

    if (entry->unk14 != 0.0f) {
        ml_timer_update(&entry->unk14, time_getDelta());
        if (entry->visible == 0) {
            entry->visible = 1;
            entry->alpha = 0;
            return;
        }
        entry->alpha = ml_min_i(entry->alpha + 0x20, 0xFF);
        return;
    }
    if (entry->visible != 0) {
        alpha = entry->alpha;
        if (alpha > 0x20) {
            entry->alpha = alpha - 0x20;
            return;
        }
        entry->visible = 0;
    }
}

void func_80800E84_sumultiscore(Struct_sumultiscore *arg0, s32 playerIndex, Struct_sumultiscore_Entry *entry) {
}

void sumultiscore_addValue(Struct_sumultiscore *arg0, s32 playerIndex, s32 type, s32 amount) {
    s32 index = arg0->entryIndex[type];

    amount += arg0->player[playerIndex].entry[index].value;
    sumultiscore_setValue(arg0, playerIndex, type, amount);
}

s16 sumultiscore_getValue(Struct_sumultiscore *arg0, s32 playerIndex, s32 type) {
    s32 index = arg0->entryIndex[type];

    return arg0->player[playerIndex].entry[index].value;
}

void sumultiscore_setValue(Struct_sumultiscore *arg0, s32 playerIndex, s32 type, s32 value) {
    Struct_sumultiscore_Player *player = &arg0->player[playerIndex];
    s32 index = arg0->entryIndex[type];

    player->entry[index].value = value;
    if (type == 4) {
        player->entry[index].unk14 = 1.0f;
    }
}

void sumultiscore_blinkEntry(Struct_sumultiscore *arg0, s32 playerIndex) {
    s32 index = arg0->entryIndex[5];

    arg0->player[playerIndex].entry[index].unk7 = 1;
}

void sumultiscore_setTimer(Struct_sumultiscore *arg0, s32 playerIndex, s32 type, f32 arg3) {
    s32 index = arg0->entryIndex[type];

    arg0->player[playerIndex].entry[index].unk18 = arg3;
}

void sumultiscore_drawEntries(Struct_sumultiscore *arg0, s32 arg1, s32 visible) {
    s32 i;
    s32 j;
    Struct_sumultiscore_Player *player;

    for (i = 0; i < arg0->playerCount; i++) {
        player = &arg0->player[i];
        for (j = 0; j < arg0->entryCount; j++) {
            if (player->entry[j].visible == visible) {
                sumultiscore_drawSprite(player->position, player->entry + j, arg1);
            }
        }
    }
    graphics_resetTextParams();
    graphics_setTextFont(3);
    graphics_setTextColors(0xFF, 0xFF, 0xFF);
    graphics_startTextDraw(arg1);
    for (i = 0; i < arg0->playerCount; i++) {
        player = &arg0->player[i];
        for (j = 0; j < arg0->entryCount; j++) {
            if (player->entry[j].visible == visible) {
                sumultiscore_drawValue(player->position, player->entry + j, i, arg1);
            }
        }
    }
    graphics_stopTextDraw(arg1);
}

void sumultiscore_drawSprite(Struct_sumultiscore_Position *arg0, Struct_sumultiscore_Entry *arg1, s32 arg2) {
    Struct_sumultiscore_Position *position = arg0;
    s32 x;
    s32 y;

    position += arg1->position;
    x = arg1->spriteX + position->x;
    y = arg1->spriteY + position->y;
    _fxdialog_setPosition(x, y);
    _fxdialog_setScale(arg1->scale);
    _fxdialog_drawIcon(arg2, arg1->spriteId, arg1->unk4, 0.0f, 0.0f, arg1->alpha, 0);
}

void sumultiscore_drawValue(Struct_sumultiscore_Position *arg0, Struct_sumultiscore_Entry *arg1, s32 player, s32 arg3) {
    char text[16];
    s32 x;
    s32 y;
    s32 alpha;
    Struct_sumultiscore_Position *position = arg0;

    position += arg1->position;

    x = arg1->textX + position->x;
    y = arg1->textY + position->y;
    if (arg1->type == 5) {
        alpha = (arg1->unk7 && main_getFrameCountBits(8)) ? arg1->alpha : arg1->alpha >> 1;
        graphics_setTextFont(0, alpha);
        graphics_setTextAlpha(alpha);
        graphics_setTextPrimColor(arg3);
        sprintf(text, "PLAYER %d", player + 1);
        graphics_drawString(arg3, x - 0x20, y - 0xC, text);
    }
    alpha = (u32)arg1->alpha * 0.667f;
    graphics_setTextFont(3, alpha);
    graphics_setTextAlpha(alpha);
    graphics_setTextPrimColor(arg3);
    sprintf(text, "%d", arg1->value);
    graphics_drawString(arg3, x, y, text);
}

void sumultiscore_setPlayerSprite(Struct_sumultiscore_Entry *arg0, s32 player) {
    switch (_gcstatusDll_getPlayerCharacter(player)) {
    default:
        arg0->spriteId = 0xB50; arg0->textX += 10;
        arg0->scale = 0.5f;
        break;
    case 2:
        arg0->spriteId = 0xBD9;
        arg0->scale = 0.6f;
        arg0->spriteX -= 5;
        break;
    case 3:
        arg0->spriteId = 0xBD0;
        arg0->scale = 0.6f;
        arg0->spriteX -= 5;
        break;
    case 4:
        arg0->spriteId = 0xBAB;
        arg0->scale = 0.7f;
        arg0->spriteX -= 7;
        break;
    case 5:
        arg0->spriteId = 0xBA2;
        arg0->scale = 0.6f;
        arg0->spriteX -= 6;
        break;
    }
}
