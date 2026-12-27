#include "bs/walk.h"



void bswalk_updateTargetVelocity(PlayerState* self)
{
    f32 sp24;
    BsStickZoneId sp20;

    sp24 = bastick_getZonePosition(self);
    sp20 = bastick_getZone(self);
    if ((player_should_wade(self) != 0) && (player_isStable(self) != 0))
    {
        if (sp20 == BS_STICK_ZONE_ID_0)
        {
            baphysics_set_target_horizontal_velocity(self, 0.0f);
            return;
        }
        baphysics_set_target_horizontal_velocity(self, ml_mapNormal_f(bastick_distance(self), 30.0f, 150.0f));
        return;
    }
    switch (sp20)
    {
        case BS_STICK_ZONE_ID_0:
            baphysics_set_target_horizontal_velocity(self, 0.0f);
            return;
        case BS_STICK_ZONE_ID_1:
            baphysics_set_target_horizontal_velocity(self, ml_mapNormal_f(sp24, 30.0f, 80.0f));
            return;
        case BS_STICK_ZONE_ID_2:
            baphysics_set_target_horizontal_velocity(self, ml_mapNormal_f(sp24, 80.0f, 150.0f));
            return;
        case BS_STICK_ZONE_ID_3:
            baphysics_set_target_horizontal_velocity(self, ml_mapNormal_f(sp24, 150.0f, 225.0f));
            return;
        case BS_STICK_ZONE_ID_4:
            baphysics_set_target_horizontal_velocity(self, ml_mapNormal_f(sp24, 225.0f, 500.0f));
        default:
            return;
    }
}

void bswalk_updateAnimationDuration(PlayerState* self)
{
    if (func_8008E1A0(self) != 0)
    {
        baanim_setDurationScale(self, ml_map_f(baphysics_get_horizontal_velocity_percentage(self), 0.0f, 1.0f, 0.5f, 0.9f));
        return;
    }
    baanim_setDurationScale(self, 1.0f);
}

void bswalk_setSlowerGaitDelay(PlayerState* self, f32 arg1)
{
    self->unk16C = arg1;
}

void bswalk_updateSlowerGaitDelay(PlayerState* self)
{
    self->unk16C = ml_max_f(0.0f, self->unk16C - time_getDelta());
}

s32 bswalk_isSlowerGaitDelayFinished(PlayerState* self)
{
    return self->unk16C == 0.0f;
}

BanjoStateId bswalk_selectAttackState(PlayerState* self, BanjoStateId arg1)
{
    if (bakey_pressed(self, BUTTON_B) != 0)
    {
        if (baphysics_get_target_horizontal_velocity(self) > 225.0f)
        {
            arg1 = bs_getRollOrPackWhackState(self, arg1);
        }
        else
        {
            arg1 = bs_getTypeOfGroundedAttack(self, arg1);
        }
    }
    return arg1;
}

f32 bswalk_entrypoint_0(s32 arg0)
{
    return 500.0f;
}

void bswalk_entrypoint_1(PlayerState* self)
{
    bswalk_updateTargetVelocity(self);
}

void bswalk_tiptoe_end(PlayerState* self)
{
    func_800A2EDC(self, 1.0f);
    if (player_isSplitWithoutPack(self) != 0)
    {
        _bapackctrl_setMode(self, 3);
    }
}

