#include "common.h"

typedef struct {
    u16 anim;
    u16 unk2;
    f32 duration;
} QuicksandAnim;

typedef struct {
    f32 time;
    f32 pitch; //-1: player reaction, -2: sound effect 0xB, otherwise the pitch of the sound
} QuicksandSound;

extern QuicksandAnim D_808012A4_chquicksandbaddy[];
extern u32 D_808012E0_chquicksandbaddy[];
extern u32 D_808012F0_chquicksandbaddy[];
extern u32 D_80801300_chquicksandbaddy[];
extern u32 D_80801310_chquicksandbaddy[];
extern QuicksandSound D_80801320_chquicksandbaddy[10];

s32 _gccubesearch_findPropsByActorId(s32, Prop **, s32);
s32 _subaddieDll_updateActorSurface(Actor *);
void _subaddieDll_entrypoint_4(Actor *, u32);
void _subaddieaudioquick_playSound(Actor *, f32 *, u32 *);
s32 _subaddieaudioquick_playAtAnimTimes(Actor *, f32 *, u32 *, u32 *);
s32 _subaddieskeleton_getBonePosition(Actor *, s32, f32 *);
void _nodeprop_getPosition(Prop *, f32 [3]);
s32 activePlayer_getCurrentHealth(void);
void actorMarker_mark_delete(ActorMarker *);
f32 actor_getAnimTimer(Actor *);
s32 actor_isAnimAt(Actor *, f32);
s32 actor_isAnimStopped(Actor *);
void camera_getCoords(f32 *);
u32 character_getActiveIndex(void);
void character_getCoords(s32, f32 *);
f32 character_getGroundHeight(s32);
s32 character_isStable(s32);
s32 collision_findLineHit(f32 *, f32 *, f32 *, s32);
f32 collision_getFloorHeight(f32 *, f32, f32, s32);
void sfxsource_playPackedAtPosition(u32, f32 *, u32);
s32 gcbound_findPointInRegion(f32 *, s32, s32);
f32 *func_800CC63C(s32, s32);
f32 ml_getYawBetween(f32 *, f32 *);
s32 character_pushOutOfSphere(s32, f32 *, f32, f32);
s32 character_getFloorSurfaceType(s32);
int character_isUsingWonderwing(s32);
s32 character_checkInterrupt(s32, u32);
s32 character_checkInterruptWithValue(s32, s32, s32);
s32 character_checkInterruptWithPositionAndValue(s32, s32, f32 *, s32);
u32 *actor_resizeAdditionalMem(Actor *, u32, u32);
void actor_setAnimTimer(Actor *, f32);
void func_80102424(Actor *, s32);
void actor_updateMarkerTransform(Actor *);
f32 actor_getModelRadius(Actor *);
void player_getCachedCoords(f32 *);
s32 map_getCurrent(void);
void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
void ml_vec3f_add(f32 *, f32 *);
void ml_vec3f_apply_scale(f32 *, f32);
void ml_vec3f_clear(f32 vec[3]);
void ml_vec3f_copy(f32 *, f32 *);
f32 ml_vec3f_distance_sq(f32 *, f32 *);
void ml_vec3f_getVecFromYaw(f32 *, f32, f32);
f32 rand_f(void);
f32 rand_fBounded(f32, f32);
void soundEffect_play(s32);
f32 timer_countUp(f32 *);
s32 timer_reachedZero_dupe(f32 *);

void chquicksandbaddy_spawnSandParticle(s32, f32 *);
f32 chquicksandbaddy_getFloorHeight(Actor *);
s32 chquicksandbaddy_isPathClear(Actor *, f32 *, f32 *);
s32 chquicksandbaddy_isPlayerTargetable(Actor *);
void chquicksandbaddy_spawnSandParticles(f32 *, f32, s32);
s32 chquicksandbaddy_getMapColor(u8 *);
s32 chquicksandbaddy_findNearestPoint(Actor *, f32 *);

