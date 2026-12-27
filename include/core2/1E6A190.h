#ifndef __CORE2_1E6A190_H__
#define __CORE2_1E6A190_H__

#include "ba/playerstate.h"
#include "core2/1EB2840.h"

typedef struct ba_unknown_20_s {
    u8 unk0;
    f32 unk4;
    u8 unk8;
    u8 unk9;
} BaUnknown20;

s32 func_800908A0(void);
f32* bablink_getSequence(s32);
void bablink_setMode(PlayerState*, s32);
void bablink_reset(PlayerState*);
void bablink_startSequence(PlayerState*, s32 );
void bablink_startDefaultSequence(PlayerState* );
void bablink_startIdleSequence(PlayerState* );
void bablink_startDeathSequence(PlayerState* );
void bablink_stop(PlayerState* );
void bablink_update(PlayerState*);

#endif // __CORE2_1E6A190_H__
