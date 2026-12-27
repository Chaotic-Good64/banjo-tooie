#include "bs/sub.h"

void bssub_spawnEffects(PlayerState*);

void bssub_state12E_end(PlayerState* self);
void bssub_state12E_init(PlayerState* self);
void bssub_state12E_update(PlayerState* self);
void bssub_handleInterrupt(PlayerState* self);
void bssub_state130_end(PlayerState* self);
void bssub_state130_init(PlayerState* self);
void bssub_state130_update(PlayerState* self);
void bssub_state12C_end(PlayerState* self);
void bssub_state12C_init(PlayerState* self);
void bssub_state12C_update(PlayerState* self);
void bssub_updateActionInterrupt(PlayerState* self);
void bssub_state12D_end(PlayerState* self);
void bssub_state12D_init(PlayerState* self);
void bssub_state12D_update(PlayerState* self);
void bssub_state83_end(PlayerState* self);
void bssub_state83_init(PlayerState* self);
void bssub_state83_update(PlayerState* self);
void bssub_state46_end(PlayerState* self);
void bssub_state46_init(PlayerState* self);
void bssub_state46_update(PlayerState* self);
void bssub_state12F_end(PlayerState* self);
void bssub_state12F_init(PlayerState* self);
void bssub_state12F_update(PlayerState* self);
void bssub_state131_end(PlayerState* self);
void bssub_state131_init(PlayerState* self);
void bssub_state131_update(PlayerState* self);

s32 D_808016E0_bssub[19] = {
    0x001D09DC, 0x000A0000, 0x00000000, 0x00000000, 0x0000002C, 0xFFB00032, 0xFFB00050, 0x00320050,
    0x00150014, 0x00660020, 0xF0F0F050, 0x00220033, 0x006600CC, 0x01330016, 0x10000018, 0x00000006,
    0x00000000, 0x002B0099, 0x00B30000,
};

s32 D_8080172C_bssub[7] = { 0x00160002, 0x00150000, 0x00B3001E, 0x001E001E, 0x00040099, 0x00070005, 0x00000000 };

s32 D_80801748_bssub[11] = {
    0x00260096, 0x00960000, 0x00FA00FA, 0x0000002E, 0xFFA80000, 0x00960058, 0x016700FA, 0x001BFF38,
    0xFF9C002B, 0x02B302B3, 0x00000000,
};

s32 D_80801774_bssub[11] = {
    0x00260190, 0x00C80000, 0x038401F4, 0x0000002E, 0xFFA40000, 0x0258FFD8, 0x01670320, 0x001BFA24,
    0xFA88002B, 0x02660266, 0x00000000,
};

s32 D_808017A0_bssub[11] = {
    0x001D09D6, 0x00150000, 0x004C0016, 0x1000001E, 0x001E001E, 0x00190000, 0x00000022, 0x01000100,
    0x04000400, 0x002B0080, 0x00800000,
};

s32 D_808017CC_bssub[29] = {
    0x000C0023, 0x002B0200, 0x0280002D, 0x00140028, 0x00220014, 0x001E0023, 0x0030041A, 0x000C002D,
    0x002B0180, 0x0200002D, 0x00320046, 0x00220021, 0x0026002E, 0x003A061A, 0x000C0037, 0x002B0100,
    0x0180002D, 0x00460050, 0x00220028, 0x00350040, 0x004C071A, 0x000C003C, 0x002D0050, 0x005A002B,
    0x00800100, 0x0022003D, 0x0040004A, 0x0059081A, 0x00000000,
};

s32 D_80801840_bssub[20] = {
    1, 0x711, 1, 0x712, 1, 0x713, 3, 0x714,
    4, 0x715, 2, 0x716, 1, 0x717, 1, 0x718,
    1, 0x719, 1, 0x963,
};

