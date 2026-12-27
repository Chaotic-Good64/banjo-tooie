#include "gl/globalsettings.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_glglobalsettings_560;

void heap_free(void *);
s32 _glgamestore_readSettings(s32, s32);
s32 _glglobaldata_clearBuffer(s32);
void video_setScreenOffset(s32, s32);
void audioMgr_setFxMode(s16);
void audioMgr_setFxBusMode(s32, s16);

void glglobalsettings_apply(void);
s32 glglobalsettings_alloc();
s32 glglobalsettings_loadSlot(s32 arg0, s32 arg1);
void glglobalsettings_clearOtherSlot(s32 arg0);
s32 glglobalsettings_findSaveSlot(s32 *arg0);
s32 glglobalsettings_retrySave(s32 arg0, s32 arg1);
s32 settings_isWideScreenEnabled();
void glglobalsettings_setWidescreen(s32 arg0);
void glglobalsettings_getScreenOffset(s32 *arg0, s32 *arg1);
void glglobalsettings_setScreenOffset(s32 arg0, s32 arg1);
s32 glglobalsettings_getSpeakerMode(void);
void glglobalsettings_setSpeakerMode(s32 arg0);

Struct_glglobalsettings_560 D_80800560_glglobalsettings[4] = {
    { 1, 4 },
    { 2, 4 },
    { 3, 4 },
    { 4, 4 },
};

void glglobalsettings_reset(void) {
    glglobalsettings_setWidescreen(0);
    glglobalsettings_setScreenOffset(0, 0);
    glglobalsettings_setSpeakerMode(1);
}

void glglobalsettings_apply(void) {
    s32 value1;
    s32 value2;
    glglobalsettings_setWidescreen(settings_isWideScreenEnabled());
    glglobalsettings_setSpeakerMode(glglobalsettings_getSpeakerMode());
    glglobalsettings_getScreenOffset(&value1, &value2);
    glglobalsettings_setScreenOffset(value1, value2);
}

s32 glglobalsettings_alloc()
{
    return heap_alloc(0x80);
}

s32 glglobalsettings_loadSlot(s32 arg0, s32 arg1) {
    s32 sp28;
    s32 temp_v0;
    s32 var_s0;

    var_s0 = 3;
loop_1:
    temp_v0 = _glgamestore_readSettings(arg0, arg1);
    if (temp_v0 != 0) {
        var_s0 -= 1;
        if (var_s0 != 0) {
            goto loop_1;
        }
    }
    if (temp_v0 != 0) {
        sp28 = temp_v0;
        _glglobaldata_clearBuffer(arg1);
    }
    return temp_v0;
}

void glglobalsettings_clearOtherSlot(s32 arg0) {
    s32 var_s0;

    var_s0 = 0;
    do {
        if (var_s0 != arg0) {
            _glgamestore_saveGlobalData(var_s0);
        }
        var_s0 += 1;
    } while (var_s0 != 2);
}

s32 glglobalsettings_findSaveSlot(s32 *arg0) {
    s32 i;
    s32 count;
    s32 slot;
    s32 data;
    s32 temp;

    data = glglobalsettings_alloc();
    slot = -1;
    for (i = 0, count = 0; i != 2; i++) {
        if (glglobalsettings_loadSlot(i, data) == 0) {
            count++;
            slot = i;
            temp = data;
            data = *arg0;
            *arg0 = temp;
        }
    }
    if (count >= 2) {
        glglobalsettings_clearOtherSlot(slot);
    }
    heap_free(data);
    return slot;
}

void glglobalsettings_loadCurrentSettings(void) {
    s32 slot;
    s32 data;

    data = glglobalsettings_alloc();
    slot = glglobalsettings_findSaveSlot(&data);
    if (slot == -1) {
        glglobalsettings_reset();
    } else {
        _glglobaldata_loadSettings(data);
        glglobalsettings_apply();
    }
    heap_free(data);
}

s32 glglobalsettings_retrySave(s32 arg0, s32 arg1) {
    s32 result;
    s32 i;
    s32 data;

    i = 3;
    data = glglobalsettings_alloc();
    do {
        result = _glgamestore_writeSettings(arg0, arg1);
        if (result == 0) {
            glglobalsettings_loadSlot(arg0, data);
        }
        i--;
    } while (result != 0 && i != 0);
    heap_free(data);
    return result;
}

s32 glglobalsettings_save(void) {
    s32 result;
    s32 slot;
    s32 i;
    s32 data;

    if (!flag_getValue(FLAG5_D54_IF_GLOBALFLAGS_CHANGED)) {
        return 0;
    }
    data = glglobalsettings_alloc();
    slot = glglobalsettings_findSaveSlot(&data);
    _glglobaldata_saveSettings(data);
    for (i = 0; i != 2; i++) {
        if (i != slot) {
            break;
        }
    }
    result = glglobalsettings_retrySave(i, data);
    if (result == 0) {
        glglobalsettings_clearOtherSlot(i);
        flag_setValueFalse(FLAG5_D54_IF_GLOBALFLAGS_CHANGED);
    }
    heap_free(data);
    return result;
}

s32 settings_isWideScreenEnabled()
{
    return flag_getValue(GFLAG_BB9_WIDESCREEN_ENABLED);
}

void glglobalsettings_setWidescreen(s32 arg0) {
    set_widescreen(arg0);
    flag_setValue(0xBB9, (arg0) ? 1 : 0);
}

void glglobalsettings_getScreenOffset(s32 *arg0, s32 *arg1) {
    *arg0 = flag_getMultipleValue(GFLAG_BBA_SCREEN_ALIGN_X_1, 6) - 0x20;
    *arg1 = flag_getMultipleValue(GFLAG_BC0_SCREEN_ALIGN_Y_1, 6) - 0x28;
}

void glglobalsettings_setScreenOffset(s32 arg0, s32 arg1) {
    video_setScreenOffset(arg0, arg1);
    arg0 += 0x20;
    arg1 += 0x28;
    if (arg0 >= 0x40) {
        arg0 = 0x3F;
    }
    if (arg1 >= 0x40) {
        arg1 = 0x3F;
    }
    flag_setMultipleValue(0xBBA, arg0, 6);
    flag_setMultipleValue(0xBC0, arg1, 6);
}

s32 glglobalsettings_getSpeakerMode(void) {
    return flag_getMultipleValue(GFLAG_BC6_SPEAKER_MODE_1, 2);
}

void glglobalsettings_setSpeakerMode(s32 arg0) {
    audioMgr_setFxMode(D_80800560_glglobalsettings[arg0].unk0);
    audioMgr_setFxBusMode(0, D_80800560_glglobalsettings[arg0].unk2);
    audioMgr_setFxBusMode(1, D_80800560_glglobalsettings[arg0].unk2);
    flag_setMultipleValue(GFLAG_BC6_SPEAKER_MODE_1, arg0, 2);
}
