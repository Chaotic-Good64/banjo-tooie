#include "bs/ride.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    f32 unk4;
    u8 unk8;
    u8 unk9;
    u8 unkA;
    f32 unkC;
    f32 unk10;
} UNKD_09D0bsride;

void bsride_enter(PlayerState* arg0);
void bsride_resetPlayerPhysics(PlayerState* arg0);
void bsride_reset(PlayerState* arg0);
void bsride_state7C_end(PlayerState* arg0);
void bsride_stateB7_end(PlayerState* arg0);
void bsride_setControlMode(PlayerState* arg0, s32 arg1);
void bsride_state12B_end(PlayerState* arg0);

void bsride_state7C_init(PlayerState* arg0);
void bsride_state7C_update(PlayerState* arg0);
void bsride_handleInterrupt(PlayerState* arg0);
void bsride_state12A_end(PlayerState* arg0);
void bsride_state12A_init(PlayerState* arg0);
void bsride_state12A_update(PlayerState* arg0);
void bsride_updateInterrupt(PlayerState *arg0);
void bsride_stateB7_init(PlayerState* arg0);
void bsride_stateB7_update(PlayerState* arg0);
void bsride_updateResetInterrupt(PlayerState* arg0);
void bsride_state12B_init(PlayerState* arg0);
void bsride_state12B_update(PlayerState* arg0);
void bsride_updateControlMode(PlayerState* arg0);

void *D_808009C0_bsride[4] = {
    bsride_state7C_end,
    bsride_state7C_init,
    bsride_state7C_update,
    bsride_handleInterrupt,
};

UNKD_09D0bsride D_808009D0_bsride[8] = {
    { 116, 641, 0.7f, 1, 0, 0, 0.0f, 0.0f },
    { 117, 592, 0.7f, 0, 0, 0, 0.5f, 0.0f },
    { 118, 593, 0.7f, 0, 0, 0, 0.5f, 0.0f },
    { 119, 594, 0.7f, 0, 1, 1, 1.0f, 0.75f },
    { 120, 595, 0.7f, 0, 1, 1, 1.0f, 0.75f },
    { 121, 596, 0.7f, 0, 1, 1, 1.0f, 0.75f },
    { 122, 597, 0.7f, 0, 1, 1, 1.0f, 0.75f },
    { 0, 0, 0.0f, 0, 0, 0, 0.0f, 0.0f },
};

void *D_80800A70_bsride[4] = {
    bsride_state12A_end,
    bsride_state12A_init,
    bsride_state12A_update,
    bsride_updateInterrupt,
};

void *D_80800A80_bsride[4] = {
    bsride_stateB7_end,
    bsride_stateB7_init,
    bsride_stateB7_update,
    bsride_updateResetInterrupt,
};

void *D_80800A90_bsride[4] = {
    bsride_state12B_end,
    bsride_state12B_init,
    bsride_state12B_update,
    bsride_updateControlMode,
};

void bsride_enter(PlayerState* arg0) {
    arg0->unk15C.word = _subaddiefind_findActorByPropId(bs_getStoredRidePropId(), 0)->marker;
    baphysics_set_target_horizontal_velocity(arg0, 0.0f);
    func_800A34E4(arg0, 0);
    player_setCollisionMode(arg0, 8);
    player_setUpdateTypes(arg0, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_7_FREEZE);
    player_setFlag(arg0, 1, 1);
}

void bsride_resetPlayerPhysics(PlayerState* arg0) {
    arg0->unk15C.word = 0;
    player_setFlag(arg0, 1, 0);
    func_800A34E4(arg0, 1);
    player_setCollisionMode(arg0, 1);
    baroll_setIdeal(arg0, 0.0f);
    bapitch_setIdeal(arg0, 0.0f);
}

void bsride_reset(PlayerState* arg0) {
    bs_setStoredRidePropId(0);
    bsride_resetPlayerPhysics(arg0);
}

void bsride_handleInterrupt(PlayerState* arg0) {
    if (bs_getInterruptType(arg0) == 0x28)
    {
        bsride_reset(arg0);
        bs_setInterruptResponse(arg0, 2);
        return;
    }
    bainterrupt_applyDefaultReaction(arg0);
}

