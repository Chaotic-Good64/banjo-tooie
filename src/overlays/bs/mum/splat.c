#include "bs/mum/splat.h"

void bsmumsplat_startSplat(PlayerState *self) {
    _bsmum_enter(self);
    baanim_playForDuration_onceStartingAt(self, ASSET_CB_ANIM_BSMUMSPLAT_UNKNOWN, 3.08f, 0.085f);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_3_LOCKED_ROTATION);
    _bssplat_applyImpact(self);
    basfx_playWithVolume(self, 0x50F, 1.0f, 0x7FFF);
    baphysics_set_velocity(self, NULL);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    self->unk15C.word = 0;
    player_disableCollision(self);
}

void bsmumsplat_updateSplat(PlayerState *self) {
    BanjoStateId next_state;
    AnimCtrl *anim_ctrl;

    next_state = BS_STATE_0_INVALID;
    anim_ctrl = baanim_getAnimCtrlPtr(self);
    if (baphysics_get_target_horizontal_velocity(self) > 140.0f) {
        _badust_emitDirectionalDust(self);
    }
    if (player_shouldFall(self) != 0) {
        next_state = BS_STATE_E9;
    }
    if (anctrl_isAt(anim_ctrl, 0.48f) != 0) {
        basfx_playWorldSound(self, 0x4B1, 0.9f, 28000);
    }
    if (anctrl_isAt(anim_ctrl, 0.7414f) != 0) {
        next_state = BS_STATE_EF;
    }
    if ((player_isStable(self) == 0) && (player_inWater(self) != 0)) {
        next_state = BS_STATE_F0;
    }
    if (player_getCurrentHealth(self) == 0) {
        next_state = BS_STATE_EB;
    }
    bs_setState(self, next_state);
}

void bsmumsplat_exit(PlayerState *self) {
    player_enableCollision(self);
    player_startDamageTimer(self);
    _bsmum_exit(self);
}

s32 bsmumsplat_getScript(s32 idx) {
    return D_808001E0_bsmumsplat[idx];
}
