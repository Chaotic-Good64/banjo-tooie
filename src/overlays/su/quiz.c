#include "su/quiz.h"

typedef struct {
    s32 unk0;
    f32 unk4;
    s32 unk8;
} Struct_suquiz_28;

typedef struct {
    f32 unk0[3];
    f32 unkC[3];
    f32 unk18;
    f32 unk1C;
    f32 timeLeft;
    u8 unk24;
    u8 unk25;
    s8 unk26;
    s8 unk27;
    s8 unk28;
    s8 unk29;
    s8 unk2A[7];
    u8 unk31[2];
    s16 unk34;
} Struct_suquiz;
typedef struct {
    f32 timeLimit;
    f32 unk4;
} Struct_suquiz_difficulty;
typedef struct {
    s32 unk0[4];
} Struct_suquiz_players;

extern Struct_suquiz *D_80127614;

void ml_vec3f_copy(f32 *, f32 *);
f32 time_getUnclampedDelta(void);
s32 game_isMultiplayer();
s32 _gcstatusDll_getTimeLimitMinutes(void);
void hud_setItemValue(u32, u32, u32);
s32 rand_iBounded(s32, s32);
int func_800DB9B0(void);
f32 rand_f(void);
f32 rand_fBounded(f32, f32);
s32 rand_percentChance(f32);
s32 _gcstatusDll_getPlayerCount(void);
void gcsfx_playPacked(u32);

s32 suquiz_getQuestionDifficulty(s32 arg0);
f32 suquiz_getChance(s32 arg0, s32 arg1, s32 arg2);
f32 suquiz_getCorrectChance(s32 arg0, s32 arg1, s32 arg2);
s32 suquiz_isConfirmPressed(s32 index);
s32 suquiz_getQuizProgress(void);
s8 suquiz_getPlayerController(s32 arg0);
s32 suquiz_isPlayerEligible(s32 arg0);
void suquiz_setPlayerController(s32 index, s32 value);
void suquiz_playSound(s32 arg0, s32 arg1, f32 *arg2);

Struct_suquiz_difficulty D_80800F70_suquiz[4] = {
    { 180.0f, 0.33f },
    { 180.0f, 0.33f },
    { 180.0f, 0.0f },
    { 0.0f, 0.33f },
};

f32 D_80800F90_suquiz[4][6][2] = {
    { { 3.0f, 5.0f }, { 2.0f, 3.0f }, { 2.0f, 6.0f }, { -1.0f, 6.0f }, { 2.0f, 6.0f }, { -1.0f, 6.0f } },
    { { 3.0f, 5.0f }, { 2.0f, 3.0f }, { 2.0f, 6.0f }, { -1.0f, 6.0f }, { 1.5f, 6.0f }, { -1.0f, 6.0f } },
    { { 2.0f, 5.0f }, { 2.0f, 3.0f }, { 2.0f, 6.0f }, { -1.0f, 6.0f }, { 1.0f, 6.0f }, { -1.0f, 6.0f } },
    { { 2.0f, 5.0f }, { 2.0f, 3.0f }, { 2.0f, 6.0f }, { -1.0f, 6.0f }, { 1.0f, 6.0f }, { -1.0f, 6.0f } },
};

f32 D_80801050_suquiz[6][3][2] = {
    { { 0.1f, 0.9f }, { 0.2f, 0.9f }, { 0.25f, 0.9f } },
    { { 0.4f, 0.8f }, { 0.6f, 0.8f }, { 0.7f, 0.8f } },
    { { 0.4f, 0.8f }, { 0.6f, 0.8f }, { 0.7f, 0.8f } },
    { { 0.0f, 0.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f } },
    { { 0.5f, 0.9f }, { 0.7f, 0.9f }, { 0.8f, 0.9f } },
    { { 0.0f, 0.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f } },
};

Struct_suquiz_players D_808010E0_suquiz = { { -1, -1, -1, -1 } };

u8 D_808010F0_suquiz[12] = {
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0,
};

