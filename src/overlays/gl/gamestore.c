#include "common.h"

s32 _gleeprom_read(s32);
s32 glgamestore_checkData();


s32 glgamestore_checkData() {
    s32 temp_v0;
    s32 var_v1;

    temp_v0 = _glcrc_isChecksumValid();
    var_v1 = temp_v0;
    if (temp_v0 != 0) {
        var_v1 = 3;
    }
    return var_v1;
}

s32 glgamestore_getGlobalOffset(s32 arg0) {
    return arg0 << 7;
}

s32 glgamestore_getSlotOffset(s32 slot) {
    return glgamestore_getGlobalOffset(2) + slot * 0x1C0;
}

s32 glgamestore_readData(s32 offset, s32 data, s32 size) {
    s32 status;
    s32 result;

    status = 0;
    result = _gleeprom_read(offset);
    if (result != 0) {
        status = 2;
    }
    if (status == 0) {
        status = glgamestore_checkData(data, size);
    }
    return status;
}

void glgamestore_readSlot(s32 arg0, s32 arg1) {
    glgamestore_readData(glgamestore_getSlotOffset(arg0), arg1, 0x1C0);
}


s32 glgamestore_readSettings(s32 arg0, s32 arg1) {
    s32 var_v1;
    s32 temp_v0;

    temp_v0 = glgamestore_readData(glgamestore_getGlobalOffset(arg0), arg1, 0x80);
    var_v1 = temp_v0;
    if (temp_v0 == 0) {
        var_v1 = temp_v0;
        if (_glglobaldata_isValidVersion(arg1) == 0) {
            var_v1 = 2;
        }
    }
    return var_v1;
}

extern u8 D_80079D70[];

s32 glgamestore_writeData(s32 offset, s32 data, s32 size) {
    s32 result = 0;

    if (*(s32 *)&D_80079D70[0x1EC] == 2 && _gleeprom_write(offset, data, size)) {
        result = 1;
    }
    return result;
}

void glgamestore_writeSlot(s32 arg0, s32 arg1) {
    glgamestore_writeData(glgamestore_getSlotOffset(arg0), arg1, 0x1C0);
}


void glgamestore_writeSettings(s32 arg0, s32 arg1) {
    glgamestore_writeData(glgamestore_getGlobalOffset(arg0), arg1, 0x80);
}

extern u8 B_80800270_glgamestore[8];

s32 func_808001E0_glgamestore(s32 offset) {
    s32 result = 0;

    if (_gleeprom_write(offset, B_80800270_glgamestore, 8)) {
        result = 1;
    }
    return result;
}

void glgamestore_saveSlot(s32 slot)
{
    func_808001E0_glgamestore(glgamestore_getSlotOffset(slot));
}


void glgamestore_saveGlobalData(s32 arg0) {
    func_808001E0_glgamestore(glgamestore_getGlobalOffset(arg0));
}
