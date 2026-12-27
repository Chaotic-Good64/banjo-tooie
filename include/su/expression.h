#ifndef __SU_EXPRESSION_H__
#define __SU_EXPRESSION_H__

#include "common.h"
#include "core1/1E2B200.h"
#include "core2/1E691A0.h"
#include "core2/1EB57A0.h"
#include "core2/1EBA250.h"
#include "core2/1EC8070.h"
#include "core2/1ECB0F0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDCA30.h"
#include "core2/1EDFED0.h"
#include "core2/1EE5DF0.h"
#include "su/expressjoint.h"
#include "su/expressmorph.h"

typedef struct SUEXPRESSION_STRUCT_2 {
	s16 unk0;
	s16 unk2;
	s16 unk4;
	s16 unk6;
	s16 unk8;
	s16 unkA;
	s16 unkC;
	s16 unkE;
	u8 unk10;
	u8 unk11;
	u8 unk12;
	u8 unk13;
}SUEXPRESSION_STRUCT_2;
f32 _suexpression_getTargetHeight(u8);
s32 _suexpression_getBoneOverrideCapacity(u8);
void _suexpression_getTargetPosition(u8, ActorMarker*, f32[3]);
void _suexpression_getBufferSizes(s16, s32*, s32*, s32*);
void _suexpression_updateAnimation(SUEXPRESSION_STRUCT_2*, s16);
void _suexpression_resetMorph(SUEXPRESSION_STRUCT_2*, s32);
void _suexpression_init(SUEXPRESSION_STRUCT_2*, s16, s32, s32, s32);
//Allocate the extra mem for expressions
SUEXPRESSION_STRUCT_2* _suexpression_initActorData(Actor*, s32, s16);
//Deallocate the expression mem if it exists
void _suexpression_free(Actor*, u32);
void _suexpression_reset(SUEXPRESSION_STRUCT_2*);
void _suexpression_update(SUEXPRESSION_STRUCT_2*, ActorMarker*, u32);
void _suexpression_drawMorph(); // called with 1 or 2 args
void _suexpression_setGazeAngleLimits(SUEXPRESSION_STRUCT_2*, f32, f32);
void _suexpression_setGazeJointWeights(SUEXPRESSION_STRUCT_2*, f32, f32);
void _suexpression_setGazeRange(SUEXPRESSION_STRUCT_2*, s32);
void _suexpression_setPlayerGazeSuppression(SUEXPRESSION_STRUCT_2*, s32);
void _suexpression_applyJointRotation(SUEXPRESSION_STRUCT_2*, Actor*);
SUEXPRESSION_STRUCT_2* _suexpression_get(Actor*);
#endif
