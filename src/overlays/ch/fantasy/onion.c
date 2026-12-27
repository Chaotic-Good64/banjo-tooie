#include "common.h"

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
} Struct_fantasy_onion_arg0;

s32 _marker_getCharacterOnTop(ActorMarker*);
s32 video_getFrameInterval();
void video_setFrameInterval(s32);
s32 character_getMoveCategory(s32);
s32 character_tryActorDamageInterrupt(s32, s32, ActorMarker*);
u32 character_getActiveIndex(void);
void character_getCoords(s32, f32[3]);
void ml_vec3f_subtract(f32 dst[3], f32 src[3]);
void ml_vec3f_copy(f32 *, f32 *);
s32 timer_reachedZero_dupe(f32 *);
f32 ml_getYawBetween(f32 *, f32 *);
void actor_turnToIdealYawWithEase(Actor *, f32, f32, f32);
f32 func_80013970(f32);
void character_getRotation(s32, f32[3]);
void character_setRotation(s32, f32 *);
void ml_vec3f_rotate_yaw(f32[3], f32[3], f32);
void ml_vec3f_add(f32[3], f32[3]);
void character_setPendingCoords(s32, f32*);
s32 graphics_addProjectedPoint(s32);
void graphics_setProjectedPosition(u8, f32 *);
void graphics_setProjectionTolerance(u8, f32);
void actor_removePathState(Actor*);
f32 ml_map_f(f32 value, f32 in_min, f32 in_max, f32 out_min, f32 out_max);
f32 ml_remainder_f(f32, f32);
s32 _glsplinefind_getIndexAtPosition(f32*);
void spline_getPointAtProgress(void *, f32, f32[3]);
void *spline_get(s32);
void func_80101FDC(Actor*, u32);
void actor_setAnimTimer(Actor*, f32);
f32 rand_f(void);
s32 actor_hasValidPathState(Actor *, s32);
s32 ml_vec3f_is_within_range(f32 *, f32 *, f32);
void spline_setOrigin(s32, f32 *);
s32 asset_load(s32);
s32 modelRender_drawModelToBuffer(s32, s32 *, s32 *, f32, s32, s32);
s32 func_800DF830(s32);
s32 graphics_refreshPointProjection(u8);
s32 func_80101870(void *, s32);
s32 ml_vec3f_assign_value(s32 *, s32, f32, s32);

f32 chfantasyonion_getGroundHeight(Actor *this);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chfantasyonion_Anim;

void chfantasyonion_update(Actor *actor);
void func_80105834(Actor *);
void chfantasyonion_draw(u8 *arg0, s32 arg1);
void chfantasyonion_free(Struct_fantasy_onion_arg0 *arg0);
void *func_80108ED0();
void chfantasyonion_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);

Struct_chfantasyonion_Anim D_80800730_chfantasyonion[3] = {
    { 0.0f, 0, 0 },
    { 1.3f, 0x40A, 1 },
    { 1.3f, 0x40A, 1 },
};

s32 D_80800748_chfantasyonion[3] = { 0, 0, 0 };

ActorData D_80800754_chfantasyonion = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x47F,
    /*0x4*/ 0x89F,
    /*0x6*/ 1,
    /*0x8*/ D_80800730_chfantasyonion,
    /*0xC*/ chfantasyonion_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chfantasyonion_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x80,
    /*0x26*/ 0x820,
    /*0x28*/ chfantasyonion_free,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfantasyonion_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8020,
    /*0x3E*/ 0x4402,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

f32 chfantasyonion_getGroundHeight(Actor *this) {
    f32 b[3];
    f32 a[3];
    f32 c[3];

    ml_vec3f_copy(a, this->position);
    ml_vec3f_copy(b, this->position);
    b[1] += 250.0f;
    a[1] -= 1400.0f;
    mapModel_checkFloorCollision(b, a, c, 0);
    if (*(s32 *)((u8 *)this + 0x18) == 0) {
        *(s32 *)((u8 *)this + 0x18) = graphics_addProjectedPoint(1);
        graphics_setProjectionTolerance(*(s32 *)((u8 *)this + 0x18), 300.0f);
    }
    graphics_setProjectedPosition(*(s32 *)((u8 *)this + 0x18), a);
    return a[1];
}

void chfantasyonion_init(Actor *actor) {
    f32 start[3];
    f32 end[3];

    if (actor_hasValidPathState(actor, 0)) {
        actor_removePathState(actor);
        actor->unk74_4 = FALSE;
        actor->unk64_20 = (actor->rotation[1] > 99.0f) ? TRUE : FALSE;
        actor->actorDataf[3] = ml_map_f(ml_remainder_f(actor->rotation[1], 100.0f), 0.0f, 99.0f, 0.0f, (s32) actor->unk74_7 / 10);
        actor->actorDataf[7] = _glsplinefind_getIndexAtPosition(actor->position);
        spline_getPointAtProgress(spline_get(actor->actorDataf[7]), 0.0f, start);
        spline_getPointAtProgress(spline_get(actor->actorDataf[7]), 1.0f, end);
        if (ml_vec3f_is_within_range(start, end, 200.0f)) {
            actor->unk64_19 = TRUE;
            spline_setOrigin(actor->actorDataf[7], end);
        } else {
            actor->unk64_19 = FALSE;
        }
        func_80101FDC(actor, 2);
    }
    actor->actorDataf[4] = chfantasyonion_getGroundHeight(actor);
    actor_setAnimTimer(actor, rand_f());
}

