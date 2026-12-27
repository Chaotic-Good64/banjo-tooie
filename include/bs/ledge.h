#ifndef __BS_LEDGE__
#define __BS_LEDGE__


#include <ultra64.h>
#include "common.h"

#include "ba/anim.h"
#include "ba/key.h"
#include "ba/motor.h"
#include "ba/physics.h"
#include "ba/playerstate.h"
#include "ba/stick.h"
#include "ba/yaw.h"
#include "ba/translate.h"
#include "ba/packctrl.h"

#include "bs/rest.h"
#include "bs/state.h"

#include "core2/anctrl.h"

#include "core2/1E66990.h"
#include "core2/1E6B900.h"
#include "core2/1E6F080.h"
#include "core2/1E700B0.h"
#include "core2/1E76CC0.h"
#include "core2/1E77A20.h"
#include "core2/1E78BF0.h"
#include "core2/1E79FD0.h"
#include "core2/1E7B250.h"
#include "core2/1E7D460.h"
#include "core2/1EB5980.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ECB9F0.h"
#include "core2/1ECB0F0.h"
#include "core2/1EEBA50.h"

// bsledge_isDropPressed
void bsledge_getClimbVelocity(PlayerState*, f32[3]);
void bsledge_exit(PlayerState*);
void bsledge_enter(PlayerState*);
void bsledge_initFootstepSequence(PlayerState*);
void bsledge_playFootstep(PlayerState*);
// bsledge_isClimbPressed
// bsledge_isGripping
s32 bsledge_hasForwardSpeed(PlayerState*);
void bsledge_setVelocity(PlayerState*, f32[3]);
void bsledge_updateVelocity(PlayerState*);
void bsledge_updateYaw(PlayerState*);
void bsledge_gripGrabAttack_end(PlayerState*);
void bsledge_startGrab(PlayerState*);
void bsledge_updateGrab(PlayerState*);
extern BsScript _bsledge_gripGrabAttack_getScript(BsScriptType);
void bsledge_exitHang(PlayerState*);
void bsledge_startHang(PlayerState*);
void bsledge_updateHang(PlayerState*);
extern BsScript _bsledge_gripGrabClimb_getScript(BsScriptType);
void bsledge_endMove(PlayerState*);
void bsledge_startMove(PlayerState*);
void bsledge_updateMove(PlayerState*);
extern BsScript _bsledge_gripGrabStart_getScript(BsScriptType);
AssetId bsledge_getAnimation(PlayerState*);
void bsledge_exitIdle(PlayerState*);
void bsledge_startIdle(PlayerState*);
void bsledge_updateIdle(PlayerState*);
extern BsScript _bsledge_gripGrabMove_getScript(BsScriptType);
s32 bsledge_getSubstateSequenceValue(PlayerState*, u8*, u32);
s32 bsledge_getNextSubstate(PlayerState*);
// bsledge_setSubstate
void bsledge_endSubstate(PlayerState*);
void bsledge_initState(PlayerState*);
void bsledge_updateSubstate(PlayerState*);
extern BsScript _bsledge_gripGrabIdle_getScript(BsScriptType);
void _bsledge_endRest(PlayerState*);
void _bsledge_startRest(PlayerState*);
void _bsledge_updateRest(PlayerState*);
extern BsScript _bsledge_entrypoint_8(BsScriptType);

#endif // __BS_LEDGE__
