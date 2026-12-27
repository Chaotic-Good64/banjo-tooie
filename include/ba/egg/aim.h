#ifndef __BA_EGG_AIM__
#define __BA_EGG_AIM__


#include "common.h"
#include "ba/flag.h"
#include "ba/fpctrl.h"
#include "ba/key.h"
#include "ba/stick.h"
#include "ba/egg/cursor.h"
#include "ba/egg/fire.h"
#include "bs/drone/look.h"
#include "core2/1E6B900.h"
#include "core2/1E7D460.h"
#include "core2/1EB2840.h"
#include "core2/1ECA640.h"
#include "nc/ba/1p.h"

s32 _baeggaim_getStructSize();
// baeggaim_easeCursorAxis
// baeggaim_updateCursorFromStick
// baeggaim_getEdgeTurnSpeed
// baeggaim_turnViewAtEdges
void _baeggaim_stop(PlayerState*);
void _baeggaim_start(PlayerState*);
void _baeggaim_update(PlayerState*);

#endif // __BA_EGG_AIM__