void chfantasyonion_update(Actor *actor) {
    s32 passenger;
    f32 offset[3];
    f32 yaw;
    f32 progress;
    f32 oldPosition[3];
    s32 reversed;
    f32 bounce;
    f32 rotation[3];

    passenger = _marker_getCharacterOnTop(actor->marker);
    if (passenger != -1) {
        if (actor->actorDataf[5] == -1.0f && actor->actorDataf[6] == 0.0f) {
            actor->unk79_4 = video_getFrameInterval();
            video_setFrameInterval(4);
            actor->actorDataf[6] = 3.0f;
        }
        if (character_getMoveCategory(passenger) != 0xC) {
            character_tryActorDamageInterrupt(passenger, 4, actor->marker);
            passenger = -1;
        }
        if (passenger != -1) {
            character_getCoords(character_getActiveIndex(), offset);
            ml_vec3f_subtract(offset, actor->position);
            yaw = actor->rotation[1];
        }
    } else if (actor->actorDataf[5] != -1.0f) {
        video_setFrameInterval(actor->unk79_4);
    }
    switch (actor->unk70_10) {
        case 1:
            break;
        case 2:
            reversed = actor->unk64_20;
            ml_vec3f_copy(oldPosition, actor->position);
            if (timer_reachedZero_dupe(&actor->actorDataf[3])) {
                if (!actor->unk64_19) {
                    actor->unk64_20 = !actor->unk64_20;
                }
                actor->actorDataf[3] = (s32)actor->unk74_7 / 10;
            }
            if (actor->unk64_20) {
                progress = ml_map_f(actor->actorDataf[3], 0.0f, (s32)actor->unk74_7 / 10, 0.0f, 1.0f);
            } else {
                progress = ml_map_f(actor->actorDataf[3], 0.0f, (s32)actor->unk74_7 / 10, 1.0f, 0.0f);
            }
            spline_getPointAtProgress(spline_get(actor->actorDataf[7]), progress, actor->position);
            if (reversed) {
                actor->unk54 = ml_getYawBetween(oldPosition, actor->position);
            } else {
                actor->unk54 = ml_getYawBetween(actor->position, oldPosition);
            }
            actor_turnToIdealYawWithEase(actor, 0.05f, 0.01f, 4.0f);
            break;
    }
    if (!timer_reachedZero_dupe(&actor->actorDataf[6])) {
        bounce = ml_map_f(actor->actorDataf[6], 3.0f, 0.0f, 1.0f, 0.0f);
        actor->position[1] += func_80013970(bounce * 2160.0f) * (20.0f * bounce);
    }
    if (passenger != -1) {
        yaw = yaw - actor->rotation[1];
        character_getRotation(character_getActiveIndex(), rotation);
        rotation[1] = rotation[1] - yaw;
        character_setRotation(character_getActiveIndex(), rotation);
        ml_vec3f_rotate_yaw(offset, offset, -yaw);
        ml_vec3f_add(offset, actor->position);
        character_setPendingCoords(character_getActiveIndex(), offset);
    }
    actor->actorDataf[5] = passenger;
    actor->actorDataf[4] = chfantasyonion_getGroundHeight(actor);
}

void chfantasyonion_draw(u8 *arg0, s32 arg1)
{
  f32 sp30;
  f32 sp28;
  s32 sp34;
  f32 temp_f0;
  if (graphics_refreshPointProjection(*((u8 *) (((s8 *) arg0) + 0x1B))))
  {
    temp_f0 = *((f32 *) (((s8 *) arg0) + 0x28));
    sp30 = temp_f0;
    ml_vec3f_assign_value(&sp34, *((s32 *) (((s8 *) arg0) + 4)), temp_f0, *((s32 *) (((s8 *) arg0) + 0xC)));
    func_800DF830(0);
    ;
    modelRender_drawModelToBuffer(arg1, &sp34, D_80800748_chfantasyonion, ml_map_f((*((f32 *) (((s8 *) arg0) + 8))) - sp30, 1400.0f, 0.0f, 0.25f, 1.0f), 0, asset_load(0x637));
  }
  func_80101870(arg0, arg1);
}

void chfantasyonion_free(Struct_fantasy_onion_arg0 *arg0) {
    s32 temp_v0;

    temp_v0 = arg0->unk18;
    if (temp_v0 != 0) {
        graphics_removeProjectedPoint(temp_v0 & 0xFF, arg0);
        arg0->unk18 = 0;
    }
}

ActorData* chfantasyonion_getActorData()
{
    return &D_80800754_chfantasyonion;
}
