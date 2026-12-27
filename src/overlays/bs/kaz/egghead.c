#include "common.h"

#include "bs/kaz/egghead.h"

void bskazegghead_init(PlayerState *self) {
    _bskaz_init(self);
    baanim_playForDuration_once(self, 0x28D, 0.75f);
    player_setUpdateTypes(self, 1, 3, 1, 3);
    yaw_setVelocityBounded(self, 350.0f, 14.0f);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    func_800A0CF4(self, 1);
    self->unk160.word = 1;
    self->unk15C.word = 1;
    self->unk164.word = player_getCurrentEggType(self);
    bainput_enable(self, 2, 0);
}


void bskazegghead_update(PlayerState *self) {
    BanjoStateId next_state;
    AnimCtrl* sp28;
    s32 sp24;

    next_state = BS_STATE_0_INVALID;
    sp28 = (AnimCtrl*) baanim_getAnimCtrlPtr(self);
    sp24 = player_hasEggs(self) != 0;
    if ((bainput_should_shoot_egg(self) != 0) && (player_canFireEgg(self) != 0)) {
        self->unk15C.word = ml_min_i(self->unk15C.word + 1, player_getEggCapacity(self, self->unk164.word));
    }
    if (sp24 != 0) {
        if (anctrl_isAt(sp28, 0.1f) != 0) {
            _baeggsetup_playSelectionSound(self);
        }
        if (anctrl_isAt(sp28, 0.4f) != 0) {
            _baeggsetup_playEggTypeSound(self, self->unk164.word);
        }
        if (anctrl_isAt(sp28, 0.43f) != 0) {
            _baeggsetup_fireForwardEgg(self, self->unk164.word, 33.0f, 80.0f);
            ability_markFirstUse(0x43);
        }
        if ((anctrl_isAt(sp28, 0.55f) != 0) && (self->unk160.word < self->unk15C.word)) {
            anctrl_setStart(sp28, 0.32f);
            anctrl_start(sp28);
            self->unk160.word += 1;
        }
    }
    if (player_shouldFall(self) != 0) {
        next_state = BS_STATE_DF;
    }
    if (bakey_held(self, BUTTON_Z) != 0) {
        if (anctrl_isStopped(sp28) != 0) {
            next_state = BS_STATE_DD;
        }
        if (anctrl_getAnimTimer(sp28) > 0.65f) {
            next_state = _bskazcrouch_getNextState(self, next_state);
        }
    } else if (anctrl_isStopped(sp28) != 0) {
        next_state = BS_STATE_BB;
    }
    bs_setState(self, next_state);
}

void bskazegghead_end(PlayerState *self) {
    bainput_enable(self, BA_INPUT_2_ENTER_FIRST_PERSON, 1);
    baphysics_reset_gravity(self);
    func_800A0CF4(self, 0);
    _bskaz_end(self);
}

BsScript D_808002F0_bskazegghead[] = 
{
    _bskazegghead_end,
    _bskazegghead_init,
    _bskazegghead_update,
    bainterrupt_applyDefaultReaction
};

BsScript bskazegghead_getScript(s32 idx) {
    return D_808002F0_bskazegghead[idx];
}