void chquicksandbaddy_init(Actor *actor) {
    Prop *props[3];
    s32 count;
    s32 i;
    f32 (*pos)[3];

    count = _gccubesearch_findPropsByActorId(0x510, props, 3);
    if (count != 0) {
        pos = (f32 (*)[3])actor_resizeAdditionalMem(actor, 1, 0x24);
        for (i = 0; i < count; i++) {
            _nodeprop_getPosition(props[i], pos[i]);
        }
        for (; i < 3; i++) {
            ml_vec3f_clear(pos[i]);
        }
    }
    if (!_subaddieDll_updateActorSurface(actor)) {
        actorMarker_mark_delete(actor->marker);
        return;
    }
    actor->actorDataf[7] = actor->position[1];
    actor->unk58 = 0.2f;
    actor->actorDataf[3] = 0;
    actor->unk54 = 0;
    actor->unk54 = actor->position[1] - chquicksandbaddy_getFloorHeight(actor);
    actor->actorDataf[4] = rand_fBounded(20.0f, 30.0f);
    actor->unk64_16 = 0;
}

void chquicksandbaddy_update(Actor *actor) {
    f32 playerPosition[3];
    f32 cameraPosition[3];
    f32 nearest[3];
    f32 target[3];
    s32 pad;
    s32 i;

    switch (actor->unk70_10) {
        case 1:
            player_getCachedCoords(playerPosition);
            if (timer_reachedZero_dupe(&actor->actorDataf[4])) {
                camera_getCoords(cameraPosition);
                actor->rotation[1] = ml_getYawBetween(actor->position, cameraPosition);
                func_80102424(actor, 6);
            }
            if (chquicksandbaddy_isPlayerTargetable(actor)) {
                if (character_isUsingWonderwing(character_getActiveIndex())) {
                    actor->actorData[5] = 1;
                } else {
                    actor->actorData[5] = 0;
                }
                if (character_checkInterrupt(character_getActiveIndex(), 0x34)) {
                    ml_vec3f_copy(actor->position, playerPosition);
                    _subaddieaudioquick_playSound(actor, actor->position, D_808012E0_chquicksandbaddy);
                    _subaddieDll_entrypoint_4(actor, 1);
                    character_getCoords(character_getActiveIndex(), actor->position);
                    actor->position[1] = character_getGroundHeight(character_getActiveIndex()) + actor->unk54;
                    if (activePlayer_getCurrentHealth() == 1) {
                        func_80102424(actor, 5);
                        actor->actorDataf[4] = actor->unk58 = 0.0f;
                    } else {
                        func_80102424(actor, 2);
                        actor->unk58 = 0.5f;
                    }
                }
            } else if (actor->actorDataf[7] < playerPosition[1]) {
                actor->unk58 = 0.2f;
                if (timer_reachedZero_dupe(&actor->actorDataf[3])) {
                    actor->actorDataf[3] = 0.5f;
                    if (character_getFloorSurfaceType(character_getActiveIndex()) != 0x14 && character_isStable(character_getActiveIndex())) {
                        playerPosition[1] = character_getGroundHeight(character_getActiveIndex());
                        ml_vec3f_copy(actor->actorDataf, playerPosition);
                        actor->unk64_20 = TRUE;
                    }
                }
            } else {
                actor->unk58 = 0.2f;
            }
            break;
        case 2:
            if (timer_reachedZero_dupe(&actor->unk58)) {
                _subaddieaudioquick_playSound(actor, actor->position, D_808012F0_chquicksandbaddy);
                if ((map_getCurrent() == 0xB9 || map_getCurrent() == 0xC4) && chquicksandbaddy_isPathClear(actor, actor->position, actor->actorDataf)) {
                    character_checkInterruptWithPositionAndValue(character_getActiveIndex(), 0x52, actor->actorDataf, actor->actorData[5] ? 0 : 1);
                    actor->unk64_19 = TRUE;
                } else if (chquicksandbaddy_findNearestPoint(actor, nearest) != -1) {
                    character_checkInterruptWithPositionAndValue(character_getActiveIndex(), 0x52, nearest, actor->actorData[5] ? 0 : 1);
                    actor->unk64_19 = TRUE;
                } else {
                    character_checkInterruptWithValue(character_getActiveIndex(), 0x6A, actor->actorData[5] ? 0 : 1);
                    actor->unk64_19 = FALSE;
                }
                actor->unk74_30 = FALSE;
                actor->unk79_4 = 0;
                actor->unk50 = 0.0f;
                actor->unk58 = 1.0f;
                func_80102424(actor, 3);
            }
            break;
        case 3:
            if (timer_reachedZero_dupe(&actor->unk58)) {
                if (actor->unk64_19) {
                    character_getCoords(character_getActiveIndex(), target);
                } else {
                    camera_getCoords(target);
                }
                actor->rotation[1] = ml_getYawBetween(actor->position, target);
                func_80102424(actor, 4);
                if (!actor->unk74_30 || actor->unk79_4 < 6) {
                    ml_vec3f_copy(actor->position, func_800CC63C(actor->unk70_25 - 1, actor->unk70_4 - 1));
                    actor->position[1] = chquicksandbaddy_getFloorHeight(actor);
                }
            } else if (!actor->unk74_30 || actor->unk79_4 < 6) {
                f32 start[3];
                f32 end[3];
                f32 normal[3];
                f32 previous[3];
                f32 yaw;
                s32 pad1;
                s32 pad2;

                actor->unk74_30 = TRUE;
                for (i = 0; i < 3; i++) {
                    yaw = actor->unk79_4 * 60.0f;
                    ml_vec3f_copy(start, actor->position);
                    start[1] += 60.0f;
                    ml_vec3f_getVecFromYaw(end, yaw, actor_getModelRadius(actor));
                    ml_vec3f_add(end, start);
                    ml_vec3f_copy(previous, end);
                    if (collision_findLineHit(start, end, normal, 0)) {
                        ml_vec3f_apply_scale(normal, 300.0f);
                        ml_vec3f_add(normal, end);
                        ml_getdiff_vec3f(previous, end, previous);
                        ml_vec3f_add(actor->position, previous);
                        actor->position[1] = chquicksandbaddy_getFloorHeight(actor);
                        actor->unk74_30 = FALSE;
                        actor->unk79_4 = 0;
                        break;
                    }
                    if (gcbound_findPointInRegion(end, actor->unk70_25 - 1, actor->unk70_4 - 1) == -1) {
                        ml_vec3f_getVecFromYaw(normal, ml_getYawBetween(actor->position, func_800CC63C(actor->unk70_25 - 1, actor->unk70_4 - 1)), actor_getModelRadius(actor));
                        ml_vec3f_add(actor->position, normal);
                        actor->position[1] = chquicksandbaddy_getFloorHeight(actor);
                        actor->unk74_30 = FALSE;
                        actor->unk79_4 = 0;
                        break;
                    }
                    actor->unk79_4++;
                    actor->unk74_30 = (u8)(actor->unk74_30 & 1);
                    if (1) {
                    }
                }
            }
            actor_updateMarkerTransform(actor);
            break;
        case 4:
            character_pushOutOfSphere(character_getActiveIndex(), actor->position, actor->scale * 50.0f, actor->scale * 150.0f);
            _subaddieaudioquick_playAtAnimTimes(actor, actor->position, D_80801300_chquicksandbaddy, D_80801310_chquicksandbaddy);
            if (actor_isAnimAt(actor, 0.6f)) {
                sfxsource_playPackedAtPosition(0x7FFB5DB2, actor->position, 0xBB80190);
            } else if (actor_isAnimAt(actor, 0.69f)) {
                sfxsource_playPackedAtPosition(0x797B5DB2, actor->position, 0xBB80190);
            } else if (actor_isAnimAt(actor, 0.78f)) {
                sfxsource_playPackedAtPosition(0x731B5DB2, actor->position, 0xBB80190);
            } else if (actor_isAnimAt(actor, 0.87f)) {
                sfxsource_playPackedAtPosition(0x6CBB5DB2, actor->position, 0xBB80190);
            }
            if (actor_isAnimStopped(actor)) {
                actor->actorDataf[4] = rand_fBounded(20.0f, 30.0f);
                func_80102424(actor, 1);
                _subaddieDll_entrypoint_4(actor, 0);
                actor->unk58 = 0.2f;
            }
            break;
        case 5:
            actor->actorDataf[4] = actor->unk58;
            timer_countUp(&actor->unk58);
            for (i = 0; i < 10; i++) {
                if (D_80801320_chquicksandbaddy[i].time < actor->unk58 && actor->actorDataf[4] <= D_80801320_chquicksandbaddy[i].time) {
                    if (D_80801320_chquicksandbaddy[i].pitch == -1.0f) {
                        character_checkInterrupt(character_getActiveIndex(), 0x26);
                    } else if (D_80801320_chquicksandbaddy[i].pitch == -2.0f) {
                        soundEffect_play(0xB);
                    } else {
                        sfxsource_playPackedAtPosition((((u32)(D_80801320_chquicksandbaddy[i].pitch * 1023.0f) & 0x7FF) << 21) + 0x1B5DB2, actor->position, 0xBB80190);
                    }
                    break;
                }
            }
            break;
        case 6:
            if (actor_isAnimAt(actor, 0.09f)) {
                actor_setAnimTimer(actor, 0.91f);
                func_80102424(actor, 7);
            }
            break;
        case 7:
            if (actor_isAnimStopped(actor)) {
                actor->actorDataf[4] = rand_fBounded(20.0f, 30.0f);
                func_80102424(actor, 1);
            }
            break;
    }
    if (D_808012A4_chquicksandbaddy[actor->unk70_10].anim == 0x1E4) {
        actor->unk64_16 = TRUE;
        if (actor_isAnimAt(actor, 0.07f) || actor_isAnimAt(actor, 0.92f)) {
            f32 height = collision_getFloorHeight(actor->position, 500.0f, -500.0f, 0) + actor->unk54;

            chquicksandbaddy_spawnSandParticles(actor->position, height, 5);
            actor->position[1] = height;
            chquicksandbaddy_spawnSandParticle(0, actor->position);
        } else if (actor_getAnimTimer(actor) > 0.2f && actor_getAnimTimer(actor) < 0.55f && rand_f() < 0.5f) {
            f32 joint[3];

            _subaddieskeleton_getBonePosition(actor, 0x4D, joint);
            chquicksandbaddy_spawnSandParticles(joint, collision_getFloorHeight(joint, 500.0f, -500.0f, 0) + actor->unk54, 1);
        }
    } else {
        actor->unk64_16 = FALSE;
    }
}

