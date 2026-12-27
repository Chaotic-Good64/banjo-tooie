#include "common.h"

void idscroll_applyOffset(s32 arg0, Vtx *src, Vtx *dst, s32 count, s16 *data) {
    s32 offset = data[2];
    Vtx *end = src + count;

    for (; src < end; src++, dst++) {
        s32 value = src->v.tc[1] + offset - 0x2000;
        dst->v.tc[1] = value;
    }
}

void idscroll_entrypoint_1(s32 arg0) 
{
}
typedef struct {
    f32 unk0;
    u8 pad4[0x4];
    f32 unk8;
} Struct_id_scroll_arg0;

void idscroll_init(Struct_id_scroll_arg0 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    arg0->unk0 = 0.0f;
    arg0->unk8 = (f32) arg1;
}

typedef struct {
    f32 unk0;
    s16 unk4;
    f32 unk8;
} Struct_idscroll;
extern s32 _idscroll_applyOffset;
f32 time_getDelta(void);
void _glid_applyRangeCallbacks(s32, s32, s32 *, Struct_idscroll *);

void idscroll_update(Struct_idscroll *arg0, s32 arg1, s32 arg2) {
    arg0->unk0 += arg0->unk8 * 64.0f * time_getDelta();
    if ((s32) arg0->unk0 >= 0x2001) {
        arg0->unk0 -= 8192.0f;
    }
    arg0->unk4 = (s16) arg0->unk0;
    _glid_applyRangeCallbacks(arg1, arg2, &_idscroll_applyOffset, arg0);
}