Struct_suquiz_28 D_808010FC_suquiz[7][4] = {
    { { 0x620, 1.0f, 0x7D00 }, { 0x650, 1.0f, 0x7D00 }, { 0x652, 1.0f, 0x7D00 }, { 0x681, 1.0f, 0x7D00 } },
    { { 0x621, 1.0f, 0x7D00 }, { 0x64E, 1.0f, 0x7D00 }, { 0x64F, 1.0f, 0x7D00 }, { 0x680, 1.0f, 0x7D00 } },
    { { 0x622, 1.0f, 0x7D00 }, { 1002, 1.0f, 0x7D00 }, { 1003, 1.0f, 0x7D00 }, { 0x427, 1.0f, 0x7D00 } },
    { { 0x620, 1.0f, 0x7D00 }, { 0x5A2, 1.0f, 0x7D00 }, { 0x5A4, 1.0f, 0x7D00 }, { 0x50F, 1.0f, 0x7D00 } },
    { { 0x621, 1.0f, 0x7D00 }, { 0x68F, 1.0f, 0x7D00 }, { 0x68C, 1.0f, 0x7D00 }, { 0x683, 1.0f, 0x7D00 } },
    { { 0x659, 1.0f, 0x7D00 }, { 1002, 1.0f, 0x7D00 }, { 1003, 1.0f, 0x7D00 }, { 0x427, 1.0f, 0x7D00 } },
    { { 0x622, 1.0f, 0x7D00 }, { 0x654, 1.0f, 0x7D00 }, { 0x655, 1.0f, 0x7D00 }, { 0x67F, 1.0f, 0x7D00 } },
};

s32 suquiz_getQuestionDifficulty(s32 arg0) {
    switch (arg0) {
        case 0:
        case 1:
            return suquiz_getQuizProgress() == 0 ? D_80127614->unk31[arg0] : 2;
        case 3:
        case 4:
        case 5:
        case 6:
            return 1;
        case 2:
        default:
            return 0;
    }
}

f32 suquiz_getChance(s32 arg0, s32 arg1, s32 arg2) {
    return D_80801050_suquiz[arg1][arg2][0];
}

f32 suquiz_getCorrectChance(s32 arg0, s32 arg1, s32 arg2) {
    return D_80801050_suquiz[arg1][arg2][1];
}

s32 suquiz_isConfirmPressed(s32 index) {
    s32 buttons[6];

    controller_getFaceButtons(index, buttons);
    return buttons[1] == 1;
}

void suquiz_initPlayerControllers(void) {
    flag_setValueTrue(FLAG2_6B6_UNK);
    if (D_80127614 == NULL) {
        D_80127614 = heap_alloc(sizeof(Struct_suquiz));
    }
    rare_memset(D_80127614, 0, sizeof(Struct_suquiz));
    if (game_isMultiplayer()) {
        suquiz_setPlayerController(3, 0);
        suquiz_setPlayerController(4, 1);
        suquiz_setPlayerController(5, _gcstatusDll_getPlayerCount() < 3 ? -1 : 2);
        suquiz_setPlayerController(6, _gcstatusDll_getPlayerCount() < 4 ? -1 : 3);
    } else {
        suquiz_setPlayerController(0, -1);
        suquiz_setPlayerController(1, -1);
        suquiz_setPlayerController(2, 0);
        if (rand_percentChance(0.5f)) {
            D_80127614->unk31[0] = 0;
        } else {
            D_80127614->unk31[0] = 1;
        }
        if (D_80127614->unk31[0] == 0) {
            D_80127614->unk31[1] = 1;
        } else {
            D_80127614->unk31[1] = 0;
        }
    }
}

void suquiz_update(void) {
    f32 delta = time_getUnclampedDelta();
    s32 count = 0;
    s32 start;
    s32 last;
    s32 i;
    Struct_suquiz_players players = D_808010E0_suquiz;

    if (D_80127614 != NULL) {
        i = D_80127614->unk24;
        if (game_isMultiplayer()) {
            i = i && _gcstatusDll_getTimeLimitMinutes() > 0.0f;
        }
        if (i) {
            D_80127614->timeLeft -= delta;
            if (D_80127614->timeLeft <= 0.0f) {
                gcsfx_playPacked(0x7FFFFE90);
                D_80127614->unk24 = 0;
            }
            hud_setItemValue(0x117, (s32)D_80127614->timeLeft, 0);
        }
        D_80127614->unk1C += delta;
        if (D_80127614->unk28 == -1) {
            if (game_isMultiplayer()) {
                start = 3;
                last = 6;
            } else {
                start = 0;
                last = 2;
            }
            for (i = start; i <= last; i++) {
                if (i == D_80127614->unk29) {
                    continue;
                }
                if (suquiz_isPlayerEligible(i) && suquiz_isConfirmPressed(suquiz_getPlayerController(i))) {
                    players.unk0[count] = i;
                    count++;
                }
            }
            if (count != 0) {
                D_80127614->unk28 = players.unk0[rand_iBounded(0, count)];
            }
            if (D_80127614->unk28 == -1 && D_80127614->unk18 <= D_80127614->unk1C) {
                D_80127614->unk28 = D_80127614->unk26;
            }
            if (func_800DB9B0() && D_80127614->unk28 != -1) {
                suquiz_playSound(0, D_80127614->unk28, NULL);
            }
        }
    }
}

