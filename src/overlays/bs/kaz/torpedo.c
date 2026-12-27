#include "common.h"

#include "bs/kaz/torpedo.h"

void bskaztorpedo_state153_end(PlayerState *self);
void bskaztorpedo_state153_init(PlayerState *self);
void bskaztorpedo_state153_update(PlayerState *self);
void bskaztorpedo_handleInterrupt(PlayerState *self);
void bskaztorpedo_state154_end(PlayerState *self);
void bskaztorpedo_state154_init(PlayerState *self);
void bskaztorpedo_state154_update(PlayerState *self);
void bskaztorpedo_state155_end(PlayerState *self);
void bskaztorpedo_state155_init(PlayerState *self);
void bskaztorpedo_state155_update(PlayerState *self);
void bskaztorpedo_state156_end(PlayerState *self);
void bskaztorpedo_state156_init(PlayerState *self);
void bskaztorpedo_state156_update(PlayerState *self);
void bskaztorpedo_state158_end(PlayerState *self);
void bskaztorpedo_state158_init(PlayerState *self);
void bskaztorpedo_state158_update(PlayerState *self);
void bskaztorpedo_state159_end(PlayerState *self);
void bskaztorpedo_state159_init(PlayerState *self);
void bskaztorpedo_state159_update(PlayerState *self);
void bskaztorpedo_updateInterrupt(PlayerState *self);
void bskaztorpedo_state15A_end(PlayerState *self);
void bskaztorpedo_state15A_init(PlayerState *self);
void bskaztorpedo_state15A_update(PlayerState *self);
void bskaztorpedo_state168_end(PlayerState *self);
void bskaztorpedo_state168_init(PlayerState *self);
void bskaztorpedo_state168_update(PlayerState *self);

BsScript D_80801730_bskaztorpedo[4] = { bskaztorpedo_state153_end, bskaztorpedo_state153_init, bskaztorpedo_state153_update, bskaztorpedo_handleInterrupt };
BsScript D_80801740_bskaztorpedo[4] = { bskaztorpedo_state154_end, bskaztorpedo_state154_init, bskaztorpedo_state154_update, bskaztorpedo_handleInterrupt };
BsScript D_80801750_bskaztorpedo[4] = { bskaztorpedo_state155_end, bskaztorpedo_state155_init, bskaztorpedo_state155_update, bskaztorpedo_handleInterrupt };
BsScript D_80801760_bskaztorpedo[4] = { bskaztorpedo_state156_end, bskaztorpedo_state156_init, bskaztorpedo_state156_update, bskaztorpedo_handleInterrupt };

s32 D_80801770_bskaztorpedo[29] = {
    0x000C0023, 0x002B0200, 0x0280002D, 0x00140028, 0x00220014, 0x001E0023, 0x0030061A, 0x000C002D,
    0x002B0180, 0x0200002D, 0x00320046, 0x00220021, 0x0026002E, 0x003A081A, 0x000C0037, 0x002B0100,
    0x0180002D, 0x00460050, 0x00220028, 0x00350040, 0x004C081A, 0x000C003C, 0x002D0050, 0x005A002B,
    0x00800100, 0x0022003D, 0x0040004A, 0x0059021A, 0x00000000,
};

BsScript D_808017E4_bskaztorpedo[4] = { bskaztorpedo_state158_end, bskaztorpedo_state158_init, bskaztorpedo_state158_update, bainterrupt_handleInterrupt };

s32 D_808017F4_bskaztorpedo[12] = {
    0x001D09E4, 0x000E0005, 0x000A0015, 0x00190080, 0x00220021, 0x0023000C, 0x000C0027, 0x01900190,
    0x03200320, 0x002B0080, 0x0099031A, 0x00000000,
};

s32 D_80801824_bskaztorpedo[12] = {
    0x001D09E4, 0x000E000F, 0x00190015, 0x00000099, 0x00220019, 0x001E000C, 0x000C0027, 0x01900190,
    0x03200320, 0x002B004C, 0x0066061A, 0x00000000,
};

s32 D_80801854_bskaztorpedo[12] = {
    0x001D09E4, 0x000E001E, 0x00280015, 0x00000099, 0x0022000C, 0x000F0007, 0x00070027, 0x01900190,
    0x03200320, 0x002B0019, 0x004C0E1A, 0x00000000,
};

