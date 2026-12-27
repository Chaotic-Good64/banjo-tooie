#include "bs/kaz/fly.h"

void bskazfly_spawnParticles(PlayerState *self) {
    f32 sp24[3];

    player_getCoords(self, sp24);
    sp24[0] += rand_fBounded(-30, 30);
    sp24[1] += 50.0f + rand_fBounded(0, 30);
    sp24[2] += rand_fBounded(-30, 30);
    particleEmitter_spawnFromCommands(sp24, NULL, 1, 1, D_80801C10_bskazfly);
}

void bskazfly_setFlightControls(PlayerState *self) {
    player_setModelOffsetY(self, 60);
    yaw_setUpdateType(self, 3);
    yaw_setVelocityBounded(self, 500, 2);
    baroll_setAngularVelocity(self, 500, 2);
    _bafly_updateTurnSpeed(self);
    player_setBodySize(self, 65, 50);
    player_setCollisionMode(self, 4);
}

void bskazfly_enter(PlayerState *self) {
    if (bs_matchesPreviousStateType(self,BS_STATETYPE_9_FLYING) == 0) {
        _bastatemem_alloc(self, 0x20);
        _bafly_init(self);
        bskazfly_setFlightControls(self);
        _baboost_reset(self);
        _baboost_setEnabled(self, 1);
    }
}

void bskazfly_exit(PlayerState *self) {
    if (bs_matchesNextStateType(self, BS_STATETYPE_9_FLYING) == 0) {
        _bafly_freeSound(self);
        _bastatemem_free(self);
        baphysics_reset_gravity(self);
        baphysics_reset_terminal_velocity(self);
        func_800A0CF4(self, 0);
        player_setModelOffsetY(self, 0);
        player_resetPitchAndRoll(self);
        yaw_setUpdateType(self, YAW_TYPE_1_DEFAULT);
        bacamctrl_clearOverrideState(self);
        player_resetBodySize(self);
        player_setCollisionMode(self, 1);
        _baboost_setEnabled(self, 0);
        baflag_clear(self, BA_FLAG_2F);
        baflag_clear(self, BA_FLAG_30);
    }
}

void bskazfly_state161_init(PlayerState *self) {
    baanim_playForDuration_once(self, ASSET_AB_ANIM_BZKAZFLY_UNKNOWN, 1.4);
    player_setUpdateTypes(self, 1, 1, 3, 6);
    if (bastick_distance(self) != 0.0f) {
        yaw_setIdeal(self, bastick_getAngleRelativeToBanjo(self));
    }

    baphysics_set_target_yaw(self, yaw_getIdeal(self));
    baphysics_set_velocity(self, 0);
    baphysics_set_target_horizontal_velocity(self, 0);
    baphysics_set_gravity(self, -1200);
    func_800A0CF4(self, 1);
    func_8009D874(self);
    self->unk160.word = 0;
    self->unk15C.word = 0;
}

void bskazfly_updateLaunch(PlayerState *self) {
    BanjoStateId next_state;
    AnimCtrl *animCtrl;
    s32 sp20;
    s32 temp_v0;

    next_state = BS_STATE_0_INVALID;
    animCtrl = baanim_getAnimCtrlPtr(self);
    if (self->unk160.word == 0) {
        if (anctrl_isAt(animCtrl, 0.39) != 0) {
            anctrl_setDuration(animCtrl, 2.4);
            baphysics_set_vertical_velocity(self, 1600);
            basfx_play(self, 0x406, 0.7);
            self->unk160.word = 1;
        }
    } else {
        bskazfly_spawnParticles(self);
        if (baphysics_get_vertical_velocity(self) < 0.0f) {
            next_state = BS_STATE_162;
        }
    }
    bs_setState(self, next_state);
}

void bskazfly_exitLaunch(PlayerState *self) {
    ability_markFirstUse(0x44);
    func_800A0CF4(self, 0);
    bacamctrl_clearOverrideState(self);
}

