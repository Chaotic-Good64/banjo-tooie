#include "core2/1EE4270.h"

f32 actor_getMinimumHeight(Actor *);
s32 actor_isBelowWorld(Actor *);
void actor_setShadow(Actor *, f32 *, f32 *, s32);


extern f32 D_80136F20[3];
extern f32 D_80136F30[3];
extern f32 D_80136F40[3];

s32 actor_isLineBlocked(Actor *arg0, f32 *arg1, s32 arg2, s32 arg3) {
    f32 sp3C[3];
    f32 sp30[3];
    u32 sp2C;
    s32 sp28;

    sp2C = actor_hasMarkerCollision(arg0);
    actor_disableMarkerCollision(arg0);
    sp3C[0] = arg1[0];
    sp3C[1] = arg1[1] + 4.0f;
    sp3C[2] = arg1[2];
    sp30[0] = arg0->position[0];
    sp30[1] = arg0->position[1] + 4.0f;
    sp30[2] = arg0->position[2];
    sp28 = collision_findLineHit(sp3C, sp30, D_80136F30, arg0->unk14);
    ml_vec3f_copy(D_80136F20, sp30);
    actor_setMarkerCollision(arg0, sp2C);
    return (sp28) ? 1 : 0;
}

void actor_getVectorA(f32* arg0) {
    ml_vec3f_copy(arg0, D_80136F30);
}

void actor_getVectorB(f32* arg0) {
    ml_vec3f_copy(arg0, D_80136F20);
}

void func_8010AA9C(f32* arg0) {
    ml_vec3f_copy(arg0, D_80136F40);
}

typedef struct {
    s32 unk0;
    f32 height;
    f32 radius;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    u8 unk18;
    s32 unk1C;
    u8 pad20[0x24];
    f32 normal[3];
    s32 unk50;
    u8 unk54;
    u8 touchingWall;
    u8 unk56;
} Struct_8010AAC0; // start of a ba_unknown_94_s

s32 actor_isWallCollision(Actor *arg0, f32 *arg1, s32 arg2, s32 arg3) {
    Struct_8010AAC0 probe;
    f32 delta[3];
    s32 savedFlags;
    s32 hit;
    s32 pad;
    s32 pad2;
    f32 direction[3];
    s32 isLarge;

    savedFlags = actor_hasMarkerCollision(arg0);
    actor_disableMarkerCollision(arg0);
    probe.radius = actorMarker_getCollisionRadius(arg0->marker);
    isLarge = FALSE;
    if ((arg2 & 0xF000) == 0x1000 || (arg2 & 0xF000) == 0x3000 || (arg2 & 0xF000) == 0x5000 || (arg2 & 0xF000) == 0x6000) {
        isLarge = TRUE;
    }
    if (isLarge) {
        do {
            probe.radius *= 0.6f * actor_getCollisionScale(arg0);
            probe.height = MAX((f32)arg0->marker->unk1E[1], probe.radius * 1.25f);
        } while (0);
    } else {
        do {
            probe.radius *= 0.5f * actor_getCollisionScale(arg0);
        } while (0);
        probe.height = MAX((f32)arg0->marker->unk1E[1], probe.radius * 1.25f);
    }
    probe.unk0 = 0;
    do {
        probe.unkC = 0;
        probe.unk10 = 0;
    } while (0);
    probe.unk14 = arg0->unk14;
    probe.unk18 = 0;
    probe.unk1C = 0;
    probe.unk50 = 0;
    probe.unk54 = 0;
    probe.touchingWall = 0;
    probe.unk56 = 0;
    ml_getdiff_vec3f(delta, arg0->position, arg1);
    player_resolveCollision((ba_unknown_94_s *)&probe, arg1, arg0->position, delta);
    hit = probe.touchingWall;
    if (hit) {
        ml_vec3f_copy(D_80136F30, probe.normal);
        if (!probe.unk54) {
            ml_vec3f_getNormalized(direction, delta);
            if (ml_vec3f_dot_product(probe.normal, direction) > -0.9396926165f) {
                hit = FALSE;
            }
        }
    }
    actor_setMarkerCollision(arg0, savedFlags);
    return hit ? 1 : 0;
}


