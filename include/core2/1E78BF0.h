#ifndef __CORE2_1E78BF0_H__
#define __CORE2_1E78BF0_H__

#include "physicstypes.h"
#include "ba/playerstate.h"
#include "ba/anim.h"
#include "ba/data.h"
#include "ba/drone.h"
#include "ba/flag.h"
#include "ba/input.h"
#include "ba/key.h"
#include "ba/physics.h"
#include "ba/roll.h"
#include "ba/yaw.h"
#include "bs/beemain.h"
#include "bs/mum/move.h"
#include "bs/mum/still.h"
#include "ba/physics.h"
#include "bs/state.h"

#include "core1/mlmtx.h"
#include "core2/1E66990.h"
#include "core2/1E6B900.h"
#include "core2/1E6F080.h"
#include "core2/1E75710.h"
#include "core2/1E75920.h"
#include "core2/1E76500.h"
#include "core2/1E76880.h"
#include "core2/1E77A20.h"
#include "core2/1E78170.h"
#include "core2/1E78BF0.h"
#include "core2/1E7BFA0.h"
#include "core2/1E7D460.h"
#include "core2/1E831D0.h"
#include "core2/1E93440.h"
#include "core2/1EA3AA0.h"
#include "core2/1EAD060.h"
#include "core2/1EB2840.h"
#include "core2/1EB5980.h"
#include "core2/1EC3810.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECD170.h"
#include "core2/1ED4E30.h"
#include "core2/1ED68A0.h"
#include "core2/anctrl.h"
#include "fx/airbub.h"
#include "fx/ripple.h"
#include "fx/splash.h"
#include "player.h"

s32 func_8009F300(void);
f32 player_getYawToTarget(PlayerState *);
// func_8009F354
f32 player_calcTimeToFallToHeight(PlayerState *, f32, f32, f32, f32);
s32 player_pushOutOfRotatedBox(PlayerState*, f32*, f32*, f32*, f32*, f32);
s32 player_pushOutOfBox(PlayerState*, s32, s32, f32);
s32 player_pushOutOfCylinder(PlayerState*, f32*, f32, f32, f32, f32);
// player_pushOutOfSphere
s32 player_spawnWaterBubbles(PlayerState *, f32[3], f32);
// player_getTargetOffset
void player_spawnWaterRipple(PlayerState *, s32);
void player_spawnJumpParticles(PlayerState*);
void player_spawnSplash(PlayerState *, s32);
void player_updateStepEffects(PlayerState*);
void func_8009FE78(PlayerState*);
// bs_getTypeOfJump
// func_8009FF00
void baanim_playSpeedScaled(PlayerState*, s32, f32, f32, f32, f32); 
void player_setUpdateTypes(PlayerState *, BaAnimUpdateType anim_update_type, YawType yaw_state, s32 arg2, BaPhysicsType arg3);
void player_updateAimAtTarget(PlayerState*);
// player_aimAtPosition
s32 player_setIdealYawToPosition(PlayerState *, f32[3]);
void player_setDroneAnimation(PlayerState*, AnimCtrl*);
// player_playSoundEffectWithFade
void player_startDeathMusic(PlayerState *);
BanjoStateId bs_getStateFromInput(PlayerState *, BanjoStateId arg1);
BanjoStateId bs_getStateFromPendingFlags(PlayerState *, BanjoStateId arg1);
void player_resetPitchAndRoll(PlayerState *);
void player_exitJiggyDance(PlayerState *);
BanjoStateId bs_getRollOrPackWhackState(PlayerState*, BanjoStateId);
BanjoStateId bs_getTypeOfGroundedAttack(PlayerState*, BanjoStateId);
void player_restoreLastLocation(PlayerState*);

#endif // __CORE2_1E78BF0_H__
