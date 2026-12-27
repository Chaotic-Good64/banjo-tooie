#include "common.h"

typedef struct {
    u8 pad0[0x76];
    u16 unk76_7 : 9;
    u16 unk76_0 : 7;
} Struct_chjigsawbitcont;

typedef struct {
    s16 unk0;
    u8 pad2[0xE];
} Struct_chjigsawbitcont_9B4;

extern Struct_chjigsawbitcont_9B4 D_808009B4_chjigsawbitcont[];

void chjigsawbitcont_setState(Actor *this, s32 arg1) {
    func_80101FDC(this, arg1);
    if ((arg1 == 2) && !flag_getValue(D_808009B4_chjigsawbitcont[((Struct_chjigsawbitcont *)this)->unk76_7].unk0)) {
        flag_setValueTrue(D_808009B4_chjigsawbitcont[((Struct_chjigsawbitcont *)this)->unk76_7].unk0);
        func_80108B04(this, 0);
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    f32 unk4;
    f32 unk8;
    s16 unkC;
    s16 unkE;
} Struct_chjigsawbitcont_9A8;

extern Struct_chjigsawbitcont_9A8 D_808009A8_chjigsawbitcont[];

void* actor_getAdditionalMem(Actor*, u32);
void _chjigsawcollect_spawn(Actor**, s32, s32);
void actor_callInitOnce(Actor*);

typedef struct {
    u8 pad0[0x24];
    s16 unk24;
} Struct_chjigsawbitcont_84;

void chjigsawbitcont_spawnPiece(Actor *, s32, s32);

s32 chjigsawbitcont_updateEvent(Actor *arg0, s32 arg1, s32 arg2) {
    Struct_chjigsawbitcont_84 *mem;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
        case 0x3D:
            if (arg2 == -1) {
                _chjigsawcollect_spawn(&arg0, D_808009A8_chjigsawbitcont[arg0->unk74_7].unk0, 0);
            } else {
                for (i = 0; i < D_808009A8_chjigsawbitcont[arg0->unk74_7].unk2; i++) {
                    if (!flag_getValue(D_808009A8_chjigsawbitcont[arg0->unk74_7].unkE + i)) {
                        chjigsawbitcont_spawnPiece(arg0, i, arg2);
                    } else {
                        mem->unk24++;
                    }
                }
            }
            break;
        case 0xA:
            if (!arg0->unk74_21) {
                actor_callInitOnce(arg0);
            }
            if (arg2 == arg0->unk74_7 && !flag_getValue(D_808009A8_chjigsawbitcont[arg0->unk74_7].unkC)) {
                chjigsawbitcont_setState(arg0, 2);
            }
            break;
        default:
            return 0;
    }
    return 1;
}

f32 time_getDelta(void);
void comusic_fadeTrack(s32, s32, s32);
void comusic_stopTrackWhenSilent(s32);
void chjigsawbitcont_updateTimer(Actor *actor) {
    Struct_chjigsawbitcont_84 *mem = actor_getAdditionalMem(actor, 0);
    f32 delta;
    if (!((Struct_chjigsawbitcont *)actor)->unk76_7 &&
        !((Struct_chjigsawbitcont *)actor)->unk76_7 &&
        !((Struct_chjigsawbitcont *)actor)->unk76_7) { }
    if (!actor->unk64_20) return;
    delta = time_getDelta();
    actor->actorDataf[4] -= delta;
    if (actor->actorDataf[4] < 0.0f) {
        actor->unk64_20 = 0;
        actor->actorDataf[4] = 0.0f;
        if (mem->unk24 < D_808009A8_chjigsawbitcont[((Struct_chjigsawbitcont *)actor)->unk76_7].unk2) {
            if (comusic_isTrackQueued(5)) {
                comusic_fadeTrack(5, 0, 0x1F40);
                comusic_stopTrackWhenSilent(5);
            }
        }
    }
}

void actor_mark_delete(Actor *);
void ml_vec3s_to_vec3f(f32 dst[3], s16 src[3]);
s32 _gccubesearch_findPropsByActorId(s32, s16 **, s32);

