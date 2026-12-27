#include "bs/ledge.h"

extern s16 D_80801340_bsledge[];
extern s32 D_80801348_bsledge[];
extern s32 D_80801358_bsledge[];
extern s32 D_80801368_bsledge[];
extern s32 D_80801378_bsledge[];
extern u8 D_80801388_bsledge[];
extern u8 D_80801390_bsledge[];
extern s32 D_80801398_bsledge[];
extern s32 D_808013A8_bsledge[];

/* .code */
int bsledge_isDropPressed(PlayerState* self)
{
    return !player_isSplitUp(self) && bakey_pressed(self, BUTTON_B);
}

void bsledge_getClimbVelocity(PlayerState *self, f32 arg1[3]) {
    f32 sp34;
    f32 sp30;
    s32 sp2C; // pad
    s32 sp28; // pad
    f32 stick_distance;
    f32 angle;
    f32 sp1C;
    f32 sp18;

    stick_distance = bastick_distance(self);
    if (stick_distance == 0.0f) {
        ml_vec3f_clear(arg1);
        return;
    }
    angle = bastick_getAngleRelativeToBanjo(self);
    sp34 = player_getCollisionYaw(self);
    sp30 = ml_balancedNormalizeAngle_diff_f(angle, sp34);
    sp18 = mlAbsF(sp30);
    if (sp18 > 90.0f) {
        sp18 = 180.0f - sp18;
    }
    if (mlAbsF(sp18) < 10.0f) {
        ml_vec3f_clear(arg1);
        return;
    }
    self->unk15C.word = sp30 < 0.0f ? 1 : -1;
    sp30 = -self->unk15C.word * 90.0f;
    sp1C = ml_mapNormal_f(stick_distance, 40.0f, 200.0f);
    arg1[1] = 0.0f;
    ml_getHorizontalOffsetByYaw(arg1, sp34 + sp30, sp1C);
}

void bsledge_exit(PlayerState* self) {
    if (bs_matchesNextStateType(self, BS_STATETYPE_2_LEDGE) == 0) {
        player_restoreHitSpheres(self);
        if (player_getCollisionMode(self) == 7) {
            player_setCollisionMode(self, 1);
        }
        if (player_isSplitWithoutPack(self) != 0) {
            _bapackctrl_setMode(self, 3);
        }
        bacamctrl_clearOverrideState(self);
        player_setTintMode(self, -1);
        player_setCharacterShadowEnabled(self, 1);
    }
}

void bsledge_enter(PlayerState* self) {
    if (bs_matchesPreviousStateType(self, BS_STATETYPE_2_LEDGE) == 0) {
        player_saveHitSpheres(self);
        player_setHitSphereRadius(self, 0, 32.0f);
        player_setHitSphereHeightOffset(self, 0, 30.0f);
        player_setHitSphereRadius(self, 1, 28.0f);
        player_setHitSphereHeightOffset(self, 1, 30.0f);
        player_setCollisionMode(self, 7);
        yaw_setIdeal(self, player_getCollisionYaw(self));
        yaw_applyIdeal(self);
        self->unk15C.word = 0;
        bsledge_initFootstepSequence(self);
        if (player_isSplitWithoutPack(self) != 0) {
            _bapackctrl_setMode(self, 4);
        }
        bacamctrl_setForcedState(self, 0x15);
        player_setTintMode(self, 3);
        player_setCharacterShadowEnabled(self, 0);
    }
}

void bsledge_initFootstepSequence(PlayerState* self) {
    self->unk168.bytes[0] = 2;
    self->unk168.bytes[1] = 0;
}

