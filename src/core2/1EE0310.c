#include "core2/1EE0310.h"

extern s32 D_80136EF0;

void func_80106A20(void) {
}


void actor_freeLighting(void) {
    if (D_80136EF0 != 0) {
        ml_freeLightList(D_80136EF0);
        D_80136EF0 = 0;
    }
}

void actor_defragLighting()
{
    if(D_80136EF0)
    {
       D_80136EF0 = ml_defragLightList(D_80136EF0);
    }
}

typedef struct 
{
  u8 pad0[0x60];
  s16 unk60;
  u8 pad62[0x12];
  u32 pad74_26 : 6;
  u32 unk74_25 : 1;
  u32 pad74_7 : 18;
  u32 unk74_6 : 1;
  u32 pad74_0 : 6;
  u32 pad78_8 : 24;
  u32 unk78_6 : 2;
  u32 pad78_2 : 4;
  u32 unk78_1 : 1;
  u32 pad78_0 : 1;
  u8 pad7C[0x18];
  u32 pad94_16 : 16;
  u32 unk94_15 : 1;
  u32 pad94_0 : 15;
  u8 unk98;
  u8 unk99;
  u8 unk9A;
  u8 alpha;
} Struct_1EE0310_Actor;
void modelRender_setLighting(s32, s32, s32, s32);
void modelRender_setVertexColors(s32);
s32 vtxList_getColorList(s32);
void *actor_collectLighting(Actor *);
void actor_setAmbientLighting(Actor *, s32, s32 *);
f32 actor_getBoundingSphere(Actor *, f32 *);
s32 ml_collectLights(s32, f32 *, f32);
void ml_addLightEntry(s32, s32 *, s32 *, f32);
void actor_scaleColor(s32 *, s32 *);
void *modelbin_getVtxNormalList(void *);

void actor_drawLighting(Actor *actor, void *arg1)
{
  void *sp24;
  s32 mode;
  s32 new_var;
  s32 new_var2;
  if ((mode = ((Struct_1EE0310_Actor *) actor)->unk78_6) != 0)
  {
    new_var = mode;
    if (((Struct_1EE0310_Actor *) actor)->unk94_15)
    {
      modelRender_setLighting(3, new_var ^ 0, 0, actor->alpha);
      if (&arg1)
      {
      }
      modelRender_setVertexColors(vtxList_getColorList(actor->unk60));
    }
    else
      if (((Struct_1EE0310_Actor *) actor)->unk74_25)
    {
      new_var2 = new_var;
      modelRender_setLighting(2, new_var2 & 0xFFFFFFFFu, 0 & 0xFFFFFFFFu, actor->alpha);
      modelRender_setVertexColors(vtxList_getColorList(actor->unk60));
    }
    else
    {
      sp24 = actor_collectLighting(actor);
      if (modelbin_getVtxNormalList(arg1) == 0)
      {
        ((Struct_1EE0310_Actor *) actor)->unk78_6 = 0;
        ((Struct_1EE0310_Actor *) actor)->unk74_6 = 0;
      }
      else
      {
        if (sp24 != 0)
        {
          modelRender_setLighting(1, 0, (s32) sp24, actor->alpha);
        }
        else
        {
          modelRender_setLighting(1, (((Struct_1EE0310_Actor *) actor)->unk74_6) ? (-((Struct_1EE0310_Actor *) actor)->unk78_6) : (((Struct_1EE0310_Actor *) actor)->unk78_6), 0, actor->alpha);
        }
        modelRender_setVertexColors(vtxList_getColorList(actor->unk60));
      }
    }
  }
  else
    if (((Struct_1EE0310_Actor *) actor)->unk78_1)
  {
    modelRender_setEnvColorAndAlpha(actor->unk98, actor->unk99, actor->unk9A, actor->alpha);
  }
}

s32 actor_getLightingBuffer(void) {
    if (D_80136EF0 == 0) {
        D_80136EF0 = ml_newLightList(6);
    }
    return D_80136EF0;
}

void *actor_collectLighting(Actor *actor) {
    f32 position[3];
    f32 radius;
    s32 count;
    s32 color[3];
    f32 *light;
    s32 sp48;
    s32 lights;
    s32 sp38[3];
    s32 sp2C[3];
    s32 pad[2];

    if (!((Struct_1EE0310_Actor *) actor)->unk78_1) {
        return NULL;
    }
    _subaddiefade_getColor(actor, color);
    lights = actor_getLightingBuffer();
    actor_setAmbientLighting(actor, lights, color);
    radius = actor_getBoundingSphere(actor, position);
    count = ml_collectLights(lights, position, radius);
    ml_getLightEntries(lights, &light, &sp48);
    if (count < (s32) ((Struct_1EE0310_Actor *) actor)->unk78_6 && ((Struct_1EE0310_Actor *) actor)->unk74_6) {
        light_getDirectionalLight(sp2C, sp38);
        actor_scaleColor(sp2C, color);
        ml_addLightEntry(lights, sp38, sp2C, count ? light[6] : 500.0f);
    }
    return (void *) lights;
}


void actor_setAmbientLighting(Actor *arg0, s32 arg1, s32 *arg2) {
    u8 pad_stack[8];
    s32 sp1C;

    light_getAmbientColor(&sp1C);
    actor_scaleColor(&sp1C, arg2);
    ml_vec3i_copy_dupe_2(arg1, &sp1C);
}

void actor_scaleColor(s32 *arg0, s32 *arg1) {
    s32 i;
    for (i = 0; i < 3; i++) {
        arg0[i] = (arg0[i] * arg1[i]) >> 8;
    }
}
