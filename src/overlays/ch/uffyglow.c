#include "common.h"

typedef struct {
    f32 v[3];
} Struct_chchuffyglow_Vec3;

typedef struct {
    f32 unk0[3];
    f32 unkC[5][3];
    f32 unk48[5][4];
} Struct_chchuffyglow_Mem;

typedef struct {
    u8 pad0[0x58];
    f32 unk58;
} Struct_ch_uffyglow_arg0;

typedef struct {
    f32 v[5][3];
} Struct_chchuffyglow_Vec3Array;

void *actor_getAdditionalMem(Actor *, u32);
s32 chchuffy_getActorAim(ActorMarker *arg0, f32 *arg1, f32 *arg2);
s32 _subaddiefade_getAlpha(Actor *);
f32 time_getDelta(void);
void actor_mark_delete(Actor *);
void ml_vec3f_copy(f32 *, f32 *);
void ml_vec3f_apply_scale(f32 vec[3], f32 scale);
void ml_vec3f_subtract(f32 dst[3], f32 src[3]);
void camera_getCoords(f32[3]);
void ml_rotateOffsetPitchYaw(f32[3], f32, f32, f32, f32, f32);
void ml_getAnglesBetween(f32 *, f32 *, f32 *);
void *modelRender_drawModel(f32[3], f32[3], f32, f32[3], s32);
void _subaddiefade_setAlpha(Actor*, s32);
s32 *actorList_getFromMarker();
void *actor_spawnChild(s32, s32 **);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chchuffyglow_Anim;

void chchuffyglow_update(Actor *actor);
void func_80105834(Actor *);
void chchuffyglow_draw(Actor *actor, s32 arg1);
void chchuffyglow_free(s32 arg0);
void chchuffyglow_init(Struct_ch_uffyglow_arg0 *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);

Struct_chchuffyglow_Anim D_80800530_chchuffyglow[4] = {
    { 0.0f, 0, 0 },
    { 10000000.0f, 0x2CA, 0 },
    { 10000000.0f, 0x2CA, 0 },
    { 10000000.0f, 0x2CA, 0 },
};

Struct_chchuffyglow_Vec3 D_80800550_chchuffyglow = { { 0.0f, 0.0f, 0.0f } };
Struct_chchuffyglow_Vec3 D_8080055C_chchuffyglow = { { 0.0f, 0.0f, 0.0f } };
Struct_chchuffyglow_Vec3Array D_80800568_chchuffyglow = { { { 0.0f, -0.052f, 7.84f }, { 0.0f, -0.035f, 1.66f }, { 0.0f, -0.519f, -4.74f }, { 0.0f, -0.26f, -10.82f }, { 0.0f, -0.474f, -17.03f } } };
Struct_chchuffyglow_Vec3 D_808005A4_chchuffyglow = { { 0.0f, 2.91f, 4.3f } };

