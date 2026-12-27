#include "bs/btrot.h"

void bsbtrot_updateFootsteps(PlayerState*);

void _bsbtrot_ttrotEnter_end(PlayerState *);
void _bsbtrot_ttrotEnter_init(PlayerState *);
void _bsbtrot_ttrotEnter_update(PlayerState *);
void _bsbtrot_state15_end(PlayerState *);
void _bsbtrot_state15_init(PlayerState *);
void _bsbtrot_state15_update(PlayerState *);
void bsbtrot_handleInterrupt(PlayerState* self);
void _bsbtrot_ttrotWalk_end(PlayerState *);
void _bsbtrot_ttrotWalk_init(PlayerState *);
void _bsbtrot_ttrotWalk_update(PlayerState *);
void _bsbtrot_ttrotJump_end(PlayerState *);
void _bsbtrot_ttrotJump_init(PlayerState *);
void bsbtrot_ttrotJump_update(PlayerState* self);
void _bsbtrot_ttrotExit_end(PlayerState *);
void _bsbtrot_ttrotExit_init(PlayerState *);
void _bsbtrot_ttrotExit_update(PlayerState *);
void func_8080163C_bsbtrot(PlayerState* self);
void _bsbtrot_state45_end(PlayerState *);
void _bsbtrot_state45_init(PlayerState *);
void _bsbtrot_state45_update(PlayerState *);
void _bsbtrot_state71_end(PlayerState *);
void _bsbtrot_state71_init(PlayerState *);
void _bsbtrot_state71_update(PlayerState *);
void _bsbtrot_state79_end(PlayerState *);
void _bsbtrot_state79_init(PlayerState *);
void _bsbtrot_state79_update(PlayerState *);
void bsbtrot_updateInterrupt(PlayerState* self);
void _bsbtrot_state7B_end(PlayerState *);
void _bsbtrot_state7B_init(PlayerState *);
void _bsbtrot_state7B_update(PlayerState *);
void _bsbtrot_state9A_end(PlayerState *);
void _bsbtrot_state9A_init(PlayerState *);
void _bsbtrot_state9A_update(PlayerState *);
void _bsbtrot_state9C_end(PlayerState *);
void _bsbtrot_state9C_init(PlayerState *);
void _bsbtrot_state9C_update(PlayerState *);
void _bsbtrot_state95_end(PlayerState *);
void _bsbtrot_state95_init(PlayerState *);
void _bsbtrot_state95_update(PlayerState *);
void _bsbtrot_state17C_end(PlayerState *);
void _bsbtrot_state17C_init(PlayerState *);
void _bsbtrot_state17C_update(PlayerState *);
void _bsbtrot_state17B_end(PlayerState *);
void _bsbtrot_state17B_init(PlayerState *);
void _bsbtrot_state17B_update(PlayerState *);

// The tables name the functions, tools/stub_relocs.py points the entries at their syscall stubs (see the Makefile).
BsScript D_80802E50_bsbtrot[4] = { _bsbtrot_ttrotEnter_end, _bsbtrot_ttrotEnter_init, _bsbtrot_ttrotEnter_update, bainterrupt_applyDefaultReaction };
BsScript D_80802E60_bsbtrot[4] = { _bsbtrot_state15_end, _bsbtrot_state15_init, _bsbtrot_state15_update, bsbtrot_handleInterrupt };
BsScript D_80802E70_bsbtrot[4] = { _bsbtrot_ttrotWalk_end, _bsbtrot_ttrotWalk_init, _bsbtrot_ttrotWalk_update, bsbtrot_handleInterrupt };
BsScript D_80802E80_bsbtrot[4] = { _bsbtrot_ttrotJump_end, _bsbtrot_ttrotJump_init, bsbtrot_ttrotJump_update, bainterrupt_applyDefaultReaction };
BsScript D_80802E90_bsbtrot[4] = { _bsbtrot_ttrotExit_end, _bsbtrot_ttrotExit_init, _bsbtrot_ttrotExit_update, func_8080163C_bsbtrot };
BsScript D_80802EA0_bsbtrot[4] = { _bsbtrot_state45_end, _bsbtrot_state45_init, _bsbtrot_state45_update, bainterrupt_applyDefaultReaction };
BsScript D_80802EB0_bsbtrot[4] = { _bsbtrot_state71_end, _bsbtrot_state71_init, _bsbtrot_state71_update, bainterrupt_applyDefaultReaction };
BsScript D_80802EC0_bsbtrot[4] = { _bsbtrot_state79_end, _bsbtrot_state79_init, _bsbtrot_state79_update, bsbtrot_updateInterrupt };
BsScript D_80802ED0_bsbtrot[4] = { _bsbtrot_state7B_end, _bsbtrot_state7B_init, _bsbtrot_state7B_update, bainterrupt_applyDefaultReaction };
BsScript D_80802EE0_bsbtrot[4] = { _bsbtrot_state9A_end, _bsbtrot_state9A_init, _bsbtrot_state9A_update, _bsdrone_updateOptional };
BsScript D_80802EF0_bsbtrot[4] = { _bsbtrot_state9C_end, _bsbtrot_state9C_init, _bsbtrot_state9C_update, bainterrupt_applyDefaultReaction };
BsScript D_80802F00_bsbtrot[4] = { _bsbtrot_state95_end, _bsbtrot_state95_init, _bsbtrot_state95_update, bsbtrot_handleInterrupt };
BsScript D_80802F10_bsbtrot[4] = { _bsbtrot_state17C_end, _bsbtrot_state17C_init, _bsbtrot_state17C_update, bsbtrot_handleInterrupt };
BsScript D_80802F20_bsbtrot[4] = { _bsbtrot_state17B_end, _bsbtrot_state17B_init, _bsbtrot_state17B_update, bsbtrot_handleInterrupt };

s32 bsbtrot_getShoeAnimation(PlayerState* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    if (player_wearingClawClambers(self) != 0) {
        return arg4;
    }
    if (player_wearingTurboTrainers(self) != 0) {
        return arg2;
    }
    if (player_wearingSpringyStep(self) != 0) {
        return arg3;
    }
    return arg1;
}

f32 bsbtrot_getShoeValue(PlayerState* self, f32 arg1, f32 arg2, f32 arg3, f32 arg4) {
    if (player_wearingClawClambers(self) != 0) {
        return arg4;
    }
    if (player_wearingTurboTrainers(self) != 0) {
        return arg2;
    }
    if (player_wearingSpringyStep(self) != 0) {
        return arg3;
    }
    return arg1;
}

