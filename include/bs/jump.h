#ifndef __BS_JUMP__
#define __BS_JUMP__


#include "common.h"
#include "ba/anim.h"
#include "ba/flag.h"
#include "ba/input.h"
#include "ba/key.h"
#include "ba/physics.h"
#include "ba/stick.h"
#include "ba/timer.h"
#include "ba/yaw.h"
#include "bs/jump.h"
#include "bs/state.h"
#include "bs/walk.h"
#include "core2/1E65B90.h"
#include "core2/1E66990.h"
#include "core2/1E67DA0.h"
#include "core2/1E6B900.h"
#include "core2/1E6EC70.h"
#include "core2/1E6F080.h"
#include "core2/1E71B00.h"
#include "core2/1E75710.h"
#include "core2/1E75920.h"
#include "core2/1E76360.h"
#include "core2/1E76880.h"
#include "core2/1E76CC0.h"
#include "core2/1E77A20.h"
#include "core2/1E78BF0.h"
#include "core2/1E7BFA0.h"
#include "core2/1EA0690.h"
#include "core2/anctrl.h"
#include "player.h"

// bsjump_enter
// bsjump_update
// bsjump_updateJump
// bsjump_resetJumpGravity
BsScript _bsjump_jump_getScript(BsScriptType);

// bsjump_enterLand
// bsjump_entrypoint_5
void bsjump_entrypoint_6(PlayerState* self);
BsScript _bsjump_entrypoint_7(BsScriptType);
// bsjump_enterClimbJump
// bsjump_updateFlap
void bsjump_resetCollisionAndGravity(PlayerState* self);
BsScript _bsjump_state51_getScript(BsScriptType);
// bsjump_enterRecovery
// bsjump_updateRecovery
void bsjump_state3F_end(PlayerState* self);
BsScript _bsjump_state3F_getScript(BsScriptType);
s32 _bsjump_entrypoint_16(PlayerState*);
// bsjump_enterFlap
// bsjump_fallTumbling_update
// bsjump_exitClimbJump
// bsjump_fallTumbling_getScript

#endif // __BS_JUMP__
