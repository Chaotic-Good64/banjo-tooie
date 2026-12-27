#ifndef __BS_JIG__
#define __BS_JIG__


#include <ultra64.h>
#include "common.h"
#include "ba/anim.h"
#include "ba/flag.h"
#include "ba/physics.h"
#include "ba/playerstate.h"
#include "ba/yaw.h"
#include "bs/state.h"
#include "ch/jigsawdance.h"
#include "core2/1E67DA0.h"
#include "core2/1E72180.h"
#include "core2/1E72EA0.h"
#include "core2/1E76500.h"
#include "core2/1E76CC0.h"
#include "core2/1E77A20.h"
#include "core2/1E78BF0.h"
#include "core2/1E79FD0.h"
#include "core2/1E7BFA0.h"
#include "core2/1E7D460.h"
#include "core2/1E9E480.h"
#include "core2/1EA9160.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED4E30.h"
#include "core2/1EDFED0.h"
#include "core2/anctrl.h"
#include "bs.h"
s32 _bsjig_isDanceState(s32);
void _bsjig_enterDance(PlayerState*);
void _bsjig_notifyDanceActor(s32);
void _bsjig_updateDance(PlayerState*);
void _bsjig_exitDance(PlayerState*);
void _bsjig_exit(PlayerState*);
BsScript _bsjig_state44_getScript(BsScriptType);
void _bsjig_handleInterrupt(PlayerState*);
void _bsjig_restoreAfterDance(PlayerState*);
void _bsjig_enterExit(PlayerState*);
void _bsjig_state34_update(PlayerState*);
BsScript _bsjig_state34_getScript(BsScriptType);

#endif // __BS_JIG__
