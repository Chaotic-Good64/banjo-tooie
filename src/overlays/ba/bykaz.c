#include "ba/bykaz.h"

s32 bababykaz_getStructSize(void) {
    return sizeof(BaBabyKaz);
}

void bababykaz_saveTimer(PlayerState *self) {
    if ((player_getTransformation(self) == TRANSFORM_11_CLOCKWORK) && !map_hasSectionFlag(0x20)) {
        func_8009EA94(self->babykaz->unk4);
    }
}

void bababykaz_initState(PlayerState *self) {
    if(!map_hasSectionFlag(0x20)) {
        self->babykaz->unk4 = func_8009EA14();
    } else {
        self->babykaz->unk4 = 0.0f;
    }
    self->babykaz->unk0 = 0;
    self->babykaz->unk1 = 0;
}

s32 bababykaz_isExitRequested(PlayerState *self) {
    return self->babykaz->unk1;
}

s32 bababykaz_getPlayerIndex(PlayerState *self) {
    return self->babykaz->unk0;
}

s32 bababykaz_findPartner(PlayerState *self) {
    TransformationId sp24 = (bs_getSplitStatus() == SPLIT_STATE_SPLIT) ? TRANSFORM_B_KAZOOIE : TRANSFORM_1_BK;
    s32 pad0;

    if(transform_multiCharGetMap(sp24) != map_getCurrent()) {
        return -1;
    } else {
        return _character_findCharOfTransform(sp24);
    }
}

void bababykaz_setTimer(PlayerState *self){
    _batimer_set(self, 0xC, ml_map_f(self->babykaz->unk4, 0.0f, 20.0f, 0.0f, 20.0f));

}

void bababykaz_setExitRequested(PlayerState *self, s32 arg1) {
    self->babykaz->unk1 = arg1;
}

void bababykaz_startClockworkMusic(PlayerState *self) {
    self->babykaz->unk4 = 20.0f;
    if (map_hasSectionFlag(0x800)) {
        soundEffect_play(0x68);
    } else {
        comusic_setMode(4);
    }
}

void bababykaz_stopClockworkMusic(PlayerState *self) {
    if (!map_hasSectionFlag(0x800)) {
        comusic_setMode(1);
    }
}

void bababykaz_setPlayerIndex(PlayerState *self, s32 arg1) {
    self->babykaz->unk0 = arg1;
}


void bababykaz_updateTimer(PlayerState *self) {
    f32 tmp_f0;
    s32 tmp0;
    s32 pad;
    s32 sp38;
    s32 sp28;

    sp38 = !(bs_isUncontrolled(self) || gctransitionDll_isMapTransitionActive()  || character_isControlsLocked(self->unk184) || character_isSwapInProgress() || character_isUsingDrone(self->unk184));
    sp28 = (sp38 && !(func_800C0638() || game_isMultiplayer())
    );
    if (sp38 && _batimer_decrement(self, 0xC)) {
        self->babykaz->unk1 = 1;
    }
    tmp_f0 = _batimer_get(self, 0xC);
    tmp0 = ml_map_f(tmp_f0, 0.0f, 20.0f, 1.0f, 21.0f) - 0.0001f;
    self->babykaz->unk4 = ml_max_f(0.0f, (f32)tmp0);

    if (sp28) {
        hud_setItemValue(0xC9, (s32)self->babykaz->unk4, 0);
    }


    if (player_inWater(self)) {
        if (40.0f < (player_getWaterHeight(self) - player_getCoordVertical(self))) {
            self->babykaz->unk1 = 1;
        }
    }
}

s32 bababykaz_getTimerCount(PlayerState *self) {
    return (s32)self->babykaz->unk4;
}

void bababykaz_lockControls(PlayerState *self) {
    baflag_set(self, 0x34);
    bastick_func_8009F198(self, 1);
    bakey_setLockAll(self, 1);
}

void bababykaz_unlockControls(PlayerState *self) {
    baflag_clear(self, 0x34);
    bastick_func_8009F198(self, 0);
    bakey_setLockAll(self, 0);
}
