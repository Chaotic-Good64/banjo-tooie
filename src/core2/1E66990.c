#include "core2/1E66990.h"


//Can Beak Barge
int player_canBeakBarge(PlayerState* arg0)
{
	return ability_getValue(ABILITY_00_BK_BEAK_BARGE) && (bs_isBKTogether(arg0) != 0);
}

//Can Beak Bomb
int player_canBeakBomb(PlayerState* arg0)
{
	return ability_getValue(ABILITY_01_BK_BEAK_BOMB) && baflag_isFalse(arg0, 0x39) && (bs_isBKTogether(arg0) || player_getTransformation(arg0) == TRANSFORM_B_KAZOOIE);
}

//Can Beak Bust
int player_canBeakBust(PlayerState* arg0) {
	return ability_getValue(ABILITY_02_BK_BEAK_BUSTER) && (bs_isBKTogether(arg0) != 0);
}


int func_8008D18C(PlayerState* arg0)
{
	return ability_getValue(ABILITY_03_UNK);
}

//Can Peck
int player_canPeck(PlayerState* arg0) {
	return ability_getValue(ABILITY_04_BK_STANDING_PECK) && (bs_isBKTogether(arg0) != 0);
}

//Can Climb
int player_canClimb(PlayerState* arg0)
{
	return ability_getValue(ABILITY_05_BK_CLIMB_TREES);
}

//Can Dive
int player_canDive(PlayerState* arg0) {

	return ability_getValue(ABILITY_0F_BK_DIVING) && player_getWaterHeight(arg0) - player_getGroundHeight(arg0) > 100.0f;
}

//Can Use Eggs
s32 player_canEggShoot(PlayerState* arg0)
{
    TransformationId temp_v0;

	if (ability_getValue(ABILITY_06_BK_USE_EGGS) == 0)
	{
        return 0;
    }
    if (flag_getValue(FLAG2_6B6_UNK) != 0)
    {
        return 0;
    }
    temp_v0 = player_getTransformation(arg0);
    if (((temp_v0 == TRANSFORM_1_BK) || (temp_v0 == TRANSFORM_A_BANJO)) && (bs_isBKTogether(arg0) == 0)) {
        return 0;
    }
    return 1;
}

//Can use feathery flap
int player_canFeatheryFlap(PlayerState* arg0) {
    return baflag_isFalse(arg0, BA_FLAG_12_HAS_FLAPPED)
        && baflag_isFalse(arg0, BA_FLAG_5_HAS_PECKED)
		&& ability_getValue(ABILITY_07_BK_FEATHERY_FLAP)
		&& bs_isBKTogether(arg0);
}

//Can use flap flip
int player_canFlapFlip(s32 arg0) {
	return ability_getValue(ABILITY_08_BK_FLAP_FLIP) && bs_isBKTogether(arg0);
}

//Can Fly
int player_canFly(PlayerState* arg0) {
	return baflag_isTrue(arg0, BA_FLAG_1_ON_FLIGHT_PAD) && ability_getValue(ABILITY_09_BK_FLYING) && character_includedInTransformMask(arg0->unk184, ALLOW_KAZOOIE | ALLOW_BK);
}

int player_shouldRejoin(PlayerState* self)
{
    f32 sp34[3];
    s32 sp30;
    f32 sp24[3];
    s32 pad;
    if ((bs_getSplitStatus() == SPLIT_STATE_SPLIT) && (_character_soloCharactersExist()))
    {
        if (player_getPackMode(self))
        {
            return 0;
        }
        if (character_isSwapInProgress())
        {
            return 0;
        }
        switch (bs_getCurrentState(self))
        {
        case 0xB9:
        case 0xBA:
            return 0;
        }
        sp30 = _duo_getOtherCharacter(self);
        if (!player_isStable(self) || !character_isStable(sp30))
        {
            return 0;
        }
        if (!func_800F6774(character_getActiveIndex()))
        {
            return 0;
        }
        player_getCoords(self, sp24);
        character_getCoords(_duo_getOtherCharacter(self), sp34);
        return ml_vec3f_distance_sq(sp24, sp34) < 8100.0f;
    }
    return 0;
}