typedef struct {
    u8 pad0[0x24];
    f32 unk24;
    u8 pad28[0x1C];
    f32 unk44;
    f32 unk48;
    u8 pad4C[0x24];
    u32 unk70;
} Struct_1EE4270_arg0;

s32 actor_checkRouteCollision(Struct_1EE4270_arg0 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u32 temp_v0;
    u32 temp_v1;

    temp_v0 = arg0->unk70;
    temp_v1 = temp_v0 >> 0x19;
    if ((temp_v1 != 0) && (gcbound_isRouteEnabled(temp_v1 - 1, ((u32) (temp_v0 << 0x16) >> 0x1A) - 1) == 0)) {
        return 0;
    }
    return actor_isWallCollision(arg0, arg1, arg2, arg3);
}

s32 mapModel_moveToCollision(f32 *, f32 *, f32 *, s32, f32);

s32 actor_sweepToGround(Actor *arg0, f32 *arg1, s32 arg2, s32 arg3) {
    f32 offset;
    s32 sp38;
    f32 sp34;

    sp34 = actorMarker_getCollisionRadius(arg0->marker);
    offset = actor_getCollisionScale(arg0) * (sp34 * 0.666f);
    arg1[1] += offset;
    arg0->position[1] += offset;
    sp38 = mapModel_moveToCollision(arg1, arg0->position, D_80136F30, arg0->unk14, offset);
    ml_vec3f_copy(D_80136F20, arg0->position);
    arg1[1] -= offset;
    arg0->position[1] -= offset;
    return (sp38) ? 1 : 0;
}


s32 actor_sweepRouteToGround(Struct_1EE4270_arg0 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u32 temp_v0;
    u32 temp_v1;

    temp_v0 = arg0->unk70;
    temp_v1 = temp_v0 >> 0x19;
    if ((temp_v1 != 0) && (gcbound_isRouteEnabled(temp_v1 - 1, ((u32) (temp_v0 << 0x16) >> 0x1A) - 1) == 0)) {
        return 0;
    }
    return actor_sweepToGround(arg0, arg1, arg2, arg3);
}

s32 mapModel_checkWallCollision(f32 *, f32 *, f32, f32 *, s32, s32);

s32 actor_sweepRadiusToGround(Actor *arg0, f32 *arg1, s32 arg2, s32 arg3) {
    f32 offset;
    s32 sp38;
    f32 sp34;

    sp34 = actorMarker_getCollisionRadius(arg0->marker);
    offset = actor_getCollisionScale(arg0) * (sp34 * 0.666f);
    arg1[1] += offset;
    arg0->position[1] += offset;
    sp38 = mapModel_checkWallCollision(arg1, arg0->position, offset, D_80136F30, 3, arg0->unk14);
    ml_vec3f_copy(D_80136F20, arg0->position);
    arg1[1] -= offset;
    arg0->position[1] -= offset;
    return (sp38) ? 1 : 0;
}


s32 actor_checkRadiusSweep(Struct_1EE4270_arg0 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u32 temp_v0;
    u32 temp_v1;

    temp_v0 = arg0->unk70;
    temp_v1 = temp_v0 >> 0x19;
    if ((temp_v1 != 0) && (gcbound_isRouteEnabled(temp_v1 - 1, ((u32) (temp_v0 << 0x16) >> 0x1A) - 1) == 0)) {
        return 0;
    }
    return actor_sweepRadiusToGround(arg0, arg1, arg2, arg3);
}

f32 actor_getMovementSpeed(Struct_1EE4270_arg0 *);
s32 actor_moveForward3D(Struct_1EE4270_arg0 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    ml_translateAngleDist_3D((f32 *)((u8 *)arg0 + 4), arg0->unk44, arg0->unk48, actor_getMovementSpeed(arg0));
    return 0;
}

s32 actor_moveForward(Struct_1EE4270_arg0 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    ml_translateAngleDist((f32 *)((u8 *)arg0 + 4), arg0->unk48, actor_getMovementSpeed(arg0));
    return 0;
}

s32 actor_moveForwardOverTime(Struct_1EE4270_arg0 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    f32 pad;
    f32 sp18;

    sp18 = actor_getMovementSpeed(arg0);
    ml_translateAngleDist((f32 *) &arg0->pad0[4], arg0->unk48, time_getDelta() * sp18);
    return 0;
}

