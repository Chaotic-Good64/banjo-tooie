#include "common.h"

typedef struct { u8 pad0[0x4C]; s16 unk4C; } Struct_800EDA24;
#include "core2/1EC6180.h"

extern s16 D_80123580[];

void func_800EC890(s32 arg0) 
{
}
void func_800EC898(unkStruct800EC898* arg0, s32 arg1, s32 arg2, s32 arg3) {
    unkStruct800EC898_var_t0* var_t0;
    unkStruct800EC898_var_t0* var_t7;
    s32 var_v1;
    s32 temp_lo;
    s32 temp_v0;
    s16 temp_v0_2;
    int new_var;

    temp_v0 = map_getCurrent();
    var_t0 = (unkStruct800EC898_var_t0*) D_80123580;
    var_t7 = (unkStruct800EC898_var_t0*) D_80123580;
    while (var_t0->unk0 != 0) {
        if ((temp_v0 != var_t0->unk0) || (arg3 != var_t0->unk2)) {
        }
        else { 
            break; 
        }
        var_t0++;
    }
    arg0->unk14 = 2048.0f / ((f32)(var_t0->unk4));
    arg0->unkC = (f32)((var_t0->unk6 << 6));
    _glidmake_getMeshBounds(arg2, arg3, arg0, (s32)(((u8*)arg0) + 6));
    temp_lo = arg1 / 10;
    do {
    } while (0);
    if (temp_lo & 1) {
        arg0->unk1A = 0;
    } else {
        arg0->unk1A = 1;
    }
    if (temp_lo & 2) {
        arg0->unk1B = 0;
    } else {
        arg0->unk1B = 1;
    }
    if (temp_lo & 4) {
        arg0->unk1C = 0;
    } else {
        arg0->unk1C = 1;
    }
    temp_v0_2 = arg0->unk18;
    if (temp_v0_2 == 0) {
        arg0->unk1C = (new_var = 0);
        return;
    }
    arg0->unk10 = (f32)(50.0f / ((f32)temp_v0_2));
}

void func_800EC9E0(s32 arg0, s32 arg1, s32 arg2) {
}
// Vertex colour fade: scales the r, g, b and a of every vertex.
void setStruct6DsOpacity_updateVertexColor(s32 arg0, Vtx *src, Vtx *dst, s32 count, Subaddie *arg4) {
    f32 progress;
    f32 delta[4];
    Vtx *end;

    progress = arg4->unk70 / arg4->unk74;
    delta[0] = (arg4->unk60[0] - arg4->unk50[0]) * progress;
    delta[1] = (arg4->unk60[1] - arg4->unk50[1]) * progress;
    delta[2] = (arg4->unk60[2] - arg4->unk50[2]) * progress;
    delta[3] = (arg4->unk60[3] - arg4->unk50[3]) * progress;
    end = count + src;
    for (; src < end; src++, dst++) {
        dst->v.cn[0] = (arg4->unk50[0] + delta[0]) * src->v.cn[0];
        dst->v.cn[1] = (arg4->unk50[1] + delta[1]) * src->v.cn[1];
        dst->v.cn[2] = (arg4->unk50[2] + delta[2]) * src->v.cn[2];
        dst->v.cn[3] = (arg4->unk50[3] + delta[3]) * src->v.cn[3];
    }
}

void setStruct6DsOpacity_offsetVertices(s32 arg0, unkStruct800ECD60_var1 *arg1, unkStruct800ECD60_var1 *arg2, s32 arg3, unkStruct800ECD60 *arg4) {
    unkStruct800ECD60_var1 *end;
    f32 sp28[3];
    f32 temp_f0;

    temp_f0 = arg4->unk44 / arg4->unk48;
    temp_f0 = temp_f0 * temp_f0 * temp_f0 * temp_f0;

    ml_vec3f_interpolate(
        sp28,
        &arg4->unk2C,
        &arg4->unk38,
        temp_f0
    );

    end = (unkStruct800ECD60_var1 *)((arg3 * 0x10) + (u8 *)arg1);

    if (arg1 < end) {
        do {
            arg2->unk0 = (s16)((f32)arg1->unk0 + sp28[0]);
            arg2->unk2 = (s16)((f32)arg1->unk2 + sp28[1]);
            arg2->unk4 = (s16)((f32)arg1->unk4 + sp28[2]);

            arg1 = (unkStruct800ECD60_var1 *)((u8 *)arg1 + 0x10);
            arg2 = (unkStruct800ECD60_var1 *)((u8 *)arg2 + 0x10);
        } while (arg1 < end);
    }
}

