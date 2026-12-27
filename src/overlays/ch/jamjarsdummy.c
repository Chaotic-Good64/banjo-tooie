#include "common.h"
#include "gameflags.h"

void chjamjarsdummy_setState(Actor *this, s32 arg1) {
    this->unk79_4 = arg1;
    switch (this->unk79_4) {
        case 0:
            this->unk58 = 2.0f;
            _subaddiefade_setAlphaClamped(this, 0xFF);
            break;
        case 1:
            switch (this->unk6C_0) {
                case 0:
                    this->unk58 = 5.0f;
                    break;
                case 1:
                    this->unk58 = 5.0f;
                    break;
                case 2:
                    this->unk58 = 5.0f;
                    break;
            }
            break;
        case 2:
            this->unk58 = 2.0f;
            this->actorDataf[4] = 0.0f;
            break;
    }
}

f32 ml_map_f(f32, f32, f32, f32, f32);
f32 time_getDelta(void);
s32 flag_getAndSetValue(s32, s32);
void actor_mark_delete(Actor *);

void chjamjarsdummy_update(Actor *actor) {
    s32 alpha;
    s32 fade;

    actor->actorDataf[4] += time_getDelta();
    if (actor->unk6C_0 == 2) {
        _chswappy_spawnParticles(actor, 0);
    }
    switch (actor->unk79_4) {
        case 0:
            alpha = ml_map_f(actor->actorDataf[4], 0.0f, actor->unk58, 0.0f, 255.0f);
            _subaddiefade_setAlphaClamped(actor, alpha);
            if (alpha >= 0xFF) {
                chjamjarsdummy_setState(actor, 1);
            }
            break;
        case 1:
            if (flag_getAndSetValue(FLAG3_9F1_UNK, 0)) {
                actor_mark_delete(actor);
            }
            if (actor->unk58 < actor->actorDataf[4]) {
                chjamjarsdummy_setState(actor, 2);
            }
            break;
        case 2:
            fade = ml_map_f(actor->actorDataf[4], 0.0f, actor->unk58, 255.0f, 0.0f);
            _subaddiefade_setAlphaClamped(actor, fade);
            if (fade <= 0) {
                actor_mark_delete(actor);
            }
            break;
    }
}

void chjamjarsdummy_free(s32 arg0) 
{
}
typedef struct { u16 value; u16 pad; } Struct_chjamjarsdummy_init_a;
typedef struct { s16 value; s16 pad; } Struct_chjamjarsdummy_init_b;
extern Struct_chjamjarsdummy_init_a D_8080032C_chjamjarsdummy[];
extern Struct_chjamjarsdummy_init_b D_8080032E_chjamjarsdummy[];
s32 func_80103140(Actor *, u32, u16);
void func_80102424(Actor *, s32);
void chjamjarsdummy_init(Actor *actor) {
    func_80103140(actor, D_8080032C_chjamjarsdummy[actor->unk6C_0].value, actor->marker->unk16);
    func_80102424(actor, D_8080032E_chjamjarsdummy[actor->unk6C_0].value);
    chjamjarsdummy_setState(actor, 0);
}

typedef struct { u8 pad0[0x7E]; u8 unk7E_7 : 3; u8 unk7E_4 : 1; u8 unk7E_3 : 4; } Struct_jamjars;
void chjamjarsdummy_draw(Struct_jamjars *arg0, s32 arg1) {
    if ((*(s32 *)((u8 *)arg0 + 0x6C) & 0x1FF) == 2) {
        arg0->unk7E_4 = 1;
    } else {
        func_80101870(arg0, arg1);
    }
}

extern ActorData D_80800338_chjamjarsdummy;
ActorData* chjamjarsdummy_getActorData()
{
    return &D_80800338_chjamjarsdummy;
}
