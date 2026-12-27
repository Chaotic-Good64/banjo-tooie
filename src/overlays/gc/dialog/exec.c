#include "gc/dialogexec.h"
#include "core1/1E2D890.h"
#include "core1/heap.h"
#include "core2/1E831D0.h"
#include "core2/1E99980.h"
#include "core2/1EC0300.h"
#include "core2/1EC8070.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED68A0.h"
#include "gc/audiolist.h"
#include "gc/zoombox.h"
#include "gl/dialog.h"

typedef struct {
    s16 cmd;
    u8 *str;
} Struct_gcdialogexec_String;

typedef struct {
    u8 unk0_6 : 2;
    u8 unk0_4 : 2;
    u8 pad0_0 : 4;
} Struct_gcdialogexec_11C;

typedef struct {
    s16 unk0;
    u16 unk2;
    f32 unk4[3];
    ActorMarker *unk10;
    s16 unk14;
    s32 unk18;
    s32 (*unk1C)(ActorMarker *, s32, s32);
    s32 (*unk20)(ActorMarker *, s32, s32);
    s32 (*unk24)(ActorMarker *, s32, s32);
    s32 unk28;
} Struct_gcdialogexec_Entry;

typedef struct {
    char unk0[0x100];
    u8 *unk100;
    Struct_gcdialogexec_String *unk104[2];
    u8 *unk10C[2];
    u8 unk114[2];
    u8 unk116[2];
    s16 unk118[2];
    Struct_gcdialogexec_11C unk11C[2];
    s32 unk120[2];
    s16 unk128[2];
    s32 unk12C;
    char unk130[0x28];
    s8 unk158;
    u16 unk15A;
    u32 unk15C_24 : 8;
    u32 unk15C_16 : 8;
    u32 unk15C_15 : 1;
    u32 unk15C_14 : 1;
    u32 unk15C_13 : 1;
    u32 unk15C_12 : 1;
    u32 unk15C_11 : 1;
    u32 unk15C_10 : 1;
    u32 unk15C_8 : 2;
    u32 unk15C_6 : 2;
    u32 unk15C_4 : 2;
    u32 unk15C_2 : 2;
    u32 unk15C_0 : 2;
    s32 unk160_24 : 8;
    u32 unk160_20 : 4;
    u32 unk160_16 : 4;
    s16 unk162;
    s16 unk164;
    s8 unk166;
    u8 unk167;
    ActorMarker *unk168;
    s32 unk16C;
    s32 (*unk170)(ActorMarker *, s32, s32);
    s32 (*unk174)(ActorMarker *, s32, s32);
    s32 (*unk178)(ActorMarker *, s32, s32);
    s32 unk17C;
    u8 unk180;
    Struct_gcdialogexec_Entry unk184[4];
} Struct_gcdialogexec;

void _gcdialogcamera_updateDialogCamera(Struct_gcdialogexec *, s32, s32);
void _gczoombox_setString(s32, char *);
void _gczoombox_entrypoint_9(s32);
void _gczoombox_entrypoint_10(s32);
void _gczoombox_requestTextScroll(s32);
void _gczoombox_requestTextScrollStop(s32);
void _gczoombox_cancelTextStopRequest(s32);
s32 _gczoombox_getStringLength(u8 *);
s32 _gczoombox_create(s32, s32, s32, s32, void (*)());
void _gczoombox_setTextTimingOptions(s32, f32, s32, s32, f32, s32, s32);
void _gczoombox_setSoundFalloffDisabled(s32, s32);
void _gczoombox_setLayout(s32, s32);
void _gczoombox_setHorizontalLayout(s32, s32, f32, f32, s32);
void _gczoombox_close(s32);
s32 _gczoombox_skip(s32);
void _gczoombox_setActorContext(s32, ActorMarker *, s16, s32);
s32 _gczoombox_transitionDialogType(s32, s16);
int _gczoombox_isInactive(s32);
void _gczoombox_setStrings(s32, s32, u8 **);
char *_gldbstring_load(char *, u32);
char *_gldbstring_getLine(char *, s16);
void _gldbstring_free(s32);
u8 *_gldialog_loadStringTable(s32);
void _gldialog_freeStringTable(s32);
void _subaddiedialog_sendDialogEnded(ActorMarker *, s32, s32);
void _subaddiedialog_sendDialogEvent(ActorMarker *, s32, s32);
s32 _subaddiedialog_sendDialogValue(ActorMarker *, s32, s32);
s32 _subaddiedialog_sendDialogChoice(ActorMarker *, s32, s32);
s32 controller_getComboFrames(s32, s32);
void controller_getFirstFaceButtons(s32, s32 *);
void controller_getFirstSideButtons(s32, s32 *);
void func_800C01D8();
void func_800C0890();
s32 gcdialogexec_insertNumberText(Struct_gcdialogexec *);
int ml_vec3f_is_zero(f32 *);
void string_copy(char *, char *);

extern f32 D_80802EA0_gcdialogexec[];

s32 gcdialogexec_isActorOwner(ActorMarker *arg0, s32 arg1) {
    return (arg1 == -1) ? 0 : (arg1 == arg0->unk12_1);
}

void gcdialogexec_freeZoomboxes(Struct_gcdialogexec *arg0) {
    s32 i;

    for (i = 0; i < 2; i++) {
        _gczoombox_free(arg0->unk120[i]);
        arg0->unk120[i] = 0;
    }
    if (arg0->unk12C != 0) {
        _gczoombox_free(arg0->unk12C);
        arg0->unk12C = 0;
    }
}

