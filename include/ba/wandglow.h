#ifndef __BA_WANDGLOW_H__
#define __BA_WANDGLOW_H__

#include <ultra64.h>

#include "common.h"
#include "ba/playerstate.h"
#include "core2/1EC8070.h"
#include "core2/1ECE0B0.h"

typedef struct ba_wandglow_s {
    f32 unk0[3];
    s32 unkC;
    u8 unk10;
} BaWandGlow;

void _bawandglow_clearActorReference(s32 arg0, s32 arg1);
void _bawandglow_spawnActorIfEnabled(s32 arg0);
void _bawandglow_hitActors(PlayerState *self, f32);
void _bawandglow_start(PlayerState *self, s32);
void _bawandglow_stop(PlayerState *self);
void _bawandglow_reset(PlayerState *self);
void _bawandglow_updateActor(PlayerState *self);

#endif 
