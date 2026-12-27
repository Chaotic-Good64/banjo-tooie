#ifndef __BS_STAND_H__
#define __BS_STAND_H__

#include "common.h"
#include "ba/anim.h"
#include "ba/drone.h"
#include "ba/duo.h"
#include "ba/input.h"
#include "ba/key.h"
#include "ba/motor.h"
#include "ba/physics.h"
#include "ba/stick.h"
#include "ba/yaw.h"
#include "bs/mum/move.h"
#include "bs/mum/still.h"
#include "bs/stand.h"
#include "bs/state.h"
#include "core2/1E66990.h"
#include "core2/1E6A190.h"
#include "core2/1E6E870.h"
#include "core2/1E71B00.h"
#include "core2/1E76CC0.h"
#include "core2/1E77A20.h"
#include "core2/1E78BF0.h"
#include "core2/1E79FD0.h"
#include "core2/anctrl.h"
#include "player.h"

#include "ba/playerstate.h"

// bsstand_getIdleSequence
// bsstand_advanceSequence
// bsstand_getNextState
// bsstand_enterIdle
// bsstand_updateIdleEffects
// bsstand_updateIdle
// bsstand_exitIdle
BsScript _bsstand_state1_getScript(BsScriptType);
// bsstand_enterIdleMove
// bsstand_updateStandUp
void bsstand_landing_end(s32);
BsScript _bsstand_landing_getScript(BsScriptType);
BanjoStateId _bsstand_entrypoint_8(PlayerState*, BanjoStateId); 
void bsstand_startDroneMode(PlayerState*);
void bsstand_updateDroneMode(PlayerState*);
void bsstand_exitDrone(PlayerState*);
BsScript _bsstand_entrypoint_12(BsScriptType);

#endif // __BS_STAND_H__
