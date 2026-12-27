#include "bs/kaz/hatch.h"

void bskazhatch_setPhase(PlayerState *self, s32 arg1) {
    switch (arg1) {
        case 0:
        case 3:
            break;
        case 1:
            baanim_playForDuration_onceSmooth(self, ASSET_13F_ANIM_KAZHATCH_UNKNOWN, 2.5);
            player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_2_NORMAL);
            baphysics_set_target_horizontal_velocity(self, 0);
            break;
        case 2:
            baanim_playForDuration_onceSmooth(self, ASSET_140_ANIM_KAZHATCH_UNKNOWN, 3);
            break;
    }
    self->unk15C.bytes[0] = (s8)arg1;
}

void bskazhatch_exit(PlayerState *self) {
    bskazhatch_setPhase(self, 0);
    _bskaz_end(self);
}

void bskazhatch_enter(PlayerState *self) {
    _bskaz_init(self);
    self->unk15C.bytes[0] = 0;
    self->unk160.word = 0;
    bskazhatch_setPhase(self, 1);
}

void bskazhatch_handleInterrupt(PlayerState* self)
{
    switch (bs_getInterruptType(self))
    {
        case 0x15:
        case 0x1C:
        case 0x1D:
        case 0x1E:
        case 0x25:
            bs_setInterruptResponse(self, 1);
            return;
        case 0x53:
            if (self->unk160.object == 0)
            {
                self->unk160.object = bainterrupt_getMarker(self);
                if (event_sendToActorByMarker(self->unk160.object, 0xA0, 0) <= 0)
                {
                    soundEffect_play(0xE);
                }
                baphysics_set_type(self, BA_PHYSICS_7_FREEZE);
            }
            bs_setInterruptResponse(self, 2);
            return;
        default:
            bainterrupt_applyDefaultReaction(self);
            return;
    }
}
BanjoStateId bskazhatch_getNextState(PlayerState *self) {
    if (bs_isUncontrolled(self) != 0) {
        return _badata_getFirstPersonRestState(self);
    }
    return BS_STATE_BB;
}

void bskazhatch_update(PlayerState *self) {
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;

    switch (self->unk15C.bytes[0]) {
        case 1:
            if (baanim_isAt(self, 0.01) != 0) {
                basfx_playRandomPitchAndVolume(self, 0x459A, 0.95, 1.05, 26000, 26000);
            }

            if (baanim_isAt(self, 0.2) != 0) {
                basfx_playRandomPitchAndVolume(self, 0x459B, 0.95, 1.05, 26000, 26000);
            }

            if (baanim_isAt(self, 0.4) != 0) {
                basfx_playRandomPitchAndVolume(self, 0x459C, 0.95, 1.05, 26000, 26000);
            }

            if (baanim_isAt(self, 0.46) != 0) {
                if ((self->unk160.object != 0) && (event_sendToActorByMarker(self->unk160.object, 0xA0, 1) <= 0)) {
                    bskazhatch_setPhase(self, 2);
                } else {
                    bskazhatch_setPhase(self, 3);
                }
            }
            break;

        case 2:
            if (baanim_isAt(self,  0.6) != 0) {
                basfx_playRandomPitchAndVolume(self, 0x4599, 0.95, 1.05, 26000, 26000);
            }
            if (baanim_isStopped(self) != 0) {
                baphysics_set_type(self, BA_PHYSICS_2_NORMAL);
                if (event_sendToActorByMarker(self->unk160.object, 0x18, self->unk184) > 0) {
                    return;
                }
                next_state = bskazhatch_getNextState(self);
            }
            break;

        case 3:
            if (baanim_isAt(self, 0.6) != 0) {
                basfx_playRandomPitchAndVolume(self, 0x459D, 0.95, 1.05, 26000, 26000);
            }
            if (baanim_isStopped(self) != 0) {
                next_state = bskazhatch_getNextState(self);
            }
            break;
    }
    
    bs_setState(self, next_state);
}

s32 bskazhatch_getScript(s32 idx) {
    return D_808004E0_bskazhatch[idx];
}
