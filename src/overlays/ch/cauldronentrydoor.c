#include "ch/cauldronentrydoor.h"
#include "gameflags.h"

s32 _chdoormake_openByFlag(Actor *, s32, s32);
void _chdoormake_setMotionSpeed(Actor *, f32);
void _chdoormake_entrypoint_6(Actor *, f32);
void _chdoormake_setPreset(Actor *, u32);
void _chdoormake_entrypoint_9(Actor *, s32, s32, s32);
void actor_setDrawListBit(Actor *, s32);
void actor_getModelBoundingBox(Actor *, void *, void *);
typedef struct {
    u8 pad0[8];
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
} Struct_chcauldronentrydoor_mem;

typedef struct {
    u8 pad0[0x18];
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    u8 pad24[0x20];
    f32 unk44;
    u8 pad48[0x26];
    u16 unk6E;
} Struct_ch_cauldronentrydoor_arg0;

void chcauldronentrydoor_actor395_update(Actor *arg0);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chcauldronentrydoor_free(s32 arg0);
void *func_80108ED0();
void chcauldronentrydoor_actor395_init(Actor *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chcauldronentrydoor_actor395_eventHandler(Actor *actor, s32 arg1, s32 arg2);
void chcauldronentrydoor_actor49F_update(Actor *arg0);
void chcauldronentrydoor_actor49F_init(Struct_ch_cauldronentrydoor_arg0 *arg0);
s32 chcauldronentrydoor_actor49F_eventHandler(Actor *arg0, s32 arg1, s32 arg2);

u32 D_80800520_chcauldronentrydoor[5] = { 0x001305B7, 0x000E00F3, 0x010C0019, 0x00167FBC, 0x00000000 };
u32 D_80800534_chcauldronentrydoor[3] = { 0x001304C7, 0x00180002, 0x00000000 };
u32 D_80800540_chcauldronentrydoor[4] = { 0x00130507, 0x00180002, 0x000A008C, 0x00000000 };

ActorData D_80800550_chcauldronentrydoor = {
    /*0x0*/ 0x331,
    /*0x2*/ 0x395,
    /*0x4*/ 0x8ED,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chcauldronentrydoor_actor395_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0x58E,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x1C00,
    /*0x28*/ chcauldronentrydoor_free,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0x18,
    /*0x34*/ chcauldronentrydoor_actor395_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x400,
    /*0x40*/ chcauldronentrydoor_actor395_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800598_chcauldronentrydoor = {
    /*0x0*/ 0xAC,
    /*0x2*/ 0x49F,
    /*0x4*/ 0x8EE,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chcauldronentrydoor_actor49F_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0xC00,
    /*0x28*/ chcauldronentrydoor_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chcauldronentrydoor_actor49F_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x402,
    /*0x40*/ chcauldronentrydoor_actor49F_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chcauldronentrydoor_actor395_init(Actor *arg0) {
    Struct_chcauldronentrydoor_mem *mem = actor_getAdditionalMem(arg0, 1);

    if (_chdoormake_openByFlag(arg0, 1, 0x58E) != 0) {
        _chdoormake_setMotionSpeed(arg0, 1.0f);
        _chdoormake_entrypoint_6(arg0, 2.0f);
        _chdoormake_setPreset(arg0, 0xB);
        _chdoormake_entrypoint_9(arg0, 0, 0x56, 0x14);
    }
    actor_setDrawListBit(arg0, 0);
    actor_getModelBoundingBox(arg0, mem, &mem->unkC);
    mem->unk14 = mem->unk8 + 40.0f;
    if (_glcutDll_isCutsceneActive(0x5B) != 0) {
        actor_mark_delete(arg0);
    }
}

void _chelectricfence_emitArc(Actor *, void *, void *);
void _subaddieaudioloop_update(Actor *, f32 *, u32, u32 *);
s32 rand_percentChance(f32);

void chcauldronentrydoor_actor395_update(Actor *arg0) {
    void *mem;

    _subaddieaudioloop_update(arg0, arg0->position, 1, D_80800520_chcauldronentrydoor);
    if (timer_reachedZero(&arg0->actorDataf[4]) != 0) {
        actor_enableCollision(arg0);
    }
    if (arg0->unk7C_12 && (flag_getValue(FLAG_436_PHYSICAL_CK_DRAWBRIDGE_OPEN) != 0) && (rand_percentChance(0.2f) != 0)) {
        mem = actor_getAdditionalMem(arg0, 1);
        _chelectricfence_emitArc(arg0, mem, (u8 *)mem + 0xC);
    }
    _chdoor_update(arg0);
}

s32 _chdoor_eventHandler(Actor*, s32, s32);
void _chelectricfence_spawnSpark(Actor*, f32*);
s32 actor_disableCollision(Actor*);
f32 actorMarker_getClosestPoint(s32, f32*);
void func_800FC6B0(s32);

s32 chcauldronentrydoor_actor395_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    s32 *unused = &arg2;
    f32 position[3];

    switch (arg1) {
        case 0x7:
            func_800FC6B0(0xE);
            return _chdoor_eventHandler(actor, arg1, arg2);
        case 0x3F:
            actorMarker_getClosestPoint(arg2, position);
            _chelectricfence_spawnSpark(actor, position);
            actor_disableCollision(actor);
            actor->actorDataf[4] = 0.2f;
            return 1;
    }
    return 0;
}

void chcauldronentrydoor_actor49F_init(Struct_ch_cauldronentrydoor_arg0 *arg0) {
    arg0->unk6E = (u16) (arg0->unk6E & 0xFE00);
    arg0->unk18 = 0.0f;
    if (flag_getValue(FLAG_436_PHYSICAL_CK_DRAWBRIDGE_OPEN, arg0) != 0) {
        arg0->unk1C = 360.0f;
    } else {
        arg0->unk1C = 270.0f;
    }
    arg0->unk20 = 0.5f;
    arg0->unk44 = (f32) arg0->unk1C;
}

s32 chcauldronentrydoor_actor49F_eventHandler(Actor *arg0, s32 arg1, s32 arg2)
{
  s32 temp_v1;
  s32 var_v0;
  if (arg1 == 0x95)
  {
    arg0->rotation[0] = arg0->actorDataf[1];
    return 1;
  }
  if (flag_getValue(FLAG_436_PHYSICAL_CK_DRAWBRIDGE_OPEN))
  {
    return 0;
  }
  if ((arg1 >= 0x68) && (arg1 < 0x6C))
  {
    temp_v1 = arg1 - 0x68;
    if (temp_v1 & 2)
    {
      var_v0 = 2;
    }
    else
    {
      if (arg0->unk6C_0 && arg0->unk6C_0)
      {
      }
      var_v0 = 1;
    }
    arg0->unk6C_0 = ((*((s32 *) (((u8 *) arg0) + 0x6C))) & (3 - var_v0)) + ((temp_v1 & 1) * var_v0);
    if (arg0->unk6C_0 == 3)
    {
      flag_setValueTrue(FLAG_436_PHYSICAL_CK_DRAWBRIDGE_OPEN);
      _capod_entrypoint_13(arg0->marker, NULL, 4, 0x10);
      func_800FC6B0(0xE);
    }
    return 1;
  }
  return 0;
}

void chcauldronentrydoor_free(s32 arg0) 
{
}
void chcauldronentrydoor_stopCameraShake()
{
    camShake_stop();
}

extern u32 _chcauldronentrydoor_stopCameraShake[];
s32 camShake_play(s32, f32, f32);
void timedFunc_set_1(f32, u32 *, s32);

void chcauldronentrydoor_actor49F_update(Actor *arg0) {
    if (arg0->unk6C_0 == 3) {
        switch (arg0->unk70_10) {
            case 1:
                arg0->actorDataf[0] += 1.0f;
                if (arg0->actorDataf[0] > 25.0f) {
                    func_80101FDC(arg0, 2);
                }
                break;
            case 2:
                if (arg0->actorDataf[1] < 360.0f) {
                    arg0->actorDataf[1] += arg0->actorDataf[2];
                    arg0->actorDataf[2] *= 1.16f;
                    if (arg0->actorDataf[1] > 360.0f) {
                        arg0->actorDataf[1] = 360.0f;
                    }
                    _subaddieaudioloop_update(arg0, arg0->position, 1, D_80800540_chcauldronentrydoor);
                } else {
                    func_80101FDC(arg0, 3);
                    _subaddieaudioquick_playSound(arg0, arg0->position, D_80800534_chcauldronentrydoor);
                    timedFunc_set_1(0.7f, _chcauldronentrydoor_stopCameraShake, camShake_play(0, 20.0f, 1.0f));
                }
                break;
        }
    }
    arg0->rotation[0] = arg0->actorDataf[1];
}

ActorData* chcauldronentrydoor_actor395_getActorData()
{
    return &D_80800550_chcauldronentrydoor;
}
ActorData* chcauldronentrydoor_actor49F_getActorData()
{
    return &D_80800598_chcauldronentrydoor;
}