BsScript D_80801884_bskaztorpedo[4] = { bskaztorpedo_state159_end, bskaztorpedo_state159_init, bskaztorpedo_state159_update, bskaztorpedo_updateInterrupt };
BsScript D_80801894_bskaztorpedo[4] = { bskaztorpedo_state15A_end, bskaztorpedo_state15A_init, bskaztorpedo_state15A_update, bskaztorpedo_handleInterrupt };
BsScript D_808018A4_bskaztorpedo[4] = { bskaztorpedo_state168_end, bskaztorpedo_state168_init, bskaztorpedo_state168_update, bskaztorpedo_handleInterrupt };

f32 bskaztorpedo_getSpeedFactor(PlayerState *self) {
    return (baphysics_get_velocity(self) * 100.0f) / 1500.0f;
}

void bskaztorpedo_stopOnInput(PlayerState *self) {
    if ((self->unk15C.word != 0) || (bakey_pressed(self, BUTTON_B) != 0) || (_bakaztorpedo_getTimer(self) == 0.0f)) {
        self->unk15C.word = 1;
        character_stopTalonTorpedo();
    }
}

void bskaztorpedo_setUpdateTypes(PlayerState *self) {
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_3_BOUNDED, 3, 0xF);
}

void bskaztorpedo_setTurnRates(PlayerState *self) {
    if (player_inWater(self) != 0) {
        bapitch_setAngularVelocity(self, 220.0f, 3.5f);
        baroll_setAngularVelocity(self, 120.0f, 1.8f);
        yaw_setVelocityBounded(self, 290.0f, 5.0f);
        return;
    }
    bapitch_setAngularVelocity(self, 250.0f, 2.8f);
    baroll_setAngularVelocity(self, 250.0f, 2.8f);
    yaw_setVelocityBounded(self, 350.0f, 3.5f);
}

void bskaztorpedo_updateYaw(PlayerState *self) {
    f32 var_f2;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    f32 pad0;
    f32 sp28;

    sp30 = bastick_getX(self);
    sp34 = time_getDelta();
    baroll_setIdeal(self, ml_map_f(sp30, -1.0f, 1.0f, -45.0f, 45.0f));
    if (player_inWater(self) != 0) {
        sp38 = 260.0f;
    } else {
        sp38 = 350.0f;
    }
    // Following \ is required for comp to match
    sp28 = yaw_getIdeal(self); \
    yaw_setIdeal(self, (ml_map_f(sp30, -1.0f, 1.0f, sp38, -sp38) * sp34) + sp28);
}

void bskaztorpedo_updatePitch(PlayerState *self) {
    f32 temp_f0;

    temp_f0 = bastick_getY(self);
    if (temp_f0 < 0.0f) {
        bapitch_setIdeal(self, ml_map_f(temp_f0, -1.0f, 0.0f, 275.0f, 360.0f));
        return;
    }
    bapitch_setIdeal(self, ml_map_f(temp_f0, 0.0f, 1.0f, 0.0f, 85.0f));
}

void bskaztorpedo_updateMovement(PlayerState *self) {
    s32 sp44;
    f32 sp38[3];
    f32 sp34;
    s32 temp_v0;
    f32 sp2C[3];

    temp_v0 = player_inWater(self);
    sp44 = temp_v0;
    if (temp_v0 != 0) {
        baphysics_set_gravity(self, 0.0f);
        baphysics_set_terminal_velocity(self, -4000.0f);
        _bamovethrust_setVelocityRetention(self, 0.85f);
        _bamovethrust_setThrustSpeed(self, self->unk16C);
    } else {
        baphysics_set_gravity(self, -1800.0f);
        baphysics_set_terminal_velocity(self, -4000.0f);
        _bamovethrust_setVelocityRetention(self, 0.93f);
        _bamovethrust_setThrustSpeed(self, self->unk16C * 0.05f);
    }
    if (bakey_held(self, BUTTON_A) != 0) {
        _bakaztorpedo_setPhase(self, 3);
        self->unk16C = 225.0f;
        if (player_touchingWall(self) != 0) {
            self->unk16C *= 0.5f;
        }
    } else {
        _bakaztorpedo_setPhase(self, 2);
        self->unk16C = 22.5f;
    }
    bskaztorpedo_setTurnRates(self);
    _bakaztorpedo_setSpinSpeed(self, ml_map_f(baphysics_get_velocity(self), 0.0f, 1500.0f, 300.0f, 1200.0f));
    sp2C[2] = bapitch_getIdeal(self);
    sp34 = ml_balancedNormalizeAngle_f(sp2C[2] - bapitch_get(self));
    sp38[0] = yaw_getIdeal(self);
    _bakaztorpedo_setMovement(self, sp34 * 0.75f, ml_balancedNormalizeAngle_f(sp38[0] - yaw_get(self)) * 0.75f);
    if (sp44 != 0) {
        player_spawnTrailBubbles(self, ml_map_f(self->unk16C, 0.0f, 225.0f, rand_fBounded(5.0f, 10.0f), 60.0f), 0, 0xD);
    }
}

