#include "bs/mum/attack.h"

void bsmumattack_freeEffects(PlayerState *self) {
    if (self->unk160.bytes[0] != 0) {
        sfxsource_freeSfxsourceByIndex(self->unk160.bytes[0]);
        self->unk160.bytes[0] = 0;
    }

    if (self->unk164.word != 0) {
        light_free(self->unk164.word);
        self->unk164.word = 0;
    }
}

void bsmumattack_resetEffects(PlayerState *self) {
    self->unk160.bytes[0] = 0;
    self->unk164.word = 0;
}

void bsmumattack_createEffects(PlayerState *self) {
    self->unk160.bytes[0] = basfx_playSoundListAtPlayer(self, 0, D_808006F0_bsmumattack);
    self->unk164.word = light_createNew();
    self->unk16C = 1.0f;
}

void bsmumattack_setSoundPitch(PlayerState *self, f32 arg1) {
    if (self->unk160.bytes[0] != 0) {
        sfxsource_setPitch(self->unk160.bytes[0], arg1);
    }
}

void bsmumattack_updateLight(PlayerState *self) {
    f32 sp3C[3];
    s32 sp30[3];
    f32 sp28[3];
    s32 temp_f10;

    if (self->unk164.word == 0) {
        return;
    }
    
    func_80092C48(self, sp3C);
    light_setPosition(self->unk164.word, sp3C);
    if (main_getFrameCountBits(1) != 0) {
        temp_f10 = (s32) (self->unk16C * 255);
        sp30[0] = temp_f10;
        sp30[1] = temp_f10;
        sp30[2] = temp_f10;
    } else {
        temp_f10 = (s32)(self->unk16C * 100);
        sp30[0] = temp_f10;
        sp30[2] = 0;
        sp30[1] = temp_f10 * 0; // temp_f10 * 0 is required to match
    }
    sp28[1] = 120;
    sp28[2] = 500;
    light_setRange(self->unk164.word, &sp28[1]);
    light_setColors(self->unk164.word, sp30);
}

void bsmumattack_setPhase(PlayerState *self, s32 arg1) {
    AnimCtrl *anim_ctrl;

    anim_ctrl = baanim_getAnimCtrlPtr(self);
    self->unk15C.word = arg1;
    switch (self->unk15C.word) {
        case 0:
            anctrl_setTimeSource(anim_ctrl, 0);
            return;
        case 1:
            _bawandglow_start(self, arg1);
            return;
        case 2:
            if (anctrl_getAnimTimer(anim_ctrl) >= 0.6333f) {
                anctrl_setAnimTimer(anim_ctrl, 0.5666f);
            }
            anctrl_setSubrange(anim_ctrl, 0.5666f, 0.6333f);
            anctrl_setPlaybackType(anim_ctrl, 4);
            anctrl_setTimeSource(anim_ctrl, 1);
            _batimer_set(self, 0, 3.0f);
            return;
        case 3:
            baflag_clear(self, BA_FLAG_2C);
            _bawandglow_updateActor(self);
            anctrl_setTimeSource(anim_ctrl, 0);
            anctrl_setPlaybackType(anim_ctrl, 1);
            baanim_setEnd(self, 1.0f);
            return;
    }
}

void bsmumattack_exit(PlayerState *self) {
    bsmumattack_setPhase(self, 0);
    _bamum_setParticleIntensity(self, 0.0f);
    bsmumattack_freeEffects(self);
    baflag_clear(self, BA_FLAG_2C);
    _bawandglow_stop(self);
    _bsmum_exit(self);
}

void bsmumattack_enter(PlayerState *self) {
    _bsmum_enter(self);
    _bawandglow_reset(self);
    self->unk168.word = 1;
    bsmumattack_resetEffects(self);
    baanim_playForDuration_onceSmooth(self, 0x9F, 1.0f);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_3_BOUNDED, 8, BA_PHYSICS_2_NORMAL);
    yaw_setVelocityBounded(self, 300.0f, 3.5f);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    self->unk15C.word = 0;
    bsmumattack_setPhase(self, 1);
}

void bsmumattack_updatePhase(PlayerState *self) {
    AnimCtrl *anim_ctrl;
    BanjoStateId next_state;
    f32 timer_value;

    anim_ctrl = baanim_getAnimCtrlPtr(self);
    next_state = BS_STATE_0_INVALID;
    switch (self->unk15C.word) {
        case 1:
            if (anctrl_isAt(anim_ctrl, 0.15f) != 0) {
                baflag_set(self, BA_FLAG_2C);
            }
            if (anctrl_isAt(anim_ctrl, 0.1815f) != 0) {
                basfx_play(self, 0x50D, 1.0f);
                basfx_playWorldSoundDefaultVolume(self, 0x3FF, 1.13f);
            }
            if (anctrl_isAt(anim_ctrl, 0.335f) != 0) {
                _bamum_setParticleIntensity(self, 1.0f);
                bsmumattack_createEffects(self);
            }
            if (anctrl_isAt(anim_ctrl, 0.5666f) != 0) {
                if (bakey_held(self, BUTTON_B) != 0) {
                    bsmumattack_setPhase(self, 2);
                } else {
                    bsmumattack_setPhase(self, 3);
                }
            }
            break;
        case 2:
            _batimer_decrement(self, 0);
            timer_value = _batimer_get(self, 0);
            _bamum_setParticleIntensity(self, ml_map_f(timer_value, 0.0f, 0.7f, 0.0f, 1.0f));
            bsmumattack_setSoundPitch(self, ml_map_f(timer_value, 0.0f, 0.7f, 0.5f, 1.0f));
            self->unk16C = ml_map_f(timer_value, 0.0f, 0.7f, 0.0f, 1.0f);
            if (_batimer_isAt_falling(self, 0, 0.4f) != 0) {
                _bawandglow_updateActor(self);
            }
            if (_batimer_isAt_falling(self, 0, 0.2f) != 0) {
                baflag_clear(self, BA_FLAG_2C);
            }
            if (_batimer_isZero(self, 0) != 0) {
                if (rand_f() < 0.5f) {
                    basfx_play(self, 0x512, 1.0f);
                } else {
                    basfx_play(self, 0x513, 1.0f);
                }
            }
            if ((bakey_held(self, BUTTON_B) == 0) || (_batimer_isZero(self, 0) != 0)) {
                bsmumattack_setPhase(self, 3);
            }
            break;
        case 3:
            _bamum_setParticleIntensity(self, 0.0f);
            if (anctrl_isAt(anim_ctrl, 0.9f) != 0) {
                next_state = BS_STATE_EF;
            }
            break;
    }
    if (baflag_isTrue(self, BA_FLAG_2C) != 0) {
        _bawandglow_hitActors(self, 60.0f);
    }
    bsmumattack_updateLight(self);
    bs_setState(self, next_state);
}

s32 bsmumattack_getScript(s32 idx) {
    return D_80800700_bsmumattack[idx];
}