BsScript D_80801890_bssub[4] = { bssub_state12E_end, bssub_state12E_init, bssub_state12E_update, bssub_handleInterrupt };
BsScript D_808018A0_bssub[4] = { bssub_state130_end, bssub_state130_init, bssub_state130_update, _bsdrone_updateOptional };
BsScript D_808018B0_bssub[4] = { bssub_state12C_end, bssub_state12C_init, bssub_state12C_update, bssub_updateActionInterrupt };
BsScript D_808018C0_bssub[4] = { bssub_state12D_end, bssub_state12D_init, bssub_state12D_update, bssub_updateActionInterrupt };
BsScript D_808018D0_bssub[4] = { bssub_state83_end, bssub_state83_init, bssub_state83_update, bssub_updateActionInterrupt };
BsScript D_808018E0_bssub[4] = { bssub_state46_end, bssub_state46_init, bssub_state46_update, bssub_updateActionInterrupt };
BsScript D_808018F0_bssub[4] = { bssub_state12F_end, bssub_state12F_init, bssub_state12F_update, bssub_updateActionInterrupt };
BsScript D_80801900_bssub[4] = { bssub_state131_end, bssub_state131_init, bssub_state131_update, bssub_updateActionInterrupt };

void bssub_setMovementTypes(PlayerState* self) {
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_3_BOUNDED, 3, 0xF);
}

f32 bssub_scaleHorizontalSpeed(f32 self, f32 arg1) {
    return arg1 * 300.0f;
}

f32 bssub_scaleVerticalSpeed(f32 self, f32 arg1) {
    return -arg1 * 428.57144f;
}

void bssub_updateActionInterrupt(PlayerState* self) {

    switch (bs_getInterruptType(self))
    {

    case 0x85:
        _basub_setTorpedoBurstUpgrade(self, bainterrupt_getValue(self));
        break;

    case 0x2D:
        bainterrupt_setPositionFromSource(self, 3);
        bs_setInterruptResponse(self, 2);
        bs_setState(self, 0x46);
        break;
    default:
        bainterrupt_applyDefaultReaction(self);
        break;
    }
}

void bssub_updateTurnRates(PlayerState* self) {
    f32 var_f22;
    f32 sp48;
    f32 temp_f0;
    f32 temp_f20;

    temp_f20 = ml_map_f(baphysics_get_velocity(self), 0.0f, 225.0f, 0.0f, 1.0f);
    if (player_inWater(self) != 0)
    {
        var_f22 = ml_mapNormal_f(temp_f20, 50.0f, 150.0f);
        sp48 = ml_mapNormal_f(temp_f20, 0.5f, 2.0f);
        baroll_setAngularVelocity(self, ml_mapNormal_f(temp_f20, 40.0f, 150.0f), ml_mapNormal_f(temp_f20, 0.6f, 3.0f));
        yaw_setVelocityBounded(self, 250.0f, 20.0f);
    }
    else
    {
        var_f22 = 250.0f;
        sp48 = 2.8f;
        baroll_setAngularVelocity(self, 250, 2.8f);
        yaw_setVelocityBounded(self, 300.0f, 3.0f);
    }
    temp_f0 = _bafpctrl_getZoomTurnScale(self);
    var_f22 *= ml_map_f(temp_f0, 0.1f, 1.0f, SQ(temp_f0), 1.0f);
    bapitch_setAngularVelocity(self, var_f22, sp48);
}

