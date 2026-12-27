#include "bs/bee.h"

/* .code */

void bsbee_exit(PlayerState* self) {
    if (bs_matchesNextStateType(self, BS_STATETYPE_1_BEE) == 0) {
        player_setFlag(self, 1, 0);
        bapitch_setIdeal(self, 0.0f);
        baroll_setIdeal(self, 0.0f);
        bastick_popZone(self);
        func_800A0CF4(self, 0);
        func_800A0CE8(self, 0);
        baflag_clear(self, BA_FLAG_3);
        baflag_clear(self, BA_FLAG_4);
        player_restoreHitSpheres(self);
        player_resetBodySize(self);
        _babee_entrypoint_3(self);
        func_80092864(self, 1.0f);
    }
}

void bsbee_enter(PlayerState* self) {
    if (bs_matchesPreviousStateType(self, BS_STATETYPE_1_BEE) == 0) {
        _babee_entrypoint_4(self);
        bapitch_setAngularVelocity(self, 1000.0f, 12.0f);
        baroll_setAngularVelocity(self, 1000.0f, 12.0f);
        player_setBodySize(self, 50.0f, 25.0f);
        baflag_set(self, BA_FLAG_3);
        baflag_set(self, BA_FLAG_4);
        bastick_pushZone(self);
        bastick_setZoneMax(self, 0, 0.03f);
        bastick_setZoneMax(self, 1, 1.0f);
        player_saveHitSpheres(self);
        player_setHitSphereRadius(self, 0, 30.0f);
        player_setHitSphereRadius(self, 1, 40.0f);
        player_setBodySize(self, 75.0f, 43.0f);
        player_setGroundProbeHeight(self, 75.0f);
        player_setFlag(self, 1, 1);
        func_80092864(self, 1.0999909f);
    }
}

void bsbee_end(PlayerState* self) {
    _babee_updateCooldown(self);
}
