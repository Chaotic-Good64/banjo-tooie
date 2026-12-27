#define MERGE_OWN_func_800CC338
#include "core2/1EE5DF0.h"
s32 gcbound_findPointInRegion();

extern s32 D_80136F60;
extern s32 D_80136F64;
extern f32 D_80136F50[3];

s32 player_getDistanceSqFromActor(Actor *);
f32 actor_getCollisionScale(Actor *);
f32 ml_getYawBetween(f32[3], f32[3]);
void character_getCoords(s32, f32[3]);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
void player_pushOutOfModelCylinder(Actor *, f32 *, f32);
f32 sqrtf(f32);

#define D_80136F50_unkC (((s16 *)D_80136F50)[6])
#define D_80136F50_unkE (((s16 *)D_80136F50)[7])
typedef struct { s32 list[8]; s32 count; s32 next; } Struct_80136F68;
extern Struct_80136F68 D_80136F68;
int position_isWithinRangeOf(f32 *, f32, f32 *);
int ml_vec3f_within_horizontal_distance(f32 *, f32, f32 *);
void ml_getAnglesBetween(f32 *, f32 *, f32 *);
void actor_turnToPosition(f32 *, f32, s32, f32 *);
void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
f32 ml_vec3f_dot_product(f32 *, f32 *);
s32 activePlayer_pushOutOfSphere(f32 *, f32, f32);
f32 actor_getBoundingSphere(Actor *, f32 *);
void player_pushAllOutOfSphere(Actor *, f32 *, f32, f32);
void func_80102BF8(Actor *, f32, f32, f32);
f32 func_80102D78(Actor *, f32 *);
void activePlayer_getCoords(f32 *);
void camera_getCoords(f32 *);
int func_800DB9B0(void);
void player_getAnglesFromActor(Actor *, f32 *);
s32 character_getHitSphereCount(u32);
f32 character_getHitSphere(u32, f32 *, s32);
s32 ml_isSphereTouchingSphere(f32 *, f32, f32 *, f32);
void func_8010D600(f32 *);

void character_getCoords(s32, f32[3]);

              /* extern */
                            /* extern */
                     /* extern */
void character_pushOutOfCylinder(s32, f32 *, f32, f32, f32);

int ml_isPointInCylinder(f32*, f32, f32, f32, f32*);

int ml_isPointInCylinder(f32*, f32, f32, f32, f32*);

extern s32 D_80136F8C;

extern s16 D_80136F5C;

extern s16 D_80136F5E;

s32 character_pushOutOfSphere(s32, f32 *, f32, f32);
              /* extern */
                             /* extern */
s32 character_canInterrupt(s32);
                             /* extern */
s32 actor_hasFlags(Actor *, s32);



s32 actor_isWithinActiveRegion(void *arg0) {
    u32 temp_v0;
    u32 temp_v1;

    temp_v0 = (*(u32 *)((s8 *)(arg0) + 0x70));
    temp_v1 = temp_v0 >> 0x19;
    if (temp_v1 == 0) {
        return 1;
    }
    return (gcbound_findPointInRegion(D_80136F50, temp_v1 - 1, ((u32) (temp_v0 << 0x16) >> 0x1A) - 1) + 1) != 0;
}

typedef struct {
    u8 pad0[0x70];
    u32 unk70;
} Struct_1EE5DF0_arg0;

s32 actor_isCharacterWithinRegion(Struct_1EE5DF0_arg0 *arg0, s32 arg1) {
    u8 pad_stack[8];
    f32 sp1C;
    u32 temp_v0;

    if (((u32) arg0->unk70 >> 0x19) == 0) {
        return 1;
    }
    character_getCoords(arg1, &sp1C);
    temp_v0 = arg0->unk70;
    return (gcbound_findPointInRegion(&sp1C, (temp_v0 >> 0x19) - 1, ((u32) (temp_v0 << 0x16) >> 0x1A) - 1, arg0) + 1) != 0;
}

int actor_isWithinRegionHeightRange(Actor *actor, f32 range) {
    if (actor->unk70_25 == 0) {
        return TRUE;
    }
    return actor->position[1] + range > D_80136F50[1] && actor->position[1] - range < D_80136F50[1] && gcbound_findPointInRegion(D_80136F50, actor->unk70_25 - 1, actor->unk70_4 - 1) + 1 != 0;
}

int actor_isPositionWithinRegionHeightRange(Actor *actor, f32 *pos, f32 arg2, f32 arg3) {
    if (actor->unk70_25 == 0) {
        return TRUE;
    }
    return D_80136F50[1] < pos[1] + arg2 && pos[1] + arg3 < D_80136F50[1] && gcbound_findPointInRegion(D_80136F50, actor->unk70_25 - 1, actor->unk70_4 - 1) + 1 != 0;
}

