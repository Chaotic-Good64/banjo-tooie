#include "common.h"

void idtwinklea_reset(s32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    arg0[0] = 0;
    arg0[1] = 0;
}

void idtwinklea_entrypoint_1(s32 arg0) 
{
}
extern s32 _idtwinklea_setVertexAlpha;

void idtwinklea_draw(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;

    temp_v0 = _idworld_getTwinkleData(arg2 - 0xC8);
    if (temp_v0 != 0) {
        _idtwinkle_getEntries(temp_v0, arg0, arg0 + 4);
        _glid_applyRangeCallbacks(arg1, arg2, &_idtwinklea_setVertexAlpha, arg0);
    }
}

typedef struct {
    u8 pad0[8];
    s16 unk8[3];
    u8 padE[2];
} Struct_idtwinklea_3_entry;

typedef struct {
    Struct_idtwinklea_3_entry *unk0;
    Struct_idtwinklea_3_entry *unk4;
} Struct_idtwinklea_3;

void idtwinklea_setVertexAlpha(s32 arg0, Vtx *arg1, Vtx *arg2, s32 arg3, Struct_idtwinklea_3 *arg4) {
    Struct_idtwinklea_3_entry *entry;
    Vtx *end;
    f32 alpha;

    for (end = arg1 + arg3; arg1 < end; arg1++, arg2++) {
        for (entry = arg4->unk0; entry < arg4->unk4; entry++) {
            if (arg1->v.ob[0] == entry->unk8[0] && arg1->v.ob[1] == entry->unk8[1] && arg1->v.ob[2] == entry->unk8[2]) {
                break;
            }
        }
        alpha = (entry == arg4->unk4) ? 0.0f : 1.0f;
        if (alpha > 1.0f) {
            alpha = 1.0f;
        }
        arg2->v.cn[3] = alpha * 255.0f;
    }
}