void gcdialogexec_freeStrings(Struct_gcdialogexec *arg0) {
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < arg0->unk114[i]; j++) {
            arg0->unk104[i][j].str = NULL;
        }
        arg0->unk114[i] = 0;
        heap_free(arg0->unk104[i]);
        arg0->unk104[i] = NULL;
    }
    if (arg0->unk162 != -1) {
        _gldialog_freeStringTable(arg0->unk162);
    }
    arg0->unk100 = NULL;
}

void gcdialogexec_reset(Struct_gcdialogexec *arg0) {
    gcdialogexec_freeStrings(arg0);
    if (!arg0->unk11C[0].unk0_6 && !arg0->unk11C[1].unk0_6) {
        gcdialogexec_freeZoomboxes(arg0);
    }
    arg0->unk162 = -1;
    arg0->unk15A = arg0->unk15C_16 = 0;
    arg0->unk168 = NULL;
    arg0->unk167 = 0;
    arg0->unk170 = NULL;
    arg0->unk174 = NULL;
    arg0->unk178 = NULL;
}

void gcdialogexec_notifyEnded(Struct_gcdialogexec *arg0) {
    arg0->unk164 = arg0->unk162;
    if (arg0->unk170 != NULL) {
        if (arg0->unk168 == NULL) {
            arg0->unk170(arg0->unk168, arg0->unk162, arg0->unk160_24);
        } else if (gcdialogexec_isActorOwner(arg0->unk168, arg0->unk16C)) {
            arg0->unk170(arg0->unk168, arg0->unk162, arg0->unk160_24);
        }
    }
    if ((arg0->unk168 != NULL) && gcdialogexec_isActorOwner(arg0->unk168, arg0->unk16C) && arg0->unk168->unk18_16) {
        _subaddiedialog_sendDialogEnded(arg0->unk168, arg0->unk162, arg0->unk160_24);
    }
    if ((arg0->unk15A & 8) && (!game_isDemoActive() || !arg0->unk15C_11) && func_800F6438(arg0->unk17C)) {
        character_setControlState(arg0->unk17C, 0);
    }
    func_800FECB8(0);
    gcdialogexec_reset(arg0);
}

s32 gcdialogexec_countPlaceholders(u8 *str) {
    u8 *p;
    s32 count = 0;
    u8 *new_var;
    s32 alt = _gldialog_isAlternateFont();

    new_var = str;
    for (p = new_var; *p != 0; p++) {
        if (*p == (alt ? 0xAE : 0x7E)) {
            count++;
            if (str) {
            }
        }
    }
    return count;
}

void gcdialogexec_insertText(u8 *dst, u8 *src, u8 *insert, s32 alt, s32 colored) {
    s32 j = 0;
    s32 i = 0;
    s32 k;

    for (k = 0; src[k] != 0; k++) {
        if (src[k] == (alt ? 0xAE : 0x7E)) {
            if (colored) {
                dst[i++] = 0xFD;
                dst[i++] = 0x68;
            }
            while (insert[j] != 0) {
                dst[i++] = insert[j];
                if (colored && !alt && insert[j] == ' ') {
                    dst[i++] = 0xFD;
                    dst[i++] = 0x68;
                }
                j++;
            }
            j++;
            if (colored) {
                dst[i++] = 0xFD;
                dst[i++] = 0x6C;
            }
        } else {
            dst[i++] = src[k];
        }
    }
    dst[i] = 0;
}

void gcdialogexec_notifyEvent(Struct_gcdialogexec *arg0, s32 arg1) {
    if (arg0->unk174 != NULL) {
        if (arg0->unk168 == NULL) {
            arg0->unk174(arg0->unk168, arg0->unk162, arg1);
        } else if (gcdialogexec_isActorOwner(arg0->unk168, arg0->unk16C)) {
            arg0->unk174(arg0->unk168, arg0->unk162, arg1);
        }
    }
    if ((arg0->unk168 != NULL) && gcdialogexec_isActorOwner(arg0->unk168, arg0->unk16C) && arg0->unk168->unk18_16) {
        _subaddiedialog_sendDialogEvent(arg0->unk168, arg0->unk162, arg1);
    }
}

void gcdialogexec_createMessageBox(Struct_gcdialogexec *arg0) {
    f32 scale;

    if (arg0->unk158 >= 0) {
        string_copy(arg0->unk130, _gldbstring_getLine(_gldbstring_load(NULL, 0x1865), arg0->unk158));
        _gldbstring_free(0x1865);
        arg0->unk12C = _gczoombox_create(0x72, 0x44, 2, 0, func_800C0890);
        scale = D_80802EA0_gcdialogexec[arg0->unk158];
        _gczoombox_setHorizontalLayout(arg0->unk12C, (304.0f - scale * 216.0f) * 0.5f, 1.0f, scale, 0);
        _gczoombox_setTextTimingOptions(arg0->unk12C, 100.0f, 0, 2, 0.1f, 0, 0);
        _gczoombox_setString(arg0->unk12C, arg0->unk130);
        _gczoombox_entrypoint_9(arg0->unk12C);
        _gczoombox_requestTextScroll(arg0->unk12C);
    }
}