void bsbtrot_playFootstepSound(PlayerState* self, s32 arg1) {
    if (arg1 != 0) {
        basfx_play(self, 0x4433, 0.96f);
        return;
    }
    basfx_play(self, 0x4433, 1.04f);
}

void bsbtrot_triggerShoeAction(PlayerState* self) {
    if ((bakey_pressed(self, BUTTON_B) != 0) && (player_isWearingSpecialShoes(self) != 0)) {
        _bashoes_setState(self, 2);
    }
}

f32 bsbtrot_getMaxSpeed(PlayerState* self) {
    if (player_should_wade(self) != 0) {
        return 300.0f;
    }
    return bsbtrot_getShoeValue(self, 700.0f, 1000.0f, 700.0f, 700.0f);
}

f32 bsbtrot_getMinSpeed(PlayerState* self) {
    return bsbtrot_getShoeValue(self, 30.0f, 80.0f, 30.0f, 30.0f);
}

f32 bsbtrot_getSlowAnimationDuration(PlayerState* self) {
    if (player_should_wade(self) != 0) {
        return 0.7f;
    }
    return bsbtrot_getShoeValue(self, 0.34f, 0.29f, 0.7f, 0.53f);
}

f32 bsbtrot_getFastAnimationDuration(PlayerState* self) {
    if (player_should_wade(self) != 0) {
        return 0.8f;
    }
    return bsbtrot_getShoeValue(self, 0.56f, 0.51f, 1.2f, 1.4f);
}

void bsbtrot_setAnimation(PlayerState* self, BanjoStateId arg1) {
    AnimCtrl* temp_v0;

    temp_v0 = baanim_getAnimCtrlPtr(self);
    if (anctrl_getIndex(temp_v0) != arg1) {
        anctrl_setIndex(temp_v0, arg1);
        anctrl_setStart(temp_v0, anctrl_getAnimTimer(temp_v0));
        anctrl_start(temp_v0);
    }
}

void bsbtrot_handleInterrupt(PlayerState* self)
{
    f32 sp24[3];

    switch (bs_getInterruptType(self))
    {
        case 0x12:
            self->unk164.word = 1;
            return;
        case 0x8D:
            self->unk164.word = 1;
            bs_setInterruptResponse(self, 2);
            return;
        case 0x58:
            if ((self->unk160.word == 0) && (player_wearingClawClambers(self) != 0))
            {
                switch (bs_getCurrentState(self))
                {
                    case 0x16:
                    case 0x95:
                        bainterrupt_getPosition(self, sp24);
                        if (_bashoessuck_enterSpline(self, sp24) != 0)
                        {
                            self->unk160.word = 1;
                            bs_setState(self, 0x17C);
                            return;
                        }
                        break;
                }
            }
            return;
        default:
            bainterrupt_applyDefaultReaction(self);
            break;
    }
}

void bsbtrot_updateInterrupt(PlayerState* self) {
    if (bs_getInterruptType(self) == 0x8D) {
        self->unk164.word = 1;
        bsbtrot_handleInterrupt(self);
        return;
    }
    bainterrupt_applyDefaultReaction(self);
}

void bsbtrot_updateTargetSpeed(PlayerState* self)
{
    f32 sp2C;

    sp2C = bastick_getZonePosition(self);
    if (bastick_getZone(self) == BS_STICK_ZONE_ID_0) {
        baphysics_set_target_horizontal_velocity(self, 0.0f);
        return;
    }
    baphysics_set_target_horizontal_velocity(self, ml_mapNormal_f(sp2C, bsbtrot_getMinSpeed(self), bsbtrot_getMaxSpeed(self)));
}

void bsbtrot_updateTurboAction(PlayerState* self) {
    if ((player_wearingTurboTrainers(self) != 0) && (bastick_getZone(self) == BS_STICK_ZONE_ID_1) && (bastick_getZonePosition(self) > 0.8f)) {
        player_setGroundStateFlag(self, 1);
        return;
    }
    player_setGroundStateFlag(self, 0);
}

void bsbtrot_enter(PlayerState* self)
{
    if (bs_hasStateFlags(self, bs_getPreviousState(self), 0x40) == 0)
    {
        _bashoes_initActiveState(self);
        bastick_setZoneMax(self, 0, 0.03f);
        bastick_setZoneMax(self, 1, 1.0f);
        func_800A0CF4(self, 1);
        func_800A0CE8(self, 1);
        bapitch_setAngularVelocity(self, 1000.0f, 12.0f);
        baroll_setAngularVelocity(self, 1000.0f, 12.0f);
        baflag_set(self, BA_FLAG_3);
        player_setSpeed(self, 4, 1, 0.24f);
        player_setModelMode(self, 2);
        player_saveHitSpheres(self);
        self->unk160.word = 0;
        self->unk164.word = 0;
    }
}

void bsbtrot_resetState(PlayerState* self)
{
    BanjoStateId sp24;

    sp24 = bs_getNextState(self);
    if (bs_hasStateFlags(self, sp24, 0x40) == 0)
    {
        player_restoreHitSpheres(self);
        player_setModelMode(self, 1);
        bastick_resetZones(self);
        func_800A0CF4(self, 0);
        func_800A0CE8(self, 0);
        bapitch_setIdeal(self, 0.0f);
        baroll_setIdeal(self, 0.0f);
        baflag_clear(self, BA_FLAG_3);
        if (sp24 != 0x5A) {
            bastatetimer_set(self, BA_STATE_TIMER_ID_3_TURBO_TALON, 0.0f);
        }
        bsbtrot_updateTurboAction(self);
        player_setGroundStateFlag(self, 0);
        baanim_setUpdateType(self, BAANIM_UPDATE_1_NORMAL);
        player_setSpeed(self, 4, 0, 0.0f);
        _bashoes_resetOutsideShoeState(self);
    }
}

s32 bsbtrot_shouldExit(PlayerState* self) {
    if (self->unk164.word != 0) {
        return 1;
    }
    if (player_isWearingSpecialShoes(self) != 0) {
        return 0;
    }
    return bakey_released(self, BUTTON_Z);
}

BanjoStateId bsbtrot_selectAbilityState(PlayerState* self, BanjoStateId arg1) {
    if (baflag_isTrue(self, BA_FLAG_F) != 0) {
        return arg1;
    }
    if (player_canFly(self) != 0) {
        return BS_STATE_23_FLIGHT_LAUNCH;
    }
    if (player_wearingSpringyStep(self) != 0) {
        return 0x9C;
    }
    if (player_wearingClawClambers(self) != 0) {
        return BS_STATE_95;
    }
    return 8;
}

