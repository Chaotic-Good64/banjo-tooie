#include "common.h"

f32 rand_f(void);
f32 rand_fBounded(f32, f32);
f32 time_getDelta(void);
f32 ml_normalizeAngle_f(f32);
void actor_getCenterPosition(Actor *, f32 *);
void ml_translateAngleDist_3D(f32[3], f32, f32, f32);
void _fxtwinkle_spawnAlternate(f32[3], s32);

void chdummyjigsaw_update(Actor *this) {
    f32 sp5C[3];
    f32 temp_f20;
    s32 i;

    if (this->unk7C_12) {
        for (i = 0; i < 4; i++) {
            if (rand_f() < 0.015f) {
                actor_getCenterPosition(this, sp5C);
                temp_f20 = rand_fBounded(0.0f, 360.0f);
                ml_translateAngleDist_3D(sp5C, temp_f20, rand_fBounded(0.0f, 360.0f), 40.0f);
                _fxtwinkle_spawnAlternate(sp5C, 0x9E2);
            }
        }
    }
    this->rotation[1] += time_getDelta() * 230.0f;
    this->rotation[1] = ml_normalizeAngle_f(this->rotation[1]);
}

typedef struct { u8 pad[0x64]; u32 hi : 11; u32 b : 1; u32 lo : 20; } BF_w64_20;

typedef struct {
    s32 unk0;
} Struct_ch_dummyjigsaw_arg0;

s32 chdummyjigsaw_eventHandler(Struct_ch_dummyjigsaw_arg0 *arg0, s32 arg1, s32 arg2) {
    if ((arg1 == 0x3E) && (((BF_w64_20 *)(arg0))->b)) {
        actorMarker_mark_delete(arg0->unk0);
        return 1;
    }
    return 0;
}

extern ActorData D_80800190_chdummyjigsaw;
ActorData* chdummyjigsaw_getActorData()
{
    return &D_80800190_chdummyjigsaw;
}
