#include <ultra64.h>
#include "threads.h"

void rom_initDma(void);
void main_createThread(void);
OSThread* main_getThread(void);

// idle_thread_stack
extern u64 D_800773F0[IDLE_THREAD_STACK_SIZE64];
// idle_thread
extern OSThread D_800775F0;
// TODO this only 0x10 bytes, so it's a different struct. Same deal as the joy thread.
extern __OSThreadOddFpStorage D_800777A0;

// idle_thread_entry
void idle_threadMain(void*);

// create_idle_thread
void idle_init(void) {
    thread_create(&D_800775F0, &D_800777A0, THREAD_ID_IDLE, idle_threadMain, NULL, &D_800773F0[IDLE_THREAD_STACK_SIZE64], IDLE_THREAD_PRIORITY);
    osStartThread(&D_800775F0);
}

// idle_thread_entry
void idle_threadMain(void* arg) {
    rom_initDma();
    main_createThread();
    osStartThread(main_getThread());
    while (TRUE) {

    }
}
