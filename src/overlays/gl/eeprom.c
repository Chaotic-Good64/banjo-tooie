#include "common.h"

extern s32 D_8007DA60[];

s32 gleeprom_getData(void) {
    return D_8007DA60[0x3C] ^ 0xBD1F0416;
}


s32 gleeprom_write(s32 arg0, u8 *arg1, s32 arg2) {
    s32 sp18;
    s32 temp_v0;

    controller_setSerialMode(3);
    temp_v0 = osEepromLongWrite(controller_getSerialMesgQueue(), (arg0 / 8) & 0xFF, arg1, arg2);
    sp18 = temp_v0;
    controller_setSerialMode(0);
    return temp_v0;
}


s32 gleeprom_read(s32 arg0, u8 *arg1, s32 arg2) {
    s32 sp18;
    s32 temp_v0;

    controller_setSerialMode(3);
    temp_v0 = osEepromLongRead(controller_getSerialMesgQueue(), (arg0 / 8) & 0xFF, arg1, arg2);
    sp18 = temp_v0;
    controller_setSerialMode(0);
    return temp_v0;
}
