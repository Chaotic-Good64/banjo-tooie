#include "bs/drone/falldie.h"


typedef struct {
    u8 pad0[0x190];
    s32 unk190;
} Struct_drone_falldie_arg0;

void bsdronefalldie_setPhase(Struct_drone_falldie_arg0 *arg0, s32 arg1) {
    if (arg1 == 2) {
        _basudie_updateControlMode();
    }
    arg0->unk190 = arg1;
}

void bsdronefalldie_setCollisionMode(s32 arg0) {
    player_setCollisionMode(arg0, 0x1);
    player_setCharacterShadowEnabled(arg0, 0x1);
}

#include "core2/anctrl.h"

void bsdronefalldie_enter(Struct_drone_falldie_arg0 *arg0) {
    AnimCtrl *anctrl;
    f32 end;
    f32 start;
    f32 duration;
    s32 index;

    _basudie_startGlobalDeath(arg0);
    anctrl = baanim_getAnimCtrlPtr(arg0);
    _badata_getFallAnimData(arg0, &index, &duration, &start, &end);
    if (start == end) {
        anctrl_reset(anctrl);
        anctrl_setIndex(anctrl, index);
        anctrl_setDuration(anctrl, duration);
        anctrl_setStart(anctrl, start);
        anctrl_setSubrange(anctrl, start, end);
        anctrl_setPlaybackType(anctrl, 1);
        anctrl_start(anctrl);
    } else {
        anctrl_reset(anctrl);
        anctrl_setIndex(anctrl, index);
        anctrl_setDuration(anctrl, duration);
        anctrl_setSubrange(anctrl, start, end);
        anctrl_setPlaybackType(anctrl, 4);
        anctrl_start(anctrl);
    }
    player_setUpdateTypes(arg0, 1, 1, 3, 2);
    player_setCollisionMode(arg0, 6);
    player_startDeathMusic(arg0);
    bacamctrl_setForcedState(arg0, 5);
    player_setBoundsEnabled(arg0, 0);
    player_setCharacterShadowEnabled(arg0, 0);
    arg0->unk190 = 0;
    bsdronefalldie_setPhase(arg0, 1);
}


void bsdronefalldie_handleInterrupt(s32 arg0) {
    if (bs_getInterruptType() != 0x91) {
        bainterrupt_handleInterrupt(arg0);
    }
}


void bsdronefalldie_update(Struct_drone_falldie_arg0 *arg0) {
    s32 temp_v0;

    temp_v0 = arg0->unk190;
    switch (temp_v0) {                              /* irregular */
    case 1:
        if (comusic_isTrackQueued(_badata_getDeathMusicTrack()) == 0) {
            bsdronefalldie_setPhase(arg0, 2);
        }
        /* fallthrough */
    case 2:
        return;
    }
}