s32 bskazfly_state161_getScript(s32 idx) {
    return D_80801C38_bskazfly[idx];
}

void bskazfly_enterFly(PlayerState *self) {
    f32 sp2C;
    f32 sp28;

    baanim_playForDuration_loopSmooth(self, ASSET_AA_ANIM_BZKAZFLY_UNKNOWN, 0.62);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_3_LOCKED_ROTATION);
    if (baflag_isTrue(self, BA_FLAG_9) != 0) {
        baphysics_set_target_horizontal_velocity(self, 0);
    } else {
        baphysics_set_target_horizontal_velocity(self, 800);
    }
    sp28 = yaw_getIdeal(self);
    baphysics_set_horizontal_velocity(self, sp28, baphysics_get_target_horizontal_velocity(self));
    baphysics_set_target_yaw(self, yaw_getIdeal(self));
    func_800A0CF4(self, 1);
    baphysics_set_gravity(self, -300);
    baphysics_set_terminal_velocity(self, -50);
    bacamctrl_setOverrideState(self, 3);
    bskazfly_enter(self);
    self->kazfly->unk0 = 1.0f;
    self->unk160.word = 0;
    self->kazfly->unk1C = 0;
    _bafly_setFlightView(self);
}


void bskazfly_updateFlight(PlayerState *self) {
    BanjoStateId next_state;
    AnimCtrl *animCtrl;
    f32 sp40;
    s32 sp38;
    s32 sp34;
    f32 sp30;

    next_state = BS_STATE_0_INVALID;
    animCtrl = baanim_getAnimCtrlPtr(self);
    _bafly_updateYawRoll(self);
    _bafly_updatePitchFromStick(self, 300, 80);
    _bafly_updateSound(self);
    sp34 = 0;
    if (bakey_pressed(self, BUTTON_A) != 0) {
        self->kazfly->unk1C = 1U;
    }
    if ((self->kazfly->unk1C != 0) && ((func_8001211C() % 3) == 0)) {
        self->kazfly->unk1C = 0U;
        sp34 = _bafly_hasFlightAbility(self);
    }
    if ((sp34 != 0) || (self->unk15C.word != 0)) {
        if (sp34 != 0) {
            anctrl_setDuration(animCtrl, 0.3);
            _chusefeather_queueSpawn(self->unk184, 0);
        }
        if (self->unk15C.word != 0) {
            self->unk15C.word = 0;
            _baboost_addBoost(self, 0.35);
        } else {
            _baboost_addBoost(self, 1);
        }
    }
    sp38 = _baboost_countActiveBoosts(self);
    _bafly_setSoundMode(self, 0);
    switch (self->unk160.word) {
        case 0:
            if (sp38 != 0) {
                self->unk160.word = 1;
            }
            break;
        case 1:
            _bafly_setSoundMode(self, 1);
            sp30 = ml_normalizeAngle_f(bapitch_getIdeal(self) - 30.0f);
            if (sp30 > 80 && sp30 < 300) {
                sp30 = 300.0f;
            }
            bapitch_setIdeal(self, sp30);
            _bafly_updateFastTurnSpeed(self);
            if (sp38 != 0) {
                baphysics_set_vertical_velocity(self, (f32) sp38 * 600.0f);
            }
            if (sp38 == 0) {
                anctrl_setDuration(animCtrl, 0.62);
                _bafly_updateTurnSpeed(self);
                self->unk160.word = 0;
            }
            break;
    }
    if (anctrl_isAt(animCtrl, 0.1358) != 0) {
        basfx_playSecondRandomPitchAndVolume(self, 1023, 0.6, 0.7, 10000, 12000);
    }
    _bafly_updatePhysics(self, 300, 80, 800, -300.0f, -50.0f, -700.0f, -1000.0f);
    self->kazfly->unk0 = ml_max_f(self->kazfly->unk0 - time_getDelta(), 0);
    if ((self->kazfly->unk0 == 0.0f) && (bakey_pressed(self, BUTTON_B) != 0) && (player_canBeakBomb(self) != 0) && (_bafly_hasFlightAbility(self) != 0)) {
        next_state = BS_STATE_174;
    }
    if (player_inWater(self) != 0) {
        next_state = BS_STATE_15D;
    }
    if (_bafly_canStart(self) != 0) {
        next_state = BS_STATE_BB;
    }
    _baboost_updateTimers(self);
    bs_setState(self, next_state);
}

