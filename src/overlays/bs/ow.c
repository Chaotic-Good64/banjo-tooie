#include "bs/ow.h"

void bsow_startBounce(PlayerState *self) {
    _babounce_start(self, 1);
    _babounce_startAnimation(self, ASSET_4D_ANIM_BSOW_UNKNOWN, 0.5344f);
}

void bsow_updateBounce(PlayerState *self) {
    BanjoStateId next_State;

    next_State = BS_STATE_0_INVALID;
    if (baanim_isAt(self, 0.3f) != 0) {
        baeyes_open(self);
    }
    if (_babounce_isReaction(self) != 0) {
        _bswalk_entrypoint_1(self);
    }
    if (_babounce_updateAnimation(self) != 0) {
        next_State = BS_STATE_1_IDLE;
    }
    if (_babounce_getState(self) == 2) {
        if (func_8008E260(self) != 0) {
            next_State = BS_STATE_3D_FALL_TUMBLING;
        }
        if ((player_inWater(self) != 0) && (baphysics_get_vertical_velocity(self) <= 0.0f)) {
            next_State = BS_STATE_4C_LANDING_IN_WATER;
        }
    }
    bs_setState(self, next_State);
}

void bsow_restoreBouncePhysics(PlayerState *self) {
    _babounce_restorePhysics(self);
}

s32 bsow_getScript(s32 idx) {
    return D_80800150_bsow[idx];
}
