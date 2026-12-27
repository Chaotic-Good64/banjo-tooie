#include "common.h"

#include "bs/kaz/shoesspringjump.h"

extern s32 D_80800270_bskazshoesspringjump[];

void bskazshoesspringjump_setPhase(PlayerState *self, s32 arg1) {
    switch (arg1) {
        case 0:
            baphysics_reset_gravity(self);
            break;
        case 1:
            baanim_playForDuration_onceSmooth(self, ASSET_24C_ANIM_BSKAZSHOESSPRINGJUMP_UNKNOWN, 1.9);
            player_setUpdateTypes(self, 1, 1, 3, 6);
            baphysics_set_target_horizontal_velocity(self, 0);
            baphysics_set_gravity(self, -2700);
            break;
        case 2:
            _bashoes_spawnJumpEffect(self);
            baphysics_set_type(self, 6);
            baphysics_set_vertical_velocity(self, 3207);
            basfx_playRandomPitchAndVolume(self, 0x4598, 0.95, 1.05, 0x7FFF, 0x7FFF);
            break;
    }
    self->unk15C.word = arg1;
}

void bskazshoesspringjump_exit(PlayerState *self) {
    bskazshoesspringjump_setPhase(self, 0);
    _bashoes_setState(self, 2);
    _bashoes_setExpirySuppressed(self, 0);
    _bskaz_end(self);
}

void bskazshoesspringjump_enter(PlayerState *self) {
    _bskaz_init(self);
    _bashoes_setExpirySuppressed(self, 1);
    self->unk15C.word = 0;
    bskazshoesspringjump_setPhase(self, 1);
}

void bskazshoesspringjump_update(PlayerState *self) {
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    switch (self->unk15C.word) {
        case 1:
            if (baanim_isAt(self, 0.4744) != 0) {
                bskazshoesspringjump_setPhase(self, 2);
            }
            break;
        case 2:
            if (baanim_getTimer(self) < 0.87f) {
                _bashoes_spawnShoeEffect(self);
            }
            _bskazmove_updateSpeed(self);
            if (baanim_isStopped(self) != 0) {
                next_state = BS_STATE_DF;
            }
            break;
    }
    bs_setState(self, next_state);
}

s32 bskazshoesspringjump_getScript(s32 idx) {
    return D_80800270_bskazshoesspringjump[idx];
}