s32 player_getDistanceSqFromActor(Actor *actor) {
    f32 diff[3];

    ml_getdiff_vec3f(diff, actor->position, D_80136F50);
    return ml_vec3f_dot_product(diff, diff);
}

s32 player_getDistanceFromActor(Actor *actor) {
    return sqrtf(player_getDistanceSqFromActor(actor));
}
           /* extern */

void player_pushActiveOutOfCylinder(f32 *arg0, f32 arg1, f32 arg2, f32 arg3) {
    s32 sp24;
    s32 temp_v0;

    sp24 = character_getActiveIndex();
    arg3 -= 30.0f;
    if (bs_getSplitStatus() == 3) {
        temp_v0 = _character_findCharOfTransform(0xA);
        if (temp_v0 >= 0) {
            character_pushOutOfCylinder(temp_v0, arg0, arg1, arg2, arg3);
        }
    }
    character_pushOutOfCylinder(sp24, arg0, arg1, arg2, arg3);
}

void func_8010C820(Actor *actor, s32 arg1, s32 arg2) {
    player_pushActiveOutOfCylinder(actor->position, arg1, 0.0f, arg2 + 30);
}

void player_pushOutOfModelCylinder(Actor *actor, f32 *pos, f32 arg2) {
    f32 temp_f2 = actor->unk8A * actor->scale;
    f32 temp_f12 = actor->unk88 * actor->scale;
    u32 temp_v0 = (u16) actor->unk62;
    f32 temp_f14 = actor->scale * temp_v0 * arg2;

    if (temp_v0 != 0) {
        player_pushActiveOutOfCylinder(pos, temp_f2, temp_f12, temp_f14);
    }
}

void player_pushOutOfActorBody(Actor *actor, f32 *arg1) {
    player_pushOutOfModelCylinder(actor, arg1, actor_getCollisionScale(actor));
}

void player_setClimbParams(Actor *actor, f32 *arg1, f32 arg2) {
    player_pushOutOfModelCylinder(actor, arg1, arg2);
}

void player_pushOutOfActorSphere(Actor *actor) {
    f32 pos[3];
    s32 pad;
    f32 t;

    t = actor_getBoundingSphere(actor, pos);
    activePlayer_pushOutOfSphere(pos, 0.0f, actor_getCollisionScale(actor) * t);
}

s32 func_8010C9B0(f32 *pos, s32 range) {
    if (D_80136F50_unkE == 0) {
        return 0;
    }
    return position_isWithinRangeOf(pos, range, D_80136F50);
}

s32 player_isPointInTargetCylinder(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if ((*(s16 *)((s8 *)(D_80136F50) + 0xE)) == 0) {
        return 0;
    }
    return ml_isPointInCylinder(arg0, (f32) arg1, (f32) arg2, (f32) arg3, D_80136F50);
}

s32 actor_isWithinHorizontalRangeOfPlayer(f32 *pos, s32 range) {
    if (D_80136F50_unkE == 0) {
        return 0;
    }
    return ml_vec3f_within_horizontal_distance(pos, range, D_80136F50);
}

s32 player_isCachedWithinRange(f32 *pos, s32 range) {
    if (D_80136F50_unkC == 0) {
        return 0;
    }
    return position_isWithinRangeOf(pos, range, D_80136F50);
}

s32 player_isCachedInCylinder(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if ((*(s16 *)((s8 *)(D_80136F50) + 0xC)) == 0) {
        return 0;
    }
    return ml_isPointInCylinder(arg0, (f32) arg1, (f32) arg2, (f32) arg3, D_80136F50);
}

s32 player_isCachedWithinHorizontalRange(f32 *pos, s32 range) {
    if (D_80136F50_unkC == 0) {
        return 0;
    }
    return ml_vec3f_within_horizontal_distance(pos, range, D_80136F50);
}

f32 character_getTargetSphere(s32 id, f32 *pos) {
    character_getCoords(id, pos);
    pos[1] += 60.0f;
    return 90.0f;
}

s32 func_8010CC10(f32 *pos, f32 range)
{
  s32 pad;
  s32 i;
  f32 sp34[3];
  f32 radius;
  D_80136F68.count = 0;
  D_80136F68.next = 0;
  for (i = 0; i < character_getMaxCharacters(); i++)
  {
    if (func_800F6438(i))
    {
      radius = character_getTargetSphere(i, sp34);
      if (position_isWithinRangeOf(pos, range + radius, sp34))
      {
        D_80136F68.list[D_80136F68.count] = i;
        D_80136F68.count++;
      }
    }
  }

  return D_80136F68.count;
}

