#include "types.h"
#include "buffers.h"

void rarezip_buildFixedTables(void);
u32 func_8001D31C(void);
u32 func_8001D32C(void);
s32 rarezip_inflate(u8*, u8*, void*);
u8* func_8001D30C();

extern s32 D_8007C700;

void overlay_initTables() {
    rarezip_buildFixedTables();
}

s32 overlay_inflate(u8** arg0, u8** arg1) {
    s32 temp_v0;
    u8* temp_t9;
    u8* v1;

    D_8007C700 = rarezip_inflate(*arg0, *arg1, &D_8000E800);
    *arg1 += D_8007C700;
    *arg1 = ((uintptr_t)*arg1 & 0xF) ? (u8*)(((uintptr_t)*arg1 & ~0xF) + 0x10) : *arg1;
    *arg0 = func_8001D30C();
    return 1;
}

u32 overlay_updateCrc1() {
    func_8001D31C();
}

u32 overlay_updateCrc2() {
    return func_8001D32C();
}

s32 overlay_inflateData(u8* arg0, u8* arg1) {
    D_8007C700 = rarezip_inflate(arg0, arg1, D_8000E800);
    return 0;
}

s32 overlay_getInflatedSize() {
    return D_8007C700;
}
