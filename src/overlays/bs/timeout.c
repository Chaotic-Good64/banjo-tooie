#include "bs/timeout.h"

extern s32 D_80800330_bstimeout[];
extern s32 D_80800340_bstimeout[];

void bstimeout_startDeath(PlayerState* self) {
    baanim_playForDuration_onceSmooth(self, 0x77, 3.2f);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_2_NORMAL);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    bacamctrl_setOverrideState(self, 0xA);
    yaw_setIdeal(self, player_getYawToTarget(self) + 35.0f);
    _ncbadie_setHeightOffset(bacamctrl_getPlayerCamera(self), 80.0f);
    func_800FC6B0(0x17U);
    func_800A0CF4(self, 1);
    player_disableCollision(self);
}

void bstimeout_updateDeath(PlayerState* self) {
    AnimCtrl* sp24;

    sp24 = baanim_getAnimCtrlPtr(self);
    if (anctrl_isAt(sp24, 0.0625f) != 0) {
        baeyes_close(self);
    }
    if (anctrl_isAt(sp24, 0.18f) != 0) {
        basfx_playWithVolume(self, 0x3EB, 1.0f, 0x4650);
    }
    if (anctrl_isAt(sp24, 0.8421f) != 0) {
        baeyes_openLid(self, 0, 0.3f);
        baeyes_openLid(self, 1, 0.3f);
    }
    if (anctrl_isAt(sp24, 0.84f) != 0) {
        player_restoreLastLocation(self);
    }
}

void bstimeout_resetDeath(PlayerState* self)
{
    baeyes_open(self);
    bacamctrl_clearOverrideState(self);
}

s32 bstimeout_state53_getScript(s32 arg0) {
    return D_80800330_bstimeout[arg0];
}

void bstimeout_startWaitDeath(PlayerState* self) {
    AnimCtrl* sp2C;

    sp2C = baanim_getAnimCtrlPtr(self);
    anctrl_reset(sp2C);
    player_setDroneAnimation(self, sp2C);
    anctrl_setPlaybackType(sp2C, 2);
    anctrl_start(sp2C);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_7_FREEZE);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    bacamctrl_setOverrideState(self, 0xA);
    yaw_setIdeal(self, player_getYawToTarget(self) + 35.0f);
    _ncbadie_setHeightOffset(bacamctrl_getPlayerCamera(self), 80.0f);
    func_800FC6B0(0x17U);
    player_disableCollision(self);
    _batimer_set(self, 0, 2.9f);
}

void bstimeout_updateWaitDeath(PlayerState* self) {
    if (_batimer_decrement(self, 0) != 0) {
        player_restoreLastLocation(self);
    }
}

void bstimeout_resetWaitDeath(PlayerState* self) {
    func_800A0CF4(self, 0);
    bacamctrl_clearOverrideState(self);
    comusic_stopAllTracks();
}

s32 bstimeout_stateD_getScript(s32 arg0) {
    return D_80800340_bstimeout[arg0];
}