void setStruct6DsOpacity_offsetVerticesLinear(s32 arg0, unkStruct800ECD60_var1 *arg1, unkStruct800ECD60_var1 *arg2, s32 arg3, unkStruct800ECD60 *arg4) {
    unkStruct800ECD60_var1 *end;
    f32 sp28[3];
    f32 temp_f0;

    temp_f0 = arg4->unk44 / arg4->unk48;

    ml_vec3f_interpolate(
        sp28,
        &arg4->unk2C,
        &arg4->unk38,
        temp_f0
    );

    end = (unkStruct800ECD60_var1 *)((arg3 * 0x10) + (u8 *)arg1);

    if (arg1 < end) {
        do {
            arg2->unk0 = (s16)((f32)arg1->unk0 + sp28[0]);
            arg2->unk2 = (s16)((f32)arg1->unk2 + sp28[1]);
            arg2->unk4 = (s16)((f32)arg1->unk4 + sp28[2]);

            arg1 = (unkStruct800ECD60_var1 *)((u8 *)arg1 + 0x10);
            arg2 = (unkStruct800ECD60_var1 *)((u8 *)arg2 + 0x10);
        } while (arg1 < end);
    }
}

void setStruct6DsOpacity_offsetVertexY(s32 arg0, Vtx *src, Vtx *dst, s32 count, Subaddie *arg4) {
    s16 offset;
    Vtx *end;

    offset = arg4->unk4 + (arg4->unk44 / arg4->unk48) * (arg4->unk8 - arg4->unk4);
    end = count + src;
    for (; src < end; src++, dst++) {
        dst->v.ob[1] = src->v.ob[1] + offset;
    }
}

void setStruct6DsOpacity_offsetVertexZ(s32 arg0, Vtx *src, Vtx *dst, s32 count, Subaddie *arg4) {
    s16 offset;
    Vtx *end;

    offset = arg4->unk4 + (arg4->unk44 / arg4->unk48) * (arg4->unk8 - arg4->unk4);
    end = count + src;
    for (; src < end; src++, dst++) {
        dst->v.ob[2] = src->v.ob[2] + offset;
    }
}

void setStruct6DsOpacity_setVertexColor(s32 arg0, Vtx *src, Vtx *dst, s32 count, Subaddie *arg4) {
    f32 progress;
    f32 delta[4];
    Vtx *end;

    progress = arg4->unk98 / arg4->unk9C;
    delta[0] = (arg4->unk88[0] - arg4->unk78[0]) * progress;
    delta[1] = (arg4->unk88[1] - arg4->unk78[1]) * progress;
    delta[2] = (arg4->unk88[2] - arg4->unk78[2]) * progress;
    delta[3] = (arg4->unk94 - arg4->unk84) * progress;
    end = count + src;
    for (; src < end; src++, dst++) {
        dst->v.cn[0] = arg4->unk78[0] + delta[0];
        dst->v.cn[1] = arg4->unk78[1] + delta[1];
        dst->v.cn[2] = arg4->unk78[2] + delta[2];
        dst->v.cn[3] = delta[3] + arg4->unk84;
    }
}

void setStruct6DsOpacity_scaleVertexColor(s32 arg0, Vtx *src, Vtx *dst, s32 count, Subaddie *arg4) {
    f32 progress;
    f32 scale[4];
    Vtx *end;

    progress = arg4->unk98 / arg4->unk9C;
    scale[0] = (arg4->unk78[0] + (arg4->unk88[0] - arg4->unk78[0]) * progress) / 255.0f;
    scale[1] = (arg4->unk78[1] + (arg4->unk88[1] - arg4->unk78[1]) * progress) / 255.0f;
    scale[2] = (arg4->unk78[2] + (arg4->unk88[2] - arg4->unk78[2]) * progress) / 255.0f;
    scale[3] = ((arg4->unk94 - arg4->unk84) * progress + arg4->unk84) / 255.0f;
    end = count + src;
    for (; src < end; src++, dst++) {
        dst->v.cn[0] = src->v.cn[0] * scale[0];
        dst->v.cn[1] = src->v.cn[1] * scale[1];
        dst->v.cn[2] = src->v.cn[2] * scale[2];
        dst->v.cn[3] = src->v.cn[3] * scale[3];
    }
}

