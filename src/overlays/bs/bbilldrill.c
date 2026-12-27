#include "bs/bbilldrill.h"


extern s32 D_80800AC8_bsbbilldrill;
extern u32 D_80800AB0_bsbbilldrill[3];
extern s32 D_80800B68_bsbbilldrill[];
extern s32 D_80800B10_bsbbilldrill;
extern s32 D_80800B30_bsbbilldrill;
extern s32 D_80800B50_bsbbilldrill;

/* .code */

void bsbbilldrill_resetLightReference(PlayerState* self) {
    self->unk168.word = 0;
}

void bsbbilldrill_updateLight(PlayerState* self) {
    f32 sp24[3];

    if (mapModel_getLightingType() > 0) 
    {
        if (self->unk168.word == 0) {
            self->unk168.word = light_createNew();
            light_setNearFar(self->unk168.word, 80.0f, 350.0f);
            light_setFlags(self->unk168.word, 0xB);
        }
        player_getCoords(self, sp24);
        sp24[1] -= 10.0f;
        light_setPosition(self->unk168.word, sp24);
        light_setColors(self->unk168.word, main_getFrameCountBits(1) + &D_80800AB0_bsbbilldrill);
    }
}

void bsbbilldrill_fadeLight(PlayerState* self) {

    if (self->unk168.word) {
        self->unk168.word = _chlightfader_updateLight(self->unk168.word, 0.6f, 2);
    }
}

void bsbbilldrill_updateYaw(PlayerState* self)
{
    f32 var_f2 = player_getModelPivotYaw(self);
    if (var_f2 == 0)
        var_f2 = 8;

    var_f2 = -var_f2;
    player_setModelYawOffset(self, var_f2);
}

s32 bsbbilldrill_spawnParticles(f32 arg0[3]) {
    func_800BABB8(graphics_getWeatherEmitter(9), arg0, 0, 1.0f, &D_80800AC8_bsbbilldrill);
}

void bsbbilldrill_spawnDust(PlayerState* self) {
    f32 sp24[3];
    f32 sp20;
    s32 sp1C;

    if (rand_f() <= 0.2f) {
        sp20 = 0.15f;
    } else {
        sp20 = 0.09f;
    }
    player_getCoords(self, sp24);
    sp24[1] -= 80.0f;
    sp1C = bsbbilldrill_spawnParticles(sp24);
    particleEmitter_setStartSizeRange(sp1C, sp20, sp20);
    particleEmitter_setAlphaRange(sp1C, sp20, sp20);
    particleEmitter_emitN(sp1C, 2);
}

void bsbbilldrill_spawnSmoke(PlayerState* arg0) {
    f32 sp1C[3];

    player_getCoords(arg0, sp1C);
    sp1C[1] -= 80.0f;
    particleEmitter_emitN(_fxdlsmoke_spawnAtPosition(sp1C), 1);
}

void bsbbilldrill_updateWalk(PlayerState* self) {
    _bswalk_entrypoint_1(self);
    baphysics_set_target_horizontal_velocity(self, baphysics_get_target_horizontal_velocity(self) * 0.1f);
}

void bsbbilldrill_setState(PlayerState* self, s32 arg1) {
    f32 sp34[3];

    self->unk15C.bytes[0] = arg1;
    switch (arg1) {
        case 1:
            self->unk16C = yaw_get(self);
            self->unk170 = 0;
            player_setModelPoseScale(self, 0);
            _batimer_set(self, 0, 0.3f);
            
            self->unk164.bytes[0] = (bs_getDragonKazooieState() != 0) ? basfx_playSoundListAtPlayer(self, 0, &D_80800B30_bsbbilldrill) : basfx_playSoundListAtPlayer(self, 0, &D_80800B10_bsbbilldrill);
            self->unk15C.bytes[1] = 0;
            return;
        case 2:
            self->unk170 = 1500.0f;
            player_setModelPoseScale(self, 1.0f);
            _batimer_set(self, 0, 0.15f);
            return;
        case 3:
            basfx_playWithVolume(self, 0x442F, 1.2f, 0x7530);
            baphysics_set_terminal_velocity(self, -5000.0f);
            baphysics_set_gravity(self, -20000.0f);
            baphysics_set_vertical_velocity(self, 2300.0f);
            baphysics_set_target_horizontal_velocity(self, 0.0f);
            player_setHitSphereHeightOffset(self, 1, -100.0f);
            return;
        case 4:
            ml_vec3f_assign_value(sp34, 0, 80.0f - player_getHeightAboveFloor(self), 0);
            player_setPendingDisplacement(self, sp34);
            _badust_emitBurstDust(self, -player_getHeightAboveFloor(self));
            baflag_set(self, 0x26);
            baphysics_set_gravity(self, 0.0f);
            baphysics_set_velocity(self, NULL);
            _batimer_set(self, 0, 0.8f);
            _bamotor_playEnvelope(self, 1.0f, 0.7f, 0.01f, 0.1f, 0.70f, 0.4f);
            _bashake_playCameraAtPlayer(self, 3, 2);
            self->unk160.bytes[0] = basfx_playSoundListAtPlayer(self, 0, &D_80800B50_bsbbilldrill);
            basfx_play(self, 0x40D, 1.0f);
            return;
        case 5:
            player_setHitSphereHeightOffset(self, 1, 0.0f);
            baflag_clear(self, 0x22);
            player_setModelYaw(self, yaw_get(self));
            baphysics_set_vertical_velocity(self, 730.0f);
            baphysics_set_gravity(self, -2400.0f);
            baanim_setEndAndDuration(self, 0.7299f, 2.1f);
            bsbbilldrill_fadeLight(self);
            /* fallthrough */
        default:
            return;
    }
}