s32 actor_moveForward3DOverTime(Struct_1EE4270_arg0 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    f32 pad;
    f32 sp18;

    sp18 = actor_getMovementSpeed(arg0);
    ml_translateAngleDist_3D((f32 *) &arg0->pad0[4], arg0->unk44, arg0->unk48, time_getDelta() * sp18);
    return 0;
}

s32 actor_moveBackward3D(Struct_1EE4270_arg0 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    ml_translateAngleDist_3D((f32 *) &arg0->pad0[4], -arg0->unk44, arg0->unk48, actor_getMovementSpeed(arg0));
    return 0;
}

s32 actor_moveForwardAtConfiguredSpeed(Struct_1EE4270_arg0 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    f32 pad;
    f32 sp18;

    sp18 = actor_getMovementSpeed(arg0);
    ml_translateAngleDist_3D((f32 *) &arg0->pad0[4], -arg0->unk44, arg0->unk48, time_getDelta() * sp18);
    return 0;
}

typedef struct { u8 pad0[8]; s32 unk8; } Struct_Hit_8010B1F4;
s32 actor_fallToGround(Actor *arg0, s32 arg1, s32 arg2, s32 arg3) {
    f32 from[3];
    f32 to[3];
    f32 height;
    f32 delta;
    Struct_Hit_8010B1F4 *hit;


    height = actor_getMinimumHeight(arg0);
    delta = time_getDelta();
    ml_vec3f_copy(from, arg0->position);
    from[1] += height;
    ml_vec3f_copy(to, arg0->position);
    to[1] += ml_min_f(arg0->actorDataf[7] * delta, -200.0f);
    hit = (Struct_Hit_8010B1F4 *)mapModel_checkFloorCollision(from, to, D_80136F40, arg0->unk14);
    if (hit != NULL) {
        arg0->actorDataf[7] = 0.0f;
        ml_vec3f_copy(arg0->position, to);
        if (arg0->unk8E != 0) {
            actor_setShadow(arg0, D_80136F40, to, hit->unk8);
        }
        return 1;
    }
    arg0->actorDataf[7] -= 1200.0f * delta;
    arg0->position[1] += arg0->actorDataf[7];
    if (actor_isBelowWorld(arg0) != 0) { return -1; }
    return 0;
}

typedef struct { u8 pad0[8]; s32 unk8; } Struct_Hit_8010B330;
s32 actor_snapDownAndUpdateShadow(Actor *arg0, s32 arg1, s32 arg2, s32 arg3) {
    f32 from[3];
    f32 to[3];
    f32 height;
    Struct_Hit_8010B330 *hit;


    height = actor_getMinimumHeight(arg0);
    ml_vec3f_copy(from, arg0->position);
    from[1] += height;
    ml_vec3f_copy(to, arg0->position);
    to[1] -= 100.0f;
    hit = (Struct_Hit_8010B330 *)collision_findLineHit(from, to, D_80136F40, arg0->unk14);
    if (hit != NULL) {
        arg0->actorDataf[7] = 0.0f;
        ml_vec3f_copy(arg0->position, to);
        if (arg0->unk8E != 0) {
            actor_setShadow(arg0, D_80136F40, to, hit->unk8);
        }
        return 1;
    }
    return 0;
}

typedef struct { u8 pad0[8]; s32 unk8; } Struct_Hit_8010B410;
s32 actor_checkGround(Actor *arg0, s32 arg1, s32 arg2, s32 arg3) {
    f32 from[3];
    f32 to[3];
    f32 height;
    Struct_Hit_8010B410 *hit;


    height = actor_getMinimumHeight(arg0);
    ml_vec3f_copy(from, arg0->position);
    from[1] += height;
    ml_vec3f_copy(to, arg0->position);
    to[1] -= 200.0f;
    hit = (Struct_Hit_8010B410 *)mapModel_checkFloorCollision(from, to, D_80136F40, arg0->unk14);
    if (hit != NULL) {
        if (arg0->unk8E != 0) {
            actor_setShadow(arg0, D_80136F40, to, hit->unk8);
        }
        if (arg0->position[1] < to[1]) {
            arg0->position[1] = to[1] + 1.0f;
            return 1;
        }
    }
    if (actor_isBelowWorld(arg0) != 0) { return -1; }
    return 0;
}