f32 chquicksandbaddy_getFloorHeight(Actor *arg0)
{
  float new_var2;
  Actor *new_var;
 do { } while (0); new_var = arg0; new_var2 = collision_getFloorHeight(arg0->position, 500.0f, -500.0f, 0) + new_var->unk54; return new_var2;
}

typedef struct {
    u8 pad0[0x64];
    u32 pad64_21 : 11;
    u32 unk64_20 : 1;
    u32 pad64_0 : 20;
} Struct_chquicksandbaddy_CFC;

f32 mlAbsF(f32);

s32 chquicksandbaddy_isPathClear(Actor *this, f32 *arg1, f32 *arg2) {
    f32 c[3];

    if (!((Struct_chquicksandbaddy_CFC *)this)->unk64_20) {
        return 0;
    }
    if (4000000.0f < ml_vec3f_distance_sq(arg1, arg2)) {
        return 0;
    }
    if (500.0f < mlAbsF(arg2[1] - arg1[1])) {
        return 0;
    }
    if (collision_findLineHit(arg1, arg2, c, 0)) {
        return 0;
    }
    return 1;
}

s32 chquicksandbaddy_isPlayerTargetable(Actor *actor) {
    f32 pos[3];
    Actor *found[20];
    s32 count;
    s32 i;
    f32 dist;

    if (!actor_isWithinActiveRegion()) {
        return FALSE;
    }
    if (character_getFloorMarker(character_getActiveIndex())) {
        return FALSE;
    }
    if (!func_800F6E00(character_getActiveIndex())) {
        return FALSE;
    }
    if (!character_isStable(character_getActiveIndex())) {
        return FALSE;
    }
    count = _subaddiefind_findActorsByPropId(0x1EF, found, 20);
    character_getCoords(character_getActiveIndex(), pos);
    for (i = 0; i < count; i++) {
        if (actor != found[i] && actor->unk70_25 == found[i]->unk70_25) {
            dist = ml_vec3f_distance_sq(pos, actor->position);
            if (ml_vec3f_distance_sq(pos, found[i]->position) < dist) {
                return FALSE;
            }
        }
    }
    return timer_reachedZero_dupe(&actor->unk58) == 0;
}

