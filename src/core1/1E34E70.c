#include "common.h"
#include "core1/1E34F80.h"
#include "ido/stdarg.h"

// The older va_start form Rare used (rounds the address up at runtime)
#define VA_START_OLD(list, last) ((list) = (va_list)(((s32)&(last) + sizeof(last) + 3) & ~3))

int _Printf(void *out, char *arg, const char *fmt, va_list args);
void crash_setCursor(u16 x, u16 y);

extern s32 D_8007D160;

s32 crash_printfOutput(s32 arg0, u8 *arg1, s32 arg2) {
    if (D_8007D160 & 1) {
        crash_writeChars(arg1, arg2);
    }
    return 1;
}


// printf onto the crash screen.
void crash_printf(const char *fmt, ...) {
    va_list args;

    VA_START_OLD(args, fmt);
    D_8007D160 = 1;
    _Printf(crash_printfOutput, NULL, fmt, args);
}

// printf onto the crash screen at a text position.
void crash_printfAt(s16 x, s16 y, const char *fmt, ...) {
    va_list args;

    VA_START_OLD(args, fmt);
    D_8007D160 = 1;
    crash_setCursor(x, y);
    _Printf(crash_printfOutput, NULL, fmt, args);
}