BanjoStateId bsbtrot_selectNextState(PlayerState* self, BanjoStateId arg1)
{
    if (bastick_getZone(self) > 0)
    {

        if (self->unk160.word != 0)
        {
            arg1 = 0x17C;
        }
        else
        {
            arg1 = BS_STATE_16_TTROT_WALK;
        }
    }
    if (bainput_should_enter_first_person(self) != 0)
    {
        arg1 = _badrone_entrypoint_24(self);
    }
    if ((self->unk160.word == 0) && (player_shouldFall(self) != 0))
    {
        arg1 = 0x71;
    }
    if (bsbtrot_shouldExit(self) != 0)
    {
        arg1 = BS_STATE_17_TTROT_EXIT;
    }
    if (bakey_pressed(self, BUTTON_A) != 0)
    {
        arg1 = bsbtrot_selectAbilityState(self, arg1);
    }
    if ((self->unk160.word == 0) && (bs_trotSlideTimerActive(self)))
    {
        arg1 = 0x45;
    }
    if (player_inWater(self) != 0)
    {
        arg1 = BS_STATE_2D_SWIM_IDLE;
    }
    return arg1;
}

void bsbtrot_updateFootsteps(PlayerState* arg0)
{
	AnimCtrl* sp24;
	f32 sp20;
	f32 sp1C;
	s32 sp18;
	sp24 = baanim_getAnimCtrlPtr(arg0);
	sp18 = 1;
	sp20 = 0.7781f;
	sp1C = 0.2781f;
	switch (_bashoes_getType(arg0))
	{
	case 3:
		_bashoes_spawnShoeDust(arg0);
		break;
	case 4:
		sp18 = 0;
		break;
	case 5:
		sp1C = 0.6583f;
		sp20 = 0.1783f;
		if (anctrl_isAt(sp24, 0.6583f) != 0)
		{
			_bashoes_entrypoint_19(arg0);
		}
		if (anctrl_isAt(sp24, 0.1783f) != 0)
		{
			_bashoes_entrypoint_18(arg0);
		}
		break;
	default:
		if ((anctrl_isAt(sp24, 0.2115f) != 0) || (anctrl_isAt(sp24, 0.7115f) != 0))
		{
			_badust_updateRunningDust(arg0);
		}
		break;
	}
	if (anctrl_isAt(sp24, ml_remainder_f(sp1C + 0.2f, 1.0f)) != 0)
	{
		bsbtrot_playFootstepSound(arg0, 1);
	}
	if (anctrl_isAt(sp24, ml_remainder_f(sp20 + 0.2f, 1.0f)) != 0)
	{
		bsbtrot_playFootstepSound(arg0, 0);
	}
	if (sp18 != 0)
	{
		player_playStepAtAnimTime(arg0, sp1C, 4);
		player_playStepAtAnimTime(arg0, sp20, 3);
	}
	else
	{
		player_setStepFxTypeAtTime(arg0, sp1C, 4);
		player_setStepFxTypeAtTime(arg0, sp20, 3);
	}
}

void bsbtrot_ttrotEnter_init(PlayerState* self) {
    bsbtrot_enter(self);
    bsbtrot_updateTurboAction(self);
    baanim_playForDuration_once(self, bsbtrot_getShoeAnimation(self, 0x16, 0x16, 0x29F, 0xA0), 1.0f);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 2, BA_PHYSICS_2_NORMAL);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    func_8009D874(self);
    bainput_enable(self, BA_INPUT_0_ROTATE_CAMERA_LEFT, 0);
}

void bsbtrot_ttrotEnter_update(PlayerState* self)
{
    BanjoStateId var_s0;
    AnimCtrl* sp20;

    var_s0 = BS_STATE_0_INVALID;
    sp20 = baanim_getAnimCtrlPtr(self);
    bainput_enable(self, BA_INPUT_0_ROTATE_CAMERA_LEFT, 1);
    player_tiltToFullFloorSlope(self, 1);
    if (anctrl_isStopped(sp20) != 0) {
        var_s0 = 0x15;
    }
    if (anctrl_getAnimTimer(sp20) > 0.5f) {
        var_s0 = bsbtrot_selectNextState(self, var_s0);
    }
    bs_setState(self, var_s0);
}

void bsbtrot_ttrotEnter_end(PlayerState* self) {
    bainput_enable(self, BA_INPUT_0_ROTATE_CAMERA_LEFT, 1);
    bsbtrot_resetState(self);
}

s32 bsbtrot_ttrotEnter_getScript(s32 arg0) {
    return D_80802E50_bsbtrot[arg0];
}

s32 bsbtrot_getIdleAnimation(PlayerState* self) {
    return bsbtrot_getShoeAnimation(self, 0x26, 0x26, 0x29B, 0x86);
}

void bsbtrot_state15_init(PlayerState* self) {
    if (player_wearingSpringyStep(self) != 0) {
        baanim_playForDuration_loopSmooth(self, 0x29B, 1.3f);
    }
    else if (player_wearingClawClambers(self) != 0) {
        baanim_playForDuration_loopSmooth(self, 0x86, 1.3f);
    }
    else {
        baanim_playForDuration_loopSmooth(self, 0x26, 1.2f);
    }
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    bsbtrot_enter(self);
}

void bsbtrot_state15_update(PlayerState* self) {
    bsbtrot_setAnimation(self, bsbtrot_getIdleAnimation(self));
    bsbtrot_triggerShoeAction(self);
    bsbtrot_updateTurboAction(self);
    if (player_wearingTurboTrainers(self) != 0) {
        _bashoes_spawnShoeDust(self);
    }
    player_tiltToFullFloorSlope(self, 1);
    bs_setState(self, bs_getStateFromPendingFlags(self, bsbtrot_selectNextState(self, BS_STATE_0_INVALID)));
}

void bsbtrot_state15_end(PlayerState* self)
{
    bsbtrot_resetState(self);
}

s32 bsbtrot_state15_getScript(s32 arg0) {
    return D_80802E60_bsbtrot[arg0];
}

s32 bsbtrot_getWalkAnimation(PlayerState* self) {
    return bsbtrot_getShoeAnimation(self, 0x15, 0x44, 0x29C, 0xA1);
}