s32 gcdialogexec_readCommand(Struct_gcdialogexec *arg0) {
    s32 i;

    arg0->unk118[arg0->unk15C_15] = (arg0->unk104[arg0->unk15C_15] + arg0->unk116[arg0->unk15C_15])->cmd;
    arg0->unk10C[arg0->unk15C_15] = (arg0->unk104[arg0->unk15C_15] + arg0->unk116[arg0->unk15C_15])->str;
    switch (arg0->unk118[arg0->unk15C_15]) {
        case -8:
            gcdialogexec_notifyEvent(arg0, *arg0->unk10C[arg0->unk15C_15]);
            arg0->unk116[arg0->unk15C_15]++;
            return 1;
        case -9:
            arg0->unk116[arg0->unk15C_15]++;
            return *arg0->unk10C[arg0->unk15C_15] + 1;
        case -2:
            arg0->unk158 = *arg0->unk10C[arg0->unk15C_15];
            arg0->unk116[arg0->unk15C_15]++;
            return 1;
        case -1:
            return 1;
    }
    if (arg0->unk120[arg0->unk15C_15] == 0 || _gczoombox_isInactive(arg0->unk120[arg0->unk15C_15]) || arg0->unk11C[arg0->unk15C_15].unk0_4) {
        arg0->unk15C_15 = (s32)arg0->unk15C_15 ^ 1;
        return 0;
    }
    switch (arg0->unk118[arg0->unk15C_15]) {
        case -11:
        case -10:
            do {
                arg0->unk116[arg0->unk15C_15]++;
                arg0->unk118[arg0->unk15C_15] = (arg0->unk104[arg0->unk15C_15] + arg0->unk116[arg0->unk15C_15])->cmd;
            } while (arg0->unk118[arg0->unk15C_15] == -10 || arg0->unk118[arg0->unk15C_15] == -11);
            return 1;
        case -4:
            arg0->unk11C[arg0->unk15C_15].unk0_6 = 1;
            arg0->unk11C[arg0->unk15C_15].unk0_4 = 1;
            arg0->unk15C_14 = TRUE;
            arg0->unk15C_15 = (s32)arg0->unk15C_15 ^ 1;
            return 0;
        case -5:
            arg0->unk11C[arg0->unk15C_15].unk0_6 = 0;
            arg0->unk11C[arg0->unk15C_15].unk0_4 = 1;
            arg0->unk15C_14 = TRUE;
            arg0->unk15C_15 = (s32)arg0->unk15C_15 ^ 1;
            return 0;
        case -7:
            for (i = arg0->unk116[arg0->unk15C_15]; arg0->unk104[arg0->unk15C_15][i].cmd < -5; i++) {
            }
            arg0->unk11C[arg0->unk15C_15].unk0_6 = 0;
            arg0->unk116[arg0->unk15C_15]++;
            arg0->unk15C_15 = (s32)arg0->unk15C_15 ^ 1;
            return 1;
        case -6:
            arg0->unk11C[arg0->unk15C_15].unk0_6 = 0;
            arg0->unk116[arg0->unk15C_15]++;
            arg0->unk15C_15 = (s32)arg0->unk15C_15 ^ 1;
            arg0->unk15C_14 = TRUE;
            return 1;
        default:
            arg0->unk116[arg0->unk15C_15]++;
            return 1;
    }
}

void gcdialogexec_updateState(Struct_gcdialogexec *arg0, s32 arg1) {
    s32 i;
    s32 temp;
    s32 state = 6;

    if (state) {
    }
    if (arg0->unk15C_24 == state && arg1 == state) {
        return;
    }
    switch (arg1) {
        case 1:
            for (i = 0; i < 2; i++) {
                if (arg0->unk120[i] != 0) {
                    if (!arg0->unk11C[i].unk0_6) {
                        _gczoombox_entrypoint_9(arg0->unk120[i]);
                    }
                    arg0->unk11C[i].unk0_6 = 0;
                }
            }
            arg0->unk158 = -1;
            break;
        case 5:
            for (i = 0; i < 2; i++) {
                if (arg0->unk120[i] != 0 && !arg0->unk11C[i].unk0_6) {
                    _gczoombox_requestTextScrollStop(arg0->unk120[i]);
                    _gczoombox_entrypoint_10(arg0->unk120[i]);
                }
            }
            if (arg0->unk12C != 0) {
                _gczoombox_requestTextScrollStop(arg0->unk12C);
                _gczoombox_entrypoint_10(arg0->unk12C);
            }
            break;
        case 6:
            temp = -1;
            arg0->unk15C_10 = TRUE;
            while ((state = gcdialogexec_readCommand(arg0))) {
                if (state >= 2) {
                    temp = state - 1;
                }
            }
            while ((state = gcdialogexec_readCommand(arg0))) {
                if (state >= 2) {
                    temp = state - 1;
                }
            }
            if (temp != -1 && !(arg0->unk15A & 0x200)) {
                _gcdialogcamera_updateDialogCamera(arg0, temp, 0);
            }
            arg0->unk15C_0 = 0;
            for (i = 0; i < 2; i++) {
                arg0->unk11C[i].unk0_6 = 0;
                if (arg0->unk120[i] != 0) {
                    arg0->unk15C_0 += (u8)_gczoombox_skip(arg0->unk120[i]);
                }
            }
            arg0->unk15C_10 = FALSE;
            break;
        case 7:
            gcdialogexec_notifyEnded(arg0);
            arg1 = 0;
            break;
        case 8:
            for (i = 0; i < 2; i++) {
                if (!arg0->unk11C[i].unk0_6) {
                    _gczoombox_free(arg0->unk120[i]);
                    arg0->unk120[i] = 0;
                }
            }
            gcdialogexec_notifyEnded(arg0);
            break;
        case 10:
            if (arg0->unk12C != 0) {
                _gczoombox_requestTextScrollStop(arg0->unk12C);
                _gczoombox_entrypoint_10(arg0->unk12C);
            }
            break;
        case 11:
            gcdialogexec_createMessageBox(arg0);
            break;
    }
    arg0->unk15C_24 = arg1;
}