void bssub_updateMovement(PlayerState* self) {
    f32 change;
    s32 pad;
    f32 maxSpeed;
    f32 rate;
    f32 delta;
    s32 inWater;
    f32 position[3];
    s32 emitter;
    f32 pitch;
    f32 value;
    f32 idealYaw;

    maxSpeed = player_getSpeedModifier(self) * 90.0f;
    delta = time_getDelta();
    inWater = player_inWater(self);
    if (inWater) {
        baphysics_set_gravity(self, 0.0f);
        baphysics_set_terminal_velocity(self, -4000.0f);
        _bamovethrust_setVelocityRetention(self, 0.9f);
        _bamovethrust_setThrustSpeed(self, self->unk16C);
    } else {
        baphysics_set_gravity(self, -1800.0f);
        baphysics_set_terminal_velocity(self, -4000.0f);
        _bamovethrust_setVelocityRetention(self, 0.95f);
        _bamovethrust_setThrustSpeed(self, self->unk16C * 0.25f);
    }
    if (bakey_held(self, BUTTON_A) || _basub_entrypoint_2(self) != 0.0f) {
        change = bssub_scaleHorizontalSpeed(self->unk16C, delta);
    } else {
        change = bssub_scaleVerticalSpeed(self->unk16C, delta);
    }
    if (_basub_entrypoint_2(self) != 0.0f) {
        self->unk16C = ml_clamp_f(self->unk16C + change, 0.0f, _basub_entrypoint_2(self));
    } else {
        self->unk16C = ml_clamp_f(self->unk16C + change, 0, maxSpeed);
    }
    _basub_setModelSpinSpeed(self, ml_map_f(self->unk16C, 0.0f, maxSpeed, 200.0f, 1350.0f));
    rate = ml_map_f(self->unk16C, 0.0f, maxSpeed, 0.8f, 1.1f);
    idealYaw = yaw_getIdeal(self);
    value = ml_balancedNormalizeAngle_diff_f(idealYaw, yaw_get(self));
    value = mlAbsF(value) / delta;
    rate += ml_map_f(value, 0.0f, 128.0f, 0.0f, -0.12f);
    if (!inWater) {
        rate += 0.7f;
    }
    _basub_setEnginePitch(self, rate);
    pitch = bapitch_getIdeal(self);
    if (pitch > 180.0f) {
        pitch -= 360.0f;
    }
    _basub_entrypoint_12(self, ml_mapRangeAbs_f(pitch, 0.0f, 85.0f, 0.0f, 60.0f));
    if (inWater) {
        if (_basub_entrypoint_2(self) != 0.0f) {
            player_spawnSwimBubbles(self, 60.0f, 1);
        } else {
            value = rand_fBounded(1.0f, 3.0f);
            player_spawnSwimBubbles(self, ml_map_f(self->unk16C, 0.0f, maxSpeed, value, 40.0f), 0);
        }
    } else if (self->unk16C > 0.0f && player_isStable(self)) {
        player_getCoords(self, position);
        emitter = graphics_getWeatherEmitter(8);
        func_800BABB8(emitter, position, NULL, 1.0f, D_808016E0_bssub);
        particleEmitter_setRotation(emitter, 0, 0, rand_fBounded(0.0f, 359.0f));
        particleEmitter_emitN(emitter, 1);
    }
    bssub_updateTurnRates(self);
}

void bssub_updateYaw(PlayerState* self) {
    f32 sp3C;
    s32 pad[2];
    f32 sp30;
    f32 sp2C;
    f32 temp_f0;
    f32 var_f2;

    sp2C = bastick_getX(self);
    sp30 = time_getDelta();
    temp_f0 = ml_map_f(baphysics_get_velocity(self), 0.0f, 225.0f, 11.25f, 45.0f);
    baroll_setIdeal(self, ml_map_f(sp2C, -1.0f, 1.0f, -temp_f0, temp_f0));
    if (player_inWater(self) != 0)
    {
        var_f2 = ml_map_f(baphysics_get_velocity(self), 0.0f, 225.0f, 42.666668f, 128.0f);
    }
    else
    {
        var_f2 = 300.0f;
    }
    sp3C = ml_map_f(sp2C, -1.0f, 1.0f, var_f2, -var_f2) * sp30;
    sp3C *= _bafpctrl_getZoomTurnScale(self);
    yaw_setIdeal(self, yaw_getIdeal(self) + sp3C);
}

void bssub_updatePitch(PlayerState* self) {
    s32 pad;

    f32 sp28;
    f32 sp24;
    f32 temp_f0;
    if (player_inWater(self) != 0) {
        sp28 = 275.0f;
        sp24 = 85.0f;
    }
    else {
        sp28 = 325.0f;
        sp24 = 30.0f;
    }
    temp_f0 = bastick_getY(self);
    if (temp_f0 < 0.0f) {
        bapitch_setIdeal(self, ml_map_f(temp_f0, -1.0f, 0.0f, sp28, 360.0f));
        return;
    }
    bapitch_setIdeal(self, ml_map_f(temp_f0, 0.0f, 1.0f, 0.0f, sp24));
}

void bssub_updateActions(PlayerState* self) {
    if (bakey_pressed(self, BUTTON_L) != 0) {
        _basub_signalTorpedoes(self);
    }
    if (bakey_pressed(self, BUTTON_Z) != 0) {
        _basub_queueTorpedoRequest(self, baphysics_get_velocity(self));
    }
    if (bakey_pressed(self, BUTTON_B) != 0) {
        if (map_hasSectionFlag(0x40) != 0) {
            _basub_entrypoint_3(self, 160, 1.0f);
            return;
        }
        _basub_startTorpedo(self);
    }
}

