#include "common.h"
void chbouncycastle_playStepSounds(Actor *);
void func_80102424(Actor *, s32);
void flag_setValueTrue(s32);
#include "gameflags.h"

#include "core2/anctrl.h"
s32 flag_getValue(GameFlag);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chbouncycastle_Anim;

void chbouncycastle_actor34C_update(Actor *);
void func_80105834(Actor *);
void chbouncycastle_actor34C_draw(Actor *, GraphicsBuffers *);
void chbouncycastle_actor34C_init(Actor *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chbouncycastle_actor34C_eventHandler(Actor *arg0, s32 arg1, s32 arg2);
void chbouncycastle_actor351_update(u8 *arg0);
void func_80101870(Actor *, GraphicsBuffers *);
void chbouncycastle_actor351_init(u8 *arg0);
s32 chbouncycastle_actor351_eventHandler(Actor *this, s32 arg1, s32 arg2);
void func_80102EC0(Actor *);
void actorMarker_loadModel(Actor *, GraphicsBuffers *);
void func_80800828_chbouncycastle(s32 arg0);
s32 chbouncycastle_updateTransformCollision(Actor *this, s32 arg1, s32 arg2);

Struct_chbouncycastle_Anim D_80800910_chbouncycastle[4] = {
    { 0.0f, 0, 0 },
    { 7.0f, 0x112, 68 },
    { 7.0f, 0x112, 10 },
    { 7.0f, 0x112, 132 },
};

ActorData D_80800930_chbouncycastle = {
    /*0x0*/ 0x2AE,
    /*0x2*/ 0x34C,
    /*0x4*/ 0x6BD,
    /*0x6*/ 1,
    /*0x8*/ D_80800910_chbouncycastle,
    /*0xC*/ chbouncycastle_actor34C_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chbouncycastle_actor34C_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x1C08,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0x1C,
    /*0x32*/ 0,
    /*0x34*/ chbouncycastle_actor34C_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2402,
    /*0x40*/ chbouncycastle_actor34C_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800978_chbouncycastle = {
    /*0x0*/ 0x2B3,
    /*0x2*/ 0x351,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chbouncycastle_actor351_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x4,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chbouncycastle_actor351_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x602,
    /*0x40*/ chbouncycastle_actor351_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_808009C0_chbouncycastle = {
    /*0x0*/ 0xAC,
    /*0x2*/ 0x3C7,
    /*0x4*/ 0x7A0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ func_80102EC0,
    /*0x10*/ func_80105834,
    /*0x14*/ actorMarker_loadModel,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x800,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ func_80800828_chbouncycastle,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0xC02,
    /*0x40*/ chbouncycastle_updateTransformCollision,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800A08_chbouncycastle = {
    /*0x0*/ 0xAC,
    /*0x2*/ 0x3C8,
    /*0x4*/ 0x7A0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ func_80102EC0,
    /*0x10*/ func_80105834,
    /*0x14*/ actorMarker_loadModel,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x800,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ func_80800828_chbouncycastle,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0xC02,
    /*0x40*/ chbouncycastle_updateTransformCollision,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s16 D_80800A50_chbouncycastle[6] = { 0x0013, 0x04FA, 0x0018, 0x0002, 0x0011, 0x0000 };
f32 D_80800A5C_chbouncycastle[4] = { 0.2159091f, 0.4f, 0.65f, 0.88f };

ActorData* chbouncycastle_actor34C_getActorData()
{
    return &D_80800930_chbouncycastle;
}
ActorData* chbouncycastle_actor351_getActorData()
{
    return &D_80800978_chbouncycastle;
}
ActorData* chbouncycastle_actor3C7_getActorData()
{
    return &D_808009C0_chbouncycastle;
}
ActorData* chbouncycastle_actor3C8_getActorData()
{
    return &D_80800A08_chbouncycastle;
}
typedef struct {
    u8 pad0[0x28];
    s32 unk28;
} Struct_chbouncycastle_4_model;

void modelRender_setVertexList(s32);
s32 actor_getModelVtxList();
void actor_lockModelAsset(Actor *);
void actor_unlockModelAsset(Actor *);

void* actor_getAdditionalMem(Actor*, u32);
AnimCtrl* actor_getAnimCtrl(Actor*);
void func_800DF41C(s32);
void func_800DF830(s32);
s32 marker_loadModel(ActorMarker*);

void chbouncycastle_draw(Actor *actor) {
    s32 pad;
    Struct_chbouncycastle_4_model *model = marker_loadModel(actor->marker);
    s32 *mem = actor_getAdditionalMem(actor, 0);
    AnimCtrl *anim;

    actor_lockModelAsset(actor);
    mem[0] = model->unk28;
    if ((actor->unk8C != 0) && ((actor->unk70_10 == 2) || (actor->unk79_4 != 0))) {
        anim = actor_getAnimCtrl(actor);
        anctrl_updateAnimation(anim);
        func_800DF41C(func_8008B4D4(anim));
    } else {
        model->unk28 = 0;
    }
    if ((actor->unk79_4 != 1) && (actor->unk70_24 || actor->unk70_21)) {
        modelRender_setVertexList(actor_getModelVtxList(actor, model));
    }
    func_800DF830(1);
    actor_unlockModelAsset(actor);
    actor->unk7C_12 = TRUE;
}

void chbouncycastle_updateGlid(void **arg0) {
    s32 temp_v0;

    temp_v0 = actor_getGlidOwner();
    if (temp_v0 != 0) {
        _glidmake_freeRecord(temp_v0);
    }
    actor_setGlidOwner(arg0, _glidmake_createModelMeshData((*(u16 *)((s8 *)(*arg0) + 0x14)), 0));
}

typedef struct { u8 pad0[0x28]; s32 unk28; } Struct_chbouncycastle_model;
typedef struct { u8 pad0[0x79]; u8 unk79; } Struct_chbouncycastle_actor;
void *func_80103AA0(ActorMarker *);
s32 actor_setSecondaryModel(ActorMarker *);
void *modelRender_drawModel(f32 *, f32 *, f32, f32 *, s32);
void modelRender_setPreDrawCallback(s32 (*)(Actor *), Actor *);
void chbouncycastle_draw(Actor *);
void _chbouncycastle_draw(Actor *);

void chbouncycastle_actor34C_draw(Actor *arg0, GraphicsBuffers *arg1) {
    s32 *sp2C;
    u32 temp_a0;
    u8 temp_t5;
    u8 temp_v1;
    s32 temp_a1;
    Struct_chbouncycastle_actor *flags = (Struct_chbouncycastle_actor *)arg0;

    sp2C = actor_getAdditionalMem(arg0, 0);
    modelRender_setPreDrawCallback((s32 (*)(Actor *))_chbouncycastle_draw, arg0);
    modelRender_drawModel(NULL, NULL, arg0->scale, NULL, actor_setSecondaryModel(arg0->marker));
    if (arg0->unk7C_12) {
        ((Struct_chbouncycastle_model *)func_80103AA0(arg0->marker))->unk28 = *sp2C;
        temp_v1 = flags->unk79;
        temp_a0 = (u32)temp_v1 >> 4;
        if (temp_a0 != 0) {
            temp_a1 = temp_a0 - 1;
            temp_t5 = temp_a1 << 4;
            temp_t5 |= temp_v1 & 0xFF0F;
            flags->unk79 = temp_t5;
            if (((u32)(temp_t5 & 0xFF) >> 4) == 0) {
                chbouncycastle_updateGlid((void **)arg0);
            }
        }
    }
}

void chbouncycastle_actor34C_update(Actor *actor) {
    s32 state = actor->unk70_10;
    if (state == 2) {
        chbouncycastle_playStepSounds(actor);
        if (actor_isAnimStopped(actor)) {
            func_80102424(actor, 3);
            flag_setValueTrue(0xB2);
            actor->unk79_4 = 3;
        }
        state = actor->unk70_10;
    }
    if (state == 2 || actor->unk79_4 != 0) {
        actor->unk74_22 = 1;
    } else {
        actor->unk74_22 = 0;
    }
}

void _chappearfx_queueSpawn(Actor *, u32, u32, f32);
void actor_setAnimTimer(Actor *, f32);
Actor *func_80108528(s32, f32 *, s32, Actor **);

typedef struct {
    u8 pad0[0x4];
    f32 unk4[3];
    s32 unk10;
    f32 unk14;
} Struct_chbouncycastle_308;

s32 chbouncycastle_actor34C_eventHandler(Actor *arg0, s32 arg1, s32 arg2) {
    Struct_chbouncycastle_308 *local;
    Actor *actor;

    switch (arg1) {
        case 0xB:
            if (arg2 == 1) {
                _capod_entrypoint_14();
                _capod_entrypoint_13(arg0->marker, 0, 0xA, 0x2910);
                func_80108B04(arg0, 0x210);
                return 4;
            }
            return 3;
        case 0x49:
            if (arg2 == 0x20) {
                func_80102424(arg0, 2);
                actor_setAnimTimer(arg0, 0.21590909f);
                arg0->unk79_4 = 0;
                _capod_entrypoint_13(arg0->marker, 0, 1, 0x2830);
                return 1;
            }
            return 0;
        case 0x3D:
            local = actor_getAdditionalMem(arg0, 0);
            actor = func_80108528(0x210, local->unk4, local->unk14, &arg0);
            actor->unk74_7 = local->unk10;
            _chappearfx_queueSpawn(actor, 0x22, 1, 1.0f);
            break;
        default:
            return 0;
    }
    return 1;
}

typedef struct {
    u8 pad0[4];
    f32 unk4[3];
    s32 unk10;
    f32 unk14;
} Struct_chbouncycastle_45C_mem;
typedef struct {
    u8 pad0[0x79];
    u8 unk79;
} Struct_chbouncycastle_45C_actor;
void actor_scheduleSpawn(s32, s32 *, f32, s32);
s32 map_getCurrent(void);

void chbouncycastle_actor34C_init(Actor *arg0) {
    Struct_chbouncycastle_45C_mem *mem = actor_getAdditionalMem(arg0, 0);
    Struct_chbouncycastle_45C_actor *flags = (Struct_chbouncycastle_45C_actor *)arg0;

    _subaddiemarker_getPoints(arg0, 0x154, &mem->unk4[0], 1);
    if (flag_getValue(FLAG_0B2_UNK) == 0) {
        func_80102424(arg0, 1);
        actor_setAnimTimer(arg0, 0.2159091f);
    } else {
        actor_scheduleSpawn(0x210, (s32 *)&mem->unk4[0], mem->unk14, mem->unk10);
        func_80102424(arg0, 3);
    }
    flags->unk79 = (flags->unk79 & 0xFF0F) | 0x30;
    if (map_getCurrent() != 0xE1) {
        actor_disableMarkerCollision(arg0);
    }
}

f32 ml_map_f(f32, f32, f32, f32, f32);
u8 _subaddieaudioquick_newSoundSource(Actor *, f32 *);
void sfxsource_setTimedPitchRamp(u8, f32, f32, f32, f32);
u8 sfxsource_playSoundList(u8, f32 *, s16 *);
s32 actor_isAnimAt(Actor *, f32);

void chbouncycastle_playStepSounds(Actor *actor) {
    s32 i;
    s32 count = 4;
    f32 temp_f20;
    u8 sfx;

    for (i = 0; i < count; i++) {
        if (actor_isAnimAt(actor, D_80800A5C_chbouncycastle[i])) {
            temp_f20 = ml_map_f(i, 0.0f, count - 1, 0.3f, 0.5f);
            sfx = _subaddieaudioquick_newSoundSource(actor, actor->position);
            sfxsource_setTimedPitchRamp(sfx, 0.15f, 0.25f, temp_f20, temp_f20 + 0.12f);
            sfxsource_playSoundList(sfx, actor->position, D_80800A50_chbouncycastle);
        }
    }
}

s32 func_800CBB80(s32, s32);
s32 gcbound_findContainingBound(s32, s32, s32);

void chbouncycastle_actor351_init(u8 *arg0)
{
  s32 temp_v0;
  temp_v0 = gcbound_findContainingBound(arg0 + 4, 0x64, 1);
  *((s32 *) (((s8 *) arg0) + 0x28)) = temp_v0;
  if (temp_v0 != (-1))
  {
    func_800CBB80(*((s32 *) (((s8 *) arg0) + 0x28)), flag_getValue(FLAG_0B2_UNK));
  }
}

s32 collectable_spawnItem(s32, s32, s32, s32, s32);
s32 func_80101FDC(void *, s32);
s32 timer_reachedZero(void *);

void chbouncycastle_actor351_update(u8 *arg0)
{
  u32 temp_t6;
  temp_t6 = (u16) (*((u16 *) (((s8 *) arg0) + 0x72)));
  temp_t6 = temp_t6 >> 0xA;
  switch (temp_t6)
  {
    case 2:
      if (timer_reachedZero(arg0 + 0x58) != 0)
    {
      collectable_spawnItem(0x19, 1, 0, 1, 0);
      func_80101FDC(arg0, 1);
      return;
    }
      return;

    case 3:
      if (timer_reachedZero(arg0 + 0x58) != 0)
    {
      collectable_spawnItem(0x15, 1, 0, 1, 0);
      func_80101FDC(arg0, 1);
    }
      break;

  }

}

s32 chbouncycastle_actor351_eventHandler(Actor *this, s32 arg1, s32 arg2) {
    if (arg1 == 0x49) {
        if (_glcutDll_isCutsceneActive(0x22)) {
            _capod_entrypoint_13(this->marker, 0, 0xF, 0x2910);
            func_80101FDC(this, 2);
            this->unk58 = 0.15f;
            return 1;
        }
        if (_glcutDll_isCutsceneActive(0x21)) {
            _capod_entrypoint_13(this->marker, 0, 0xC, 0x2910);
            func_80101FDC(this, 3);
            this->unk58 = 0.15f;
            return 1;
        }
    }
    return 0;
}

void func_80800828_chbouncycastle(s32 arg0) 
{
}
typedef struct {
    u8 pad0[0x65];
    u8 pad65_1 : 7;
    u8 unk65_0 : 1;
    u8 pad66[6];
    u32 pad6C_21 : 11;
    u32 unk6C_9 : 12;
    u32 pad6C_0 : 9;
} Struct_chbouncycastle_830;

s32 chbouncycastle_updateTransformCollision(Actor *this, s32 arg1, s32 arg2) {
    s32 a;
    s32 b;

    if (arg1 == 0x95) {
        a = (((Struct_chbouncycastle_830 *)this)->unk6C_9 == 0x3C7) ? 1 : 0xB;
        b = (((Struct_chbouncycastle_830 *)this)->unk6C_9 == 0x3C7) ? 2 : 1;
        if (player_getCachedTransformation() == a) {
            mapModel_setAppendageVisibility(b, 0);
            actor_disableMarkerCollision(this);
            ((Struct_chbouncycastle_830 *)this)->unk65_0 = 0;
            return 1;
        }
        mapModel_setAppendageVisibility(b, 1);
        return 1;
    }
    return 0;
}
