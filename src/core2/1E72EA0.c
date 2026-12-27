#include "core2/1E72EA0.h"

#include "ba/babykaz.h"
#include "ba/bounce.h"
#include "ba/cough.h"
#include "ba/data.h"
#include "ba/drone.h"
#include "ba/duo.h"
#include "ba/flag.h"
#include "ba/fpctrl.h"
#include "ba/hold.h"
#include "ba/physics.h"
#include "ba/statetimer.h"
#include "ba/sudie.h"
#include "ba/yaw.h"
#include "bs/state.h"
#include "core2/1E66990.h"
#include "core2/1E67DA0.h"
#include "core2/1E68670.h"
#include "core2/1E691A0.h"
#include "core2/1E6B900.h"
#include "core2/1E6EC70.h"
#include "core2/1E75620.h"
#include "core2/1E75920.h"
#include "core2/1E76360.h"
#include "core2/1E76500.h"
#include "core2/1E77A20.h"
#include "core2/1E78170.h"
#include "core2/1E78BF0.h"
#include "core2/1E79FD0.h"
#include "core2/1E7AB30.h"
#include "core2/1E7BFA0.h"
#include "core2/1E82660.h"
#include "core2/1EAAD80.h"
#include "core2/1EC4CC0.h"
#include "core2/1EC8070.h"
#include "core2/1ECD170.h"
#include "core2/1ECE0B0.h"
#include "core2/1EDA900.h"
#include "pl/su.h"
#include "player.h"

s32 _badeathmatch_getInterruptItem(s32);
void _badeathmatch_updateInventory(PlayerState *, s32, s32);
void _baduo_setCanSplit(PlayerState*, s32);
void _baduo_setCanSwap(PlayerState*, s32);
void _baduo_startClockwork(PlayerState *, f32 *);
void _baduo_spawnAtPosition(PlayerState *, f32 *);
void _baduo_spawnMumbo(PlayerState *, f32 *);
void _baduo_removeMumbo(PlayerState *);
void _baduo_spawnGoldenGoliath(PlayerState *, f32 *, f32);
void _baduo_setSoloSpawnYaw(PlayerState *, f32);
void _bafpctrl_setEnabled(PlayerState*, s32);
void _bainvisible_start(PlayerState *, f32);
void _bashoes_setTargetYaw(PlayerState *, f32);
void _basquash_start(PlayerState *, s32);
void _bsfirstp_checkInterrupt(PlayerState *);
s32 _gcegg_getDamage(s32);
s32 _suegg_getOwnerInfo(ActorMarker *, f32[3], s32 *);
void player_startDroneToActor(PlayerState *, f32 [3], ActorMarker *);
void player_setEggSelectionState(PlayerState *, f32);
void player_selectEggType(PlayerState *, s32);
s32 bainterrupt_getSecondValue(PlayerState *);
s32 bainterrupt_getThirdValue(PlayerState *);
s32 func_8009F354(PlayerState *);
u8 player_isFirstPersonActive(PlayerState *);
void func_800A34CC(PlayerState *, s32);
void player_setLongLegDuration(PlayerState *, f32);
s32 player_startCooldownDialog(PlayerState *, s32);
s32 _badata_getRandomDeathState(PlayerState *);
s32 _badata_getRideState(PlayerState *);

s32 func_800995B0(void) {
    return sizeof(BaUnknownC0);
}

// pushes the player away from what hit them: 0 the actor, 1 and 3 the stored position, 2 straight ahead
void bainterrupt_setPositionFromSource(PlayerState *self, s32 source) {
    f32 position[3];
    f32 offset[3];

    func_800A34CC(self, 1);
    switch (source) {
        case 0:
            actorMarker_getPosition(self->unkC0->unk14, position);
            func_800A34AC(self, position);
            break;
        case 1:
            func_800A34AC(self, self->unkC0->position);
            break;
        case 2:
            activePlayer_getCoords(position);
            ml_getHorizontalOffsetByYaw(offset, activePlayer_getYaw(), 100.0f);
            offset[1] = 0.0f;
            position[0] += offset[0];
            position[1] += offset[1];
            position[2] += offset[2];
            func_800A34AC(self, position);
            func_800A34CC(self, self->unkC0->unk1C);
            break;
        case 3:
            func_800A34AC(self, self->unkC0->position);
            break;
    }
}