typedef struct {
    f32 nodes[3][3];
    s16 unk24;
} Struct_chjigsawbitcont_2E4;

void chjigsawbitcont_init(Actor *this) {
    s16 *nodes[3];
    Struct_chjigsawbitcont_2E4 *local;
    s32 count;
    s32 i;

    local = (Struct_chjigsawbitcont_2E4 *)actor_getAdditionalMem(this, 0);
    ((Struct_chjigsawbitcont *)this)->unk76_7 -= 0x32;
    if (((Struct_chjigsawbitcont *)this)->unk76_7 != 0) {
        actor_mark_delete(this);
        return;
    }
    if (collectable_isCollected(D_808009A8_chjigsawbitcont[((Struct_chjigsawbitcont *)this)->unk76_7].unk0, 1)) {
        actor_mark_delete(this);
        return;
    }
    local->unk24 = 0;
    count = _gccubesearch_findPropsByActorId(0x312, nodes, 3);
    for (i = 0; i < count; i++) {
        ml_vec3s_to_vec3f(local->nodes[i], nodes[i]);
    }
    if (flag_getValue(D_808009B4_chjigsawbitcont[((Struct_chjigsawbitcont *)this)->unk76_7].unk0)) {
        func_80108B04(this, 1);
    }
}

typedef struct 
{
  s16 unk0;
  s16 unk2;
  u8 pad4[0xC];
} Struct_chjigsawbitcont_40C;
extern s16 D_808009B6_chjigsawbitcont[][8];
void collectable_collectItem(s32, s32);
void comusic_fadeTrack(s32, s32, s32);

void chjigsawbitcont_collectPiece(Actor *arg0)
{
  Actor *actor;
  Struct_chjigsawbitcont_2E4 *local;
  f32 ratio;
  int new_var;
  actor = actorList_getFromMarker(arg0->unk3C);
  local = (Struct_chjigsawbitcont_2E4 *) actor_getAdditionalMem(actor, 0);
  local->unk24++;
  flag_setValueTrue(D_808009B6_chjigsawbitcont[actor->unk74_7][0] + arg0->unk6C_0);
 if (0) { }
  if (local->unk24 == ((Struct_chjigsawbitcont_40C *) D_808009A8_chjigsawbitcont)[actor->unk74_7].unk2)
  {
    collectable_collectItem(((Struct_chjigsawbitcont_40C *) D_808009A8_chjigsawbitcont)[actor->unk74_7].unk0, 1);
    soundEffect_play(5);
    func_80108B04(actor, -1);
    return;
  }
  if (!actor->unk64_20)
  {
    new_var = ((Struct_chjigsawbitcont_40C *) D_808009A8_chjigsawbitcont)[actor->unk74_7].unk2;
    ratio = ((f32) local->unk24) / ((f32) new_var);
    actor->actorDataf[4] = 1.75f * ratio;
    soundEffect_play(5);
  }
  else
  {
    ratio = 1.0f / ((f32) ((Struct_chjigsawbitcont_40C *) D_808009A8_chjigsawbitcont)[actor->unk74_7].unk2);
    actor->actorDataf[4] = actor->actorDataf[4] + (1.75f * ratio);
    comusic_fadeTrack(5, 0x7FFF, 0x1F40);
  }
  actor->unk64_20 = 1;
}

extern ActorData D_808009B8_chjigsawbitcont;
ActorData* chjigsawbitcont_actor180_getActorData()
{
    return &D_808009B8_chjigsawbitcont;
}

f32 rand_fBounded(f32, f32);
void ml_vec3f_copy(f32 *, f32 *);
void _subaddiebounce_initVelocity(Actor *);
void _subaddieDll_entrypoint_4(Actor *, s32);

void chjigsawbitcont_configurePieceState(Actor *actor, s32 arg1) {
    s32 state;

    func_80101FDC(actor, arg1);
    state = actor->unk70_10;
    switch (state) {
        case 2:
            actor->unk79_4 = 3;
            actor->actorDataf[3] = rand_fBounded(0.0f, 250.0f);
            _subaddiebounce_initVelocity(actor);
            actor->unk64_16 = 1;
            break;
        case 3:
            ml_vec3f_copy(actor->position, actor->actorDataf);
            _subaddieDll_entrypoint_4(actor, 0);
            break;
        case 4:
            ml_vec3f_copy(actor->position, actor->actorDataf);
            actor->unk64_16 = 1;
            break;
    }
}

