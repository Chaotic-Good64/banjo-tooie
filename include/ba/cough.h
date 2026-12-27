#ifndef __BA_COUGH_H__
#define __BA_COUGH_H__

#include "ba/playerstate.h"

typedef struct ba_cough_s {
    u8 unk0;
    f32 unk4;
} BaCough;

s32 bacough_getStructSize(void);
s32 bacough_getMode(PlayerState *self);
void bacough_reset(PlayerState *self);
void bacough_init(PlayerState *self);
void bacough_setMode(PlayerState *self, s32 arg1);
void bacough_update(PlayerState *self);

s32 _bacough_getStructSize(void);
s32 _bacough_getMode(PlayerState *self);
void _bacough_reset(PlayerState *self);
void _bacough_init(PlayerState *self);
void _bacough_setMode(PlayerState *self, s32 arg1);
void _bacough_update(PlayerState *self);

#endif // __BA_COUGH_H__