s32 bainterrupt_dropHealthToOne(PlayerState *arg0) {
    s32 temp_v0;

    temp_v0 = player_getCurrentHealth(arg0);
    if (temp_v0 < 2) {
        player_affectCurrentHealth(arg0, -temp_v0);
        return 0;
    }
    player_affectCurrentHealth(arg0, 1 - temp_v0);
    return 1;
}


s32 bainterrupt_applyHealthReaction(PlayerState *arg0, s32 arg1) {
    bainterrupt_setValue(arg0, 0xD);
    bainterrupt_setPositionFromSource(arg0, 2);
    if (arg1 != 0) {
        bainterrupt_dropHealthToOne(arg0);
    } else {
        player_affectCurrentHealth(arg0, -1);
    }
    if (player_getCurrentHealth(arg0) != 0) {
        return _badata_getHurtState(arg0);
    }
    return _badata_getRandomDeathState(arg0);
}
/* Warning: struct ba_alarm_s is not defined (only forward-declared) */
/* Warning: struct ba_anim_s is not defined (only forward-declared) */
/* Warning: struct ba_attach_s is not defined (only forward-declared) */
/* Warning: struct ba_babykaz_s is not defined (only forward-declared) */
/* Warning: struct ba_backpack_s is not defined (only forward-declared) */
/* Warning: struct ba_bee_s is not defined (only forward-declared) */
/* Warning: struct ba_unknown_20_s is not defined (only forward-declared) */
/* Warning: struct ba_boost_s is not defined (only forward-declared) */
/* Warning: struct ba_bounce_s is not defined (only forward-declared) */
/* Warning: struct ba_buzz_s is not defined (only forward-declared) */
/* Warning: struct ba_state_timer_list_s is not defined (only forward-declared) */
/* Warning: struct ba_key_s is not defined (only forward-declared) */
/* Warning: struct ba_cough_s is not defined (only forward-declared) */
/* Warning: struct ba_flag_s is not defined (only forward-declared) */
/* Warning: struct ba_input_s is not defined (only forward-declared) */
/* Warning: struct ba_roll_s is not defined (only forward-declared) */
/* Warning: struct ba_yaw_s is not defined (only forward-declared) */
/* Warning: struct bs_state_s is not defined (only forward-declared) */
/* Warning: struct ba_stick_s is not defined (only forward-declared) */
/* Warning: struct ba_timer_s is not defined (only forward-declared) */
/* Warning: struct ba_translate_s is not defined (only forward-declared) */
/* Warning: struct ba_van_s is not defined (only forward-declared) */
/* Warning: struct ba_wandglow_s is not defined (only forward-declared) */
/* Warning: struct ba_washer_s is not defined (only forward-declared) */
/* Warning: struct ba_wobble_s is not defined (only forward-declared) */

void bainterrupt_pushBackAndDamage(PlayerState *self) {
    f32 offset[3];
    f32 position[3];

    player_getCoords(self, position);
    ml_vec3f_getVecFromYaw(offset, yaw_get(self), 100.0f);
    position[0] += offset[0];
    position[1] += offset[1];
    position[2] += offset[2];
    func_800A34AC(self, position);
    player_affectCurrentHealth(self, -1);
}


s32 bainterrupt_getHealthDependentState(PlayerState *arg0, s32 arg1) {
    s32 temp_v0;
    s32 var_a0;

    temp_v0 = player_getCurrentHealth(arg0);
    var_a0 = arg1 == 0;
    if (var_a0 != 0) {
        var_a0 = temp_v0 != 0;
    }
    if (var_a0 != 0) {
        return _badata_getHurtState(arg0);
    }
    return _badata_getRandomDeathState(arg0);
}

