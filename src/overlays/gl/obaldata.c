#include "common.h"

typedef struct {
    void (*getData)(s32 *, void **);
} Struct_glglobaldata_source;

void rare_memcpy(void* dst, void* src, int length);
void _glcrc_getChecksum(u8 *, s32);

void glglobaldata_writeVersion(u8 *arg0, s32 *arg1);
void glglobaldata_clearBuffer(u8 *arg0);

void func_800DABF0(s32 *, void **);
void multiChar_getSaveData(s32 *, void **);

Struct_glglobaldata_source D_80800230_glglobaldata[2] = {
    { func_800DABF0 },
    { multiChar_getSaveData },
};

s32 D_80800238_glglobaldata[1] = { 0 };

void glglobaldata_entrypoint_0(void) {
    s32 i;
    s32 offset;
    s32 size;
    void *data;

    offset = 1;
    for (i = 0; i < 2; i++) {
        D_80800230_glglobaldata[i].getData(&size, &data);
        offset += size;
    }
}

s32 glglobaldata_isValidVersion(u8 *arg0) {
    return *arg0 == 8;
}

void glglobaldata_loadSettings(u8 *src) {
    s32 i;
    s32 offset;
    s32 size;
    void *data;

    offset = 1;
    for (i = 0; i < 2; i++) {
        D_80800230_glglobaldata[i].getData(&size, &data);
        rare_memcpy(data, src + offset, size);
        offset += size;
    }
}

void glglobaldata_writeVersion(u8 *arg0, s32 *arg1) {
    arg0[*arg1] = 8;
    (*arg1)++;
}

void glglobaldata_saveSettings(u8 *dst) {
    s32 i;
    s32 offset;
    s32 size;
    void *data;

    glglobaldata_clearBuffer(dst);
    offset = 0;
    glglobaldata_writeVersion(dst, &offset);
    for (i = 0; i < 2; i++) {
        D_80800230_glglobaldata[i].getData(&size, &data);
        rare_memcpy(dst + offset, data, size);
        offset += size;
    }
    _glcrc_getChecksum(dst, 0x80);
}

void glglobaldata_clearBuffer(u8 *arg0) {
    s32 i;

    for (i = 0; i < 0x80; i++) {
        arg0[i] = 0;
    }
}
