#ifndef __CORE2_1E7BFA0_H__
#define __CORE2_1E7BFA0_H__

#include "common.h"
#include "transformations.h"
#include "ba/playerstate.h"
#include "core2/1E6F080.h"
#include "ba/anim.h"
#include "ba/flag.h"
#include "ba/physics.h"
#include "ba/shake.h"
#include "ba/shoes.h"
#include "ba/snowball.h"
#include "ba/snowball.h"
#include "ba/statetimer.h"
#include "core2/1E66990.h"
#include "core2/1E691A0.h"
#include "core2/1E6B900.h"
#include "core2/1E6F080.h"
#include "core2/1E75920.h"
#include "core2/1E76360.h"
#include "core2/1E76CC0.h"
#include "core2/1E77A20.h"
#include "core2/1E78170.h"
#include "core2/1E78BF0.h"
#include "core2/1E79FD0.h"
#include "core2/1E7BFA0.h"
#include "core2/1E93440.h"
#include "core2/1E99980.h"
#include "core2/1EAD060.h"
#include "core2/1EAD6C0.h"
#include "core2/1EB2840.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ECD170.h"
#include "core2/1ECE0B0.h"
#include "core2/anctrl.h"
#include "fx/splash.h"
#include "player.h"

void player_playStepAtAnimTime(PlayerState *, f32, s32);
void player_setStepFxTypeAtTime(PlayerState *, f32, s32);
void player_freeStepEffects(PlayerState*);
void player_initStepFx(PlayerState*);
void player_updateStepFx(PlayerState*);
void player_resetStepFx(PlayerState*);
void func_800A2EDC(PlayerState*, f32);
void player_playFootstep(PlayerState*, s32);
void player_setStepFxType(PlayerState*, s32);
void player_defragStepFx(PlayerState*);
f32 player_getSpeedModifier(PlayerState*);
void player_getCylinderSize(PlayerState*, f32*, f32*, f32*);
TransformationId player_getTransformation(PlayerState *);
s32 player_getFirstPersonType();
f32 func_800A328C(PlayerState*);
f32 player_getPeakHeightAboveWater(PlayerState *);
void func_800A32C4(PlayerState *, f32[3]);
s32 func_800A32EC(PlayerState*);
ActorMarker* player_getJigsawDanceMarker(PlayerState*);
s32 bs_isBKTogether(PlayerState*);
f32 bs_get_slope_tolerance(PlayerState*);
f32 player_getLongLegDuration(PlayerState *);
void func_800A33A0(PlayerState*, f32*);
void func_800A33CC(PlayerState*, f32*);
void player_setTransformation(PlayerState *, TransformationId);
void func_800A34AC(PlayerState *, f32[3]);
void player_setJigsawDanceMarker(PlayerState*, s32);
void func_800A34E4(PlayerState*, s32);
void player_setRequestedTransformation(PlayerState*,s32);
void player_setFirstPersonActive(PlayerState*, s32);
void player_primeSlopeSlide(PlayerState*);
void player_initState(PlayerState*);
void func_800A38F0(PlayerState *, s32, s32);
void func_800A3904(PlayerState *, s32);
void player_updateMovementEnvironment(PlayerState*);
s32 player_pushOutOfSphere(PlayerState*, f32*, f32, f32, f32);

#endif // __CORE2_1E7BFA0_H__