void bssub_exit(PlayerState* self) {
    if (bs_matchesNextStateType(self, BS_STATETYPE_F_SUB) == 0) {
        player_setFlag(self, 1, 0);
        player_setCollisionMode(self, 1);
        baphysics_reset_terminal_and_grav(self);
        bapitch_setIdeal(self, 0.0f);
        baroll_setIdeal(self, 0.0f);
        bapitch_resetAngularVelocity(self);
        baroll_resetAngularVelocity(self);
        bastick_resetZones(self);
        player_resetBodySize(self);
        player_setGoliathCollisionMask(self, 0);
        player_setModelOffsetY(self, 0.0f);
        _basub_end(self);
        player_setWaterBubbleState(self, 1);
        _bafpctrl_setFirstPersonState(self, 0);
        player_restoreHitSpheres(self);
        func_80092864(self, 1.0f);
    }
}

void bssub_enter(PlayerState* self)
{
    if (bs_matchesPreviousStateType(self, BS_STATETYPE_F_SUB) == 0)
    {
        _basub_init(self);
        self->unk16C = 0.0f;
        self->unk170 = 0.0f;
        baphysics_set_gravity(self, 0);
        baphysics_set_terminal_velocity(self, -399.99f);
        player_setCollisionMode(self, 9);
        player_setGoliathCollisionMask(self, 1);
        baphysics_set_velocity_ease_rate(self, 2.0f);
        bastick_setZoneMax(self, 0, 0.12f);
        bastick_setZoneMax(self, 1, 1.0f);
        player_setBodySize(self, 90.0f, 70.0f);
        player_saveHitSpheres(self);
        player_setHitSphereRadius(self, 0, 70.0f);
        player_setHitSphereRadius(self, 1, 0.0f);
        player_setHitSphereRadius(self, 2, 0.0f);
        player_setModelOffsetY(self, 55.0f);
        player_setWaterBubbleState(self, 4);
        bssub_updateTurnRates(self);
        _bafpctrl_setFirstPersonState(self, 1);
        player_setFlag(self, 1, 1);
        func_80092864(self, 2.0f);
    }
}

void bssub_updateModel(PlayerState* self)
{
    _basub_updateModel(self);
}

void bssub_endSpin(PlayerState* self)
{
    _baspin_end(self);
}

void bssub_startSpin(PlayerState* self)
{
    baanim_playForDuration_loopSmooth(self, 0x12E, 6.0f);
    bssub_setMovementTypes(self);
    _bamovethrust_setThrustSpeed(self, 0.0f);
    _bamovethrust_setVelocityRetention(self, 0.9f);
    _basub_setEnginePitch(self, 0.6f);
    _basub_setModelSpinSpeed(self, 1.0f);
    _baspin_start(self, 0x130, 1.8f, 3, 1);
    _batimer_set(self, 9, 1.8f);
    soundEffect_play(0x19);
}

void bssub_updateSpin(PlayerState* self) {
    _baspin_update(self);
    if (_batimer_decrement(self, 9) != 0) {
        event_sendToActorsOfType(0x2C4, 0x71, self->unk184);
    }
}

void bssub_state12E_end(PlayerState* self) {
    if (self->unk15C.word != 0) {
        bssub_endSpin(self);
    }
    else {
        _basudie_clearDeathCamera(self);
    }
    bssub_exit(self);
}

typedef struct {
    s32 unk0;
    s32 unk4;
} Struct_bssub_80801840;