typedef struct {
    u8 pad0[0x8];
    s32 unk8;
} Struct_8010B514;

s32 actor_fallAndLand(Actor *actor, s32 arg1, s32 arg2, s32 arg3) {
    f32 from[3];
    f32 to[3];
    f32 height;
    f32 delta;
    Struct_8010B514 *hit;

    height = actor_getMinimumHeight(actor);
    delta = time_getDelta();
    ml_vec3f_copy(from, actor->position);
    from[1] += height;
    ml_vec3f_copy(to, actor->position);
    to[1] += ml_min_f(actor->actorDataf[7] * delta, -200.0f);
    actor->actorDataf[7] -= 300.0f * delta;
    hit = (Struct_8010B514 *) mapModel_checkFloorCollision(from, to, D_80136F40, actor->unk14);
    if (hit != NULL) {
        actor->position[1] += actor->actorDataf[7];
        if (actor_isBelowWorld(actor)) {
            return -1;
        }
        actor->actorDataf[7] = 0.0f;
        if (actor->position[1] < to[1]) {
            actor->actorDataf[7] = -50.0f;
            actor->position[1] = to[1];
        }
        if (actor->unk8E) {
            actor_setShadow(actor, D_80136F40, to, hit->unk8);
        }
        return 1;
    }
    actor->position[1] += actor->actorDataf[7];
    if (actor_isBelowWorld(actor)) {
        return -1;
    }
    return 0;
}

f32 mapModel_getFloorY(f32 *);

s32 actor_limitFallHeight(Actor *arg0, f32 arg1[3], s32 arg2, s32 arg3) {
    f32 temp_f2;
    temp_f2 = mapModel_getFloorY(arg0->position) - 130.0f;
    arg0->position[1] = (temp_f2 > arg0->position[1]) ? arg0->position[1] : temp_f2;
    return (temp_f2 == arg0->position[1]);
}

typedef struct { u8 pad0[8]; s32 unk8; } Struct_Hit_8010B71C;
s32 actor_applyVerticalVelocity(Actor *arg0, s32 arg1, s32 arg2, s32 arg3) {
    f32 from[3];
    f32 height;
    f32 delta;
    Struct_Hit_8010B71C *hit;

    height = actor_getMinimumHeight(arg0);
    delta = time_getDelta();
    from[0] = arg0->position[0];
    from[1] = arg0->position[1] + height;
    from[2] = arg0->position[2];
    arg0->position[1] += arg0->actorDataf[5] * delta;
    hit = (Struct_Hit_8010B71C *)mapModel_checkFloorCollision(from, arg0->position, D_80136F40, arg0->unk14);
    if (hit != NULL) {
        arg0->actorDataf[5] = 0.0f;
        arg0->actorDataf[7] = 0.0f;
        if (arg0->unk8E != 0) {
            actor_setShadow(arg0, D_80136F40, arg0->position, hit->unk8);
        }
        return 1;
    }
    arg0->actorDataf[5] -= arg0->actorDataf[7] * delta;
    return 0;
}

typedef struct {
    u8 pad0[4];
    f32 position[3];
    u8 pad10[0x60];
    union {
        u32 word;
        struct { u16 hi; u16 upper : 6; u16 path : 6; u16 lower : 4; } halves;
    } flags;
} Struct_8010B800;

s32 actor_constrainToRegion(Struct_8010B800 *arg0, f32 *arg1, s32 arg2, s32 arg3) {
    f32 *sp18;
    u32 temp_v0;
    s32 temp_v1;

    temp_v0 = arg0->flags.word;
    sp18 = arg0->position;
    temp_v1 = temp_v0 >> 25;
    if (temp_v1 != 0) {
        temp_v1 = gcbound_findPointInRegion(sp18, temp_v1 - 1, ((temp_v0 << 22) >> 26) - 1);
        if (temp_v1 == -1) {
            ml_vec3f_copy(sp18, arg1);
            return 1;
        }
        arg0->flags.halves.path = temp_v1 + 1;
        return 0;
    }
    return 0;
}

