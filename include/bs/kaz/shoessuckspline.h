#ifndef __BS_KAZ_SHOESSUCKSPLINE_H__
#define __BS_KAZ_SHOESSUCKSPLINE_H__

#include <ultra64.h>

#include "core2/1E72EA0.h"
#include "ba/drone.h"
#include "ba/move/spline.h"
#include "ba/shoes.h"
#include "ba/shoessuck.h"
#include "bs/kaz.h"
#include "bs/kaz/move.h"
#include "ba/anim.h"
#include "ba/flag.h"
#include "ba/key.h"
#include "ba/physics.h"
#include "ba/playerstate.h"
#include "ba/stick.h"
#include "core2/1E66990.h"
#include "core2/1E6B900.h"
#include "core2/1E6EC70.h"
#include "core2/1E76360.h"
#include "core2/1E77A20.h"
#include "core2/1E78BF0.h"
#include "core2/1E7B250.h"
#include "core2/1E7D460.h"
#include "bs.h"

extern void _bskazshoessuckspline_handleInterrupt(PlayerState *self);
extern void _bskazshoessuckspline_endShoeRide(PlayerState *self);
extern void _bskazshoessuckspline_startShoeRide(PlayerState *self);
extern void _bskazshoessuckspline_update(PlayerState *self);
BsScript _bskazshoessuckspline_state188_getScript(BsScriptType);
extern void _bskazshoessuckspline_startSplineRide(PlayerState *self);
extern void _bskazshoessuckspline_updateSplineRide(PlayerState *self);
extern void _bskazshoessuckspline_state187_end(PlayerState *self);
BsScript _bskazshoessuckspline_state187_getScript(BsScriptType);

#endif // __BS_KAZ_SHOESSUCKSPLINE_H__