void gcdialogexec_updatePages(Struct_gcdialogexec *arg0, s32 arg1, s32 arg2) {
    s32 temp;
    s32 temp2;

    switch (arg2) {
        case 1:
            arg0->unk15C_6++;
            break;
        case 3:
            gcdialogexec_updateState(arg0, 2);
            break;
        case 4:
            if (arg0->unk15C_24 == 6) {
                arg0->unk15C_0--;
                if (arg0->unk15C_0 == 0) {
                    temp = arg0->unk11C[0].unk0_6 ? 1 : 0;
                    temp2 = arg0->unk11C[1].unk0_6 ? 1 : 0;
                    gcdialogexec_updateState(arg0, (temp2 + temp) ? 8 : 5);
                }
                break;
            }
            temp = (arg0->unk11C[0].unk0_6 ? 1 : 0) + (arg0->unk11C[1].unk0_6 ? 1 : 0);
            if (temp > (s32)arg0->unk15C_4) {
                arg0->unk15C_4++;
                if (arg0->unk15C_4 + arg0->unk15C_2 == arg0->unk15C_16) {
                    gcdialogexec_updateState(arg0, 8);
                }
            }
            break;
        case 6:
            arg0->unk15C_2++;
            if (arg0->unk15C_2 == arg0->unk15C_16) {
                gcdialogexec_updateState(arg0, 7);
            }
            if (arg0->unk15C_4 + arg0->unk15C_2 == arg0->unk15C_16) {
                gcdialogexec_updateState(arg0, 8);
            }
            break;
    }
}

void gcdialogexec_updateMessage(Struct_gcdialogexec *arg0, s32 arg1, s32 arg2) {
    switch (arg2) {
        case 1:
            break;
        case 3:
            if (arg0->unk15C_24 == 11) {
                gcdialogexec_updateState(arg0, 4);
            }
            break;
        case 4:
            break;
        case 6:
            if (arg0->unk15C_24 == 10) {
                gcdialogexec_updateState(arg0, arg0->unk11C[arg0->unk15C_15].unk0_6 ? 8 : 2);
            }
            break;
    }
}

s32 gcdialogexec_getMessageBoxWidth(s32 arg0) {
    return arg0 ? 0x1C : 0xC8;
}

s32 func_80801020_gcdialogexec(s32 arg0) {
    return arg0 ? TRUE : FALSE;
}

void gcdialogexec_parseStrings(Struct_gcdialogexec *arg0, s32 arg1) {
    s32 i;
    s32 j;
    u8 *txt;
    s32 cmd;
    u8 ch;
    s32 len;

    txt = arg0->unk100 = _gldialog_loadStringTable(arg1);
    for (i = 0; i < 2; i++) {
        arg0->unk114[i] = *txt++;
        arg0->unk104[i] = heap_alloc(arg0->unk114[i] * sizeof(Struct_gcdialogexec_String));
        for (j = 0; j < arg0->unk114[i]; j++) {
            cmd = ch = *txt++;
            if (cmd > 0 && cmd < 0x20) {
                cmd = -cmd;
                if (ch == 3) {
                    cmd = *txt++ + 0x75;
                }
            } else {
                cmd = (ch >= 0x80) ? ch - 0x80 : ch;
            }
            if (cmd == 0x51 || cmd == 0x79) {
                cmd = arg0->unk167 - 0xC;
            }
            arg0->unk104[i][j].cmd = cmd;
            len = *txt++;
            arg0->unk104[i][j].str = txt;
            txt += len;
        }
    }
}

void gcdialogexec_configureZoomboxes(Struct_gcdialogexec *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (arg0->unk120[i] != 0) {
            _gczoombox_setTextTimingOptions(arg0->unk120[i], arg3, arg1, arg2, 0.4f, arg4, arg5);
        }
    }
}

void gcdialogexec_start(Struct_gcdialogexec *arg0, s32 arg1, s32 arg2, ActorMarker *arg3, s32 (*arg4)(ActorMarker *, s32, s32), s32 (*arg5)(ActorMarker *, s32, s32), s32 (*arg6)(ActorMarker *, s32, s32), s16 arg7) {
    s32 i;
    s32 j;
    s32 temp;

    arg0->unk167 = arg7;
    gcdialogexec_parseStrings(arg0, arg1);
    arg0->unk15C_16 = arg0->unk15C_2 = arg0->unk15C_6 = arg0->unk15C_0 = (u8)(arg0->unk15C_4 = 0);
    arg0->unk168 = arg3;
    arg0->unk170 = arg4;
    arg0->unk174 = arg5;
    arg0->unk178 = arg6;
    arg0->unk16C = (arg3 != NULL) ? (arg3->unk12_1 ? arg3->unk12_1 : -1) : -1;
    arg0->unk15C_8 = 0;
    for (i = 0; i < 2; i++) {
        j = 0;
        temp = arg0->unk104[i][0].cmd;
        while (arg0->unk104[i][j].cmd < -5 && j < arg0->unk114[i]) {
            j++;
        }
        arg0->unk118[i] = temp;
        arg0->unk10C[i] = arg0->unk104[i]->str;
        arg0->unk116[i] = 0;
        arg0->unk128[i] = gcdialogexec_getMessageBoxWidth(i);
        arg0->unk11C[i].unk0_4 = 0;
        if (arg0->unk104[i][j].cmd >= 0) {
            if (!arg0->unk11C[i].unk0_6) {
                if (arg0->unk104[i][j].cmd + 0xC != 0x29 && arg0->unk104[i][j].cmd + 0xC != 0x84) {
                    arg0->unk120[i] = _gczoombox_create(arg0->unk128[i], arg0->unk104[i][j].cmd + 0xC, 0, func_80801020_gcdialogexec(i), func_800C01D8);
                } else {
                    arg0->unk120[i] = _gczoombox_create(arg0->unk128[i], arg0->unk104[i][j].cmd + 0xC, 0, 1 - func_80801020_gcdialogexec(i), func_800C01D8);
                }
                if (arg2 & 0x100) {
                    _gczoombox_setSoundFalloffDisabled(arg0->unk120[i], 0);
                }
                if (arg2 & 0x400) {
                    _gczoombox_setLayout(arg0->unk120[i], 1);
                }
            } else {
                if (gcdialogexec_isActorOwner(arg0->unk168, arg0->unk16C)) {
                    _gczoombox_setActorContext(arg0->unk120[i], arg0->unk168, arg0->unk167, arg0->unk16C);
                }
                arg0->unk15C_6++;
            }
            arg0->unk15C_16++;
        } else if (arg0->unk104[i][j].cmd < -4) {
            if (arg0->unk11C[i].unk0_6) {
                _gczoombox_entrypoint_10(arg0->unk120[i]);
                arg0->unk15C_16++;
            } else {
                arg0->unk120[i] = 0;
            }
            arg0->unk11C[i].unk0_6 = 0;
        } else if (arg0->unk11C[i].unk0_6) {
            arg0->unk15C_16++;
            arg0->unk15C_6++;
        }
    }
    arg0->unk162 = arg1;
    arg0->unk15A = arg2;
    if (arg0->unk118[0] < 0) {
        arg0->unk15C_15 = 0;
    } else {
        arg0->unk15C_15 = 1;
    }
    arg0->unk15C_14 = TRUE;
    if (game_isDemoActive() && arg0->unk15C_11) {
        arg0->unk160_24 = 1;
    } else {
        arg0->unk160_24 = -1;
    }
    gcdialogexec_updateState(arg0, (game_isDemoActive() && arg0->unk15C_11) ? 6 : 1);
    gcdialogexec_configureZoomboxes(arg0, 5, 2, 0xF, arg2 & 2, arg2 & 0x80);
}

