#include "core2/1EDD9C0.h"

extern unkStruct800DFAD0 D_80135AB0;
extern u8 D_80135AB8[];
extern u8 D_80136BC0[];
extern u8 D_80136D10[];
extern u8 D_80136BE8;
extern u8 D_80124400;
extern u8 D_80136BF8;
extern unkStructD_80136D88 D_80136D88[];

typedef struct { u8 pad0[0x14]; } Struct_80136D88;


unkStruct800DFAD0* subaddietaxi_newBoneTransform(void) {
    D_80135AB0.unk0 = &D_80135AB8;
    D_80135AB0.unk4 = 0x6D;
    boneTransformList_reset(&D_80135AB0);
    return &D_80135AB0;
}

void* subaddietaxi_getData(void) {
    return D_80136BC0;
}

void* subaddiefx_getData(void) {
    return &D_80136BE8;
}

void* subaddiecustomhits_getData(void) {
    return &D_80124400;
}


void* refPoints_getBuffer(void) {
    return &D_80136BF8;
}

void* subaddietaxi_getActorList(void) {
    return D_80136D10;
}

unkStructD_80136D88* func_80104148(s32 arg0) {
    return &D_80136D88[arg0];
}
