#include "bs/breegullbash.h"

extern s32 D_80800560_bsbreegullbash[];

void bsbreegullbash_spawnDust(PlayerState* self, f32 arg1, f32 arg2, f32 arg3) {
    f32 sp2C[3];
    f32 sp20[3];

    arg2 *= 0.51f;
    _babackpack_getRefPoint(self, sp20, 2);
    sp20[1] -= 20.0f;
    ml_getHorizontalOffsetByYaw(sp2C, arg1, arg2);
    sp2C[1] = arg3;
    _badust_emitParticle(self, sp20, sp2C, 0.1f, 0.8f, 0.7f);
}

void bsbreegullbash_spawnDustRing(PlayerState* self)
{
    f32 var_f20;
    var_f20 = 0.0f;
    while (var_f20 < 359.0f)
    {
        bsbreegullbash_spawnDust(self, var_f20, 730.0f, 100.0f);
        var_f20 += 60.0f;
    }
    var_f20 = 0.0f;
    while (var_f20 < 359.0f)
    {
        bsbreegullbash_spawnDust(self, ml_normalizeAngle_f(var_f20 + 30.0f), 430.0f, 40.0f);
        var_f20 += 60.0f;
    }
}

void bsbreegullbash_setBackpackAttack(PlayerState* self)
{
    _babackpack_set_state(self, 0x7);
}

void bsbreegullbash_resetBackpack(PlayerState* self)
{
    if (_babackpack_get_state(self) != 1)
    {
        _babackpack_set_state(self, 1);
        player_setHitSpherePositionCallback(self, 2, NULL);
        player_setHitSphereRadius(self, 2, 0.0f);
    }
}

void bsbreegullbash_exit(PlayerState* self) {
    player_restoreHitSpheres(self);
    bsbreegullbash_resetBackpack(self);
    baflag_clear(self, 0x3E);
}

void bsbreegullbash_enter(PlayerState* self) {
    baanim_playForDuration_onceSmooth(self, 0x20, 1.75f);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_6_AIRBORNE);
    baphysics_set_target_yaw(self, yaw_getIdeal(self));
    player_saveHitSpheres(self);
    player_setHitSpherePositionCallback(self, 2, NULL);
    player_setHitSphereRadius(self, 2, 0.0f);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
}

void bsbreegullbash_update(PlayerState* self) {
    enum bs_state_e sp2C;

    sp2C = BS_STATE_0_INVALID;
    if ((baanim_isAt(self, 0.22f) != 0) && (_babackpack_get_state(self) == 7)) {
        baflag_set(self, 0x3E);
        player_setHitSphereRadius(self, 2, 60.0f);
        player_setHitSpherePositionCallback(self, 2, _babackpack_getRefPoint);
        player_setHitSphereModelPoint(self, 2, 2);
    }
    if (baanim_isAt(self, 0.1188f) != 0) {
        bsbreegullbash_setBackpackAttack(self);
    }
    if (baanim_isAt(self, 0.21f) != 0) {
        basfx_playSecondRandomPitchAndVolume(self, 0x4595, 1.0f, 1.1f, 0x55F0, 0x55F0);
    }
    if (baanim_isAt(self, 0.36f) != 0) {
        basfx_playWorldSound(self, 0x416, 1.0f, 0x55F0);
    }
    if (baanim_isAt(self, 0.37f) != 0) {
        basfx_playSecondRandomPitchAndVolume(self, 0x4596, 1.0f, 1.1f, 0x7FFF, 0x7FFF);
    }
    if (baanim_isAt(self, 0.6714f) != 0) {
        basfx_playWithVolume(self, 0x3EA, 1.0f, 0x55F0);
    }
    if (baanim_isAt(self, 0.335f) != 0) {
        _bashake_playAtPlayer(self, 3, 2);
        player_setHitSphereRadius(self, 2, 180.0f);
        bsbreegullbash_spawnDustRing(self);
    }
    if (baanim_isAt(self, 0.38f) != 0) {
        player_setHitSphereRadius(self, 2, 0.0f);
        baflag_clear(self, 0x3E);
    }
    if (baanim_isAt(self, 0.8911f) != 0) {
        bsbreegullbash_resetBackpack(self);
    }
    if (baanim_isStopped(self) != 0) {
        sp2C = BS_STATE_1_IDLE;
    }
    if (player_inWater(self) != 0) {
        sp2C = BS_STATE_4C_LANDING_IN_WATER;
    }
    bs_setState(self, sp2C);
}

s32 bsbreegullbash_getScript(s32 arg0) {
    return D_80800560_bsbreegullbash[arg0];
}