ActorData D_808005B0_chchuffyglow = {
    /*0x0*/ 0x2D3,
    /*0x2*/ 0x30E,
    /*0x4*/ 0x739,
    /*0x6*/ 1,
    /*0x8*/ D_80800530_chchuffyglow,
    /*0xC*/ chchuffyglow_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chchuffyglow_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x140C,
    /*0x28*/ chchuffyglow_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0x98,
    /*0x32*/ 0,
    /*0x34*/ chchuffyglow_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chchuffyglow_draw(Actor *actor, s32 arg1) {
    Struct_chchuffyglow_Vec3 sp7C = D_80800550_chchuffyglow;
    Struct_chchuffyglow_Vec3 sp70 = D_8080055C_chchuffyglow;
    f32 sp60[4];
    s32 skeleton;
    Struct_chchuffyglow_Mem *mem;
    s32 i;
    s32 animCtrl;

    animCtrl = actor_getAnimCtrl(actor);
    mem = actor_getAdditionalMem(actor, 0);
    actor_getRotation(actor, &sp70);
    anctrl_updateAnimation(animCtrl);
    skeleton = func_8008B4D4(animCtrl);
    boneTransformList_setScale(skeleton, 3, mem->unk0);
    for (i = 0; i < 5; i++) {
        boneTransformList_setScale(skeleton, i + 0x2A, mem->unkC[i]);
        ml_quat_fromEulerYXZ(sp60, mem->unk48[i]);
        boneTransformList_setRotation(skeleton, i + 0x2A, sp60);
    }
    func_800DF830(2);
    modelRender_setEnvAlpha(_subaddiefade_getAlpha(actor));
    func_800DF41C(skeleton);
    modelRender_drawModel(sp7C.v, sp70.v, actor->scale, NULL, actor_setSecondaryModel(actor->marker));
}

void chchuffyglow_update(Actor *actor) {
    Struct_chchuffyglow_Vec3Array offsets = D_80800568_chchuffyglow;
    Struct_chchuffyglow_Vec3 center = D_808005A4_chchuffyglow;
    f32 camera[3];
    s32 i;
    Struct_chchuffyglow_Mem *mem;

    mem = actor_getAdditionalMem(actor, 0);
    _chchuffy_getActorAim(actor->unk3C, actor->actorDataf, &actor->actorDataf[4]);
    switch (actor->unk70_10) {
        case 1:
            if (actor->unk58 <= 0.0f) {
                if (_subaddiefade_getAlpha(actor) < 0xFD) {
                    _subaddiefade_setAlpha(actor, _subaddiefade_getAlpha(actor) + 3);
                } else {
                    actor->unk70_10 = 2;
                }
            } else {
                actor->unk58 -= time_getDelta();
            }
            break;
        case 2:
            if (!actor->unk64_20) {
                actor->unk70_10 = 3;
            }
            break;
        case 3:
            if (_subaddiefade_getAlpha(actor) >= 7) {
                _subaddiefade_setAlpha(actor, _subaddiefade_getAlpha(actor) - 7);
            } else {
                actor_mark_delete(actor);
            }
            break;
    }
    actor->unk64_20 = _chchuffy_getActorAim(actor->unk3C, actor->actorDataf, &actor->actorDataf[4]);
    ml_vec3f_copy(mem->unk0, actor->actorDataf);
    ml_vec3f_apply_scale(mem->unk0, 0.006666667f);
    ml_vec3f_subtract(mem->unk0, center.v);
    camera_getCoords(camera);
    for (i = 0; i < 5; i++) {
        ml_rotateOffsetPitchYaw(mem->unkC[i], actor->actorDataf[4], actor->actorDataf[5], 0.0f, (i - 1.75f) * 750.0f, 0.0f);
        ml_getAnglesBetween(actor->actorDataf, camera, mem->unk48[i]);
        mem->unk48[i][1] += 90.0f;
        mem->unk48[i][2] = 180.0f - mem->unk48[i][0];
        mem->unk48[i][0] = 0.0f;
        ml_vec3f_apply_scale(mem->unkC[i], 0.006666667f);
        ml_vec3f_subtract(mem->unkC[i], offsets.v[i]);
    }
}

void chchuffyglow_free(s32 arg0) 
{
}

void chchuffyglow_init(Struct_ch_uffyglow_arg0 *arg0) {
    _subaddiefade_setAlpha(arg0, 0);
    arg0->unk58 = 5.0f;
    ((Actor *)(arg0))->unk64_20 = 1;
}

void chchuffyglow_spawnChild(s32 arg0)
{
  s32 *sp24;
  s32 *new_var;
  new_var = actorList_getFromMarker();
  sp24 = new_var;
  *((s32 *) (((s8 *) actor_spawnChild(0x30E, &sp24)) + 0x3C)) = (s32) (*sp24);
}

ActorData* chchuffyglow_getActorData()
{
    return &D_808005B0_chchuffyglow;
}
