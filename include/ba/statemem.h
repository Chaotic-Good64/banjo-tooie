#ifndef __BA_STATEMEM_H__
#define __BA_STATEMEM_H__

#include "common.h"
#include "ba/playerstate.h"
#include "core1/heap.h"

extern void _bastatemem_alloc(PlayerState *self, s32);
extern void _bastatemem_free(PlayerState *self);
void _bastatemem_entrypoint_2(PlayerState*);
void _bastatemem_reset(PlayerState*);

#endif // __BA_STATEMEM_H__