// remembers an event with its data until the player can react to it
void bainterrupt_addPending(PlayerState *self, s32 event) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (self->unkC0->queue[i].event == event) {
            return;
        }
    }
    for (i = 0; i < 5; i++) {
        if (self->unkC0->queue[i].event == 0) {
            self->unkC0->queue[i].event = event;
            self->unkC0->queue[i].unk18 = self->unkC0->unk18;
            self->unkC0->queue[i].unk0 = self->unkC0->unk0;
            self->unkC0->queue[i].unk4 = self->unkC0->unk4;
            self->unkC0->queue[i].unk14 = self->unkC0->unk14;
            ml_vec3f_copy(self->unkC0->queue[i].position, self->unkC0->position);
            return;
        }
    }
}

// sends the first remembered event again
void bainterrupt_updatePending(PlayerState *self) {
    s32 i;
    s32 event;

    for (i = 0; i < 5; i++) {
        if (self->unkC0->queue[i].event != 0) {
            bainterrupt_setFloatValue(self, self->unkC0->queue[i].unk0);
            bainterrupt_setSecondFloat(self, self->unkC0->queue[i].unk4);
            bainterrupt_setMarker(self, self->unkC0->queue[i].unk14);
            bainterrupt_setValue(self, self->unkC0->queue[i].unk18);
            bainterrupt_setPosition(self, self->unkC0->queue[i].position);
            event = self->unkC0->queue[i].event;
            self->unkC0->queue[i].event = 0;
            bs_checkInterrupt(self, event);
            return;
        }
    }
}

f32 bainterrupt_getFloatValue(PlayerState *self) {
    return self->unkC0->unk0;
}

f32 bainterrupt_getSecondFloat(PlayerState *self) {
    return self->unkC0->unk4;
}

ActorMarker* bainterrupt_getMarker(PlayerState *self) {
    return self->unkC0->unk14;
}

s32 bainterrupt_getValue(PlayerState *self) {
    return self->unkC0->unk18;
}

s32 bainterrupt_getSecondValue(PlayerState *self) {
    return self->unkC0->unk1C;
}

s32 bainterrupt_getThirdValue(PlayerState *self) {
    return self->unkC0->unk20;
}


void bainterrupt_getPosition(PlayerState *arg0, f32 *arg1)
{
  f32 *new_var;
 do { new_var = arg1; } while (0);
  ml_vec3f_copy(new_var, new_var = arg0->unkC0->position);
}

void bainterrupt_handleInterrupt(PlayerState *arg0) {
    s32 temp_v0;

    temp_v0 = bs_getInterruptType(arg0);
    switch (temp_v0) {
    case 0xF:
    case 0x13:
    case 0x26:
    case 0x2A:
    case 0x30:
        bainterrupt_addPending(arg0, temp_v0);
        break;
    case 0x27:
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x4D:
    case 0x62:
    case 0x63:
    case 0x6B:
    case 0x6C:
    case 0x7C:
    case 0x7D:
    case 0x81:
    case 0x89:
    case 0x91:
    case 0x98:
    case 0x9A:
        bainterrupt_applyDefaultReaction(arg0);
        return;
    }
    bs_setInterruptResponse(arg0, 1);
    bs_setState(arg0, 0);
}


s32 func_80099B54(PlayerState *arg0) {
    bs_setStoredRidePropId((u32) ((*(s32 *)((s8 *)(actorList_getFromMarker(bainterrupt_getMarker(arg0))) + 0x6C)) << 0xB) >> 0x14);
    return _badata_getRideState(arg0);
}

