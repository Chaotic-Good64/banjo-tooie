#include "common.h"

typedef struct {
    f32 position[3];
    f32 unkC;
    s32 unk10;
    s32 unk14;
} Struct_subaddiecustomhits_2_hit;

typedef struct {
    u8 pad0[8];
    u32 unk8_2 : 30;
    u32 unk8_1 : 1;
    u32 unk8_0 : 1;
} Struct_subaddiecustomhits_node;

f32 actorMarker_getClosestPoint(ActorMarker *, f32 *);
void actor_cacheModelBounds(Actor *);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
void actorMarker_setHitCallback(ActorMarker *, s32);
void *func_80103AA0(ActorMarker *);
void *func_800AE0B8(void *);
void *modelbin_getUnk14List(void *);
s32 actor_getRenderRotation(Actor *);
s32 vtxList_findHitbox(void *, f32 *, s32, f32, s32, void *, f32 *, f32, s32, s32);
Struct_subaddiecustomhits_2_hit *subaddiecustomhits_getData(void);
s32 func_8001211C(void);
void actor_getCenterPosition(Actor *, f32 *);
int position_isWithinRangeOf(f32 *, f32, f32 *);
f32 actor_getBoundingSphere(Actor *, f32 *);

s32 _subaddiecustomhits_testModelHit(ActorMarker *, f32 *, f32, s32, s32);

void *D_80800350_subaddiecustomhits[4] = {
    NULL,
    NULL,
    NULL,
    _subaddiecustomhits_testModelHit,
};

void subaddiecustomhits_setModelCallback(Actor *actor, s32 arg1) {
    actorMarker_setHitCallback(actor->marker, arg1);
    actor->unk74_31 = TRUE;
}

void *subaddiecustomhits_entrypoint_1(void) {
    return D_80800350_subaddiecustomhits;
}

s32 subaddiecustomhits_testModelHit(ActorMarker *marker, f32 *pos, f32 radius, s32 arg3, s32 arg4) {
    Actor *this;
    void *model;
    void *list;
    s32 hit;
    void *skel;
    Struct_subaddiecustomhits_2_hit *out;

    this = actorList_getFromMarker(marker);
    model = func_80103AA0(marker);
    skel = (void *)actor_getAnimMtxList(this);
    if ((model == NULL) || (func_800AE0B8(skel) == NULL)) {
        return 0;
    }
    list = modelbin_getUnk14List(model);
    if (this->scale == 0.0f) {
        hit = 0;
    } else {
        hit = vtxList_findHitbox(list, this->position, actor_getRenderRotation(this), this->scale, 0, skel, pos, radius, arg3, arg4);
    }
    if (hit) {
        out = subaddiecustomhits_getData();
        ml_vec3f_copy(out->position, pos);
        out->unkC = radius;
        out->unk10 = marker->unk12_1;
        out->unk14 = func_8001211C();
    }
    return hit;
}

s32 subaddiecustomhits_isOutsideRange(Actor *this, f32 *arg1, f32 arg2) {
    f32 pos[3];

    actor_getCenterPosition(this, pos);
    return !position_isWithinRangeOf(pos, *(f32 *)((u8 *)this + 0x38) * (f32)(u32)*(u16 *)((u8 *)this + 0x6A) + arg2, arg1);
}

s32 subaddiecustomhits_getHitPosition(Actor *actor, f32 *arg1, f32 *arg2) {
    Struct_subaddiecustomhits_2_hit *hit = subaddiecustomhits_getData();
    f32 temp_f0;

    if ((hit->unk10 == actor->marker->unk12_1) && (func_8001211C() == hit->unk14)) {
        ml_vec3f_copy(arg1, hit->position);
        if (arg2 != NULL) {
            *arg2 = hit->unkC;
        }
        return 1;
    }
    temp_f0 = actor_getBoundingSphere(actor, arg1);
    if (arg2 != NULL) {
        *arg2 = temp_f0;
    }
    return 0;
}

f32 subaddiecustomhits_getRadius(Actor *actor, f32 *position) {
    ActorMarker *marker = actor->marker;

    if (!(((Struct_subaddiecustomhits_node *)marker->unk0)->unk8_1)) {
        return actorMarker_getClosestPoint(marker, position);
    }
    actor_cacheModelBounds(actor);
    ml_vec3f_copy(position, actor->position);
    return (f32)(u32)actor->unk6A * actor->scale * 1.15f;
}
