#include "core2/1E78BF0.h"

#define BF0_12C(self) (*(s32 **)((u8 *)(self) + 0x12C))

s32 func_8009F300(void) 
{
    return 0x4;
}

f32 player_getYawToTarget(PlayerState *self) {
    f32 playerPos[3];
    f32 targetPos[3];
    f32 yaw;

    player_getCoords(self, playerPos);
    ml_vec3f_copy_reversed(camera_getPlayerPosition(self), targetPos);
    ml_getYawBetweenIfDistinct(playerPos, targetPos, &yaw);
    return yaw;
}

s32 func_8009F354(PlayerState *arg0)
{
  s32 sp1C;
  if (1)
  {
    if (baflag_isTrue(arg0, BA_FLAG_F) != 0)
    {
      goto block_4;
    }
    baflag_set(arg0, BA_FLAG_F);
  }
  sp1C = _badata_entrypoint_24(arg0);
  if (!sp1C)
  {
  }
  if (bs_getCurrentState(arg0) != sp1C)
  {
    return sp1C;
  }
  block_4:
  return sp1C * 0;

}

f32 player_calcTimeToFallToHeight(PlayerState *self, f32 arg1, f32 arg2, f32 arg3, f32 arg4) {
    f32 time = 0.0f;
    f32 velocity = arg3;

    while (velocity > 0.0f || arg2 < arg1) {
        time += (1.0f / 60.0f);
        arg1 += velocity * (1.0f / 60.0f);
        velocity += arg4 * (1.0f / 60.0f);
    }
    return time;
}

void func_80019CD4();
void mlMtx_applyInverseTransform(f32 position[3], f32 rotation[3], f32 scale, f32 arg3[3]);
void mlMtx_applyTransform(f32 arg0[3], f32 rotation[3], f32 scale, f32 arg3[3]);
void mlMtx_apply_vec3f_restricted(f32[3], f32[3]);
void player_getBoundingBox(PlayerState *, f32 *, f32 *);
s32 ml_isAbsGreater_f(f32, f32);

// Pushes the player out of a moving box, working in the box's own space (player_pushOutOfBox is the fixed-box version).
s32 player_pushOutOfRotatedBox(PlayerState *self, f32 *position, f32 *rotation, f32 *boxMin, f32 *boxMax, f32 speed) {
    f32 local[3];
    f32 playerPos[3];
    f32 playerMax[3];
    f32 playerMin[3];
    f32 push[3];
    f32 overMin;
    f32 overMax;
    f32 maxStep;
    f32 pushX;
    f32 pushZ;

    player_getBoundingBox(self, playerMin, playerMax);
    player_getPendingCoords(self, playerPos);
    func_80019CD4();
    mlMtx_applyInverseTransform(position, rotation, 1.0f, NULL);
    mlMtx_apply_vec3f_restricted(local, playerPos);
    ml_vec3f_add(playerMin, local);
    ml_vec3f_add(playerMax, local);
    if (playerMax[1] <= boxMin[1] || boxMax[1] <= playerMin[1]) {
        return 0;
    }
    overMax = boxMax[0] - playerMin[0];
    overMin = boxMin[0] - playerMax[0];
    if (overMin >= 0.0f || overMax <= 0.0f) {
        return 0;
    }
    pushX = (overMax < -overMin) ? overMax : overMin;
    overMax = boxMax[2] - playerMin[2];
    overMin = boxMin[2] - playerMax[2];
    if (overMin >= 0.0f || overMax <= 0.0f) {
        return 0;
    }
    pushZ = (overMax < -overMin) ? overMax : overMin;
    maxStep = time_getDelta() * speed;
    if (ml_isAbsGreater_f(pushX, pushZ)) {
        ml_vec3f_assign_value(push, 0.0f, 0.0f, ml_clamp_abs_f(pushZ, maxStep));
    } else {
        ml_vec3f_assign_value(push, ml_clamp_abs_f(pushX, maxStep), 0.0f, 0.0f);
    }
    ml_vec3f_add(local, push);
    func_80019CD4();
    mlMtx_applyTransform(position, rotation, 1.0f, NULL);
    mlMtx_apply_vec3f_restricted(playerPos, local);
    player_setPendingCoords(self, playerPos);
    return 1;
}

void player_getBoundingBox(PlayerState *, f32 *, f32 *);
s32 ml_isAbsGreater_f(f32, f32);