void bskaztorpedo_exit(PlayerState *self) {
    if (bs_hasNextStateFlags(self, 2) == 0) {
        func_800A0DC4(self, 0);
        baanim_setTranslationBone(self, 3);
        player_setCollisionMode(self, 1);
        baphysics_reset_terminal_and_grav(self);
        bapitch_setIdeal(self, 0.0f);
        baroll_setIdeal(self, 0.0f);
        bapitch_resetAngularVelocity(self);
        baroll_resetAngularVelocity(self);
        bastick_popZone(self);
        player_resetBodySize(self);
        player_setModelOffsetY(self, 0.0f);
        _bakaztorpedo_freeTimerAndSound(self);
        player_setWaterBubbleState(self, 1);
        player_setFlag(self, 1, 0);
        _bafpctrl_setFlags(self, 4, 0);
        _bafpctrl_setState(self, 1);
        player_restoreHitSpheres(self);
    }
}

void bskaztorpedo_enter(PlayerState *self) {
    if (bs_hasPreviousStateFlags(self, 2) == 0) {
        func_800A0DC4(self, 1);
        _bakaztorpedo_init(self);
        self->unk16C = 0.0f;
        baanim_setTranslationBone(self, 0x6A);
        baphysics_set_gravity(self, 0.0f);
        baphysics_set_terminal_velocity(self, -399.99f);
        player_setCollisionMode(self, 9);
        baphysics_set_velocity_ease_rate(self, 2.0f);
        bastick_pushZone(self);
        bastick_setZoneMax(self, 0, 0.12f);
        bastick_setZoneMax(self, 1, 1.0f);
        player_setBodySize(self, 70.0f, 40.0f);
        player_saveHitSpheres(self);
        player_setHitSphereRadius(self, 0, 70.0f);
        player_setHitSphereRadius(self, 1, 0.0f);
        player_setHitSphereRadius(self, 2, 0.0f);
        player_setModelOffsetY(self, 50);
        player_setWaterBubbleState(self, 4);
        bskaztorpedo_setTurnRates(self);
        _bafpctrl_setState(self, 2);
        _bafpctrl_setFollowPlayerRotation(self, 1);
        _bafpctrl_entrypoint_10(self, 1);
        _bafpctrl_setFlags(self, 4, 1);
        func_800A38F0(self, 0, 0);
        player_setFlag(self, 1, 1);
        self->unk15C.word = 0;
        self->unk160.word = 0;
    }
}

void bskaztorpedo_updateTorpedo(PlayerState *self) {
    _bakaztorpedo_update(self);
}

void bskaztorpedo_updateSeparation(PlayerState *self) {
    s32 sp44;
    f32 sp38[3];
    f32 sp2C[3];
    f32 temp_f0;
    s32 temp_v0;

    sp44 = _character_findCharOfTransform(TRANSFORM_A_BANJO);
    if ((player_isStable(self) != 0) && (player_inWater(self) == 0)) {
        self->unk15C.word = 1;
    }
    if (sp44 != -1) {
        character_getCoords(sp44, sp38);
        player_getCoords(self, sp2C);
        sp38[1] += 50.0f;
        sp2C[1] += 50.0f;
        temp_f0 = ml_vec3f_distance_sq(sp38, sp2C);
        temp_v0 = self->unk160.word;
        if (temp_v0 != 0) {
            if (temp_f0 < 14400.0f) {
                if (temp_v0 != 0) {
                    self->unk15C.word = 1;
                }
                self->unk160.word = 0;
            }
        } else if (temp_f0 > 22500.0f) {
            self->unk160.word = 1;
        }
    }
}

void bskaztorpedo_setInterruptState(PlayerState *self, s32 arg1) {
    bainterrupt_setPositionFromSource(self, arg1);
    if (bs_getCurrentState(self) != BS_STATE_15A) {
        bs_setState(self, BS_STATE_15A);
        bs_setInterruptResponse(self, 2);
    }
}