void setStruct6DsOpacity_setVertexAlpha(s32 arg0, Vtx *src, Vtx *dst, s32 count, Subaddie *arg4) {
    f32 progress;
    s32 alpha;
    Vtx *end;

    progress = arg4->unk98 / arg4->unk9C;
    alpha = (arg4->unk94 - arg4->unk84) * progress + arg4->unk84;
    end = count + src;
    for (; src < end; src++, dst++) {
        dst->v.cn[3] = alpha;
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0xC];
} Struct_800ED7F8_vtx;

typedef struct {
    s32 unk0;
    f32 unk4;
    f32 unk8;
    u8 padC[0x8];
    s16 unk14[3];
    s16 unk1A[3];
    u8 pad20[0x24];
    f32 unk44;
    f32 unk48;
} Struct_800ED7F8;

void ml_vec3f_rotate_roll(f32 *, f32 *, f32);

void setStruct6DsOpacity_rotateVerticesRoll(s32 arg0, Struct_800ED7F8_vtx *arg1, Struct_800ED7F8_vtx *arg2, s32 arg3, Struct_800ED7F8 *arg4) {
    f32 sp54[3];
    f32 sp48[3];
    Struct_800ED7F8_vtx *end;
    f32 angle;

    angle = arg4->unk4 + (arg4->unk44 / arg4->unk48) * (arg4->unk8 - arg4->unk4);
    sp54[0] = (arg4->unk14[0] + arg4->unk1A[0]) * 0.5f;
    sp54[1] = (arg4->unk14[1] + arg4->unk1A[1]) * 0.5f;
    sp54[2] = 0.0f;
    end = arg3 + arg1;
    for (; arg1 < end; arg1++, arg2++) {
        ml_vec3f_assign_value(sp48, arg1->unk0 - sp54[0], arg1->unk2 - sp54[1], 0.0f);
        ml_vec3f_rotate_roll(sp48, sp48, angle);
        arg2->unk0 = sp54[0] + sp48[0];
        arg2->unk2 = sp54[1] + sp48[1];
    }
}

void func_800ED964(Subaddie *arg0) {
    if (arg0->unk48 == 0.0f) {
        arg0->unk48 = 0.00001f;
    }
    if (arg0->unkC != NULL) {
        arg0->unkC(arg0);
    }
}

void func_800ED9B4(Subaddie *arg0, f32 arg1[3], f32 arg2[3], f32 arg3, s32 arg4) {
    arg0->unk2C[0] = arg1[0];
    arg0->unk2C[1] = arg1[1];
    arg0->unk2C[2] = arg1[2];
    arg0->unk38[0] = arg2[0];
    arg0->unk38[1] = arg2[1];
    arg0->unk38[2] = arg2[2];
    arg0->unk29 = 1;
    arg0->unk4C = 0;
    arg0->unk48 = arg3;
    arg0->unk44 = 0.0f;
    arg0->unk4E = (s16) arg4;
    func_800ED964(arg0);
}

s16 func_800EDA24(Struct_800EDA24 *obj) {
    return obj->unk4C;
}

int setStruct6DsOpacity_isWithinBounds(Subaddie *arg0, f32 arg1[3])
{
  return (((arg0->unk14[0] <= arg1[0]) && (arg1[0] < arg0->unk1A[0])) && (arg0->unk14[2] <= arg1[2])) && (arg1[2] < arg0->unk1A[2]);
}

void setStruct6DsOpacity_freeSound(Subaddie *arg0) {
    if (arg0->unk0 != 0) {
        sfxsource_freeSfxsourceByIndex(arg0->unk0);
    }
}

void setStruct6DsOpacity_initMeshState(Subaddie *arg0, s32 arg1, s32 arg2, s32 arg3)
{
  arg0->unk0 = 0;
  arg0->unkC = NULL;
  arg0->unk10 = NULL;
  arg0->unk29 = 0;
  arg0->unk28 = 0;
  arg0->unk4C = 0;
  arg0->unk4E = 0;
  arg0->unk70 = 0.0f;
  arg0->unk74 = 0.0f;
  arg0->unk9C = 0.0f;
  arg0->unk98 = 0.0f;
  arg0->unk48 = (arg0->unk44 = NULL * 0.0f);
  _glidmake_getMeshBounds(arg2, arg3, arg0->unk14, arg0->unk1A);
}