s32 gcdialogexec_startOrQueue(Struct_gcdialogexec *arg0, s32 arg1, s32 arg2, f32 *arg3, ActorMarker *arg4, s32 (*arg5)(ActorMarker *, s32, s32), s32 (*arg6)(ActorMarker *, s32, s32), s32 (*arg7)(ActorMarker *, s32, s32), s16 arg8) {
    s32 index;

    if (!func_800C0638()) {
        arg0->unk17C = character_getActiveIndex();
        gcdialogexec_start(arg0, arg1, arg2, arg4, arg5, arg6, arg7, arg8);
        if ((arg2 & 8) && (!game_isDemoActive() || !arg0->unk15C_11)) {
            if (arg3 != NULL) {
                character_setControlStateWithPosition(arg0->unk17C, (arg0->unk118[1] < 0) ? 1 : 3, arg3);
            } else {
                character_setControlState(arg0->unk17C, (arg0->unk118[1] < 0) ? 1 : 3);
            }
        }
        comusic_addSoundCategory(0);
        return 1;
    }
    if (arg2 & 0x20) {
        if (!(arg0->unk15A & 0x40)) {
            func_800C0658();
        } else {
            arg0->unk160_20 = 0;
            arg0->unk160_16 = 0;
        }
    }
    if ((arg2 & 4) || (arg2 & 0x20)) {
        index = arg0->unk160_16 + arg0->unk160_20;
        if (index >= 4) {
            index -= 4;
        }
        arg0->unk184[index].unk0 = arg1;
        arg0->unk184[index].unk2 = arg2;
        if (arg3 != NULL) {
            ml_vec3f_copy(arg0->unk184[index].unk4, arg3);
        } else {
            ml_vec3f_clear(arg0->unk184[index].unk4);
        }
        arg0->unk184[index].unk10 = arg4;
        arg0->unk184[index].unk14 = arg8;
        arg0->unk184[index].unk18 = (arg4 != NULL) ? (arg4->unk12_1 ? arg4->unk12_1 : -1) : -1;
        arg0->unk184[index].unk1C = arg5;
        arg0->unk184[index].unk20 = arg6;
        arg0->unk184[index].unk24 = arg7;
        arg0->unk184[index].unk28 = character_getActiveIndex();
        arg0->unk160_20++;
        if ((arg2 & 8) && (!game_isDemoActive() || !arg0->unk15C_11)) {
            if (!character_getControlState(arg0->unk184[index].unk28)) {
                if (arg3 != NULL) {
                    character_setControlStateWithPosition(arg0->unk184[index].unk28, 2, arg3);
                } else {
                    character_setControlState(arg0->unk184[index].unk28, 2);
                }
            } else {
                character_setControlState(arg0->unk184[index].unk28, character_getControlState(arg0->unk184[index].unk28));
            }
        }
        return 1;
    }
    return 0;
}

void gcdialogexec_startQueued(Struct_gcdialogexec *arg0) {
    Struct_gcdialogexec_Entry *entry;

    entry = &arg0->unk184[arg0->unk160_16];
    gcdialogexec_start(arg0, entry->unk0, entry->unk2, entry->unk10, entry->unk1C, entry->unk20, entry->unk24, entry->unk14);
    arg0->unk16C = entry->unk18;
    arg0->unk17C = entry->unk28;
    comusic_addSoundCategory(0);
    if ((entry->unk2 & 8) && (!game_isDemoActive() || !arg0->unk15C_11)) {
        if (func_800F6438(arg0->unk17C)) {
            character_setControlState(arg0->unk17C, 0);
        }
        if (ml_vec3f_is_zero(entry->unk4)) {
            if (func_800F6438(arg0->unk17C)) {
                character_setControlState(arg0->unk17C, (arg0->unk118[1] < 0) ? 1 : 3);
            }
        } else if (func_800F6438(arg0->unk17C)) {
            character_setControlStateWithPosition(arg0->unk17C, (arg0->unk118[1] < 0) ? 1 : 3, entry->unk4);
        }
    }
    arg0->unk160_16++;
    if ((s32)arg0->unk160_16 >= 4) {
        arg0->unk160_16 = (s32)arg0->unk160_16 - 4;
    }
    arg0->unk160_20--;
}

