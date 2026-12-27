#include "bs/tntswim.h"

extern s32 D_808009B0_bstntswim[];
extern s32 D_808009C0_bstntswim[];
extern s32 D_808009D0_bstntswim[];
extern s32 D_808009E0_bstntswim[];
extern s32 D_808009F0_bstntswim[];


                         /* extern */
                       /* extern */
                            /* extern */
                        /* extern */
                          /* extern */
                           /* extern */
                            /* extern */
s32 main_getFrameCountBits(s32);
                               /* extern */
            /* extern */
                            /* extern */
                     /* extern */
                     /* extern */
                            /* extern */
f32 rand_f();

     /* extern */
               /* extern */
                       /* extern */
                 /* extern */
                            /* extern */
                            /* extern */
                        /* extern */
                        /* extern */


void bstntswim_spawnBubbles(PlayerState* arg0)
{
    f32 sp2C[3];
    s32 sp28;

    if (player_isOverWater(arg0) != 0) {
        if (rand_f() > 0.5f) {
            func_80092C00(arg0, sp2C);
        }
        else {
            func_80092C24(arg0, sp2C);
        }
        sp28 = player_spawnWaterBubbles(arg0, sp2C, 0.0f);
        particleEmitter_setVelocityRange((unkStruct800BA198*)sp28, -0x3C, -0x64, -0x3C, 0x3C, 0, 0x3C);
        particleEmitter_emitN(sp28, 1);
    }
}

void bstntswim_setSpeedFromStick(PlayerState* arg0) {
    f32 sp1C;

    sp1C = bastick_getZonePosition(arg0);
    if (bastick_getZone(arg0) == BS_STICK_ZONE_ID_0) {
        baphysics_set_target_horizontal_velocity(arg0, 0.0f);
        return;
    }
    baphysics_set_target_horizontal_velocity(arg0, ml_mapNormal_f(sp1C, 30.0f, 200.0f));
}

void bstntswim_enter(PlayerState* arg0) {
    _bstnt_enter(arg0);
    if (bs_hasPreviousStateFlags(arg0, 1) == 0) {
        baphysics_set_gravity(arg0, 100.0f);
        baphysics_set_terminal_velocity(arg0, 133.33f);
        player_setCollisionMode(arg0, 3);
    }
}

void bstntswim_exit(PlayerState* arg0) {
    if (bs_hasNextStateFlags(arg0, 1) == 0) {
        baphysics_reset_terminal_velocity(arg0);
        baphysics_reset_gravity(arg0);
        player_setCollisionMode(arg0, 1);
    }
    _bstnt_exit(arg0);
}

void bstntswim_resetPhysics(PlayerState* arg0) {
    baphysics_reset_terminal_and_grav(arg0);
    player_setCollisionMode(arg0, 1);
    _bstnt_exit(arg0);
}

void bstntswim_enterFall(PlayerState* arg0) {
    f32 sp2C;
    f32 temp_f0;

    _bstnt_enter(arg0);
    baphysics_set_gravity(arg0, 0.0f);
    baphysics_set_terminal_velocity(arg0, -399.99f);
    player_setCollisionMode(arg0, 3);
    baphysics_set_velocity_ease_rate(arg0, 2.0f);
    player_exitJiggyDance(arg0);
    sp2C = player_getPeakHeightAboveWater(arg0);
    baanim_playForDuration_loopSmooth(arg0, 0xE7, 6.5f);
    temp_f0 = ml_map_f(sp2C, 40.0f, 1000.0f, -300.0f, -1200.0f);
    arg0->unk16C = temp_f0;
    baphysics_set_vertical_velocity(arg0, temp_f0);
    player_setUpdateTypes(arg0, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_3_BOUNDED, 3, BA_PHYSICS_6_AIRBORNE);
}

void bstntswim_updateFall(PlayerState* arg0) {
    BanjoStateId nextState;
    f32 sp40[3];
    s32 sp3C;
    f32 temp_f12;

    nextState = BS_STATE_0_INVALID;
    player_getCoords(arg0, sp40);
    sp40[1] += 60.0f;
    sp3C = player_spawnWaterBubbles(arg0, sp40, 20.0f);
    particleEmitter_setVelocityRange((unkStruct800BA198*)sp3C, -0x1E, -0x1E, -0x1E, 0x1E, 0x1E, 0x1E);
    particleEmitter_emitN(sp3C, 1);
    temp_f12 = arg0->unk16C;
    if (temp_f12 < 0.0f) {
        arg0->unk16C += ml_max_f(mlAbsF(temp_f12) * 0.1f, 50.0f);
        baphysics_set_vertical_velocity(arg0, arg0->unk16C);
    }
    if (player_isStable(arg0) != 0) {
        nextState = 0x10F;
    }
    if (player_inWater(arg0) == 0) {
        nextState = 0x10C;
    }
    if (baphysics_get_vertical_velocity(arg0) >= 0.0f) {
        nextState = 0x10F;
    }
    _bstnt_updateFlash(arg0);
    bs_setState(arg0, nextState);
}

s32 bstntswim_state111_getScript(s32 arg0) {
    return D_808009B0_bstntswim[arg0];
}

void bstntswim_enterIdle(PlayerState* arg0) {
    bstntswim_enter(arg0);
    baanim_playForDuration_loopSmooth(arg0, 0xE7, 6.5f);
    player_setUpdateTypes(arg0, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_3_BOUNDED, 3, BA_PHYSICS_2_NORMAL);
    yaw_setVelocityBounded(arg0, 500.0f, 5.0f);
    baphysics_set_target_horizontal_velocity(arg0, 0.0f);
}