void bskazfly_exitFlight(PlayerState *self) {
    s32 temp_v0;

    baflag_clear(self, BA_FLAG_2F);
    baflag_clear(self, BA_FLAG_30);
    temp_v0 = bs_getNextState(self);
    if (((temp_v0 == 0x173) || (temp_v0 == 0x174) || (temp_v0 == 0x179)) && (_bafpctrl_getState(self) == 3)) {
        baflag_set(self, 0x2F);
        if (_bafpctrl_isEggAiming(self) != 0) {
            baflag_set(self, 0x30);
        }
    }
    _bafpctrl_resetEggAimState(self);
    _bafly_setSoundPitchOffset(self, 0);
    _bafly_setSoundMode(self, 0);
    bskazfly_exit(self);
}

s32 bskazfly_state162_getScript(s32 idx) {
    return D_80801C48_bskazfly[idx];
}

void func_80800974_bskazfly(PlayerState *self) {
    f32 sp1C[3];

    player_getCoords(self, sp1C);
    ml_vec3f_add(sp1C, self->kazfly->unk10);
    func_800A34AC(self, sp1C);
    basfx_playSecond(self, 0x40D, 1);
}

void bskazfly_setDivePhase(PlayerState *self, s32 arg1) {
    f32 sp3C;
    f32 sp38;
    f32 sp34;
    AnimCtrl *animCtrl;

    animCtrl = baanim_getAnimCtrlPtr(self);
    switch (arg1) {
        case 3:
            break;
        case 0:
            basfx_stopLoopingSound(self);
            baflag_clear(self, BA_FLAG_1C);
            break;
        case 1:
            baanim_playForDuration_onceSmooth(self, ASSET_29D_ANIM_BSKAZFLY_UNKNOWN, 1);
            player_setUpdateTypes(self, 1, 1, 3, 7);
            _bafly_getAimRay(self, self->kazfly->unk10, &sp34, 4200);
            yaw_setIdeal(self, sp38 + 180.0f);
            bapitch_setIdeal(self, sp34);
            baroll_setIdeal(self, 0);
            baphysics_set_velocity(self, self->kazfly->unk10);
            func_800A0CF4(self, 1);
            bacamctrl_setOverrideState(self, 4);
            _ncbadive_entrypoint_4(bacamctrl_getPlayerCamera(self), self->kazfly->unk10);
            _ncbafly_entrypoint_5(bacamctrl_getPlayerCamera(self), 1);
            basfx_playSecondWithVolume(self, 0x442E, 1, 28000);
            baflag_clear(self, BA_FLAG_1C);
            player_getCoords(self, self->kazfly->unk4);
            _chusefeather_queueSpawn(self->unk184, 0);
            break;
        case 2:
            baphysics_set_type(self, 8);
            bacamctrl_setOverrideState(self, 4);
            _ncbadive_entrypoint_4(bacamctrl_getPlayerCamera(self), self->kazfly->unk10);
            anctrl_setDuration(animCtrl, 0.05);
            basfx_playSecondWithVolume(self, 0x4437, 1.3, 0x7FFF);
            baflag_set(self, BA_FLAG_1C);
            _batimer_set(self, 1, 0.0001);
            break;
    }
    self->unk160.word = arg1;
}

