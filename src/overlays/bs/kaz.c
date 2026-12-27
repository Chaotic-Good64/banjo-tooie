#include "bs/kaz.h"

void bskaz_entrypoint_0(PlayerState *self, s32 arg1, s32 arg2) {
    if (arg1 != arg2) {
        if (arg1 == 3) {
            player_setGroundStateFlag(self, 0);
        }
    }
}

void bskaz_init(PlayerState *self) {
    _bashoes_initActiveState();
    _bashoes_setEffectCallback(self, &_bskaz_entrypoint_0);
    _bashoes_setEffectUpdater(self, &_bskazmove_updateShoeEffect);
    bastick_func_8009F258(self);
    baflag_set(self, BA_FLAG_3);
    func_80092864(self, 0.8999939);
}

void bskaz_end(PlayerState *self) {
    baflag_clear(self, 3);
    _bashoes_resetOutsideShoeState(self);
    func_80092864(self, 1);
}

BanjoStateId bskaz_getJumpState(PlayerState *self) {
    if (player_wearingSpringyStep(self) != 0) {
        return BS_STATE_186_KAZ_SPRINGY_LAUNCH;
    }
    
    if (player_canFly(self) != 0) {
        return BS_STATE_161_KAZ_FLIGHT_LAUNCH;
    }
    
    if ((bakey_held(self, BUTTON_Z) != 0) && (ability_getValue(ABILITY_24_LEG_SPRING) != 0)) {
        return BS_STATE_C6_LEG_SPRING;
    }
    
    return BS_STATE_BD_KAZ_JUMP;
}


BanjoStateId bskaz_getAttackState(PlayerState *self) {
    if (bs_getDragonKazooieState() != 0) {
        return BS_STATE_18B_KAZ_FLAMETHOWER;
    }

    return BS_STATE_C2_WING_WHACK_FROM_STILL;
}
