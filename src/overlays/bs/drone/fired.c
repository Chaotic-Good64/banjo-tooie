#include "bs/drone/fired.h"

void bsdronefired_restoreBouncePhysics(PlayerState* self)
{
    _babounce_restorePhysics(self);
}

void bsdronefired_startBounce(PlayerState* self) {
    f32 sp34;
    AssetId sp30;
    s32 var_a1;

    _badata_getFiredAnim(self, &sp30, &sp34);
    baanim_playForDuration_loopSmooth(self, sp30, sp34);
    _babounce_start(self, 2);
    yaw_setIdeal(self, yaw_getIdeal(self) + 180.0f);
    yaw_applyIdeal(self);
    switch (player_getTransformation(self))
    {
    default:
        return;
    case TRANSFORM_1_BK:
    case TRANSFORM_A_BANJO:
        var_a1 = 0x420;
        break;
    case TRANSFORM_B_KAZOOIE:
        var_a1 = 0x598;
        break;
    case TRANSFORM_D_MUMBO:
        var_a1 = 0x5A3;
        break;
    }
    basfx_playWithVolume(self, var_a1, _badata_getFiredSoundPitchOffset(self) + 1.0f, 0x6D60);
    return;
}

void bsdronefired_updateInterruptResponse(PlayerState* self)
{
    bainterrupt_handleInterrupt(self);
}

void bsdronefired_updateBounce(PlayerState* self)
{
    if (_babounce_hasLanded(self) != 0)
    {
        bs_setState(self, _badata_entrypoint_24(self));
    }
}