typedef struct {
    u8 pad0[4];
    f32 position[3];
    u8 pad10[0x18];
    f32 velocity[3];
    f32 acceleration;
} Struct_8010B8A4;

s32 actor_applyAcceleration(Struct_8010B8A4 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    f32 temp_f0;
    f32 sp18[3];
    temp_f0 = time_getDelta();
    arg0->velocity[1] += arg0->acceleration * temp_f0;
    ml_getScaledVec3f(sp18, arg0->velocity, temp_f0);
    ml_vec3f_add(arg0->position, sp18);
    return 0;
}

s32 actor_applyVelocity(Actor* arg0, s32 arg1, s32 arg2, s32 arg3) {
	ml_vec3f_add(arg0->position, &(arg0->actorDataf)[4]);
	return 0;
}
s32 actor_applyVelocityOverTime(Actor* arg0, s32 arg1, s32 arg2, s32 arg3) {
    ml_vec3f_translate_scale(arg0->position, &(arg0->actorDataf)[4], time_getDelta());
    return 0;
}

typedef s32 (*ActorMoveFunc)(Actor *, f32 *, s32, s32);
extern ActorMoveFunc *D_80124714[];

s32 actor_updateMovement(Actor *arg0, s32 arg1) {
    s32 i;
    s32 ret;
    s32 result;
    f32 position[3];
    u32 index;

    ret = 0;
    actor_clearShadow(arg0);
    ml_vec3f_copy(position, arg0->position);
    for (i = 0; i < 6; i++) {
        index = ((u32)arg1 >> (i << 2)) & 0xF;
        if (index != 0) {
            result = D_80124714[i][index](arg0, position, arg1, ret);
            if (result == -1) {
                return 0;
            }
            if (result != 0) {
                ret |= result << i;
            }
        }
    }
    return ret;
}

s32 actor_updateMovementUnlessHit(Actor *this, s32 arg1, s32 arg2) {
    s32 r;
    f32 saved[3];

    ml_vec3f_copy(saved, (f32 *)((u8 *)this + 4));
    r = actor_updateMovement(this, arg1);
    if (r & arg2) {
        ml_vec3f_copy((f32 *)((u8 *)this + 4), saved);
    }
    return r;
}

s32 actor_updateMovementOnHit(Actor *this, s32 arg1, s32 arg2)
{
  s32 r;
  f32 saved[3];
  ml_vec3f_copy(saved, (f32 *) (((u8 *) this) + 4));
  r = actor_updateMovement(this, arg1);
  if ((arg2 ^ 0) != (r & arg2))
  {
    ml_vec3f_copy((f32 *) (((u8 *) this) + 4), saved);
  }
  return r;
}

f32 rand_f(void);
f32 time_getDelta(void);
f32 ml_min_f(f32, f32);
f32 sqrtf(f32);

s32 actor_pushFromActor(Actor *arg0, f32 arg1[3], f32 arg2[3], f32 arg3, f32 arg4, f32 arg5) {
    f32 sp3C[3];
    f32 temp_f20;
    s32 pad;
    f32 sp30;

    if (arg1[1] < arg2[1] + arg4) {
        return 0;
    }
    if (arg2[1] + arg3 < arg1[1]) {
        return 0;
    }
    ml_vec3f_assign_value(sp3C, arg1[0] - arg2[0], 0.0f, arg1[2] - arg2[2]);
    temp_f20 = sp3C[0] * sp3C[0] + sp3C[1] * sp3C[1] + sp3C[2] * sp3C[2];
    if (arg5 * arg5 < temp_f20) {
        return 0;
    }
    temp_f20 = sqrtf(temp_f20);
    sp30 = ml_min_f(time_getDelta() * 400.0f, arg5 - temp_f20);
    if (temp_f20 == 0.0f) {
        temp_f20 = rand_f();
        ml_vec3f_assign_value(sp3C, temp_f20, 0.0f, rand_f());
    }
    ml_vec3f_set_length(sp3C, sp30);
    ml_vec3f_add(arg1, sp3C);
    return 1;
}

