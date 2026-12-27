#ifndef __CORE2_1E6B900_H__
#define __CORE2_1E6B900_H__

#include <ultra64.h>

#include "ba/playerstate.h"
#include "ba/physics.h"
#include "core2/anctrl.h"

#include "core2/1E64F00.h"
#include "core2/1E75B90.h"
#include "core2/1E79FD0.h"
#include "core2/1E7BAB0.h"
#include "core2/1E7D460.h"
#include "core2/1E7F6A0.h"
#include "core2/1E80A70.h"
#include "core2/1E875C0.h"
#include "core2/1E8A670.h"
#include "core2/1E8BFE0.h"
#include "core2/1EAAD80.h"
#include "core2/1EABAC0.h"
#include "core2/1EAF950.h"
#include "core2/1EB57A0.h"
#include "core2/1EB5E70.h"
#include "core2/1EBA250.h"
#include "core2/1ECBCC0.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED9D70.h"
#include "core2/1EE1510.h"
#include "ba/preload.h"
#include "gc/egg.h"
#include "ba/egg/fire.h"
#include "core1/mlmtx.h"
#include "ba/backpack.h"
#include "ba/roll.h"
#include "ba/input.h"
#include "ba/invisible.h"
#include "ch/baddiesetup.h"

s32 player_getModelAlpha(PlayerState*);
void player_drawModel(PlayerState*, GraphicsBuffers*);
void player_setBackpackDrawEnabled(PlayerState*, s32);
void player_setModelTintEnabled(PlayerState*, s32);
void player_setModelTint(PlayerState*, s32, s32, s32, s32);
void player_updateTransformationModel(PlayerState*);
void func_80092864(PlayerState *, f32);
void player_setCharacterShadowEnabled(PlayerState *, s32);
void player_initModel(PlayerState*);
void player_freeModel(PlayerState*);
void player_clearCharacterActor(PlayerState*);
void player_resetBoneOverrides(PlayerState*);
Unkfunc_800E0960_1 *player_getBoneOverrides(PlayerState *);
void *player_loadModel(PlayerState *, s32);
s32 player_getCurrentModel(PlayerState*);
f32 player_getBoundingSphere(PlayerState*, f32*);
s32 player_isModelYawOverrideEnabled(PlayerState*);
f32 player_getModelYawOverride(PlayerState*);
f32 player_getModelScale(PlayerState*);
f32 player_getModelYaw(PlayerState *);
f32 player_getModelPivotYaw(PlayerState *);
void func_80092C00(PlayerState*, f32[3]);
void func_80092C24(PlayerState*, f32[3]);
void func_80092C48(PlayerState*, f32[3]);
void func_80092C6C(PlayerState*, f32*);
void player_getRefPointPosition(PlayerState*, f32*, s32);
s32 player_getValidReferencePointPosition(PlayerState*, f32*, s32);
void player_getModelOffset(PlayerState*, f32*);
void player_getMidpointBetweenRefPoints(PlayerState*, f32[3]);
void func_80092D9C(PlayerState*, f32[3]);
void func_80092DC0(PlayerState*, f32[3]);
void func_80092DE4(PlayerState*, f32[3]);
void func_80092E08(PlayerState*, f32[3]);
void func_80092E2C(PlayerState*, f32[3]);
s32 player_getModelYawMode(PlayerState*);
void func_80092E5C(PlayerState*, f32[3]);
s32 player_getModelMatrices(PlayerState*);
s32 player_isModelDrawEnabled(PlayerState*);
s32 player_isOwnViewportModelEnabled(PlayerState*);
void player_setModelAlpha(PlayerState*, s32);
void player_setModelAsset(PlayerState*, s32);
void player_setModelVariant(PlayerState*, s32);
void player_setViewModelVariant(PlayerState*, s32);
void player_setModelMode(PlayerState*, s32);
void player_setModelScale(PlayerState*, f32);
void player_setModelYaw(PlayerState*, f32);
void player_setModelYawOverride(PlayerState*, f32);
void player_setModelYawOverrideEnabled(PlayerState*, s32);
void player_setModelYawOffset(PlayerState*, f32);
void player_setTargetModelPivotYaw(PlayerState*, f32);
void player_setModelOffset(PlayerState*, f32[3]);
void player_setModelOffsetY(PlayerState*, f32);
void player_setModelDrawEnabled(PlayerState*, s32);
void player_setOwnViewportModelEnabled(PlayerState*, s32);
void player_updateModelPivotYaw(PlayerState*);
void player_updateModel(PlayerState*);
void player_defragRefPoints(PlayerState*);
void player_transformPoint(PlayerState*, s32, s32);
void player_resetModelState(PlayerState*);
void func_80093584(PlayerState*); 
void player_setViewModelDrawEnabled(PlayerState*, s32);
void func_80093700(PlayerState*, s32);
s32 player_isModelMode(PlayerState*, s32);
void* player_loadVertexModelAsset(PlayerState*,s32);
s32 player_hasFlag(PlayerState*, s32);
void player_updateEggSelection(PlayerState*);
s32 player_getEggCapacity(PlayerState *, s32);
s32 player_getEggAvailability(PlayerState*, s32);
//Get Current Egg Type

s32 player_getCurrentEggType(PlayerState *);
void player_resetEggSelection(PlayerState*);
void player_resetEggFlags(PlayerState*);
void player_setModelFlags(PlayerState*, s32);
void player_setFlag(PlayerState *, s32, s32);
void player_updateEggInventory(PlayerState*);
void player_updateEggSelectionInput(PlayerState*);
int player_isFiringEgg(PlayerState*);
s32 player_selectNextEgg(PlayerState*);

//Show amount of eggs for currently selected egg type

void player_showEggInventory(PlayerState*);
s32 player_canFireEgg(PlayerState *);
//Do we have eggs for current type
s32 player_hasEggs(PlayerState *);
#ifndef MERGE_OWN_func_80094C0C
void player_removeEgg(PlayerState*);
#endif
s32 player_getEggType(PlayerState*, s32);
void player_showUnlockedEggInventory(PlayerState*);
s32 player_areEggsVisible(PlayerState*);
void egg_playSwapSound(s32);
// This might return a s32 instead of a PlayerState pointer

void * modelbin_getSkeleton(ModelBin *model);

#endif // __CORE2_1E6B900_H__