void bsledge_playFootstep(PlayerState* self) {
    s32 temp_a1;

    temp_a1 = self->unk168.bytes[0];
    self->unk168.bytes[0]--;
    if (temp_a1 == 0) {
        self->unk168.bytes[0] = rand_iBounded(1, 3);
        temp_a1 =  D_80801340_bsledge[ (self->unk168.bytes[1])];
        self->unk168.bytes[1]++;
        if (self->unk168.bytes[1] >= 3U) {
            self->unk168.bytes[1] = 0U;
        }
        basfx_playWithVolume(self, temp_a1, rand_fBounded(0.8f, 1.0f), 10000);
    }
}

int bsledge_isClimbPressed(PlayerState* arg0)
{
    return bakey_pressed(arg0, BUTTON_A) && player_hasClimbClearance(arg0);
}

int bsledge_isGripping(PlayerState* arg0)
{
    return player_getCollisionMode(arg0) == 7 && func_80097524(arg0) != 4;
}

s32 bsledge_hasForwardSpeed(PlayerState* self) {
    return baphysics_get_horizontal_velocity(self) > 0.0f;
}

void bsledge_setVelocity(PlayerState *self, f32 arg1[3]) {
    baphysics_set_velocity(self, arg1);
}

void bsledge_updateVelocity(PlayerState* self) {
    f32 sp1C[3];

    bsledge_getClimbVelocity(self, sp1C);
    baphysics_set_velocity(self, sp1C);
}

void bsledge_updateYaw(PlayerState* self) {
    yaw_setIdeal(self, player_getCollisionYaw(self));
}

void bsledge_gripGrabAttack_end(PlayerState* self) {
    bsledge_exit(self);
    func_800A0CF4(self, 0);
    player_setHitSphereRadius(self, 2, 0.0f);
}

void bsledge_startGrab(PlayerState* self) {
    enum asset_e var_a1;

    bsledge_enter(self);
    var_a1 = self->unk15C.word < 0 ? ASSET_1E_ANIM_BSLEDGE_UNKNOWN : ASSET_D_ANIM_BSLEDGE_UNKNOWN;
    baanim_playForDuration_onceSmooth(self, var_a1, 1.3f);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_D_END);
    bsledge_setVelocity(self, 0);
    func_800A0CF4(self, 1);
    player_setHitSphereRadius(self, 2, 30.0f);
    player_setHitSphereHeightOffset(self, 2, 10.0f);
}

void bsledge_updateGrab(PlayerState* self) {
    BanjoStateId sp2C;
    f32 sp20[3];

    sp2C = BS_STATE_0_INVALID;
    bsledge_updateYaw(self);
    if (baanim_isStopped(self) != 0) {
        sp2C = BS_STATE_A6_GRIP_GRAB_IDLE;
    }
    if (baanim_isAt(self, 0.1233f) != 0) {
        basfx_playSecondWithVolume(self, 0x442C, 1.15f, 22000);
    }
    if (baanim_isAt(self, 0.3f) != 0) {
        basfx_playSecondWithVolume(self, 0x442C, 1.1f, 22000);
    }
    if (baanim_getTimer(self) > 0.6329f) {
        bsledge_getClimbVelocity(self, sp20);
        if (ml_vec3f_is_not_zero(sp20) != 0) {
            sp2C = BS_STATE_A7_GRIP_GRAB_MOVE;
        }
        if (bsledge_isClimbPressed(self) != 0) {
            sp2C = BS_STATE_AA_GRIP_GRAB_CLIMB;
        }
        if (bsledge_isDropPressed(self) != 0) {
            sp2C = BS_STATE_A9_GRIP_GRAB_ATTACK;
        }
        if (bakey_pressed(self, BUTTON_Z) != 0) {
            sp2C = BS_STATE_2F_FALL;
        }
    }
    if (bsledge_isGripping(self) == 0) {
        sp2C = BS_STATE_2F_FALL;
    }
    bs_setState(self, sp2C);
}

s32 bsledge_gripGrabAttack_getScript(s32 idx) {
    return D_80801348_bsledge[idx];
}

void bsledge_exitHang(PlayerState *self) {
    bsledge_exit(self);
    player_setCollisionMode(self, 1);
    _batranslate_setMode(self, 1);
}