s32 player_pushOutOfBox(PlayerState *arg0, s32 arg1, s32 arg2, f32 arg3) {
    f32 sp54[3];
    f32 sp48[3];
    f32 sp3C[3];
    f32 sp30[3];
    f32 temp_f2;
    f32 temp_f0;
    f32 sp24;
    f32 sp20;
    f32 sp1C;

    player_getBoundingBox(arg0, sp3C, sp48);
    player_getPendingCoords(arg0, sp54);
    ml_vec3f_add(sp3C, sp54);
    ml_vec3f_add(sp48, sp54);
    if (sp48[1] <= ((f32 *) arg1)[1] || ((f32 *) arg2)[1] <= sp3C[1]) {
        return 0;
    }
    temp_f0 = ((f32 *) arg2)[0] - sp3C[0];
    temp_f2 = ((f32 *) arg1)[0] - sp48[0];
    if (temp_f2 >= 0.0f || temp_f0 <= 0.0f) {
        return 0;
    }
    sp20 = (temp_f0 < -temp_f2) ? temp_f0 : temp_f2;
    temp_f0 = ((f32 *) arg2)[2] - sp3C[2];
    temp_f2 = ((f32 *) arg1)[2] - sp48[2];
    if (temp_f2 >= 0.0f || temp_f0 <= 0.0f) {
        return 0;
    }
    sp1C = (temp_f0 < -temp_f2) ? temp_f0 : temp_f2;
    sp24 = time_getDelta() * arg3;
    if (ml_isAbsGreater_f(sp20, sp1C)) {
        ml_vec3f_assign_value(sp30, 0.0f, 0.0f, ml_clamp_abs_f(sp1C, sp24));
    } else {
        ml_vec3f_assign_value(sp30, ml_clamp_abs_f(sp20, sp24), 0.0f, 0.0f);
    }
    ml_vec3f_add(sp54, sp30);
    player_setPendingCoords(arg0, sp54);
    return 1;
}

s32 player_pushOutOfCylinder(PlayerState *arg0, f32 *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5) {
    f32 sp64;
    f32 pad[2];
    f32 sp58;
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    f32 sp40[3];
    f32 sp34[3];

    player_getCylinderSize(arg0, &sp54, &sp50, &sp4C);
    player_getPendingCoords(arg0, sp40);
    sp4C *= 0.5f;
    if (sp40[1] + sp50 + sp4C < arg1[1] + arg3) {
        return 0;
    }
    if (arg1[1] + arg2 < sp40[1] + sp50 - sp4C) {
        return 0;
    }
    ml_vec3f_assign_value(sp34, sp40[0] - arg1[0], 0.0f, sp40[2] - arg1[2]);
    arg3 = sp34[0] * sp34[0] + sp34[1] * sp34[1] + sp34[2] * sp34[2];
    sp64 = arg4 + sp54;
    if (sp64 * sp64 < arg3) {
        return 0;
    }
    arg3 = sqrtf(arg3);
    sp58 = ml_min_f(time_getDelta() * arg5, sp64 - arg3);
    if (arg3 == 0.0f) {
        ml_vec3f_assign_value(sp34, rand_f(), 0.0f, rand_f());
    }
    ml_vec3f_set_length(sp34, sp58);
    ml_vec3f_add(sp40, sp34);
    player_setPendingCoords(arg0, sp40);
    return 1;
}

f32 sqrtf(f32);
void player_getSphereSize(PlayerState *self, f32 *arg1, f32 *arg2);

s32 player_pushOutOfSphere(PlayerState *self, f32 *arg1, f32 arg2, f32 arg3, f32 arg4) {
    f32 maxDistance;
    f32 distance;
    f32 pad;
    f32 step;
    f32 sp5C;
    f32 sp58;
    f32 position[3];
    f32 diff[3];
    f32 sp34[3];

    ml_vec3f_assign_value(sp34, arg1[0], arg1[1] + arg2, arg1[2]);
    player_getSphereSize(self, &sp5C, &sp58);
    player_getPendingCoords(self, position);
    ml_vec3f_assign_value(diff, position[0] - sp34[0], position[1] + sp58 - sp34[1], position[2] - sp34[2]);
    distance = diff[0] * diff[0] + diff[1] * diff[1] + diff[2] * diff[2];
    maxDistance = arg3 + sp5C;
    if (maxDistance * maxDistance < distance) {
        return 0;
    }
    distance = sqrtf(distance);
    step = ml_min_f(time_getDelta() * arg4, maxDistance - distance);
    if (distance == 0.0f) {
        ml_vec3f_assign_value(diff, rand_f(), rand_f(), rand_f());
    }
    ml_vec3f_set_length(diff, step);
    ml_vec3f_add(position, diff);
    player_setPendingCoords(self, position);
    return 1;
}

