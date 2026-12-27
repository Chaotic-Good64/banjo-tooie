#ifndef __CORE2_1ED68A0_H__
#define __CORE2_1ED68A0_H__

#include "common.h"
#include "core2/1EB3750.h"

void func_800FDC28(u32);
s32 comusic_stopTracks(void);
void comusic_setUpdateMode(u32);
void func_800FE844(u32);
void func_800FE850();
#ifndef MERGE_OWN_func_800FE8EC
s32 comusic_updateThemeForTransition();
#endif
void comusic_addSoundCategory(u32);
void func_800FECB8(u32);
void func_800FED90();
void func_800FF01C(f32);
#endif // __CORE2_1ED68A0_H__
