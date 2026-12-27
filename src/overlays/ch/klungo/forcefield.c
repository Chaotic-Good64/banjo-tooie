#include "common.h"

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
} Struct_klungo_forcefield_arg0;

void chklungoforcefield_update(Actor *this);
void func_80105834(Actor *);
void chklungoforcefield_draw(Actor *actor, s32 arg1);
void chklungoforcefield_free(u8 *arg0);
void *func_80108ED0();
void chklungoforcefield_init(Actor *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chklungoforcefield_eventHandler(Struct_klungo_forcefield_arg0 *arg0, s32 arg1, s32 arg2);

ActorData D_80800400_chklungoforcefield = {
    /*0x0*/ 0xB4,
    /*0x2*/ 0x421,
    /*0x4*/ 0x822,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chklungoforcefield_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chklungoforcefield_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x10,
    /*0x26*/ 0x404,
    /*0x28*/ chklungoforcefield_free,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chklungoforcefield_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2000,
    /*0x40*/ chklungoforcefield_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

u32 D_80800448_chklungoforcefield[6] = { 0x00000000, 0x00000000, 0x3F000000, 0x3F800000, 0x3F800000, 0x00000000 };
u32 D_80800460_chklungoforcefield[3] = { 32, 224, 255 };
u32 D_8080046C_chklungoforcefield[5] = { 0x001305B7, 0x000E00F3, 0x010C0019, 0x00161F40, 0x00000000 };

ActorData* chklungoforcefield_getActorData()
{
    return &D_80800400_chklungoforcefield;
}
typedef struct {
    u8 pad0[0x18];
    s32 light;
    f32 unk1C;
    f32 rate;
    u8 effect;
} Struct_chklungoforcefield_actorData;
s32 rand_percentChance(f32);
f32 rand_fBounded(f32, f32);
s32 light_createNew(void);
void light_setPosition(s32, f32 *);
void light_setColors(s32, u32 *);
u8 func_800E8B74(u32);
void func_800E8DB0(u8, s32);
void func_800E8D28(u8, f32);
void func_800E8D5C(u8, void *, s16);
void _subaddiefade_startFadeIn(Actor *);
void actor_setDrawListMask(Actor *, u32);

void chklungoforcefield_init(Actor *arg0) {
    f32 scale;
    s32 light;
    Struct_chklungoforcefield_actorData *data = (Struct_chklungoforcefield_actorData *)arg0;

    if (rand_percentChance(0.5f)) {
        scale = 1.0f;
    } else {
        scale = -1.0f;
    }
    data->rate = rand_fBounded(30.0f, 45.0f) * scale;
    light = light_createNew();
    data->light = light;
    light_setPosition(light, arg0->position);
    light_setColors(data->light, D_80800460_chklungoforcefield);
    data->effect = func_800E8B74(0);
    func_800E8DB0(data->effect, 0xFF);
    func_800E8D28(data->effect, 1.0f);
    func_800E8D5C(data->effect, D_80800448_chklungoforcefield, 3);
    _subaddiefade_startFadeIn(arg0);
    actor_setDrawListMask(arg0, 0x40);
}

f32 time_getDelta(void);
s32 _subaddieaudioloop_update(Actor *, f32 *, u32, u32 *);
void _subaddieaudioloop_setVolume(Actor *, s32);
s32 _subaddiefade_getAlpha(Actor *);
f32 ml_mapEaseInOut_f(f32, f32, f32, f32, f32);
void light_setNearFar(s32, f32, f32);

void chklungoforcefield_update(Actor *this) {
    f32 dt = time_getDelta();
    f32 f;

    *(f32 *)((u8 *)this + 0x1C) += *(f32 *)((u8 *)this + 0x20) * dt;
    _subaddieaudioloop_update(this, this->position, 1, D_8080046C_chklungoforcefield);
    _subaddieaudioloop_setVolume(this, ml_mapEaseInOut_f(_subaddiefade_getAlpha(this), 0.0f, 255.0f, 8000.0f, 32767.0f));
    if (*(s32 *)((u8 *)this + 0x18) != 0) {
        f = ml_mapEaseInOut_f(_subaddiefade_getAlpha(this), 0.0f, 255.0f, 300.0f, 800.0f);
        light_setNearFar(*(s32 *)((u8 *)this + 0x18), f, f + f);
    }
}

s32 light_free(s32, s32, void *);
s32 func_800E8C08(u8);

void chklungoforcefield_free(u8 *arg0)
{
  s32 temp_a1;
  u8 temp_a0;
  temp_a1 = *((s32 *) (((s8 *) arg0) + 0x18));
  if (temp_a1 != 0)
  {
    light_free(temp_a1, *((s32 *) (((s8 *) arg0) + 0x18)), arg0);
    *((s32 *) (((s8 *) arg0) + 0x18)) = 0;
  }
  temp_a0 = *((u8 *) (((s8 *) arg0) + 0x24));
  if (temp_a0 != 0)
  {
    func_800E8C08(temp_a0);
    *((u8 *) (((s8 *) arg0) + 0x24)) = 0U;
  }
}

s32 chklungoforcefield_eventHandler(Struct_klungo_forcefield_arg0 *arg0, s32 arg1, s32 arg2) {
    s32 temp_a0;

    if (arg1 == 0x2C) {
        temp_a0 = arg0->unk18;
        if (temp_a0 != 0) {
            arg0->unk18 = _chlightfader_updateLight(temp_a0, 0x4019999A, 2, arg0);
        }
        _subaddiefade_startFadeOut(arg0);
        return 1;
    }
    return 0;
}

typedef struct {
    s32 unk0;
    f32 unk4;
    f32 unk8;
    u8 unkC;
} Struct_klungo_forcefield_288;

f32 ml_map_f(f32, f32, f32, f32, f32);
void actor_preDraw(Actor *);
void actor_setRenderSettings(Actor *);
void coords_setTargetRotation(f32 *);
void modelRender_drawModel(f32 *, f32 *, f32, s32, s32);

void chklungoforcefield_draw(Actor *actor, s32 arg1) {
    f32 sp3C[3];
    f32 sp38;
    s32 sp34;

    sp34 = actor->alpha;
    sp38 = ml_map_f(func_800E8C58(((Struct_klungo_forcefield_288 *)actor->actorDataf)->unkC), 0.0f, 255.0f, 0.6f, 1.0f);
    coords_setTargetRotation(sp3C);
    actor_setRenderSettings(actor);
    sp3C[2] += actor->actorDataf[1];
    actor->alpha = (f32)sp34 * sp38;
    modelRender_setPreDrawCallback(actor_preDraw, actor);
    modelRender_drawModel(actor->position, sp3C, actor->scale, actor_getScaledDrawOffset(actor), actor_setSecondaryModel(actor->marker));
    actor->alpha = sp34;
}