void setStruct6DsOpacity_setLinearOffsetTransition(Subaddie *arg0, f32 arg1[3], f32 arg2[3], f32 arg3, s32 arg4) {
    arg0->unk2C[0] = arg1[0];
    arg0->unk2C[1] = arg1[1];
    arg0->unk2C[2] = arg1[2];
    arg0->unk38[0] = arg2[0];
    arg0->unk38[1] = arg2[1];
    arg0->unk38[2] = arg2[2];
    arg0->unk29 = 2;
    arg0->unk4C = 0;
    arg0->unk48 = arg3;
    arg0->unk44 = 0.0f;
    arg0->unk4E = (s16) arg4;
    func_800ED964(arg0);
}

void setStruct6DsOpacity_setHeightTransition(Subaddie *arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4) {
    arg0->unk29 = 3;
    arg0->unk4 = arg1;
    arg0->unk44 = 0.0f;
    arg0->unk48 = arg3;
    arg0->unk8 = arg2;
    arg0->unk4C = 0;
    arg0->unk4E = arg4;
    func_800ED964(arg0);
}

void setStruct6DsOpacity_setDepthTransition(unkStruct800EDC64* arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4) {
    arg0->unk29 = 7;
    arg0->unk4 = arg1;
    arg0->unk48 = arg3;
    arg0->unk44 = 0.0f;
    arg0->unk8 = arg2;
    arg0->unk4C = 0;
    arg0->unk4E = arg4;
    func_800ED964((Subaddie *)arg0);
}

void func_800EDCB8(Subaddie *arg0, f32 arg1) {
    setStruct6DsOpacity_setHeightTransition(arg0, arg1, arg1, 0.0f, 1);
}

void func_800EDCEC(unkStruct800EDC64 *arg0, f32 arg1) {
    setStruct6DsOpacity_setDepthTransition(arg0, arg1, arg1, 0.0f, 1);
}

void setStruct6DsOpacity_startTransitionSound(unkStruct800EE040 *arg0);
void setStruct6DsOpacity_startSoundedHeightTransition(Subaddie *arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4) {
    setStruct6DsOpacity_startTransitionSound((unkStruct800EE040 *)arg0);
    setStruct6DsOpacity_setHeightTransition(arg0, arg1, arg2, arg3, arg4);
}

void func_800EDD68(u8 *arg0, u8 *arg1, u8 *arg2, f32 arg3)
{
  *((f32 *) (((s8 *) arg0) + 0x50)) = (f32) (*((f32 *) (((s8 *) arg1) + 0)));
  *((f32 *) (((s8 *) arg0) + 0x54)) = (f32) (*((f32 *) (((s8 *) arg1) + 4)));
  *((f32 *) (((s8 *) arg0) + 0x58)) = (f32) (*((f32 *) (((s8 *) arg1) + 8)));
  *((f32 *) (((s8 *) arg0) + 0x5C)) = (f32) (*((f32 *) (((s8 *) arg1) + 0xC)));
  *((f32 *) (((s8 *) arg0) + 0x60)) = (f32) (*((f32 *) (((s8 *) arg2) + 0)));
  *((f32 *) (((s8 *) arg0) + 0x64)) = (f32) (*((f32 *) (((s8 *) arg2) + 4)));
  *((f32 *) (((s8 *) arg0) + 0x68)) = (f32) (*((f32 *) (((s8 *) arg2) + 8)));
  *((f32 *) (((s8 *) arg0) + 0x6C)) = (f32) (*((f32 *) (((s8 *) arg2) + 0xC)));
  *((s8 *) (((s8 *) arg0) + 0x28)) = 0;
  *((f32 *) (((s8 *) arg0) + 0x70)) = 0.0f;
  if (arg3 > 0.0f)
  {
    *((f32 *) (((s8 *) arg0) + 0x74)) = arg3;
    return;
  }
  *((f32 *) (((s8 *) arg0) + 0x74)) = 0.001f;
}

