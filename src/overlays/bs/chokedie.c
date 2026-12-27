#include "bs/chokedie.h"

extern s32 D_808002B0_bschokedie[];

void bschokedie_startDeath(PlayerState* self) {
    baanim_playForDuration_onceSmooth(self, 0xF0, 4.2f);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 2, BA_PHYSICS_3_LOCKED_ROTATION);
    baphysics_set_velocity(self, NULL);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    bacamctrl_setForcedState(self, 0xA);
    _ncbadie_setHeightOffset(bacamctrl_getPlayerCamera(self), 30.0f);
    player_startDeathMusic(self);
    _batimer_set(self, 0, 3.8f);
    player_disableCollision(self);
    bablink_startDeathSequence(self);
    _basudie_startGlobalDeath(self);
}

void bschokedie_updateDeath(PlayerState* self) {
    if (baanim_isAt(self, 0.4f) != 0) {
        bablink_stop(self);
    }
    if (baanim_isAt(self, 0.58f) != 0) {
        baeyes_close(self);
    }
    if (baanim_isAt(self, 0.05f) != 0) {
        basfx_playWithVolume(self, 0x574, 1.0f, 0x7FFF);
    }
    if (baanim_isAt(self, 0.2f) != 0) {
        basfx_playWithVolume(self, 0x575, 1.0f, 0x7FFF);
    }
    if (baanim_isAt(self, 0.4f) != 0) {
        basfx_playWithVolume(self, 0x576, 1.0f, 0x7FFF);
    }
    if (baanim_isAt(self, 0.66f) != 0) {
        basfx_playWithVolume(self, 0x577, 1.0f, 0x7FFF);
    }
    if (baanim_isAt(self, 0.5999f) != 0) {
        basfx_playSecondWithVolume(self, 0x417, 1.2f, 0x3E80);
    }
    if (baanim_isAt(self, 0.7891f) != 0) {
        basfx_playSecondWithVolume(self, 0x417, 0.9f, 0x4E20);
    }
    if (baanim_isAt(self, 0.9291f) != 0) {
        basfx_playSecondWithVolume(self, 0x417, 1.4f, 0x2328);
    }
    if (_batimer_decrement(self, 0) != 0) {
        _basudie_updateControlMode(self);
    }
}

void bschokedie_resetDeath(PlayerState* self) {
    baeyes_open(self);
    bapitch_setIdeal(self, 0.0f);
    baroll_setIdeal(self, 0.0f);
    bacamctrl_clearOverrideState(self);
}

s32 bschokedie_getScript(s32 arg0) {
    return D_808002B0_bschokedie[arg0];
}