void bskaztorpedo_handleInterrupt(PlayerState *self) {
    s32 character;
    f32 sp28[3];

    switch (bs_getInterruptType(self)) {
    case 0x50:
        character = _character_findCharOfTransform(TRANSFORM_A_BANJO);
        character_checkInterrupt(character, 0x71);
        bainterrupt_getPosition(self, sp28);
        player_resetToPosition(self, sp28);
        bs_setState(self, 0x158);
        bs_setInterruptResponse(self, 2);
        break;
    case 0x6F:
        bs_setInterruptResponse(self, 1);
        break;
    case 0x21:
        bskaztorpedo_setInterruptState(self, 0);
        break;
    case 0x1F:
    case 0x20:
    case 0x24:
    case 0x2D:
    case 0x2E:
    case 0x4E:
    case 0x51:
    case 0x52:
        bskaztorpedo_setInterruptState(self, 1);
        break;
    case 0x88:
        self->unk15C.word = 1;
        bs_setInterruptResponse(self, 2);
        break;
    default:
        bainterrupt_applyDefaultReaction(self);
        break;
    }
}

void bskaztorpedo_handleInterrupt(PlayerState *);

void bskaztorpedo_updateInterrupt(PlayerState *self) {
    if (baflag_isFalse(self, 0x35)) {
        bskaztorpedo_handleInterrupt(self);
    }
    switch (bs_getInterruptType(self)) {
    case 0x51:
    case 0x52:
    case 0x4E:
    case 0x1F:
    case 0x20:
    case 0x21:
    case 0x24:
    case 0x2D:
    case 0x2E:
        bs_setInterruptResponse(self, 2);
        return;
    }
    bskaztorpedo_handleInterrupt(self);
}

void bskaztorpedo_state153_end(PlayerState *self) {
    _batranslate_setMode(self, 1);
    bskaztorpedo_exit(self);
    self->unk16C = 225.0f;
    _bamovethrust_setVelocity(self, 225.0f);
}

void bskaztorpedo_state153_init(PlayerState *self) {
    bskaztorpedo_enter(self);
    baanim_playForDuration_onceSmoothStartingAt(self, 0x133, 1.5f, 0.2308f);
    bskaztorpedo_setUpdateTypes(self);
    baphysics_set_target_velocity(self, 0);
    baphysics_set_velocity(self, 0);
    _batranslate_setMode(self, 2);
}

void bskaztorpedo_state153_update(PlayerState *self) {
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    if (baanim_isAt(self, 0.9424f) != 0) {
        next_state = BS_STATE_154;
    }
    bs_setState(self, next_state);
}

s32 bskaztorpedo_state153_getScript(s32 idx) {
    return D_80801730_bskaztorpedo[idx];
}

void bskaztorpedo_state154_end(PlayerState *self) {
    bablink_stop(self);
    bskaztorpedo_exit(self);
}

void bskaztorpedo_state154_init(PlayerState *self) {
    bskaztorpedo_enter(self);
    bskaztorpedo_setUpdateTypes(self);
    baanim_playForDuration_loopSmooth(self, 0x132, 1.0f);
    baanim_setDurationRange(self, 0.3f, 10.0f);
    baanim_setSpeedDurationRange(self, 150.0f, 1500.0f, 1.0f, 0.3f);
    baanim_setUpdateType(self, BAANIM_UPDATE_2_SCALE_HORZ);
    bablink_startDefaultSequence(self);
}

void bskaztorpedo_state154_update(PlayerState *self) {
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    bskaztorpedo_updateTorpedo(self);
    bskaztorpedo_updateSeparation(self);
    bskaztorpedo_updateYaw(self);
    bskaztorpedo_updatePitch(self);
    bskaztorpedo_updateMovement(self);
    bskaztorpedo_stopOnInput(self);
    if (bskaztorpedo_getSpeedFactor(self) > 48.0f) {
        next_state = BS_STATE_159;
    }
    bs_setState(self, next_state);
}

s32 bskaztorpedo_state154_getScript(s32 idx) {
    return D_80801740_bskaztorpedo[idx];
}

void bskaztorpedo_state155_end(PlayerState *self) {
    _bsrest_resetOrientation(self);
    bskaztorpedo_exit(self);
}

void bskaztorpedo_state155_init(PlayerState *self) {
    bskaztorpedo_enter(self);
    _bsrest_startDefault(self);
    baphysics_set_velocity(self, 0);
}

void bskaztorpedo_state155_update(PlayerState *self) {
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    if (_bsrest_isReleasedDefault(self) != 0) {
        next_state = BS_STATE_154;
    }
    bskaztorpedo_updateTorpedo(self);
    bskaztorpedo_updateSeparation(self);
    bs_setState(self, next_state);
}