typedef struct {
    u8 pad0[0x88];
    s16 unk88[2];
} Struct_8010BCC8; // view of an Actor, bottom and top as an array

s32 func_8010BCC8(Actor *arg0, f32 *arg1, Actor *arg2) {
    f32 center[3];
    f32 height;
    f32 radius;

    if ((u16)arg2->unk62 == 0) {
        return 0;
    }
    ml_vec3f_copy(center, arg2->position);
    center[1] += arg2->actorDataf[8] * arg0->unk88;
    height = arg2->actorDataf[8] * (((Struct_8010BCC8 *) arg0)->unk88[1] - ((Struct_8010BCC8 *) arg0)->unk88[0]);
    radius = actor_getCollisionScale(arg0);
    radius *= (u16)arg2->unk62 * arg2->actorDataf[8];
    return actor_pushFromActor(arg0, arg1, center, height, -30.0f, radius);
}

typedef struct {
    ActorMarker *marker;
    s32 unk4;
    u32 unk8_1 : 31;
    u32 unk8_0 : 1;
} Struct_8010BDB0;

s32 *cube_getNearbyCubeList(f32 *);
Struct_8010BDB0 *cube_getProps(s32);
Struct_8010BDB0 *cube_getPropsEnd(s32);
s32 func_8010BCC8(Actor *, f32 *, Actor *);
void _chflamer_updateEvent(Actor *, ActorMarker *);

s32 actor_resolveActorCollision(Actor *actor, s32 arg1, s32 arg2, s32 arg3) {
    s32 *cube;
    Struct_8010BDB0 *prop;
    Struct_8010BDB0 *end;
    ActorMarker *marker;
    Actor *other;

    for (cube = cube_getNearbyCubeList(actor->position); *cube != 0; cube++) {
        prop = cube_getProps(*cube);
        end = cube_getPropsEnd(*cube);
        for (; prop < end; prop++) {
            if (!prop->unk8_0) {
                continue;
            }
            marker = prop->marker;
            if (!marker->unk18_16 || marker == actor->marker) {
                continue;
            }
            other = actorList_getFromMarker(marker);
            if (other->unk70_16 && func_8010BCC8(actor, actor->position, other)) {
                if (other->unk74_24 && !actor->unk74_24 && actor_hasDataFlags(actor, 0x80020000)) {
                    _chflamer_updateEvent(actor, marker);
                }
                if (!other->unk74_24 && actor->unk74_24 && actor_hasDataFlags(other, 0x80020000)) {
                    _chflamer_updateEvent(other, actor->marker);
                }
                return 1;
            }
        }
    }
    return 0;
}

void actor_turnToPosition(Actor *, f32, s32, s32);

void actor_turnAndMove(Actor *arg0, s32 arg1, f32 arg2, s32 arg3, s32 arg4) {
    *(f32 *) &arg0->actorData[3] = arg2;
    actor_turnToPosition(arg0, (f32) arg3, -1, arg1);
    actor_updateMovement(arg0, arg4);
}

f32 ml_getYawBetween(f32[3], f32[3]);
s32 ml_getYawFromVector(f32[3], f32 *);

s32 actor_findAvoidancePosition(f32 arg0[3], f32 arg1[3], f32 arg2[3], f32 arg3) {
    f32 yaw;
    f32 temp_f0;
    f32 sp44;
    f32 sp40;
    f32 sp34[3];
    f32 sp30;

    ml_getdiff_vec3f(sp34, arg0, arg1);
    if (!ml_getYawFromVector(sp34, &sp40)) {
        ml_vec3f_copy(arg0, arg1);
        return 0;
    }
    sp30 = arg1[1];
    yaw = ml_getYawBetween(arg1, arg2);
    sp44 = ml_balancedNormalizeAngle_diff_f(sp40, yaw);
    ml_vec3f_copy(arg0, arg2);
    ml_translateAngleDist(arg0, yaw + 180.0f, arg3 + 2.0f);
    if (sp44 > 0.0f) {
        temp_f0 = 90.0f;
    } else {
        temp_f0 = -90.0f;
    }
    yaw = ml_normalizeAngle_f(yaw + temp_f0);
    temp_f0 = ml_vec3f_magnitude(sp34) * func_800138D0(ml_balancedNormalizeAngle_diff_f(sp40, yaw));
    ml_translateAngleDist(arg0, yaw, temp_f0);
    arg0[1] = sp30;
    return 1;
}