void gcdialogexec_updateQueued(Struct_gcdialogexec *arg0) {
    s32 i;

    arg0->unk11C[0].unk0_6 = 0;
    arg0->unk11C[1].unk0_6 = 0;
    if (func_800C0638()) {
        gcdialogexec_updateState(arg0, 6);
    } else if (arg0->unk15C_24 != 6) {
        arg0->unk15C_0 = 0;
        for (i = 0; i < 2; i++) {
            arg0->unk11C[i].unk0_6 = 0;
            if (arg0->unk120[i] != 0) {
                arg0->unk15C_0 += (u8)_gczoombox_skip(arg0->unk120[i]);
            }
        }
        if (arg0->unk15C_0) {
            arg0->unk15C_24 = 6;
        }
    }
    arg0->unk160_20 = 0;
    arg0->unk160_16 = 0;
}

s32 gcdialogexec_startItemDialog(Struct_gcdialogexec *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    gcdialogexec_startOrQueue(arg0, arg1 + 0xE06, 0x44, NULL, NULL, NULL, NULL, (s32 (*)(ActorMarker *, s32, s32))arg5, 0);
    gcdialogexec_configureZoomboxes(arg0, arg3, arg4, arg2, 0, 0);
    return 1;
}

void gcdialogexec_entrypoint_4(Struct_gcdialogexec *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    gcdialogexec_configureZoomboxes(arg0, arg1, arg2, arg3, arg4, arg5);
}

void gcdialogexec_entrypoint_5(Struct_gcdialogexec *arg0, s32 arg1, s32 arg2) {
    gcdialogexec_updatePages(arg0, arg1, arg2);
}

void gcdialogexec_entrypoint_6(Struct_gcdialogexec *arg0, s32 arg1) {
    gcdialogexec_updateState(arg0, arg1);
}

void gcdialogexec_entrypoint_7(Struct_gcdialogexec *arg0) {
    gcdialogexec_reset(arg0);
}

void gcdialogexec_showText(Struct_gcdialogexec *arg0) {
    gcdialogexec_updateState(arg0, 2);
}

void gcdialogexec_entrypoint_9(Struct_gcdialogexec *arg0, s32 arg1, s32 arg2) {
    gcdialogexec_updateMessage(arg0, arg1, arg2);
}

s32 gcdialogexec_insertCallbackText(Struct_gcdialogexec *arg0) {
    s32 result = -1;
    s32 colored;
    s32 colored2;

    if (arg0->unk178 != NULL) {
        colored = 1;
        if (arg0->unk168 == NULL) {
            result = arg0->unk178(arg0->unk168, arg0->unk162, arg0->unk116[arg0->unk15C_15]);
        } else if (gcdialogexec_isActorOwner(arg0->unk168, arg0->unk16C)) {
            result = arg0->unk178(arg0->unk168, arg0->unk162, arg0->unk116[arg0->unk15C_15]);
        }
        if (result < 0) {
            result = -1 - result;
            colored = 0;
        }
        if (result >= 0 && (arg0->unk104[arg0->unk15C_15] + arg0->unk116[arg0->unk15C_15] + result + 1)->cmd == -10) {
            gcdialogexec_insertText(arg0->unk0, (arg0->unk104[arg0->unk15C_15] + arg0->unk116[arg0->unk15C_15])->str, (arg0->unk104[arg0->unk15C_15] + arg0->unk116[arg0->unk15C_15] + result + 1)->str, _gldialog_isAlternateFont((arg0->unk104[arg0->unk15C_15] + arg0->unk116[arg0->unk15C_15])->str), colored);
        } else {
            result = -1;
        }
    }
    if (arg0->unk168 != NULL && gcdialogexec_isActorOwner(arg0->unk168, arg0->unk16C) && arg0->unk168->unk18_16) {
        colored2 = 1;
        result = _subaddiedialog_sendDialogValue(arg0->unk168, arg0->unk162, arg0->unk116[arg0->unk15C_15]);
        if (result < 0) {
            result = -1 - result;
            colored2 = 0;
        }
        if (result >= 0 && (arg0->unk104[arg0->unk15C_15] + arg0->unk116[arg0->unk15C_15] + result + 1)->cmd == -10) {
            gcdialogexec_insertText(arg0->unk0, (arg0->unk104[arg0->unk15C_15] + arg0->unk116[arg0->unk15C_15])->str, (arg0->unk104[arg0->unk15C_15] + arg0->unk116[arg0->unk15C_15] + result + 1)->str, _gldialog_isAlternateFont((arg0->unk104[arg0->unk15C_15] + arg0->unk116[arg0->unk15C_15])->str), colored2);
        } else {
            result = -1;
        }
    }
    return result;
}