void bssub_spawnEffects(PlayerState *self) {
    s32 emitters[10];
    f32 position[3];
    s32 i;

    basfx_playWorldSound(self, 0x413, 1, 0x7FFF);
    basfx_playStateSoundSequence(self);
    player_getCoords(self, position);
    particleEmitter_spawnFromCommands(position, NULL, 1.0f, 1, D_808017A0_bssub);
    for (i = 0; i < 10; i++) {
        emitters[i] = func_800B53A4(((Struct_bssub_80801840 *)D_80801840_bssub)[i].unk0);
        func_800BA670((unkStruct800BA198 *)emitters[i], ((Struct_bssub_80801840 *)D_80801840_bssub)[i].unk4);
        emitters[i] = func_800BABB8(emitters[i], position, position, 1.0f, D_8080172C_bssub);
    }
    if (player_inWater(self)) {
        func_800BABB8(_fxairbub_spawnBubbles(position, 100.0f, player_getWaterHeight(self), 1.0f), position, position, 1.0f, D_808017CC_bssub);
        for (i = 0; i < 10; i++) {
            emitters[i] = func_800BABB8(emitters[i], position, position, 1.0f, D_80801748_bssub);
        }
    } else {
        for (i = 0; i < 10; i++) {
            emitters[i] = func_800BABB8(emitters[i], position, position, 1.0f, D_80801774_bssub);
        }
    }
    for (i = 0; i < 10; i++) {
        particleEmitter_emitN(emitters[i], ((Struct_bssub_80801840 *)D_80801840_bssub)[i].unk0);
    }
}

void bssub_state12E_init(PlayerState* self)
{
    bssub_enter(self);
    self->unk15C.word = map_hasSectionFlag(0x40);
    if (self->unk15C.word != 0)
    {
        bssub_startSpin(self);
        return;
    }
    _bafpctrl_forceExitFirstPerson(self);
    _basudie_startExplosiveDeath(self, 30.0f);
    bssub_spawnEffects(self);
}

void bssub_state12E_update(PlayerState* self)
{
    bssub_updateModel(self);
    if (self->unk15C.word != 0)
    {
        bssub_updateSpin(self);
        return;
    }
    _basudie_updateExplosiveDeath(self);
}

void bssub_handleInterrupt(PlayerState* self)
{
    if (bs_getInterruptType(self) == 0x83)
    {
        player_setDamageTimer(self, bainterrupt_getFloatValue(self));
        player_setModelDrawEnabled(self, 1);
        bs_setState(self, 0x131);
        bs_setInterruptResponse(self, 2);
        return;
    }
    _basudie_respondToInterrupt(self);
}

s32 bssub_state12E_getScript(s32 arg0) {
    return D_80801890_bssub[arg0];
}

void bssub_state130_end(PlayerState* self)
{
    _bsdrone_endMode(self);
    bssub_exit(self);
}

void bssub_state130_init(PlayerState* self)
{
    bssub_enter(self);
    _bsdrone_initMode(self);
}

void bssub_state130_update(PlayerState* self)
{
    bssub_updateModel(self);
    bssub_updateMovement(self);
    _bsdrone_updateMode(self);
}

s32 bssub_state130_getScript(s32 arg0) {
    return D_808018A0_bssub[arg0];
}

void bssub_state12C_end(PlayerState* self)
{
    bablink_stop(self);
    bssub_exit(self);
}

void bssub_updateAnimation(PlayerState* self) {
    AnimCtrl* sp2C;
    AssetId sp28;

    sp2C = baanim_getAnimCtrlPtr(self);
    sp28 = anctrl_getIndex(sp2C);
    baanim_setUpdateType(self, BAANIM_UPDATE_2_SCALE_HORZ);
    if (baphysics_get_velocity(self) < 300.0f)
    {
        if (sp28 != 0x12E)
        {
            baanim_playForDuration_loopSmooth(self, 0x12E, 6.0f);
            anctrl_setTransitionDuration(sp2C, 0.4f);
        }
        baanim_setSpeedDurationRange(self, 0.0f, 900.0f, 6.0f, 6.0f);
        return;
    }
    if (sp28 != 0x12F)
    {
        baanim_playForDuration_loopSmooth(self, 0x12F, 0.45f);
        anctrl_setTransitionDuration(sp2C, 0.4f);
    }
    baanim_setSpeedDurationRange(self, 0.0f, 900.0f, 1.5f, 0.45f);
}

void bssub_state12C_init(PlayerState* self)
{
    bssub_enter(self);
    bssub_updateAnimation(self);
    baanim_setDurationRange(self, 0.3f, 10.0f);
    baanim_setDurationScale(self, 1.0f);
    bablink_startDefaultSequence(self);
}

