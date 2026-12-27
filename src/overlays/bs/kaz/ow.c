#include "common.h"

#include "bs/kaz/ow.h"

extern s32 D_808002D0_bskazow[];
extern s32 D_808002E0_bskazow[];

void bskazow_resetBounce(PlayerState *self) {
    _babounce_restorePhysics(self);
    _bskaz_end(self);
}

void bskazow_startBounce(PlayerState *self) {
    AnimCtrl *animCtrl;

    animCtrl = baanim_getAnimCtrlPtr(self);
    _bskaz_init(self);
    _babounce_start(self, 1);
    _babounce_startTimedAnimation(self, 0xC9, 0.4692, 2.1, 1.2f);
    anctrl_setAnimTimer(animCtrl, 0.1792);
}

void bskazow_updateBounce(PlayerState *self) {
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    if (baanim_isAt(self, 0.3) != 0) {
        baeyes_open(self);
    }
    if (_babounce_isReaction(self) != 0) {
        _bskazmove_updateSpeed(self);
    }
    if (_babounce_updateAnimation(self) != 0) {
        next_state = BS_STATE_BB;
    }
    if ((player_inWater(self) != 0) && (baphysics_get_vertical_velocity(self) <= 0.0f)) {
        next_state = BS_STATE_160;
    }
    bs_setState(self, next_state);
}

s32 bskazow_state100_getScript(s32 idx) {
    return D_808002D0_bskazow[idx];
}

void bskazow_state13A_end(PlayerState *self) {
    _babounce_restorePhysics(self);
    _bskaz_end(self);
}

void bskazow_startBounceHigh(PlayerState *self) {
    AnimCtrl *animCtrl;

    animCtrl = baanim_getAnimCtrlPtr(self);
    _bskaz_init(self);
    _babounce_start(self, 2);
    _babounce_startTimedAnimation(self, 0xC9, 0.4692, 2.5, 1.8f);
    anctrl_setAnimTimer(animCtrl, 0.1792);
}

void bskazow_updateBounceHigh(PlayerState *self) {
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    if (baanim_isAt(self, 0.3) != 0) {
        baeyes_open(self);
    }
    if (_babounce_isReaction(self) != 0) {
        _bskazmove_updateSpeed(self);
    }
    if (_babounce_updateAnimation(self) != 0) {
        next_state = BS_STATE_BB;
    }
    if ((player_inWater(self) != 0) && (baphysics_get_vertical_velocity(self) <= 0.0f)) {
        next_state = BS_STATE_160;
    }
    bs_setState(self, next_state);
}

s32 bskazow_state13A_getScript(s32 idx) {
    return D_808002E0_bskazow[idx];
}