// Fills in the numbers of the current line (one string after another in text) and prints the line.
s32 gcdialogexec_insertNumberText(Struct_gcdialogexec *arg0) {
    s32 i;
    char text[0x18];
    s32 pos;
    s32 count;
    s32 alt;
    s32 value = -1;

    count = gcdialogexec_countPlaceholders((arg0->unk104[arg0->unk15C_15] + arg0->unk116[arg0->unk15C_15])->str);
    alt = _gldialog_isAlternateFont((arg0->unk104[arg0->unk15C_15] + arg0->unk116[arg0->unk15C_15])->str);
    text[0] = 0;
    pos = 0;
    if (arg0->unk178 != NULL) {
        pos = 0;
        for (i = 0; i < count; i++) {
            if (arg0->unk168 == NULL) {
                value = arg0->unk178(arg0->unk168, arg0->unk162, arg0->unk15C_8++);
            } else if (gcdialogexec_isActorOwner(arg0->unk168, arg0->unk16C)) {
                value = arg0->unk178(arg0->unk168, arg0->unk162, arg0->unk15C_8++);
            }
            string_IToAPrefix(text + pos, value, 0, alt);
            while (text[pos] != 0) {
                pos++;
            }
            pos++;
            text[pos] = 0;
        }
    }
    if (arg0->unk168 != NULL && gcdialogexec_isActorOwner(arg0->unk168, arg0->unk16C)) {
        if (arg0->unk168->unk18_16) {
            text[0] = 0;
            pos = 0;
            for (value = 0; value < count; value++) {
                string_IToAPrefix(text + pos, _subaddiedialog_sendDialogValue(arg0->unk168, arg0->unk162, arg0->unk15C_8++), 0, alt);
                while (text[pos] != 0) {
                    pos++;
                }
                pos++;
                text[pos] = 0;
            }
        }
    }
    gcdialogexec_insertText(arg0->unk0, (arg0->unk104[arg0->unk15C_15] + arg0->unk116[arg0->unk15C_15])->str, text, _gldialog_isAlternateFont((arg0->unk104[arg0->unk15C_15] + arg0->unk116[arg0->unk15C_15])->str), 0);
    return 0;
}

