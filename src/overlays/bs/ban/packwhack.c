#include "bs/ban/packwhack.h"

extern s32 D_808004D0_bsbanpackwhack;
extern BsScript D_8080050C_bsbanpackwhack[4];

s32 bsbanpackwhack_spawnImpact(f32* arg0, f32 arg1) {
    s32 sp24 = graphics_getWeatherEmitter(0xA);
    particleEmitter_setRotation(sp24, 0, (s16)arg1, 0);
    return func_800BABB8(sp24, arg0, 0, 1.0f, &D_808004D0_bsbanpackwhack);
}

void bsbanpackwhack_emitImpact(PlayerState * self, f32* arg1) {
    s32 tmp_v0 = bsbanpackwhack_spawnImpact(arg1, yaw_get(self));
    particleEmitter_emitN(tmp_v0, 1);
}

void bsbanpackwhack_exit(PlayerState *self) {
    baflag_clear(self, BA_FLAG_28);
    _babackpack_set_state(self, 1);
    func_800A0CD0(self, 1);
    baphysics_reset_terminal_velocity(self);
    player_restoreHitSpheres(self);
}

void bsbanpackwhack_enter(PlayerState *self) {
    baanim_playForDuration_onceSmooth(self, 0xAF, 1.7f);
    player_setUpdateTypes(self, 1, 1, 3, 6);
    self->unk16C = baphysics_get_target_horizontal_velocity(self);
    if (player_isStable(self)) {
        self->unk16C = self->unk16C * 0.7f;
    }
    baphysics_set_target_horizontal_velocity(self, self->unk16C);
    baphysics_set_target_yaw(self, yaw_getIdeal(self));
    baphysics_set_terminal_velocity(self, -100.0f);
    baflag_set(self, BA_FLAG_5_HAS_PECKED);
    player_saveHitSpheres(self);
    self->unk170 = 0.0f;
}

void bsbanpackwhack_update(PlayerState *self) 
{
    BanjoStateId next_state = BS_STATE_0_INVALID;
    AnimCtrl* anctrl = baanim_getAnimCtrlPtr(self);
    f32 tmp_f0;
    f32 sp28[3];


    if (player_isStable(self)) {
        ml_timer_update(&self->unk16C, ml_max_f(self->unk16C * 0.08f, 3.0f));
    } else {
        ml_timer_update(&self->unk16C, ml_max_f(self->unk16C * 0.04f, 3.0f));
    }
    baphysics_set_target_horizontal_velocity(self, self->unk16C);

    if (anctrl_isAt(anctrl, 0.23f)) {
        basfx_play(self, 0x587, 1.0f);
    }

    if (anctrl_isAt(anctrl, 0.25f)) {
        basfx_playSecondWithVolume(self, 0x3FF, 1.0f, 22000);
    }

    if (anctrl_isAt(anctrl, 0.5f)) {
        basfx_playSecondWithVolume(self, 0x3FF, 0.8f, 22000);
    }

    if (_babackpack_get_state(self) == 2) 
    {
        tmp_f0 = anctrl_getAnimTimer(anctrl);
        if ((0.23f < tmp_f0) && (tmp_f0 < 0.695f))
        {
            _babackpack_getCarryPoint(self, sp28, 0);
            bsbanpackwhack_emitImpact(self, sp28);
        }
    }

    if (self->unk170 != 0.0f) 
    {
        self->unk170 = 0.0f;
        player_setHitSphereRadius(self, 2, 50.0f);
        player_setHitSpherePositionCallback(self, 2, _babackpack_getRefPoint);
        player_setHitSphereModelPoint(self, 2, 4);
    }

    if (anctrl_isAt(anctrl, 0.1649f)) {
        baflag_set(self, BA_FLAG_28);
        _babackpack_set_state(self, 2);
        func_800A0CD0(self, 0);
        self->unk170 = 1.0f;
    }

    if (anctrl_isAt(anctrl, 0.8247f)) {
        baflag_clear(self, BA_FLAG_28);
        player_setHitSpherePositionCallback(self, 2, NULL);
        _babackpack_set_state(self, 1);
        func_800A0CD0(self, 1);
    }

    if (anctrl_isAt(anctrl, 0.695f)) {
        baphysics_reset_terminal_velocity(self);
    }

    if (anctrl_isStopped(anctrl)) {
        next_state = BS_STATE_1_IDLE;
    }

    if (player_inWater(self)) {
        next_state = BS_STATE_4C_LANDING_IN_WATER;
    }

    if (bakey_pressed(self, BUTTON_A)) {
        next_state = bs_getTypeOfJump(self);
    }
    bs_setState(self, next_state);
}

BsScript bsbanpackwhack_getScript(BsScriptType type) {
    return D_8080050C_bsbanpackwhack[type];
}