void bssub_state12C_update(PlayerState* self)
{
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    bssub_updateModel(self);
    bssub_updateAnimation(self);
    bssub_updateYaw(self);
    bssub_updatePitch(self);
    bssub_updateMovement(self);
    bssub_updateActions(self);
    if (self->unk16C == 0.0f) {
        nextState = 0x131;
    }
    bs_setState(self, nextState);
}

s32 bssub_state12C_getScript(s32 arg0) {
    return D_808018B0_bssub[arg0];
}

void bssub_state12D_end(PlayerState* self)
{
    _baspin_end(self);
    bssub_exit(self);
}

void bssub_state12D_init(PlayerState* self) {
    bssub_enter(self);
    _baspin_start(self, 0x130, 1.8f, 3, 1);
}

void bssub_state12D_update(PlayerState* self) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    bssub_updateModel(self);
    player_spawnSwimBubbles(self, 40.0f, 0);
    if (_baspin_update(self) == 2) {
        nextState = 0x131;
    }
    bs_setState(self, nextState);
}

s32 bssub_state12D_getScript(s32 arg0) {
    return D_808018C0_bssub[arg0];
}

void bssub_state83_end(PlayerState* self)
{
    _baspin_end(self);
    bssub_exit(self);
}

void bssub_state83_init(PlayerState* self) {
    bssub_enter(self);
    _baspin_start(self, 0x130, 1.8f, 3, 1);
}

void bssub_state83_update(PlayerState* self) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    bssub_updateModel(self);
    player_spawnSwimBubbles(self, 40.0f, 0);
    if (_baspin_update(self) == 2) {
        nextState = 0x131;
    }
    bs_setState(self, nextState);
}

s32 bssub_state83_getScript(s32 arg0) {
    return D_808018D0_bssub[arg0];
}

void bssub_state46_end(PlayerState* self)
{
    _babounce_restorePhysics(self);
    bssub_exit(self);
}

void bssub_state46_init(PlayerState* self) {
    bssub_enter(self);
    _babounce_start(self, 2);
    _babounce_startAnimation(self, 0x12E, 6.0f);
}

void bssub_state46_update(PlayerState* self) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    bssub_updateModel(self);
    player_spawnSwimBubbles(self, 40.0f, 0);
    if (_babounce_updateAnimation(self) != 0) {
        nextState = 0x131;
    }
    bs_setState(self, nextState);
}

s32 bssub_state46_getScript(s32 arg0) {
    return D_808018E0_bssub[arg0];
}

void bssub_state12F_end(PlayerState* self)
{
    _bsrest_resetOrientation(self);
    bssub_exit(self);
}
void bssub_state12F_init(PlayerState* self) {
    bssub_enter(self);
    bapitch_setIdeal(self, 0.0f);
    _bsrest_startDefault(self);
    baphysics_set_target_velocity(self, NULL);
    baphysics_set_velocity(self, NULL);
    self->unk16C = 0.0f;
}

void bssub_state12F_update(PlayerState* self) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    bssub_updateModel(self);
    if (_bsrest_isReleasedDefault(self) != 0) {
        nextState = _badata_entrypoint_34(self);
    }
    bs_setState(self, nextState);
}

s32 bssub_state12F_getScript(s32 arg0) {
    return D_808018F0_bssub[arg0];
}

void bssub_state131_end(PlayerState* self)
{
    bablink_stop(self);
    bssub_exit(self);
}

void bssub_state131_init(PlayerState* self) {
    AnimCtrl* sp24;

    sp24 = baanim_getAnimCtrlPtr(self);
    bssub_enter(self);
    if (anctrl_getIndex(sp24) == 0x12E) {
        anctrl_setDuration(sp24, 6.0f);
    }
    else {
        baanim_playForDuration_loopSmooth(self, 0x12E, 6.0f);
    }
    bablink_startDefaultSequence(self);
    bssub_setMovementTypes(self);
}

void bssub_state131_update(PlayerState* self) {
    BanjoStateId sp24;

    sp24 = BS_STATE_0_INVALID;
    bssub_updateModel(self);
    bssub_updateYaw(self);
    bssub_updatePitch(self);
    bssub_updateMovement(self);
    bssub_updateActions(self);
    if (self->unk16C != 0.0f) {
        sp24 = 0x12C;
    }
    bs_setState(self, sp24);
}

s32 bssub_state131_getScript(s32 arg0) {
    return D_80801900_bssub[arg0];
}