s32 player_spawnWaterBubbles(PlayerState *self, f32 *pos, f32 arg2) {
    return _fxairbub_spawnBubbles(pos, arg2, player_getWaterHeight(self), 1.0f);
}

void player_getTargetOffset(PlayerState *self, f32 *diff) {
    f32 playerPos[3];
    f32 targetPos[3];

    player_getCoords(self, playerPos);
    ml_vec3f_copy_reversed(camera_getPlayerPosition(self), targetPos);
    ml_getdiff_vec3f(diff, targetPos, playerPos);
}

void player_spawnWaterRipple(PlayerState *self, s32 arg1) {
    f32 pos[3];

    player_getCoords(self, pos);
    pos[1] = player_getWaterHeight(self);
    _fxripple_spawnAndEmitOnSurface(arg1, pos, player_getGroundTriangleData(self));
}

extern s32 D_80119220[];

void player_spawnJumpParticles(PlayerState *arg0) {
    f32 position[3];

    player_getCoords(arg0, position);
    position[0] += rand_fBounded(-30.0f, 30.0f);
    position[1] += rand_fBounded(95.0f, 105.0f);
    position[2] += rand_fBounded(-30.0f, 30.0f);
    particleEmitter_spawnFromCommands(position, NULL, 1.0f, 1, D_80119220);
}

void player_spawnSplash(PlayerState *self, s32 arg1) {
    f32 position[3];
    f32 yaw;
    unkStruct800BA198 *emitter;

    if (player_isOverWater(self)) {
        if (arg1) {
            func_80092C24(self, position);
        } else {
            func_80092C00(self, position);
        }
        position[1] = player_getWaterHeight(self);
        yaw = yaw_get(self);
        emitter = (unkStruct800BA198 *) _fxsplash_spawn(position, 8.0f);
        particleEmitter_setSphericalVelocityRange(emitter, -140, yaw - 35.0f, 200, -120, yaw + 35.0f, 250);
        particleEmitter_emitN(emitter, 3);
        particleEmitter_setSphericalVelocityRange(emitter, -100, yaw - 35.0f, 300, -90, yaw + 35.0f, 400);
        particleEmitter_emitN(emitter, 2);
    }
}

void player_updateStepEffects(PlayerState* arg0)
{
    player_updateStepFx(arg0);
}

void func_8009FE78(PlayerState *self) {
    *BF0_12C(self) = 0;
}

enum bs_state_e bs_getTypeOfJump(PlayerState *self) {
    if (bakey_held(self, BUTTON_Z) && player_canFlapFlip((s32) self)) {
        return BS_STATE_12_FLAP_FLIP;
    }
    if (baflag_isTrue(self, BA_FLAG_2_ON_SPRING_PAD)) {
        return BS_STATE_5_JUMP;
    }
    if (player_canFly(self)) {
        return BS_STATE_23_FLIGHT_LAUNCH;
    }
    return BS_STATE_5_JUMP;
}

void func_8009FF00(PlayerState *self) {
    void (*callback)(PlayerState *, f32) = (void (*)(PlayerState *, f32))_badata_getMovementCallback(self);

    if (callback != NULL) {
        callback(self, baphysics_get_horizontal_velocity(self));
    }
}

void baanim_playSpeedScaled(PlayerState *self, s32 anim_index, f32 arg2, f32 arg3, f32 arg4, f32 arg5) {
    AnimCtrl *ctrl = baanim_getAnimCtrlPtr(self);

    if (anctrl_getIndex(ctrl) != anim_index) {
        anctrl_setIndex(ctrl, anim_index);
        anctrl_start(ctrl);
    }
    baanim_setUpdateType(self, BAANIM_UPDATE_2_SCALE_HORZ);
    baanim_setDurationRange(self, 0.2345f, 3.9876f);
    baanim_setSpeedDurationRange(self, arg2, arg3, arg4, arg5);
}

void player_setUpdateTypes(PlayerState *self, BaAnimUpdateType anim_update_type, YawType yaw_state, s32 arg3, BaPhysicsType physics_type) {
    baanim_setUpdateType(self, anim_update_type);
    yaw_setUpdateType(self, yaw_state);
    yaw_setStickMode(self, arg3);
    baphysics_set_type(self, physics_type);
}

