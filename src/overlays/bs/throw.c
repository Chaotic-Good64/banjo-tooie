#include "bs/throw.h"

s32 D_808002F0_bsthrow[];

void bsthrow_startThrow(PlayerState* self) {
    AnimCtrl* temp_v0;

    temp_v0 = baanim_getAnimCtrlPtr(self);
    anctrl_reset(temp_v0);
    anctrl_setIndex(temp_v0, 0x11B);
    anctrl_setDuration(temp_v0, 1.0f);
    anctrl_setPlaybackType(temp_v0, 1);
    anctrl_start(temp_v0);
    baanim_setUpdateType(self, BAANIM_UPDATE_1_NORMAL);
    yaw_setUpdateType(self, YAW_TYPE_1_DEFAULT);
    yaw_setStickMode(self, 3);
    baphysics_set_type(self, BA_PHYSICS_3_LOCKED_ROTATION);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    baphysics_set_velocity(self, NULL);
    self->unk15C.word = 0;
}

void bsthrow_updateThrow(PlayerState* self) {
    BanjoStateId nextState;
    AnimCtrl* sp48;
    f32 sp3C[3];
    f32 sp30[3];
    f32 sp2C;
    ActorMarker* temp_v0;
    Actor* temp_v0_2;

    nextState = BS_STATE_0_INVALID;
    sp48 = baanim_getAnimCtrlPtr(self);
    temp_v0 = _bahold_getMarker(self);
    if ((self->unk15C.word == 0) && (temp_v0 != 0))
    {
        _bahold_attach(self, temp_v0);
    }
    player_getCoords(self, sp30);
    func_800A33CC(self, sp3C);
    ml_getYawBetweenIfDistinct(sp30, sp3C, &sp2C);
    yaw_setIdeal(self, sp2C);
    if ((anctrl_isAt(sp48, 0.35f) != 0) && (temp_v0 != 0))
    {
        self->unk15C.word = 1;
        temp_v0_2 = actorList_getFromMarker((ActorMarker*)temp_v0);
        temp_v0_2->unk64_22 = 1;
    }
    if (anctrl_isStopped(sp48) != 0)
    {
        nextState = BS_STATE_1_IDLE;
    }
    bs_setState(self, nextState);
}

void bsthrow_resetThrow(PlayerState* self)
{
    self->unk15C.word = 0;
    if (bs_getNextState(self) == BS_STATE_1_IDLE) 
    {
        bastatetimer_set(self, BA_STATE_TIMER_ID_0_UNKNOWN, 0.14f);
        bastatetimer_set(self, BA_STATE_TIMER_ID_1_THROW, 0.28f);
    }
}

s32 bsthrow_getScript(s32 arg0) {
    return D_808002F0_bsthrow[arg0];
}

void bsthrow_updateInterruptResponse(PlayerState* self)
{
    switch (bs_getInterruptType(self))
    {
    case 18:
        if (self->unk15C.word == 0) 
        {
            player_throwHeldActor(self, player_getHeldProp(self));
            return;
        }
        bs_setInterruptResponse(self, 1);
        return;
    case 21:
    case 28:
    case 29:
    case 30:
    case 37:
        bs_setInterruptResponse(self, 1);
        return;
    default:
        bainterrupt_applyDefaultReaction(self);
        return;
    }
}

