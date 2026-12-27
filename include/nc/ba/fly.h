#ifndef __NC_BA_FLY_H__
#define __NC_BA_FLY_H__

#include "common.h"
#include "player.h"

#include "core2/1EEBA50.h"

// ncbafly_init
void ncbafly_end(s32 arg0);
void ncbafly_getFocus(PlayerState*, f32*);
// ncbafly_update
void _ncbafly_entrypoint_4(PlayerState*, f32, f32, f32);
void _ncbafly_entrypoint_5(s32, s32);

#endif
