#ifndef __BA_BUZZ_H__
#define __BA_BUZZ_H__

#include "ba/playerstate.h"

typedef struct ba_buzz_s {
    u8 unk0;
    f32 unk4;
    s32 unk8;
    f32 unkC;
    s32 unk10;
    f32 unk14;
} BaBuzz;

s32 babuzz_getStructSize(void);
f32 babuzz_getPitchWobble(f32);
f32 babuzz_approachValue(f32, f32, f32);
void _babuzz_freeSound(PlayerState*);
void _babuzz_initSound(PlayerState*);
void _babuzz_updateSound(PlayerState*);
void _babuzz_setTargetVolume(PlayerState*, f32);
void babuzz_entrypoint_5(PlayerState*, s32);

#endif // __BA_BUZZ_H__
