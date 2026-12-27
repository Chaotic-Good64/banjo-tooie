#include "common.h"

typedef struct {
    s32 unk0;
    s8 unk4;
} Struct_bad_dieDll_arg0;

typedef struct {
    void (*func)();
    s32 args[6];
    s32 argCount;
} Struct_chbaddieDll_Call;

typedef struct {
    Struct_chbaddieDll_Call *calls;
    u8 count;
} Struct_chbaddieDll_Queue;

void chbaddieDll_resetQueue(u8 *arg0) {
    arg0[4] = 0;
    arg0[5] = 1;
}

void chbaddieDll_init(Struct_bad_dieDll_arg0 *arg0) {
    arg0->unk4 = 0;
    gcbound_initPool();
    cube_updatePropEffects();
    actor_initSystem();
    if (func_8001E204() == 0) {
        cube_updateProps();
        _suautobaddies_spawn();
    }
}

void chbaddieDll_free(Struct_bad_dieDll_arg0 *arg0) {
    actor_freeSystem();
    gcbound_freeTables();
    heap_free(arg0->unk0);
    arg0->unk0 = 0;
    arg0->unk4 = 0;
}

void chbaddieDll_runQueue(Struct_chbaddieDll_Queue *queue) {
    s32 i;

    for (i = 0; i < queue->count; i++) {
        switch (queue->calls[i].argCount) {
            case 0:
                queue->calls[i].func();
                continue;
            case 1:
                queue->calls[i].func(queue->calls[i].args[0]);
                continue;
            case 2:
                queue->calls[i].func(queue->calls[i].args[0], queue->calls[i].args[1]);
                continue;
            case 3:
                queue->calls[i].func(queue->calls[i].args[0], queue->calls[i].args[1], queue->calls[i].args[2]);
                continue;
            case 4:
                queue->calls[i].func(queue->calls[i].args[0], queue->calls[i].args[1], queue->calls[i].args[2], queue->calls[i].args[3]);
                continue;
            case 5:
                queue->calls[i].func(queue->calls[i].args[0], queue->calls[i].args[1], queue->calls[i].args[2], queue->calls[i].args[3], queue->calls[i].args[4]);
                continue;
            case 6:
                queue->calls[i].func(queue->calls[i].args[0], queue->calls[i].args[1], queue->calls[i].args[2], queue->calls[i].args[3], queue->calls[i].args[4], queue->calls[i].args[5]);
                continue;
        }
    }
    queue->count = 0;
}
