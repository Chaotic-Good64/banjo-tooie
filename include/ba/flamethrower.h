#ifndef __BA_FLAMETHROWER_H__
#define __BA_FLAMETHROWER_H__

#include "common.h"

#include "ba/playerstate.h"
#include "core2/1ECA640.h"
#include "ba/flameline.h"

s32 baflamethrower_getStructSize(void);
// baflamethrower_update
// baflamethrower_setMode
void _baflamethrower_stop(PlayerState*);
void _baflamethrower_start(PlayerState*, s32*);
void _baflamethrower_increase(PlayerState*);
void _baflamethrower_decrease(PlayerState*);
void _baflamethrower_updateState(PlayerState*);

#endif // __BA_BKFLAMETHROWER_H__
