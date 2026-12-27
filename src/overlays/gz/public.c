#include "types.h"
#include "gfx.h"
#include "memory.h"

s32 func_80014F00();
void crash_clearScreen();
void crash_printfAt(s32, s32, const char*, ...);
void _gzthread_copyName(s32, char*);
void crash_setCursor(s32, s32);
void _gzreg_printThreadRegisters(void*);
void _gzthread_printList(s32);
void _gztrace_printStack(void*, s32, s32, s32);
s32 func_80014F00();
s32 framebuffer_getDrawIndex();
void framebuffer_show(s32);
void crash_drawScreen(s32);
void wait_five_seconds_gzpublic();
void gzpublic_drawCrashInfo(s32);

struct unkD_8007E94C {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
};

// Do not edit this struct, it reflects the layout of data in the build_data ROM segment
struct BuildData {
    /* 0x00 */ u32 unk0;
    /* 0x04 */ u32 unk4;
    /* 0x08 */ u32 unk8;
    /* 0x0C */ u32 unkC;
    /* 0x10 */ u32 unk10;
    /* 0x14 */ u32 time;
    /* 0x18 */ u32 month;
    /* 0x1C */ u32 day;
};

extern u8 build_data_ROM_START[];

void wait_five_seconds_gzpublic(void) {
    s32 i;

    for (i = 0; i < 300; i++) {
        wait_one_frame();
    }
}

void gzpublic_drawCrashInfo(s32 thread_id) {
    uintptr_t rom_address;
    char thread_name[12];
    u32 day;
    u32 month;
    u32 time;
    u16 hour;
    u16 minute;

    aligned8_memset(func_80014F00(), 0x12211221, framebuffer_getSizeBytes());
    crash_clearScreen();
    rom_address = (uintptr_t)build_data_ROM_START;
    rom_read_word(rom_address + offsetof(struct BuildData, day), &day);
    rom_read_word(rom_address + offsetof(struct BuildData, month), &month);
    rom_read_word(rom_address + offsetof(struct BuildData, time), &time);
    hour = (time / 100);
    minute = time - hour * 100;
    crash_printfAt(0x22, 0, "Build: %02d:%02d %02d/%02d/00", hour, minute, month, day);
    _gzthread_copyName(thread_id, thread_name);
    crash_printfAt(0, 0, "Thread: %s", thread_name);
    crash_setCursor(0, 3);
}

void gzpublic_runCrashScreens(struct unkD_8007E94C* arg0) {
    wait_five_seconds_gzpublic();
    framebuffer_show(framebuffer_getDrawIndex());
    wait_five_seconds_gzpublic();
    while (TRUE) {
        gzpublic_drawCrashInfo(arg0->unk14);
        _gztrace_printStack(arg0, 0, 0, 0);
        crash_drawScreen(func_80014F00());
        wait_five_seconds_gzpublic();

        gzpublic_drawCrashInfo(arg0->unk14);
        _gzreg_printThreadRegisters(arg0);
        crash_drawScreen(func_80014F00());
        wait_five_seconds_gzpublic();

        gzpublic_drawCrashInfo(arg0->unk14);
        _gzthread_printList(-1);
        crash_drawScreen(func_80014F00());
        wait_five_seconds_gzpublic();

        framebuffer_show(framebuffer_getDrawIndex());
        wait_five_seconds_gzpublic();

        framebuffer_show(framebuffer_getDrawIndex());
    }
}
