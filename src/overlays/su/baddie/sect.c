#include "common.h"

s32 actor_disableCollision(Actor*);
void actor_disableMarkerCollision(Actor*);
s32 actor_enableCollision(Actor*);
void actor_enableMarkerCollision(Actor*);
void _subaddiefade_startFadeIn(Actor*);
typedef struct { u8 pad[0x70]; u32 hi : 28; u32 b : 1; u32 lo : 3; } BF_w70_3;

s32 subaddiesect_updateActorSection(void *arg0, s32 arg1, s32 arg2) {
    if (_gcmapsects_isLoaded(arg1) == 0) {
        if ((arg2 & 1) && (((BF_w70_3 *)(arg0))->b)) {
            actor_freeModelResources(arg0);
        }
        if (arg2 & 2) {
            actor_disableCollision(arg0);
        }
        if (arg2 & 4) {
            actor_disableMarkerCollision(arg0);
        }
        if (arg2 & 8) {
            (*(u8 *)((s8 *)(arg0) + 0x65)) = (u8) ((*(u8 *)((s8 *)(arg0) + 0x65)) & 0xFFFE);
        }
        return 0;
    }
    if (arg2 & 2) {
        actor_enableCollision(arg0);
    }
    if (arg2 & 4) {
        actor_enableMarkerCollision(arg0);
    }
    if (arg2 & 8) {
        if ((arg2 & 0x10) && !((*(u16 *)((s8 *)(arg0) + 0x64)) & 1)) {
            _subaddiefade_startFadeIn(arg0);
        }
        ((Actor *)(arg0))->unk64_16 = 1;
    }
    return 1;
}


void subaddiesect_findSection(s32 arg0) {
    _gcmapsects_findByBounds(arg0 + 4);
}

s32 _gcmapsects_testSectionCollision(s32, s32, f32 *, f32 *, f32 *, s32);
s32 ml_getSlopeRotation(f32 *, f32 *, f32, f32);
void actor_setShadow(Actor *, f32 *, f32 *, s32);

typedef struct {
    u8 pad0[8];
    s32 unk8;
} Struct_subaddiesect_2;

s32 subaddiesect_snapToSection(Actor *this, s32 arg1, s32 arg2) {
    f32 sp5C[3];
    f32 sp50[3];
    f32 sp44[3];
    Struct_subaddiesect_2 *s;
    f32 sp34[3];

    ml_vec3f_copy(sp5C, this->position);
    ml_vec3f_copy(sp50, this->position);
    sp5C[1] += 100.0f;
    sp50[1] -= 100.0f;
    s = (Struct_subaddiesect_2 *)_gcmapsects_testSectionCollision(mapModel_getState(), arg1, sp5C, sp50, sp44, *(s32 *)((u8 *)this + 0x14));
    if (s != NULL) {
    if (arg2) {
        this->position[1] = sp50[1];
        if (ml_getSlopeRotation(sp34, sp44, *(f32 *)((u8 *)this + 0x48), 1.0f)) {
            *(f32 *)((u8 *)this + 0x44) = sp34[0];
            *(f32 *)((u8 *)this + 0x4C) = sp34[2];
        }
    }
    actor_setShadow(this, sp44, sp50, s->unk8);
    return 1;
    }
    return 0;
}