s32 bskaztorpedo_state155_getScript(s32 idx) {
    return D_80801750_bskaztorpedo[idx];
}

void bskaztorpedo_state156_end(PlayerState *self) {
    _bsdrone_endMode(self);
    bskaztorpedo_exit(self);
}

void bskaztorpedo_state156_init(PlayerState *self) {
    bskaztorpedo_enter(self);
    _bsdrone_initMode(self);
}

void bskaztorpedo_state156_update(PlayerState *self) {
    bskaztorpedo_updateTorpedo(self);
    bskaztorpedo_updateMovement(self);
    _bsdrone_updateMode(self);
}

s32 bskaztorpedo_state156_getScript(s32 idx) {
    return D_80801760_bskaztorpedo[idx];
}

void bskaztorpedo_moveToBanjo(PlayerState *self) {
    f32 sp1C[3];

    character_getCoords(_character_findCharOfTransform(TRANSFORM_A_BANJO), sp1C);
    sp1C[1] += 50.0f;
    _bamovegoto_setTargetPosition(self, sp1C);
}

void bskaztorpedo_state158_end(PlayerState *self) {
    bskaztorpedo_exit(self);
}

void bskaztorpedo_state158_init(PlayerState *self) {
    bskaztorpedo_enter(self);
    baanim_playForDuration_loopSmooth(self, 0x135, 0.5f);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_0_NONE);
    player_setCollisionMode(self, 6);
    _bamovegoto_init(self);
    _bamovegoto_setDuration(self, 0.6f);
    bskaztorpedo_moveToBanjo(self);
    _bamovegoto_startMovement(self);
    func_800A38F0(self, 0, 0);
    _bafpctrl_setState(self, 1);
    self->unk174 = 0.0f;
}

void bskaztorpedo_state158_update(PlayerState *self) {
    Unkfunc_800E0960_1 *sp54;
    f32 sp48[3];
    f32 sp3C[3];
    s32 pad0;
    PlayerState *sp34;
    Unkfunc_800E0960_1 * temp_v0;

    bskaztorpedo_moveToBanjo(self);
    sp54 = player_getBoneOverrides(self);
    boneList_setBlend(sp54, 1.0f);
    boneList_addRotation(sp54, 0x6AU, 1.0f, 0.0f, 0.0f, self->unk174);
    if ((baanim_isAt(self, 0.0001f) != 0) || (baanim_isAt(self, 0.5f) != 0)) {
        basfx_playWithVolume(self, 0x3FF, 1.0f, 0x3E80);
    }
    self->unk174 += 1200.0f * time_getDelta();
    player_spawnTrailBubbles(self, 40.0f, 0, 0xD);
    if (_bamovegoto_isFinished(self) != 0) {
        player_getCoords(self, sp3C);
        ml_vec3f_assign_value(sp48, sp3C[0], sp3C[1] - 50.0f, sp3C[2]);
        func_800BABB8(player_spawnWaterBubbles(self, sp3C, 80.0f), sp3C, sp48, 1.0f, D_80801770_bskaztorpedo);
        character_markForRemoval(self->unk184);
        bs_setSplitStatus(1);
        sp34 = character_getPlayerState(_character_findCharOfTransform(TRANSFORM_A_BANJO));
        _baduo_setState(sp34, 1);
        player_setTransformation(sp34, TRANSFORM_1_BK);
        func_800A3904(sp34, 1);
        transformation_setTransitionActive(0);
        player_setHealthHudHidden(0);
        basfx_playWorldSound(self, 0x45A5, 1.0f, 0x55F0);
        if (bs_getCurrentState(sp34) == 0xED) {
            bs_setState(sp34, BS_STATE_84);
            return;
        }
        func_800A0CF4(sp34, 1);
    }
}

s32 bskaztorpedo_state158_getScript(s32 idx) {
    return D_808017E4_bskaztorpedo[idx];
}

void bskaztorpedo_emitEffects(PlayerState *self) {
    s32 result;
    f32 sp2C[2]; // should be of size 3 but can't get it to match that way    

    player_getHitSpherePosition(self, NULL, sp2C);
    result = func_800BABB8(graphics_getWeatherEmitter(0x24), sp2C, sp2C, 1.0f, D_808017F4_bskaztorpedo);
    result = func_800BABB8(result, sp2C, sp2C, 1.0f, D_80801824_bskaztorpedo);
    result = func_800BABB8(result, sp2C, sp2C, 1.0f, D_80801854_bskaztorpedo);
}

