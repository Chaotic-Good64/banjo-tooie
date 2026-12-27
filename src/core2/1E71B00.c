#include "core2/1E71B00.h"

extern s32 D_80117EB0;


#define OFS(self, off, type) (*(type *)((u8 *)(self) + (off)))

void bs_setClimbSurface(PlayerState *, f32 *, f32 *, f32, s32, s32);


s32 func_80098210() 
{
    return sizeof(ba_unknown_AC_s);
}

void boneTransformList_getScale(s32, s32, f32 *);
void boneTransformList_setTranslation(s32, s32, f32 *);
void boneTransformList_setRotationEuler(s32, s32, f32 *);

void player_updateModelPose(PlayerState *self, s32 arg1) {
    f32 sp34[3];

    switch (player_getCurrentModel(self)) {
        case 0x607:
        case 0x608:
            if (self->unkAC->unk28) {
                ml_vec3f_clear(sp34);
                sp34[0] = self->unkAC->unk0[0];
                boneTransformList_setRotationEuler(arg1, 0x2C, sp34);
                sp34[0] = self->unkAC->unk0[1];
                boneTransformList_setRotationEuler(arg1, 0x2D, sp34);
                sp34[0] = self->unkAC->unk0[2];
                boneTransformList_setRotationEuler(arg1, 0x2E, sp34);
                sp34[0] = self->unkAC->unk0[3];
                boneTransformList_setRotationEuler(arg1, 0x3D, sp34);
            }
            if (self->unkAC->unk2A) {
                boneTransformList_setScale(arg1, 0x3C, self->unkAC->unk1C);
            }
            if (self->unkAC->unk29) {
                boneTransformList_setTranslation(arg1, 0x3C, self->unkAC->unk10);
                if (self->unkAC->unk10[0] == self->unkAC->unk10[1] && self->unkAC->unk10[1] == self->unkAC->unk10[2] && self->unkAC->unk10[2] == 1.0f) {
                    self->unkAC->unk29 = FALSE;
                }
            }
            if (self->unkAC->unk2C != 1.0f) {
                boneTransformList_getScale(arg1, 0x6C, sp34);
                ml_vec3f_assign_value(sp34, self->unkAC->unk2C * sp34[0], self->unkAC->unk2C * sp34[1], self->unkAC->unk2C * sp34[2]);
                boneTransformList_setScale(arg1, 0x6C, sp34);
            }
            break;
        case 0x61C:
        case 0x623:
            break;
    }
}

extern f32 D_80117E90;
extern f32 D_80117E9C;

void player_initModelPose(PlayerState *arg0) {
    player_setModelPoseFlags(arg0, 0, 0);
    player_setModelPoseValues(arg0, 0.0f, 0.0f, 0.0f, 0.0f);
    player_setModelPoseColor((u8 *) arg0, &D_80117E9C);
    player_setModelPoseOffset(arg0, &D_80117E90);
    player_setModelPoseScale(arg0, 1.0f);
}
/* Warning: struct ba_boost_s is not defined (only forward-declared) */
/* Warning: struct ba_buzz_s is not defined (only forward-declared) */
/* Warning: struct ba_van_s is not defined (only forward-declared) */
/* Warning: struct ba_wandglow_s is not defined (only forward-declared) */
/* Warning: struct ba_washer_s is not defined (only forward-declared) */

void player_setModelPoseFlags(PlayerState* self, s32 arg1, s32 arg2) {
    self->unkAC->unk28 = arg1;
    self->unkAC->unk2A = arg2;
}

void player_setModelPoseValues(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4) {
    (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + 0xAC))) + 0)) = arg1;
    (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + 0xAC))) + 4)) = arg2;
    (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + 0xAC))) + 8)) = arg3;
    (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + 0xAC))) + 0xC)) = arg4;
}

void player_setModelPoseOffset(PlayerState *self, f32 *src) {
    ml_vec3f_copy((f32 *)(OFS(self, 0xAC, u8 *) + 0x1C), src);
}

void player_setModelPoseColor(u8 *arg0, f32 *arg1) {
    *(*(u8 **)(arg0 + 0xAC) + 0x29) = 1;
    ml_vec3f_copy((f32 *)(*(u8 **)(arg0 + 0xAC) + 0x10), arg1);
}