s32 main_getFrameCountBits(s32);
s32 func_800B53A4(s32);
s32 particleEmitter_setColorRgba(s32, u8 *);
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
s32 particleEmitter_emitN(s32, s32);
extern s32 D_80801370_chquicksandbaddy;
extern u8 D_80801390_chquicksandbaddy;

void chquicksandbaddy_spawnSandParticle(s32 arg0, f32 *arg1)
{
  s32 sp24;
  s32 temp_v0;
  if (((rand_f() < 0.75f) && (chquicksandbaddy_getMapColor(&D_80801390_chquicksandbaddy) != 0)) && (main_getFrameCountBits(3) != 0))
  {
    temp_v0 = func_800B53A4(1);
    sp24 = temp_v0;
    func_800BABB8(temp_v0, arg1, 0, 2.0f, &D_80801370_chquicksandbaddy);
    particleEmitter_setColorRgba(sp24, &D_80801390_chquicksandbaddy);
    particleEmitter_emitN(sp24, 1);
  }
}

extern s32 D_80801394_chquicksandbaddy;
extern s32 D_808013D4_chquicksandbaddy;
extern s32 _chquicksandbaddy_spawnSandParticle;

void chquicksandbaddy_spawnSandParticles(f32 *arg0, f32 arg1, s32 arg2) {
    s32 temp_v0;

    if (chquicksandbaddy_getMapColor(&D_808013D4_chquicksandbaddy) != 0) {
        temp_v0 = func_800B53A4(arg2);
        func_800BABB8(temp_v0, arg0, arg0, 1.0f, &D_80801394_chquicksandbaddy);
        if (arg2 >= 2) {
            particleEmitter_setSpawnSphere(temp_v0, 0x32, 0x64);
        }
        particleEmitter_setColorRgba(temp_v0, &D_808013D4_chquicksandbaddy);
        particleEmitter_setMinHeight(temp_v0, (s16) (s32) arg1);
        particleEmitter_setPositionCallback(temp_v0, &_chquicksandbaddy_spawnSandParticle);
        particleEmitter_emitN(temp_v0, arg2);
    }
}

