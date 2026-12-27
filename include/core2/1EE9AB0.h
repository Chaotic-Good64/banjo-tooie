#ifndef __CORE2_1EE9AB0_H__
#define __CORE2_1EE9AB0_H__

#include <ultra64.h>
#include "ba/playerstate.h"
#include "ba/anim.h"
#include "ba/key.h"
#include "memory.h"
#include "nc/ba/1p.h"
#include "vector.h"
#include "core1/1E2B200.h"
#include "core1/heap.h"
#include "core2/1E6B900.h"
#include "core2/1E7BFA0.h"
#include "core2/1E7E9A0.h"
#include "core2/1EA3AA0.h"
#include "core2/1EAAD80.h"
#include "core2/1EB2840.h"
#include "core2/1EC8070.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECB9F0.h"
#include "core2/1ECE0B0.h"
#include "core2/1EDFED0.h"
#include "core2/1EE92B0.h"
#include "core2/1EEBA50.h"
#include "freelist.h"

void func_801101C0();
// bacamera_setComponentPointers
// bacamera_init
// bacamera_free
// bacamera_updateFocusLookRotation
// bacamera_update
// bacamera_getState
s32 bacamera_setState(PlayerState*, s32);
// bacamera_setActive
// bacamera_setFirstPersonEnabled
#ifndef MERGE_OWN_func_80110730
void bacamera_setSuspended(PlayerState*, s32);
#endif
// bacamera_setPosition
// bacamera_setRotation
// bacamera_getCharacterCoords
// bacamera_getCharacterRotation
// bacamera_getPosition
void bacamera_getRotation(s32, Vec3f*);
// func_80110840
// bacamera_getPositionRotation
// bacamera_isFirstPersonEnabled
// bacamera_isSuspended
// bacamera_getParentCamera
void bacamera_resetToCurrentView(PlayerState*);
void bacamera_resetBehindCharacter(PlayerState*);
// bacamera_resetAtYaw
// bacamera_getRotationToFocus
// bacamera_getLookRotation
// bacamera_getFocusDistanceToPoint
// bacamera_setCharacterInterrupt
void bacamera_startFirstPerson(PlayerState *self);
void bacamera_stopFirstPerson(PlayerState *self);
// bacamera_setDefaultFocusOffset
void bacamera_setFocusOffsetAndYawLimits(PlayerState*, f32, f32, f32, f32);
void func_80110D08();
void bacamera_setDistance(PlayerState*, s32);
void func_80110D58(PlayerState*,f32);
void func_80110D80();
void func_80110DA0();
void func_80110DC0();
void func_80110DE0();
// bacamera_startButtonTurn
s32 bacamera_tryStartButtonTurn();  
s32 bacamera_setNearestZoomLevel(PlayerState*);
// bacamera_defrag
// bacamera_copyState
// bacamera_getPositionOffset
// bacamera_getOffsetPosition
// bacamera_setOffsetPosition
// bacamera_setTargetParams
// func_8011113C
// func_80111144
// func_8011114C
// bacamera_startButtonYawTurn
// bacamera_startButtonPitchTurn
// bacamera_startTurnByAngle
// bacamera_getCharacterYaw
// func_80111310
s32 func_80111340() ;
// bacamera_initFollowSettings
// bacamera_clearFollowVectors
// bacamera_easeRotationToTarget
// func_80111590
// bacamera_isSegmentCrossingPlane
// bacamera_integrateSpring
// bacamera_applySpringFollow
// bacamera_savePreviousPosition
// bacamera_setFollowTarget
// bacamera_updateSpringFollow
// bacamera_setSpringStrength
// bacamera_resetPositionWhenCrossingTarget
// bacamera_updateOffsetSpringFollow
// bacamera_approachPosition
// bacamera_easeHeightToTarget
// bacamera_approachTargetSplitHeight
// bacamera_updateOffsetApproach
// bacamera_setMoveSpeedLimits

#endif // __CORE2_1EE9AB0_H__
