#include "core2/1E67DA0.h"

extern s32 D_80117CAC;
extern s32 D_80126CE0[][3];
extern f32 D_80126D08[];

s32 *func_8008ED70(void);
ActorMarker *actorMarker_newCollision(f32 *, s32, s32);
PlayerState *character_getPlayerState(s32);
s32 _glhittableDll_getHitFlags(s32);
s32 _glhittableDll_getHitType(s32);
s32 _glhittableDll_getDamage(s32);
void character_interruptWithMarker(s32, s32, ActorMarker *);
s32 character_tryActorDamageInterrupt(s32, s32, ActorMarker *);
void actor_spawnHitBurstAtCenter(Actor *, ActorMarker *);

s32 func_8008E4B0(void) {
    return sizeof(BaUnknownC);
}

s32 *player_getHitSphereRadii(PlayerState *self) {
    s32 i;
    for (i = 0; i < 3; i++) {
        self->unkC->unkC[i] = (s32)player_getHitSphereRadius(self, i);
    }
    return self->unkC->unkC;
}

void player_checkActorCollision(PlayerState* self, ActorMarker* arg1)
{
	Actor* temp_v0;
	s32 sp18;

	if ((!(arg1->unk18_16) ||
		((temp_v0 = actorList_getFromMarker(arg1), !(temp_v0->unk64_17)) && (!(temp_v0->unk7A_3) ||
			(_chbounce_entrypoint_10(temp_v0) == 0))))
		&& ((sp18 = _glhittableDll_findHitRule(self->unkC->unk0, arg1), (player_canReadInput(self) != 0)) ||
			(_glhittableDll_isHitTypeValid(sp18) == 0) ||
			(_glhittableDll_isSpecialHit(sp18) == 0))
		&& (_glhittableDll_dispatchHitType(self->unkC->unk0, arg1, sp18) == 0))
	{
		marker_callCollisionCallback(arg1, self->unkC->unk0, 0);
	}
}

void player_initCollisionMarker(PlayerState *self) {
    f32 position[3];

    player_getCoords(self, position);
    self->unkC->unk0 = actorMarker_newCollision(position, 1, 0);
    self->unkC->unk0->unk28_10 = TRUE;
    self->unkC->unk0->unk8 = (void *) func_8008ED70;
    self->unkC->unk0->unk18_5 = self->unk184;
    baflag_clear(self, BA_FLAG_8);
    self->unkC->unk18 = -1;
}

void player_freeCollisionMarker(PlayerState *arg0) {
    actorMarker_removeAndFree(arg0->unkC->unk0);
    arg0->unkC->unk0 = NULL;
}
/* Warning: struct ba_alarm_s is not defined (only forward-declared) */
/* Warning: struct ba_boost_s is not defined (only forward-declared) */
/* Warning: struct ba_buzz_s is not defined (only forward-declared) */
/* Warning: struct ba_van_s is not defined (only forward-declared) */
/* Warning: struct ba_wandglow_s is not defined (only forward-declared) */
/* Warning: struct ba_washer_s is not defined (only forward-declared) */
/* Warning: struct ba_wobble_s is not defined (only forward-declared) */

void player_checkCollisions(PlayerState* self)
{
	f32 sp4C[3];
	f32 temp_f0;
	s32 temp_a1;
	s32 temp_s0;
	s32 sp3C;
	s32 temp_v0_3;
	s32 temp_v0_4;
	s32 charIndex;

	s32 sp2C;

	s32 i;
	s32 i2;

	player_getCoords(self, sp4C);
	actorMarker_updateFloatPosition(sp4C, self->unkC->unk0);
	baflag_clear(self, BA_FLAG_8);
	if (!self->unkC->unk0->unk28_9 || bs_hasControlFlags(self, 8) == 0)
	{
		return;
	}

	if (map_hasSectionFlag(0x20) == 0)
	{
		if (player_isSelected(self) == 0)
		{
			charIndex = character_getActiveIndex();
			switch (character_getTransform(charIndex))
			{
			case TRANSFORM_9_FIRSTPERSON:
			{
				break;
			}
			case TRANSFORM_11_CLOCKWORK:
			{
				if (character_isUncontrolled(charIndex) != 0)
				{
					return;
				}
				break;
			}
			case TRANSFORM_B_KAZOOIE:
			{
				if (bs_getSplitStatus() == SPLIT_STATE_TALON_TORPEDO)
				{
					if (character_isUncontrolled(charIndex) != 0)
					{
						return;
					}
				}
				else
				{
					return;
				}
				break;
			}
			default:
				return;
			}
		}
	}
	else
	{
		temp_s0 = map_hasSectionFlag(8);
		sp3C = map_hasSectionFlag(0x4000);
		temp_v0_3 = baflag_isTrue(self, 0x3B);
		if ((temp_s0 != 0) && (sp3C != 0) && (temp_v0_3 != 0))
		{
			_bsfirstp_checkNearbyPlayers(self);
		}
	}
	collision_setSource(1, self->unk184);
	for (i = 0; i < 3; i++)
	{
		temp_f0 = player_getHitSphereRadius(self, i);
		if (temp_f0 != 0.0f)
		{
			D_80126D08[i] = temp_f0;
			player_getHitSpherePosition(self, i, D_80126CE0[i]);
		}
		else
		{
			break;
		}
	}
	//Get Number of actors being touched
	temp_v0_4 = actor_findWithinSpheres(self->unkC->unk0, D_80126CE0, D_80126D08, i);
	for (i2 = 0; i2 < temp_v0_4; i2++)
	{
		temp_a1 = player_getContactActor(i2, &sp2C);
		self->unkC->unk18 = sp2C;
		//This has the Player touching stuff
		player_checkActorCollision(self, temp_a1);
	}
	collision_clearSource();
	self->unkC->unk18 = -1;
}