s32 coords_isSphereVisible(s32, f32);
s32 func_8001211C(void);
f32 rand_f(void);
s32 particleEmitter_spawnFromCommands(f32[3], f32[3], f32, s32, s32*);
s32 func_8010C9B0(f32[3], u32);
void actor_mark_delete(Actor*);
extern s32 D_80800A00_chjigsawbitcont;

void chjigsawbitcont_collect(s32 arg0) {
    s32 sp24;
    s32 temp_a0;

    temp_a0 = arg0 + 4;
    sp24 = temp_a0;
    if ((coords_isSphereVisible(temp_a0, 50.0f) != 0) && !(func_8001211C() & 3) && (rand_f() < 0.1f)) {
        particleEmitter_spawnFromCommands(sp24, 0, 1.0f, 2, &D_80800A00_chjigsawbitcont);
    }
    if (func_8010C9B0(sp24, 0x32) != 0) {
        chjigsawbitcont_collectPiece(arg0);
        actor_mark_delete(arg0);
    }
}

f32 time_getDelta(void);
void _subaddieaudioquick_playSound(Actor*, f32[3], s32*);

extern s32 D_808009A0_chjigsawbitcont[];
void chjigsawbitcont_configurePieceState(Actor *, s32);

void chjigsawbitcont_update(Actor *arg0) {
    f32 delta;

    switch (arg0->unk70_10) {
        case 1:
            arg0->unk64_16 = FALSE;
            if (arg0->unk58 > 0.0f) {
                arg0->unk58 -= time_getDelta();
            } else {
                chjigsawbitcont_configurePieceState(arg0, 2);
            }
            break;
        case 2:
            delta = time_getDelta();
            chjigsawbitcont_collect(arg0);
            if (arg0->unk79_4 >= 3) {
                if (_subaddiebounce_update(arg0)) {
                    arg0->unk79_4 = 2;
                    _subaddieaudioquick_playSound(arg0, arg0->position, D_808009A0_chjigsawbitcont);
                }
                arg0->rotation[1] += 360.0f * delta;
                arg0->rotation[0] += 360.0f * delta;
            } else if (_subaddiebounce_updateVertical(arg0)) {
                arg0->unk79_4--;
                if (arg0->unk79_4 <= 0) {
                    chjigsawbitcont_configurePieceState(arg0, 3);
                }
                _subaddieaudioquick_playSound(arg0, arg0->position, D_808009A0_chjigsawbitcont);
            }
            break;
        case 3:
        case 4:
            chjigsawbitcont_collect(arg0);
            break;
    }
}

void chjigsawbitcont_actor17F_init(u8 *arg0) {
    *(f32 *)(arg0 + 0x38) = 0.2f;
    *(f32 *)(arg0 + 0x34) = -1500.0f;
    *(f32 *)(arg0 + 0x24) = 840.0f;
}

void chjigsawbitcont_spawnPiece(Actor *arg0, s32 arg1, s32 arg2) {
    Actor *a = (Actor *)actor_spawnChild(0x17F, &arg0);
    f32(*mem)[3] = actor_getAdditionalMem(arg0, 0);
    a->unk6C_0 = arg1;
    ml_vec3f_copy(a->actorDataf, mem[a->unk6C_0]);

    a->unk3C = arg0->marker;
    a->unk58 = rand_fBounded(D_808009A8_chjigsawbitcont[arg0->unk74_7].unk4,
                             D_808009A8_chjigsawbitcont[arg0->unk74_7].unk8);
    switch (arg2) {
    case 0:
        _subaddieDll_entrypoint_4(a, 1);
        break;

    case 1:
        chjigsawbitcont_configurePieceState(a, 4);
        break;
    }
}

extern ActorData D_80800A28_chjigsawbitcont;
ActorData* chjigsawbitcont_actor17F_getActorData()
{
    return &D_80800A28_chjigsawbitcont;
}