void player_aimAtPosition(PlayerState *, f32 *);

void player_updateAimAtTarget(PlayerState *self) {
    f32 pos[3];

    if (bs_getControlState(self) && bs_getControlPosition(self, pos)) {
        player_aimAtPosition(self, pos);
    }
}

void player_aimAtPosition(PlayerState *self, f32 *target)
{
    f32 position[3];
    f32 angles[3];

    player_getCoords(self, position);
    ml_getAnglesBetween(position, target, angles);
    bapitch_setIdeal(self, -angles[0]);
    yaw_setIdeal(self, angles[1]);
    baroll_setIdeal(self, 0.0f);
}

s32 player_setIdealYawToPosition(PlayerState *self, f32 *target) {
    f32 playerPos[3];
    f32 angles[3];

    player_getCoords(self, playerPos);
    ml_getAnglesBetween(playerPos, target, angles);
    yaw_setIdeal(self, angles[1]);
}

void player_setDroneAnimation(PlayerState *self, AnimCtrl *anctrl) {
    f32 duration;
    s32 index;

    _badata_getDroneAnim(self, &index, &duration);
    anctrl_setIndex(anctrl, index);
    anctrl_setDuration(anctrl, duration);
}


void player_playSoundEffectWithFade(s32 arg0) {
    comusic_fadeInactiveTracks(0, 0xFA0);
    soundEffect_play(arg0);
}

void player_startDeathMusic(PlayerState *arg0) {
    s32 sp1C;

    sp1C = _badata_getDeathMusicTrack();
    if (game_isReplayMinigame() != 0) {
        if (comusic_isTrackQueued(sp1C) == 0) {
            player_playSoundEffectWithFade(sp1C);
        }
    } else if (baflag_isTrue(arg0, 0x41) == 0) {
        baflag_set(arg0, 0x41);
        player_playSoundEffectWithFade(sp1C);
        comusic_stopTracks();
    }
}
/* Warning: struct ba_alarm_s is not defined (only forward-declared) */
/* Warning: struct ba_boost_s is not defined (only forward-declared) */
/* Warning: struct ba_buzz_s is not defined (only forward-declared) */
/* Warning: struct ba_van_s is not defined (only forward-declared) */
/* Warning: struct ba_wandglow_s is not defined (only forward-declared) */
/* Warning: struct ba_washer_s is not defined (only forward-declared) */
/* Warning: struct ba_wobble_s is not defined (only forward-declared) */

enum bs_state_e bs_getStateFromInput(PlayerState *self, enum bs_state_e arg1) {
    if (baflag_isTrue(self, BA_FLAG_F)) {
        return arg1;
    }
    if (bakey_pressed(self, BUTTON_A)) {
        arg1 = bs_getTypeOfJump(self);
    }
    if (bakey_pressed(self, BUTTON_B)) {
        arg1 = bs_getTypeOfGroundedAttack(self, arg1);
    }
    if (bakey_held(self, BUTTON_Z) && bainput_should_beak_barge(self)) {
        arg1 = 0x13;
    }
    if (bainput_should_enter_first_person(self)) {
        arg1 = _badrone_entrypoint_24(self);
    }
    if (bs_slideTimerActive(self)) {
        arg1 = _badrone_entrypoint_25(self);
    }
    return arg1;
}

BanjoStateId bs_getStateFromPendingFlags(PlayerState* arg0, BanjoStateId arg1)
{
	TransformationId sp24;

	sp24 = player_getTransformation(arg0);
	if (!player_isStable(arg0))
	{
		return arg1;
	}
	if (baflag_isTrue(arg0, BA_FLAG_19) != 0)
	{
		arg1 = _badrone_entrypoint_28(arg0);
	}
	if (baflag_isTrue(arg0, BA_FLAG_1A) != 0)
	{
		arg1 = 0x34;
	}
	if (baflag_isTrue(arg0, BA_FLAG_E_TOUCHING_WADING_BOOTS) != 0)
	{

		if (sp24 == TRANSFORM_B_KAZOOIE)
		{
			arg1 = BS_STATE_47_KAZ_WADING_BOOTS_START;
		}
		else
		{
			arg1 = BS_STATE_25_WADING_BOOTS_START;
		}
	}
	if (((baflag_isTrue(arg0, BA_FLAG_10_TOUCHING_TURBO_TRAINERS) != 0) || (baflag_isTrue(arg0, 0x37) != 0) || (baflag_isTrue(arg0, 0x38) != 0)) && (sp24 != TRANSFORM_B_KAZOOIE) && (bs_hasCurrentStateFlags(arg0, 0x40) == 0)) {
		arg1 = BS_STATE_14_TTROT_ENTER;
	}
	if (baflag_isTrue(arg0, BA_FLAG_6) != 0)
	{
		arg1 = 0x53;
	}
	if (baflag_isTrue(arg0, BA_FLAG_7) != 0)
	{
		arg1 = 0x44;
	}
	if (baflag_isTrue(arg0, BA_FLAG_14_LOSE_BOGGY_RACE) != 0)
	{
		arg1 = 0x53;
	}
	baflag_clear(arg0, BA_FLAG_F);

	return arg1;
}