void bsledge_startHang(PlayerState *self) {
    bsledge_enter(self);
    baanim_playForDuration_onceSmooth(self, ASSET_12_ANIM_BSLEDGE_UNKNOWN, 1.7f);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_7_FREEZE);
    player_setCollisionMode(self, 8);
    _batranslate_setMode(self, 2);
    bsledge_setVelocity(self, 0);
    bacamera_setFocusMode(bacamctrl_getPlayerCamera(self), 6);
}

void bsledge_updateHang(PlayerState *self) {
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    if (baanim_isAt(self, 0.2f) != 0) {
        basfx_playRandomPitchAndVolume(self, 0x583, 0.95f, 1.05f, 20000, 20000);
    }
    if (baanim_isAt(self, 0.7f) != 0) {
        basfx_playRandomPitchAndVolume(self, 0x584, 0.95f, 1.05f, 12000, 12000);
    }
    bsledge_updateYaw(self);
    if (baanim_isStopped(self) != 0) {
        next_state = BS_STATE_1_IDLE;
    }
    bs_setState(self, next_state);
}

s32 bsledge_gripGrabClimb_getScript(s32 idx) {
    return D_80801358_bsledge[idx];
}

void bsledge_endMove(PlayerState *self) {
    bsledge_exit(self);
}

void bsledge_startMove(PlayerState *self) {
    bsledge_enter(self);
    baanim_playForDuration_onceSmooth(self, ASSET_13_ANIM_BSLEDGE_UNKNOWN, 0.8f);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_D_END);
    bsledge_setVelocity(self, 0);
    if (bs_getPreviousState(self) == 0x2F) {
        basfx_playRandomPitchAndVolume(self, 0x58E, 0.95f, 1.05f, 26000, 26000);
        return;
    }
    basfx_playRandomPitchAndVolume(self, 0x584, 0.95f, 1.05f, 12000, 12000);
}

void bsledge_updateMove(PlayerState *self) {
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    bsledge_updateVelocity(self);
    bsledge_updateYaw(self);
    if (baanim_getTimer(self) > 0.3f) {
        if (bsledge_isClimbPressed(self) != 0) {
            next_state = BS_STATE_AA_GRIP_GRAB_CLIMB;
        }
        if (bsledge_hasForwardSpeed(self) != 0) {
            next_state = BS_STATE_A7_GRIP_GRAB_MOVE;
        }
        if (bsledge_isDropPressed(self) != 0) {
            next_state = BS_STATE_A9_GRIP_GRAB_ATTACK;
        }
        if (bakey_pressed(self, BUTTON_Z) != 0) {
            next_state = BS_STATE_2F_FALL;
        }
    }
    if (baanim_isStopped(self) != 0) {
        next_state = BS_STATE_A6_GRIP_GRAB_IDLE;
    }
    bs_setState(self, next_state);
}

s32 bsledge_gripGrabStart_getScript(s32 idx) {
    return D_80801368_bsledge[idx];
}

AssetId bsledge_getAnimation(PlayerState* self) {
    return self->unk15C.word < 0 ? ASSET_51_ANIM_BSLEDGE_UNKNOWN: ASSET_6_ANIM_BSLEDGE_UNKNOWN;
}

void bsledge_exitIdle(PlayerState* self) {
    bsledge_exit(self);
}

void bsledge_startIdle(PlayerState* self) {
    bsledge_enter(self);
    baanim_playForDuration_loopSmooth(self, bsledge_getAnimation(self), 1.0f);
    player_setUpdateTypes(self, BAANIM_UPDATE_2_SCALE_HORZ, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_D_END);
    baanim_setDurationRange(self, 0.2f, 2.0f);
    baanim_setSpeedDurationRange(self, 40.0f, 200.0f, 1.5f, 0.65f);
}

