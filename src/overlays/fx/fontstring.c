#include "fx/fontstring.h"

u8 *fxfontstring_findEnd(u8 *p) {
    while (*p) {
        p++;
    }
    return p;
}

void fxfontstring_entrypoint_0(u8 *arg0, s32 arg1) {
    u8 *p = fxfontstring_findEnd(arg0);

    *p++ = 0xFD;
    *p++ = arg1 ? 0x68 : 0x6C;
    *p = 0;
}

void fxfontstring_entrypoint_1(u8 *arg0, s32 arg1) {
    u8 *p = fxfontstring_findEnd(arg0);
    s32 v;

    p[0] = 0xFD;
    p[1] = 0x61;
    p += 2;
    if (arg1 <= 0) {
        *p = 1;
    } else {
        if (arg1 >= 0x100) {
            v = 0xFF;
        } else {
            v = arg1;
        }
        *p = v;
    }
    p++;
    *p = 0;
}

void fxfontstring_entrypoint_2(u8 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 *p = fxfontstring_findEnd(arg0);
    s32 value;

    p[0] = 0xFD;
    p[1] = 0x63;
    p += 2;
    if (arg1 <= 0) {
        *p = 1;
    } else {
        if (arg1 >= 0x100) {
            value = 0xFF;
        } else {
            value = arg1;
        }
        *p = value;
    }
    p++;
    if (arg2 <= 0) {
        *p = 1;
    } else {
        if (arg2 >= 0x100) {
            value = 0xFF;
        } else {
            value = arg2;
        }
        *p = value;
    }
    p++;
    if (arg3 <= 0) {
        *p = 1;
    } else {
        if (arg3 >= 0x100) {
            value = 0xFF;
        } else {
            value = arg3;
        }
        *p = value;
    }
    p++;
    *p = 0;
}

void fxfontstring_entrypoint_3(u8 *arg0, s32 value, s32 index) {
    u8 *p = fxfontstring_findEnd(arg0);

    *p++ = 0xFD;
    *p++ = 0x69;
    *p++ = value & 0xFF;
    *p++ = (value >> 8) & 0xFF;
    *p++ = index + 1;
    *p = 0;
}