// reacts to the event the player received
void bainterrupt_applyDefaultReaction(PlayerState *self) {
    s32 result;
    s32 state;
    s32 nextState;
    s32 damage;
    s32 character;
    s32 pad[2];
    f32 position[3];
    s32 eggType;
    ActorMarker *marker;
    s16 map[2]; // the current one, then the one from the event
    s16 entrance[2];
    s32 transformation;
    s32 isOther;

    result = 1;
    nextState = 0;
    state = bs_getCurrentState(self);
    switch (bs_getInterruptType(self)) {
        case 0x39:
            baflag_set(self, 0x25);
            baflag_set(self, 0x2E);
            baflag_set(self, 0x24);
            nextState = _badrone_entrypoint_24(self);
            result = 2;
            break;
        case 0x5E:
            baflag_set(self, 0x25);
            baflag_set(self, 0x3A);
            baflag_set(self, 0x24);
            _bafpctrl_setFlags(self, 6, 1);
            nextState = _badrone_entrypoint_24(self);
            result = 2;
            break;
        case 0x69:
            baflag_set(self, 0x24);
            if (bs_matchesCurrentStateType(self, 9)) {
                baflag_set(self, 0x2F);
                baflag_set(self, 0x30);
                _bafpctrl_setFlags(self, 0xE, 1);
                result = 2;
                break;
            }
            nextState = _badrone_entrypoint_24(self);
            result = 2;
            break;
        case 0xA:
            result = 2;
            nextState = _badrone_entrypoint_28(self);
            break;
        case 0x51:
            if (func_8008DD90(self)) {
                break;
            }
            bainterrupt_setValue(self, 1);
            // fallthrough
        case 0x6A:
            damage = bainterrupt_getValue(self);
            if (damage != 0) {
                player_affectCurrentHealth(self, -damage);
            }
            if (player_getCurrentHealth(self) == 0) {
                nextState = bainterrupt_getHealthDependentState(self, 1);
                result = 2;
                break;
            }
            nextState = _badrone_entrypoint_17(self);
            result = 2;
            break;
        case 0x52:
            damage = bainterrupt_getValue(self);
            if (damage != 0) {
                player_affectCurrentHealth(self, -damage);
            }
            if (player_getCurrentHealth(self) == 0) {
                nextState = bainterrupt_getHealthDependentState(self, 1);
                result = 2;
                break;
            }
            nextState = _badrone_entrypoint_20(self, self->unkC0->position, 2);
            result = 2;
            break;
        case 0x6F:
            nextState = _badrone_entrypoint_18(self, (s32)self->unkC0->unk14);
            result = 2;
            break;
        case 0x6B:
            _bafpctrl_setEnabled(self, 0);
            if (player_isFirstPersonActive(self)) {
                player_setOwnViewportModelEnabled(self, 1);
            }
            if (player_isSelected(self) && player_getTransformation(self) != 0x11 && !player_inFirstPState(self) && !gcbound_isCameraSelected(self->unk184)) {
                character = _character_findCharOfTransform(0x11);
                if (character != -1) {
                    character_checkInterrupt(character, 0x94);
                }
            }
            result = 2;
            break;
        case 0x6C:
            _bafpctrl_setEnabled(self, 1);
            if (player_isFirstPersonActive(self)) {
                player_setOwnViewportModelEnabled(self, 0);
            }
            if (!bs_isUncontrolled(self) && !bs_hasCurrentStateFlags(self, 0x10) && !bs_hasCurrentStateFlags(self, 8) && _bafpctrl_getState(self) == 3) {
                _bafpctrl_forceExitFirstPerson(self);
            }
            result = 2;
            break;
        case 0x5D:
            if (self->unkC0->unk18 != 0) {
                baflag_set(self, 0x39);
                result = 2;
                break;
            }
            baflag_clear(self, 0x39);
            result = 2;
            break;
        case 0x2F:
            nextState = _badrone_entrypoint_20(self, self->unkC0->position, 1);
            result = 2;
            break;
        case 0x92:
            player_affectCurrentHealth(self, -1);
            nextState = _badrone_entrypoint_20(self, self->unkC0->position, 1);
            result = 2;
            break;
        case 0x24:
            if (func_8008DD90(self)) {
                break;
            }
            bainterrupt_setPositionFromSource(self, 0);
            nextState = _badata_entrypoint_27(self);
            result = 2;
            break;
        case 0x23:
            if (func_8008DD90(self)) {
                break;
            }
            bainterrupt_setPositionFromSource(self, 1);
            nextState = _badata_entrypoint_27(self);
            result = 2;
            break;
        case 0x2D:
        case 0x98:
            bainterrupt_setPositionFromSource(self, 3);
            if (player_inWater(self) && bs_matchesCurrentStateType(self, 0xB)) {
                nextState = 0xA2;
                result = 2;
                break;
            }
            nextState = _badata_entrypoint_27(self);
            result = 2;
            break;
        case 0x89:
            _babounce_setBounceMarker(self, self->unkC0->unk14);
            result = 2;
            break;
        case 0x68:
            bainterrupt_setPositionFromSource(self, 3);
            nextState = _badrone_entrypoint_22(self, self->unkC0->position);
            result = 2;
            break;
        case 0x45:
            if (character_includedInTransformMask(self->unk184, 0x201)) {
                nextState = 0x120;
                result = 2;
                break;
            }
            nextState = bainterrupt_getHealthDependentState(self, 1);
            result = 2;
            break;
        case 0x57:
            _bacough_setMode(self, 1);
            result = 2;
            break;
        case 0x56:
            _bacough_setMode(self, 2);
            result = 2;
            break;
        case 0x44:
            nextState = 0x11F;
            result = 2;
            break;
        case 0x13:
            player_affectCurrentHealth(self, -999);
            // fallthrough
        case 0xB:
            bainterrupt_pushBackAndDamage(self);
            nextState = bainterrupt_getHealthDependentState(self, 0);
            result = 2;
            break;
        case 0x26:
            player_affectCurrentHealth(self, -999);
            _basudie_startGlobalDeath(self);
            _basudie_updateControlMode(self);
            result = 2;
            break;
        case 0x19:
            nextState = func_8009F354(self);
            result = 2;
            break;
        case 0x11:
            nextState = 0x54;
            result = 2;
            break;
        case 0x4D:
            _bababykaz_unlockControls(self);
            result = 2;
            break;
        case 0x7C:
            nextState = _badrone_entrypoint_19(self);
            result = 2;
            break;
        case 0x4C:
            _baduo_startClockwork(self, self->unkC0->position);
            result = 2;
            break;
        case 0x3E:
            _baduo_spawnAtPosition(self, self->unkC0->position);
            result = 2;
            break;
        case 0x3C:
            _baduo_spawnMumbo(self, self->unkC0->position);
            result = 2;
            break;
        case 0x3F:
            _baduo_spawnGoldenGoliath(self, self->unkC0->position, self->unkC0->unk0);
            result = 2;
            break;
        case 0x5F:
            player_setEggSelectionState(self, self->unkC0->unk0);
            result = 2;
            break;
        case 0x2B:
            baflag_set(self, 0x38);
            _bashoes_setTargetYaw(self, self->unkC0->unk0);
            if (!bs_hasStateFlags(self, state, 0x40)) {
                nextState = func_8009F354(self);
            }
            result = 2;
            break;
        case 0x29:
            baflag_set(self, 0x37);
            _bashoes_setTargetYaw(self, self->unkC0->unk0);
            if (!bs_hasStateFlags(self, state, 0x40)) {
                nextState = func_8009F354(self);
            }
            result = 2;
            break;
        case 0x1A:
            baflag_set(self, 0x10);
            _bashoes_setTargetYaw(self, self->unkC0->unk0);
            if (!bs_hasStateFlags(self, state, 0x40)) {
                nextState = func_8009F354(self);
            }
            result = 2;
            break;
        case 0x1B:
            baflag_set(self, 0xE);
            player_setLongLegDuration(self, self->unkC0->unk0);
            nextState = func_8009F354(self);
            result = 2;
            break;
        case 0x47:
            marker = bainterrupt_getMarker(self);
            _suegg_getOwnerInfo(marker, position, &eggType);
            bainterrupt_setValue(self, _gcegg_getDamage(eggType) + 2);
            if (player_getDamageState(self) == 3) {
                break;
            }
            if (func_8008DD90(self)) {
                break;
            }
            bainterrupt_setPositionFromSource(self, 0);
            if (event_sendToActorByMarker(marker, 0x1C, self->unk184) != 1) {
                player_affectCurrentHealth(self, -1);
            }
            nextState = bainterrupt_getHealthDependentState(self, 0);
            result = 2;
            break;
        case 0x1F:
            if (player_getDamageState(self) == 3) {
                break;
            }
            if (func_8008DD90(self)) {
                break;
            }
            if (!player_isInterruptible((u8 *)self)) {
                break;
            }
            // fallthrough
        case 0x31:
            bainterrupt_setPositionFromSource(self, 2);
            player_affectCurrentHealth(self, -1);
            nextState = bainterrupt_getHealthDependentState(self, 0);
            result = 2;
            break;
        case 0x21:
            if (player_getDamageState(self) == 3) {
                break;
            }
            if (func_8008DD90(self)) {
                break;
            }
            // fallthrough
        case 0x33:
            bainterrupt_setPositionFromSource(self, 0);
            if (event_sendToActorByMarker(self->unkC0->unk14, 0x1C, self->unk184) != 1) {
                player_affectCurrentHealth(self, -1);
            }
            nextState = bainterrupt_getHealthDependentState(self, 0);
            result = 2;
            break;
        case 0x4E:
            if (player_getDamageState(self) == 3) {
                break;
            }
            bainterrupt_setPositionFromSource(self, 1);
            player_affectCurrentHealth(self, -bainterrupt_getValue(self));
            if (self->deathmatch != NULL) {
                if (player_getCurrentHealth(self) == 0) {
                    event_sendToActorsOfType(0x2C4, 0x70, bainterrupt_getThirdValue(self) | (self->unk184 << 4));
                }
                if (player_getTransformation(self) == 6) {
                    nextState = _badata_getHurtState(self);
                    result = 2;
                    break;
                }
                nextState = bainterrupt_getHealthDependentState(self, 0);
                result = 2;
                break;
            }
            nextState = bainterrupt_getHealthDependentState(self, 0);
            result = 2;
            break;
        case 0x20:
            if (player_getDamageState(self) == 3) {
                break;
            }
            bainterrupt_setPositionFromSource(self, 1);
            player_affectCurrentHealth(self, -1);
            nextState = bainterrupt_getHealthDependentState(self, 0);
            result = 2;
            break;
        case 0x2E:
            bainterrupt_setPositionFromSource(self, 3);
            player_affectCurrentHealth(self, -1);
            nextState = bainterrupt_getHealthDependentState(self, 0);
            result = 2;
            break;
        case 0x91:
            nextState = _badrone_entrypoint_21(self);
            result = 2;
            break;
        case 0x40:
            _baduo_setCanSwap(self, 1);
            result = 2;
            break;
        case 0x84:
            if (!player_startCooldownDialog(self, self->unkC0->unk18)) {
                break;
            }
            result = 2;
            break;
        case 0x14:
            nextState = 5;
            result = 2;
            break;
        case 0x60:
            bs_setSplitStatus(1);
            _baduo_setState(self, 1);
            func_800A0CF4(self, 1);
            player_setTransformation(self, 1);
            func_800A3904(self, 1);
            break;
        case 0x35:
            baflag_set(self, 0x1A);
            nextState = func_8009F354(self);
            result = 2;
            break;
        case 0x4:
        case 0x5:
            _baduo_setCanSplit(self, 0);
            _baduo_setCanSwap(self, 0);
            result = 2;
            break;
        case 0x3A:
            if (player_isSplitUp(self)) {
                _baduo_setCanSwap(self, 1);
                result = 2;
                break;
            }
            _baduo_setSoloSpawnPosition(self, self->unkC0->position);
            _baduo_setSoloSpawnYaw(self, self->unkC0->unk0 + 180.0f);
            _baduo_setCanSplit(self, 1);
            result = 2;
            break;
        case 0x3B:
            if (!player_isSplitUp(self)) {
                break;
            }
            _baduo_setCanSwap(self, 1);
            _baduo_setSoloSpawnPosition(self, self->unkC0->position);
            result = 2;
            break;
        case 0x41:
            _baduo_setCanSwap(self, 0);
            result = 2;
            break;
        case 0x95:
            bs_getReturnLocation(&map[0], &entrance[0]);
            map[1] = bainterrupt_getValue(self);
            entrance[1] = bainterrupt_getSecondValue(self);
            if (map[0] != map[1] || entrance[0] != entrance[1]) {
                bs_addReturnLocation(map[1], entrance[1]);
            }
            result = 2;
            break;
        case 0x96:
            bs_removeReturnLocation();
            result = 2;
            break;
        case 0x97:
            player_restoreLastLocation(self);
            result = 2;
            break;
        case 0x27:
            nextState = func_80099B54(self);
            result = 2;
            break;
        case 0x34:
            nextState = _badrone_entrypoint_26(self);
            result = 2;
            break;
        case 0xC:
            transformation = activePlayer_getTransformation();
            isOther = !(transformation == 1) && !(transformation == 0xA);
            if (bs_getControlState(self)) {
                break;
            }
            if (isOther) {
                break;
            }
            if (baflag_isTrue(self, 0xF)) {
                break;
            }
            if (player_isStable(self)) {
                break;
            }
            nextState = 0x4F;
            result = 2;
            break;
        case 0x3D:
            _baduo_removeMumbo(self);
            result = 2;
            break;
        case 0x1E:
            if (!func_8008D630(self)) {
                break;
            }
            result = 2;
            nextState = _badata_entrypoint_29(self);
            break;
        case 0x1D:
            if (!func_8008D630(self)) {
                break;
            }
            result = 2;
            nextState = _badata_getAlternateRestState(self);
            break;
        case 0x1C:
            if (!func_8008D630(self)) {
                break;
            }
            result = 2;
            nextState = _badata_getFirstPersonRestState(self);
            break;
        case 0x15:
            result = 2;
            if (bs_getStateType(self, state) == 9) {
                nextState = 0x24;
            } else {
                switch (player_getMovementMode(self)) {
                    case 1:
                        nextState = 0x2D;
                    break;
                    case 2:
                        nextState = 0x2B;
                    break;
                    case 0:
                        if (player_isStable(self)) {
                        nextState = _badata_entrypoint_34(self);
                    } else {
                        nextState = _badata_entrypoint_24(self);
                    }
                    break;
                }
            }
            baphysics_set_target_horizontal_velocity(self, 0.0f);
            baphysics_set_velocity(self, NULL);
            break;
        case 0x25:
            result = 2;
            nextState = _badata_getFirstPersonRestState(self);
            break;
        case 0x93:
            _bafpctrl_forceExitFirstPerson(self);
            result = 2;
            break;
        case 0x8A:
            player_selectEggType(self, self->unkC0->unk18);
            result = 2;
            break;
        case 0x38:
            result = 2;
            nextState = 0xB5;
            break;
        case 0x59:
            _basquash_start(self, 1);
            nextState = bainterrupt_applyHealthReaction(self, 0);
            break;
        case 0x5A:
            _basquash_start(self, 1);
            nextState = bainterrupt_applyHealthReaction(self, 1);
            break;
        case 0x9A:
            _basquash_start(self, 1);
            break;
        case 0x5B:
            _basquash_start(self, 2);
            nextState = bainterrupt_applyHealthReaction(self, 0);
            break;
        case 0x5C:
            _basquash_start(self, 2);
            nextState = bainterrupt_applyHealthReaction(self, 1);
            break;
        case 0xF:
            baflag_set(self, 6);
            nextState = func_8009F354(self);
            result = 2;
            break;
        case 0x30:
            player_affectCurrentHealth(self, -999);
            baflag_set(self, 6);
            nextState = func_8009F354(self);
            result = 2;
            break;
        case 0x37:
            nextState = _badrone_entrypoint_27(self);
            result = 2;
            break;
        case 0x2A:
            result = 2;
            nextState = func_8009F354(self);
            baflag_set(self, 0x14);
            break;
        case 0x49:
            baflag_set(self, 2);
            result = 2;
            break;
        case 0x4A:
            baflag_set(self, 1);
            result = 2;
            break;
        case 0x61:
            _bsfirstp_checkInterrupt(self);
            return;
        case 0x8B:
            nextState = 0x42;
            result = 2;
            break;
        case 0x62:
            player_setFirstPersonActive(self, 1);
            player_setOwnViewportModelEnabled(self, 0);
            result = 2;
            break;
        case 0x63:
            player_setFirstPersonActive(self, 0);
            player_setOwnViewportModelEnabled(self, 1);
            result = 2;
            break;
        case 0x66:
            player_startDroneToActor(self, self->unkC0->position, self->unkC0->unk14);
            result = 2;
            break;
        case 0x67:
            _bainvisible_start(self, self->unkC0->unk0);
            result = 2;
            break;
        case 0x7D:
            if (self->deathmatch != NULL) {
                _badeathmatch_updateInventory(self, _badeathmatch_getInterruptItem(self->unkC0->unk18), self->unkC0->unk1C);
                result = 2;
                break;
            }
            inventory_addValue(self->unkC0->unk18, self->unkC0->unk1C);
            result = 2;
            break;
        case 0x8C:
            player_setFallPosition(self);
            break;
    }
    bs_setInterruptResponse(self, result);
    bs_setState(self, nextState);
}