void player_resetPitchAndRoll(PlayerState *self) {
    bapitch_setIdeal(self, 0.0f);
    bapitch_applyIdeal(self);
    baroll_setIdeal(self, 0.0f);
    baroll_applyIdeal(self);
}


void player_exitJiggyDance(PlayerState *arg0) {
    if (baflag_isFalse(arg0, BA_FLAG_7) == 0) {
        if ((baflag_isTrue(arg0, BA_FLAG_F) != 0) && (baflag_isFalse(arg0, BA_FLAG_6) != 0) && (baflag_isFalse(arg0, BA_FLAG_14_LOSE_BOGGY_RACE) != 0)) {
            baflag_clear(arg0, BA_FLAG_F);
        }
        baflag_clear(arg0, BA_FLAG_7);
        _bsjig_exitDance(arg0);
        soundEffect_play(5);
    }
}
/* Warning: struct ba_alarm_s is not defined (only forward-declared) */
/* Warning: struct ba_boost_s is not defined (only forward-declared) */
/* Warning: struct ba_buzz_s is not defined (only forward-declared) */
/* Warning: struct ba_van_s is not defined (only forward-declared) */
/* Warning: struct ba_wandglow_s is not defined (only forward-declared) */
/* Warning: struct ba_washer_s is not defined (only forward-declared) */
/* Warning: struct ba_wobble_s is not defined (only forward-declared) */

BanjoStateId bs_getRollOrPackWhackState(PlayerState *arg0, BanjoStateId arg1) {
    if (player_isSplitUp(arg0)) {
        if (player_canPackWhack(arg0)) {
            return 0xE4;
        }
        return arg1;
    } else if (player_canRoll(arg0)) {
        return 0x31;
    } else {
        return arg1;
    }
    return arg1;
}

BanjoStateId bs_getTypeOfGroundedAttack(PlayerState* arg0, BanjoStateId arg1)
{
	if (player_isSplitUp(arg0))
	{
		if (player_canPackWhack(arg0) != 0)
		{
			return BS_STATE_E4_PACK_WHACK;
		}

		return arg1;
	}
	//We Can Peck
	if (player_canPeck(arg0) != 0)
	{
		//Is Dragon Kazooie
		if (bs_getDragonKazooieState())
		{
			return BS_STATE_18A_FLAMETHROWER;
		}
		return BS_STATE_6_PECK;
	}
	return arg1;
}

void player_restoreLastLocation(PlayerState *arg0)
{
  s16 sp2E;
  s16 sp2C;
  s16 sp2A;
  s16 sp28;
  s32 sp18;
  s16 var_v0;
  s32 sp1C;
  s32 var_a0;
  sp2E = 0;
  sp2C = 0;
  func_800F9110(1);
  if (game_isDemoActive() != 0)
  {
    game_requestSave();
    return;
  }
  if (player_isSplitUp(arg0) != 0)
  {
    character_restoreSplitPositions();
    if (character_hasStoredTransform(0xA) != 0)
    {
      var_a0 = 0xA;
    }
    else
    {
      var_a0 = 0xB;
    }
    sp18 = var_a0;
    sp2E = bs_getSoloSpawnPos(var_a0, &sp1C);
    if (map_getCurrent() != sp2E)
    {
      var_v0 = character_getStoredReturnMap(sp18);
    }
    else
    {
      var_v0 = map_getReturnMap();
    }
    sp2C = var_v0;
  }
  if (sp2E != 0)
  {
    bs_addReturnLocation(sp2E, sp2C);
  }
  bs_getReturnLocation(&sp2A, &sp28);
  if (sp2E != 0)
  {
    bs_removeReturnLocation();
  }
  map_startTransitionToTarget(sp2A, sp28, 1);
}