void suquiz_free(void) {
    if (D_80127614 != NULL) {
        flag_setValueFalse(FLAG2_6B6_UNK);
        heap_free(D_80127614);
        D_80127614 = NULL;
    }
}

s32 suquiz_getQuizState(void) {
    if (flag_getValue(FLAG_441_UNK)) {
        return 4;
    }
    if (flag_getValue(FLAG2_6E3_UNK)) {
        flag_setValueFalse(FLAG2_6E3_UNK);
        flag_setValueFalse(FLAG2_6EB_UNK);
        return 5;
    }
    switch (flag_getMultipleValue(FLAG_442_UNK, 3)) {
        case 0:
            return 0;
        case 1:
            return 1;
        case 2:
            return 2;
        case 3:
            return 3;
        case 4:
            return 6;
        default:
            return 0;
    }
}

s32 suquiz_getQuizProgress(void) {
    s32 temp_v0;

    temp_v0 = flag_getMultipleValue(FLAG_442_UNK, 3);
    switch (temp_v0) {                              /* irregular */
    case 2:
        return 1;
    case 3:
        return 2;
    case 4:
        return 3;
    default:
        return 0;
    }
}

s32 suquiz_isPlayerSelected(void) {
    if (flag_getValue(FLAG2_6B6_UNK) != 0) {
        return D_80127614->unk28 + 1 != 0;
    }
    return 0;
}

s8 suquiz_getSelectedPlayer(void) {
    if (flag_getValue(FLAG2_6B6_UNK) != 0) {
        return D_80127614->unk28;
    }
    return -1;
}

u8 suquiz_entrypoint_7(void) {
    if (flag_getValue(FLAG2_6B6_UNK) != 0) {
        return D_80127614->unk25;
    }
    return 6;
}

f32 suquiz_getTimerValue(s32 arg0) {
    return D_80800F90_suquiz[suquiz_getQuizProgress()][arg0][1];
}

s32 suquiz_isPlayerOut(s32 arg0) {
    switch (arg0) {
        case 1:
            return flag_getValue(FLAG_582_UNK);
        case 0:
            return flag_getValue(FLAG_583_UNK);
        default:
            return 0;
    }
}

s8 suquiz_getPlayerController(s32 arg0) {
    if (flag_getValue(FLAG2_6B6_UNK) != 0) {
        return D_80127614->unk2A[arg0];
    }
    return 0;
}

s32 suquiz_isPlayerEligible(s32 arg0) {
    if (flag_getValue(FLAG2_6B6_UNK) != 0) {
        return (suquiz_getPlayerController(arg0) + 1) != 0;
    }
    return 0;
}

s32 suquiz_shouldUseQuestionVariant(void) {
    return rand_percentChance(D_80800F70_suquiz[suquiz_getQuizProgress()].unk4);
}

void suquiz_getPosition(f32 *arg0) {
    ml_vec3f_copy(arg0, D_80127614->unk0);
}

void suquiz_getRotation(f32 *arg0) {
    ml_vec3f_copy(arg0, D_80127614->unkC);
}

s8 suquiz_isComputerAnswerCorrect(s32 arg0) {
    if (flag_getValue(FLAG2_6B6_UNK) != 0) {
        return D_80127614->unk27;
    }
    return 0;
}

s32 suquiz_isTimeExpired(void) {
    if (flag_getValue(FLAG2_6B6_UNK)) {
        return D_80127614->timeLeft <= 0.0f;
    }
    return 1;
}

s32 suquiz_isCutsceneActive()
{
    return flag_getValue(FLAG2_6E3_UNK);
}

void suquiz_setQuizState(u32 arg0) {
    switch (arg0) {
    case 0:
        flag_setValueFalse(FLAG_441_UNK);
        flag_setMultipleValue(FLAG_442_UNK, 0, 3);
        return;
    case 1:
        flag_setValueFalse(FLAG_441_UNK);
        flag_setMultipleValue(FLAG_442_UNK, 1, 3);
        _gcfrontend_markEntryComplete(0x74);
        return;
    case 2:
        flag_setValueFalse(FLAG_441_UNK);
        flag_setMultipleValue(FLAG_442_UNK, 2, 3);
        _gcfrontend_markEntryComplete(0x75);
        return;
    case 3:
        flag_setValueFalse(FLAG_441_UNK);
        flag_setMultipleValue(FLAG_442_UNK, 3, 3);
        _gcfrontend_markEntryComplete(0x76);
        return;
    case 4:
        flag_setValueTrue(FLAG_441_UNK);
        flag_setMultipleValue(FLAG_442_UNK, 4, 3);
        _gcfrontend_markEntryComplete(0x84);
        /* fallthrough */
    default:
        return;
    }
}

