#include "common.h"

typedef struct 
{
  u8 pad0[0x24];
  u32 unk24_22 : 10;
  u32 unk24_0 : 22;
} Struct_sucoasterhit_208;

typedef struct {
    u8 pad0[0x18];
    u32 pad18_28 : 4;
    u32 unk18_27 : 1;
    u32 pad18_0 : 27;
} Struct_sucoasterhit_1;

typedef struct {
    u8 pad0[0x14];
    u8 unk14;
    u8 pad15;
    u8 unk16;
    u8 pad17;
    u32 unk18_28 : 4;
    u32 unk18_27 : 1;
    u32 pad18_22 : 5;
    u32 unk18_21 : 1;
    u32 pad18_0 : 21;
} Struct_sucoasterhit;
typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Struct_sucoasterhit_sfx;
typedef struct {
    s32 unk0;
    Struct_sucoasterhit_sfx unk4[8];
    s32 unk44;
} Struct_sucoasterhit_data;

Struct_sucoasterhit_data *_sucoasterdata_getActorData(u32);
s32 _glhittableDll_getHitType(s32);
s32 _glhittableDll_getKnockback(s32);
s32 _glhittableDll_isSpecialHit(s32);
s32 _glhittableDll_getDamage(s32);
s32 _glhittableDll_getSpawnId(s32);
s32 character_hasStateInterruptHandler(s32);
void _suegg_getPreviousPosition(Actor *, f32 *);
void _suegg_getVelocity(Actor *, f32 *);
void character_getFirstHitSpherePosition(s32, f32 *);
f32 character_getYaw(u32);
s32 ml_getYawFromVector(f32 *, f32 *);
void _chbounce_spawnFromActor(s32, Actor *);
void _chfreezy_startFreeze(Actor *, s16 *);
void actorMarker_getRotation(ActorMarker *, s16 *);
void actor_spawnHitParticlesAtPosition(Actor *);
void actorMarker_setCollisionRadiusCallback(void *, Actor *);
f32 actorMarker_getCollisionRadius(ActorMarker *);
void _chbaddiesetup_addCallbackWithFiveArgs(void *, s32, s32, s32, s32, s32);
void func_80108EF4();
void _spawnQueue_bundleWithYaw_f32();
void func_80800870_sucoasterhit();
u8 sfxsource_playSoundList(u8, f32 *, s16 *);
void _subaddiejoy_playRumble(Actor *, f32, f32);
void _chbounce_setSpawnAngle(f32);
void _chbounce_setSpawnYaw(f32);
Actor *actorList_getFromMarker(ActorMarker *);
int actor_hasStateAnim(Actor *, s32);
s32 func_800F70EC(s32 arg0);
s32 ml_max_i(s32, s32);
s32 _sueggmisc_isEggActor(ActorMarker *);
void character_get_velocity_vec3f(s32, f32 *);
f32 ml_vec3f_magnitude_sq(f32[3]);
void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
void actorMarker_getPosition(ActorMarker *, f32 *);
void ml_vec3f_clear(f32 vec[3]);
f32 ml_getYawBetween(f32 *, f32 *);
f32 rand_fBounded(f32, f32);
f32 ml_normalizeAngle_f(f32);
void actor_spawnHitEffectAtCenter(Actor *, ActorMarker *);
void _chflamer_updateEvent(Actor *, ActorMarker *);
s32 actor_shouldDropReward(Actor *);
u32 character_getActiveIndex(void);
void actor_clearHitCallback(void);
void sfxsource_playPooled(s32, s32, f32[3], s32 *);
void sfxsource_setSfxId(u8, s32);
void sfxsource_setVolume(u8, s32);
void sfxsource_setPitch(u8, f32);
void sfxsource_play(u8);
s32 sfxsource_freeSfxsourceByIndex(u8);
void *actor_getAdditionalMem(Actor *, u32);
s32 timer_secondsToTicks(f32);
s32 _sucoaster_sendStateEvent(Actor *, s32, s32);
void _subaddierouteDll_updateRandomYaw(Actor *, void *, s32, u32, f32, s32, s32);
void actor_setAnimPaused(Actor *, s32);
void _sucoaster_pushPlayersAway(Actor *);
s32 _subaddievolume_getRandomPositions(Actor *, f32 (*)[3], s32, s32, s32 *);
void actor_getBoundingSphere(Actor *, f32 *);
s32 graphics_getWeatherEmitter(s32);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32 *);
s32 func_800E1610(s32, f32, f32, f32*);
void rumble_playEven(s32, f32, f32);