void bainterrupt_updateHeldActorResponse(PlayerState *arg0) {
    s32 sp2C;
    s32 sp28;
    s32 sp24;

    sp2C = player_getTransformation(arg0);
    sp28 = 1;
    sp24 = 0;
    switch (bs_getInterruptType(arg0)) {
    case 0x12:
        if (baflag_isFalse(arg0, 0xF) && bastatetimer_isDone(arg0, 0) && (sp2C == 1 || sp2C == 0xA)) {
            sp28 = 2;
            player_throwHeldActor(arg0, player_getHeldProp(arg0));
        }
        break;
    case 8:
        sp24 = 0x3C;
        sp28 = 2;
        break;
    default:
        _bahold_release(arg0);
        bainterrupt_applyDefaultReaction(arg0);
        return;
    }
    bs_setState(arg0, sp24);
    bs_setInterruptResponse(arg0, sp28);
}

void bainterrupt_reset(PlayerState *self) {
    s32 i;

    self->unkC0->unk18 = 0;
    self->unkC0->unk14 = NULL;
    ml_vec3f_clear(self->unkC0->position);
    for (i = 0; i < 5; i++) {
        self->unkC0->queue[i].event = 0;
    }
}

void bainterrupt_setFloatValue(PlayerState* arg0, f32 arg1) {
    arg0->unkC0->unk0 = arg1;
}
void bainterrupt_setSecondFloat(PlayerState* arg0, f32 arg1) {
    arg0->unkC0->unk4 = arg1;
}

void bainterrupt_setMarker(PlayerState* arg0, ActorMarker* arg1) {
    arg0->unkC0->unk14 = arg1;
}

void bainterrupt_setValue(PlayerState* arg0, s32 arg1) {
    arg0->unkC0->unk18 = arg1;
}

void bainterrupt_setSecondValue(PlayerState* arg0, s32 arg1) {
    arg0->unkC0->unk1C = arg1;
}

void func_8009AD38(PlayerState* arg0, s32 arg1) {
    arg0->unkC0->unk20 = arg1;
}

void bainterrupt_setPosition(PlayerState *arg0, f32 *arg1) {
    ml_vec3f_copy(arg0->unkC0->position, arg1);
}
