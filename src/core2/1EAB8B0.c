#include "common.h"
#include "memory.h"
#include "core2/1EB3750.h"
#include "core2/1EAD060.h"

s16 D_8012B260[23];
s16 D_8012B290[23];

s16 *func_800D1FC0(arg0)
    s32 arg0;
{
    s16 *ret;

    arg0 -= 0x80;
    if (game_isReplayMinigame()) {
        ret = (s16 *)D_8012B290 + arg0;
    } else {
        ret = (s16 *)D_8012B260 + arg0;
    }
    return ret;
}

void multiChar_resetScores(void) {
    s32 i;
    for (i = 0; i < 23; i++) {
        D_8012B260[i] = 0;
    }
}

s32 func_800D2054(s32 mode, s32 index, s32 score) {
    s32 result;
    s16 *best;
    s32 diff;

    best = func_800D1FC0(index);
    if (*best == 0) {
        result = 1;
    } else {
        switch (mode) {
            case 0:
                diff = score - *best;
                break;
            case 1:
                diff = *best - score;
                break;
        }
        result = (diff <= 0) ? ((diff != 0) ? -1 : 0) : 1;
    }
    if (result == 1) {
        if (game_isReplayMinigame()) {
            flag_setValueTrue(FLAG5_D54_IF_GLOBALFLAGS_CHANGED);
        }
        *best = score;
    }
    return result;
}

s16 *func_800D1FC0();                               /* extern */

s16 func_800D211C(void) {
    return *func_800D1FC0();
}

s32 multiChar_getDataSize() 
{
    return 0x2E;
}

void multiChar_loadScores(void *arg0, u32 arg1) {
    u32 var_v1;

    var_v1 = arg1 >> 1;
    if ((s32) var_v1 >= 0x18) {
        var_v1 = 0x17;
    }
    rare_memcpy(D_8012B260, arg0, var_v1 * 2);
}

void multiChar_saveScores(void *dst) {
    rare_memcpy(dst, D_8012B260, 0x2E);
}

void multiChar_getSaveData(s32 *size, u8 **data) {
    *size = 0x2E;
    *data = D_8012B290;
}
