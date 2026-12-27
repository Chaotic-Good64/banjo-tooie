#include "su/dialog.h"

typedef struct {
    s16 key;
    s16 value;
} DialogPair_sudialog;

s32 sudialog_findProgressIndex(DialogPair_sudialog *arg0, s32 arg1) {
    s32 i;
    for (i = 0; arg0[i].key >= 0; i++) {
        if (arg1 == arg0[i].key) {
            return i;
        }
    }
    return -1;
}

extern DialogPair_sudialog D_808000E0_sudialog[];

s32 sudialog_showProgressDialog(s32 progressFlag, s32 dialogMask) {
    s32 index;

    if (flag_getValue(progressFlag) != 0) {
        return FALSE;
    }

    index = sudialog_findProgressIndex(D_808000E0_sudialog, progressFlag);
    if (index != -1) {
        if (func_800C05B8(D_808000E0_sudialog[index].value, dialogMask, 0, 0, 0, 0, 0) != 0) {
            flag_setValueTrue(progressFlag);
        }
        return flag_getValue(progressFlag);
    }
    return FALSE;
}
