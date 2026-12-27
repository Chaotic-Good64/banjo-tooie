#include "common.h"

extern s32 D_80800270_chfloorbubbles[];

f32 rand_f(void);
s32 rand_iBounded(s32, s32);
s32 func_800B53A4(s32);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
void particleEmitter_setMaxHeight(s32, s16);
void particleEmitter_emitN(s32, s32);

void chfloorbubbles_update(Actor *this) {
    f32 (*positions)[3];
    s32 count;
    s32 emitter;

    positions = actor_getAdditionalMem(this, 0);
    if (rand_f() < 0.1f) {
        count = rand_iBounded(0, 5);
        emitter = func_800B53A4(count);
        func_800BABB8(emitter, positions[this->unk6C_0], NULL, 1.0f, D_80800270_chfloorbubbles);
        particleEmitter_setMaxHeight(emitter, this->actorDataf[1]);
        particleEmitter_emitN(emitter, count);
        if (rand_f() < 0.75f) {
            this->unk6C_0 = rand_iBounded(0, 10);
        }
    }
}

f32 rand_fBounded(f32, f32);
void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
void ml_vec3f_add(f32[3], f32[3]);
void _subaddie3d_findVerticalCollision(f32[3], f32, f32, f32 *);
void _subaddie3d_findVerticalSurface(f32[3], f32, f32, f32 *);

void chfloorbubbles_init(Actor *this) {
    f32 (*positions)[3];
    s32 i;
    f32 yaw;

    positions = actor_getAdditionalMem(this, 0);
    for (i = 0; i < 10; i++) {
        yaw = rand_fBounded(0.0f, 359.0f);
        ml_vec3f_getVecFromYaw(positions[i], yaw, rand_fBounded(0.0f, (s32)(this->unk74_7 * 10)));
        ml_vec3f_add(positions[i], this->position);
        _subaddie3d_findVerticalCollision(positions[i], 100.0f, -100.0f, &positions[i][1]);
    }
    _subaddie3d_findVerticalSurface(this->position, 500.0f, 0.0f, &this->actorDataf[1]);
}

void chfloorbubbles_free(s32 arg0) 
{
}
extern ActorData D_808002CC_chfloorbubbles;
ActorData* chfloorbubbles_getActorData()
{
    return &D_808002CC_chfloorbubbles;
}
