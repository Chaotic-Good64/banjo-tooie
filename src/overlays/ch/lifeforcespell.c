#include "common.h"
#include "gameflags.h"

typedef struct {
    u8 pad0[0x58];
    f32 unk58;
    u8 pad5C[0x16];
    u16 unk72_10 : 6;
    u16 unk72_0 : 10;
} Struct_chlifeforcespell_2;

typedef struct {
    s32 unk0[3];
} Struct_chlifeforcespell_Color;

s16 _chmumbopad_getMagicEffectAsset(s32);
void _sumumbofx_init(Actor *, s32, s32, s16);
void *actor_getAdditionalMem(Actor *, u32);
void _sumumbofx_initParticles(void *);
void _sumumbofx_setLightParameters(void *, s32, s32 *);
void _sumumbofx_setParticleScale(void *, f32);
void _sumumbofx_startFadeIn(void *, f32);
void _sumumbofx_setFadeDuration(void *, f32);
Actor *actorList_getFromMarker(ActorMarker *);
void ml_vec3f_clear(f32 vec[3]);
s32 flag_getValue(s32);
s32 _subaddieskeleton_getBonePosition(Actor *, s32, f32[3]);
void _sumumbofx_updatePitchYawParticles(void *, f32, s32, s32, f32 *, f32 *, f32 *);
f32 _sumumbofx_getSize(void *);
s32 timer_reachedZero(f32 *);
s32 _sumumbofx_updateParticleProgress(void *, f32);
void _sumumbofx_startParticleAnimation(void *, f32);
void func_80101FDC(Actor *, u32);
void _chglowbo_queueSpawn();
void _sumumbofx_startFadeOut(void *, f32);
void _sumumbofx_free(Actor *, s32);
s32 event_sendToActorByMarker(ActorMarker *, s32, s32);
void actorMarker_mark_delete(ActorMarker *);
void flag_setValueTrue(s32);
void flag_setValueFalse(s32);
void _sumumbofx_updateFade(void *);
Actor *func_80108528(s32, f32 *, s32, Actor **);
void _subaddiefade_getColor(Actor *, f32 *);
void ml_lerpColor(f32 *, f32 *, void *, f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
f32 _sumumbofx_getOpacity(void *);

void chlifeforcespell_update(Actor *actor);
void func_80105834(Actor *);
void chlifeforcespell_draw(s32 arg0, s32 arg1);
void chlifeforcespell_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);

ActorData D_80800460_chlifeforcespell = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x45C,
    /*0x4*/ 0xFFFF,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chlifeforcespell_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chlifeforcespell_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x400,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chlifeforcespell_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x402,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

Struct_chlifeforcespell_Color D_808004A8_chlifeforcespell = { { 0, 0, 0 } };
f32 D_808004B4_chlifeforcespell[3] = { 0.0f, 90.0f, 0.0f };
s32 D_808004C0_chlifeforcespell[4] = { 255, 96, 255, 0 };

ActorData* chlifeforcespell_getActorData()
{
    return &D_80800460_chlifeforcespell;
}

void chlifeforcespell_init(Actor *actor) {
    Struct_chlifeforcespell_Color color = D_808004A8_chlifeforcespell;
    void *mem;

    _sumumbofx_init(actor, 1, 20, _chmumbopad_getMagicEffectAsset(13));
    mem = actor_getAdditionalMem(actor, 1);
    _sumumbofx_initParticles(mem);
    _sumumbofx_setLightParameters(mem, 150, color.unk0);
    _sumumbofx_setParticleScale(mem, 0.7f);
    _sumumbofx_startFadeIn(mem, 2.0f);
    _sumumbofx_setFadeDuration(mem, 3.0f);
}

void chlifeforcespell_update(Actor *actor) {
    f32 position[3];
    void *mem = actor_getAdditionalMem(actor, 1);
    Actor *other = actorList_getFromMarker(actor->unk3C);

    ml_vec3f_clear(position);
    if (flag_getValue(FLAG3_9DE_UNK)) {
        _subaddieskeleton_getBonePosition(other, actor->unk6C_0, actor->position);
        _sumumbofx_updatePitchYawParticles(mem, actor->actorDataf[3], 0, 20, position, actor->position, D_808004B4_chlifeforcespell);
        switch (actor->unk70_10) {
            case 1:
                if (_sumumbofx_getSize(mem) == 0.0f) {
                    timer_reachedZero(&actor->unk58);
                    if (_sumumbofx_updateParticleProgress(mem, 1.85f)) {
                        _sumumbofx_startParticleAnimation(mem, actor->actorDataf[4]);
                        func_80101FDC(actor, 2);
                        actor->unk58 = actor->actorDataf[4];
                    }
                }
                break;
            case 2:
                if (timer_reachedZero(&actor->unk58)) {
                    _chglowbo_queueSpawn();
                    _sumumbofx_startFadeOut(mem, 1.5f);
                    func_80101FDC(actor, 3);
                }
                break;
            case 3:
                if (_sumumbofx_getOpacity(mem) < 0.05f) {
                    _sumumbofx_free(actor, 1);
                    event_sendToActorByMarker(actor->unk3C, 0x4C, 0);
                    actorMarker_mark_delete(actor->marker);
                    flag_setValueTrue(FLAG3_9DF_UNK);
                    flag_setValueFalse(FLAG3_9DE_UNK);
                    return;
                }
                break;
        }
        _sumumbofx_updateFade(mem);
    }
}

void chlifeforcespell_draw(s32 arg0, s32 arg1) {
    _sumumbofx_drawScreenTint(actor_getAdditionalMem(arg0, 1), arg1);
    _sumumbofx_drawParticles(actor_getAdditionalMem(arg0, 1), arg1);
}

ActorMarker *chlifeforcespell_spawn(Actor **arg0, f32 *arg1, s32 arg2, f32 arg3, s32 arg4) {
    Actor *actor = func_80108528(0x45C, arg1, 0, arg0);

    actor->actorDataf[3] = arg2;
    actor->unk6C_0 = arg4;
    actor->actorDataf[4] = arg3;
    actor->unk58 = 1.85f;
    actor->unk3C = (*arg0)->marker;
    return actor->marker;
}

s32 chlifeforcespell_updateColor(Actor *this, ActorMarker *marker, f32 *arg2) {
    Struct_chlifeforcespell_2 *other = (Struct_chlifeforcespell_2 *)actorList_getFromMarker(marker);
    void *mem = actor_getAdditionalMem((Actor *)other, 1);
    f32 sp2C[3];
    s32 pad[2];

    if (flag_getValue(FLAG3_9DE_UNK) && (mem != NULL)) {
        _subaddiefade_getColor(this, sp2C);
        if (other->unk72_10 == 1) {
            ml_lerpColor(arg2, sp2C, D_808004C0_chlifeforcespell, ml_map_f(other->unk58, 0.0f, 1.85f, 1.0f, 0.0f));
        } else {
            ml_lerpColor(arg2, sp2C, D_808004C0_chlifeforcespell, _sumumbofx_getOpacity(mem));
        }
        return 1;
    }
    _subaddiefade_getColor(this, arg2);
    return 0;
}