void bskaztorpedo_state159_end(PlayerState *self) {
    baflag_clear(self, 0x35);
    bskaztorpedo_exit(self);
}

void bskaztorpedo_state159_init(PlayerState *self) {
    bskaztorpedo_enter(self);
    baanim_playForDuration_onceSmoothStartingAt(self, 0x132, 0.3f, 0.5f);
    anctrl_setPlaybackType(baanim_getAnimCtrlPtr(self), 3);
    bskaztorpedo_setUpdateTypes(self);
    baflag_set(self, 0x35);
    self->unk170 = 0.0f;
}

void bskaztorpedo_state159_update(PlayerState *self) {
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    bskaztorpedo_updateTorpedo(self);
    bskaztorpedo_updateSeparation(self);
    bskaztorpedo_updateYaw(self);
    bskaztorpedo_updatePitch(self);
    bskaztorpedo_updateMovement(self);
    bskaztorpedo_emitEffects(self);
    bskaztorpedo_stopOnInput(self);
    if (bskaztorpedo_getSpeedFactor(self) < 43.0f) {
        next_state = BS_STATE_154;
    }
    bs_setState(self, next_state);
}

s32 bskaztorpedo_state159_getScript(s32 idx) {
    return D_80801884_bskaztorpedo[idx];
}

void bskaztorpedo_state15A_end(PlayerState *self) {
    _baspin_end(self);
    _bakaztorpedo_setPhase(self, 2);
    bskaztorpedo_exit(self);
}

void bskaztorpedo_state15A_init(PlayerState *self) {
    bskaztorpedo_enter(self);
    _bakaztorpedo_setPhase(self, 4);
    _baspin_start(self, 0x134, 1.8f, 0, 1);
}

void bskaztorpedo_state15A_update(PlayerState *self) {
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    player_spawnTrailBubbles(self, 80.0f, 1, 0xD);
    if (_baspin_update(self) == 2) {
        if (bs_isUncontrolled(self) != 0) {
            next_state = BS_STATE_155;
        } else {
            next_state = BS_STATE_154;
        }
    }
    bs_setState(self, next_state);
}

s32 bskaztorpedo_state15A_getScript(s32 idx) {
    return D_80801894_bskaztorpedo[idx];
}

void bskaztorpedo_state168_end(PlayerState *self) {
    player_startDamageTimer(self);
    player_enableCollision(self);
    baeyes_open(self);
    yaw_setIdeal(self, player_getModelYaw(self));
    yaw_applyIdeal(self);
    player_setModelMode(self, 1);
    _bakaztorpedo_setPhase(self, 2);
    bskaztorpedo_exit(self);
}

void bskaztorpedo_state168_init(PlayerState *self) {
    f32 sp4C;
    s32 pad0;
    s32 pad1;
    f32 sp40;
    s32 pad2;
    s32 pad3;
    f32 sp34;
    s32 pad4;

    bskaztorpedo_enter(self);
    _bakaztorpedo_setPhase(self, 4);
    _bareact_selectReaction(self, bainterrupt_getValue(self));
    baanim_playForDuration_once(self, 0x134, 1.1f);
    basfx_playReactionSound(self);
    player_getCoords(self, &sp40);
    func_800A32C4(self, &sp34);
    ml_getYawBetweenIfDistinct(&sp34, &sp40, &sp4C);
    yaw_setIdeal(self, sp4C);
    yaw_applyIdeal(self);
    baroll_setIdeal(self, 0.0f);
    bapitch_setIdeal(self, 0.0f);
    baphysics_set_target_horizontal_velocity(self, _bareact_getHorizontalVelocity(self));
    baphysics_set_target_yaw(self, sp4C);
    baphysics_set_horizontal_velocity(self, sp4C, baphysics_get_target_horizontal_velocity(self));
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 2, BA_PHYSICS_3_LOCKED_ROTATION);
    player_disableCollision(self);
    baeyes_close(self);
}

void bskaztorpedo_state168_update(PlayerState *self) {
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    player_spawnTrailBubbles(self, 80.0f, 1, 0xD);
    if (baanim_isAt(self, 0.5f) != 0) {
        baeyes_open(self);
    }
    if (baanim_isStopped(self) != 0) {
        next_state = BS_STATE_154;
    }
    bs_setState(self, next_state);
}

s32 bskaztorpedo_state168_getScript(s32 idx) {
    return D_808018A4_bskaztorpedo[idx];
}
