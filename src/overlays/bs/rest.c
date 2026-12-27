#include "bs/rest.h"

extern BanjoStateId bsrest_getNextState(PlayerState *self);
extern void bsrest_initMovement(PlayerState *self, s32);

static void bsrest_stopMovement(PlayerState *self) {
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    if (player_isStable(self) != 0) {
        baphysics_set_velocity(self, NULL);
    }
}

static void bsrest_stopFirstPerson(PlayerState *self) {
    if (baflag_isFalse(self, BA_FLAG_18) == 0) {
        baflag_clear(self, BA_FLAG_18);
        bacamera_stopFirstPerson(bacamctrl_getPlayerCamera(self));
    }
}

static void bsrest_startFirstPerson(PlayerState *self) {
    f32 sp1C[3];
    PlayerState *sp18;

    sp18 = bacamctrl_getPlayerCamera(self);
    if (bs_getControlState(self) == 4) {
        baflag_set(self, BA_FLAG_18);
        bacamera_startFirstPerson(sp18);
        player_getBodyPointPosition(self, 5, sp1C);
        _ncba1p_entrypoint_6(sp18, sp1C);
    }
}

static void bsrest_updateFirstPerson(PlayerState *self) {
    PlayerState *sp54;
    f32 sp48[3];
    f32 sp3C[3];
    f32 sp30[3];
    f32 sp24[3];

    sp54 = bacamctrl_getPlayerCamera(self);
    if ((bs_getControlState(self) == 4) && (baflag_isFalse(self, BA_FLAG_18) == 0)) {
        player_getBodyPointPosition(self, 5, sp24);
        _ncba1p_entrypoint_6(sp54, sp24);
        player_getBodyPointPosition(self, 5, sp3C);
        bs_getControlPosition(self, sp30);
        camera_getLookRotation(sp48, sp30, sp3C);
        _ncba1p_setTargetRotation(sp54, sp48);
    }
}

void bsrest_updateYaw(PlayerState *self) {
    f32 sp3C;
    f32 sp30[3];
    f32 sp24[3];

    if (bs_getControlState(self) != 0) {
        player_getCoords(self, sp30);
        if (bs_getControlPosition(self, sp24) == 0) {
            camera_setYawSpeed(bacamctrl_getPlayerCamera(self), 0);
            return;
        }

        if (ml_getYawBetweenIfDistinct(sp30, sp24, &sp3C) != 0) {
            yaw_setIdeal(self, sp3C);
        }
    }
}

static void bsrest_playAnimation(PlayerState *self, enum asset_e animId, f32 duration) {
    AnimCtrl *animCtrl;

    animCtrl = baanim_getAnimCtrlPtr(self);
    if (animId == ASSET_50_ANIM_BSREST_UNKNOWN) {
        func_800A0CF4(self, 1);
        switch (anctrl_getIndex(baanim_getAnimCtrlPtr(self))) {
            case ASSET_50_ANIM_BSREST_UNKNOWN:
                baanim_playForDuration_loopSmooth(self, animId, duration);
                break;
            case ASSET_5B_ANIM_BSREST_UNKNOWN:
                anctrl_reset(animCtrl);
                anctrl_setIndex(animCtrl, ASSET_5B_ANIM_BSREST_UNKNOWN);
                anctrl_setDuration(animCtrl, 0.4f);
                anctrl_setPlaybackType(animCtrl, 1);
                break;
            default:
                baanim_playForDuration_onceSmooth(self, ASSET_5B_ANIM_BSREST_UNKNOWN, 0.5f);
                anctrl_setPlaybackType(animCtrl, 1);
                break;
        }
    } else {
        baanim_playForDuration_loopSmooth(self, animId, duration);
    }

    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_2_NORMAL);
    bsrest_stopMovement(self);
    bsrest_updateYaw(self);
}

static s32 bsrest_updateAnimation(PlayerState *self) {
    AnimCtrl *animCtrl;
    s32 sp20;
    enum asset_e animIndex;

    animCtrl = baanim_getAnimCtrlPtr(self);
    bsrest_updateYaw(self);
    sp20 = 0;
    animIndex = anctrl_getIndex(animCtrl);
    switch (animIndex) {
        case ASSET_5B_ANIM_BSREST_UNKNOWN:
            if (baanim_isStopped(self) != 0) {
                if (anctrl_isPlayingForward(animCtrl) != 0) {
                    baanim_playForDuration_loopSmooth(self, ASSET_50_ANIM_BSREST_UNKNOWN, 11.4f);
                } else if (bs_getControlState(self) == 0) {
                    sp20 = 1;
                }
            }
            break;
        case ASSET_50_ANIM_BSREST_UNKNOWN:
            if (bs_getControlState(self) == 0) {
                sp20 = 1;
            }
            break;
        default:
            if (bs_getControlState(self) == 0) {
                sp20 = 1;
            }
            break;
    }

    return sp20;
}

