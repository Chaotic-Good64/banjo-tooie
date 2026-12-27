#ifndef __BS_BEEMAIN_H__
#define __BS_BEEMAIN_H__

#include <ultra64.h>

#include "common.h"
#include "player.h"

#include "bee.h"

#include "bs/state.h"
#include "ba/playerstate.h"
#include "ba/flag.h"
#include "ba/physics.h"
#include "ba/bounce.h"
#include "ba/timer.h"
#include "ba/stick.h"
#include "ba/bee.h"
#include "ba/drone.h"
#include "ba/input.h"
#include "ba/sudie.h"

#include "nc/ba/die.h"

#include "core1/1E2B200.h"

#include "core2/1E66990.h"
#include "core2/1E67DA0.h"
#include "core2/1E6B900.h"
#include "core2/1E6E870.h"
#include "core2/1E72EA0.h"
#include "core2/1E75620.h"
#include "core2/1E75710.h"
#include "core2/1E76880.h"
#include "core2/1E76CC0.h"
#include "core2/1E7BFA0.h"
#include "core2/1E7BFA0.h"
#include "core2/1E7D460.h"
#include "core2/1EC3810.h"
#include "core2/1ECA640.h"
#include "core2/1ED4E30.h"
#include "bs.h"
// Entrypoints
extern void _bsbee_enter(PlayerState*);
extern void _bsbee_end(PlayerState*);

// Code
void bsbeemain_playSound(PlayerState*);
void bsbeemain_playJumpSound(PlayerState*);
void bsbeemain_setSpeedFromStick(PlayerState*);
void bsbeemain_enterIdle(PlayerState*);
void bsbeemain_updateIdle(PlayerState*);
void bsbeemain_exit(PlayerState*);
s32 bsbeemain_state85_getScript(s32);
BsScript _bsbeemain_state85_getScript(BsScriptType);
void bsbeemain_enterWalk(PlayerState*);
void bsbeemain_updateWalk(PlayerState*);
void bsbeemain_exitBeeMode(PlayerState*);
BsScript _bsbeemain_state86_getScript(BsScriptType);
void bsbeemain_startJump(PlayerState*);
void bsbeemain_updateJump(PlayerState*);
void bsbeemain_exitJump(PlayerState*);
s32 bsbeemain_state87_getScript(s32);
BsScript _bsbeemain_state87_getScript(BsScriptType);
void bsbeemain_enterJump(PlayerState*);
void bsbeemain_state88_update(PlayerState*);
void bsbeemain_state88_end(PlayerState*);
s32 bsbeemain_state88_getScript(s32);
BsScript _bsbeemain_state88_getScript(BsScriptType);
void bsbeemain_exitBounce(PlayerState*);
void bsbeemain_state89_init(PlayerState*);
void bsbeemain_state89_update(PlayerState*);
s32 bsbeemain_state89_getScript(s32);
BsScript _bsbeemain_state89_getScript(BsScriptType);
void bsbeemain_stateA3_end(PlayerState*);
void bsbeemain_stateA3_init(PlayerState*);
void bsbeemain_stateA3_update(PlayerState*);
s32 bsbeemain_stateA3_getScript(s32);
BsScript _bsbeemain_stateA3_getScript(BsScriptType);
void bsbeemain_enterFall(PlayerState*);
void bsbeemain_updateDeath(PlayerState*);
void bsbeemain_exitFall(PlayerState*);
void bsbeemain_handleInterrupt(PlayerState*);
s32 bsbeemain_state8A_getScript(s32);
BsScript _bsbeemain_state8A_getScript(BsScriptType);
void bsbeemain_enterRest(PlayerState*);
void bsbeemain_updateRest(PlayerState*);
void bsbeemain_exitRest(PlayerState*);
s32 bsbeemain_state6B_getScript(s32);
void bsbeemain_enterDrone(PlayerState*);
void bsbeemain_updateDroneMode(PlayerState*);
void bsbeemain_exitDrone(PlayerState*);
s32 bsbeemain_state9D_getScript(s32);

#endif // __BS_BEEMAIN_H__
