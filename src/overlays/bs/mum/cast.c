#include "bs/mum/cast.h"

void bsmumcast_setPhase(PlayerState* self, s32 arg1)
{
    self->unk15C.word = arg1;
    switch (arg1)
    {
        case 1:
            baanim_playForDuration_onceSmooth(self, 0xFC, 3.0f);
            player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_3_LOCKED_ROTATION);
            baphysics_set_velocity(self, NULL);
            baphysics_set_target_horizontal_velocity(self, 0.0f);
            return;
        case 2:
            baanim_playForDuration_loopSmooth(self, 0x4A1, 1.71f);
            bs_setMumboCastState(1);
            func_800FC6B0(0x60);
            flag_setValueTrue(FLAG3_9DE_UNK);
            return;
        case 3:
            flag_setValue(FLAG3_9DF_UNK, 0);
            baanim_playForDuration_onceSmooth(self, 0xFB, 3.0f);
            basfx_playWorldSound(self, 0x3FE, 1.0f, 0x7FFF);
            comusic_fadeTrack(0x60U, 0U, 0x708U);
            comusic_stopTrackWhenSilent(0x60U);
            bs_setMumboCastState(0);
            return;
        case 4:
            baanim_playForDuration_onceStartingAt(self, 0xFC, 3.0f, 0.9999f);
            player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 2, BA_PHYSICS_3_LOCKED_ROTATION);
            baphysics_set_velocity(self, NULL);
            baphysics_set_target_horizontal_velocity(self, 0.0f);
            func_800A0DAC(self, 0);
            func_800A0DA0(self, 1);
        case 0:
        default:
            return;
    }
}

void bsmumcast_exit(PlayerState *self) {
    player_enableCollision(self);
    func_800A0DA0(self, 0);
    func_800A0DAC(self, 1);
    _bsmum_exit(self);
}

void bsmumcast_enter(PlayerState *self) {
    f32 sp24[3];

    _bsmum_enter(self);
    player_disableCollision(self);
    bainterrupt_getPosition(self, sp24);
    player_setIdealYawToPosition(self, sp24);
    self->unk15C.word = 0;
    if (bs_getMumboCastState() != 0) {
        bsmumcast_setPhase(self, 4);
        return;
    }
    bsmumcast_setPhase(self, 1);
}

void bsmumcast_handleInterrupt(PlayerState* self)
{
    switch (bs_getInterruptType(self))
    {
        case 0x15:
        case 0x1C:
        case 0x1D:
        case 0x1E:
        case 0x25:
        case 0x43:
            break;
        default:
        case 0x16:
        case 0x17:
        case 0x18:
        case 0x19:
        case 0x1A:
        case 0x1B:
        case 0x1F:
        case 0x20:
        case 0x21:
        case 0x22:
        case 0x23:
        case 0x24:
            bainterrupt_applyDefaultReaction(self);
            break;
    }
}

void bsmumcast_update(PlayerState* self)
{
    BanjoStateId sp24;

    sp24 = BS_STATE_0_INVALID;
    switch (self->unk15C.word)
    {
        case 0:
            break;
        case 1:
            if (baanim_isStopped(self) != 0)
            {
                bsmumcast_setPhase(self, 2);
            }
            if (baanim_isAt(self, 0.3608f) != 0)
            {
                func_800A0DAC(self, 0);
                func_800A0DA0(self, 1);
            }
            if (baanim_isAt(self, 0.5f) != 0)
            {
                _chjujubagfx_registerJujuSpawner();
            }
            break;
        case 2:
            if (flag_getValue(FLAG3_9DF_UNK) != 0)
            {
                bsmumcast_setPhase(self, 3);
            }
            break;
        case 3:
            if (baanim_isAt(self, 0.3608f) != 0)
            {
                func_800A0DAC(self, 1);
                func_800A0DA0(self, 0);
            }
            if (baanim_isAt(self, 0.2f) != 0)
            {
                flag_setValueTrue(FLAG3_9F3_UNK);
            }
            if (baanim_isStopped(self) != 0)
            {
                if (bs_isUncontrolled(self) != 0)
                {
                    sp24 = _badata_getFirstPersonRestState(self);
                }
                else
                {
                    sp24 = BS_STATE_E5;
                }
            }
            break;
        case 4:
            bsmumcast_setPhase(self, 3);
            break;
    }
    bs_setState(self, sp24);
}

s32 bsmumcast_getScript(s32 idx) {
    return D_808004A0_bsmumcast[idx];
}