void bskazfly_updateDiveVelocity(PlayerState *self) {
    f32 unk0[3];
    f32 unk1[3];
    s32 pad2;
    f32 unk2;
    f32 unk3;

    ml_vec3f_copy(unk1, self->kazfly->unk10);
    camera_getTargetRotation(camera_getPlayerPosition(self), &unk3);
    ml_vec3f_assign_value(unk0, bastick_getX(self) * 1000.0f, 0.0f, 0.0f);
    ml_vec3f_rotate_pitch(unk0, unk0, unk3);
    ml_vec3f_rotate_yaw(unk0, unk0, unk2);
    ml_vec3f_add(unk1, unk0);
    ml_vec3f_assign_value(unk0, 0.0f, -bastick_getY(self) * 1000.0f, 0.0f);
    ml_vec3f_rotate_pitch(unk0, unk0, unk3);
    ml_vec3f_rotate_yaw(unk0, unk0, unk2);
    ml_vec3f_add(unk1, unk0);
    baphysics_set_velocity(self, unk1);
}

void bskazfly_startDive(PlayerState *self) {
    bskazfly_enter(self);
    self->unk160.word = 0;
    bskazfly_setDivePhase(self, 1);
}


BanjoStateId bskazfly_getCollisionState(PlayerState *self, BanjoStateId nextState) {
    f32 sp44;
    f32 sp38[3];
    f32 sp2C[3];
    s32 sp28;
    s32 is_player_stable;

    if (player_inWater(self) != 0) {
        nextState = BS_STATE_160;
    }

    is_player_stable = player_isStable(self);
    if (player_touchingWall(self) == 0 && is_player_stable == 0) {
        return nextState;
    } 

    if (is_player_stable != 0) {
        player_getFloorNormal(self, sp38);
        sp28 = player_getFloorProperties(self);
    } else {
        player_getWallTouchNormal(self, sp38);
        sp28 = player_getWallFlags(self);
    }

    ml_vec3f_copy(sp2C, self->kazfly->unk10);
    ml_vec3f_normalizeMagnitude(sp2C);
    sp44 = mlAbsF(ml_vec3f_dot_product(sp38, sp2C));
    if ((baflag_isTrue(self, BA_FLAG_8) != 0) || (sp28 & 0x80)) {
        func_80800974_bskazfly(self);
        nextState = BS_STATE_173;
    } else if (sp44 > 0.4f) {
        if (sp38[1] < 0.65f) {
            func_80800974_bskazfly(self);
            player_affectCurrentHealth(self, -1);
            if (player_getCurrentHealth(self) != 0) {
                nextState = BS_STATE_177;
            } else {
                nextState = BS_STATE_101;
            }
        } else {
            nextState = BS_STATE_176;
        }
    } else if (is_player_stable != 0) {
        nextState = BS_STATE_176;
    }

    return nextState;
}

void bskazfly_updateDive(PlayerState *self) {
    BanjoStateId next_state;
    AnimCtrl *animCtrl;
    f32 unk0[3];
    s32 pad0;

    next_state = BS_STATE_0_INVALID;
    animCtrl = baanim_getAnimCtrlPtr(self);
    _bafly_updateSound(self);
    basfx_updateSourcePosition(self);
    switch (self->unk160.word) {                              
    case 1:
        if (anctrl_isAt(animCtrl, 0.6905) != 0) {
            bskazfly_setDivePhase(self, 2);
        }
        break;
    case 2:
        bskazfly_updateDiveVelocity(self);
        if (anctrl_isStopped(animCtrl) != 0) {
            anctrl_setIndex(animCtrl, ASSET_29E_ANIM_BSKAZFLY_UNKNOWN);
            anctrl_setDuration(animCtrl, 0.3);
            anctrl_setPlaybackType(animCtrl, 2);
            anctrl_start(animCtrl);
        }
        player_getCoords(self, unk0);
        ml_vec3f_subtract(unk0, self->kazfly->unk4);
        _bafly_setSoundPitchOffset(self, ml_map_f(ml_vec3f_magnitude_sq(unk0), 0, 16000000, 0.2, 0.7f));
        if (ml_vec3f_magnitude_sq(unk0) > 1.6e7f) {
            if (bakey_held(self, BUTTON_B) != 0) {
                bskazfly_setDivePhase(self, 3);
            } else {
                next_state = BS_STATE_175;
            }
        }
        bskazfly_spawnParticles(self);
        next_state = bskazfly_getCollisionState(self, next_state);
        break;
    case 3:
        bskazfly_updateDiveVelocity(self);
        if (bakey_released(self, 9) != 0) {
            next_state = BS_STATE_175;
        } else if (_batimer_decrement(self, 1) != 0) {
            if (_bafly_hasFlightAbility(self) != 0) {
                _chusefeather_queueSpawn(self->unk184, 0);
                _batimer_set(self, 1, 1);
            } else {
                next_state = BS_STATE_175;
            }
        }
        bskazfly_spawnParticles(self);
        next_state = bskazfly_getCollisionState(self, next_state);
    }

    bs_setState(self, next_state);
}

