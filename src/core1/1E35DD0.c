#include "common.h"

#include "threads.h"

// What the crash handler records about a crash.
typedef struct {
    s32 type;            // which crash screen to show (see crash_showScreen)
    OSThread *thread;    // the thread that crashed
    s32 thread_id;
    s32 thread_pri;
    s32 caller_id;       // thread that called debugger_displayError
    s32 saved_pri[10];   // every thread's priority before the crash
} CrashInfo;

extern CrashInfo crash_info;
extern s16 crash_active;

// Crash screen messages (in the shared read-only data).
extern char crash_msgCpuException[];
 // "\nFault: CPU exception in thread %d!\n"
extern char crash_msgWatchGfx[];
 // "\nFault: WATCH GFX!\n"
extern char crash_msgInfiniteLoop[];
 // "\nWe seem to be stuck in an infinite loop!\n"
extern char crash_msgUnknown[];
 // "\n[%d] Crash of unknown origin! (type = %d)\n"
extern char crash_msgOutOfMemory[];
 // "\n[%d] Out of Memory!\n"
extern char crash_msgHalt[];
 // "\nFault: Halt!\n"
extern char crash_msgSoftwareLock[];
 // "Error: Software lock in thread %d!\n"

void crash_printf();
   // print to the crash screen (printf-style)
void crash_printfAt();
   // print at a screen position (printf-style)
void crash_clearScreen(void);
void crash_setCursor();
void _gzreg_printGraphicsStatus();
void _gzpublic_runCrashScreens();
s32 func_8001211C(void);
void crash_drawCurrentScreen();
// Marks whether the crash screen is running.
void crash_setActive(s32);
void crash_showScreen(void);

extern s32 D_8011A3F0;
extern u8 crash_threadPriorities[10];
 // thread priorities to use while the crash screen runs
extern OSThread crash_thread;
extern u8 crash_stackTop[];
 // top of the crash thread's stack (it ends where crash_thread begins)
extern __OSThreadOddFpStorage D_8007E938;
extern OSThread *__osRunningThread;
extern OSThread *__osFaultedThread;
OSThread *main_getThread(void);
void video_setBlack(s32);
void crash_threadMain(void *);


void crash_drawCurrentScreen()
{
    crash_drawScreen(func_80014F00());
}

// "Fault: CPU exception in thread N!"
void crash_showCpuException(void) {
    crash_clearScreen();
    crash_printf(crash_msgCpuException, crash_info.thread_id);
    crash_drawCurrentScreen();
}

// "Fault: WATCH GFX!" plus extra debug info.
void crash_showWatchGfx(void) {
    crash_clearScreen();
    crash_printf(crash_msgWatchGfx);
    crash_setCursor(0, 10);
    _gzreg_printGraphicsStatus();
    crash_drawCurrentScreen();
}

// "We seem to be stuck in an infinite loop!"
void crash_showInfiniteLoop(void) {
    crash_clearScreen();
    crash_printf(crash_msgInfiniteLoop);
    crash_drawCurrentScreen();
}

void func_8001E380()
{
    crash_drawCurrentScreen();
}

// "Crash of unknown origin!"
void crash_showUnknown(void) {
    crash_printf(crash_msgUnknown, func_8001211C(), crash_info.type);
    crash_drawCurrentScreen();
}

// "Out of Memory!"
void crash_showOutOfMemory(void) {
    crash_printf(crash_msgOutOfMemory, func_8001211C());
    crash_drawCurrentScreen();
}

// "Fault: Halt!"
void crash_showHalt(void) {
    crash_clearScreen();
    crash_printf(crash_msgHalt);
    crash_drawCurrentScreen();
}

// "Error: Software lock in thread N!"
void crash_showSoftwareLock(void) {
    crash_clearScreen();
    crash_printfAt(0x11, 0x18, crash_msgSoftwareLock, crash_info.thread_id);
    crash_drawCurrentScreen();
}

void crash_killThread(void) {
    osDestroyThread(NULL);
}

void crash_showScreen(void) {
    switch (crash_info.type) {
        case 0:
            crash_showCpuException();
            break;
        case 1:
            crash_showWatchGfx();
            break;
        case 2:
            crash_showInfiniteLoop();
            break;
        case 3:
            func_8001E380();
            break;
        case 4:
            crash_showHalt();
            break;
        case 5:
            crash_showOutOfMemory();
            break;
        case 6:
            crash_showSoftwareLock();
            break;
        case 7:
            crash_killThread();
            break;
        default:
            crash_showUnknown();
            break;
    }
}

// The crash thread: marks the crash active, lowers the crashed threads and shows the screen.
void crash_threadMain(void *arg) {
    crash_setActive(1);
    osSetThreadPri(thread_getById(crash_info.caller_id), 0);
    osSetThreadPri(thread_getById(7), 0x5B);
    crash_showScreen();
    _gzpublic_runCrashScreens(crash_info.thread);
}

// Starts the crash screen. `type` picks the message: 0 CPU exception, 1 WATCH GFX, 2 infinite loop, 3 silent, 4 halt, 5 out of memory, 6 software lock, 7 kill the thread. Saves every thread's priority, then runs crash_threadMain at high priority.
void debugger_displayError(s32 type) {
    s32 i;
    OSThread *thread;

    if (D_8011A3F0) {
        video_setBlack(FALSE);
        crash_info.caller_id = osGetThreadId(NULL);
        for (i = 0; i != 10; i++) {
            thread = thread_getById(i);
            if (thread != NULL) {
                crash_info.saved_pri[i] = osGetThreadPri(thread);
            } else {
                crash_info.saved_pri[i] = 0;
            }
        }
        for (i = 0; i < ARRLEN(crash_info.saved_pri); i++) {
            if (i != crash_info.caller_id) {
                thread = thread_getById(i);
                if (thread != NULL) {
                    osSetThreadPri(thread, crash_threadPriorities[i]);
                }
            }
        }
        osSetThreadPri(NULL, 10);
        switch (type) {
            default:
                crash_info.thread = __osRunningThread;
                break;
            case 1:
                crash_info.thread = thread_getById(6);
                break;
            case 2:
                crash_info.thread = main_getThread();
                break;
            case 0:
                crash_info.thread = __osFaultedThread;
                break;
            case 7:
                crash_info.thread = __osFaultedThread;
                break;
        }
        crash_info.thread_id = osGetThreadId(crash_info.thread);
        crash_info.thread_pri = crash_info.saved_pri[crash_info.thread_id];
        crash_info.type = type;
        thread_create(&crash_thread, &D_8007E938, 9, crash_threadMain, NULL, crash_stackTop, 0x5A);
        osStartThread(&crash_thread);
    }
}

// A thread's priority from before the crash.
s32 crash_getSavedThreadPri(s32 i) {
    return crash_info.saved_pri[i];
}

void crash_setActive(s32 value) {
    crash_active = value;
}

s16 crash_isActive(void) {
    return crash_active;
}

// Which kind of crash happened.
s32 crash_getType(void) {
    return crash_info.type;
}
