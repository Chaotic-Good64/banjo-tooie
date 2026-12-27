#include "bs/mum/still.h"

BanjoStateId bsmumstill_getNextState(PlayerState *self, BanjoStateId next_state) {
    switch (bastick_getZone(self)) {
        case BS_STICK_ZONE_ID_0:
            break;
        case BS_STICK_ZONE_ID_1:
            next_state = BS_STATE_E6;
            break;
        case BS_STICK_ZONE_ID_2:
            next_state = BS_STATE_E7;
            break;
    }
    if (bakey_pressed(self, BUTTON_A) != 0) {
        next_state = BS_STATE_E8;
    }
    if (bainput_should_enter_first_person(self) != 0) {
        next_state = _badrone_entrypoint_24(self);
    }
    if (bs_slideTimerActive(self)) {
        next_state = _badrone_entrypoint_25(self);
    }
    if (bakey_pressed(self, BUTTON_B) != 0) {
        next_state = BS_STATE_F7;
    }
    if (player_shouldFall(self) != 0) {
        next_state = BS_STATE_E9;
    }
    if (player_inWater(self) != 0) {
        next_state = BS_STATE_F0;
    }

    return next_state;
}

u8 bsmumstill_getNextAnim(PlayerState *self) {
    if (self->unk160.word >= 2U) {
        self->unk160.word = 0;
    }
    return D_80800400_bsmumstill[self->unk160.word++];
}

void bsmumstill_setAnimPhase(PlayerState *self, s32 arg1) {
    if (self->unk15C.word == 0) {
        self->unk160.word = 0;
        player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
        baphysics_set_target_horizontal_velocity(self, 0.0f);
        bablink_startDefaultSequence(self);
    }
    self->unk15C.word = arg1;
    switch (self->unk15C.word) {
        case 1:
            baanim_playForDuration_onceSmooth(self, 0xB5, 6.03f);
            return;
        case 2:
            baanim_playForDuration_onceSmooth(self, 0xB6, 2.05f);
            return;
        case 0:
            bablink_stop(self);
            baeyes_open(self);
            return;
    }
}

void bsmumstill_stateEF_end(PlayerState *self) {
    _bsmum_exit(self);
}

void bsmumstill_stateEF_init(PlayerState *self) {
    _bsmum_enter(self);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
}

void bsmumstill_updateIntro(PlayerState *self) {
    BanjoStateId current_state;

    current_state = BS_STATE_0_INVALID;
    if (baanim_isStopped(self) != 0) {
        current_state = BS_STATE_E5;
    }
    bs_setState(self, bsmumstill_getNextState(self, current_state));
}

s32 bsmumstill_stateEF_getScript(s32 idx) {
    return D_80800404_bsmumstill[idx];
}

void bsmumstill_exit(PlayerState *self) {
    _bsmum_exit(self);
    bsmumstill_setAnimPhase(self, 0);
}

void bsmumstill_enter(PlayerState *self) {
    _bsmum_enter(self);
    self->unk15C.word = 0;
    bsmumstill_setAnimPhase(self, 1);
}

void bsmumstill_update(PlayerState *self) {
    if (self->unk15C.word == 2) {
        if (baanim_isAt(self, 0.1257f) != 0) {
            basfx_playWithVolume(self, 0x3FF, 1.0f, 32000);
        }
        if (baanim_isAt(self, 0.3957f) != 0) {
            basfx_playWithVolume(self, 0x3FF, 1.1f, 28000);
        }
        if (baanim_isAt(self, 0.572f) != 0) {
            basfx_playWithVolume(self, 0x4BA, 1.2f, 25000);
        }
    }
    if (baanim_isStopped(self) != 0) {
        bsmumstill_setAnimPhase(self, bsmumstill_getNextAnim(self));
    }
    bs_setState(self, bsmumstill_getNextState(self, BS_STATE_0_INVALID));
}

s32 bsmumstill_entrypoint_1(s32 idx) {
    return D_80800414_bsmumstill[idx];
}
