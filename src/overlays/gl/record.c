#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    u8 unk10[6];
} Struct_8012D5B0;
extern Struct_8012D5B0 D_8012D5B0;

s32 glrecord_readController(u8 *out, s32 *value) {
    u8 *record = (u8 *)D_8012D5B0.unk0 + D_8012D5B0.unk8++ * 6;
    s32 valid = D_8012D5B0.unk8 < D_8012D5B0.unkC;

    if (!valid) {
        record = D_8012D5B0.unk10;
    }
    out[2] = record[0];
    out[3] = record[1];
    *(u16 *)out = *(u16 *)(record + 2);
    *value = record[4];
    return valid;
}

void glrecord_setSource(s32 data, u32 size, s32 arg2) {
    D_8012D5B0.unk0 = data;
    D_8012D5B0.unkC = size / 6;
    D_8012D5B0.unk8 = 0;
}

void glrecord_freeSection(void);
s32 asset_forceLoad(void);
s32 _gcsectionDll_getMapLevel(s32);
s32 asset_loadById(s32);

s32 glrecord_getOffset(void) {
    return D_8012D5B0.unk8 * 6;
}

void glrecord_loadSection(s32 arg0, s32 index) {
    s32 section;
    s32 address;
    s32 data;
    s32 out;

    if (D_8012D5B0.unk4 != 0) {
        glrecord_freeSection();
    }
    D_8012D5B0.unk10[4] = 2;
    asset_forceLoad();
    section = _gcsectionDll_getMapLevel(arg0);
    address = section;
    address += index * 13;
    D_8012D5B0.unk4 = asset_loadById(address + 0xC57);
    data = *(s32 *)D_8012D5B0.unk4;
    out = D_8012D5B0.unk4 + 4;
    glrecord_setSource(out, data, 0);
}

void asset_release(s32);

void glrecord_freeSection(void) {
    if (D_8012D5B0.unk4 != 0) {
        asset_release(D_8012D5B0.unk4);
        D_8012D5B0.unk4 = 0;
    }
}
