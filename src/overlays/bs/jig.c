#include "bs/jig.h"


extern u8 D_8012762C;
extern s32 D_808005B0_bsjig[];
extern s32 D_808005C0_bsjig[];

s32 bsjig_isDanceState(s32 arg0)
{
    return arg0 == 0x44;
}
void bsjig_enterDance(PlayerState* self)
{
    AnimCtrl* sp2C;
    s32 var_a1;

    sp2C = baanim_getAnimCtrlPtr(self);
    anctrl_reset(sp2C);
    anctrl_setSmoothTransition(sp2C, 0);
    anctrl_setIndex(sp2C, 0x2E);
    anctrl_setDuration(sp2C, 4.3f);
    anctrl_setPlaybackType(sp2C, 1);
    anctrl_start(sp2C);
    yaw_setIdeal(self, player_getYawToTarget(self));
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_2_NORMAL);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    var_a1 = collectable_getCollectedInLevel(1, (s32)D_8012762C) != 0;
    if (var_a1 == 0) {
        var_a1 = 0;
    }
    self->unk160.word = var_a1;
    soundEffect_play(5);
    bacamctrl_setForcedState(self, 9);
    camera_startLetterbox(camera_getViewport(self), 2);
    func_800A0CF4(self, 1);
    basfx_play(self, 0x422, 1.0f);
    baflag_clear(self, BA_FLAG_7);
    baflag_clear(self, BA_FLAG_F);
    player_disableCollision(self);
    _chjigsawdance_setState(actorList_getFromMarker(player_getJigsawDanceMarker(self)), 1);
    self->unk15C.word = 0;
}

void bsjig_notifyDanceActor(s32 self)
{
    PlayerState* temp_v0;

    temp_v0 = character_getPlayerState(self);
    if (player_getJigsawDanceMarker(temp_v0) != NULL)
    {
        _chjigsawdance_setState(actorList_getFromMarker(player_getJigsawDanceMarker(temp_v0)), 4);
    }
}

void bsjig_updateDance(PlayerState* self)
{
    BanjoStateId nextState;
    AnimCtrl* sp20;

    nextState = BS_STATE_0_INVALID;
    sp20 = baanim_getAnimCtrlPtr(self);
    yaw_setIdeal(self, player_getYawToTarget(self));
    if (anctrl_isAt(sp20, 0.6502f) != 0) {
        func_8009D874(self);
    }
    if (anctrl_isAt(sp20, 0.835f) != 0) {
        self->unk15C.word += 1;
        basfx_play(self, 0x434, 1.3f);
    }
    if (anctrl_isAt(sp20, 0.94f) != 0) {
        basfx_play(self, 0x3EA, 1.0f);
    }
    if (anctrl_isStopped(sp20) != 0) {
        if (self->unk160.word != 0) {
            nextState = 0x34;
        }
        else {
            nextState = BS_STATE_1_IDLE;
        }
    }
    player_setUpdateCallback(self, &_bsjig_notifyDanceActor, self->unk184);
    bs_setState(self, nextState);
}

void bsjig_exitDance(PlayerState* self)
{
    ActorMarker* temp_v0;

    temp_v0 = player_getJigsawDanceMarker(self);
    if (temp_v0 != NULL) {
        _chjigsawdance_setState(actorList_getFromMarker(temp_v0), 5);
        player_setJigsawDanceMarker(self, 0);
    }
}

void bsjig_exit(PlayerState* self)
{
    bsjig_exitDance(self);
    func_800A0CF4(self, 0);
    bacamctrl_clearOverrideState(self);
    camera_stopLetterbox(camera_getViewport(self), 2);
    player_enableCollision(self);
    bs_clearControlInterrupt(self);
}

s32 bsjig_state44_getScript(s32 arg0)
{
    return D_808005B0_bsjig[arg0];
}

void bsjig_handleInterrupt(PlayerState* self)
{
    if (bs_getInterruptType(self) == 0x26)
    {
        bainterrupt_applyDefaultReaction(self);
        return;
    }
    bainterrupt_handleInterrupt(self);
}

void bsjig_restoreAfterDance(PlayerState* self)
{
    player_enableCollision(self);
    func_800A0CF4(self, 0);
    bacamctrl_clearOverrideState(self);
    camera_stopLetterbox(camera_getViewport(self), 2);
    bs_clearControlInterrupt(self);
}

void bsjig_enterExit(PlayerState* self)
{
    AnimCtrl* temp_s1;

    temp_s1 = baanim_getAnimCtrlPtr(self);
    self->unk164.word = bs_getPreviousState(self) == 0x44;
    baflag_clear(self, BA_FLAG_1A);
    anctrl_reset(temp_s1);
    anctrl_setIndex(temp_s1, 0x282);
    anctrl_setDuration(temp_s1, 3.6f);
    anctrl_setPlaybackType(temp_s1, 1);
    anctrl_start(temp_s1);
    yaw_setIdeal(self, player_getYawToTarget(self));
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_2_NORMAL);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    soundEffect_play(0x1B);
    bacamctrl_setForcedState(self, 9);
    camera_startLetterbox(camera_getViewport(self), 2);
    func_800A0CF4(self, 1);
    basfx_play(self, 0x422, 1.0f);
    player_disableCollision(self);
}

void bsjig_state34_update(PlayerState* self)
{
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    if ((baanim_isAt(self, 0.59f) != 0) || (baanim_isAt(self, 0.84f) != 0))
    {
        basfx_playWithVolume(self, 0x3EA, 1.0f, 0x7530);
    }
    if (baanim_isStopped(self) != 0) {
        nextState = BS_STATE_1_IDLE;
    }
    bs_setState(self, nextState);
}

s32 bsjig_state34_getScript(s32 arg0) {
    return D_808005C0_bsjig[arg0];
}