f32 actor_getBoundingSphere(Actor *, f32 *);
f32 actor_getCollisionScale(Actor *);
s32 actor_pushOutOfOverlap(Actor *, f32 *, f32, Actor *);

s32 actor_resolveNearbyCollision(Actor *actor, s32 arg1, s32 arg2, s32 arg3) {
    f32 center[3];
    s32 *cube;
    Struct_8010BDB0 *prop;
    Struct_8010BDB0 *end;
    ActorMarker *marker;
    Actor *other;
    f32 radius;
    f32 reach;

    reach = actor_getBoundingSphere(actor, center);
    radius = actor_getCollisionScale(actor) * (0.7f * reach);
    for (cube = cube_getNearbyCubeList(actor->position); *cube != 0; cube++) {
        prop = cube_getProps(*cube);
        end = cube_getPropsEnd(*cube);
        for (; prop < end; prop++) {
            if (!prop->unk8_0) {
                continue;
            }
            marker = prop->marker;
            if (!marker->unk18_16 || marker == actor->marker) {
                continue;
            }
            other = actorList_getFromMarker(marker);
            if (other->unk70_16 && actor_pushOutOfOverlap(actor, center, radius, other)) {
                if (other->unk74_24 && !actor->unk74_24 && actor_hasDataFlags(actor, 0x80020000)) {
                    _chflamer_updateEvent(actor, marker);
                }
                if (!other->unk74_24 && actor->unk74_24 && actor_hasDataFlags(other, 0x80020000)) {
                    _chflamer_updateEvent(other, actor->marker);
                }
                return 1;
            }
        }
    }
    return 0;
}

s32 actor_pushOutOfOverlap(Actor *arg0, f32 *arg1, f32 arg2, Actor *arg3) {
    f32 sp34[3];
    f32 sp28[3];
    f32 sp24;
    f32 dist;
    f32 sp1C;
    f32 range;

    sp1C = actor_getBoundingSphere(arg3, sp34);
    sp24 = actor_getCollisionScale(arg3) * sp1C;
    ml_getdiff_vec3f(sp28, arg1, sp34);
    dist = ml_vec3f_magnitude_sq(sp28);
    range = sp24 + arg2;
    sp24 = dist;
    if (sp24 < range * range) {
        sp24 = sqrtf(dist); ml_vec3f_set_length(sp28, (range + 4.0f) - sp24);
        ml_vec3f_add(arg0->position, sp28);
        return 1;
    }
    return 0;
}

void actor_moveWithScale(Actor* arg0, u32 arg1, f32 arg2)
{
    s32 pad;
    f32 temp_f0;

    temp_f0 = (arg0->actorDataf)[3];
    (arg0->actorDataf)[3] *= arg2;
    actor_updateMovement(arg0, arg1);
    (arg0->actorDataf)[3] = temp_f0;
}

f32 mapModel_getBottomY();                                /* extern */

s32 actor_isBelowWorld(Actor *arg0) {
    f32 temp_f12;
    s32 var_v0;

    temp_f12 = mapModel_getBottomY() - 1000.0f;
    var_v0 = 0;
    if (arg0->position[1] < temp_f12) {
        arg0->position[1] = temp_f12;
        if (event_sendToActor(arg0, 0x4D, 1) > 0) {
            return 0;
        }
        actor_mark_delete(arg0);
        var_v0 = 1;
        /* Duplicate return node #4. Try simplifying control flow for better match */
        return var_v0;
    }
    return var_v0;
}

f32 actor_getBoundingSphere(Actor *, f32 *);

f32 actor_getMinimumHeight(Actor *this) {
    f32 height;

    height = actor_getBoundingSphere(this, NULL) * 0.666f;
    if (height < 60.0f) {
        return 60.0f;
    }
    return height;
}

f32 actor_getMovementSpeed(Struct_1EE4270_arg0 *arg0) {
    if (cheat_isActive(8U) != 0) {
        return arg0->unk24 * 1.5f;
    }
    return arg0->unk24;
}
