#ifndef __BA_PULSE__
#define __BA_PULSE__


#include "common.h"
#include "ba/playerstate.h"
#include "core2/1EB2840.h"
#include "core2/1ECA640.h"
#include "core2/1EB2840.h"
#include "core2/1ECA640.h"

s32 _bapulse_getStructSize();
f32 _bapulse_getProgress(PlayerState*);
void _bapulse_entrypoint_2(PlayerState*);
void _bapulse_entrypoint_3(PlayerState*, f32, f32);
void _bapulse_update(PlayerState*);

#endif // __BA_PULSE__
