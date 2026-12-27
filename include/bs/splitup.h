#ifndef __BS_SPLITUP__
#define __BS_SPLITUP__


#include <ultra64.h>
#include "common.h"
#include "bs.h"
#include "ba/anim.h"
#include "ba/duo.h"
#include "ba/move/goto.h"
#include "ba/packctrl.h"
#include "ba/physics.h"
#include "ba/stick.h"
#include "ba/timer.h"
#include "ba/yaw.h"
#include "bs/splitup.h"
#include "bs/state.h"
#include "core1/1E2B200.h"
#include "core2/1E6B900.h"
#include "core2/1E75920.h"
#include "core2/1E76CC0.h"
#include "core2/1E77A20.h"
#include "core2/1E78BF0.h"
#include "core2/1E79FD0.h"
#include "core2/1E7BFA0.h"
#include "core2/1EA3AA0.h"
#include "core2/1EC8070.h"
#include "core2/1ECD170.h"
#include "core2/1ECE0B0.h"
#include "su/dialog.h"
#include "su/baddiefind.h"
// bssplitup_startBanjoTransform
// bssplitup_updateBanjoTransform
// bssplitup_startSplitTransform
// bssplitup_stateB9_getScript
// bssplitup_setSplitPhase
// bssplitup_startKazooieTransform
// bssplitup_updateKazooieTransform
// bssplitup_spawnSplitCharacter
// bssplitup_stateBA_getScript
// bssplitup_startIdle
// bssplitup_updateIdle
void bssplitup_entrypoint_10(PlayerState* arg0);
// bssplitup_entrypoint_11
// bssplitup_startBackwardDash
// bssplitup_updateBackwardDash
void bssplitup_state6A_end(PlayerState* arg0);
BsScript _bssplitup_state6A_getScript(BsScriptType);
// bssplitup_startForwardDash
// bssplitup_updateForwardDash
void bssplitup_state69_end(PlayerState* arg0);
BsScript _bssplitup_state69_getScript(BsScriptType);

#endif // __BS_SPLITUP__
