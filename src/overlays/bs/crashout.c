#include "bs/crashout.h"

extern s32 D_808003D0_bscrashout[];

void bscrashout_updateImpactSounds(PlayerState* self)
{
    if (baanim_isAt(self, 0.3659f) != 0)
    {
        basfx_playWorldSound(self, 0x417, 1.0f, 0x36B0);
    }
    if (baanim_isAt(self, 0.6862f) != 0)
    {
        basfx_playWorldSound(self, 0x417, 0.8f, 0x4650);
        basfx_playWorldSound(self, 0x427, 1.0f, 0x55F0);
    }
    if (baanim_getTimer(self) < 0.8f)
    {
        _badust_emitDirectionalDust(self);
    }
}

void bscrashout_setPhase(PlayerState* self, s32 arg1)
{
    self->unk15C.word = arg1;
    switch (arg1)
    {
        case 1:
            baanim_playForDuration_onceSmooth(self, 0x3E, 1.4f);
            player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_3_BOUNDED, 3, BA_PHYSICS_3_LOCKED_ROTATION);
            baphysics_set_target_yaw(self, yaw_getIdeal(self));
            baphysics_set_target_horizontal_velocity(self, self->unk16C);
            baphysics_set_horizontal_velocity(self, 100.0f, self->unk16C);
            return;
        case 2:
            baeyes_open(self);
            baanim_playForDuration_onceSmooth(self, 0xD2, 2.25f);
            return;
        case 3:
            player_startDeathMusic(self);
            bacamctrl_setForcedState(self, 0xA);
            _ncbadie_setHeightOffset(bacamctrl_getPlayerCamera(self), 30.0f);
            _basudie_startGlobalDeath(self);
            _batimer_set(self, 0, 3.2f);
            return;
    }
}

void bscrashout_exit(PlayerState* self)
{
    player_startDamageTimer(self);
    player_enableCollision(self);
    baeyes_open(self);
}

void bscrashout_enter(PlayerState* self) {
    yaw_setIdeal(self, bainterrupt_getFloatValue(self));
    yaw_applyIdeal(self);
    basfx_playNextHurtSound(self, 1.0f);
    _bamotor_play(self, 1.0f, 0.5f, 0.5f);
    player_disableCollision(self);
    baeyes_close(self);
    self->unk15C.word = 0;
    self->unk16C = 600.0f;
    bscrashout_setPhase(self, 1);
}

void bscrashout_update(PlayerState* self) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    ml_timer_update(&self->unk16C, time_getDelta() * 300.0f);
    baphysics_set_target_horizontal_velocity(self, self->unk16C);

    switch (self->unk15C.word)
    {
        case 1:
            bscrashout_updateImpactSounds(self);
            if ((baanim_isAt(self, 0.2f) != 0) && (player_getCurrentHealth(self) == 0))
            {
                bscrashout_setPhase(self, 3);
            }
            if (baanim_isStopped(self) != 0)
            {
                bscrashout_setPhase(self, 2);
            }
            break;
        case 2:
            if (baanim_isStopped(self) != 0)
            {
                nextState = BS_STATE_1_IDLE;
            }
            break;
        case 3:
            bscrashout_updateImpactSounds(self);
            if (_batimer_decrement(self, 0) != 0)
            {
                _basudie_updateControlMode(self);
            }
            break;
    }
    bs_setState(self, nextState);
}

s32 bscrashout_getScript(s32 arg0)
{
    return D_808003D0_bscrashout[arg0];
}