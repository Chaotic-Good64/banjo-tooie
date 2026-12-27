#include "bs/silowait.h"

extern s32 D_80800140_bssilowait[];

void bssilowait_resetPhysics(PlayerState* self) {
    player_setCharacterShadowEnabled(self, 1);
    bs_popControlFlags(self);
    baphysics_reset_gravity(self);
    baphysics_reset_terminal_velocity(self);
}

void bssilowait_startHover(PlayerState* self) {
    baanim_playForDuration_loop(self, 0x6F, 5.5f);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_6_AIRBORNE);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    baphysics_set_velocity(self, NULL);
    baphysics_set_gravity(self, 0.0f);
    baphysics_set_terminal_velocity(self, 0.0f);
    bs_pushControlFlags(self, 0x33);
    player_setCharacterShadowEnabled(self, 0);
}

void bssilowait_updateInterruptResponse(PlayerState* self) {
    if (bs_getInterruptType(self) == 0x90) {
        bs_setState(self, BS_STATE_1_IDLE);
        bs_setInterruptResponse(self, 2);
        return;
    }
    bainterrupt_handleInterrupt(self);
}

void func_80800120_bssilowait(PlayerState* self) {}

s32 bssilowait_entrypoint_0(s32 arg0) {
    return D_80800140_bssilowait[arg0];
}