void bsride_state7C_end(PlayerState* arg0)
{
    bsride_resetPlayerPhysics(arg0);
}

void bsride_state7C_init(PlayerState* arg0) {
    bsride_enter(arg0);
    baanim_playForDuration_loopSmooth(arg0, 0x256, 0.9f);
    player_getCoords(arg0, &arg0->unk16C);
}

void bsride_state7C_update(PlayerState* arg0)
{
    BanjoStateId nextState;
    f32 sp50;
    f32 sp4C;
    f32 sp40[3];
    f32 sp34[3];

    nextState = BS_STATE_0_INVALID;
    player_getCoords(arg0, sp34);
    ml_getdiff_vec3f(sp40, sp34, &arg0->unk16C);
    ml_vec3f_copy(&arg0->unk16C, sp34);
    sp50 = ml_vec3f_magnitude(sp40);
    sp4C = ml_map_f(sp50 / time_getDelta(), 0.0f, 2000.0f, 0.9f, 0.22f);
    anctrl_setDuration(baanim_getAnimCtrlPtr(arg0), sp4C);
    if (arg0->unk15C.word == 0) {
        nextState = BS_STATE_2F_FALL;
    }
    bs_setState(arg0, nextState);
}

s32 bsride_state7C_getScript(s32 arg0) {
    return D_808009C0_bsride[arg0];
}

void bsride_updateInterrupt(PlayerState *arg0) {
    UNKD_09D0bsride *entry;
    s32 message = bs_getInterruptType(arg0);
    AnimCtrl *animCtrl = baanim_getAnimCtrlPtr(arg0);
    s32 sameAnim;
    s32 starting;
    s32 repeating;
    s32 returning;
    s32 finished;

    for (entry = D_808009D0_bsride; entry->unk0 != 0; entry++) {
        if (message == entry->unk0) {
            sameAnim = anctrl_getIndex(animCtrl) == entry->unk2;
            starting = entry->unkA == 1 && arg0->unk160.word == 0;
            repeating = entry->unkA == 1 && arg0->unk160.word == 1;
            returning = entry->unkA == 0 && arg0->unk160.word == 0;
            finished = entry->unk9 == 1 && entry->unk10 < anctrl_getAnimTimer(animCtrl);
            if (starting || (returning && !sameAnim) || (repeating && finished)) {
                anctrl_reset(animCtrl);
                anctrl_setIndex(animCtrl, entry->unk2);
                anctrl_setDuration(animCtrl, entry->unk4);
                if (entry->unk8 == 1) {
                    anctrl_setPlaybackType(animCtrl, 2);
                } else {
                    anctrl_setPlaybackType(animCtrl, 1);
                    anctrl_setSubrange(animCtrl, 0.0f, entry->unkC);
                }
                anctrl_start(animCtrl);
                if (entry->unkA == 1) {
                    basfx_playNextHurtSound(arg0, 1.0f);
                }
                arg0->unk160.word = entry->unkA;
            }
            bs_setInterruptResponse(arg0, 2);
            return;
        }
    }
    bsride_handleInterrupt(arg0);
}

void bsride_state12A_end(PlayerState* arg0) {
    player_setModelScale(arg0, 1.0f);
    bsride_resetPlayerPhysics(arg0);
}

void bsride_state12A_init(PlayerState* arg0) {
    bsride_enter(arg0);
    baanim_playForDuration_loopSmooth(arg0, 0x281, 0.7f);
    player_setModelScale(arg0, 1.35f);
    arg0->unk160.object = NULL;
}

void bsride_state12A_update(PlayerState* arg0)
{
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    if (arg0->unk160.word == 1)
    {
        nextState = BS_STATE_0_INVALID;
        if (baanim_isStopped(arg0) != 0)
        {
            baanim_playForDuration_loopSmooth(arg0, 0x281, 0.7f);
            arg0->unk160.object = NULL;
        }
    }
    if (arg0->unk15C.word == 0) {
        nextState = BS_STATE_2F_FALL;
    }
    bs_setState(arg0, nextState);
}