void player_setModelPoseScale(PlayerState* self, f32 arg1) {
    self->unkAC->unk2C = arg1;
}
s32 func_80098530() 
{
    return sizeof(ba_unknown_E0_s);
}

void bs_resetClimbState(PlayerState* arg0) {
	ml_vec3f_clear(arg0->unkE0->climbBase);
	ml_vec3f_clear(arg0->unkE0->climbTop);
	arg0->unkE0->shouldLatch = 0;
	arg0->unkE0->climbStaleTimer = 0.0f;
	arg0->unkE0->unk2F = 0;
}

void player_getClimbBase_pos(PlayerState* arg0, f32* arg1) {
	ml_vec3f_copy(arg1, arg0->unkE0->climbBase);
}

f32 player_getClimbBase_height(PlayerState* self) {
    return self->unkE0->climbBase[1];
}

s32 bs_findClimbSurface(PlayerState* arg0, f32* arg1)
{
	Prop* prop;

	player_getCoords(arg0, arg1);
	prop = _gccubesearch_findNearestPropHorizontal(&D_80117EB0, (s32)arg1);
	if (prop == NULL) {
		return 0;
	}
	_nodeprop_getPosition(prop, arg1);
	return 1;
}

f32 player_getLadderAngle(PlayerState* self) {
    return self->unkE0->ladderAngle;
}

s32 player_getClimbType(PlayerState* self) {
    return self->unkE0->climbType;
}

f32 player_getPoleThickness(PlayerState* self) {
    return self->unkE0->poleThickness;
}

s32 func_80098634(PlayerState* self) {
    return self->unkE0->unk2F;
}

s32 func_80098640(PlayerState* self) {
    return self->unkE0->unk2D;
}

f32 player_getClimbTop_height(PlayerState* self) {
    return self->unkE0->climbTop[1];
}

void bs_setClimbSurface(PlayerState* arg0, f32 arg1[3], f32 arg2[3], f32 arg3, s32 arg4, s32 arg5)
{
	if (arg0->unkE0->climbStaleTimer > 0.0f && arg0->unkE0->unk1C[0] == arg1[0] && arg0->unkE0->unk1C[1] == arg1[1] && arg0->unkE0->unk1C[2] == arg1[2])
	{
		return;
	}

	ml_vec3f_copy(arg0->unkE0->climbBase, arg1);
	ml_vec3f_copy(arg0->unkE0->climbTop, arg2);
	arg0->unkE0->poleThickness = arg3;
	arg0->unkE0->unk2D = arg4;
	arg0->unkE0->unk2F = arg5;
	arg0->unkE0->shouldLatch = 1;
}

void player_startPoleClimb(PlayerState* arg0, f32* bottom, f32* top, f32 thickness, s32 arg4, s32 arg5)
{
	bs_setClimbSurface(arg0, bottom, top, thickness, arg4, arg5);
	arg0->unkE0->climbType = 1;
}

void player_startLadderClimb(PlayerState* arg0, f32* bottom, f32* top, f32 thickness, s32 arg4, s32 arg5, f32 ladderAngle)
{
	bs_setClimbSurface(arg0, bottom, top, thickness, arg4, arg5);
	arg0->unkE0->climbType = 2;
	arg0->unkE0->ladderAngle = ladderAngle;
}

void bs_updateClimbState(PlayerState* arg0)
{
	arg0->unkE0->climbStaleTimer = ml_max_f(arg0->unkE0->climbStaleTimer - time_getDelta(), 0.0f);
	if ((arg0->unkE0->shouldLatch != 0) && (ability_getValue(ABILITY_05_BK_CLIMB_TREES)))
	{
		bs_checkInterrupt(arg0, 0xC);
	}
	arg0->unkE0->shouldLatch = 0;
}

void player_exitPoleClimb(PlayerState* arg0) {

    arg0->unkE0->shouldLatch = 0;
    ml_vec3f_copy(arg0->unkE0->unk1C, arg0->unkE0->climbBase);
    arg0->unkE0->climbStaleTimer = 0.6f;
}