#include "ba/statemem.h"

void bastatemem_alloc(PlayerState* self, s32 arg1)
{
    self->stateMem = heap_alloc(arg1);
}

void bastatemem_free(PlayerState* self) {
    heap_free(self->stateMem);
    self->stateMem = NULL;
}

void bastatemem_entrypoint_2(PlayerState* self)
{
}

void bastatemem_reset(PlayerState* self) {
    self->stateMem = NULL;
}