#include "common.h"

void ch1pfreeze_update(Actor *this);
void func_80105834(Actor *);
void ch1pfreeze_draw(Actor *this, Gfx **gfx);
void ch1pfreeze_free(Actor *actor);
void *func_80108ED0();
void ch1pfreeze_init(s32 arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
int ch1pfreeze_eventHandler(Actor *actor, ActorEventId event, s32 arg2);

ActorData D_80800420_ch1pfreeze = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x2C5,
    /*0x4*/ 0x75D,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ ch1pfreeze_update,
    /*0x10*/ func_80105834,
    /*0x14*/ ch1pfreeze_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2,
    /*0x26*/ 0,
    /*0x28*/ ch1pfreeze_free,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0x24,
    /*0x32*/ 0,
    /*0x34*/ ch1pfreeze_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2412,
    /*0x40*/ ch1pfreeze_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData* ch1pfreeze_getActorData()
{
    return &D_80800420_ch1pfreeze;
}
void ch1pfreeze_init(s32 arg0) 
{
}
typedef struct {
    u8 pad0[0x72];
    u16 unk72_10 : 6;
    u16 unk72_0 : 10;
} Struct_ch1pfreeze_update_a;

typedef struct {
    s32 unk0;
} Struct_ch1pfreeze_0;

void ch1pfreeze_free(Actor *actor) {
    if (((Struct_ch1pfreeze_update_a *)actor)->unk72_10 < 4) {
        Struct_ch1pfreeze_0 *mem = actor_getAdditionalMem(actor, 0);
        character_checkInterrupt(mem->unk0, 15);
    }
}

int ml_timer_update(f32 *, f32);
f32 ml_mapNormal_f(f32, f32, f32);
f32 time_getDelta(void);

typedef struct {
    u8 pad0[0x10];
    s32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
} Struct_ch1pfreeze_update;

void ch1pfreeze_update(Actor *this) {
    Struct_ch1pfreeze_update *mem = actor_getAdditionalMem(this, 0);

    switch (((Struct_ch1pfreeze_update_a *)this)->unk72_10) {
        case 2:
            if (ml_timer_update(&mem->unk14, time_getDelta())) {
                ch1pfreeze_setState(this, 3);
            }
            mem->unk1C = 1.0f - mem->unk14 / mem->unk18;
            break;
        case 4:
            if (ml_timer_update(&mem->unk14, time_getDelta())) {
                actor_mark_delete(this);
                return;
            }
            mem->unk1C = mem->unk14 / mem->unk18;
            break;
    }
    mem->unk10 = ml_mapNormal_f(mem->unk1C, 0.0f, 128.0f);
}

s32 map_getActiveViewport();
s32 character_getCameraViewport(s32);
f32 character_getHitSphere(s32, f32 *, s32);
void func_80101870(Actor *, Gfx **);
void graphics_drawViewportColorOverlay(Gfx **, s32, void *);

typedef struct {
    s32 unk0;
    f32 unk4[3];
    s32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
} Struct_ch1pfreeze_14C;

void ch1pfreeze_draw(Actor *this, Gfx **gfx) {
    Struct_ch1pfreeze_14C *mem = actor_getAdditionalMem(this, 0);
    s32 i;
    f32 sum;
    f32 val;

    i = map_getActiveViewport();
    if (character_getCameraViewport(mem->unk0) != i) {
        sum = 0;
        if (((Struct_ch1pfreeze_update_a *)this)->unk72_10 != 4) {
            for (i = 0; i != 3; i++) {
                val = character_getHitSphere(mem->unk0, this->position, i);
                if (i != 2) {
                    this->rotation[0] = 0.0f;
                    sum += val;
                } else {
                    val = sum * 0.25f;
                    this->rotation[0] = 90.0f;
                }
                this->scale = mem->unk1C * (val / 75.0f);
                func_80101870(this, gfx);
            }
        }
    } else {
        graphics_drawViewportColorOverlay(gfx, mem->unk10, mem->unk4);
    }
}

int ch1pfreeze_setState(Actor *, s32);
int ch1pfreeze_eventHandler(Actor *actor, ActorEventId event, s32 arg2) {
    switch (event) {
    case 4:
        ch1pfreeze_setState(actor, 4);
        break;
    default:
        return 0;
    }
    return 1;
}

typedef struct { s32 unk0; s32 color[3]; s32 unk10; f32 unk14; f32 unk18; f32 unk1C; } FreezeStateData;
void _sufreezy_spawnImpact(ActorMarker *, s32);
void ml_vec3i_assign_value(s32 *, s32, s32, s32);
void func_80103110(Actor *, s32);
void func_80101FDC(Actor *, u32);

int ch1pfreeze_setState(Actor *actor, s32 state) {
    FreezeStateData *mem;
    mem = actor_getAdditionalMem(actor, 0);
    switch (state) {
    case 2:
        ml_vec3i_assign_value(mem->color, 0x80, 0xC0, 0xFF);
        mem->unk10 = 0;
        mem->unk14 = 0.25f;
        mem->unk18 = 0.25f;
        mem->unk1C = 0.0f;
        break;
    case 3:
        func_80103110(actor, 0);
        break;
    case 4:
        _sufreezy_spawnImpact(actor->marker, 8);
        mem->unk14 = 0.25f;
        mem->unk18 = 0.25f;
        func_80103110(actor, 1);
        break;
    }
    func_80101FDC(actor, state);
}

f32 character_getYaw(s32);
void character_getCoords(s32, f32 *);
Actor *actor_spawnWithYaw_f32(u32, f32 *, s32);

ActorMarker *ch1pfreeze_spawnOnCharacter(s32 arg0) {
    Actor *freeze;
    f32 position[3];

    character_getCoords(arg0, position);
    freeze = actor_spawnWithYaw_f32(0x2C5, position, 0);
    *(s32 *)actor_getAdditionalMem(freeze, 0) = arg0;
    freeze->rotation[1] = character_getYaw(arg0);
    ch1pfreeze_setState(freeze, 2);
    return freeze->marker;
}