void bsledge_updateIdle(PlayerState* self) {
    BanjoStateId next_state;
    enum asset_e sp20;

    next_state = BS_STATE_0_INVALID;
    bsledge_updateVelocity(self);
    bsledge_updateYaw(self);
    sp20 = bsledge_getAnimation(self);
    if (anctrl_getIndex(baanim_getAnimCtrlPtr(self)) != sp20) {
        baanim_playForDuration_loopSmooth(self, sp20, 1.0f);
    }
    if (baanim_isAt(self, 0.15f) != 0) {
        basfx_playSecondWithVolume(self, 0x46E, 0.77f, 10000);
    }
    if (baanim_isAt(self, 0.22f) != 0) {
        bsledge_playFootstep(self);
    }
    if (baanim_isAt(self, 0.65f) != 0) {
        basfx_playSecondWithVolume(self, 0x46E, 0.87f, 10000);
    }
    if (baanim_isAt(self, 0.72f) != 0) {
        bsledge_playFootstep(self);
    }
    if (bsledge_hasForwardSpeed(self) == 0) {
        next_state = BS_STATE_A6_GRIP_GRAB_IDLE;
    }
    if (bsledge_isClimbPressed(self) != 0) {
        next_state = BS_STATE_AA_GRIP_GRAB_CLIMB;
    }
    if (bsledge_isDropPressed(self) != 0) {
        next_state = BS_STATE_A9_GRIP_GRAB_ATTACK;
    }
    if (bakey_pressed(self, BUTTON_Z) != 0) {
        next_state = BS_STATE_2F_FALL;
    }
    if (bsledge_isGripping(self) == 0) {
        next_state = BS_STATE_2F_FALL;
    }
    bs_setState(self, next_state);
}

s32 bsledge_gripGrabMove_getScript(s32 idx) {
    return D_80801378_bsledge[idx];
}

s32 bsledge_getSubstateSequenceValue(PlayerState *self, u8 *arg1, u32 arg2) {
    if (self->unk164.word >= arg2) {
        self->unk164.word = 0;
    }

    return arg1[self->unk164.word++];
}

s32 bsledge_getNextSubstate(PlayerState* self) {
    if (player_getTransformation(self) == TRANSFORM_A_BANJO) {
        return bsledge_getSubstateSequenceValue(self, D_80801390_bsledge, 5);
    }

    return bsledge_getSubstateSequenceValue(self, D_80801388_bsledge, 8);
}

void bsledge_setSubstate(PlayerState* self, s32 arg1)
{
    switch (self->unk160.word)
    {
    case 1:
        if (player_isSplitWithoutPack(self) == 0)
        {
            _bapackctrl_setMode(self, 1);
        }
        break;
    case 2:
        break;
    case 3:
        func_800A0D14(self, 0, 0.2f);
        break;
    case 4:
        func_800A0D14(self, 0, 0.2f);
        break;
    }
    self->unk160.word = arg1;
    switch (arg1)
    {
    case 1:
        func_800A0CF4(self, 0);
        baanim_playForDuration_onceSmooth(self, 0x52, 1.8f);
        if (!player_isSplitWithoutPack(self))
        {
            _bapackctrl_setMode(self, 5);
        }
        break;
    case 2:
        baanim_playForDuration_onceSmooth(self, 0x55, 4.5f);
        return;
    case 3:
        func_800A0CF4(self, 1);
        baanim_playForDuration_onceSmooth(self, 0x56, 5.0f);
        return;
    case 4:
        func_800A0CF4(self, 1);
        baanim_playForDuration_onceSmooth(self, 0x52, 2.0f);
        break;
    case 0:
    default:
        return;
    }
}

void bsledge_endSubstate(PlayerState* self) {
    bsledge_setSubstate(self, 0);
    bsledge_exit(self);
}

void bsledge_initState(PlayerState* self) {
    bsledge_enter(self);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_D_END);
    bsledge_setVelocity(self, 0);
    self->unk164.word = 0;
    self->unk160.word = 0;
    bsledge_setSubstate(self, 1);
}

