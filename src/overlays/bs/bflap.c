#include "bs/bflap.h"

void bsbflap_init(PlayerState *self) {
    baanim_playForDuration_once(self, ASSET_18_ANIM_BSBFLAP_ENTER, 0.3f);
    player_setUpdateTypes(self, 1, 1, 1, 2);
    if (bastick_distance(self) != 0.0f) {
        yaw_setIdeal(self, bastick_getAngleRelativeToBanjo(self));
    }
    baphysics_set_target_yaw(self, yaw_getIdeal(self));
    _bswalk_entrypoint_1(self);
    baphysics_set_horizontal_velocity(self, yaw_getIdeal(self), baphysics_get_target_horizontal_velocity(self));
    baphysics_set_vertical_velocity(self, 0.0f);
    baphysics_set_gravity(self, -1100.0f);
    func_800A0CF4(self, 1);
    baflag_set(self, BA_FLAG_12_HAS_FLAPPED);
    _batimer_set(self, 0, 2.5f);
    func_8009D874(self);
    self->unk160.word = 0;
    self->unk15C.word = 0;
    self->unk170 = 0.0f;
}

void bsbflap_updateCount(PlayerState *self) {
    AnimCtrl *anctrl;
    anctrl = baanim_getAnimCtrlPtr(self);
    if (anctrl_isAt(anctrl, 0.9f)) {
        self->unk160.word++;
    }
}

f32 bsbflap_getDuration(PlayerState *self) {
    switch (self->unk160.word) {
        case 0:
            return 0.15f;
        case 1:
            return 0.2f;
        case 2:
            return 0.27f;
        case 3:
            return 0.38f;
        case 4:
            return 0.4f;
        default:
            return 0.7f;
    }
}
void bsbflap_setAnimDuration(PlayerState *self) {
    AnimCtrl *anctrl = baanim_getAnimCtrlPtr(self);
    anctrl_setDuration(anctrl, bsbflap_getDuration(self));
}

void bsbflap_updateTimer(PlayerState *self) {
    self->unk16C = self->unk170;
    self->unk170 += time_getDelta();
}

int bsbflap_isAnimTimeInRange(PlayerState *self, f32 value) {
    return ((self->unk16C <= value) && (value < self->unk170));
}


void bsbflap_playAnimSounds(PlayerState *self) {
    AnimCtrl *anctrl = baanim_getAnimCtrlPtr(self);
    if (bsbflap_isAnimTimeInRange(self, 0.08f)) {
        basfx_playWorldSound(self, 0x4435, 1.24f, 0x4e20);
    }

    if ((0.7f < self->unk170) && anctrl_isAt(anctrl, 0.5698f)) {
        basfx_playWithVolume(self, 0x4431, 1.0f, 22000);
    }
    if ((anctrl_getIndex(anctrl) == 0x17) && anctrl_isAt(anctrl, 0.02f)) {
        basfx_playSecondWithVolume(self, 0x3FF, rand_fBounded(0.92f, 1.02f), 16000);
    }
}

void bsbflap_update(PlayerState *self) {
    BanjoStateId next_state = BS_STATE_0_INVALID;
    AnimCtrl *anctrl = baanim_getAnimCtrlPtr(self);
    _bswalk_entrypoint_1(self);
    switch (self->unk15C.word) {
        case 0:
            player_setFallPosition(self); //bafalldamage_start
            bsbflap_updateTimer(self);
            bsbflap_playAnimSounds(self);
            if(anctrl_isAt(anctrl, 0.9f)){
                anctrl_setSmoothTransition(anctrl, 0);
                anctrl_setIndex(anctrl, ASSET_17_ANIM_BSBFLAP);
                anctrl_setDuration(anctrl, bsbflap_getDuration(self));
                anctrl_setPlaybackType(anctrl, 2); //anctrl_setPlaybackType;
                anctrl_setStart(anctrl, 0);
                anctrl_start(anctrl);
                baphysics_set_vertical_velocity(self, 280.0f);
                baphysics_set_gravity(self, -1100.0f);
                baphysics_set_terminal_velocity(self, -399.9f);
                self->unk15C.word = 1;
            }
            break;

        case 1:
            player_setFallPosition(self);
            bsbflap_updateTimer(self);
            bsbflap_updateCount(self);
            bsbflap_setAnimDuration(self);
            bsbflap_playAnimSounds(self);
            if (0.67f <= self->unk170){
                self->unk15C.word = 2;
            }
            break;

        case 2:
            player_setFallPosition(self);
            bsbflap_updateTimer(self);
            bsbflap_updateCount(self);
            bsbflap_setAnimDuration(self);
            bsbflap_playAnimSounds(self);
            if (self->unk160.word == 4) {
                self->unk15C.word = 3;
            }
            if (bakey_released(self, BUTTON_A)) {
                baphysics_reset_gravity(self);
                baphysics_reset_terminal_velocity(self);
                anctrl_setDuration(anctrl, 1.0f);
                self->unk15C.word = 4;
            }
            break;

        case 3:
            player_setFallPosition(self);
            bsbflap_updateTimer(self);
            bsbflap_updateCount(self);
            bsbflap_setAnimDuration(self);
            bsbflap_playAnimSounds(self);
            if (bakey_released(self, BUTTON_A)) {
                baphysics_reset_gravity(self);
                baphysics_reset_terminal_velocity(self);
                anctrl_setDuration(anctrl, 1.0f);
                player_setFallState(self, 2);
                self->unk15C.word = 4;
            } else {
                baphysics_set_target_horizontal_velocity(self, baphysics_get_target_horizontal_velocity(self) * 0.35f);

            }
            break;

        case 4:
            if (func_8008E260(self)) {
                next_state = BS_STATE_3D_FALL_TUMBLING;
            }
            break;
    }
    _batimer_decrement(self, 0);
    if (_batimer_isZero(self, 0)) {
        next_state = BS_STATE_2F_FALL;
    }

    if (bainput_should_beak_bust(self)) {
        next_state = BS_STATE_F_BBUSTER;
    }
    
    if (player_canGripGrab(self)) {
        next_state = BS_STATE_A8_GRIP_GRAB_START;
    }

    if (player_isStable(self)) {
        player_updateStepEffects(self);
        next_state = BS_STATE_2_SLOW_WALK;
    }

    if (player_inWater(self)) {
        next_state = BS_STATE_4C_LANDING_IN_WATER;
    }

    bs_setState(self, next_state);
}

void bsbflap_end(PlayerState *self) {
    ability_markFirstUse(0x3D);
    baphysics_reset_gravity(self);
    baphysics_reset_terminal_velocity(self);
    func_800A0D14(self, 0, 0.2f);
}

extern void _bsbflap_init(PlayerState *self);
extern void _bsbflap_update(PlayerState *self);
extern void _bsbflap_end(PlayerState *self);

BsScript D_80800750_bsbflap[4] = {_bsbflap_end, _bsbflap_init, _bsbflap_update, bainterrupt_applyDefaultReaction};

BsScript bsbflap_getScript(BsScriptType type) {
    return D_80800750_bsbflap[type];
}
