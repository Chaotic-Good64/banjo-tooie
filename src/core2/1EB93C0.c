#include "core2/1EB93C0.h"

// 0x28-byte entry: a rotation (4 floats) then two vectors.
typedef struct { f32 unk0[4]; f32 unk10[3]; f32 unk1C[3]; } Struct_1EB93C0_Entry;
typedef struct { Struct_1EB93C0_Entry *entries; s32 count; Struct_1EB93C0_Entry data[0x6D]; } Struct_1EB93C0;
void vec4f_copyComponents(f32 *, f32 *);

void boneTransformList_reset(unkStruct800DFAD0 *arg0) {
    Struct_1EB93C0 *data = (Struct_1EB93C0 *)arg0;
    Struct_1EB93C0_Entry *entry = data->entries;
    Struct_1EB93C0_Entry *end = entry + data->count;

    for (; entry < end; entry++) {
        entry->unk0[0] = entry->unk0[1] = entry->unk0[2] = 0.0f;
        entry->unk0[3] = 1.0;
        entry->unk10[0] = entry->unk10[1] = entry->unk10[2] = 1.0f;
        entry->unk1C[0] = entry->unk1C[1] = entry->unk1C[2] = 0.0f;
    }
}

void boneTransformList_getRotation(s32 arg0, s32 i, f32 *dst) {
    vec4f_copyComponents(dst, ((Struct_1EB93C0 *)arg0)->entries[i].unk0);
}

void boneTransformList_getTransform(void *arg0, s32 index, f32 *rotation, f32 *translation, f32 *scale)
{
  void **argumentHome = &arg0;
  Struct_1EB93C0_Entry *entry;
  Struct_1EB93C0_Entry *base;
  base = ((Struct_1EB93C0 *) arg0)->entries;
  entry = ((0, base)) + index;
  vec4f_copyComponents(rotation, entry->unk0);
 do { base = entry; if (1) { ml_vec3f_copy(translation, entry->unk10); ml_vec3f_copy(scale, base->unk1C); } } while (0);
}

void boneTransformList_getTranslation(s32 arg0, s32 i, f32 *dst) {
    ml_vec3f_copy(dst, ((Struct_1EB93C0 *)arg0)->entries[i].unk10);
}

void boneTransformList_getScale(s32 arg0, s32 i, f32 *dst) {
    ml_vec3f_copy(dst, ((Struct_1EB93C0 *)arg0)->entries[i].unk1C);
}

void boneTransformList_free(void* arg0) 
{
    heap_free(arg0);
}
Struct_1EB93C0 *boneTransformList_new(void) {
    Struct_1EB93C0 *this = heap_alloc(sizeof(Struct_1EB93C0));

    this->entries = this->data;
    this->count = 0x6D;
    boneTransformList_reset((s32)this);
    return this;
}


void boneTransformList_freeHandle(s16 arg0) {
    heap_freeHandle(arg0);
}


void boneTransformList_getFromHandle(s16 arg0) {
    heap_getHandlePointer(arg0);
}

s16 boneTransformList_newHandle(void) {
    s16 id = heap_allocHandle(1, sizeof(Struct_1EB93C0));
    Struct_1EB93C0 *data = (Struct_1EB93C0 *)heap_getHandlePointer(id);

    data->entries = data->data;
    data->count = 0x6D;
    boneTransformList_reset((unkStruct800DFAD0 *)data);
    return id;
}

s32 vec4f_isEqual(f32 *, f32 *);
void vec4f_slerpShortest(f32 *, f32 *, f32 *, f32);

void boneTransformList_blend(s32 arg0, s32 arg1, s32 arg2, f32 t) {
    Struct_1EB93C0_Entry *dst = ((Struct_1EB93C0 *)arg0)->entries;
    Struct_1EB93C0_Entry *end = dst + ((Struct_1EB93C0 *)arg0)->count;
    Struct_1EB93C0_Entry *a = ((Struct_1EB93C0 *)arg1)->entries;
    Struct_1EB93C0_Entry *b = ((Struct_1EB93C0 *)arg2)->entries;

    for (; dst < end; dst++, a++, b++) {
        if (vec4f_isEqual(a->unk0, b->unk0)) {
            vec4f_copyComponents(dst->unk0, a->unk0);
        } else {
            vec4f_slerpShortest(dst->unk0, a->unk0, b->unk0, t);
        }
        dst->unk10[0] = a->unk10[0] + (b->unk10[0] - a->unk10[0]) * t;
        dst->unk10[1] = a->unk10[1] + (b->unk10[1] - a->unk10[1]) * t;
        dst->unk10[2] = a->unk10[2] + (b->unk10[2] - a->unk10[2]) * t;
        dst->unk1C[0] = a->unk1C[0] + (b->unk1C[0] - a->unk1C[0]) * t;
        dst->unk1C[1] = a->unk1C[1] + (b->unk1C[1] - a->unk1C[1]) * t;
        dst->unk1C[2] = a->unk1C[2] + (b->unk1C[2] - a->unk1C[2]) * t;
    }
}

void boneTransformList_copy(u8 *arg0, f32 **arg1)
{
  u32 temp_s2;
  u32 var_s0;
  var_s0 = *((u32 *) (((s8 *) arg0) + 0));
  temp_s2 = ((10 * (*((s32 *) (((s8 *) arg0) + 4)))) * 4) + var_s0;
  arg0 = *arg1;
  if (var_s0 < temp_s2)
  {
    do
    {
      vec4f_copyComponents(arg0, (f32 *) var_s0);
      ml_vec3f_copy(arg0 + 0x10, var_s0 + 0x10);
      ml_vec3f_copy(arg0 + 0x1C, var_s0 + 0x1C);
      var_s0 += 0x28;
      arg0 += 0x28;
    }
    while (var_s0 < temp_s2);
  }
}

void boneTransformList_setRotation(s32 arg0, s32 i, f32 *src) {
    vec4f_copyComponents(((Struct_1EB93C0 *)arg0)->entries[i].unk0, src);
}

void boneTransformList_setTranslation(s32 arg0, s32 i, f32 *src) {
    ml_vec3f_copy(((Struct_1EB93C0 *)arg0)->entries[i].unk10, src);
}

void boneTransformList_setScale(void *arg0, s32 i, f32 *src) {
    void **arg0p = &arg0;
    Struct_1EB93C0 *data;
    ml_vec3f_copy(((Struct_1EB93C0 *)*arg0p)->entries[i].unk1C, src);
}

void boneTransformList_setRotationEuler(s32 arg0, s32 i, f32 *angles) {
    f32 rot[4];

    ml_quat_fromEulerYXZ(rot, angles);
    boneTransformList_setRotation(arg0, i, rot);
}

void boneTransformList_defrag(void *mem) {
    s32 *p = defrag(mem);

    *p = (s32)(p + 2);
}

void boneTransformList_updatePointer(s32 *arg0) {
    *arg0 = (s32)(arg0 + 2);
}