void gcdialogexec_update(Struct_gcdialogexec *arg0) {
    s32 i;
    s32 j;
    s32 result;
    s32 face[6];
    s32 side[3];
    s32 handled;
    u8 *strings[8];

    result = -1;
    if (arg0->unk15A & 0x80) {
        controller_getFirstFaceButtons(0, face);
        controller_getFirstSideButtons(0, side);
    } else {
        controller_getFaceButtons(0, face);
        controller_getSideButtons(0, side);
    }
    switch (arg0->unk15C_24) {
        case 1:
            for (j = 0, i = 0; i < 2; i++) {
                if (arg0->unk120[i] == 0) {
                    j++;
                }
            }
            if (j == 2) {
                gcdialogexec_updateState(arg0, 7);
            } else if (arg0->unk15C_6 == arg0->unk15C_16) {
                arg0->unk15C_6 = 0;
                gcdialogexec_updateState(arg0, 2);
            }
            break;
        case 2:
            handled = FALSE;
            arg0->unk118[arg0->unk15C_15] = (arg0->unk104[arg0->unk15C_15] + arg0->unk116[arg0->unk15C_15])->cmd;
            arg0->unk10C[arg0->unk15C_15] = (arg0->unk104[arg0->unk15C_15] + arg0->unk116[arg0->unk15C_15])->str;
            switch (arg0->unk118[arg0->unk15C_15]) {
                case -8:
                    gcdialogexec_notifyEvent(arg0, *arg0->unk10C[arg0->unk15C_15]);
                    arg0->unk116[arg0->unk15C_15]++;
                    handled = TRUE;
                    break;
                case -9:
                    if (!(arg0->unk15A & 0x200)) {
                        _gcdialogcamera_updateDialogCamera(arg0, *arg0->unk10C[arg0->unk15C_15], 0);
                    }
                    arg0->unk116[arg0->unk15C_15]++;
                    handled = TRUE;
                    break;
                case -2:
                    arg0->unk158 = *arg0->unk10C[arg0->unk15C_15];
                    arg0->unk116[arg0->unk15C_15]++;
                    gcdialogexec_updateState(arg0, 11);
                    handled = TRUE;
                    break;
                case -1:
                    if (_subaddiedialog_sendDialogChoice(arg0->unk168, arg0->unk162, arg0->unk116[arg0->unk15C_15]) == 1U) {
                        gcdialogexec_updateState(arg0, 9);
                    }
                    arg0->unk116[arg0->unk15C_15]++;
                    handled = TRUE;
                    break;
            }
            if (handled) {
                break;
            }
            if (arg0->unk120[arg0->unk15C_15] == 0 || _gczoombox_isInactive(arg0->unk120[arg0->unk15C_15]) || arg0->unk11C[arg0->unk15C_15].unk0_4) {
                arg0->unk15C_15 = (s32)arg0->unk15C_15 ^ 1;
                break;
            }
            switch (arg0->unk118[arg0->unk15C_15]) {
                case -11:
                case -10:
                    do {
                        arg0->unk116[arg0->unk15C_15]++;
                        arg0->unk118[arg0->unk15C_15] = (arg0->unk104[arg0->unk15C_15] + arg0->unk116[arg0->unk15C_15])->cmd;
                    } while (arg0->unk118[arg0->unk15C_15] == -10 || arg0->unk118[arg0->unk15C_15] == -11);
                    break;
                case -4:
                    if (arg0->unk116[arg0->unk15C_15] == 0) {
                        arg0->unk15C_4++;
                    }
                    _gczoombox_requestTextScrollStop(arg0->unk120[arg0->unk15C_15]);
                    arg0->unk11C[arg0->unk15C_15].unk0_6 = 1;
                    arg0->unk11C[arg0->unk15C_15].unk0_4 = 1;
                    arg0->unk15C_15 = (s32)arg0->unk15C_15 ^ 1;
                    arg0->unk15C_14 = TRUE;
                    break;
                case -5:
                    _gczoombox_requestTextScrollStop(arg0->unk120[arg0->unk15C_15]);
                    _gczoombox_entrypoint_10(arg0->unk120[arg0->unk15C_15]);
                    arg0->unk11C[arg0->unk15C_15].unk0_6 = 0;
                    arg0->unk11C[arg0->unk15C_15].unk0_4 = 1;
                    arg0->unk15C_15 = (s32)arg0->unk15C_15 ^ 1;
                    arg0->unk15C_14 = TRUE;
                    break;
                case -7:
                    for (j = arg0->unk116[arg0->unk15C_15]; arg0->unk104[arg0->unk15C_15][j].cmd < -5; j++) {
                    }
                    if (arg0->unk104[arg0->unk15C_15][j].cmd >= 0) {
                        _gczoombox_transitionDialogType(arg0->unk120[arg0->unk15C_15], arg0->unk104[arg0->unk15C_15][j].cmd + 0xC);
                    }
                    if (arg0->unk116[arg0->unk15C_15]) {
                        _gczoombox_requestTextScrollStop(arg0->unk120[arg0->unk15C_15]);
                    }
                    if (!arg0->unk116[arg0->unk15C_15] && arg0->unk11C[arg0->unk15C_15].unk0_6 == 2) {
                        _gczoombox_requestTextScrollStop(arg0->unk120[arg0->unk15C_15]);
                    }
                    arg0->unk11C[arg0->unk15C_15].unk0_6 = 0;
                    arg0->unk116[arg0->unk15C_15]++;
                    arg0->unk15C_15 = (s32)arg0->unk15C_15 ^ 1;
                    arg0->unk15C_14 = TRUE;
                    break;
                case -6:
                    _gczoombox_requestTextScrollStop(arg0->unk120[arg0->unk15C_15]);
                    arg0->unk11C[arg0->unk15C_15].unk0_6 = 0;
                    arg0->unk116[arg0->unk15C_15]++;
                    arg0->unk15C_15 = (s32)arg0->unk15C_15 ^ 1;
                    arg0->unk15C_14 = TRUE;
                    break;
                default:
                    if ((arg0->unk104[arg0->unk15C_15] + arg0->unk116[arg0->unk15C_15] + 1)->cmd == -10) {
                        result = gcdialogexec_insertCallbackText(arg0);
                    } else if ((arg0->unk104[arg0->unk15C_15] + arg0->unk116[arg0->unk15C_15] + 1)->cmd == -11) {
                        result = gcdialogexec_insertNumberText(arg0);
                    }
                    if (!_gczoombox_getStringLength((arg0->unk104[arg0->unk15C_15] + arg0->unk116[arg0->unk15C_15])->str)) {
                        arg0->unk116[arg0->unk15C_15]++;
                    } else {
                        if (gcdialogexec_isActorOwner(arg0->unk168, arg0->unk16C)) {
                            _gczoombox_setActorContext(arg0->unk120[arg0->unk15C_15], arg0->unk168, arg0->unk167, arg0->unk16C);
                        }
                        if (result == -1) {
                            if (_gczoombox_transitionDialogType(arg0->unk120[arg0->unk15C_15], arg0->unk118[arg0->unk15C_15] + 0xC)) {
                                _gczoombox_requestTextScrollStop(arg0->unk120[arg0->unk15C_15]);
                                arg0->unk15C_14 = TRUE;
                            } else {
                                _gczoombox_cancelTextStopRequest(arg0->unk120[arg0->unk15C_15]);
                            }
                        }
                        if (arg0->unk15C_14) {
                            _gczoombox_requestTextScroll(arg0->unk120[arg0->unk15C_15]);
                            arg0->unk15C_14 = FALSE;
                        }
                        if (result == -1) {
                            for (j = arg0->unk116[arg0->unk15C_15]; (arg0->unk104[arg0->unk15C_15] + j)->cmd == arg0->unk118[arg0->unk15C_15] && j - arg0->unk116[arg0->unk15C_15] < 8 && (arg0->unk104[arg0->unk15C_15] + j + 1)->cmd != -11 && (arg0->unk104[arg0->unk15C_15] + j + 1)->cmd != -10; j++) {
                                strings[j - arg0->unk116[arg0->unk15C_15]] = (arg0->unk104[arg0->unk15C_15] + j)->str;
                            }
                            _gczoombox_close(arg0->unk120[arg0->unk15C_15]);
                            _gczoombox_setStrings(arg0->unk120[arg0->unk15C_15], j - arg0->unk116[arg0->unk15C_15], strings);
                            arg0->unk116[arg0->unk15C_15] = j;
                        } else {
                            _gczoombox_close(arg0->unk120[arg0->unk15C_15]);
                            _gczoombox_setString(arg0->unk120[arg0->unk15C_15], arg0->unk0);
                            arg0->unk116[arg0->unk15C_15]++;
                        }
                        gcdialogexec_updateState(arg0, 3);
                    }
                    break;
            }
            break;
        case 3:
            if ((arg0->unk15A & 1) && face[1] == 1U) {
                gcdialogexec_updateState(arg0, 6);
                break;
            }
            if (arg0->unk15A & 0x40) {
                break;
            }
            if (((arg0->unk15A & 0x80) ? controller_getComboFrames(0, 1) : controller_getComboFrames(0, 0)) ^ 1) {
                break;
            }
            gcdialogexec_updateState(arg0, 6);
            break;
        case 4:
            if (face[0] == 1) {
                arg0->unk160_24 = 1;
                _gcaudiolist_play(6);
            } else if (face[1] == 1) {
                arg0->unk160_24 = 0;
                _gcaudiolist_play(7);
            }
            if (arg0->unk160_24 != -1) {
                gcdialogexec_updateState(arg0, 10);
            }
            break;
        case 7:
            gcdialogexec_updateState(arg0, 0);
            break;
    }
}