void bsbtrot_updateAnimationSpeed(PlayerState* self) {
    s32 pad[2];
    f32 sp34;
    f32 sp30;
    f32 sp2C;
    sp2C = bsbtrot_getMinSpeed(self);
    sp30 = bsbtrot_getMaxSpeed(self);
    sp34 = bsbtrot_getFastAnimationDuration(self);
    baanim_setSpeedDurationRange(self, sp2C, sp30, sp34, bsbtrot_getSlowAnimationDuration(self));
    if (func_8008E1A0(self) != 0)
    {
        baanim_setDurationScale(self, ml_map_f(baphysics_get_horizontal_velocity_percentage(self), 0.0f, 1.0f, 0.6f, 0.9f));
        return;
    }
    baanim_setDurationScale(self, 1.0f);
}

void bsbtrot_ttrotWalk_init(PlayerState* self) {
    baanim_playForDuration_loopSmooth(self, bsbtrot_getWalkAnimation(self), 0.53f);
    player_setUpdateTypes(self, BAANIM_UPDATE_2_SCALE_HORZ, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
    bsbtrot_enter(self);
    bsbtrot_updateAnimationSpeed(self);
}

void bsbtrot_ttrotWalk_update(PlayerState* self) {
    BanjoStateId var_s1;

    var_s1 = BS_STATE_0_INVALID;
    bsbtrot_triggerShoeAction(self);
    bsbtrot_updateAnimationSpeed(self);
    bsbtrot_updateTurboAction(self);
    bsbtrot_setAnimation(self, bsbtrot_getWalkAnimation(self));
    player_tiltToFullFloorSlope(self, 1);
    bsbtrot_updateTargetSpeed(self);
    bsbtrot_updateFootsteps(self);
    if ((bastick_getZone(self) == BS_STICK_ZONE_ID_0) && (baphysics_is_horizontal_speed_within(self, 1.0f) != 0)) {
        var_s1 = 0x15;
    }
    if (player_shouldFall(self) != 0) {
        var_s1 = 0x71;
    }
    if (bsbtrot_shouldExit(self) != 0) {
        var_s1 = BS_STATE_17_TTROT_EXIT;
    }
    if (bakey_pressed(self, BUTTON_A) != 0) {
        var_s1 = bsbtrot_selectAbilityState(self, var_s1);
    }
    if (bs_trotSlideTimerActive(self)) {
        var_s1 = 0x45;
    }
    if (player_inWater(self) != 0) {
        var_s1 = BS_STATE_2D_SWIM_IDLE;
    }
    bs_setState(self, bs_getStateFromPendingFlags(self, var_s1));
}

void bsbtrot_ttrotWalk_end(PlayerState* self)
{
    bsbtrot_resetState(self);
}

s32 bsbtrot_ttrotWalk_getScript(s32 arg0) {
    return D_80802E70_bsbtrot[arg0];
}

void bsbtrot_ttrotJump_init(PlayerState* self) {
    s32 pad[2];
    f32 sp24;
    AnimCtrl* temp_v0;

    temp_v0 = baanim_getAnimCtrlPtr(self);
    anctrl_reset(temp_v0);
    anctrl_setIndex(temp_v0, 0x27);
    anctrl_setDuration(temp_v0, 1.4f);
    anctrl_setTransitionDuration(temp_v0, 0.1f);
    anctrl_setStart(temp_v0, 0.2f);
    anctrl_setSubrange(temp_v0, 0.0f, 0.4002f);
    anctrl_setPlaybackType(temp_v0, 1);
    anctrl_start(temp_v0);
    bsbtrot_enter(self);
    baanim_setUpdateType(self, BAANIM_UPDATE_1_NORMAL);
    yaw_setUpdateType(self, YAW_TYPE_1_DEFAULT);
    yaw_setStickMode(self, 3);
    baphysics_set_type(self, BA_PHYSICS_6_AIRBORNE);
    if (bastick_distance(self) != 0.0f) {
        yaw_setIdeal(self, bastick_getAngleRelativeToBanjo(self));
    }
    baphysics_set_target_yaw(self, yaw_getIdeal(self));
    bsbtrot_updateTargetSpeed(self);
    sp24 = yaw_getIdeal(self);
    baphysics_set_horizontal_velocity(self, sp24, baphysics_get_target_horizontal_velocity(self));
    baphysics_set_vertical_velocity(self, 693.5f);
    baphysics_set_gravity(self, -1200.0f);
    basfx_play(self, 0x4432, 1.0f);
    self->unk15C.word = 0;
}

void bsbtrot_ttrotJump_update(PlayerState* self) {
    BanjoStateId nextState;
    AnimCtrl* animCtrl;
    f32 velocity[3];

    nextState = 0;
    animCtrl = baanim_getAnimCtrlPtr(self);
    bsbtrot_updateTurboAction(self);
    if (player_wearingTurboTrainers(self)) {
        _bashoes_spawnShoeDust(self);
    }
    if (baflag_isTrue(self, BA_FLAG_F)) {
        baphysics_reset_horizontal_velocity(self);
    } else {
        bsbtrot_updateTargetSpeed(self);
    }
    baphysics_get_velocity_vec3f(self, velocity);
    if (bakey_released(self, BUTTON_A) && velocity[1] > 0.0f) {
        baphysics_reset_gravity(self);
    }
    switch (self->unk15C.word) {
        case 0:
            if (anctrl_isStopped(animCtrl)) {
                anctrl_setSubrange(animCtrl, 0.0f, 0.4653f);
                anctrl_setDuration(animCtrl, 10.0f);
                anctrl_setPlaybackType(animCtrl, 1);
                self->unk15C.word = 1;
            }
            break;
        case 1:
            if (player_isAboutToLand(self, 0x8C)) {
                anctrl_setSubrange(animCtrl, 0.0f, 0.7328f);
                anctrl_setDuration(animCtrl, 1.4f);
                anctrl_setPlaybackType(animCtrl, 1);
                self->unk15C.word = 2;
            }
            break;
        case 2:
            player_tiltToFullFloorSlope(self, 1);
            if (player_isStable(self)) {
                player_updateStepEffects(self);
                anctrl_setSubrange(animCtrl, 0.0f, 0.8798f);
                anctrl_setDuration(animCtrl, 0.9f);
                anctrl_setPlaybackType(animCtrl, 1);
                yaw_setStickMode(self, 1);
                self->unk15C.word = 3;
                if (baphysics_get_target_horizontal_velocity(self) > 220.0f) {
                    basfx_updateSlideSound(self);
                }
                _badust_updateRunningDust(self);
            }
            break;
        case 3:
            if (baphysics_get_target_horizontal_velocity(self) > 220.0f) {
                basfx_updateSlideSound(self);
            }
            player_tiltToFullFloorSlope(self, 1);
            if (anctrl_isStopped(animCtrl)) {
                anctrl_setSubrange(animCtrl, 0.0f, 0.88980001f);
                anctrl_setDuration(animCtrl, 2.0f);
                anctrl_setPlaybackType(animCtrl, 1);
                self->unk15C.word = 4;
            }
            _badust_updateRunningDust(self);
            break;
        case 4:
            if (baphysics_get_target_horizontal_velocity(self) > 220.0f) {
                basfx_updateSlideSound(self);
            }
            player_tiltToFullFloorSlope(self, 1);
            if (anctrl_isStopped(animCtrl)) {
                anctrl_setSubrange(animCtrl, 0.0f, 1.0f);
                anctrl_setDuration(animCtrl, 1.2f);
                anctrl_setPlaybackType(animCtrl, 1);
                self->unk15C.word = 5;
            }
            _badust_updateRunningDust(self);
            break;
        case 5:
            if (baphysics_get_target_horizontal_velocity(self) > 220.0f) {
                basfx_updateSlideSound(self);
            }
            player_tiltToFullFloorSlope(self, 1);
            if (anctrl_isStopped(animCtrl)) {
                nextState = 0x15;
            }
            break;
    }
    switch (_bashoes_getType(self)) {
        case 1:
        case 2:
            if (bainput_func_80097DF4(self)) {
                nextState = 0x10;
            }
            if (bainput_func_80097F08(self)) {
                nextState = 0x11;
            }
            break;
    }
    if (player_inWater(self)) {
        nextState = 0x4C;
    }
    if (player_isStable(self)) {
        if (bakey_pressed(self, BUTTON_A)) {
            nextState = bsbtrot_selectAbilityState(self, nextState);
        }
        if (bs_trotSlideTimerActive(self)) {
            nextState = 0x45;
        }
    }
    if (func_8008E260(self)) {
        nextState = 0x3D;
    }
    bs_setState(self, nextState);
}

void bsbtrot_ttrotJump_end(PlayerState* self)
{
    baphysics_reset_gravity(self);
    bsbtrot_resetState(self);
}

s32 bsbtrot_ttrotJump_getScript(s32 arg0)
{
    return D_80802E80_bsbtrot[arg0];
}

void func_8080163C_bsbtrot(PlayerState* self)
{
    s16 temp_v0;

    temp_v0 = bs_getInterruptType(self);
    if ((temp_v0 != 0x1A) && (temp_v0 != 0x1B) && (temp_v0 != 0x29) && (temp_v0 != 0x2B))
    {
        bainterrupt_applyDefaultReaction(self);
    }
}

void bsbtrot_ttrotExit_init(PlayerState* self)
{
    baanim_playForDuration_once(self, 7, 0.6f);
    baanim_setUpdateType(self, BAANIM_UPDATE_1_NORMAL);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    player_setModelMode(self, 1);
}

void bsbtrot_ttrotExit_update(PlayerState* self)
{
    BanjoStateId var_s1;

    var_s1 = BS_STATE_0_INVALID;
    if (baanim_isStopped(self) != 0)
    {
        var_s1 = BS_STATE_1_IDLE;
    }
    if ((baanim_getTimer(self) > 0.3f) && (bastick_getZone(self) != BS_STICK_ZONE_ID_0)) {
        var_s1 = BS_STATE_2_SLOW_WALK;
    }
    if (player_shouldFall(self) != 0)
    {
        var_s1 = BS_STATE_2F_FALL;
    }
    if (bs_isUncontrolled(self) != 0)
    {
        var_s1 = _badata_getFirstPersonState(self, bs_getControlState(self));
    }
    bs_setState(self, var_s1);
}

void bsbtrot_ttrotExit_end(PlayerState* self)
{
    if (bs_hasStateFlags(self, bs_getNextState(self), 0x40) != 0)
    {
        player_setModelMode(self, 2);
    }
    bsbtrot_resetState(self);
}

s32 bsbtrot_ttrotExit_getScript(s32 arg0)
{
    return D_80802E90_bsbtrot[arg0];
}

void bsbtrot_state45_init(PlayerState* self)
{
    AnimCtrl* sp34;
    s32 pad;
    f32 sp2C;

    sp34 = baanim_getAnimCtrlPtr(self);
    anctrl_reset(sp34);
    anctrl_setIndex(sp34, 0x27);
    anctrl_setStart(sp34, 0.069f);
    anctrl_setPlaybackType(sp34, 3);
    anctrl_start(sp34);
    bsbtrot_enter(self);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_3_LOCKED_ROTATION);
    baphysics_set_target_yaw(self, yaw_getIdeal(self));
    sp2C = yaw_getIdeal(self);
    baphysics_set_horizontal_velocity(self, sp2C, baphysics_get_target_horizontal_velocity(self));
    func_800A0CF4(self, 1);
    func_800A0CE8(self, 1);
    bapitch_setAngularVelocity(self, 1000.0f, 12.0f);
    baroll_setAngularVelocity(self, 1000.0f, 12.0f);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    basfx_updateSlideSound(self);
    self->unk16C = 1.0f;
}