void bsbbilldrill_updateSpin(PlayerState* self) {
    self->unk16C += (self->unk170 * time_getDelta());
    player_setModelYaw(self, self->unk16C);
}

void bsbbilldrill_end(PlayerState* self) {
    player_setModelMode(self, 1);
    player_setModelYawOffset(self, 0);
    player_setModelPoseScale(self, 1.0f);
    baphysics_reset_gravity(self);
    baphysics_reset_terminal_velocity(self);
    func_800A0CF4(self, 0);
    baflag_clear(self, 0x22);
    baflag_clear(self, 0x26);
    player_restoreHitSpheres(self);
    bsbbilldrill_fadeLight(self);
}

void bsbbilldrill_init(PlayerState* arg0) {
    AnimCtrl* temp_v0;

    temp_v0 = baanim_getAnimCtrlPtr(arg0);
    anctrl_reset(temp_v0);
    anctrl_setSmoothTransition(temp_v0, 0);
    anctrl_setIndex(temp_v0, 0x61);
    anctrl_setDuration(temp_v0, 1.02f);
    anctrl_setStart(temp_v0, 0.3637f);
    anctrl_setSubrange(temp_v0, 0.0f, 0.4546f);
    anctrl_setPlaybackType(temp_v0, 1);
    anctrl_start(temp_v0);
    player_setUpdateTypes(arg0, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_6_AIRBORNE);
    baphysics_set_gravity(arg0, 0.0f);
    baphysics_set_target_horizontal_velocity(arg0, 0.0f);
    func_800A0CF4(arg0, 1);
    baflag_clear(arg0, 0x22);
    baflag_clear(arg0, 0x26);
    player_setModelMode(arg0, 3);
    player_saveHitSpheres(arg0);
    arg0->unk164.bytes[0] = 0;
    arg0->unk160.bytes[0] = 0;
    arg0->unk15C.bytes[0] = 0;
    bsbbilldrill_setState(arg0, 1);
    bsbbilldrill_resetLightReference(arg0);
}

void bsbbilldrill_update(PlayerState* self) {
    BanjoStateId nextState;
    f32 sp40;
    f32 sp34[3];
    s32 sp30;
    f32 temp_f0;

    nextState = BS_STATE_0_INVALID;
    switch (self->unk15C.bytes[0]) 
    {
        case 1:
            bsbbilldrill_updateWalk(self);
            temp_f0 = _batimer_get(self, 0);
            sp40 = temp_f0;
            self->unk170 = ml_map_f(temp_f0, 0, 0.3f, 1500.0f, 50.0f);
            bsbbilldrill_updateSpin(self);
            player_setModelPoseScale(self, ml_map_f(sp40, 0.0f, 0.3f, 1.0f, 0.0f));
            if (_batimer_decrement(self, 0) != 0) {
                bsbbilldrill_setState(self, 2);
            }
            break;
        case 2:
            bsbbilldrill_updateWalk(self);
            bsbbilldrill_updateSpin(self);
            if (_batimer_decrement(self, 0) != 0) {
                bsbbilldrill_setState(self, 3);
            }
            break;
        case 3:
            player_getMovementDelta(self, sp34);
            if (mlAbsF(sp34[1]) < 1.0f) 
            {
                self->unk15C.bytes[1] += 1;
            } 
            else 
            {
                self->unk15C.bytes[1] = 0;
            }
            bsbbilldrill_updateSpin(self);
            if (baphysics_get_vertical_velocity(self) < 0) 
            {
                baflag_set(self, 0x22);
            }
            if (player_inWater(self) != 0) 
            {
                nextState = BS_STATE_4C_LANDING_IN_WATER;
            } 
            else if ((player_isAboutToLand(self, 0x50) != 0) || ((s32) self->unk15C.bytes[1] >= 4)) 
            {
                if (player_getCurrentFallResponse(self, &sp30) != 0)
                {
                    nextState = BS_STATE_72_HARD_LANDING;
                } 
                else 
                {
                    bsbbilldrill_setState(self, 4);
                }
            }
            break;
        case 4:
            baflag_clear(self, 0x26);
            bsbbilldrill_updateSpin(self);
            bsbbilldrill_spawnSmoke(self);
            bsbbilldrill_updateYaw(self);
            bsbbilldrill_spawnDust(self);
            bsbbilldrill_updateLight(self);
            if (_batimer_decrement(self, 0) != 0) {
                bsbbilldrill_setState(self, 5);
            }
            break;
        case 5:
            _bswalk_entrypoint_1(self);
            if (player_inWater(self) != 0) {
                nextState = BS_STATE_4C_LANDING_IN_WATER;
            }
            if (player_isStable(self) != 0) {
                baanim_setEndAndDuration(self, 1.0f, 1.9f);
                nextState = BS_STATE_20_LANDING;
            }
            break;
    }
    bs_setState(self, nextState);
}

s32 bsbbilldrill_entrypoint_3(s32 arg0) {
    return D_80800B68_bsbbilldrill[arg0];
}
