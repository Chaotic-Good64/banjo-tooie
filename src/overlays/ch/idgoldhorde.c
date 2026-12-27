#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0x4];
    f32 unk8;
} Struct_ch_idgoldhorde_sp24;

typedef struct {
    u8 pad0[0x48];
    f32 unk48;
    u8 pad4C[0x19];
    u8 unk65;
    u8 pad66[0x10];
    u16 unk76;
} Struct_ch_idgoldhorde_arg0;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    f32 unk8;
} Struct_ch_idgoldhorde_temp_s0;

extern s32 _chidgoldhorde_spawnSparkle;

Actor *actorList_getFromMarker(ActorMarker *);
void ml_vec3s_to_vec3f(f32 dst[3], s16 src[3]);
void ml_vec3f_add(f32[3], f32[3]);
void _fxsparkle_spawnAtPosition(f32*, u32);
void* actor_getAdditionalMem(Actor*, u32);
s32 mapModel_getSectionId(s32);
f32 rand_f(void);
s32 rand_iBounded(s32, s32);

void chidgoldhorde_update(s32 *arg0);
void func_80102EC0(Actor *);
void func_8010A730(Actor *, GraphicsBuffers *);
void chidgoldhorde_init(Struct_ch_idgoldhorde_arg0 *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);

ActorData D_808001F0_chidgoldhorde = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x1BD,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chidgoldhorde_update,
    /*0x10*/ func_80102EC0,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x4,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0xC,
    /*0x32*/ 0,
    /*0x34*/ chidgoldhorde_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2202,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData* chidgoldhorde_getActorData()
{
    return &D_808001F0_chidgoldhorde;
}

void chidgoldhorde_init(Struct_ch_idgoldhorde_arg0 *arg0) {
    Struct_ch_idgoldhorde_sp24 *sp24;
    s32 temp_a0;

    sp24 = actor_getAdditionalMem(arg0, 0);
    temp_a0 = mapModel_getSectionId(0);
    sp24->unk0 = (s16) ((u32) arg0->unk76 >> 7);
    sp24->unk2 = _glidmake_getMeshVertexCount(temp_a0, sp24->unk0);
    sp24->unk8 = (f32) (arg0->unk48 * 0.0027777778f);
    arg0->unk65 = (u8) (arg0->unk65 & 0xFFFE);
}

void chidgoldhorde_spawnSparkle(s16 *position, s16 arg1, ActorMarker *marker, s8 *normal) {
    Actor *actor;
    Struct_ch_idgoldhorde_temp_s0 *mem;
    f32 sparklePosition[3];
    f32 offset[3];
    s32 i;

    actor = actorList_getFromMarker(marker);
    mem = (Struct_ch_idgoldhorde_temp_s0 *)actor_getAdditionalMem(actor, 0);
    if (mem->unk6 == mem->unk4++) {
        ml_vec3s_to_vec3f(sparklePosition, position);
        for (i = 0; i < 3; i++) {
            offset[i] = normal[i] * 0.39370078f;
        }
        ml_vec3f_add(sparklePosition, offset);
        _fxsparkle_spawnAtPosition(sparklePosition, 9);
    }
}

void chidgoldhorde_update(s32 *arg0) {
    Struct_ch_idgoldhorde_temp_s0 *temp_s0;
    s32 sp20;

    temp_s0 = actor_getAdditionalMem(arg0, 0);
    if (rand_f() < temp_s0->unk8) {
        sp20 = mapModel_getSectionId(0);
        temp_s0->unk4 = 0;
        temp_s0->unk6 = rand_iBounded(0, temp_s0->unk2);
        _glid_applyNormalCallbacks(sp20, temp_s0->unk0, &_chidgoldhorde_spawnSparkle, *arg0);
    }
}
