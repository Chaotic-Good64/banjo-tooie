#include "core2/1E68670.h"

s32 player_getActionPriority(void)
{
	return 0x1;
}


typedef struct {
    u8 pad0[0x184];
    s32 unk184;
} Struct_1E68670_arg0;

void player_startDroneToActor(Struct_1E68670_arg0 *arg0, s32 arg1, ActorMarker *arg2) {
    Actor *sp1C;

    sp1C = actorList_getFromMarker(arg2);
    character_resetDrone(arg0->unk184);
    func_800F49A8(arg0->unk184, 1);
    character_setDroneCallback(arg0->unk184, func_8010D5DC, (s32) sp1C->marker);
    character_droneToPositionAtSpeed(arg0->unk184, (s32) sp1C->position, 500.0f);
}

s32 player_getConditionalAction(s32 arg0, s32 arg1) {
	if (arg0 != 0)
	{
		return arg1;
	}
	return 0;
}

s32 player_canHitActor(Actor *actor, s32 player) {
    switch (bs_getCurrentState(character_getPlayerState(player))) {
        case BS_STATE_F_BBUSTER:
            return actor->unk74_19 == 0;
        case 0x13:
            return actor->unk74_16 == 0;
        default:
            return 1;
    }
}

void player_hitActorsWithSphere(PlayerState *, f32 *, f32, s32);

void player_hitActorsInSphere(PlayerState *arg0, f32 arg1) {
    f32 sp1C[3];

    player_getCoords(arg0, sp1C);
    player_hitActorsWithSphere(arg0, sp1C, arg1, 0x270);
}

void collision_setSource(s32, s32);
void actor_hitActorsInSphereAsMarker(f32 *, f32, s32, void *, s32, ActorMarker *, s32);
void collision_clearSource(void);

void player_hitActorsWithSphere(PlayerState *arg0, f32 *arg1, f32 arg2, s32 arg3) {
    collision_setSource(1, *(s32 *)((u8 *)arg0 + 0x184));
    actor_hitActorsInSphereAsMarker(arg1, arg2, 2, player_canHitActor, *(s32 *)((u8 *)arg0 + 0x184), player_getHeldMarker(arg0), arg3);
    collision_clearSource();
}

s32 player_getActionForTarget(PlayerState *self, ActorMarker *marker) {
    s32 result;
    s32 state = bs_getCurrentState(self);
    s32 isAllowed;

    switch (player_getTransformation(self)) {
        case 2:
            return player_getConditionalAction(baflag_isTrue(self, 0x3C), 9);
        case 0xD:
            if (state == 0xF7) {
                return player_getConditionalAction(baflag_isTrue(self, 0x2C), 0xF);
            }
            return 0;
        case 0xE:
            if (state == 0xFC) {
                return player_getConditionalAction(baflag_isTrue(self, 0x2B), 0xE);
            }
            if (state == 0xFB) {
                return player_getConditionalAction(baflag_isTrue(self, 0x2D), 0x10);
            }
            return 0;
        case 0xF:
            if (state == 0x10E) {
                return player_getConditionalAction(baflag_isTrue(self, 0x32), 0x11);
            }
            return 0;
        case 0x10:
            return 0x12;
        case 0xB:
            switch (state) {
                case 0xC2:
                case 0xC4:
                    return player_getConditionalAction(baflag_isTrue(self, 0x36), 0x15);
                case 0x18A:
                case 0x18B:
                    return 0x19;
            }
            if (baflag_isTrue(self, 0x35)) {
                if (marker != NULL) {
                    if (player_isTargetWithinViewAngles(self, actorList_getFromMarker(marker)->position, 90.0f)) {
                        return 0x14;
                    }
                    return 0;
                }
                return 0x14;
            }
            return 0;
        case 9:
            isAllowed = baflag_isTrue(self, 0x3B);
            result = !func_8008E92C(self);
            if (isAllowed && result) {
                return 0x16;
            }
            return 0;
        case 0x12:
            if (marker != NULL && _bstrexsmall_isNearFacingPosition(self, actorList_getFromMarker(marker)->position)) {
                return 0x18;
            }
            return 0;
        case 0x13:
            if (marker != NULL && _bstrexlarge_isNearTarget(self, actorList_getFromMarker(marker)->position)) {
                return 0x17;
            }
            return 0;
    }
    if (**(u8 **) ((u8 *) self + 0x18) != 0) {
        return 3;
    }
    switch (state) {
        case 0x189:
            return player_getConditionalAction(baflag_isTrue(self, 0x3E), 0xD);
        case 0xE4:
            return player_getConditionalAction(baflag_isTrue(self, 0x28), 0xC);
        case 0xA9:
            return 5;
        case 0xB6:
            return player_getConditionalAction(baflag_isTrue(self, 0x22), 0xB);
        case 0xF:
            return player_getConditionalAction(baflag_isTrue(self, 0x21), 1);
        case 0x13:
            return player_getConditionalAction(baflag_isTrue(self, 0x20), 2);
        case 0xB4:
            return player_getConditionalAction(baflag_isTrue(self, 0x20), 2);
        case 0x2A:
            return player_getConditionalAction(baflag_isTrue(self, 0x1C), 3);
        case 6:
            if (marker != NULL && !player_isFacingPosition(self, actorList_getFromMarker(marker)->position, 90.0f)) {
                return 0;
            }
            result = player_getConditionalAction(baflag_isTrue(self, 0x1F), 4);
            if (result) {
                return result;
            }
            return 8;
        case 0x11:
            if (marker != NULL && !player_isFacingPosition(self, actorList_getFromMarker(marker)->position, 60.0f)) {
                return 0;
            }
            return player_getConditionalAction(baflag_isTrue(self, 0x2A), 5);
        case 0x1A:
        case 0x1B:
        case 0x1C:
        case 0x1D:
        case 0x1E:
        case 0xA4:
        case 0xA5:
            return 6;
        case 0x31:
            return player_getConditionalAction(baflag_isTrue(self, 0x29), 7);
        case 5:
        case 0x3D:
            if (baphysics_get_vertical_velocity(self) < 0.0f && !player_isStable(self)) {
                return 0xA;
            }
        case 0x2F:
            if (baphysics_get_vertical_velocity(self) < -1400.0f && !player_isStable(self)) {
                return 0xA;
            }
        case 0x124:
            return player_getConditionalAction(baflag_isTrue(self, 0x33), 0x13);
        case 0x18A:
            return 0x19;
    }
    return 0;
}