void func_8010CCE0(void) {
    D_80136F8C = 0;
}

s32 func_8010CCEC(void) {
    s32 ret;

    if (D_80136F68.next >= D_80136F68.count) {
        return -1;
    }
    ret = D_80136F68.list[D_80136F68.next];
    D_80136F68.next++;
    return ret;
}

f32 func_8010CD28(Actor *actor) {
    return ml_getYawBetween(actor->position, D_80136F50);
}

f32 player_getCharacterYawFromActor(Actor *actor, u32 character) {
    f32 coords[3];

    character_getCoords(character, coords);
    return ml_getYawBetween(actor->position, coords);
}

int player_isInActorViewAngle(Actor *actor, f32 arg1, f32 arg2) {
    f32 rotation[2];

    player_getAnglesFromActor(actor, rotation);
    rotation[0] = mlAbsF(ml_balancedNormalizeAngle_f(actor->rotation[0] - rotation[0]));
    return mlAbsF(ml_balancedNormalizeAngle_f(actor->rotation[1] - rotation[1])) < arg2 && rotation[0] < arg1;
}

void player_getAnglesFromActor(Actor *actor, f32 *yaw) {
    ml_getAnglesBetween(actor->position, D_80136F50, yaw);
    *yaw = 360.0f - *yaw;
}

void player_turnActorToward(f32 *arg0, s32 arg1, s32 arg2) {
    actor_turnToPosition(arg0, arg1, arg2, D_80136F50);
}

void player_easeActorYawToward(Actor *actor) {
    f32 pos[3];

    func_8010D600(pos);
    *(f32 *)((u8 *)actor + 0x54) = func_80102D78(actor, pos);
    func_80102BF8(actor, 0.1f, 4.0f, 180.0f);
}

s32 player_isHitSphereNearActor(Actor *actor, s32 range) {
    f32 position[3];
    u32 index;
    s32 count;
    s32 i;

    index = character_getActiveIndex();
    count = character_getHitSphereCount(index);
    for (i = 0; i < count; i++) {
        if (ml_isSphereTouchingSphere(actor->position, range, position, character_getHitSphere(index, position, i))) {
            return TRUE;
        }
    }
    return FALSE;
}


s32 player_isHitSphereNearPoint(f32 *arg0, s32 arg1, s32 arg2) {
    u32 index;
    s32 count;
    f32 sp54[3];
    s32 i;
    f32 sp44[3];

    index = character_getActiveIndex();
    count = character_getHitSphereCount(index);
    ml_vec3f_copy(sp44, arg0);
    sp44[1] += (f32)arg1;
    for (i = 0; i < count; i++) {
        if (ml_isSphereTouchingSphere(sp44, (f32)arg2, sp54, character_getHitSphere(index, sp54, i))) {
            return 1;
        }
    }
    return 0;
}

void player_predictPosition(s32 arg0, f32 *arg1, f32 arg2) {
    f32 sp34[3];
    f32 sp28[3];
    f32 sp1C[3];
    f32 scale = 1.0f / time_getDelta();

    character_getCoords(arg0, sp28);
    character_getBodyPointPosition(arg0, 8, sp34);
    ml_getdiff_vec3f(sp1C, sp28, sp34);
    ml_vec3f_apply_scale(sp1C, arg2 * scale);
    ml_vec3f_sum(arg1, sp28, sp1C);
}

void player_predictBodyPointPosition(s32 arg0, f32 *arg1, f32 arg2, s32 arg3) {
    f32 sp44[3];
    f32 sp38[3];
    f32 sp2C[3];
    f32 sp20[3];
    f32 scale = 1.0f / time_getDelta();

    character_getCoords(arg0, sp38);
    character_getBodyPointPosition(arg0, 8, sp44);
    character_getBodyPointPosition(arg0, arg3, sp20);
    ml_vec3f_subtract(sp20, sp38);
    ml_getdiff_vec3f(sp2C, sp38, sp44);
    ml_vec3f_apply_scale(sp2C, arg2 * scale);
    ml_vec3f_sum(arg1, sp38, sp2C);
    ml_vec3f_add(arg1, sp20);
}


void player_cacheActiveState(void) {
    activePlayer_getCoords(D_80136F50);
    D_80136F5C = func_80090128();
    D_80136F5E = activePlayer_canReadInput();
    D_80136F60 = activePlayer_getTransformation();
    D_80136F64 = activePlayer_getMoveCategory();
}

s16 player_hasTarget(void) {
    return D_80136F5C;
}