//Can Full Jump Height
s32 player_canFullJump(PlayerState* arg0)
{
	return ability_getValue(ABILITY_0A_BK_FULL_JUMP_HEIGHT);
}

//Can Pack Whack
int player_canPackWhack(PlayerState* arg0) {
	return ability_getValue(ABILITY_29_PACK_WHACK) != 0 && baflag_isFalse(arg0, BA_FLAG_5_HAS_PECKED) != 0 && baflag_isFalse(arg0, BA_FLAG_12_HAS_FLAPPED) != 0;
}

//Can Rat a Tat Rap
int player_canRataTatRap(PlayerState* arg0) {
    return baflag_isFalse(arg0, BA_FLAG_5_HAS_PECKED)
        && baflag_isFalse(arg0, BA_FLAG_12_HAS_FLAPPED)
		&& ability_getValue(ABILITY_0B_BK_RAT_A_TAT_RAP)
		&& bs_isBKTogether(arg0);
}

s32 func_8008D630(PlayerState* arg0) {
    if ((baflag_isTrue(arg0, BA_FLAG_14_LOSE_BOGGY_RACE) != 0) || (baflag_isTrue(arg0, BA_FLAG_19) != 0))
    {
        return 0;
    }
    if (bs_getCurrentState(arg0) == 0x56)
    {
        return 0;
    }
    return 1;
}

//Can Roll
int player_canRoll(s32 arg0)
{
	return ability_getValue(ABILITY_0C_BK_ROLL) && bs_isBKTogether(arg0);
}

//Can Shock Spring Jump
int player_canShockSpring(PlayerState* arg0) {
	return ability_getValue(ABILITY_0D_BK_SHOCK_SPRING_JUMP) && bs_isBKTogether(arg0);
}


int player_canSplitUp(PlayerState* arg0)
{
    return _baduo_isSplitAllowed(arg0) && bs_isBKTogether(arg0);
}

//Can Wading Boots
int player_canWadingBoots(PlayerState* arg0) {
	return ability_getValue(ABILITY_0E_BK_WADING_BOOTS) && bs_isBKTogether(arg0);
}

int player_canSwap(PlayerState* arg0) {
    return _baduo_isSwapAllowed(arg0)
        && player_isWearingSpecialShoes(arg0) == 0
        && player_isStable(arg0) != 0
        && gctransitionDll_isMapTransitionActive() == 0
        && func_800DB9B0() == 0
        && character_isControlsLocked(arg0->unk184) == 0
        && character_isUncontrolled(arg0->unk184) == 0
        && baflag_isFalse(arg0, 0x34) != 0;
}

//Can Talon Torpedo
s32 player_canTalonTorpedo(PlayerState* arg0)
{
    f32 sp1C[3];

	if ((ability_getValue(ABILITY_1E_TALON_TORPEDO) != 0) && (bs_isBKTogether(arg0) != 0) && (_bafpctrl_isEggAiming(arg0) == 0))
	{
        player_getCoords(arg0, sp1C);
        //Restrict Talon Torpedo when in the waterfall
        if ((map_getCurrent() == MAP_117_TDL_RIVER_PASSAGE) && (sp1C[2] < -6130.0f))
        {
            return 0;
        }
        return 1;
    }
    return 0;
}

//Can Talon Trot
int player_canTalonTrot(PlayerState* arg0) {
	return ability_getValue(ABILITY_10_BK_TALON_TROT) && bs_isBKTogether(arg0);
}

//Can Talon Trot Duplicate?
int player_canTalonTrot_dupe(PlayerState* arg0) {
	return ability_getValue(ABILITY_10_BK_TALON_TROT) && bs_isBKTogether(arg0);
}

//Can Wonderwing
int player_canWonderwing(PlayerState* arg0) {
	return ability_getValue(ABILITY_12_BK_WONDERWING) && bs_isBKTogether(arg0);
}

