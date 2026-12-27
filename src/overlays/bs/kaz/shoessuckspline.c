#include "common.h"

#include "bs/kaz/shoessuckspline.h"

extern s32 D_80800470_bskazshoessuckspline[];
extern s32 D_80800480_bskazshoessuckspline[];

void bskazshoessuckspline_handleInterrupt(PlayerState *self) {
    f32 sp24[3];

    if ((_bashoes_getType(self) == 4) && (bs_getInterruptType(self) == 0x58)) {
        if (baflag_isTrue(self, BA_FLAG_3D) == 0) {
            bainterrupt_getPosition(self, &sp24);
            if (_bashoessuck_enterSpline(self, &sp24) != 0) {
                baflag_set(self, BA_FLAG_3D);
                bs_setState(self, BS_STATE_188);
                bs_setInterruptResponse(self, 2);
            }
        }
    } else {
        bainterrupt_applyDefaultReaction(self);
    }
}

void bskazshoessuckspline_enter(PlayerState *self) {
    if (bs_hasStateFlags(self, bs_getPreviousState(self), 0x800) == 0) {
        _bashoessuck_setCollisionMode(self);
        player_setCharacterShadowEnabled(self, 0);
        player_setTintMode(self, 3);
        bacamctrl_setOverrideState(self, 0x19);
    }
}

void bskazshoessuckspline_exit(PlayerState *self) {
    if (bs_hasStateFlags(self, bs_getNextState(self), 0x800) == 0) {
        _bashoessuck_resetMovement(self);
        baflag_clear(self, BA_FLAG_3D);
        player_setCharacterShadowEnabled(self, 1);
        player_setTintMode(self, -1);
        bacamctrl_clearOverrideState(self);
    }
}

void bskazshoessuckspline_endShoeRide(PlayerState *self) {
    bskazshoessuckspline_exit(self);
    _bskaz_end(self);
}

void bskazshoessuckspline_startShoeRide(PlayerState *self) {
    _bskaz_init(self);
    bskazshoessuckspline_enter(self);
    _bskazmove_setShoeAnimation(self, 4);
    player_setUpdateTypes(self, 2, 1, 9, 0x12);
}

void bskazshoessuckspline_update(PlayerState *self) {
    BanjoStateId next_state;
    f32 sp20[3];

    next_state = BS_STATE_0_INVALID;
    player_setFallPosition(self);
    _bskazmove_playFootsteps(self);
    _bskazmove_updateSpeed(self);
    _bashoessuck_updateSplineAlignment(self);
    if ((bastick_getZone(self) == BS_STICK_ZONE_ID_0) && (baphysics_is_horizontal_speed_within(self, 1) != 0)) {
        next_state = BS_STATE_187;
    }
    if (bakey_pressed(self, BUTTON_A) != 0) {
        next_state = _bskaz_getJumpState(self);
    }
    if ((_bamovespline_isNearStart(self, 100) != 0) || (_bashoes_getType(self) != SHOETYPE_CLAW_CLAMBER)) {
        next_state = BS_STATE_DF;
    }
    if (_bamovespline_entrypoint_3(self) != 0) {
        next_state = BS_STATE_C7;
    }
    if (_bamovespline_hasReachedForwardEnd(self) != 0) {
        if (_bashoes_entrypoint_2(self) == 2) {
            _bashoessuck_getSplinePosition(self, &sp20);
            next_state = _badrone_entrypoint_23(self, &sp20);
        } else {
            next_state = BS_STATE_C7;
        }
    }
    bs_setState(self, next_state);
}

s32 bskazshoessuckspline_state188_getScript(s32 idx) {
    return D_80800470_bskazshoessuckspline[idx];
}

void bskazshoessuckspline_startSplineRide(PlayerState *self) {
    _bskaz_init(self);
    bskazshoessuckspline_enter(self);
    baanim_playForDuration_loopSmooth(self, ASSET_A4_ANIM_BSKAZSHOESSUCKSPLINE, 6.5);
    player_setUpdateTypes(self, 1, 1, 9, 0x12);
    baphysics_set_target_horizontal_velocity(self, 0);
}

void bskazshoessuckspline_updateSplineRide(PlayerState *self) {
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    if ((baflag_isTrue(self, BA_FLAG_3D) != 0) && (_bashoes_getType(self) == SHOETYPE_CLAW_CLAMBER)) {
        _bashoessuck_updateSplineAlignment(self);
        if (bastick_getZone(self) > BS_STICK_ZONE_ID_0) {
            next_state = BS_STATE_188;
        }
    } else {
        if (player_shouldFall(self) != 0) {
            next_state = BS_STATE_DF;
        } else {
            next_state = BS_STATE_BB;
        }
    }
    bs_setState(self, next_state);
}

void bskazshoessuckspline_state187_end(PlayerState *self) {
    bskazshoessuckspline_exit(self);
    _bskaz_end(self);
}

s32 bskazshoessuckspline_state187_getScript(s32 idx) {
    return D_80800480_bskazshoessuckspline[idx];
}
