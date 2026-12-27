#ifndef __BA_PACKCTRL_H__
#define __BA_PACKCTRL_H__

#include <ultra64.h>

#include "ba/playerstate.h"
#include "core2/1E71B00.h"
#include "core2/1E78170.h"
#include "core2/1EC8070.h"

s32 _bapackctrl_getMode(PlayerState* self);
void _bapackctrl_reset(PlayerState*);
void _bapackctrl_init(PlayerState*);
void _bapackctrl_setModeAndUpdatePose(PlayerState*, s32);
void _bapackctrl_setMode(PlayerState *self, s32);

#endif 