void bskazfly_exitDive(PlayerState *self) {
    bskazfly_setDivePhase(self, 0);
    bskazfly_exit(self);
}


s32 bskazfly_state174_getScript(s32 idx) {
    return D_80801C58_bskazfly[idx];
}

void bskazfly_enterFall(PlayerState *self) {
    AnimCtrl *animCtrl;

    animCtrl = baanim_getAnimCtrlPtr(self);
    anctrl_reset(animCtrl);
    anctrl_setTransitionDuration(animCtrl, 0.3);
    anctrl_setIndex(animCtrl, ASSET_288_ANIM_BSKAZFLY_UNKNOWN);
    anctrl_setDuration(animCtrl, 0.18);
    anctrl_setPlaybackType(animCtrl, 2);
    anctrl_start(animCtrl);
    player_setUpdateTypes(self, 1, 1, 3, 3);
    func_800A0CF4(self, 1);
    bskazfly_enter(self);
    player_resetBodySize(self);
    player_setCollisionMode(self, 1);
    baroll_setIdeal(self, 0);
    bapitch_setIdeal(self, 0);
    baphysics_reset_gravity(self);
    baphysics_reset_terminal_velocity(self);
    player_setModelOffsetY(self, 0);
    basfx_playSecondWithVolume(self, 0x442F, 1, 0x7FFF);
    basfx_playWorldSound(self, 0x444, 1, 0x7FFF);
    self->kazfly->unk0 = 0.35f;
    self->unk160.word = 0;
}

void bskazfly_updateFall(PlayerState *self) {
    BanjoStateId next_state;
    f32 sp28[3];

    next_state = BS_STATE_0_INVALID;
    baphysics_get_velocity_vec3f(self, sp28);
    if (player_isAboutToLand(self, 0x5A) != 0) {
        next_state = BS_STATE_DF;
    }

    self->kazfly->unk0 -= time_getDelta();
    if (self->kazfly->unk0 < 0.0f) {
        self->unk15C.word = 1;
        next_state = BS_STATE_162;
    }

    if (bainput_func_80097E74(self) != 0) {
        next_state = BS_STATE_BE;
    }

    if (player_isStable(self) != 0) {
        player_updateStepEffects(self);
        next_state = BS_STATE_BC;
    }

    if (player_inWater(self) != 0) {
        next_state = BS_STATE_15D;
    }
    bs_setState(self, next_state);
}

void bskazfly_state175_end(PlayerState *self) {
    s32 temp_v0;

    basfx_stopLoopingSound(self);
    basfx_stopFlightSound(self);
    if (bs_matchesNextStateType(self, BS_STATETYPE_9_FLYING) != 0) {
        bskazfly_setFlightControls(self);
    }

    temp_v0 = bs_getNextState(self);
    if ((temp_v0 == 0x15D) || (temp_v0 == 0x162)) {
        basfx_playWorldSoundDefaultVolume(self, 0x4435, 1);
    }

    bskazfly_exit(self);
    func_800A0CF4(self, 0);
}


