#include "common.h"

#include "ba/bounce.h"

#include "ba/physics.h"
#include "ba/react.h"
#include "ba/stick.h"
#include "ba/timer.h"
#include "core1/1E2B200.h"
#include "core2/1E67DA0.h"
#include "core2/1E6E870.h"
#include "core2/1E72EA0.h"
#include "core2/1E75620.h"
#include "core2/1E75920.h"
#include "core2/1E76CC0.h"
#include "core2/1E78BF0.h"
#include "core2/1E7BFA0.h"
#include "core2/1ECB0F0.h"
#include "core2/1EDA900.h"

s32 babounce_getStructSize(void) {
    return sizeof(BaBounce);
}

void babounce_setState(PlayerState *self, s32 arg1) {
    self->bounce->unkC = arg1;
    if (arg1 == 1) {
        player_enableCollision(self);
    }
}

s32 babounce_getState(PlayerState *self) {
    return self->bounce->unkC;
}

int babounce_isReaction(PlayerState *self) {
    return (_bareact_getBounceReaction(self) == 2);
}

void babounce_restorePhysics(PlayerState *self) {
    if (self->bounce->unkC == 3) {
        baphysics_set_velocity(self, 0);
    }

    if (self->bounce->unkD == 1) {
        baeyes_open(self);
        player_startDamageTimer(self);
    }

    baphysics_set_gravity(self, self->bounce->unk14);
    baphysics_set_terminal_velocity(self, self->bounce->unk18);
    player_enableCollision(self);
    if (self->bounce->unk10 != 0) {
        event_sendToActorByMarker(self->bounce->unk10, 0xA1, 0);
        self->bounce->unk10 = 0;
    }
}

void babounce_start(PlayerState *self, s32 arg1) {
    f32 sp5C[3];
    f32 sp50[3];
    f32 sp44[3];
    f32 sp3C[2];
    f32 sp38;
    s32 sp34;

    self->bounce->unk14 = baphysics_get_gravity(self);
    self->bounce->unk18 = baphysics_get_terminal_velocity(self);
    self->bounce->unk10 = 0;
    self->bounce->unkD = arg1;
    switch (arg1) {
        case 1:
            if (func_800A32EC(self) != 3) {
                basfx_playStateSoundSequence(self);
            }
            baeyes_close(self);
            break;

        case 2:
            basfx_playReactionSound(self);
            break;
    }
    sp34 = bainterrupt_getValue(self);
    _bareact_selectReaction(self, sp34);
    self->bounce->unk0 = 1.2f;
    self->bounce->unk4 = 1.4f;
    func_800A32C4(self, sp50);
    player_getCoords(self, sp44);
    ml_getYawBetweenIfDistinct(sp50, sp44, sp3C);
    if ((sp34 == 0xE) || (sp34 == 0x10)) {
        babounce_setState(self, 3);
        player_setUpdateTypes(self, 1, 1, 2, 1);
        yaw_setIdeal(self, ml_normalizeAngle_f(sp3C[0]));
        self->bounce->unk1C = bainterrupt_getSecondFloat(self);
        sp38 = player_calcTimeToFallToHeight(self, sp44[1], sp50[1], (sp3C[1] = bainterrupt_getFloatValue(self)), self->bounce->unk1C);
        ml_getdiff_vec3f(sp5C, sp50, sp44);
        sp5C[0] = sp5C[0] / sp38;
        sp5C[2] = sp5C[2] / sp38;
        sp5C[1] = sp3C[1];
        self->bounce->unk8 = sp38;
        baphysics_set_velocity(self, sp5C);
        _batimer_set(self, 6, sp38);
    } else {
        babounce_setState(self, 2);
        yaw_setIdeal(self, ml_normalizeAngle_f(sp3C[0] + 180.0f));
        baphysics_set_target_horizontal_velocity(self, _bareact_getHorizontalVelocity(self));
        baphysics_set_target_yaw(self, sp3C[0]);
        baphysics_set_horizontal_velocity(self, sp3C[0], baphysics_get_target_horizontal_velocity(self));
        baphysics_set_vertical_velocity(self, _bareact_getVerticalVelocity(self));
        self->bounce->unk1C = _bareact_getGravity(self);
        player_setUpdateTypes(self, 1, 1, 2, 3);
        if (_bareact_getBounceReaction(self) == 2) {
            baphysics_set_type(self, BA_PHYSICS_6_AIRBORNE);
        }
    }
    baphysics_set_gravity(self, self->bounce->unk1C);
    baphysics_reset_terminal_velocity(self);
    yaw_applyIdeal(self);
    player_disableCollision(self);
}

void babounce_startAnimation(PlayerState *self, AssetId asset_id, f32 arg2) {
    AnimCtrl *anctrl = baanim_getAnimCtrlPtr(self);
    anctrl_reset(anctrl);
    anctrl_setIndex(anctrl, asset_id);
    if (self->bounce->unkC == 3) {
        anctrl_setDuration(anctrl, self->bounce->unk8 * (1.0f / arg2));
    } else {
        anctrl_setDuration(anctrl, self->bounce->unk0);
    }
    anctrl_setSubrange(anctrl, 0.0f, arg2);
    anctrl_setPlaybackType(anctrl, 1);
    anctrl_start(anctrl);
}

void babounce_startTimedAnimation(PlayerState *self, AssetId asset_id, f32 arg2, f32 arg3, f32 arg4) {
    self->bounce->unk0 = arg3;
    self->bounce->unk4 = arg4;
    babounce_startAnimation(self, asset_id, arg2);
}

void babounce_setBounceMarker(PlayerState *self, ActorMarker* arg1) {
    self->bounce->unk10 =  arg1;
}

s32 babounce_updateLanding(PlayerState *self) {
    f32 sp24[3];

    switch (self->bounce->unkC) {
        case 3:
            if (_batimer_decrement(self, 6)){
                baphysics_get_velocity_vec3f(self, sp24);
                sp24[0] = 0.0f;
                sp24[2] = 0.0f;
                baphysics_set_velocity(self, sp24);
                baphysics_set_target_horizontal_velocity(self, 0.0f);
                babounce_setState(self, 1);
                return 1;
            }
            return 0;

        case 2:
            if (player_isStable(self)) {
                baphysics_set_target_horizontal_velocity(self, 0.0f);
                babounce_setState(self, 1);
                return 1;
            }
            return 0;

        case 1:
            return 2;
        
    }
    return 0;
}

s32 babounce_updateAnimation(PlayerState *self) {
    switch (babounce_updateLanding(self)) {
        case 1:
            baanim_setEndAndDuration(self, 1.0f, self->bounce->unk4);
            return 0;

        case 2:
            if (baanim_isStopped(self) || (bastick_distance(self) != 0.0f)){ 
                return 1;
            }
            break;
    }
    return 0;
}

s32 babounce_hasLanded(PlayerState *self) {
    if(babounce_updateLanding(self) == 1) {
        return 1;
    }
    return 0;
}

