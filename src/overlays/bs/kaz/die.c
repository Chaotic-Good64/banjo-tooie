#include "common.h"

#include "bs/kaz/die.h"

s32 D_80800460_bskazdie[];

void bskazdie_spawnDustRing(PlayerState *self) {
    f32 sp30 = 0.0f;
    while (sp30 < 360) {
        _badust_emitDeathDust(self, sp30, 230);
        sp30 += 45.0f;
    }
}

void bskazdie_enter(PlayerState *self) {
    AnimCtrl *animCtrl;
    f32 targetYaw;
    f32 unk0[3];
    s32 unk1[3];


    animCtrl = baanim_getAnimCtrlPtr(self);
    _bskaz_init(self);
    anctrl_reset(animCtrl);
    anctrl_setSmoothTransition(animCtrl, 0);
    anctrl_setIndex(animCtrl, ASSET_CA_ANIM_BZKAZDIE_UNKNOWN);
    anctrl_setSubrange(animCtrl, 0, 0.246);
    anctrl_setDuration(animCtrl, 3.7);
    anctrl_setPlaybackType(animCtrl, 1);
    anctrl_start(animCtrl);
    _basudie_startGlobalDeath(self);
    basfx_playRandomSound(self, 1.8);
    player_getCoords(self, &unk0);
    func_800A32C4(self, &unk1);
    ml_getYawBetweenIfDistinct(&unk1, &unk0, &targetYaw);
    self->unk16C = 250;
    yaw_setIdeal(self, ml_normalizeAngle_f(targetYaw + 180.0f));
    yaw_applyIdeal(self);
    baphysics_set_target_horizontal_velocity(self, self->unk16C);
    baphysics_set_target_yaw(self, targetYaw);
    baphysics_set_horizontal_velocity(self, targetYaw, baphysics_get_target_horizontal_velocity(self));
    baanim_setUpdateType(self, BAANIM_UPDATE_1_NORMAL);
    yaw_setUpdateType(self, 1);
    yaw_setStickMode(self, 2);
    baphysics_set_type(self, 3);
    baphysics_set_vertical_velocity(self, 510);
    baphysics_set_gravity(self, -1400);
    bapitch_setAngularVelocity(self, 1000, 12);
    bacamctrl_setForcedState(self, 10);
    _ncbadie_setHeightOffset(bacamctrl_getPlayerCamera(self), 30);
    player_startDeathMusic(self);
    _batimer_set(self, 0, 3.5);
    player_disableCollision(self);
    baeyes_close(self);
    self->unk15C.word = 0;
}

void bskazdie_update(PlayerState *self) {
    AnimCtrl *animCtrl;
    f32 temp_f0;
    s32 temp_v0;

    animCtrl = baanim_getAnimCtrlPtr(self);
    _basudie_updateTerminalVelocity(self);
    baphysics_set_target_horizontal_velocity(self, self->unk16C);
    player_tiltToFullFloorSlope(self, 0);
    switch (self->unk15C.word) {
        case 3:
            break;
        case 0:
            if (player_isAboutToLand(self, 0x82) != 0) {
                anctrl_setSubrange(animCtrl, 0, 1);
                anctrl_setPlaybackType(animCtrl, 1);
                baphysics_set_vertical_velocity(self, 400);
                basfx_playDeathSound(self);
                basfx_playStateSoundSequence(self);
                _bamotor_play(self, 1, 1, 0.4);
                bskazdie_spawnDustRing(self);
                self->unk15C.word = 2;
            }
            break;
        case 2:
            self->unk16C = ml_max_f(self->unk16C - 12.0f, 0);
            if (self->unk16C > 140.0f) {
                _badust_emitDirectionalDust(self);
            }
            if (anctrl_isAt(animCtrl, 0.6538) != 0) {
                anctrl_setDuration(animCtrl, 4);
            }
            if (anctrl_isStopped(animCtrl) != 0) {
                self->unk15C.word = 3;
                self->unk16C = 0.0f;
            }
            break;
    }
    if (_batimer_decrement(self, 0) != 0) {
        _basudie_updateControlMode(self);
    }
    bs_setState(self, BS_STATE_0_INVALID);
}

void bskazdie_exit(PlayerState *self) {
    baphysics_reset_gravity(self);
    bapitch_setIdeal(self, 0);
    baroll_setIdeal(self, 0);
    bacamctrl_clearOverrideState(self);
    baeyes_open(self);
    _bskaz_end(self);
}

s32 bskazdie_getScript(s32 idx) {
    return D_80800460_bskazdie[idx];
}