void suquiz_chooseQuestion(s32 arg0) {
    s32 i;
    s32 start;
    s32 last;
    s32 difficulty;
    f32 chance;
    f32 time;
    f32 roll;
    f32 correct;

    switch (arg0) {
        case 0:
        case 2:
            D_80127614->unk26 = -1;
            D_80127614->unk28 = -1;
            D_80127614->unk29 = -1;
            break;
        case 1:
            D_80127614->unk26 = -1;
            break;
        case 4:
            D_80127614->unk29 = D_80127614->unk28;
            D_80127614->unk26 = -1;
            D_80127614->unk28 = -1;
            break;
        case 3:
        case 5:
            break;
    }
    switch (arg0) {
    case 0: case 1: case 2: case 4:
        if (game_isMultiplayer()) {
            start = 3;
            last = 6;
        } else {
            start = 0;
            last = 2;
        }
        for (i = start; i <= last; i++) {
            if (i != D_80127614->unk29 && !suquiz_isPlayerOut(i) && !suquiz_isPlayerEligible(i)) {
                difficulty = suquiz_getQuestionDifficulty(i);
                chance = suquiz_getChance(i, arg0, difficulty);
                if (rand_f() <= chance) {
                    time = rand_fBounded(D_80800F90_suquiz[suquiz_getQuizProgress()][arg0][0], D_80800F90_suquiz[suquiz_getQuizProgress()][arg0][1] - 0.4f);
                    correct = suquiz_getCorrectChance(i, arg0, difficulty);
                    roll = rand_f();
                    D_80127614->unk26 = i;
                    D_80127614->unk18 = time;
                    D_80127614->unk27 = roll <= correct;
                    break;
                }
            }
        }
        break;
    }
    D_80127614->unk1C = 0.0f;
    D_80127614->unk25 = arg0;
}

void suquiz_setPlayerOut(s32 arg0) {
    if (arg0 != 0) {
        if (arg0 == 1) {
            flag_setValueTrue(FLAG_582_UNK);
        }
    } else {
        flag_setValueTrue(FLAG_583_UNK);
    }
}

void suquiz_setPlayerController(s32 index, s32 value) {
    D_80127614->unk2A[index] = value;
}

void suquiz_setPositionRotation(f32 *arg0, f32 *arg1) {
    ml_vec3f_copy(D_80127614->unk0, arg0);
    ml_vec3f_copy(D_80127614->unkC, arg1);
}

void suquiz_startTimer(void) {
    if (game_isMultiplayer()) {
        D_80127614->timeLeft = _gcstatusDll_getTimeLimitMinutes() * 60.0f;
    } else {
        D_80127614->timeLeft = D_80800F70_suquiz[suquiz_getQuizProgress()].timeLimit;
    }
    D_80127614->unk24 = 1;
}

void suquiz_startCutscene(s32 arg0, s32 value) {
    D_80127614->unk34 = value;
    flag_setValueTrue(FLAG2_6E3_UNK);
    flag_setValueFalse(FLAG2_6EB_UNK);
    _glcutDll_startCutscene(arg0, 0x8A);
}

void suquiz_endCutscene(void) {
    if (flag_getValue(FLAG2_6EB_UNK) == 0) {
        _glcutDll_finishMapTransition();
        flag_setValueTrue(FLAG2_6EB_UNK);
    }
}

s16 suquiz_getCameraNode(void) {
    return D_80127614->unk34;
}

void suquiz_spawnActor(void) {
    actor_spawnWithYaw_f32(0x217, D_808010F0_suquiz, 0);
}

void suquiz_playSound(s32 arg0, s32 arg1, f32 *arg2) {
    Struct_suquiz_28 *entry = &D_808010FC_suquiz[arg1][arg0];

    gcsfx_playPacked((((u32)(entry->unk4 * 1023.0f) & 0x7FF) << 21) + ((entry->unk0 & 0x7FF) + (((entry->unk8 >> 5) & 0x3FF) << 11)));
}