s32 bsride_state12A_getScript(s32 arg0) {
    return D_80800A70_bsride[arg0];
}

void bsride_stateB7_end(PlayerState* arg0)
{
    bsride_resetPlayerPhysics(arg0);
}

void bsride_stateB7_init(PlayerState* arg0) {
    bsride_enter(arg0);
    baanim_playForDuration_loopSmooth(arg0, 0x83, 1.8f);
}

void bsride_stateB7_update(PlayerState* arg0) {
    AnimCtrl* sp1C;
    BanjoStateId nextState;

    sp1C = baanim_getAnimCtrlPtr(arg0);
    nextState = BS_STATE_0_INVALID;

    if (arg0->unk15C.object != 0)
    {
        anctrl_setAnimTimer(sp1C, _chhandcart_getAnimTimer(arg0->unk15C.object));
    }
    else
    {
        nextState = BS_STATE_2F_FALL;
    }
    bs_setState(arg0, nextState);
}

void bsride_updateResetInterrupt(PlayerState* arg0) {
    if (bs_getInterruptType(arg0) == 0x28) {
        bsride_reset(arg0);
        bs_setInterruptResponse(arg0, 2);
        return;
    }
    bainterrupt_applyDefaultReaction(arg0);
}

s32 bsride_stateB7_getScript(s32 arg0) {
    return D_80800A80_bsride[arg0];
}

void bsride_setControlMode(PlayerState* arg0, s32 arg1)
{
    arg0->unk160.word = arg1;
    switch (arg1)
    {
    case 1:
        _bafpctrl_setState(arg0, 1);
        func_800F817C(arg0->unk184, 1);
        return;
    case 2:
        _bafpctrl_setFollowPlayerRotation(arg0, 0);
        _bafpctrl_setFlags(arg0, 0xF, 1);
        _bafpctrl_setState(arg0, 3);
        baflag_set(arg0, 0x24);
        return;
    case 0:
        _bafpctrl_setState(arg0, 1);
        _bafpctrl_setFlags(arg0, 0xF, 0);
        baflag_clear(arg0, 0x2E);
        return;
    }
}

void bsride_updateControlMode(PlayerState* arg0)
{
    switch (bs_getInterruptType(arg0))
    {
    case 0x28:
        bsride_reset(arg0);
        bs_setInterruptResponse(arg0, 2);
        return;
    case 0x4B:
        if (arg0->unk160.word == 2) {
            bsride_setControlMode(arg0, 1);
            bs_setInterruptResponse(arg0, 2);
            return;
        }
        bsride_setControlMode(arg0, 2);
        bs_setInterruptResponse(arg0, 2);
        return;
    default:
        bainterrupt_applyDefaultReaction(arg0);
        return;
    }
}

void bsride_state12B_end(PlayerState* arg0)
{
    bsride_setControlMode(arg0,0);
    bsride_resetPlayerPhysics(arg0);
}

void bsride_state12B_init(PlayerState* arg0) {
    bsride_enter(arg0);
    baanim_playForDuration_loopSmooth(arg0, 0x481, 0.83f);
    player_setUpdateTypes(arg0, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_7_FREEZE);
    baphysics_set_target_horizontal_velocity(arg0, 0.0f);
    func_800A34E4(arg0, 0);
    player_setCollisionMode(arg0, 6);
    arg0->unk160.object = NULL;
    bsride_setControlMode(arg0, 1);
}

void bsride_state12B_update(PlayerState* arg0) {
    AnimCtrl* sp24;
    BanjoStateId nextState;

    sp24 = baanim_getAnimCtrlPtr(arg0);
    nextState = BS_STATE_0_INVALID;
    if ((arg0->unk160.word != 1) && (arg0->unk160.word == 2))
    {
        baflag_set(arg0, 0x2E);
    }
    if (arg0->unk15C.word != 0)
    {
        _chflysaucer_setAnimationTime(arg0->unk15C.word, anctrl_getAnimTimer(sp24));
    }
    else
    {
        nextState = BS_STATE_2F_FALL;
    }
    bs_setState(arg0, nextState);
}

s32 bsride_state12B_getScript(s32 arg0) {
    return D_80800A90_bsride[arg0];
}