void bsbtrot_state45_update(PlayerState* self) {
    BanjoStateId nextState;
    s32 pad[2];
    f32 sp38;
    f32 sp34;

    nextState = BS_STATE_0_INVALID;
    bsbtrot_updateTurboAction(self);
    if (player_wearingTurboTrainers(self) != 0)
    {
        _bashoes_spawnShoeDust(self);
    }
    basfx_updateSlideSound(self);
    self->unk16C = ml_max_f(self->unk16C - time_getDelta(), 0.0f);
    if (bs_trotSlideTimerActive(self))
    {
        player_getFloorNormal(self, &sp38);
        ml_getYawFromVector(&sp38, &sp34);
        player_tiltToFullFloorSlope(self, 1);
        baphysics_set_target_horizontal_velocity(self, ml_map_f(bapitch_getIdeal(self), 20.0f, 60.0f, 550.0f, 700.0f));
        baphysics_set_target_yaw(self, sp34);
        _badust_updateRunningDust(self);
    }
    else
    {
        nextState = 0x15;
    }
    if (player_inWater(self) != 0)
    {
        nextState = BS_STATE_2D_SWIM_IDLE;
    }
    if ((self->unk16C == 0.0f) && (bakey_pressed(self, BUTTON_A) != 0) && (player_isStable(self) != 0)) {
        nextState = bsbtrot_selectAbilityState(self, nextState);
    }
    bs_setState(self, nextState);
}

void bsbtrot_state45_end(PlayerState* self)
{
    bsbtrot_resetState(self);
}

s32 bsbtrot_state45_getScript(s32 arg0)
{
    return D_80802EA0_bsbtrot[arg0];
}

