#include "common.h"

u8 gspropctrl_getActorId(u8 *arg0) {
    return *(u8 *)(arg0 + 0xA);
}

typedef struct {
    s16 unk0[3];
    u16 unk6_15 : 9;
    u16 unk6_6 : 7;
} Struct_gspropctrl_1;

u32 gspropctrl_getPositionAndRadius(Struct_gspropctrl_1 *arg0, s32 *arg1) {
    arg1[0] = arg0->unk0[0];
    arg1[1] = arg0->unk0[1];
    arg1[2] = arg0->unk0[2];
    return arg0->unk6_15;
}

typedef struct {
    u8 pad0[0x4];
    u32 pad4_31 : 25;
    u32 unk4_6 : 6;
    u32 unk4_0 : 1;
} Struct_gspropctrl_2;

u32 gspropctrl_getPropFrame(Struct_gspropctrl_2 *arg0) {
    return arg0->unk4_6;
}

s32 gspropctrl_getCallbackIndex(u8 *arg0) {
    return *(s32 *)(arg0 + 0xC);
}

u16 gspropctrl_getDispatchIndex(u8 *arg0) {
    return *(u16 *)(arg0 + 0x8);
}

void gspropctrl_setLastCallbackFrame(u8 *arg0, s32 arg1) {
    *(s32 *)(arg0 + 0xC) = arg1;
}

typedef struct {
    u8 pad0[8];
    u32 pad8 : 19;
    u32 unk8_11 : 2;
    u32 pad8_0 : 11;
    u32 padC;
    u32 pad10 : 29;
    u32 unk10_0 : 3;
} Struct_gspropctrl_6;

u32 gspropctrl_entrypoint_6(Struct_gspropctrl_6 *arg0) {
    return arg0->unk8_11 + (arg0->unk10_0 << 2);
}

extern s16 D_80800140_gspropctrl[];

s16 gspropctrl_entrypoint_7(s32 i) {
    return D_80800140_gspropctrl[i];
}

typedef struct {
    u8 pad0[0x6];
    u16 unk6_15 : 9;
    u16 unk6_6 : 7;
} Struct_gspropctrl_8;

u32 gspropctrl_getPosition(Struct_gspropctrl_8 *arg0) {
    return arg0->unk6_15;
}

void gspropctrl_getIntegerPosition(s16 *arg0, s32 *arg1) {
    arg1[0] = arg0[0];
    arg1[1] = arg0[1];
    arg1[2] = arg0[2];
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Struct_gs_propctrl_arg1;

void gspropctrl_getShortPosition(Struct_gs_propctrl_arg1 *arg0, Struct_gs_propctrl_arg1 *arg1) {
    arg1->unk0 = (s16) arg0->unk0;
    arg1->unk2 = (s16) arg0->unk2;
    arg1->unk4 = (s16) arg0->unk4;
}

void nodeprop_getPosition(s16 *nodeProp, f32 dst[3]) {
    dst[0] = nodeProp[0];
    dst[1] = nodeProp[1];
    dst[2] = nodeProp[2];
}

typedef struct {
    u8 pad0[0xC];
    u32 unkC_31 : 9;
    u32 unkC_22 : 23;
} Struct_gspropctrl_12;

u32 gspropctrl_entrypoint_12(Struct_gspropctrl_12 *arg0) {
    return arg0->unkC_31;
}

typedef struct {
    u8 pad0[0xC];
    u32 unkC_31 : 9;
    u32 unkC_22 : 23;
} Struct_gspropctrl_13;

u32 gspropctrl_entrypoint_13(Struct_gspropctrl_13 *arg0) {
    return arg0->unkC_22;
}