s32 player_getTargetAction(PlayerState *arg0, ActorMarker *arg1) {
    s32 v = player_getActionForTarget(arg0, arg1);

    if ((v == 0xB) && baflag_isTrue(arg0, 0x26)) {
        return v;
    }
    if ((v == 1) && baflag_isTrue(arg0, 0x27)) {
        return v;
    }
    return 0;
}

s32 player_tryPickupProp(PlayerState *arg0, s32 arg1, s32 arg2) {
    ActorMarker *marker = (*(Actor **) arg2)->marker;
    ActorMarker *held;
    Actor *heldActor;

    held = _bahold_getMarker(arg0);
    if (held != NULL) {
        heldActor = actorList_getFromMarker(held);
    }
    if (held != NULL && arg1 != heldActor->unk6C_9) {
        return 0;
    }
    player_setHeldProp(arg0, arg1);
    if (!inventory_hasZeroItems(inventory_getInventIdFromPropId(arg1))) {
        activePlayer_checkInterrupt(0x12);
    } else {
        return 0;
    }
    *(Actor **) arg2 = actorList_getFromMarker(marker);
    return 1;
}

void player_spawnHeldActor(s32 arg0, u32 arg1) {
    PlayerState *self;
    Actor *actor;
    f32 position[3];

    self = character_getPlayerState(arg0);
    player_getMidpointBetweenRefPoints(self, position);
    actor = actor_spawnWithYaw_f32(arg1, position, yaw_get(self));
    actor->unk64_23 = TRUE;
    _bahold_attach(self, actor->marker);
    if (!bs_hasCurrentStateFlags(self, 0x400)) {
        bs_setState(self, 0x3A);
    }
}



void player_throwHeldActor(PlayerState *arg0, s32 arg1)
{
  ActorMarker *sp1C;
  Actor *sp18;
  sp1C = _bahold_getMarker(arg0);
  sp1C = sp1C;
  if (sp1C != NULL)
  {
    sp1C = sp1C;
    sp1C = sp1C;
    sp18 = actorList_getFromMarker(sp1C);
  }
  if ((sp1C != NULL) && (arg1 == (((u32) ((*((s32 *) (((s8 *) sp18) + 0x6C))) << 0xB)) >> 0x14)))
  {
    _bahold_attach(arg0, sp1C);
    return;
  }
  _chbaddiesetup_addCallbackWithTwoArgs(&player_spawnHeldActor, (ActorMarker *) arg0->unk184, player_getHeldProp(arg0));
}

void player_findPropPosition(s32 arg0, enum props_e arg1, Actor *arg2) {
    f32 sp1C[3];

    _nodeprop_getPosition(_nodeprop_findByActorIdAndActorPosition(arg1, arg2), sp1C);
    func_800A3514(arg0, sp1C);
}

void inventory_incrementByProp(s32 arg0, PropId arg1) {
	inventory_incrementValue(inventory_getInventIdFromPropId(arg1));
}

void player_consumeHeldProp(PlayerState *arg0, enum props_e arg1)
{
  ActorMarker *sp1C;
  Actor *sp18;
  Actor *temp_v0_2;
  ActorMarker *temp_v0;
  ActorMarker **new_var2;
  ActorMarker *var_a0;
  int new_var;
 goto dummy_label_673692; dummy_label_673692: ;
  new_var = 0x14;
  temp_v0 = _bahold_getMarker(arg0);
  var_a0 = temp_v0;
  if (temp_v0 != NULL)
  {
    sp1C = temp_v0;
    temp_v0_2 = actorList_getFromMarker(var_a0);
    new_var2 = &sp1C;
    var_a0 = *new_var2;
    sp18 = temp_v0_2;
  }
  if ((var_a0 != NULL) && (arg1 == (((u32) ((*((s32 *) (((s8 *) sp18) + 0x6C))) << 0xB)) >> new_var)))
  {
    _bahold_release(arg0);
  }
  inventory_decrementValue(inventory_getInventIdFromPropId(arg1));
}

s32 inventory_getValueByProp(s32 arg0, PropId arg1) {
	return inventory_getValue(inventory_getInventIdFromPropId(arg1));
}

void inventory_showValueByProp(s32 arg0, PropId arg1)
{
	inventory_showValue(inventory_getInventIdFromPropId(arg1));
}

void player_getActorPosition(ActorMarker* arg0, f32* arg1)
{
	ml_vec3f_copy(arg1, actorList_getFromMarker(arg0)->position);
}