void func_800EDDDC(u8 *arg0, u8 *arg1, u8 *arg2, f32 arg3)
{
  *((f32 *) (((s8 *) arg0) + 0x50)) = (f32) (*((f32 *) (((s8 *) arg1) + 0)));
  *((f32 *) (((s8 *) arg0) + 0x54)) = (f32) (*((f32 *) (((s8 *) arg1) + 4)));
  *((f32 *) (((s8 *) arg0) + 0x58)) = (f32) (*((f32 *) (((s8 *) arg1) + 8)));
  *((f32 *) (((s8 *) arg0) + 0x5C)) = (f32) (*((f32 *) (((s8 *) arg1) + 0xC)));
  *((f32 *) (((s8 *) arg0) + 0x60)) = (f32) (*((f32 *) (((s8 *) arg2) + 0)));
  *((f32 *) (((s8 *) arg0) + 0x64)) = (f32) (*((f32 *) (((s8 *) arg2) + 4)));
  *((f32 *) (((s8 *) arg0) + 0x68)) = (f32) (*((f32 *) (((s8 *) arg2) + 8)));
  *((f32 *) (((s8 *) arg0) + 0x6C)) = (f32) (*((f32 *) (((s8 *) arg2) + 0xC)));
  *((s8 *) (((s8 *) arg0) + 0x28)) = 0;
  *((f32 *) (((s8 *) arg0) + 0x70)) = 0.0f;
  if (arg3 > 0.0f)
  {
    *((f32 *) (((s8 *) arg0) + 0x74)) = arg3;
  }
  else
  {
    *((f32 *) (((s8 *) arg0) + 0x74)) = 0.001f;
  }
  *((s8 *) (((s8 *) arg0) + 0x29)) = 6;
}

void setStruct6DsOpacity_setColorTransition(unkStruct800EDE54_arg0* arg0, unkStruct800EDE54_arg1* arg1, unkStruct800EDE54_arg2* arg2, f32 arg3) {
    arg0->unk78 = arg1->unk0;
    arg0->unk7C = arg1->unk4;
    arg0->unk80 = arg1->unk8;
    arg0->unk84 = arg1->unkC;
    arg0->unk88 = arg2->unk0;
    arg0->unk8C = arg2->unk4;
    arg0->unk90 = arg2->unk8;
    arg0->unk94 = arg2->unkC;
    arg0->unk28 = 0;
    if (arg3 > 0.0f) {
        arg0->unk9C = arg3;
    } else {
        arg0->unk9C = 0.001000000047f;
    }
    arg0->unk98 = 0/*.0f*/;
}

void setStruct6DsOpacity_setOpacityTransition(unkStruct800EDF2C *arg0, s32 arg1, s32 arg2, f32 arg3)
{
    int new_var;
    new_var = 0;
    arg0->unk29 = 5;
    arg0->unk28 = new_var;
    arg0->unk84 = (f32) arg1;
    arg0->unk80 = 0.0f;
    arg0->unk7C = 0.0f;
    arg0->unk78 = 0.0f;
    arg0->unk94 = (f32) arg2;
    arg0->unk90 = 0.0f;
    arg0->unk8C = 0.0f;
    arg0->unk88 = 0.0f;
    if (arg3 > (0.0f * 0.0f))
    {
        arg0->unk9C = arg3;
    }
    else
    {
        arg0->unk9C = 0.001000000047f;
    }
    arg0->unk98 = 0.0f;
}


void setStruct6DsOpacity(unkStruct800EDF2C *arg0, s32 arg1) {
    setStruct6DsOpacity_setOpacityTransition(arg0, arg1, arg1, 0.0f);
}

void setStruct6DsOpacity_setRollTransition(unkStruct800EDFBC* arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4) {
    arg0->unk29 = 4;
    arg0->unk4 = arg1;
    arg0->unk48 = arg3;
    arg0->unk44 = 0.0f;
    arg0->unk8 = arg2;
    arg0->unk4C = 0;
    arg0->unk4E = arg4;
    func_800ED964((Subaddie *)arg0);
}

void setStruct6DsOpacity_startTransitionSound(unkStruct800EE040 *arg0) {
    setStruct6DsOpacity_playTransitionSound(arg0, 0x3EC, 0.7f, 0.9f);
}

void setStruct6DsOpacity_playTransitionSound(unkStruct800EE040* arg0, s32 arg1, f32 arg2, f32 arg3) {
    u8 var_a2;
    var_a2 = arg0->unk0;
    if (var_a2 == 0) {
        var_a2 = (arg0->unk0 = sfxsource_new());
        if (!arg0) {
        }
    }
    arg0->unk20 = arg2;
    arg0->unk24 = arg3;
    sfxsource_setSfxId(var_a2, arg1);
    sfxSource_setunk43_7ByIndex(arg0->unk0, 3);
    sfxsource_setPitch(arg0->unk0, (arg2 + arg3) * 0.5f);
    sfxsource_setVolume(arg0->unk0, 0x7D00);
    sfxsource_play(arg0->unk0);
}


void func_800EE0F0(unkStruct800EE0F0* arg0, s32 arg1) {
    arg0->unkC = arg1;
}

