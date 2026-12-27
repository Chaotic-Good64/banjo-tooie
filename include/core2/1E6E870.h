#ifndef __CORE2_1E6E870_H__
#define __CORE2_1E6E870_H__

#include "common.h"

#include <ultra64.h>

#include "ba/playerstate.h"

void baeyes_resetLids(PlayerState*);
void baeyes_close(PlayerState *);
void baeyes_openLid(PlayerState*, s32, f32);
void baeyes_open(PlayerState *);
void baeyes_update(PlayerState*);

#endif // __CORE2_1E6E870_H__
