#include "common.h"
#include "gameflags.h"

void _capod_entrypoint_13(ActorMarker *, ActorMarker *, u32, u32);
void func_80103110(Actor *, s32);
void func_80102FE8(Actor *, s32);
void func_80101FDC(Actor *, u32);

void chhellterskeltermouth_update(Actor *actor);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chhellterskeltermouth_init(Actor *self);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chhellterskeltermouth_eventHandler(Actor *, ActorEventId, s32);

ActorData D_80800330_chhellterskeltermouth = {
    /*0x0*/ 0x1AA,
    /*0x2*/ 0x340,
    /*0x4*/ 0x77E,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chhellterskeltermouth_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0xDAC,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0xC00,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chhellterskeltermouth_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2402,
    /*0x40*/ chhellterskeltermouth_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80800378_chhellterskeltermouth[3] = { 0x001304CC, 0x000D00A6, 0x00C00000 };
s32 D_80800384_chhellterskeltermouth[7] = { 0x001304AD, 0x000105DC, 0x0BB8000E, 0x0094009E, 0x00190016, 0x6D600000, 0x00000000 };

ActorData* chhellterskeltermouth_getActorData()
{
    return &D_80800330_chhellterskeltermouth;
}
void ml_vec3f_interpolate(f32*, f32*, f32*, f32);

void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
f32 ml_mapEaseInOut_f(f32, f32, f32, f32, f32);
s32 timer_reachedZero(f32 *);

void chhellterskeltermouth_updateLoopSound(s32);

void chhellterskeltermouth_update(Actor *actor) {
    switch (actor->unk70_10) {
        case 1:
            break;
        case 2: {
            s32 done = timer_reachedZero(&actor->unk58);
            f32 progress = ml_mapEaseInOut_f(actor->unk58, 0.0f, 2.5f, 1.0f, 0.0f);

            ml_vec3f_interpolate(actor->position, &actor->actorDataf[4], &actor->actorDataf[0], progress);
            if (done) {
                actor->unk58 = 0.7f;
                func_80101FDC(actor, 3);
                _subaddieaudioquick_playSound(actor, actor->position, D_80800378_chhellterskeltermouth);
            }
            chhellterskeltermouth_updateLoopSound((s32)actor);
            break;
        }
        case 3:
            if (timer_reachedZero(&actor->unk58)) {
                actor->unk58 = 2.5f;
                func_80101FDC(actor, 4);
            }
            break;
        case 4: {
            s32 done = timer_reachedZero(&actor->unk58);
            f32 progress = ml_mapEaseInOut_f(actor->unk58, 0.0f, 2.5f, 0.0f, 1.0f);

            ml_vec3f_interpolate(actor->position, &actor->actorDataf[4], &actor->actorDataf[0], progress);
            if (done) {
                actor->unk58 = 0.7f;
                func_80101FDC(actor, 5);
                _subaddieaudioquick_playSound(actor, actor->position, D_80800378_chhellterskeltermouth);
            }
            chhellterskeltermouth_updateLoopSound((s32)actor);
            break;
        }
        case 5:
            if (timer_reachedZero(&actor->unk58)) {
                actor->unk58 = 2.5f;
                func_80101FDC(actor, 2);
            }
            break;
    }
}

void ml_vec3f_copy(f32 *, f32 *);

void chhellterskeltermouth_init(Actor *self) {
    ml_vec3f_copy(&self->actorDataf[0], self->position);
    ml_vec3f_copy(&self->actorDataf[4], self->position);
    self->actorDataf[5] -= 350.0f;
    if (flag_getValue(FLAG_0A4_UNK)) {
        actor_enableCollision(self);
        func_80102FE8(self, 0);
        func_80101FDC(self, 4);
        self->unk58 = 2.5f;
    } else {
        func_80103110(self, 0);
    }
}

s32 chhellterskeltermouth_eventHandler(Actor *actor, ActorEventId event, s32 arg2) {
    if (event == 0xA) {
        _capod_entrypoint_13(actor->marker, NULL, 0x1A, 0x2010);
        actor_enableCollision(actor);
        func_80103110(actor, 1);
        func_80102FE8(actor, 0);
        func_80101FDC(actor, 4);
        actor->unk58 = 2.5f;
    } else {
        return 0;
    }
    return 1;
}

s32 _subaddieaudioloop_update(Actor*, f32*, u32, u32*);

void chhellterskeltermouth_updateLoopSound(s32 arg0) {
    _subaddieaudioloop_update(arg0, arg0 + 4, 1, D_80800384_chhellterskeltermouth);
}