s32 player_canEnterFirstPerson(PlayerState* arg0) {
    if (_ncba1p_getState(bacamctrl_getPlayerCamera(arg0)) == 3) {
        return 0;
    }
    if (bacamctrl_isFirstPerson(arg0) == 0) {
        return 0;
    }
    if ((player_isStable(arg0) == 0) && (player_inWater(arg0) == 0)) {
        return 0;
    }
    return 1;
}

//Can Grip Grab
int player_canGripGrab(PlayerState* arg0) {
	return ability_getValue(ABILITY_14_GRIP_GRAB)
		&& baphysics_get_vertical_velocity(arg0) < 100.0f
        && player_isGrounded(arg0) == 0
        && player_checkGripGrabCollision(arg0) != 0;
}

s32 player_isSelected(PlayerState* arg0) {
    return character_isSelected(arg0->unk184);
}

s32 func_8008DAC8(s32 arg0) {
    return func_800DB9B0();
}

s32 player_isFacingPosition(PlayerState *arg0, f32 *arg1, f32 arg2) {
    f32 position[3];
    f32 yaw;
    u16 angle;
    f32 facing;

    player_getCoords(arg0, position);
    ml_getYawBetweenIfDistinct(arg1, position, &yaw);
    angle = yaw * 182.04445f;
    facing = activePlayer_getYaw();
    angle -= (u16)(facing * 182.04445f);
    return mlAbsF(0x8000 - angle) < arg2 * 182.04445f;
}

int player_isTargetWithinViewAngles(PlayerState* self, f32* arg1, f32 arg2)
{
    f32 sp2C[3];
    f32 sp20[3];
    f32 sp18[2];

    player_getCoords(self, sp20);
    activePlayer_getRotation(sp2C);
    ml_getAnglesBetween(sp20, arg1, sp18);
    return ml_isAngleWithin(sp2C[0], sp18[0], arg2) && ml_isAngleWithin(sp2C[1], sp18[1], arg2);
}

int player_shouldFall(PlayerState* self)
{
    return (player_getCoordVertical(self) - player_getGroundHeight(self)) > 60.0f
        && player_isStable(self) == 0;
}

s32 player_inFirstPState(PlayerState* self)
{
    return bs_matchesCurrentStateType(self,BS_STATETYPE_5_FIRST_PERSON);
}

s32 func_8008DD90(PlayerState* self) {
    if (bs_hasCurrentStateFlags(self, 0x10) != 0)
    {
        return 1;
    }
    if (bs_hasCurrentStateFlags(self, 8) != 0) {
        return _badrone_entrypoint_1(self) == 0;
    }
    return 0;
}

s32 player_within_horiz_dist(PlayerState* self, f32* point, f32 dist)
{
    f32 coords[3];

    player_getCoords(self, coords);
    return ml_vec3f_within_horizontal_distance(point, dist, coords);
}

s32 player_should_wade(PlayerState* arg0)
{
    return player_isOnSurfaceType(arg0,property_wading);
}

s32 func_8008DE44(s32 arg0) {
    return 0;
}

s32 func_8008DE50(PlayerState* arg0) {
    return player_getFloorSurfaceType(arg0) == 3;
}

s32 player_hasFlightFlag(PlayerState* arg0) {
    return bs_hasStateFlags(arg0, bs_getCurrentState(arg0), 0x4000);
}

int player_isInVerticalRange(PlayerState* arg0, f32* arg1, f32 arg2)
{
    f32 sp1C[3];

    player_getCoords(arg0, sp1C);
    return ((arg1[1] - arg2) <= sp1C[1]) && (sp1C[1] <= (arg1[1] + arg2));

}

int bs_trotSlideTimerActive(PlayerState* self)
{
	return bastatetimer_isActive(self, BA_STATE_TIMER_ID_6_TROT_SLIDE_TIMER) || bs_get_slope_tolerance(self) == 1.0f && player_floorHasGivenProperty(self, property_slope);
}

int player_isAboutToLand(PlayerState* arg0, s32 arg1)
{
	f32 sp24[3];

	if (player_isStable(arg0))
	{
		return 1;
	}
	player_getFloorNormal(arg0, sp24);
	if ((sp24[1] < 0.35f) && (sp24[1] >= 0.0f))
	{
		return 0;
	}
	return baphysics_get_vertical_velocity(arg0) < 0.0f && (player_getCoordVertical(arg0) - player_getGroundHeight(arg0)) < (f32)arg1;
}

