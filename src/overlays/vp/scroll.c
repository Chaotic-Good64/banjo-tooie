#include "common.h"

typedef struct {
    u8 pad0[0x14];
    s32 count;
} Struct_vpscroll_init;

typedef struct {
    u16 pad0;
    u16 active;
} Struct_vpscroll_record;

typedef struct {
    f32 unk0;
    s16 unk4;
    f32 unk8;
    s32 unkC;
    s16 unk10[1];
} Struct_vpscroll_result;

void *heap_alloc(s32);

Struct_vpscroll_result *vpscroll_create(Struct_vpscroll_init *arg0, s32 *arg1)
{
    Struct_vpscroll_result *result;
    Struct_vpscroll_record *record;
    Struct_vpscroll_record *end;
    Struct_vpscroll_record *start;

    result = heap_alloc((arg0->count << 1) + 0x10);
    start = (Struct_vpscroll_record *)((u8 *)arg1 + 0x14);
    end = start + arg0->count;
    result->unkC = 0;
    result->unk4 = 0;
    result->unk0 = 0.0f;
    result->unk8 = (f32)(arg1[0] % 100);
    record = start;
    while (record < end) {
        if (record->active != 0) {
            result->unk10[result->unkC] = record - start;
            result->unkC++;
        }
        record++;
    }
    return result;
}

void vpscroll_free(void* arg0) 
{
    heap_free(arg0);
}
typedef struct { u8 pad0[0x1C]; s32 unk1C; } Struct_vpscroll_base;
typedef struct {
    f32 unk0;
    s16 unk4;
    f32 unk8;
    s32 unkC;
    s16 unk10[1];
} Struct_vpscroll_2;
f32 time_getDelta(void);

void vpscroll_update(Struct_vpscroll_2 *arg0, u8 *arg1) {
    s32 limit;
    f32 dt = time_getDelta();
    s16 *indices;
    s32 v;
    u8 *base;
    s32 i;
    limit = 0x2000;
    arg0->unk0 += (arg0->unk8 * 64.0f) * dt;
    v = arg0->unk0;
    if (v > limit) {
        arg0->unk0 -= 8192.0f;
        v = arg0->unk0;
    }
    arg0->unk4 = v;
    base = arg1;
    base += ((Struct_vpscroll_base *)arg1)->unk1C;
    indices = arg0->unk10;
    for (i = 0; i < arg0->unkC; i++) {
        base[(indices[i] * 20) + 3] = 1;
    }
}

void vpscroll_applyOffset(u8 *arg0, s32 arg1, u8 *arg2, s32 arg3)
{
  u8 *end;
  s16 off = *((s16 *) (arg0 + 4));
  end = arg2 + (arg3 * 0x10);
  for (; arg2 < end; arg2 += 0x10)
  {
    *((s16 *) (arg2 + 0xA)) = (*((s16 *) (arg2 + 0xA))) + off;
  }

}