s32 func_8008E92C(PlayerState* arg0) {
	return arg0->unkC->unk18;
}
ActorMarker* player_getHeldMarker(PlayerState* arg0)
{
	return arg0->unkC->unk0;
}

void player_disableCollision(PlayerState* arg0)
{
	arg0->unkC->unk0->unk28_9 = 0;
}

void player_enableCollision(PlayerState* arg0)
{
	arg0->unkC->unk0->unk28_9 = 1;
}

typedef struct { u8 pad0[0x28]; u32 pad_hi : 22; u32 flag : 1; u32 pad_lo : 9; } Struct_8008E974;
s32 player_isInterruptible(u8 *arg0) {
    return (**(Struct_8008E974 ***)(arg0 + 0xC))->flag ? 1 : 0;
}

void player_setHeldProp(PlayerState* arg0, s32 arg1)
{
	arg0->unkC->unk4 = arg1;
}

s32 player_getHeldProp(PlayerState* arg0) {
	return arg0->unkC->unk4;
}

s32 player_getHitSphereRadiiAndCount(PlayerState *arg0, s32 *arg1) {
    *arg1 = (s32) player_getHitSphereRadii(arg0);
    return 3;
}

// The player touched something that hurts: damage first, then the reaction.
void player_applyActorHit(ActorMarker *arg0, ActorMarker *arg1, s32 arg2) {
    s32 type;
    s32 damage;
    s32 reaction;
    s32 playerIndex;
    Actor *actor;
    PlayerState *player;
    s32 canHurt;
    s32 result;

    canHurt = (!game_isMultiplayer() || func_800F6774(character_getActiveIndex())) && !func_800F9184();
    damage = _glhittableDll_isSpecialHit(arg2);
    reaction = 0;
    actor = actorList_getFromMarker(arg1);
    playerIndex = arg0->unk18_5;
    player = character_getPlayerState(playerIndex);
    if (_glhittableDll_getDamage(arg2)) {
        baflag_set(player, BA_FLAG_8);
    }
    if ((player_getDamageState(player) == 3 || !character_hasStateInterruptHandler(playerIndex)) && damage != 0) {
        return;
    }
    type = _glhittableDll_getHitFlags(arg2);
    if (type > 0 && type < 6) {
        reaction = 2;
        damage = MAX(0, damage - 1);
    }
    if (type >= 7 && type < 12) {
        if (_glhittableDll_getDamage(arg2) < 2 || (_glhittableDll_getHitType(arg2) != -1 && actor->unk5C[_glhittableDll_getHitType(arg2)] != 0)) {
            reaction = 1;
        }
    }
    if (damage != 0 && canHurt) {
        if (_glhittableDll_isSpecialHit(arg2) == 3) {
            player_affectCurrentHealth(player, -0x3E7);
        } else {
            player_affectCurrentHealth(player, -damage);
        }
    }
    if (player_getCurrentHealth(player) == 0) {
        reaction = 2;
    }
    if (reaction == 2 && !canHurt) {
        return;
    }
    switch (reaction) {
        case 0:
            bainterrupt_setMarker(player, arg1);
            bs_checkInterrupt(player, 0x72);
            break;
        case 1:
            type = ml_clamp_i(type, 7, 11) - 7;
            result = event_sendToActor(actor, 0x50, (type << 16) | (playerIndex & 0xFFFF));
            if (result > 0) {
                type = ml_clamp_i(result - 1, 0, 4);
            }
            character_interruptWithMarker(playerIndex, type + 8, arg1);
            _bamotor_play(player, 0.8f, type + 0.2f, 0.3f);
            break;
        case 2:
            type = ml_clamp_i(type, 1, 5) - 1;
            result = event_sendToActor(actor, 0x50, (type << 16) | (playerIndex & 0xFFFF));
            if (result > 0) {
                type = ml_clamp_i(result - 1, 0, 4);
            }
            character_tryActorDamageInterrupt(playerIndex, type + 3, arg1);
            _bamotor_play(player, 1.0f, type + 0.3f, 0.5f);
            if (actor_getActorData(actor)->unk24w & 0x3000000) {
                actor_spawnHitBurstAtCenter(actor, player->unkC->unk0);
            }
            break;
    }
}

s32* func_8008ED70(void) {
	return &D_80117CAC;
}