void bstntswim_updateIdle(PlayerState* arg0) {
    BanjoStateId nextState;
    AnimCtrl* sp28;

    nextState = BS_STATE_0_INVALID;
    sp28 = baanim_getAnimCtrlPtr(arg0);
    if ((main_getFrameCountBits(7) == 0) && (rand_f() < 0.5f)) {
        player_spawnWaterRipple(arg0, 1);
    }
    if ((main_getFrameCountBits(7) == 0) && (rand_f() < 0.5f)) {
        bstntswim_spawnBubbles(arg0);
    }
    if (anctrl_isAt(sp28, 0.01f) != 0) {
        basfx_playRandomPitchAndVolume(arg0, 0x46F, 0.85f, 1.15f, 0x3E80, 0x3E80);
    }
    if (bastick_getZone(arg0) == BS_STICK_ZONE_ID_1) {
        nextState = 0x110;
    }
    if (player_inWater(arg0) == 0) {
        nextState = 0x10C;
    }
    if (_bstnt_canExplode(arg0) != 0) {
        nextState = 0x10E;
    }
    if ((player_atWaterSurface(arg0) != 0) && (bakey_pressed(arg0, BUTTON_A) != 0)) {
        nextState = 0x107;
    }
    _bstnt_updateFlash(arg0);
    bs_setState(arg0, nextState);
}

void bstntswim_state10F_end(PlayerState* arg0)
{
    bstntswim_exit(arg0);
}

s32 bstntswim_state10F_getScript(s32 arg0) {
    return D_808009C0_bstntswim[arg0];
}

void bstntswim_enterPaddle(PlayerState* arg0) {
    bstntswim_enter(arg0);
    baanim_playForDuration_loopSmooth(arg0, 0xE8, 0.8f);
    baanim_setUpdateType(arg0, BAANIM_UPDATE_2_SCALE_HORZ);
    baanim_setDurationRange(arg0, 0.3f, 1.5f);
    baanim_setSpeedDurationRange(arg0, 30.0f, 200.0f, 0.8f, 0.45f);
    yaw_setUpdateType(arg0, YAW_TYPE_3_BOUNDED);
    yaw_setVelocityBounded(arg0, 500.0f, 5.0f);
    yaw_setStickMode(arg0, 1);
    baphysics_set_type(arg0, BA_PHYSICS_2_NORMAL);
}

void bstntswim_updatePaddle(PlayerState* arg0) {
    BanjoStateId nextState;
    AnimCtrl* sp20;

    nextState = BS_STATE_0_INVALID;
    sp20 = baanim_getAnimCtrlPtr(arg0);
    if (anctrl_isAt(sp20, 0.38f) != 0) {
        player_spawnSplash(arg0, 1);
    }
    if (anctrl_isAt(sp20, 0.88f) != 0) {
        player_spawnSplash(arg0, 0);
    }
    if (anctrl_isAt(sp20, 0.2f) != 0) {
        basfx_playRandom(arg0, 0x40C, 0.9f, 1.1f);
    }
    if (anctrl_isAt(sp20, 0.7f) != 0) {
        basfx_playRandom(arg0, 0x40C, 0.9f, 1.1f);
    }
    bstntswim_setSpeedFromStick(arg0);
    if (bastick_getZone(arg0) == BS_STICK_ZONE_ID_0) {
        nextState = 0x10F;
    }
    if (player_inWater(arg0) == 0) {
        nextState = 0x10C;
    }
    if (_bstnt_canExplode(arg0) != 0) {
        nextState = 0x10E;
    }
    if ((player_atWaterSurface(arg0) != 0) && (bakey_pressed(arg0, BUTTON_A) != 0)) {
        nextState = 0x107;
    }
    _bstnt_updateFlash(arg0);
    bs_setState(arg0, nextState);
}

void bstntswim_state110_end(PlayerState* arg0)
{
    bstntswim_exit(arg0);
}

s32 bstntswim_state110_getScript(s32 arg0) {
    return D_808009D0_bstntswim[arg0];
}
void bstntswim_state64_end(PlayerState* arg0)
{
    _bsrest_resetOrientation(arg0);
    bstntswim_exit(arg0);
}

void bstntswim_state64_init(PlayerState* arg0)
{
    bstntswim_enter(arg0);
    _bsrest_startDefault(arg0);
}

void bstntswim_updateRest(PlayerState* arg0) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    if (_bsrest_isReleasedDefault(arg0) != 0) {
        nextState = 0x10F;
    }
    _bstnt_updateFlash(arg0);
    bs_setState(arg0, nextState);
}

s32 bstntswim_state64_getScript(s32 arg0) {
    return D_808009E0_bstntswim[arg0];
}

void bstntswim_startDroneMode(PlayerState* arg0)
{
    bstntswim_enter(arg0);
    _bsdrone_initMode(arg0);
}

void bstntswim_updateDroneMode(PlayerState* arg0)
{
    _bsdrone_updateMode(arg0);
    _bstnt_updateFlash(arg0);
}

void bstntswim_endDroneMode(PlayerState* arg0)
{
    _bsdrone_endMode(arg0);
    bstntswim_exit(arg0);
}

s32 bstntswim_state63_getScript(s32 arg0) {
    return D_808009F0_bstntswim[arg0];
}