s32 chquicksandbaddy_getMapColor(u8 *arg0) {
    switch (map_getCurrent()) {
        case 0xB9:
        case 0xC4:
            arg0[0] = 200;
            arg0[1] = 160;
            arg0[2] = 50;
            return 1;
        case 0x100:
        case 0x10F:
        case 0x15C:
            arg0[0] = 180;
            arg0[1] = 180;
            arg0[2] = 180;
            return 1;
        case 0x106:
            arg0[0] = 50;
            arg0[1] = 160;
            arg0[2] = 50;
            return 1;
    }
    return 0;
}

s32 chquicksandbaddy_findNearestPoint(Actor *this, f32 *out)
{
  f32 (*mem)[3] = actor_getAdditionalMem(this, 1);
  s32 best = -1;
  f32 bestd;
  f32 d;
  s32 i;
  if (mem != NULL)
  {
    bestd = 0.0f;
    for (i = 0; i < 3; i++)
    {
      if (!ml_vec3f_is_not_zero(mem[i]))
      {
        break;
      }
      if (!(best == (-1)))
      {
 if (0) { }
        d = ml_vec3f_distance_sq(this->position, mem[i]);
        if (d < bestd)
        {
          bestd = d;
          best = i;
        }
      }
      else
      {
        best++;
        best--;
        bestd = ml_vec3f_distance_sq(this->position, mem[i]);
        best = i ^ 0;
      }
    }

    if (best != (-1))
    {
      ml_vec3f_copy(out, mem[best]);
    }
    return best;
  }
  return -1;
}

extern ActorData D_808013D8_chquicksandbaddy;
ActorData* chquicksandbaddy_getActorData()
{
    return &D_808013D8_chquicksandbaddy;
}