s32 sucoasterhit_adjustDamage(s32 arg0, Struct_sucoasterhit_208 *arg1, s32 arg2, s32 *arg3, s32 *arg4);
s32 sucoasterhit_spawnParticles(Actor *actor, u8 *arg1);

void sucoasterhit_startRoute(ActorMarker *marker, ActorMarker *other);
void sucoasterhit_handleContact(ActorMarker *marker, ActorMarker *other);
void sucoasterhit_handleImpact(ActorMarker *marker, ActorMarker *other);
void sucoasterhit_applyDamage(ActorMarker *marker, ActorMarker *other, s32 arg2);

void *D_80800CB0_sucoasterhit[5] = {
    sucoasterhit_startRoute,
    sucoasterhit_handleContact,
    sucoasterhit_handleImpact,
    sucoasterhit_applyDamage,
    NULL,
};

s32 D_80800CC4_sucoasterhit[6] = { 0x00130417, 0x000D010C, 0x01260016, 0x65900001, 0x03201388, 0x00000000 };
s16 D_80800CDC_sucoasterhit[6] = { 0x0206, 0x0001, 0x04E2, 0x09C4, 0x0007, 0x0000 };

s32 D_80800CE8_sucoasterhit[11] = {
    0x001D09CD, 0x00150000, 0x004C0022, 0x00190026, 0x004C0059, 0x00161000, 0x00180000, 0x00041E00,
    0x2300002B, 0x00400059, 0x00000000,
};

s32 D_80800D14_sucoasterhit[4] = { 0x002D00AF, 0x00FA0017, 0x0080011A, 0x00000000 };

void *sucoasterhit_getActorData(void) {
    return D_80800CB0_sucoasterhit;
}

void sucoasterhit_startRoute(ActorMarker *marker, ActorMarker *other) {
    Actor *actor = actorList_getFromMarker(marker);
    Struct_sucoasterhit *mem = actor_getAdditionalMem(actor, 0);

    if (actor->unk7A_2 || actor->unk74_24) {
        return;
    }
    actor->unk6C_0 = timer_secondsToTicks(2.0f);
    switch (actor->unk70_10) {
        case 2:
        case 9:
        case 0xE:
            break;
        default:
            if (!actor->unk64_29 && _sucoaster_sendStateEvent(actor, 3, 3) && (other->unk24_22 == 0)) {
                _subaddierouteDll_updateRandomYaw(actor, mem, mem->unk16, 0, 1.0f, 0x46, 0x78);
            }
            break;
    }
}

void sucoasterhit_handleContact(ActorMarker *marker, ActorMarker *other) {
    Actor *actor = actorList_getFromMarker(marker);
    Struct_sucoasterhit *mem;

    if (!actor->unk7A_2) {
        mem = actor_getAdditionalMem(actor, 0);
        if (other->unk24_22 == 0x27D) {
            if (actor->unk70_10 != 0xF) {
                _sucoaster_sendStateEvent(actor, 0xF, 4);
            }
            mem->unk18_27 = TRUE;
        } else if (actor_hasStateAnim(actor, 0xB)) {
            _sucoaster_sendStateEvent(actor, 0xB, 4);
        }
    }
}

void sucoasterhit_handleImpact(ActorMarker *marker, ActorMarker *other) {
    Actor *actor = actorList_getFromMarker(marker);

    if (!actor->unk7A_2) {
        _sucoaster_sendStateEvent(actor, 0xC, 5);
    }
}

s32 sucoasterhit_adjustDamage(s32 arg0, Struct_sucoasterhit_208 *arg1, s32 arg2, s32 *arg3, s32 *arg4)
{
  u32 id = arg1->unk24_22;
  s32 *new_var;
  int new_var2;
  s32 isZero = id == 0;
  new_var2 = arg1->unk24_22 == 0x27D;
  if (new_var2)
  {
    *arg3 *= 2;
    return 7;
  }
  ;
  if ((*arg4) == 0)
  {
    new_var = &(*arg3);
    id = *new_var;
 if (1) { } if (1) { } if (1) { } if (1) { }
    if ((id != 0) || isZero)
    {
      *arg3 = ml_max_i(1, *new_var);
      do
      {
      }
      while (0);
    }
    else
    {
      *arg3 = 0;
    }
  }
  return 0;
}