void bsbtrot_state71_init(PlayerState* self) {
    s32 pad[2];
    f32 sp2C;
    AnimCtrl* temp_v0;

    temp_v0 = baanim_getAnimCtrlPtr(self);
    anctrl_reset(temp_v0);
    anctrl_setIndex(temp_v0, 0x27);
    anctrl_setDuration(temp_v0, 1.4f);
    anctrl_setStart(temp_v0, 0.4653f);
    anctrl_setPlaybackType(temp_v0, 3);
    anctrl_start(temp_v0);
    bsbtrot_enter(self);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_6_AIRBORNE);
    baphysics_set_target_yaw(self, yaw_getIdeal(self));
    bsbtrot_updateTargetSpeed(self);
    sp2C = yaw_getIdeal(self);
    baphysics_set_horizontal_velocity(self, sp2C, baphysics_get_target_horizontal_velocity(self));
    self->unk15C.word = 0;
}

void bsbtrot_state71_update(PlayerState* self) {
    BanjoStateId nextState;
    AnimCtrl* sp30;
    f32 sp24[3];

    nextState = BS_STATE_0_INVALID;
    sp30 = baanim_getAnimCtrlPtr(self);
    bsbtrot_updateTurboAction(self);
    if (player_wearingTurboTrainers(self) != 0) {
        _bashoes_spawnShoeDust(self);
    }
    if (baflag_isTrue(self, BA_FLAG_F) != 0) {
        baphysics_reset_horizontal_velocity(self);
    }
    else {
        bsbtrot_updateTargetSpeed(self);
    }
    baphysics_get_velocity_vec3f(self, sp24);
    switch (self->unk15C.word) {
    case 0:
        if (player_isAboutToLand(self, 0x8C) != 0) {
            anctrl_setSubrange(sp30, 0.0f, 0.7328f);
            anctrl_setDuration(sp30, 1.4f);
            anctrl_setPlaybackType(sp30, 1);
            self->unk15C.word = 1;
        }
        break;
    case 1:
        player_tiltToFullFloorSlope(self, 1);
        if (player_isStable(self) != 0) {
            player_updateStepEffects(self);
            anctrl_setSubrange(sp30, 0.0f, 0.8798f);
            anctrl_setDuration(sp30, 0.9f);
            anctrl_setPlaybackType(sp30, 1);
            yaw_setStickMode(self, 1);
            if (baphysics_get_target_horizontal_velocity(self) > 220.0f) {
                basfx_updateSlideSound(self);
            }
            _badust_updateRunningDust(self);
            self->unk15C.word = 2;
        }
        break;
    case 2:
        if (baphysics_get_target_horizontal_velocity(self) > 220.0f) {
            basfx_updateSlideSound(self);
        }
        player_tiltToFullFloorSlope(self, 1);
        if (anctrl_isStopped(sp30) != 0) {
            anctrl_setSubrange(sp30, 0.0f, 0.8898f);
            anctrl_setDuration(sp30, 2.0f);
            anctrl_setPlaybackType(sp30, 1);
            self->unk15C.word = 3;
        }
        _badust_updateRunningDust(self);
        break;
    case 3:
        if (baphysics_get_target_horizontal_velocity(self) > 220.0f) {
            basfx_updateSlideSound(self);
        }
        player_tiltToFullFloorSlope(self, 1);
        if (anctrl_isStopped(sp30) != 0) {
            anctrl_setSubrange(sp30, 0.0f, 1.0f);
            anctrl_setDuration(sp30, 1.2f);
            anctrl_setPlaybackType(sp30, 1);
            self->unk15C.word = 4;
        }
        _badust_updateRunningDust(self);
        break;
    case 4:
        if (baphysics_get_target_horizontal_velocity(self) > 220.0f) {
            basfx_updateSlideSound(self);
        }
        player_tiltToFullFloorSlope(self, 1);
        if (anctrl_isStopped(sp30) != 0) {
            nextState = 0x15;
        }
        break;
    }
    if (player_inWater(self) != 0) {
        nextState = BS_STATE_4C_LANDING_IN_WATER;
    }
    if (player_isStable(self) != 0) {
        if (bakey_pressed(self, BUTTON_A) != 0) {
            nextState = bsbtrot_selectAbilityState(self, nextState);
        }
        if (bs_trotSlideTimerActive(self)) {
            nextState = 0x45;
        }
    }
    if (func_8008E260(self) != 0) {
        nextState = BS_STATE_3D_FALL_TUMBLING;
    }
    bs_setState(self, nextState);
}

void bsbtrot_state71_end(PlayerState* self)
{
    bsbtrot_resetState(self);
}

s32 bsbtrot_state71_getScript(s32 arg0) {
    return D_80802EB0_bsbtrot[arg0];
}

void bsbtrot_state79_end(PlayerState* self)
{
    _bsrest_resetOrientation(self);
    bsbtrot_resetState(self);
}
void bsbtrot_state79_init(PlayerState* self) {
    bsbtrot_enter(self);
    _bsrest_initMovementDefault(self);
    if (player_wearingSpringyStep(self) != 0) {
        baanim_playForDuration_loopSmooth(self, 0x29B, 1.3f);
    }
    else if (player_wearingClawClambers(self) != 0) {
        baanim_playForDuration_loopSmooth(self, 0x86, 1.3f);
    }
    else {
        baanim_playForDuration_loopSmooth(self, 0x26, 1.2f);
    }
    player_setModelMode(self, 2);
}

void bsbtrot_state79_update(PlayerState* self) {
    BanjoStateId nextState;

    nextState = 0;
    bsbtrot_updateTurboAction(self);
    player_tiltToFullFloorSlope(self, 1);
    if (self->unk164.word != 0) {
        nextState = ASSET_17_ANIM_BSBFLAP;
    }
    else if (_bsrest_isReleasedDefault(self) != 0) {
        nextState = _bsrest_getNextState(self);
    }
    bs_setState(self, nextState);
}

s32 bsbtrot_state79_getScript(s32 arg0) {
    return D_80802EC0_bsbtrot[arg0];
}

