#include "bs/rebound.h"

void bsrebound_startBounce(PlayerState *self) {
    _babounce_start(self, 2);
    _babounce_startAnimation(self, 0xF, 0.5823f);
}

void bsrebound_updateBounce(PlayerState *self) {
    BanjoStateId next_state;
    AnimCtrl *animCtrl;

    next_state = BS_STATE_0_INVALID;
    animCtrl = baanim_getAnimCtrlPtr(self);
    if (_babounce_isReaction(self) != 0) {
        _bswalk_entrypoint_1(self);
    }

    if (_babounce_updateAnimation(self) != 0) {
        next_state = BS_STATE_1_IDLE;
    }

    if (_babounce_getState(self) == 2) {
        if (func_8008E260(self) != 0) {
            next_state = BS_STATE_3D_FALL_TUMBLING;
        }
        if ((anctrl_isStopped(animCtrl) != 0) && (player_shouldFall(self) != 0)) {
            next_state = BS_STATE_2F_FALL;
        }
    }

    bs_setState(self, next_state);
}

void bsrebound_restoreBouncePhysics(PlayerState *self) {
    _babounce_restorePhysics(self);
}

s32 bsrebound_getScript(s32 idx) {
    return D_80800120_bsrebound[idx];
}