s16 player_canCachedPlayerReadInput(void) {
    return D_80136F5E;
}

void player_getCachedCoords(f32* dst) {
    ml_vec3f_copy(dst, &D_80136F50);
}

s32 player_getCachedTransformation()
{
    return D_80136F60;
}

s32 player_getCachedMoveCategory()
{
    return D_80136F64;
}

s32 player_findCharacterNotInMask(s32 mask) {
    s32 index;
    s32 i;

    index = character_getActiveIndex();
    if (index == -1) {
        return -1;
    }
    if (func_800F6438(index) && !character_includedInTransformMask(index, mask)) {
        return index;
    }
    for (i = 0; i < 8; i++) {
        if (i == index) {
            continue;
        }
        if (func_800F6438(i) && !character_includedInTransformMask(i, mask)) {
            return i;
        }
    }
    return -1;
}

s32 ml_clipSegmentToCylinder(f32 *, f32 *, f32 *, f32, f32, f32 *, f32 *);

s32 player_findCharacterHitBySegment(f32 arg0[3], f32 arg1[3], f32 arg2, s32 arg3) {
    f32 sp9C[3];
    f32 sp90[3];
    f32 sp84[3];
    f32 sp78[3];
    s32 pad[2];
    f32 var_f24;
    s32 i;

    ml_vec3f_copy(sp90, arg0);
    ml_vec3f_copy(sp84, arg1);
    var_f24 = 120.0f;
    for (i = 0; i < character_getMaxCharacters(); i++) {
        if (func_800F6438(i) && i != arg3) {
            character_getCoords(i, sp9C);
            var_f24 += arg2 * 2;
            sp9C[1] -= arg2;
            if (ml_clipSegmentToCylinder(sp90, sp84, sp9C, 55.0f + arg2, var_f24, sp78, sp78)) {
                return i;
            }
        }
    }
    return -1;
}

s32 ml_isVectorInCone(f32 *, f32 *, f32, f32);
f32 ml_getConeCosLimit(f32 *, f32 *, f32, f32);
f32 character_getBoundingSphere(s32, f32 *);
s32 func_800F6438(u32);
f32 ml_vec3f_magnitude_sq(f32[3]);

s32 player_findCharacterInCone(f32 arg0[3], f32 arg1[3], f32 arg2, f32 arg3, s32 arg4) {
    s32 best;
    s32 i;
    f32 sp74[3];
    f32 sp68[3];
    f32 distance;
    f32 *unused = &distance;
    f32 temp_f0;
    f32 sp50[3];

    ml_vec3f_copy(sp50, arg1);
    temp_f0 = ml_getConeCosLimit(arg0, sp50, arg2, arg3);
    best = -1;
    arg3 = 100000000.0f;
    for (i = 0; i < character_getMaxCharacters(); i++) {
        if (func_800F6438(i) && i != arg4) {
            character_getBoundingSphere(i, sp74);
            ml_getdiff_vec3f(sp68, sp74, arg0);
            if ((distance = ml_vec3f_magnitude_sq(sp68)) < arg3 && ml_isVectorInCone(sp68, sp50, arg2, temp_f0)) {
                best = i;
                arg3 = distance;
            }
        }
    }
    if (best == -1) {
        return -1;
    }
    return best;
}

s32 func_8010D5DC(s32 arg0,s32 arg1)
{
    return event_sendToActorByMarker(arg0,0x32,arg1);
}

void func_8010D600(f32 *pos) {
    if (player_hasTarget()) {
        activePlayer_getCoords(pos);
        return;
    }
    camera_getCoords(pos);
}

void camera_getTargetPosition(f32 *pos) {
    if (player_hasTarget() && !func_800DB9B0()) {
        activePlayer_getCoords(pos);
        return;
    }
    camera_getCoords(pos);
}

void player_pushAllOutOfActorSphere(Actor *actor) {
    f32 pos[3];
    s32 pad;
    f32 t;

    t = actor_getBoundingSphere(actor, pos);
    player_pushAllOutOfSphere(actor, pos, 0.0f, actor_getCollisionScale(actor) * t);
}
                      /* extern */

void player_pushAllOutOfSphere(Actor *arg0, f32 *arg1, f32 arg2, f32 arg3) {
    s32 var_s0;

    var_s0 = 0;
    do {
        if ((func_800F6438(var_s0) != 0) && ((character_canInterrupt(var_s0) == 0) || (actor_hasFlags(arg0, 1) != 0))) {
            character_pushOutOfSphere(var_s0, arg1, arg2, arg3);
        }
        var_s0 += 1;
    } while (var_s0 != 8);
}