void bsbtrot_state7B_init(PlayerState* self) {
    f32 sp4C;
    f32 sp40[3];
    f32 sp34[3];

    bsbtrot_enter(self);
    _bareact_selectReaction(self, bainterrupt_getValue(self));
    baanim_playForDuration_once(self, 0x66, 1.1f);
    basfx_playNextHurtSound(self, 1.0f);
    player_getCoords(self, sp40);
    func_800A32C4(self, sp34);
    ml_getYawBetweenIfDistinct(sp34, sp40, &sp4C);
    yaw_setIdeal(self, ml_normalizeAngle_f(sp4C + 180.0f));
    yaw_applyIdeal(self);
    baphysics_set_target_horizontal_velocity(self, _bareact_getHorizontalVelocity(self));
    baphysics_set_target_yaw(self, sp4C);
    baphysics_set_horizontal_velocity(self, sp4C, baphysics_get_target_horizontal_velocity(self));
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 2, BA_PHYSICS_3_LOCKED_ROTATION);
    if (_bareact_getBounceReaction(self) == 2) {
        baphysics_set_type(self, BA_PHYSICS_6_AIRBORNE);
    }
    baphysics_set_vertical_velocity(self, _bareact_getVerticalVelocity(self));
    baphysics_set_gravity(self, _bareact_getGravity(self));
    player_disableCollision(self);
    baeyes_close(self);
}

void bsbtrot_state7B_update(PlayerState* self)
{
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    if (_bareact_getBounceReaction(self) == 2)
    {
        bsbtrot_updateTargetSpeed(self);
    }
    if (baanim_isAt(self, 0.3f) != 0)
    {
        baeyes_open(self);
    }
    if (func_8008E260(self) != 0)
    {
        nextState = BS_STATE_3D_FALL_TUMBLING;
    }
    if ((player_isStable(self) != 0) && (baanim_isStopped(self) != 0))
    {
        nextState = 0x15;
    }
    if ((anctrl_isStopped(baanim_getAnimCtrlPtr(self)) != 0) && (player_inWater(self) != 0))
    {
        nextState = BS_STATE_2D_SWIM_IDLE;
    }
    bs_setState(self, nextState);
}

void bsbtrot_state7B_end(PlayerState* self) {
    player_startDamageTimer(self);
    baphysics_reset_gravity(self);
    player_enableCollision(self);
    baeyes_open(self);
    bsbtrot_resetState(self);
}

s32 bsbtrot_state7B_getScript(s32 arg0) {
    return D_80802ED0_bsbtrot[arg0];
}

void bsbtrot_state9A_init(PlayerState* self)
{
    bsbtrot_updateTurboAction(self);
    bsbtrot_enter(self);
    _bsdrone_initMode(self);
}

void bsbtrot_state9A_update(PlayerState* self)
{
    _bsdrone_updateMode(self);
    bsbtrot_updateTurboAction(self);
}
void bsbtrot_state9A_end(PlayerState* self)
{
    _bsdrone_endMode(self);
    bsbtrot_resetState(self);
}
s32 bsbtrot_state9A_getScript(s32 arg0) {
    return D_80802EE0_bsbtrot[arg0];
}

void bsbtrot_setJumpState(PlayerState* self, s32 arg1)
{
    switch (arg1)
    {
    case 0:
        baphysics_reset_gravity(self);
        break;
    case 1:
        baanim_playForDuration_onceSmooth(self, 0x298, 1.9f);
        player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_6_AIRBORNE);
        baphysics_set_target_horizontal_velocity(self, 0.0f);
        baphysics_set_gravity(self, -2700.0f);
        break;
    case 2:
        _bashoes_spawnJumpEffect(self);
        baphysics_set_type(self, BA_PHYSICS_6_AIRBORNE);
        baphysics_set_vertical_velocity(self, 2383.0f);
        basfx_playRandomPitchAndVolume(self, 0x4598, 0.95f, 1.05f, 0x7FFF, 0x7FFF);
        break;
    }
    self->unk15C.word = arg1;
}

void bsbtrot_state9C_end(PlayerState* self) {
    bsbtrot_setJumpState(self, NULL);
    _bashoes_setState(self, 2);
    _bashoes_setExpirySuppressed(self, 0);
    bsbtrot_resetState(self);
}

void bsbtrot_state9C_init(PlayerState* self) {
    bsbtrot_enter(self);
    _bashoes_setExpirySuppressed(self, 1);
    self->unk15C.word = 0;
    bsbtrot_setJumpState(self, 1);
}

void bsbtrot_state9C_update(PlayerState* self) {
    BanjoStateId sp24;
    s32 temp_v0;

    sp24 = BS_STATE_0_INVALID;
    temp_v0 = self->unk15C.word;
    switch (temp_v0) {                              /* irregular */
    case 1:
        if (baanim_isAt(self, 0.4744f) != 0) {
            bsbtrot_setJumpState(self, 2);
        }
        break;
    case 2:
        if (baanim_getTimer(self) < 0.87f) {
            _bashoes_spawnShoeEffect(self);
        }
        bsbtrot_updateTargetSpeed(self);
        if (baanim_isStopped(self) != 0) {
            sp24 = BS_STATE_2F_FALL;
        }
        break;
    }
    bs_setState(self, sp24);
}

s32 bsbtrot_state9C_getScript(s32 arg0) {
    return D_80802EF0_bsbtrot[arg0];
}

void bsbtrot_setClamberState(PlayerState* self, s32 arg1) {
    AnimCtrl* temp_a0;
    s32 pad[2];
    f32 sp28;

    temp_a0 = baanim_getAnimCtrlPtr(self);
    switch (arg1)
    {
    case 1:
        anctrl_reset(temp_a0);
        anctrl_setIndex(temp_a0, 0x11F);
        anctrl_setDuration(temp_a0, 0.9f);
        anctrl_setTransitionDuration(temp_a0, 0.1f);
        anctrl_setStart(temp_a0, 0.1734f);
        anctrl_setSubrange(temp_a0, 0.0f, 0.4f);
        anctrl_setPlaybackType(temp_a0, 1);
        anctrl_start(temp_a0);
        player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_6_AIRBORNE);
        if (bastick_distance(self) != 0.0f) {
            yaw_setIdeal(self, bastick_getAngleRelativeToBanjo(self));
        }
        baphysics_set_target_yaw(self, yaw_getIdeal(self));
        bsbtrot_updateTargetSpeed(self);
        sp28 = yaw_getIdeal(self);
        baphysics_set_horizontal_velocity(self, sp28, baphysics_get_target_horizontal_velocity(self));
        baphysics_set_vertical_velocity(self, 693.0f);
        baphysics_set_gravity(self, -1200.0f);
        basfx_play(self, 0x4432, 1.0f);
        break;
    case 2:
        baanim_setEndAndDuration(self, 0.6f, 4.0f);
        break;
    case 3:
        baanim_setEndAndDuration(self, 0.7734f, 0.9f);
        break;
    case 4:
        player_updateStepEffects(self);
        baanim_setEnd(self, 1.0f);
        break;
    }
    self->unk15C.word = arg1;
}