void bsledge_updateSubstate(PlayerState* self) {
    AnimCtrl *anim_ctrl;
    BanjoStateId next_state;

    anim_ctrl = baanim_getAnimCtrlPtr(self);
    next_state = BS_STATE_0_INVALID;
    bsledge_updateVelocity(self);
    bsledge_updateYaw(self);
    switch (self->unk160.word) {
        case 1:
            if (anctrl_isStopped(anim_ctrl) != 0) {
                bsledge_setSubstate(self, bsledge_getNextSubstate(self));
            }
            break;
        case 2:
            if (anctrl_isStopped(anim_ctrl) != 0) {
                bsledge_setSubstate(self, bsledge_getNextSubstate(self));
            }
            break;
        case 3:
            if (anctrl_isAt(anim_ctrl, 0.007f) != 0) {
                func_8009D874(self);
            }
            if ((anctrl_isAt(anim_ctrl, 0.1983f) != 0) || (anctrl_isAt(anim_ctrl, 0.2302f) != 0)) {
                basfx_playSecondWithVolume(self, 0x418, 1.8f, 16000);
                _bamotor_play(self, 0.5f, 0.25f, 0.4f);
            }
            if (anctrl_isAt(anim_ctrl, 0.2502f) != 0) {
                basfx_playSecondWithVolume(self, 0x445, 1.0f, 28000);
            }
            if (anctrl_isAt(anim_ctrl, 0.376f) != 0) {
                basfx_playSecond(self, 0x43EF, 1.6f);
            }
            if (anctrl_isAt(anim_ctrl, 0.4095f) != 0) {
                basfx_playSecond(self, 0x43EF, 1.45f);
            }
            if (anctrl_isAt(anim_ctrl, 0.4495f) != 0) {
                basfx_playSecond(self, 0x43EF, 1.4f);
            }
            if (anctrl_isAt(anim_ctrl, 0.5395f) != 0) {
                basfx_playSecondWithVolume(self, 0x449, 1.0f, 14000);
            }
            if (anctrl_isStopped(anim_ctrl) != 0) {
                bsledge_setSubstate(self, bsledge_getNextSubstate(self));
            }
            break;
        case 4:
            if (anctrl_isStopped(anim_ctrl) != 0) {
                bsledge_setSubstate(self, bsledge_getNextSubstate(self));
            }
            break;
    }
    if (bsledge_hasForwardSpeed(self) != 0) {
        next_state = BS_STATE_A7_GRIP_GRAB_MOVE;
    }
    if (bsledge_isClimbPressed(self) != 0) {
        next_state = BS_STATE_AA_GRIP_GRAB_CLIMB;
    }
    if (bsledge_isDropPressed(self) != 0) {
        next_state = BS_STATE_A9_GRIP_GRAB_ATTACK;
    }
    if (bakey_pressed(self, BUTTON_Z) != 0) {
        next_state = BS_STATE_2F_FALL;
    }
    if (bsledge_isGripping(self) == 0) {
        next_state = BS_STATE_2F_FALL;
    }
    bs_setState(self, next_state);
}

s32 bsledge_gripGrabIdle_getScript(s32 idx) {
    return D_80801398_bsledge[idx];
}

void bsledge_endRest(PlayerState* self) {
    _bsrest_resetOrientation(self);
    bsledge_exit(self);
}

void bsledge_startRest(PlayerState* self) {
    bsledge_enter(self);
    bsledge_setVelocity(self, 0);
    _bsrest_start(self, 0);
}

void bsledge_updateRest(PlayerState* self) {
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    if (_bsrest_isReleased(self, NULL) != 0) {
        next_state = BS_STATE_A6_GRIP_GRAB_IDLE;
    }
    bs_setState(self, next_state);
}

s32 bsledge_entrypoint_8(s32 idx) {
    return D_808013A8_bsledge[idx];
}
