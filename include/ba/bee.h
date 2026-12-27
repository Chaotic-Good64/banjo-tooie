#ifndef __BA_BEE_H__
#define __BA_BEE_H__

#include "ba/playerstate.h"
typedef struct {
    f32 unk0;
    f32 cooldown_time;
    f32 unk8;
} BaBeeSub0;


typedef struct ba_bee_s {
    BaBeeSub0 unk0[2];
    f32 cooldown;
    u8 index;
    //u8 pad1D[0x3];
} BaBee;

s32 _babee_getStructSize(void);
void _babee_entrypoint_1(s32 arg0);
void _babee_fireStinger(PlayerState *self);
void _babee_entrypoint_3(PlayerState *self);
void _babee_entrypoint_4(PlayerState *self);
void _babee_popFireSettings(PlayerState *self);
void _babee_pushFireSettings(PlayerState *self);
void _babee_setFireSettings(PlayerState *self, f32 arg1, f32 arg2, f32 arg3);
void _babee_updateCooldown(PlayerState *self);

s32 babee_getStructSize(void);
void babee_entrypoint_1(s32 arg0);
void babee_fireStinger(PlayerState *self);
void babee_entrypoint_3(PlayerState *self);
void babee_entrypoint_4(PlayerState *self);
void babee_popFireSettings(PlayerState *self);
void babee_pushFireSettings(PlayerState *self);
void babee_setFireSettings(PlayerState *self, f32 arg1, f32 arg2, f32 arg3);
void babee_updateCooldown(PlayerState *self);

#endif // __BA_BEE_H__