int player_isStable(PlayerState* self)
{
	return player_isGrounded(self) && (baphysics_get_vertical_velocity(self) < 0.0f);
}

s32 player_getPackMode(PlayerState* self)
{
    return _bapackctrl_getMode(self);
}

int player_isSplitWithoutPack(PlayerState* self)
{
	return (player_isSplitUp(self) && !player_getPackMode(self));
}

s32 bs_isUncontrolled(PlayerState* self) {
	return bs_getControlState(self) != 0;
}

int bs_slideTimerActive(PlayerState* self)
{
	return bastatetimer_isActive(self, BA_STATE_TIMER_ID_5_SLIDE_TIMER) != 0 || bs_get_slope_tolerance(self) == 1.0f;
}

s32 func_8008E1A0(PlayerState* self) {
	return player_getFloorSurfaceType(self) == 0x18;
}

int player_isOnSlope(PlayerState* self)
{
	s32 var_a2;
	s32 var_v0;
	s32 var_v0_2;

	var_a2 = player_floorHasGivenProperty(self, property_extreme_slope) && baflag_isFalse(self, BA_FLAG_3);
	var_v0_2 = player_floorHasGivenProperty(self, property_slope) && baflag_isFalse(self, BA_FLAG_4);
	if ((var_a2) || (var_v0_2))
	{
		return 1;
	}
	else
	{
		return 0;
	}
}

s32 player_isSplitUp(PlayerState* self)
{
	return bs_getSplitStatus() == SPLIT_STATE_SPLIT;
}

s32 func_8008E260(PlayerState* self)
{
	s32 sp1C;

	if (player_isStable(self) != 0)
	{
		return 0;
	}
	if (player_getCurrentFallResponse(self, &sp1C) == 0)
	{
		return 0;
	}
	return 1;
}

s32 player_isSwimming(PlayerState *self) {
    s32 result;

    switch (bs_getCurrentState(self)) {
        case BS_STATE_2B_SWIM_UNDERWATER_KICK:
        case BS_STATE_2C_SWIM_UNDERWATER_KAZ_PUSH:
        case BS_STATE_2D_SWIM_IDLE:
        case BS_STATE_2E_SWIM_PADDLE:
        case BS_STATE_30_DIVE:
        case 0x39:
        case BS_STATE_4C_LANDING_IN_WATER:
            result = TRUE;
            break;
        default:
            result = FALSE;
            break;
    }
    return result;
}

int player_isTurningAround(PlayerState* self) {
	return (mlAbsF(ml_balancedNormalizeAngle_diff_f(yaw_getIdeal(self), yaw_get(self))) > 135.0f);
}

int player_inWater(PlayerState* self)
{
    return player_isSwimDeep(self);
}

s32 func_8008E37C(PlayerState* self)
{
    return func_800A0FE4(self);
}

int player_isWearingSpecialShoes(PlayerState* self)
{
	s32 temp_v0;
	temp_v0 = _bashoes_getType(self);
	return !(temp_v0 == 1) && !(temp_v0 == 0) && !(temp_v0 == SHOETYPE_NO_SHOES);
}

s32 player_wearingTurboTrainers(PlayerState* self) {
	return _bashoes_getType(self) == SHOETYPE_TURBO_TRAINER;
}

s32 player_wearingClawClambers(PlayerState* self) {
	return _bashoes_getType(self) == SHOETYPE_CLAW_CLAMBER;
}

s32 player_wearingSpringyStep(PlayerState* self) {
	return _bashoes_getType(self) == SHOETYPE_SPRINGY_STEP;
}

s32 func_8008E454(PlayerState* self)
{
	f32 sp1C[3];

	if ((func_800DB9B0() != 0) && (mapModel_hasSections() != 0))
	{
		player_getCoords(self, sp1C);
		return (_gcmapsects_findByBounds(sp1C) + 1) != 0;
	}
	return 1;
}