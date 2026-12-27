#ifndef __BA_ATTACH_H__
#define __BA_ATTACH_H__

#include "ba/playerstate.h"

typedef struct ba_attach_s {
    s32 unk0;
    void (*unk4)(s32 , s32, s32, s32);
} BaAttach;

s32 baattach_getStructSize(void);
s32 baattach_isActive(PlayerState *self);
s32 _baattach_isActive(PlayerState*);
s32 baattach_setCallback(PlayerState *self, s32 arg1, void (*arg2)(s32, s32, s32, s32));
void baattach_free(PlayerState *self);
void _baattach_free(PlayerState*);
void baattach_reset(PlayerState *self);
void _baattach_reset(PlayerState*);
void baattach_clearActive(PlayerState *self, s32 arg1);
void baattach_sendEvent(PlayerState *self, s32 arg1, s32 arg2, s32 arg3);
void _baattach_sendEvent(PlayerState*, s32, s32, s32);
#endif // __BA_ATTACH_H__
