#include "common.h"

extern u8 D_80127115[];

void fxspgold_freeEmitter(void) {
    pem_free(D_80127115[0xB]);
}

void fxspgold_createEmitter(void) {
    D_80127115[0xB] = pem_allocEmitterSlot(0x14);
}

extern s32 D_80800090_fxspgold;

void fxspgold_emitAtPosition(s32 arg0) {
    func_800BABB8(pem_getEmitterByIndex((*(u8 *)((s8 *)(D_80127115) + 0xB))), arg0, 0, 0x3F800000, &D_80800090_fxspgold);
}