s32 bskazfly_state175_getScript(s32 idx) {
    return D_80801C68_bskazfly[idx];
}


void bskazfly_spawnDustRing(PlayerState *self) {
    f32 var_f20;

    var_f20 = 0.0f;
    while (var_f20 < 360.0f) {
        _badust_emitDeathDust(self, var_f20, 230);
        var_f20 += 45.0f;
    } 
}

void bskazfly_enterHit(PlayerState *self) {
    s32 sp2C;

    sp2C = bs_getPreviousState(self);
    baanim_playForDuration_onceSmooth(self, 0x11D, 1.3);
    player_setUpdateTypes(self, 1, 1, 3, 3);
    func_800A0CF4(self, 1);
    basfx_playWithVolume(self, 0x417, 0.8, 0x7FFF);
    basfx_playRandomSound(self, 1.8);
    _bamotor_play(self, 1, 0.5, 0.5);
    if (sp2C == 0xE0) {
        _bssplat_applyImpact(self);
    } else {
        player_affectCurrentHealth(self, -1);
    }
    if (player_getCurrentHealth(self) == 0) {
        _basudie_startGlobalDeath(self);
    }
    bskazfly_spawnDustRing(self);
    player_disableCollision(self);
    self->unk160.word = 0;
}

void bskazfly_updateHitEffects(PlayerState *self) {
    AnimCtrl *animCtrl;
    AnimCtrl *animCtrl2;

    animCtrl2 = baanim_getAnimCtrlPtr(self);
    animCtrl = animCtrl2;
    if (anctrl_isAt(animCtrl2, 0.3659) != 0) {
        basfx_playWithVolume(self, 0x417, 1, 0x36B0);
        basfx_playWithVolume(self, 0x4454, 1, 0x6D60);
    }
    if (anctrl_isAt(animCtrl, 0.6862) != 0) {
        basfx_playWithVolume(self, 0x417, 0.8, 0x4650);
        basfx_playWithVolume(self, 0x4454, 1, 0x55F0);
    }
    if (anctrl_isAt(animCtrl, 0.92) != 0) {
        baphysics_set_target_horizontal_velocity(self, 0);
    }
    if (anctrl_getAnimTimer(animCtrl) < 0.8f) {
        _badust_emitDirectionalDust(self);
    }
}

void bskazfly_updateHit(PlayerState *self) {
    BanjoStateId next_state;
    AnimCtrl *anim_ctrl;

    next_state = BS_STATE_0_INVALID;
    anim_ctrl = baanim_getAnimCtrlPtr(self);
    player_tiltToFullFloorSlope(self, 0);
    switch (self->unk160.word) {
        case 0:
            bskazfly_updateHitEffects(self);
            if (anctrl_isAt(anim_ctrl, 0.2) != 0) {
                if (character_isSplitActive() != 0) {
                    player_startDeathMusic(self);
                    bacamctrl_setForcedState(self, 0xA);
                    _ncbadie_setHeightOffset(bacamctrl_getPlayerCamera(self), 30);
                    _basudie_startGlobalDeath(self);
                    _batimer_set(self, 0, 3.2);
                    self->unk160.word = 2;
                }
            } else if (anctrl_isAt(anim_ctrl, 0.92) != 0) {
                baanim_playForDuration_onceSmooth(self, ASSET_11E_ANIM_BSKAZFLY_UNKNOWN, 1.6);
                self->unk160.word = 1;
            }
            break;

        case 1:
            if (anctrl_isStopped(anim_ctrl) != 0) {
                next_state = BS_STATE_BB;
            }
            if (player_shouldFall(self) != 0) {
                next_state = BS_STATE_DF;
            }
            break;

        case 2:
            bskazfly_updateHitEffects(self);
            if (_batimer_decrement(self, 0) != 0) {
                _basudie_updateControlMode(self);
            }
            break;
    }

    bs_setState(self, next_state);
}

