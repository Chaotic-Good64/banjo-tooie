#ifndef __BA_EGG_CURSOR__
#define __BA_EGG_CURSOR__


#include "common.h"
#include "ba/playerstate.h"
#include "core2/1E7D460.h"
#include "core2/1E80A70.h"
#include "core2/1E831D0.h"
#include "core2/1EAF950.h"
#include "core2/1EB2840.h"
#include "core2/1EBB4F0.h"
#include "core2/1ECA640.h"

void _baeggcursor_draw(PlayerState*);
s32 _baeggcursor_getState(PlayerState*);
void _baeggcursor_getPosition(PlayerState*, f32*, f32*);
void _baeggcursor_reset(PlayerState*);
void _baeggcursor_init(PlayerState*);
void _baeggcursor_setDrawAllowed(PlayerState*);
void _baeggcursor_setState(PlayerState*, s32);
void _baeggcursor_ensureValidState(PlayerState*);
s32 baeggcursor_isReadyToFire(PlayerState*);
void _baeggcursor_setPosition(PlayerState*, f32, f32);
void _baeggcursor_update(PlayerState*);

#endif // __BA_EGG_CURSOR__