void sucoasterhit_applyDamage(ActorMarker *marker, ActorMarker *other, s32 arg2) {
    Actor *actor = actorList_getFromMarker(marker);
    s32 sp98 = _glhittableDll_getSpawnId(arg2);
    s32 knockback = _glhittableDll_getKnockback(arg2);
    s32 sp90 = _glhittableDll_getDamage(arg2);
    s32 index = _glhittableDll_getHitType(arg2);
    s32 flags;
    int defeated;
    int react;
    s32 damage;
    s32 isCharacter = other->unk24_22 == 0;
    Struct_sucoasterhit *mem = actor_getAdditionalMem(actor, 0);
    s32 character;
    f32 yaw;
    f32 position[3];
    f32 velocity[3];
    f32 velocityYaw;
    f32 positionYaw;
    Actor *egg;
    s32 unused;
    s16 position_s16[3];
    f32 characterYaw;
    f32 height;

    if (isCharacter) {
        character = other->unk18_5;
        if (!func_800F70EC(character) || !character_hasStateInterruptHandler(character)) {
            if (_glhittableDll_isSpecialHit(arg2)) {
                return;
            }
        }
    }
    flags = sucoasterhit_adjustDamage(actor, other, &knockback, &sp90, &index);
    if (sp90 == 0) {
        return;
    }
    damage = (flags & 1) ? sp90 : 100 / sp90;
    actor->unk5C[index] = ml_max_i(0, actor->unk5C[index] - damage);
    if (actor->unk5C[index] != 0 && !(flags & 1) && sp90 >= 2) {
        knockback /= 2;
    }
    defeated = index == 2 && actor->unk5C[index] == 0;
    if ((flags & 4) && !defeated) {
        knockback = 0;
    }
    if (knockback) {
        if (_sueggmisc_isEggActor(other)) {
            egg = actorList_getFromMarker(other);
            _suegg_getPreviousPosition(egg, position);
            _suegg_getVelocity(egg, velocity);
        } else if (isCharacter) {
            character_getFirstHitSpherePosition(other->unk18_5, position);
            character_get_velocity_vec3f(other->unk18_5, velocity);
            if (ml_vec3f_magnitude_sq(velocity) < 100.0f) {
                ml_vec3f_getVecFromYaw(velocity, character_getYaw(other->unk18_5), 200.0f);
            }
        } else {
            actorMarker_getPosition(other, position);
            ml_vec3f_clear(velocity);
        }
        positionYaw = ml_getYawBetween(position, actor->position);
        if (!ml_getYawFromVector(velocity, &velocityYaw)) {
            velocityYaw = positionYaw;
        }
        velocityYaw += rand_fBounded(-30.0f, 30.0f);
        yaw = ml_normalizeAngle_f(velocityYaw);
        _chbounce_setSpawnYaw(yaw);
        _chbounce_setSpawnAngle(yaw);
        _chbounce_spawnFromActor(knockback + 0xF, actor);
        actor->rotation[1] = actor->unk54 = ml_normalizeAngle_f(yaw + 180.0f);
    }
    react = !(flags & 2) || defeated;
    if (react) {
        switch (index) {
            case 2:
                actor_spawnHitEffectAtCenter(actor, other);
                if (other->unk24_22 != 0x26D) {
                    break;
                }
                _chflamer_updateEvent(actor, other);
                break;
            case 1:
                actor_spawnHitEffectAtCenter(actor, other);
                if (other->unk24_22 != 0x26E) {
                    break;
                }
                actorMarker_getRotation(other, position_s16);
                _chfreezy_startFreeze(actor, position_s16);
                break;
        }
    }
    if (sp90 != 0 && actor->unk70_10 == 9 && actor->marker->unk18_17 == 1) {
        actor_spawnHitParticlesAtPosition(actor);
        mem->unk18_21 = TRUE;
    }
    if (actor->unk5C[index] == 0 || index != 0) {
        if (actor->unk5C[index] != 0) {
            index--;
        }
        if (index != 2) {
            actor->unk5C[index] = 99;
        }
        if (index == 2 && sp98 && actor_shouldDropReward(actor)) {
            characterYaw = character_getYaw(character_getActiveIndex());
            actorMarker_setCollisionRadiusCallback(func_80108EF4, actor);
            height = actor->position[1] + actorMarker_getCollisionRadius(marker);
            _chbaddiesetup_addCallbackWithFiveArgs(_spawnQueue_bundleWithYaw_f32, sp98 + 2, *(s32 *)&actor->position[0], *(s32 *)&height,
                                        *(s32 *)&actor->position[2], *(s32 *)&characterYaw);
            actor_clearHitCallback();
        }
        switch (index) {
            case 0:
                sucoasterhit_startRoute(actor->marker, other);
                break;
            case 1:
                sucoasterhit_handleContact(actor->marker, other);
                break;
            case 2:
                sucoasterhit_handleImpact(actor->marker, other);
                break;
        }
    }
    if (react) {
        sfxsource_playPooled(1, actor->unk70_0, actor->position, D_80800CC4_sucoasterhit);
        _subaddiejoy_playRumble(actor, 1.0f, 0.25f);
    }
}

