#include "common.h"

s32 framebuffer_getDrawBuffer(void);
void crash_blendRectColor(u16 *framebuffer, s32 x, s32 y, u8 *color);
void crash_printfAt(s32, s32, const char *, ...);
void crash_printf(char *, ...);
void crash_setCursorX(u16);
OSThread *thread_getById(s32 id);
s32 crash_getSavedThreadPri(s32);

char *D_80800380_gzthread[] = {
    "VI",
    "IDLE",
    "TIDY",
    "CIC-6105",
    "AUDIO",
    "SCHEDULER",
    "MAIN",
    "JOY",
    "MOTOR",
    "CRASH",
};
u8 D_808003A8_gzthread[4] = { 0xFF, 0x20, 0x20, 0xFF };

void gzthread_copyName(s32 index, u8 *dst) {
    u8 *src = (u8 *)D_80800380_gzthread[index];

    while ((*dst++ = *src++) != 0) {
    }
}

void gzthread_printList(s32 selected) {
    s32 i;
    OSThread *thread;
    OSPri savedPri;
    u32 pc;
    u32 sp;

    if (selected >= 0) {
        s32 x;
        s32 y = selected + 7;

        for (x = 0; x < 9; x++) {
            crash_blendRectColor((u16 *)framebuffer_getDrawBuffer(), x, y, D_808003A8_gzthread);
        }
    }
    crash_printfAt(0, 5, "Thread");
    crash_printfAt(11, -1, "State");
    crash_printfAt(21, -1, "Pri");
    crash_printfAt(29, -1, "PC");
    crash_printfAt(38, -1, "SP");
    crash_printfAt(47, -1, "Queue\n\n");
    for (i = 0; i < 10; i++) {
        thread = thread_getById(i);
        crash_printfAt(0, -1, "%s", D_80800380_gzthread[i]);
        crash_setCursorX(11);
        if (thread != NULL) {
            savedPri = crash_getSavedThreadPri(i);
            pc = thread->context.pc;
            sp = thread->context.sp;
            switch (thread->state) {
                case OS_STATE_STOPPED:
                    crash_printf("Stopped");
                    break;
                case OS_STATE_RUNNABLE:
                    crash_printf("Runnable");
                    break;
                case OS_STATE_RUNNING:
                    crash_printf("Running");
                    break;
                case OS_STATE_WAITING:
                    crash_printf("Waiting");
                    break;
            }
            crash_printfAt(21, -1, "%3d/%2d", savedPri, thread->priority);
            crash_printfAt(29, -1, "%08X", pc);
            crash_printfAt(38, -1, "%08X", sp);
            if (thread->state == OS_STATE_WAITING) {
                crash_printfAt(47, -1, "%08X\n", thread->queue);
            } else {
                crash_printf("\n");
            }
        } else {
            crash_printf("(n/a)\n");
        }
    }
}
