#include "common.h"

typedef struct {
    u8 pad0[0x24];
    f32 unk24;
} Struct_trangler_part;

typedef struct {
    u8 pad0[0x28];
} Struct_trangler_entry;

typedef struct {
    u8 pad0[0x11];
    s8 unk11;
    u8 pad12[2];
    Struct_trangler_entry *unk14;
    Struct_trangler_entry *unk18;
    Struct_trangler_entry unk1C[1];
} Struct_trangler;

s32 modelRender_state_getVertexList(s32);
f32 modelRender_state_getScale(s32);
void modelRender_state_applyInverseTransform(s32);
void vtxList_getBounds(s32, f32 *, f32 *);
void mlMtx_apply_vec3f(f32 *, f32 *);
void mlMtxPop(void);
s32 light_findFirstByFilter(s32, s32);
s32 light_findNextByFilter(s32, s32, s32);
void *modelLight_getState(void);
Struct_trangler_part *modelLight_add(s32, f32 *, f32, f32);

void trangler_addModelLights(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 var_s0;
    f32 sp48[3];
    f32 sp44;
    f32 scale;
    s32 count;
    s32 pad;
    Struct_trangler *temp_s2;

    temp_s2 = modelLight_getState();
    count = (arg1 < 0) ? -arg1 : arg1;
    temp_s2->unk18 = &temp_s2->unk14[count];
    vtxList_getBounds(modelRender_state_getVertexList(arg0), sp48, &sp44);
    scale = modelRender_state_getScale(arg0);
    mlMtx_apply_vec3f(sp48, sp48);
    sp44 *= scale;
    modelRender_state_applyInverseTransform(arg0);
    if (arg2 != 0) {
        modelLight_add(arg2, sp48, sp44, scale)->unk24 = -1.0f;
    }
    for (var_s0 = light_findFirstByFilter(0, 1); var_s0 != 0; var_s0 = light_findNextByFilter(var_s0, 0, 1)) {
        modelLight_add(var_s0, sp48, sp44, scale);
    }
    temp_s2->unk11 = temp_s2->unk14 - temp_s2->unk1C;
    mlMtxPop();
}

s32 light_getAmbientColor(s32 *);
s32 modelRender_state_getColorList(s32);
s32 modelRender_state_getNormalList(s32);
s8 func_800DF8D4(s32);
s32 modelLight_applyVertexColors(s32, s32, s32);

void trangler_initModelLighting(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
  s8 *new_var;
  int new_var2;
  s32 sp24;
  s32 sp20;
  s32 *temp_v0;
  temp_v0 = modelLight_getState();
  *temp_v0 = arg0;
  new_var = temp_v0;
  *((s8 *) (((s8 *) new_var) + 0x10)) = func_800DF8D4(arg0);
  new_var = (s8 *) new_var;
  new_var2 = 0x14;
  *((s32 **) (new_var + new_var2)) = (s32 *) (new_var + 0x1C);
  trangler_addModelLights(arg0, (arg1 >> 0x10) & 0xFFFF, arg1 & 0xFFFF, arg3);
  light_getAmbientColor(new_var + 4);
  sp20 = modelRender_state_getVertexList(arg0);
  sp24 = modelRender_state_getNormalList(arg0);
  modelLight_applyVertexColors(sp20, sp24, modelRender_state_getColorList(arg0));
}