void bskazfly_exitFall(PlayerState *self) {
    bacamctrl_clearOverrideState(self);
    player_resetPitchAndRoll(self);
    func_800A0CF4(self, 0);
    player_enableCollision(self);
}

s32 bskazfly_state176_getScript(s32 idx) {
    return D_80801C78_bskazfly[idx];
}

void bskazfly_enterFlightAction(PlayerState *self) {
    bskazfly_enter(self);
    _bafly_startDive(self, 0, 0x11C, 0.9);
}

void bskazfly_selectLandingState(PlayerState *self) {
    _bafly_selectLandingState(self, 0x162, 0xBB);
}

void bskazfly_resetFlight(PlayerState *self) {
    _bafly_resetFlight(self);
    bskazfly_exit(self);
}

s32 bskazfly_state177_getScript(s32 idx) {
    return D_80801C88_bskazfly[idx];
}


void bskazfly_state179_init(PlayerState *self) {
    bskazfly_enter(self);
    _bafly_startDive(self, 1, 0x11C, 0.9);
}

void bskazfly_state179_update(PlayerState *self) {
    _bafly_selectLandingState(self, 0x162, 0xBB);
}

void bskazfly_state179_end(PlayerState *self) {
    _bafly_resetFlight(self);
    bskazfly_exit(self);
}


s32 bskazfly_state179_getScript(s32 idx) {
    return D_80801C98_bskazfly[idx];
}

void bskazfly_startFlight(PlayerState *self) {
    bskazfly_enter(self);
    _bafly_startFlight(self, 0x120, 0.9);
}

void bskazfly_selectFlightEndState(PlayerState *self) {
    _bafly_selectFlightEndState(self, 0x162,  0xBB, self->unk15C.bytes);
}

void bskazfly_state173_end(PlayerState *self) {
    _bafly_resetGravity(self);
    bskazfly_exit(self);
}

s32 bskazfly_state173_getScript(s32 idx) {
    return D_80801CA8_bskazfly[idx];
}

void bskazfly_enterAim(PlayerState *self) {
    baanim_playForDuration_loopSmooth(self, ASSET_AA_ANIM_BZKAZFLY_UNKNOWN, 0.62);
    player_setUpdateTypes(self, 1, 1, 3, 7);
    func_800A0CF4(self, 1);
    bacamctrl_setOverrideState(self, 3);
    bskazfly_enter(self);
}

void bskazfly_updateAim(PlayerState *self) {
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    if (anctrl_isAt(baanim_getAnimCtrlPtr(self), 0.1358) != 0) {
        basfx_playRandomPitchAndVolume(self, 0x3FF, 0.6, 0.7, 10000, 12000);
    }

    if (bs_isUncontrolled(self) == 0) {
        next_state = BS_STATE_162;
    }

    bs_setState(self, next_state);
}

void bskazfly_state178_end(PlayerState *self) {
    bskazfly_exit(self);
}

s32 bskazfly_state178_getScript(s32 idx) {
    return D_80801CB8_bskazfly[idx];
}

void bskazfly_handleInterrupt(PlayerState *self) {
    if (bs_getInterruptType(self) == 9) {
        bs_setInterruptResponse(self, 2);
        baflag_set(self, 7);
        player_exitJiggyDance(self);
        return;
    }
    bainterrupt_applyDefaultReaction(self);
}

void bskazfly_enterDrone(PlayerState *self) {
    bskazfly_enter(self);
    _bsdrone_initMode(self);
    if (_badrone_getState(self) == 0xE) {
        baphysics_set_type(self, 7);
    }
}

void bskazfly_updateDroneMode(PlayerState *self) {
    _bsdrone_updateMode(self);
}

void bskazfly_endDroneMode(PlayerState *self) {
    _bsdrone_endMode(self);
    bskazfly_exit(self);
}

s32 bskazfly_entrypoint_9(s32 idx) {
    return D_80801CC8_bskazfly[idx];
}