void func_800EE0F8(unkStruct800EE0F8* arg0, s32 arg1) {
    arg0->unk10 = arg1;
}

void func_800EE100(unkStruct800EE100 *arg0, s32 arg1) {
    arg0->unk4C = arg1;
}

void _glid_applyRangeCallbacks(s32, s32, void* , ActorMarker*);

void setStruct6DsOpacity_update(Subaddie *arg0, s32 arg1, s32 arg2) {
    f32 dt;
    f32 progress;
    f32 volume;
    s32 sampleRate;

    dt = time_getDelta();
    if (arg0->unk74 > 0.0f) {
        arg0->unk70 += dt;
        if (arg0->unk70 >= arg0->unk74) {
            arg0->unk70 = arg0->unk74;
            if (volume) {}
            if (arg0->unk28 == 0) {
                arg0->unk28 = 2;
            }
        }
        _glid_applyRangeCallbacks(arg1, arg2, setStruct6DsOpacity_updateVertexColor, arg0);
        if (arg0->unk28 && --arg0->unk28 == 0) {
            arg0->unk74 = 0.0f;
        }
    }
    if (arg0->unk9C > 0.0f) {
        arg0->unk98 += dt;
        if (arg0->unk98 >= arg0->unk9C) {
            arg0->unk98 = arg0->unk9C;
            if (arg0->unk28 == 0) {
                arg0->unk28 = 2;
            }
        }
        switch (arg0->unk29) {
            case 5:
                _glid_applyRangeCallbacks(arg1, arg2, setStruct6DsOpacity_setVertexAlpha, arg0);
                break;
            case 6:
                _glid_applyRangeCallbacks(arg1, arg2, setStruct6DsOpacity_scaleVertexColor, arg0);
                break;
            default:
                _glid_applyRangeCallbacks(arg1, arg2, setStruct6DsOpacity_setVertexColor, arg0);
                break;
        }
        if (arg0->unk28 && --arg0->unk28 == 0) {
            arg0->unk9C = 0.0f;
        }
    }
    if (arg0->unk29 != 0 && arg0->unk29 != 5) {
        arg0->unk44 += dt;
        if (arg0->unk44 > arg0->unk48) {
            arg0->unk44 = arg0->unk48;
        }
        if (arg0->unk0 != 0) {
            progress = arg0->unk44 / arg0->unk48;
            volume = sfxsource_getPitch(arg0->unk0);
            sampleRate = sfxsource_getVolume(arg0->unk0);
            volume += rand2_fBounded(-1.0f, 1.0f) * dt;
            if (volume < arg0->unk20) {
                volume = arg0->unk20;
            }
            if (volume > arg0->unk24) {
                volume = arg0->unk24;
            }
            sampleRate += rand2_iBounded(-0xF, 0xF);
            if (sampleRate >= 0x8000) {
                sampleRate = 0x7FFF;
            }
            if (sampleRate < 0x7918) {
                sampleRate = 0x7918;
            }
            if (progress >= 0.85f) {
                sampleRate = (1.0f - (progress - 0.85f) / (1.0f - 0.85f)) * sampleRate;
            }
            sfxsource_setPitch(arg0->unk0, volume);
            sfxsource_setVolume(arg0->unk0, sampleRate);
        }
        switch (arg0->unk29) {
            case 1:
                _glid_applyRangeCallbacks(arg1, arg2, setStruct6DsOpacity_offsetVertices, arg0);
                break;
            case 2:
                _glid_applyRangeCallbacks(arg1, arg2, setStruct6DsOpacity_offsetVerticesLinear, arg0);
                break;
            case 3:
                _glid_applyRangeCallbacks(arg1, arg2, setStruct6DsOpacity_offsetVertexY, arg0);
                break;
            case 4:
                _glid_applyRangeCallbacks(arg1, arg2, setStruct6DsOpacity_rotateVerticesRoll, arg0);
                break;
            case 7:
                _glid_applyRangeCallbacks(arg1, arg2, setStruct6DsOpacity_offsetVertexZ, arg0);
                break;
            case 5:
            case 6:
                break;
        }
        if (arg0->unk44 >= arg0->unk48) {
            arg0->unk29 = 0;
            arg0->unk4C = arg0->unk4E;
            if (arg0->unk10 != NULL) {
                arg0->unk10(arg0);
            }
            if (arg0->unk0 != 0) {
                sfxsource_freeSfxsourceByIndex(arg0->unk0);
                arg0->unk0 = 0;
            }
        }
    }
}