static void bsrest_stopAnimation(PlayerState *self) {
    if (func_800A0C20(self) != 0) {
        func_800A0D14(self, 0, 0.5f);
    }
}

void bsrest_playDefaultAnimation(PlayerState *self) {
    enum asset_e assetId;
    f32 duration;

    _badata_getRestAnim(self, &assetId, &duration);
    bsrest_playAnimation(self, assetId, duration);
}

void bsrest_updateState(PlayerState *self) {
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    if (player_inWater(self) != 0) {
        next_state = BS_STATE_77;
    }

    if (bsrest_updateAnimation(self) != 0) {
        next_state = bsrest_getNextState(self);
    }

    bs_setState(self, next_state);
}

void bsrest_state73_end(PlayerState *self) {
    bsrest_stopAnimation(self);
}

s32 bsrest_state73_getScript(s32 idx) {
    return D_80800910_bsrest[idx];
}

void bsrest_playAlternateAnimation(PlayerState *self) {
    enum asset_e assetId;
    f32 duration;

    _badata_getAlternateRestAnim(self, &assetId, &duration);
    bsrest_playAnimation(self, assetId, duration);
}

void bsrest_updateAlternateState(PlayerState *self) {
    BanjoStateId sp1C;

    sp1C = BS_STATE_0_INVALID;
    if (player_inWater(self) != 0) {
        sp1C = BS_STATE_77;
    }

    if (bsrest_updateAnimation(self) != 0) {
        sp1C = bsrest_getNextState(self);
    }

    bs_setState(self, sp1C);
}

void bsrest_stopAlternateAnimation(PlayerState *self) {
    bsrest_stopAnimation(self);
}

s32 bsrest_state75_getScript(s32 idx) {
    return D_80800920_bsrest[idx];
}

void bsrest_startFirstPersonAnimation(PlayerState *self) {
    enum asset_e assetId;
    f32 duration;

    _badata_getFirstPersonRestAnim(self, &assetId, &duration);
    bsrest_playAnimation(self, assetId, duration);
    bsrest_startFirstPerson(self);
}

void bsrest_updateFirstPersonState(PlayerState *self) {
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    bsrest_updateFirstPerson(self);
    if (player_inWater(self) != 0) {
        next_state = BS_STATE_77;
    }

    if (bsrest_updateAnimation(self) != 0) {
        next_state = bsrest_getNextState(self);
    }

    bs_setState(self, next_state);
}

void bsrest_stopFirstPersonAnimation(PlayerState *self) {
    bsrest_stopAnimation(self);
    bsrest_stopFirstPerson(self);
}

s32 bsrest_state74_getScript(s32 idx) {
    return D_80800930_bsrest[idx];
}

BanjoStateId bsrest_getNextState(PlayerState *self) {
    if (_bafpctrl_getState(self) == 3) {
        return _badrone_entrypoint_24(self);
    }

    return _badata_entrypoint_34(self);
}

void bsrest_resetOrientation(PlayerState *self) {
    bapitch_setIdeal(self, 0.0f);
    baroll_setIdeal(self, 0.0f);
    bsrest_stopFirstPerson(self);
}

void bsrest_start(PlayerState *self, s32 arg1) {
    f32 duration;
    enum asset_e assetId;

    switch (bs_getControlState(self)) {
        case 1:
            _badata_getRestAnim(self, &assetId, &duration);
            break;
        case 3:
            _badata_getAlternateRestAnim(self, &assetId, &duration);
            break;
        default:
        case 2:
            _badata_getFirstPersonRestAnim(self, &assetId, &duration);
            break;
    }
    if (assetId != 0) {
        baanim_playForDuration_loopSmooth(self, assetId, duration);
    }
    bsrest_initMovement(self, arg1);
}

void bsrest_startDefault(PlayerState *self) {
    bsrest_start(self, 1);
}

void bsrest_initMovement(PlayerState *self, s32 arg1) {
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_2_NORMAL);
    bsrest_stopMovement(self);
    bsrest_startFirstPerson(self);
    if (arg1 != 0) {
        bsrest_updateYaw(self);
    }
}

void bsrest_initMovementDefault(PlayerState *self) {
    bsrest_initMovement(self, 1);
}

s32 bsrest_isReleased(PlayerState *self, s32 arg1) {
    if (arg1 != 0) {
        bsrest_updateYaw(self);
        if (_badata_entrypoint_15(self) != 0) {
            player_tiltToFullFloorSlope(self, 0);
        }
    } else {
        camera_setYawSpeed(bacamctrl_getPlayerCamera(self), 0);
    }

    bsrest_updateFirstPerson(self);
    if (bs_getControlState(self) == 0) {
        return 1;
    }

    return 0;
}

s32 bsrest_isReleasedDefault(PlayerState *self) {
    return bsrest_isReleased(self, 1);
}
