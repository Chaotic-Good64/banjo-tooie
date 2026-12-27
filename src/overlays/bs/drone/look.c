#include "bs/drone/look.h"
#include "core2/1ECA640.h"


void bsdronelook_exit(s32 arg0) {
    if (_bafpctrl_getState(arg0) == 2) {
        _bafpctrl_setEnabled(arg0, 1);
    }
    if (_bafpctrl_isEnabled(arg0) != 0) {
        bacamctrl_stopFirstPerson(arg0);
        _bafpctrl_resetEggAimState(arg0);
    }
}

void _badata_getDroneAnim(s32, s32 *, f32 *);
void baanim_playForDuration_loopSmooth(s32, s32, f32);
void player_setUpdateTypes(s32, s32, s32, s32, s32);
void baphysics_set_target_horizontal_velocity(s32, f32);
void baphysics_set_velocity(s32, f32 *);
void bacamctrl_startFirstPerson(s32);
s32 player_getTransformation(s32);
void _bafpctrl_setFlags(s32, s32, s32);
void _bafpctrl_setStateIfEnabled(s32, s32);

void bsdronelook_enter(s32 arg0) {
    f32 duration;
    s32 anim_id;

    _badata_getDroneAnim(arg0, &anim_id, &duration);
    baanim_playForDuration_loopSmooth(arg0, anim_id, duration);
    player_setUpdateTypes(arg0, 1, 1, 3, 2);
    baphysics_set_target_horizontal_velocity(arg0, 0.0f);
    baphysics_set_velocity(arg0, NULL);
    if (_bafpctrl_getState(arg0) == 3) {
        return;
    }
    bacamctrl_startFirstPerson(arg0);
    switch (player_getTransformation(arg0)) {
    case 0x2:
    case 0x8:
    case 0xA:
    case 0xD:
    case 0xE:
    case 0xF:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
        _bafpctrl_setFlags(arg0, 4, 1);
        /* fallthrough */
    default:
        _bafpctrl_setStateIfEnabled(arg0, 3);
        break;
    }
}

f32 bsdronelook_clampPitch(f32 angle) {
    if (angle > 180.0f) {
        return ml_max_f(292.0f, angle);
    }
    if (angle < -65.0f) {
        return ml_max_f(-65.0f, angle);
    }
    return ml_min_f(70.0f, angle);
}


void bsdronelook_update(s32 arg0) {
    s32 sp1C;

    sp1C = 0;
    if ((_bafpctrl_getState() != 3) && (player_isFirstPersonActive(arg0) == 0)) {
        sp1C = _badata_entrypoint_34(arg0);
    }
    bs_setState(arg0, sp1C);
}


void bsdronelook_updateInterruptResponse(void) {
    bainterrupt_applyDefaultReaction();
}
