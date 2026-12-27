#ifndef __BS_TNTSWIM__
#define __BS_TNTSWIM__


#include <ultra64.h>
#include "common.h"
#include "ba/anim.h"
#include "ba/key.h"
#include "ba/physics.h"
#include "ba/stick.h"
#include "ba/yaw.h"
#include "bs/rest.h"
#include "bs/state.h"
#include "bs/tntswim.h"
#include "bs/tnt.h"
#include "core1/1E29B60.h"
#include "core2/1E66990.h"
#include "core2/1E6B900.h"
#include "core2/1E6F080.h"
#include "core2/1E75920.h"
#include "core2/1E76880.h"
#include "core2/1E76CC0.h"
#include "core2/1E77A20.h"
#include "core2/1E78BF0.h"
#include "core2/1E7BFA0.h"
#include "core2/1E93440.h"
#include "core2/1EB5980.h"
#include "core2/1ECA640.h"
#include "core2/1ECB9F0.h"
#include "core2/1ECD170.h"
#include "core2/anctrl.h"
#include "player.h"

// bstntswim_spawnBubbles
// bstntswim_setSpeedFromStick
// bstntswim_enter
// bstntswim_exit
// bstntswim_resetPhysics
// bstntswim_enterFall
// bstntswim_updateFall
// bstntswim_state111_getScript
// bstntswim_enterIdle
// bstntswim_updateIdle
void bstntswim_state10F_end(PlayerState* arg0);
// bstntswim_state10F_getScript
// bstntswim_enterPaddle
// bstntswim_updatePaddle
void bstntswim_state110_end(PlayerState* arg0);
// bstntswim_state110_getScript
void bstntswim_state64_end(PlayerState* arg0);
void bstntswim_state64_init(PlayerState* arg0);
// bstntswim_updateRest
// bstntswim_state64_getScript
void bstntswim_startDroneMode(PlayerState* arg0);
void bstntswim_updateDroneMode(PlayerState* arg0);
void bstntswim_endDroneMode(PlayerState* arg0);
// bstntswim_state63_getScript

#endif // __BS_TNTSWIM__
