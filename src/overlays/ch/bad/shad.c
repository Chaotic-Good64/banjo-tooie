#include "common.h"

typedef struct {
    u8 pad[0x64];
    u32 hi : 14;
    u32 b : 1;
    u32 lo : 17;
} BF_w64_17;

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
} Struct_bad_shad_arg0;

typedef struct {
    u8 pad0[0x72];
    u16 unk72_10 : 6;
    u16 unk72_0 : 10;
} Struct_chbadshad_3;

typedef struct {
    u8 pad0[8];
    s32 unk8;
} Struct_chbadshad_hit;

void *modelRender_drawModel(f32 *, f32 *, f32, f32 *, s32);
s32 actor_getPathState(Actor *);
s32 actor_getShadowGroundInfo(Actor *, f32 *, f32 *, f32 *, f32 *);
s32 actor_getGroundSurface(Actor *);
void actor_setRotation(Actor *, f32 *);
Struct_chbadshad_hit *collision_findLineHit(f32 *, f32 *, f32 *, s32);
s32 _subaddiefade_getAlpha(Actor *);
void modelRender_setEnvAlpha(s32 a0);
f32 ml_map_f(f32, f32, f32, f32, f32);
void func_800DF470(s32);
f32 modelRender_swapMaxDrawDistance(f32);
void func_800DF830(s32);
s32 marker_loadModel(ActorMarker*);
f32 *actor_getScaleAdjustedDrawOffset(f32);
void ml_vec3f_copy(f32 *, f32 *);
int actor_hasShadow(Actor *);
int func_800DB9B0(void);
u32 actor_setMarkerCollision(Actor *, s32);
f32 ml_max_f(f32, f32);
s32 ml_getSlopeTiltAndYaw(f32 *, f32 *, f32 *);
void actor_setShadow(Actor *, f32 *, f32 *, s32);
Actor *actorList_getFromMarker(ActorMarker *);
s32 func_8001211C(void);
s32 actor_hasDataFlags(Actor*, s32);
void actor_setDrawListBit(Actor*, s32);
void _chbadshad_spawnChildShadow();
void _chbaddiesetup_addCallbackWithFiveArgs(s32, s32, s32, s32, s32, s32);

f32 chbadshad_findGroundHeight(Actor *actor, Actor *shadow, f32 *pos);
Actor *chbadshad_findOrUpdateShadow(Actor *actor, f32 *pos, f32 scale);
s32 chbadshad_isShadowUpdateDue(Actor *shadow, Actor *actor);
void chbadshad_removeShadow(Actor *this);
s32 chbadshad_findGroundSurface(Actor *shadow, Actor *actor, f32 *height, f32 *pos);


void chbadshad_update(Struct_bad_shad_arg0 *arg0);
void func_80105834(Actor *);
void chbadshad_draw(Actor *actor, Gfx **arg1);
void chbadshad_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);