void bswalk_tiptoe_init(PlayerState* self)
{
    AnimCtrl* temp_s0;
    f32 sp28;

    temp_s0 = baanim_getAnimCtrlPtr(self);
    if (bs_getPreviousState(self) == BS_STATE_2_SLOW_WALK)
    {
        sp28 = anim_getTimer(anctrl_getAnimation(temp_s0));
    }
    else
    {
        sp28 = 0.0f;
    }
    anctrl_reset(temp_s0);
    anctrl_setIndex(temp_s0, 2);
    anctrl_setDuration(temp_s0, 0.43f);
    anctrl_setStart(temp_s0, sp28);
    anctrl_setPlaybackType(temp_s0, 2);
    anctrl_start(temp_s0);
    player_setUpdateTypes(self, BAANIM_UPDATE_2_SCALE_HORZ, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
    baanim_setDurationRange(self, 0.3f, 1.5f);
    baanim_setSpeedDurationRange(self, 30.0f, 80.0f, 1.8f, 1.2f);
    bastick_resetZones(self);
    func_800A2EDC(self, 0.2f);
    if (player_isSplitWithoutPack(self) != 0)
    {
        _bapackctrl_setMode(self, 2);
    }
}

void bswalk_tiptoe_update(PlayerState* self)
{
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    bswalk_updateAnimationDuration(self);
    if (bastick_distance(self) == 0.0f)
    {
        yaw_setIdeal(self, yaw_get(self));
    }
    player_playStepAtAnimTime(self, 0.47f, 4);
    player_playStepAtAnimTime(self, 0.97f, 3);
    bswalk_updateTargetVelocity(self);
    switch (bastick_getZone(self))
    {
        case BS_STICK_ZONE_ID_0:
            if (baphysics_is_horizontal_speed_within(self, 1.0f) != 0)
            {
                nextState = BS_STATE_1_IDLE;
            }
            break;
        case BS_STICK_ZONE_ID_2:
            nextState = BS_STATE_2_SLOW_WALK;
            break;
        case BS_STICK_ZONE_ID_3:
            nextState = BS_STATE_3_WALK;
            break;
        case BS_STICK_ZONE_ID_4:
            nextState = BS_STATE_4_RUN;
            break;
    }
    if (player_should_wade(self) != 0)
    {
        nextState = BS_STATE_7A_WADING_WALK;
    }
    if (bainput_should_enter_first_person(self) != 0)
    {
        nextState = _badrone_entrypoint_24(self);
    }
    if (player_shouldFall(self) != 0)
    {
        nextState = BS_STATE_2F_FALL;
    }
    if (bakey_held(self, BUTTON_Z) != 0)
    {
        nextState = BS_STATE_7_CROUCH;
    }
    nextState = bswalk_selectAttackState(self, nextState);
    if (bakey_pressed(self, BUTTON_A) != 0)
    {
        nextState = bs_getTypeOfJump(self);
        if (baphysics_get_target_horizontal_velocity(self) == 0.0f)
        {
            if (player_canSplitUp(self) != 0)
            {
                nextState = 0xB8;
            }
            else if (player_canSwap(self) != 0)
            {
                _baduo_swapCharacters(self);
                return;
            }
        }
    }
    if (bs_slideTimerActive(self))
    {
        nextState = _badrone_entrypoint_25(self);
    }
    if (player_inWater(self) != 0)
    {
        nextState = BS_STATE_2D_SWIM_IDLE;
    }
    bs_setState(self, bs_getStateFromPendingFlags(self, nextState));
}
BsScript D_80801520_bswalk[] = {
    _bswalk_tiptoe_end,
    _bswalk_tiptoe_init,
    _bswalk_tiptoe_update,
    bainterrupt_updateHeldActorResponse
};

//TipToe
BsScript bswalk_tiptoe_getScript(s32 arg0)
{
    return D_80801520_bswalk[arg0];
}

void bswalk_slowWalk_init(PlayerState* self)
{
    AnimCtrl* temp_s0;
    f32 sp28;

    temp_s0 = baanim_getAnimCtrlPtr(self);
    if (bs_getPreviousState(self) == BS_STATE_3_WALK)
    {
        sp28 = anim_getTimer(anctrl_getAnimation(temp_s0));
    }
    else
    {
        sp28 = 0.0f;
    }
    anctrl_reset(temp_s0);
    anctrl_setIndex(temp_s0, 3);
    anctrl_setDuration(temp_s0, 0.43f);
    anctrl_setStart(temp_s0, sp28);
    anctrl_setPlaybackType(temp_s0, 2);
    anctrl_start(temp_s0);
    player_setUpdateTypes(self, BAANIM_UPDATE_2_SCALE_HORZ, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
    baanim_setDurationRange(self, 0.3f, 1.5f);
    baanim_setSpeedDurationRange(self, 80.0f, 150.0f, 1.3f, 0.6f);
    bastick_resetZones(self);
    if (player_isSplitWithoutPack(self) != 0)
    {
        _bapackctrl_setMode(self, 2);
    }
}

void bswalk_slowWalk_update(PlayerState* self)
{
    BanjoStateId var_s1;
    var_s1 = BS_STATE_0_INVALID;
    bswalk_updateAnimationDuration(self);
    if (bastick_distance(self) == 0.0f)
    {
        yaw_setIdeal(self, yaw_get(self));
    }
    player_playStepAtAnimTime(self, 0.4f, 4);
    player_playStepAtAnimTime(self, 0.9f, 3);
    bswalk_updateTargetVelocity(self);
    switch (bastick_getZone(self))
    {
    case BS_STICK_ZONE_ID_0:
        if (baphysics_is_horizontal_speed_within(self, 3.0f) != 0)
        {
            var_s1 = BS_STATE_1_IDLE;
        }
        break;
    case BS_STICK_ZONE_ID_1:
        var_s1 = BS_STATE_1F_TIPTOE;
        break;
    case BS_STICK_ZONE_ID_3:
        var_s1 = BS_STATE_3_WALK;
        break;
    case BS_STICK_ZONE_ID_4:
        var_s1 = BS_STATE_4_RUN;
        break;
    }
    if (player_should_wade(self) != 0)
    {
        var_s1 = BS_STATE_7A_WADING_WALK;
    }
    if (bainput_should_enter_first_person(self) != 0) {
        var_s1 = _badrone_entrypoint_24(self);
    }
    if (player_shouldFall(self) != 0)
    {
        var_s1 = BS_STATE_2F_FALL;
    }
    if (bakey_held(self, BUTTON_Z) != 0)
    {
        var_s1 = BS_STATE_7_CROUCH;
    }
    var_s1 = bswalk_selectAttackState(self, var_s1);
    if (bakey_pressed(self, BUTTON_A) != 0)
    {
        var_s1 = bs_getTypeOfJump(self);
        if (baphysics_get_target_horizontal_velocity(self) == 0.0f)
        {
            if (player_canSplitUp(self) != 0)
            {
                var_s1 = 0xB8;
            }
            else if (player_canSwap(self) != 0)
            {
                _baduo_swapCharacters(self);
                return;
            }
        }
    }
    if (bs_slideTimerActive(self))
    {
        var_s1 = _badrone_entrypoint_25(self);
    }
    if (player_inWater(self) != 0)
    {
        var_s1 = BS_STATE_2D_SWIM_IDLE;
    }
    bs_setState(self, bs_getStateFromPendingFlags(self, var_s1));
}

void bswalk_slowWalk_end(PlayerState* self)
{
    if (player_isSplitWithoutPack(self) != 0)
    {
        _bapackctrl_setMode(self, 3);
    }
}

BsScript D_80801530_bswalk[] = {
    _bswalk_slowWalk_end,
    _bswalk_slowWalk_init,
    _bswalk_slowWalk_update,
    bainterrupt_updateHeldActorResponse
};

//Slow Walk
BsScript bswalk_state2_getScript(s32 arg0)
{
    return D_80801530_bswalk[arg0];
}

void bswalk_walk_init(PlayerState* self)
{
    AnimCtrl* temp_s0;
    f32 sp28;
    BanjoStateId temp_v0;

    temp_s0 = baanim_getAnimCtrlPtr(self);
    temp_v0 = bs_getPreviousState(self);
    if ((temp_v0 != BS_STATE_2_SLOW_WALK) && (temp_v0 != BS_STATE_4_RUN))
    {
        sp28 = 0.0f;
    }
    else
    {
        sp28 = anim_getTimer(anctrl_getAnimation(temp_s0));
    }
    anctrl_reset(temp_s0);
    anctrl_setIndex(temp_s0, 0xC);
    anctrl_setDuration(temp_s0, 0.66f);
    anctrl_setTransitionDuration(temp_s0, 0.14f);
    anctrl_setStart(temp_s0, sp28);
    anctrl_setPlaybackType(temp_s0, 2);
    anctrl_start(temp_s0);
    player_setUpdateTypes(self, BAANIM_UPDATE_2_SCALE_HORZ, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
    baanim_setDurationRange(self, 0.3f, 1.5f);
    baanim_setSpeedDurationRange(self, 150.0f, 225.0f, 0.92f, 0.58f);
    bswalk_setSlowerGaitDelay(self, 0.3f);
    bastick_resetZones(self);
    if (player_isSplitWithoutPack(self) != 0)
    {
        _bapackctrl_setMode(self, 2);
    }
}

void bswalk_walk_update(PlayerState* self)
{
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    bswalk_updateAnimationDuration(self);
    player_playStepAtAnimTime(self, 0.4f, 4);
    player_playStepAtAnimTime(self, 0.9f, 3);
    bswalk_updateSlowerGaitDelay(self);
    bswalk_updateTargetVelocity(self);
    switch (bastick_getZone(self))
    {
        case BS_STICK_ZONE_ID_0:
        case BS_STICK_ZONE_ID_1:
        case BS_STICK_ZONE_ID_2:
            if ((baphysics_is_horizontal_speed_within(self, 150.0f) != 0) && (bswalk_isSlowerGaitDelayFinished(self) != 0))
            {
                nextState = BS_STATE_2_SLOW_WALK;
            }
            break;
        case BS_STICK_ZONE_ID_4:
            nextState = BS_STATE_4_RUN;
            break;
    }
    if (player_should_wade(self) != 0)
    {
        nextState = BS_STATE_7A_WADING_WALK;
    }
    if ((player_isTurningAround(self) != 0) && (baphysics_get_horizontal_velocity(self) > 125.0f))
    {
        nextState = BS_STATE_C_QUICK_TURN;
    }
    if (bainput_should_enter_first_person(self) != 0)
    {
        nextState = _badrone_entrypoint_24(self);
    }
    if (player_shouldFall(self) != 0)
    {
        nextState = BS_STATE_2F_FALL;
    }
    if (bakey_held(self, BUTTON_Z) != 0)
    {
        nextState = BS_STATE_7_CROUCH;
    }
    nextState = bswalk_selectAttackState(self, nextState);
    if (bakey_pressed(self, BUTTON_A) != 0) 
    {
        nextState = bs_getTypeOfJump(self);
        if (baphysics_get_target_horizontal_velocity(self) == 0.0f)
        {
            if (player_canSplitUp(self) != 0) 
            {
                nextState = 0xB8;
            }
            else if (player_canSwap(self) != 0)
            {
                _baduo_swapCharacters(self);
                return;
            }
        }
    }
    if (bs_slideTimerActive(self))
    {
        nextState = _badrone_entrypoint_25(self);
    }
    if (player_inWater(self) != 0)
    {
        nextState = BS_STATE_2D_SWIM_IDLE;
    }
    bs_setState(self, bs_getStateFromPendingFlags(self, nextState));
}

void bswalk_walk_end(PlayerState* self)
{
    if (player_isSplitWithoutPack(self) != 0)
    {
        _bapackctrl_setMode(self, 3);
    }
}

BsScript D_80801540_bswalk[] = {
    _bswalk_walk_end,
    _bswalk_walk_init,
    _bswalk_walk_update,
    bainterrupt_updateHeldActorResponse

};

//Walk
BsScript bswalk_walk_getScript(s32 arg0)
{
    return D_80801540_bswalk[arg0];
}

void bswalk_run_init(PlayerState* self)
{
    AnimCtrl* sp34;
    f32 sp30;
    s32 sp2C;

    sp34 = baanim_getAnimCtrlPtr(self);
    sp2C = 1;
    sp30 = 0.0f;
    switch (bs_getPreviousState(self))
    {
        case BS_STATE_1_IDLE:
        case BS_STATE_2_SLOW_WALK:
            if (baphysics_get_horizontal_velocity(self) < 200.0f)
            {
                _badust_emitForwardDust(self, 0.0f, 0.0f);
            }
            break;
        case BS_STATE_C_QUICK_TURN:
            sp2C = 0;
            break;
        case BS_STATE_3_WALK:
            sp30 = anim_getTimer(anctrl_getAnimation(sp34));
            break;
    }
    anctrl_reset(sp34);
    anctrl_setSmoothTransition(sp34, sp2C);
    anctrl_setIndex(sp34, 0xC);
    anctrl_setDuration(sp34, 0.66f);
    anctrl_setTransitionDuration(sp34, 0.1f);
    anctrl_setStart(sp34, sp30);
    anctrl_setPlaybackType(sp34, 2);
    anctrl_start(sp34);
    player_setUpdateTypes(self, BAANIM_UPDATE_2_SCALE_HORZ, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
    baanim_setDurationRange(self, 0.3f, 1.5f);
    baanim_setSpeedDurationRange(self, 225.0f, 500.0f, 0.54f, 0.44f);
    bapitch_setAngularVelocity(self, 1000.0f, 12.0f);
    baroll_setAngularVelocity(self, 1000.0f, 12.0f);
    bswalk_setSlowerGaitDelay(self, 0.3f);
    bastick_resetZones(self);
    if (player_isSplitWithoutPack(self) != 0)
    {
        _bapackctrl_setMode(self, 2);
    }
}

void bswalk_run_update(PlayerState* self)
{
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    bswalk_updateAnimationDuration(self);
    player_tiltToFloorSlope(self, 0, 0.5f);
    player_playStepAtAnimTime(self, 0.4f, 4);
    player_playStepAtAnimTime(self, 0.9f, 3);
    bswalk_updateSlowerGaitDelay(self);
    bswalk_updateTargetVelocity(self);
    switch (bastick_getZone(self))
    {
        case BS_STICK_ZONE_ID_0:
            if (baphysics_is_horizontal_speed_within(self, 18.0f) != 0)
            {
                nextState = BS_STATE_1_IDLE;
            }
            if (bainput_should_enter_first_person(self) != 0)
            {
                nextState = _badrone_entrypoint_24(self);
            }
            break;
        case BS_STICK_ZONE_ID_1:
        case BS_STICK_ZONE_ID_2:
            if (baphysics_is_horizontal_speed_within(self, 150.0f) != 0)
            {
                nextState = BS_STATE_2_SLOW_WALK;
            }
            if (bainput_should_enter_first_person(self) != 0)
            {
                nextState = _badrone_entrypoint_24(self);
            }
            break;
        case BS_STICK_ZONE_ID_3:
            if ((baphysics_is_horizontal_speed_within(self, 225.0f) != 0) && (bswalk_isSlowerGaitDelayFinished(self) != 0))
            {
                nextState = BS_STATE_3_WALK;
            }
            if (bainput_should_enter_first_person(self) != 0)
            {
                nextState = _badrone_entrypoint_24(self);
            }
            break;
    }
    if (player_should_wade(self) != 0) {
        nextState = BS_STATE_7A_WADING_WALK;
    }
    if ((player_isTurningAround(self) != 0) && (baphysics_get_horizontal_velocity(self) > 125.0f)) {
        nextState = BS_STATE_C_QUICK_TURN;
    }
    if (player_shouldFall(self) != 0)
    {
        nextState = BS_STATE_2F_FALL;
    }
    if (bakey_held(self, BUTTON_Z) != 0)
    {
        nextState = BS_STATE_7_CROUCH;
    }
    nextState = bswalk_selectAttackState(self, nextState);
    if (bakey_pressed(self, BUTTON_A) != 0)
    {
        nextState = bs_getTypeOfJump(self);
        if (baphysics_get_target_horizontal_velocity(self) == 0.0f)
        {
            if (player_canSplitUp(self) != 0)
            {
                nextState = 0xB8;
            }
            else if (player_canSwap(self) != 0)
            {
                _baduo_swapCharacters(self);
                return;
            }
        }
    }
    if (bs_slideTimerActive(self))
    {
        nextState = _badrone_entrypoint_25(self);
    }
    if (player_inWater(self) != 0)
    {
        nextState = BS_STATE_2D_SWIM_IDLE;
    }
    bs_setState(self, bs_getStateFromPendingFlags(self, nextState));
}

void bswalk_run_end(PlayerState* self)
{
    bapitch_setIdeal(self, 0.0f);
    baroll_setIdeal(self, 0.0f);
    if (player_isSplitWithoutPack(self) != 0)
    {
        _bapackctrl_setMode(self, 3);
    }
}
BsScript D_80801550_bswalk[] = {
    _bswalk_run_end,
    _bswalk_run_init,
    _bswalk_run_update,
    bainterrupt_updateHeldActorResponse
};

//Run
BsScript bswalk_run_getScript(s32 arg0)
{
    return D_80801550_bswalk[arg0];
}

void bswalk_wading_end(PlayerState* arg0) 
{
}

void bswalk_wading_init(PlayerState* self)
{
    baanim_playForDuration_loopSmooth(self, 0xB, 0.43f);
    player_setUpdateTypes(self, BAANIM_UPDATE_2_SCALE_HORZ, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
    baanim_setDurationRange(self, 0.3f, 1.5f);
    baanim_setSpeedDurationRange(self, 30.0f, 150.0f, 1.2f, 0.9f);
}

void bswalk_wading_update(PlayerState* self)
{
    BanjoStateId var_s1;

    var_s1 = BS_STATE_0_INVALID;
    bswalk_updateAnimationDuration(self);
    player_playStepAtAnimTime(self, 0.4f, 4);
    player_playStepAtAnimTime(self, 0.9f, 3);
    bswalk_updateTargetVelocity(self);
    if (player_should_wade(self) == 0)
    {
        var_s1 = BS_STATE_2_SLOW_WALK;
    }
    if (bastick_getZone(self) == BS_STICK_ZONE_ID_0)
    {
        var_s1 = BS_STATE_1_IDLE;
    }
    if (bainput_should_enter_first_person(self) != 0)
    {
        var_s1 = _badrone_entrypoint_24(self);
    }
    if (player_shouldFall(self) != 0)
    {
        var_s1 = BS_STATE_2F_FALL;
    }
    if (bakey_held(self, BUTTON_Z) != 0)
    {
        var_s1 = BS_STATE_7_CROUCH;
    }
    var_s1 = bswalk_selectAttackState(self, var_s1);
    if (bakey_pressed(self, BUTTON_A) != 0)
    {
        var_s1 = bs_getTypeOfJump(self);
    }
    if (bs_slideTimerActive(self))
    {
        var_s1 = _badrone_entrypoint_25(self);
    }
    if (player_inWater(self) != 0)
    {
        var_s1 = BS_STATE_2D_SWIM_IDLE;
    }
    bs_setState(self, bs_getStateFromPendingFlags(self, var_s1));
}
BsScript D_80801560_bswalk[] = {
    _bswalk_wading_end,
    _bswalk_wading_init,
    _bswalk_wading_update,
    bainterrupt_applyDefaultReaction
};
//Wading Walk
BsScript bswalk_wadingWalk_getScript(s32 arg0) {
    return D_80801560_bswalk[arg0];
}

void bswalk_playSpeedScaledAnimation(PlayerState* self, f32 arg1)
{
    if (arg1 < 150.0f)
    {
        baanim_playSpeedScaled(self, 3, 80.0f, 150.0f, 1.3f, 0.6f);
        return;
    }
    else
    {
        baanim_playSpeedScaled(self, 0xC, 225.0f, 500.0f, 0.54f, 0.44f);
    }
}