void bsbtrot_state95_end(PlayerState* self)
{
    baphysics_reset_gravity(self);
    bsbtrot_resetState(self);
}
void bsbtrot_state95_init(PlayerState* self) {
    bsbtrot_enter(self);
    self->unk15C.word = 0;
    bsbtrot_setClamberState(self, 1);
}

void bsbtrot_state95_update(PlayerState* self) {
    BanjoStateId nextState;
    AnimCtrl* sp30;
    f32 sp24[3];

    nextState = BS_STATE_0_INVALID;
    sp30 = baanim_getAnimCtrlPtr(self);
    bsbtrot_updateTurboAction(self);
    if (baflag_isTrue(self, BA_FLAG_F) != 0) {
        baphysics_reset_horizontal_velocity(self);
    }
    else {
        bsbtrot_updateTargetSpeed(self);
    }
    baphysics_get_velocity_vec3f(self, sp24);
    if ((bakey_released(self, BUTTON_A) != 0) && (sp24[1] > 0.0f)) {
        baphysics_reset_gravity(self);
    }
    switch (self->unk15C.word) {
    case 1:
        if (anctrl_isStopped(sp30) != 0) {
            bsbtrot_setClamberState(self, 2);
        }
        break;
    case 2:
        if (player_isAboutToLand(self, 0x82) != 0) {
            bsbtrot_setClamberState(self, 3);
        }
        break;
    case 3:
        player_tiltToFullFloorSlope(self, 1);
        if (player_isStable(self) != 0) {
            bsbtrot_setClamberState(self, 4);
        }
        break;
    case 4:
        if (anctrl_isStopped(sp30) != 0) {
            nextState = 0x15;
        }
        nextState = bsbtrot_selectNextState(self, nextState);
        break;
    }
    if (player_isStable(self) == 0) {
        if (func_8008E260(self) != 0) {
            nextState = BS_STATE_3D_FALL_TUMBLING;
        }
        if (player_inWater(self) != 0) {
            nextState = BS_STATE_4C_LANDING_IN_WATER;
        }
    }
    bs_setState(self, nextState);
}

s32 bsbtrot_state95_getScript(s32 arg0) {
    return D_80802F00_bsbtrot[arg0];
}

void bsbtrot_enterClamber(PlayerState* self) {
    if (bs_hasStateFlags(self, bs_getPreviousState(self), 0x800) == 0) {
        _bashoessuck_setCollisionMode((s32)self);
        self->unk160.word = 1;
        player_setCharacterShadowEnabled(self, 0);
        player_setTintMode(self, 3);
        bacamctrl_setOverrideState(self, 0x19);
    }
}

void bsbtrot_exitClamber(PlayerState* self) {
    if (bs_hasStateFlags(self, bs_getNextState(self), 0x800) == 0) {
        _bashoessuck_resetMovement(self);
        self->unk160.word = 0;
        player_setCharacterShadowEnabled(self, 1);
        player_setTintMode(self, -1);
        bacamctrl_clearOverrideState(self);
    }
}

void bsbtrot_state17C_init(PlayerState* self) {
    bsbtrot_enter(self);
    bsbtrot_enterClamber(self);
    baanim_playForDuration_loopSmooth(self, bsbtrot_getWalkAnimation(self), 0.53f);
    player_setUpdateTypes(self, BAANIM_UPDATE_2_SCALE_HORZ, YAW_TYPE_1_DEFAULT, 9, 0x12);
    bsbtrot_updateAnimationSpeed(self);
}

void bsbtrot_state17C_update(PlayerState* self) {
    BanjoStateId nextState;
    f32 sp28[3];

    nextState = BS_STATE_0_INVALID;
    player_setFallPosition(self);
    bsbtrot_triggerShoeAction(self);
    bsbtrot_updateAnimationSpeed(self);
    bsbtrot_updateTurboAction(self);
    bsbtrot_setAnimation(self, bsbtrot_getWalkAnimation(self));
    _bashoessuck_updateSplineAlignment(self);
    bsbtrot_updateTargetSpeed(self);
    bsbtrot_updateFootsteps(self);
    if ((bastick_getZone(self) == BS_STICK_ZONE_ID_0) && (baphysics_is_horizontal_speed_within(self, 1.0f) != 0))
    {
        nextState = 0x17B;
    }
    if ((bsbtrot_shouldExit(self) != 0) || (player_wearingClawClambers(self) == 0))
    {
        nextState = BS_STATE_17_TTROT_EXIT;
    }
    if (bakey_pressed(self, BUTTON_A) != 0)
    {
        nextState = bsbtrot_selectAbilityState(self, nextState);
    }
    if (player_inWater(self) != 0) {
        nextState = BS_STATE_2D_SWIM_IDLE;
    }
    if (_bamovespline_isNearStart(self, 100.0f) != 0)
    {
        nextState = 0x71;
    }
    if (_bamovespline_entrypoint_3(self) != 0)
    {
        nextState = BS_STATE_16_TTROT_WALK;
    }
    if (_bamovespline_hasReachedForwardEnd(self) != 0)
    {

        if (_bashoes_entrypoint_2(self) == 2)
        {
            _bashoessuck_getSplinePosition(self, sp28);
            nextState = _badrone_entrypoint_23(self, sp28);
        }
        else
        {
            nextState = BS_STATE_16_TTROT_WALK;
        }
    }
    bs_setState(self, nextState);
}

void bsbtrot_state17C_end(PlayerState* self)
{
    bsbtrot_exitClamber(self);
    bsbtrot_resetState(self);
}
s32 bsbtrot_state17C_getScript(s32 arg0) {
    return D_80802F10_bsbtrot[arg0];
}

void bsbtrot_state17B_init(PlayerState* self) {
    bsbtrot_enter(self);
    bsbtrot_enterClamber(self);
    baanim_playForDuration_loopSmooth(self, 0x86, 1.3f);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 9, 0x12);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
}

void bsbtrot_state17B_update(PlayerState* self) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    bsbtrot_triggerShoeAction(self);
    bsbtrot_updateTurboAction(self);
    _bashoessuck_updateSplineAlignment(self);
    if (player_wearingClawClambers(self) == 0) {
        nextState = BS_STATE_17_TTROT_EXIT;
    }
    bs_setState(self, bsbtrot_selectNextState(self, nextState));
}

void bsbtrot_state17B_end(PlayerState* self)
{
    bsbtrot_exitClamber(self);
    bsbtrot_resetState(self);
}

s32 bsbtrot_state17B_getScript(s32 arg0) {
    return D_80802F20_bsbtrot[arg0];
}