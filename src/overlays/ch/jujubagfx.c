#include "common.h"
#include "gameflags.h"

typedef struct {
    u8 pad0[0x65];
    u8 pad65_5 : 3;
    u8 unk65_4 : 1;
    u8 pad65_0 : 4;
} Struct_chjujubagfx_C;

void _sumumbofx_updatePitchYawParticles(void *, f32, s32, s32, f32 *, f32 *, f32 *);
void _sumumbofx_updateFade(void *);
void _sumumbofx_startParticleAnimation(void *, f32);
f32 _sumumbofx_getSize(void *);
f32 _sumumbofx_getOpacity(void *);
void _chnewmumbo_getStoredPosition(Actor *, f32 *);
void activePlayer_getBodyPointPosition(s32, f32 *);
void *actor_getAdditionalMem(Actor *, u32);
Actor *actorList_getFromMarker(ActorMarker *);
s32 flag_getValue(s32);
s32 player_getCachedTransformation();
void actor_mark_delete(Actor *);
void _sumumbofx_init(Actor *, s32, s32, s16);
void _sumumbofx_initParticles(void *);
void _sumumbofx_resetParticles(void *, f32);
void _sumumbofx_completeParticleProgress(void *);
void _sumumbofx_startFadeIn(void *, f32);
void _sumumbofx_startFadeOut(void *, f32);
void _sumumbofx_setSoundMode(void *, s32);
void _sumumbofx_setOpacity(void *, f32);
void _sumumbofx_setParticleScale(void *, f32);
Actor *_subaddiefind_findNearestActor(f32 *, s32, s32, s32);
void _chjujubagfx_spawnJuju();

void chjujubagfx_setState(Actor *this, s32 arg1);

void chjujubagfx_update(Actor *this);
void func_80105834(Actor *);
void chjujubagfx_draw(s32 arg0, s32 arg1);
void chjujubagfx_free(s32 arg0);
void chjujubagfx_init(Actor *this);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);

ActorData D_80800470_chjujubagfx = {
    /*0x0*/ 0x2BE,
    /*0x2*/ 0x2F9,
    /*0x4*/ 0x63F,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chjujubagfx_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chjujubagfx_draw,
    /*0x18*/ 0x1388,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x4,
    /*0x28*/ chjujubagfx_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chjujubagfx_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

Vec3f D_808004B8_chjujubagfx = { { 0.0f, 0.0f, 0.0f } };
Vec3f D_808004C4_chjujubagfx = { { 0.0f, -14.0f, 0.0f } };

ActorData* chjujubagfx_getActorData()
{
    return &D_80800470_chjujubagfx;
}

void chjujubagfx_setState(Actor *this, s32 arg1) {
    void *mem;

    func_80101FDC(this, arg1);
    switch (arg1) {
        case 2:
            _sumumbofx_init(this, 1, 0xA, 0x9E4);
            mem = actor_getAdditionalMem(this, 1);
            _sumumbofx_initParticles(mem);
            _sumumbofx_setParticleScale(mem, 0.15f);
            _sumumbofx_completeParticleProgress(mem);
            _sumumbofx_resetParticles(mem, 360.0f);
            _sumumbofx_startFadeIn(mem, 0.5f);
            _sumumbofx_setOpacity(mem, 0.0f);
            _sumumbofx_setSoundMode(mem, 0);
            break;
        case 4:
            flag_setValueFalse(FLAG3_9F3_UNK);
            _sumumbofx_startFadeOut(actor_getAdditionalMem(this, 1), 0.5f);
            ((Struct_chjujubagfx_C *)this)->unk65_4 = 1;
            break;
    }
}

void chjujubagfx_init(Actor *this) {
    if (player_getCachedTransformation() != 0xD) {
        this->unk3C = _subaddiefind_findNearestActor(this->position, 0x190, -1, 0)->marker;
    } else {
        activePlayer_getBodyPointPosition(1, this->position);
    }
    this->unk64_20 = FALSE;
    chjujubagfx_setState(this, 2);
}

void chjujubagfx_free(s32 arg0) {
    if (actor_getAdditionalMem(arg0, 1)) {
        _sumumbofx_free(arg0, 1);
    }
}

void chjujubagfx_update(Actor *this) {
    Vec3f unk4C = D_808004B8_chjujubagfx;
    Vec3f unk40 = D_808004C4_chjujubagfx;
    void *mem = actor_getAdditionalMem(this, 1);
    f32 size;

    if (flag_getValue(FLAG3_9F3_UNK)) {
        chjujubagfx_setState(this, 4);
    }
    if (!this->unk64_20) {
        if (player_getCachedTransformation() != 0xD) {
            if (this->unk3C != NULL) {
                _chnewmumbo_getStoredPosition(actorList_getFromMarker(this->unk3C), this->position);
            }
        } else {
            activePlayer_getBodyPointPosition(1, this->position);
        }
    }
    switch (this->unk70_10) {
        case 2:
            _sumumbofx_updateFade(mem);
            _sumumbofx_updatePitchYawParticles(mem, 28.0f, 0, 0xA, this->position, unk40.f, unk4C.f);
            size = _sumumbofx_getSize(mem);
            if (size == 0.0f) {
                _sumumbofx_startParticleAnimation(mem, 10.0f);
                chjujubagfx_setState(this, 3);
            }
            break;
        case 3:
            _sumumbofx_updateFade(mem);
            _sumumbofx_updatePitchYawParticles(mem, 28.0f, 0, 0xA, this->position, unk40.f, unk4C.f);
            break;
        case 4:
            _sumumbofx_updateFade(mem);
            _sumumbofx_updatePitchYawParticles(mem, 28.0f, 0, 0xA, this->position, unk40.f, unk4C.f);
            size = _sumumbofx_getOpacity(mem);
            if (size < 0.05f) {
                actor_mark_delete(this);
            }
            break;
    }
}

void chjujubagfx_draw(s32 arg0, s32 arg1) {
    _sumumbofx_drawParticles(actor_getAdditionalMem(arg0, 1), arg1);
}

void chjujubagfx_spawnJuju(void) {
    f32 sp1C[3];

    player_getCachedCoords(sp1C);
    actor_spawnWithYaw_f32(0x2F9, sp1C, 0);
}

void chjujubagfx_registerJujuSpawner(void) {
    _chbaddiesetup_addCallback(_chjujubagfx_spawnJuju);
}