void func_80800870_sucoasterhit(actor, mem, arg2, arg3)
    Actor *actor;
    Struct_sucoasterhit *mem;
    s32 arg2;
    s32 arg3;
{
    Struct_sucoasterhit_data *data = _sucoasterdata_getActorData(mem->unk18_28);
    f32 volume;

    if (data->unk4[arg2].unk0 != 0) {
        if (arg3) {
            if (!actor->unk5F) {
                actor->unk5F = sfxsource_playSoundList(actor->unk5F, actor->position, D_80800CDC_sucoasterhit);
                volume = data->unk4[arg2].unk4 * 0.00390625f + rand_fBounded(-0.05f, 0.05f);
                sfxsource_setSfxId(actor->unk5F, data->unk4[arg2].unk0);
                sfxsource_setVolume(actor->unk5F, data->unk4[arg2].unk2);
                sfxsource_setPitch(actor->unk5F, volume);
            }
            if (actor->unk5F) {
                sfxsource_playSoundList(actor->unk5F, actor->position, NULL);
                sfxsource_play(actor->unk5F);
            }
        } else if (actor->unk5F) {
            sfxsource_freeSfxsourceByIndex(actor->unk5F);
            actor->unk5F = 0;
        }
    }
}

s32 sucoasterhit_updateRecovery(Actor *arg0) {
    Struct_sucoasterhit *sp2C;
    s32 temp_a0;
    int sp20;

    sp2C = actor_getAdditionalMem(arg0, 0);
    temp_a0 = sp2C->unk18_27;
    sp20 = temp_a0 || arg0->unk58 > 0.0f;
    if (temp_a0) {
        arg0->unk58 = 0.7f;
    }
    sp2C->unk18_27 = FALSE;
    func_80800870_sucoasterhit(arg0, sp2C, 4);
    if (!sp20) {
        actor_setAnimPaused(arg0, 0);
        _sucoaster_sendStateEvent(arg0, 3, 9);
        return 1;
    }
    arg0->position[0] += main_getFrameCountBits(1) ? -10.0f : 10.0f;
    arg0->position[2] += main_getFrameCountBits(1) ? 10.0f : -10.0f;
    _sucoaster_pushPlayersAway(arg0);
    sucoasterhit_spawnParticles(arg0, (u8 *)sp2C);
    return 0;
}

s32 sucoasterhit_spawnParticles(Actor *actor, u8 *arg1) {
    f32 sp60[20][3];
    f32 sp54[3];
    s32 count;
    s32 i;
    s32 emitter;
    s32 sp44;

    sp44 = arg1[0x14];
    count = _subaddievolume_getRandomPositions(actor, sp60, 1, 5, &sp44);
    arg1[0x14] = sp44;
    if (count > 0) {
        actor_getBoundingSphere(actor, sp54);
        emitter = graphics_getWeatherEmitter(0x12);
        func_800BABB8(emitter, NULL, NULL, 1.0f, D_80800CE8_sucoasterhit);
    }
    for (i = 0; i < count; i++) {
        func_800BABB8(emitter, sp60[i], sp54, 1.0f, D_80800D14_sucoasterhit);
    }
    return count >= 0;
}

void sucoasterhit_playImpact(Actor *actor) {
    if (_sucoasterdata_getActorData(((Struct_sucoasterhit *)actor_getAdditionalMem(actor, 0))->unk18_28)->unk44 & 2) {
        func_800E1610(0, 12.0f, 0.85f, actor->position);
        rumble_playEven(0, 1.5f, 0.4f);
        _subaddiejoy_playRumble(actor, 1.5f, 0.6f);
        event_sendToActor(actor, 0xB6, 0);
    }
}
