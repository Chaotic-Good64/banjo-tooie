#include "common.h"

#include "bs/kaz/flamethrower.h"

extern s32 D_808003B0_bskazflamethrower[];

void bskazflamethrower_getMuzzlePosition(PlayerState *self, f32 arg1[3], f32 arg2[3]) {
    f32 unk0[3];
    s32 pad2;
    f32 unk1;

    unk1 = bapitch_get(self);
    ml_getOffsetFromPitchYaw(arg2, -unk1, yaw_get(self), 1);
    player_getCoords(self, arg1);
    ml_vec3f_getVectorOfMagnitude(unk0, arg2, 17);
    ml_vec3f_add(arg1, unk0);
    arg1[1] += 57.0f;
}

void bskazflamethrower_setPhase(PlayerState* self, u32 arg1)
{
    AnimCtrl* temp_a0;

    temp_a0 = baanim_getAnimCtrlPtr(self);
    self->unk15C.word = (s32)arg1;
    switch (arg1) {
    case 1:
        baanim_playForDuration_onceSmooth(self, 0xE1, 1.0f);
        player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_3_BOUNDED, 8, BA_PHYSICS_2_NORMAL);
        yaw_setVelocityBounded(self, 300.0f, 1.6f);
        baphysics_set_target_horizontal_velocity(self, 0.0f);
        _baflamethrower_start(self, _bskazflamethrower_getMuzzlePosition);
        return;
    case 2:
        anctrl_setSubrange(temp_a0, 0.375f, 0.5625f);
        anctrl_setPlaybackType(temp_a0, 4);
        _batimer_set(self, 2, 0.14f);
        _baflamethrower_increase(self);
        return;
    case 3:
        _baflamethrower_decrease(self);
        _batimer_set(self, 1, 0.05f);
        return;
    case 4:
        anctrl_setPlaybackType(temp_a0, 1);
        baanim_setEnd(self, 1.0f);
        return;
    case 0:
        _baflamethrower_stop(self);
    default:
        return;
    }
}

void bskazflamethrower_stop(PlayerState *self) {
    bskazflamethrower_setPhase(self, 0);
}

void bskazflamethrower_enter(PlayerState *self) {
    self->unk15C.word = 0;
    bskazflamethrower_setPhase(self, 1);
}

void bskazflamethrower_updateAttack(PlayerState *self) {
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    switch (self->unk15C.word) {
        case 1:
            if (baanim_isAt(self, 0.2) != 0) {
                basfx_playWithVolume(self, 0x459F, 1, 0x6590);
            }
            if (baanim_isAt(self, 0.375) != 0) {
                bskazflamethrower_setPhase(self, 2);
            }
            break;
        case 2:
            _batimer_decrement(self, 2);
            if ((_batimer_isZero(self, 2) != 0) && (bakey_released(self, 9) != 0)) {
                bskazflamethrower_setPhase(self, 3);
            }
            break;
        case 3:
            if (_batimer_decrement(self, 1) != 0) {
                bskazflamethrower_setPhase(self, 4);
            }
            break;
        case 4:
            if (baanim_isStopped(self) != 0) {
                next_state = BS_STATE_BB;
            }
            if (baanim_getTimer(self) > 0.7f) {
                next_state = _bskazstill_entrypoint_4(self, next_state);
            }
            break;
    }
    _baflamethrower_updateState(self);
    bs_setState(self, next_state);
}

s32 bskazflamethrower_getScript(s32 idx) {
    return D_808003B0_bskazflamethrower[idx];
}