ActorData D_80800A10_chbadshad = {
    /*0x0*/ 0x9B,
    /*0x2*/ 0x243,
    /*0x4*/ 0x637,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chbadshad_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chbadshad_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x4,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chbadshad_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData* chbadshad_getActorData()
{
    return &D_80800A10_chbadshad;
}

void chbadshad_init(Actor *actor) {
    Actor *other;

    actor_setDrawListBit(actor, 5);
    other = (actor->unk40 != NULL) ? actorList_getFromMarker(actor->unk40) : NULL;
    if (other != NULL) {
        if (actor_hasDataFlags(other, 0x82000000)) {
            actor->unk7A_14 = 3;
        } else {
            actor->unk7A_14 = 2;
        }
    }
}

void chbadshad_update(Struct_bad_shad_arg0 *arg0) {
    if (!(((BF_w64_17 *)(arg0))->b) && (arg0->unk18 < (func_8001211C() - 1))) {
        chbadshad_removeShadow(arg0);
    }
}

void chbadshad_draw(Actor *actor, Gfx **arg1) {
    f32 scale;
    Actor *other;

    other = NULL;
    if (!actor->unk64_17) {
        if (&scale) {
        }
        scale = actor->scale;
        if (actor->unk40 != NULL) {
            other = actorList_getFromMarker(actor->unk40);
        }
        if (other != NULL) {
            modelRender_setEnvAlpha(_subaddiefade_getAlpha(other));
        }
        if (other == NULL || !other->unk74_26) {
            scale *= ml_map_f(actor->actorDataf[3], 0.0f, 800.0f, 0.53f, 0.18f);
        } else {
            scale *= 0.5f;
        }
        func_800DF470(1);
        modelRender_swapMaxDrawDistance(4000.0f);
        func_800DF830(actor->unk7A_14);
        if (actor->unk7A_14 == 3) {
            if (modelRender_drawModel(actor->position, actor->rotation, scale, NULL, marker_loadModel(actor->marker))) {
                actor->unk7C_12 = TRUE;
            } else {
                actor->unk7C_12 = FALSE;
            }
        } else {
            if (modelRender_drawModel(actor->position, actor->rotation, scale, actor_getScaleAdjustedDrawOffset(scale), marker_loadModel(actor->marker))) {
                actor->unk7C_12 = TRUE;
            } else {
                actor->unk7C_12 = FALSE;
            }
        }
    }
}

f32 chbadshad_findGroundHeight(Actor *actor, Actor *shadow, f32 *pos) {
    f32 rotation[3];
    f32 height;

    height = 0.0f;
    if (!actor->unk7A_3 && !(shadow->actorData[1] & 0x80008000) && shadow->unk7C_15 &&
        (s32)shadow->position[0] == (s32)pos[0] && (s32)shadow->position[2] == (s32)pos[2]) {
        shadow->position[0] = pos[0];
        shadow->position[2] = pos[2];
    } else {
        if (actor->unk70_19) {
            ml_vec3f_copy(shadow->position, pos);
            return 0.0f;
        }
        if (actor->unk8E != 0 && !actor_getPathState(actor) && actor_getShadowGroundInfo(actor, pos, shadow->position, rotation, &height)) {
            shadow->actorData[1] = actor_getGroundSurface(actor);
            actor_setRotation(shadow, rotation);
            if (shadow->actorData[1] & 0x80000000) {
                shadow->unk64_16 = FALSE;
            } else {
                shadow->unk64_16 = TRUE;
            }
            return height;
        } else if (!chbadshad_findGroundSurface(shadow, actor, &height, pos)) {
            shadow->unk64_16 = FALSE;
        } else if (shadow->actorData[1] & 0x80000000) {
            shadow->unk64_16 = FALSE;
        } else {
            shadow->unk64_16 = TRUE;
        }
    }
    return height;
}

void chbadshad_updateShadow(Actor *actor, s32 arg1, f32 arg2) {
    Actor *shadow = chbadshad_findOrUpdateShadow(actor, (f32 *)arg1, arg2);

    if (shadow != NULL) {
        shadow->scale = arg2;
    }
}

s32 chbadshad_updateSkeletonShadow(Actor *this, s32 arg1, f32 arg2, s32 arg3) {
    f32 tmp[3];

    if (arg3 == 0) {
        arg3 = (s32)tmp;
    }
    if (_subaddieskeleton_getBonePosition(this, arg1, (f32 *)arg3)) {
        chbadshad_updateShadow(this, arg3, arg2);
        if (*(ActorMarker **)((u8 *)this + 0x40) != NULL) {
            ml_vec3f_copy((f32 *)arg3, actorList_getFromMarker(*(ActorMarker **)((u8 *)this + 0x40))->position);
        }
        return 1;
    }
    return 0;
}

void chbadshad_updateStateShadow(Actor *this, s32 arg1, s32 arg2, f32 arg3, s16 *list) {
    for (; *list != -1; list++) {
        if (((Struct_chbadshad_3 *)this)->unk72_10 == *list) {
            chbadshad_updateSkeletonShadow(this, arg2, arg3, 0);
            return;
        }
    }
    chbadshad_updateShadow(this, arg1, arg3);
}

void chbadshad_spawnChildShadow(ActorMarker *marker, f32 arg1, f32 arg2, f32 arg3, f32 arg4) {
    struct {
        f32 scale;
        Actor *parent;
        ActorMarker *marker;
        f32 pos[3];
    } sp20;
    Actor *child;

    sp20.marker = marker;
    if (&marker) {
    }
    sp20.parent = actorList_getFromMarker(sp20.marker);
    do {
        sp20.pos[0] = arg2;
        sp20.pos[1] = arg3;
        sp20.pos[2] = arg4;
    } while (0);
    if (((BF_w64_17 *)sp20.parent)->b) {
        return;
    }
    sp20.scale = arg1;
    child = actor_spawnChild(0x243, &sp20.parent);
    if (child == NULL) {
        return;
    }
    child->unk14 = sp20.parent->unk14;
    child->actorDataf[3] = chbadshad_findGroundHeight(sp20.parent, child, sp20.pos);
    if (!((BF_w64_17 *)child)->b) {
        sp20.parent->unk40 = child->marker;
        child->scale = sp20.scale;
        child->unk40 = sp20.marker;
        child->actorData[0] = func_8001211C();
    }
}

Actor *chbadshad_findOrUpdateShadow(Actor *actor, f32 *pos, f32 scale) {
    if (actor->unk64_17) {
        if (actor->unk40 != NULL) {
            chbadshad_removeShadow(actorList_getFromMarker(actor->unk40));
        }
        return NULL;
    }
    if (actor->unk40 == NULL) {
        _chbaddiesetup_addCallbackWithFiveArgs((s32)_chbadshad_spawnChildShadow, (s32)actor->marker, *((s32 *)(&scale)),
                                    *((s32 *)(&pos[0])), *((s32 *)(&pos[1])), *((s32 *)(&pos[2])));
    } else {
        Actor *shadow = actorList_getFromMarker(actor->unk40);
        if (shadow->unk64_17) {
            return NULL;
        }
        if (chbadshad_isShadowUpdateDue(shadow, actor)) {
            shadow->actorDataf[3] = chbadshad_findGroundHeight(actor, shadow, pos);
        } else {
            shadow->position[0] = pos[0];
            shadow->position[2] = pos[2];
        }
        shadow->actorData[0] = func_8001211C();
        shadow->scale = scale;
        return shadow;
    }
    return NULL;
}

s32 chbadshad_isShadowUpdateDue(Actor *shadow, Actor *actor) {
    if (!shadow->unk7C_15) {
        return 1;
    }
    if (actor_hasShadow(actor)) {
        return 1;
    }
    if (func_800DB9B0()) {
        return 1;
    }
    if (shadow->unk7A_14 == 3) {
        return 1;
    }
    return ((func_8001211C() ^ shadow->marker->unk18_5) & 3) == 0;
}

void chbadshad_removeShadow(Actor *this) {
    if (this->unk40 != NULL) {
        actorList_getFromMarker(this->unk40)->unk40 = NULL;
    }
    actor_mark_delete(this);
}

s32 chbadshad_findGroundSurface(Actor *shadow, Actor *actor, f32 *height, f32 *pos) {
    f32 top[3];
    f32 bottom[3];
    f32 normal[3];
    f32 rotation[3];
    u32 previous;
    Struct_chbadshad_hit *hit;

    previous = actor_setMarkerCollision(actor, 0);
    ml_vec3f_copy(top, pos);
    ml_vec3f_copy(bottom, pos);
    top[1] += 80.0f;
    bottom[1] -= 100.0f;
    hit = collision_findLineHit(top, bottom, normal, shadow->unk14);
    if (hit == NULL) {
        bottom[1] = pos[1] - 2000.0f;
        hit = collision_findLineHit(top, bottom, normal, shadow->unk14);
        if (hit == NULL) {
            *height = 0.0f;
            actor_setMarkerCollision(actor, previous);
            shadow->actorData[1] = 0;
            return 0;
        }
    }
    shadow->actorData[1] = hit->unk8;
    actor_setMarkerCollision(actor, previous);
    ml_vec3f_copy(shadow->position, bottom);
    *height = ml_max_f(0.0f, pos[1] - shadow->position[1]);
    ml_getSlopeTiltAndYaw(normal, &rotation[0], &rotation[1]);
    rotation[2] = 0.0f;
    actor_setRotation(shadow, rotation);
    if (actor->unk8E != 0) {
        actor_setShadow(actor, normal, shadow->position, hit->unk8);
    }
    return 1;
}
